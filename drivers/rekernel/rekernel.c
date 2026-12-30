#include <linux/init.h>
#include <linux/types.h>
#include <linux/cred.h>
#include <linux/mutex.h>
#include <linux/netlink.h>
#include <linux/proc_fs.h>
#include <linux/ratelimit.h>
#include <linux/rcupdate.h>
#include <linux/seq_file.h>
#include <linux/skbuff.h>
#include <linux/uaccess.h>
#include <linux/user_namespace.h>
#include <net/net_namespace.h>
#include <net/sock.h>
#include <uapi/linux/android/binder.h>

#include "rekernel.h"

#define REKERNEL_MIN_USERAPP_UID	10000
#define REKERNEL_MAX_SYSTEM_UID		2000
#define REKERNEL_IFACE_TOKEN_SIZE	140
#define REKERNEL_PARCEL_OFFSET		16
#define REKERNEL_USER_PORT		100
#define REKERNEL_PACKET_SIZE		256

/*
 * Prefer netlink unit 24, which is unused in this tree. Avoid 25 (Goodix
 * fingerprint gf_spi.c NETLINK_TEST), 29 (NETLINK_MILLET), 30 (qcacld
 * WLAN_NLINK_CESIUM / gdm724x), and 31 (RMNET_NETLINK_PROTO).
 */
static const int rekernel_nl_candidates[] = { 24, 26, 27, 28, 22, 23 };

static const char *const rekernel_binder_type_names[] = {
	"reply",
	"transaction",
	"free_buffer_full",
};

static struct sock *rekernel_nl_sock;
static int rekernel_nl_unit;
static int rekernel_ready;

#ifdef CONFIG_PROC_FS
static DEFINE_MUTEX(rekernel_proc_lock);
static struct proc_dir_entry *rekernel_dir;
static struct proc_dir_entry *rekernel_unit_entry;
#endif

static uid_t rekernel_task_uid_val(struct task_struct *task)
{
	uid_t uid;

	rcu_read_lock();
	uid = from_kuid(&init_user_ns, task_uid(task));
	rcu_read_unlock();
	return uid;
}

static int rekernel_send_msg(const char *packet_buffer, size_t len)
{
	struct sk_buff *skb;
	struct nlmsghdr *nlh;

	if (unlikely(!rekernel_nl_sock || !len || len > REKERNEL_PACKET_SIZE))
		return -EINVAL;

	skb = nlmsg_new(len, GFP_ATOMIC);
	if (!skb) {
		pr_err_ratelimited("rekernel: netlink alloc failure\n");
		return -ENOMEM;
	}

	nlh = nlmsg_put(skb, 0, 0, rekernel_nl_unit, len, 0);
	if (!nlh) {
		pr_err_ratelimited("rekernel: nlmsg_put failure\n");
		nlmsg_free(skb);
		return -EMSGSIZE;
	}

	memcpy(nlmsg_data(nlh), packet_buffer, len);
	return netlink_unicast(rekernel_nl_sock, skb, REKERNEL_USER_PORT,
			       MSG_DONTWAIT);
}

static void rekernel_rcv_msg(struct sk_buff *skb)
{
	static const char cmd[] = "#proc_remove";
	struct nlmsghdr *nlh;
	int payload_len;

	if (!skb || skb->len < nlmsg_total_size(0))
		return;
	if (!netlink_capable(skb, CAP_NET_ADMIN))
		return;

	nlh = nlmsg_hdr(skb);
	if (nlh->nlmsg_len < NLMSG_HDRLEN || skb->len < nlh->nlmsg_len)
		return;

	payload_len = nlmsg_len(nlh);
	if (payload_len != (int)(sizeof(cmd) - 1) &&
	    payload_len != (int)sizeof(cmd))
		return;

	if (!memcmp(nlmsg_data(nlh), cmd, sizeof(cmd) - 1)) {
#ifdef CONFIG_PROC_FS
		mutex_lock(&rekernel_proc_lock);
		if (rekernel_dir) {
			proc_remove(rekernel_dir);
			rekernel_dir = NULL;
			rekernel_unit_entry = NULL;
		}
		mutex_unlock(&rekernel_proc_lock);
#endif
	}
}

static struct netlink_kernel_cfg rekernel_nl_cfg = {
	.input = rekernel_rcv_msg,
};

#ifdef CONFIG_PROC_FS
static int rekernel_unit_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%d\n", rekernel_nl_unit);
	return 0;
}

static int rekernel_unit_open(struct inode *inode, struct file *file)
{
	return single_open(file, rekernel_unit_show, NULL);
}

static const struct file_operations rekernel_unit_fops = {
	.open = rekernel_unit_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};
#endif

static int __init rekernel_init(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(rekernel_nl_candidates); i++) {
		int unit = rekernel_nl_candidates[i];
		struct sock *sk = netlink_kernel_create(&init_net, unit,
							&rekernel_nl_cfg);
		if (sk) {
			rekernel_nl_sock = sk;
			rekernel_nl_unit = unit;
			break;
		}
	}

	if (!rekernel_nl_sock) {
		pr_err("rekernel: failed to create netlink socket\n");
		return -ENODEV;
	}

