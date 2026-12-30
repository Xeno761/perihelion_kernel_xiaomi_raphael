#ifndef __REKERNEL_H
#define __REKERNEL_H

#include <linux/types.h>
#include <linux/cgroup.h>
#include <linux/freezer.h>
#include <linux/sched/jobctl.h>
#include <uapi/linux/android/binder.h>

enum rekernel_report_type {
	REKERNEL_REPORT_BINDER,
	REKERNEL_REPORT_SIGNAL,
};

enum rekernel_binder_type {
	REKERNEL_BINDER_REPLY,
	REKERNEL_BINDER_TRANSACTION,
	REKERNEL_BINDER_OVERFLOW,
};

static inline bool rekernel_jobctl_frozen(struct task_struct *task)
{
	return (task->jobctl & JOBCTL_TRAP_FREEZE) != 0;
}

static inline bool rekernel_frozen_task_group(struct task_struct *task)
{
	return rekernel_jobctl_frozen(task) || cgroup_freezing(task);
}

extern void rekernel_report(int reporttype, int type, pid_t src_pid,
			    struct task_struct *src, pid_t dst_pid,
			    struct task_struct *dst, bool oneway,
			    const struct binder_transaction_data *tr);
extern void rekernel_binder_reply(pid_t src_pid, struct task_struct *src,
				  pid_t dst_pid, struct task_struct *dst,
				  bool oneway,
				  const struct binder_transaction_data *tr);
extern void rekernel_binder_trans(pid_t src_pid, struct task_struct *src,
				  pid_t dst_pid, struct task_struct *dst,
				  bool oneway,
				  const struct binder_transaction_data *tr);
extern void rekernel_binder_overflow(pid_t src_pid, struct task_struct *src,
				     pid_t dst_pid, struct task_struct *dst,
				     bool oneway,
				     const struct binder_transaction_data *tr);

#endif /* __REKERNEL_H */
