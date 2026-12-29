// SPDX-License-Identifier: GPL-2.0
#include <linux/fs.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/cred.h>
#include <linux/sched.h>
#include <linux/seq_file.h>
#include <linux/string.h>
#include <asm/setup.h>

#define INITRAMFS_STR_FIND "skip_initramfs"
#define INITRAMFS_STR_REPLACE "want_initramfs"
#define INITRAMFS_STR_LEN (sizeof(INITRAMFS_STR_FIND) - 1)

static char proc_command_line[COMMAND_LINE_SIZE];

static void proc_command_line_init(void) {
	char *offset_addr;

	strcpy(proc_command_line, saved_command_line);

	offset_addr = strstr(proc_command_line, INITRAMFS_STR_FIND);
	if (!offset_addr)
		return;

	memcpy(offset_addr, INITRAMFS_STR_REPLACE, INITRAMFS_STR_LEN);
}

#ifdef CONFIG_KSU_SUSFS_SPOOF_CMDLINE_OR_BOOTCONFIG
extern struct static_key_false susfs_is_fake_cmdline_or_bootconfig_buffer_set;
extern void susfs_spoof_cmdline_or_bootconfig(struct seq_file *m);
#endif

static void cmdline_mask_boot_state(struct seq_file *m, const char *src,
				    bool mask_all)
{
	static const struct {
		const char *key;
		const char *val;
	} masks[] = {
		{ "androidboot.verifiedbootstate=", "green" },
		{ "androidboot.vbmeta.device_state=", "locked" },
		{ "androidboot.flash.locked=", "1" },
		{ "androidboot.veritymode=", "enforcing" },
		{ "androidboot.warranty_bit=", "0" },
		{ "androidboot.selinux=", "enforcing" },
	};
	bool seen[ARRAY_SIZE(masks)] = { 0 };
	size_t limit = mask_all ? ARRAY_SIZE(masks) : (ARRAY_SIZE(masks) - 1);
	const char *p = src;
	bool first = true;

	while (*p) {
		const char *tok_end;
		size_t tok_len, i;
		bool matched = false;

		while (*p == ' ' || *p == '\t')
			p++;
		if (!*p)
			break;
		tok_end = p;
		while (*tok_end && *tok_end != ' ' && *tok_end != '\t')
			tok_end++;
		tok_len = tok_end - p;

		for (i = 0; i < limit; i++) {
			size_t klen = strlen(masks[i].key);

			if (tok_len >= klen && !strncmp(p, masks[i].key, klen)) {
				matched = true;
				if (!seen[i]) {
					if (!first)
						seq_putc(m, ' ');
					first = false;
					seq_puts(m, masks[i].key);
					seq_puts(m, masks[i].val);
					seen[i] = true;
				}
				break;
			}
		}
		if (!matched) {
			if (!first)
				seq_putc(m, ' ');
			first = false;
			seq_write(m, p, tok_len);
		}
		p = tok_end;
	}
	if (!seen[2]) {
		if (!first)
			seq_putc(m, ' ');
		seq_puts(m, "androidboot.flash.locked=1");
	}
	seq_putc(m, '\n');
}

static int cmdline_proc_show(struct seq_file *m, void *v)
{
	const char *src = using_dynamic_partitions ? proc_command_line : saved_command_line;

#ifdef CONFIG_KSU_SUSFS_SPOOF_CMDLINE_OR_BOOTCONFIG
	if (static_branch_unlikely(&susfs_is_fake_cmdline_or_bootconfig_buffer_set)) {
		susfs_spoof_cmdline_or_bootconfig(m);
		seq_putc(m, '\n');
		return 0;
	}
#endif
	if ((current_uid().val % 100000) >= 10000) {
		cmdline_mask_boot_state(m, src, true);
		return 0;
	}
	if (!is_global_init(current)) {
		cmdline_mask_boot_state(m, src, false);
		return 0;
	}
	seq_printf(m, "%s\n", src);

	return 0;
}

static int cmdline_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, cmdline_proc_show, NULL);
}

static const struct file_operations cmdline_proc_fops = {
	.open		= cmdline_proc_open,
	.read		= seq_read,
	.llseek		= seq_lseek,
	.release	= single_release,
};

static int __init proc_cmdline_init(void)
{
	if (using_dynamic_partitions)
		proc_command_line_init();

	proc_create("cmdline", 0, NULL, &cmdline_proc_fops);
	return 0;
}
fs_initcall(proc_cmdline_init);