#ifdef CONFIG_PROC_FS
	mutex_lock(&rekernel_proc_lock);
	rekernel_dir = proc_mkdir_mode("rekernel", 0500, NULL);
	if (!rekernel_dir) {
		pr_err("rekernel: failed to create /proc/rekernel\n");
	} else {
		char buff[16];

		snprintf(buff, sizeof(buff), "%d", rekernel_nl_unit);
		rekernel_unit_entry = proc_create(buff, 0400, rekernel_dir,
						  &rekernel_unit_fops);
		if (!rekernel_unit_entry)
			pr_err("rekernel: failed to create /proc/rekernel/%s\n",
			       buff);
	}
	mutex_unlock(&rekernel_proc_lock);
#endif

	smp_store_release(&rekernel_ready, 1);
	pr_info("rekernel: ready on netlink unit %d (user port %d)\n",
		rekernel_nl_unit, REKERNEL_USER_PORT);
	return 0;
}
late_initcall(rekernel_init);

void rekernel_report(int reporttype, int type, pid_t src_pid,
		     struct task_struct *src, pid_t dst_pid,
		     struct task_struct *dst, bool oneway,
		     const struct binder_transaction_data *tr)
{
	char kmsg[REKERNEL_PACKET_SIZE];
	uid_t src_uid, dst_uid;
	int len;

	if (unlikely(!smp_load_acquire(&rekernel_ready)))
		return;
	if (unlikely(!src || !dst))
		return;
	if (likely(!rekernel_frozen_task_group(dst)))
		return;

	src_uid = rekernel_task_uid_val(src);
	dst_uid = rekernel_task_uid_val(dst);
	if (src_uid == dst_uid)
		return;

	switch (reporttype) {
	case REKERNEL_REPORT_BINDER:
		if (type < 0 || type >= ARRAY_SIZE(rekernel_binder_type_names))
			return;
		if (oneway && type == REKERNEL_BINDER_TRANSACTION) {
			char buf_data[REKERNEL_IFACE_TOKEN_SIZE];
			char buf[REKERNEL_IFACE_TOKEN_SIZE];
			size_t buf_data_size;
			size_t i = 0, j;

			if (!tr || tr->code < 29 || tr->code > 32)
				return;
			if (!tr->data.ptr.buffer ||
			    tr->data_size < REKERNEL_PARCEL_OFFSET + 2)
				return;

			buf_data_size = min_t(size_t, tr->data_size,
					      sizeof(buf_data));
			if (copy_from_user(buf_data,
					   (const void __user *)(uintptr_t)tr->data.ptr.buffer,
					   buf_data_size))
				return;

			for (j = REKERNEL_PARCEL_OFFSET;
			     i < sizeof(buf) - 1 && j + 1 < buf_data_size &&
			     buf_data[j] != '\0';
			     j += 2)
				buf[i++] = buf_data[j];
			buf[i] = '\0';

			len = scnprintf(kmsg, sizeof(kmsg),
					"type=Binder,bindertype=%s,oneway=%d,from_pid=%d,from=%u,target_pid=%d,target=%u,rpc_name=%s,code=%u;",
					rekernel_binder_type_names[type],
					oneway, src_pid, src_uid,
					dst_pid, dst_uid, buf, tr->code);
		} else {
			len = scnprintf(kmsg, sizeof(kmsg),
					"type=Binder,bindertype=%s,oneway=%d,from_pid=%d,from=%u,target_pid=%d,target=%u;",
					rekernel_binder_type_names[type],
					oneway, src_pid, src_uid,
					dst_pid, dst_uid);
		}
		break;
	case REKERNEL_REPORT_SIGNAL:
		len = scnprintf(kmsg, sizeof(kmsg),
				"type=Signal,signal=%d,killer_pid=%d,killer=%u,dst_pid=%d,dst=%u;",
				type, src_pid, src_uid, dst_pid, dst_uid);
		break;
	default:
		return;
	}

	rekernel_send_msg(kmsg, (size_t)len);
}

void rekernel_binder_reply(pid_t src_pid, struct task_struct *src,
			   pid_t dst_pid, struct task_struct *dst,
			   bool oneway,
			   const struct binder_transaction_data *tr)
{
	if (unlikely(!dst) || src_pid == dst_pid)
		return;
	if (rekernel_task_uid_val(dst) > REKERNEL_MAX_SYSTEM_UID)
		return;

	rekernel_report(REKERNEL_REPORT_BINDER, REKERNEL_BINDER_REPLY,
			src_pid, src, dst_pid, dst, oneway, tr);
}

void rekernel_binder_trans(pid_t src_pid, struct task_struct *src,
			   pid_t dst_pid, struct task_struct *dst,
			   bool oneway,
			   const struct binder_transaction_data *tr)
{
	if (unlikely(!dst) || src_pid == dst_pid)
		return;
	if (rekernel_task_uid_val(dst) <= REKERNEL_MIN_USERAPP_UID)
		return;

	rekernel_report(REKERNEL_REPORT_BINDER, REKERNEL_BINDER_TRANSACTION,
			src_pid, src, dst_pid, dst, oneway, tr);
}

void rekernel_binder_overflow(pid_t src_pid, struct task_struct *src,
			      pid_t dst_pid, struct task_struct *dst,
			      bool oneway,
			      const struct binder_transaction_data *tr)
{
	if (unlikely(!dst))
		return;

	rekernel_report(REKERNEL_REPORT_BINDER, REKERNEL_BINDER_OVERFLOW,
			src_pid, src, dst_pid, dst, oneway, tr);
}
