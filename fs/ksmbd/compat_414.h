/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Linux 4.14 compatibility shims for ksmbd 3.5.4 (Perihelion SM8150).
 */
#ifndef _KSMBD_COMPAT_414_H
#define _KSMBD_COMPAT_414_H

#include <linux/version.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 20, 0)
#include <linux/types.h>
#include <linux/errno.h>
#include <linux/err.h>
#include <linux/gfp.h>
#include <linux/radix-tree.h>
#include <linux/spinlock.h>
#include <linux/lockdep.h>
#include <linux/inetdevice.h>
#include <linux/xarray.h>

#ifndef _KSMBD_XARRAY_COMPAT
#define _KSMBD_XARRAY_COMPAT

#define XA_ERROR(errno) ((void *)(((unsigned long)(errno) << 2) | 2UL))

struct xarray {
	spinlock_t		xa_lock;
	struct radix_tree_root	xa_tree;
};

static inline bool xa_is_err(const void *entry)
{
	return ((unsigned long)entry & 3UL) == 2UL &&
	       (unsigned long)entry >= (unsigned long)XA_ERROR(-4095);
}

static inline int xa_err(void *entry)
{
	if (!xa_is_err(entry))
		return 0;
	return (int)((long)entry >> 2);
}

static inline void xa_init(struct xarray *xa)
{
	spin_lock_init(&xa->xa_lock);
	INIT_RADIX_TREE(&xa->xa_tree, GFP_ATOMIC);
}

static inline bool xa_empty(const struct xarray *xa)
{
	struct radix_tree_iter iter;
	void __rcu **slot;
	unsigned long flags;
	bool empty = true;

	spin_lock_irqsave((spinlock_t *)&xa->xa_lock, flags);
	radix_tree_for_each_slot(slot, (struct radix_tree_root *)&xa->xa_tree,
				 &iter, 0) {
		if (radix_tree_deref_slot_protected(slot,
						    (spinlock_t *)&xa->xa_lock)) {
			empty = false;
			break;
		}
	}
	spin_unlock_irqrestore((spinlock_t *)&xa->xa_lock, flags);
	return empty;
}

static inline void *xa_load(struct xarray *xa, unsigned long index)
{
	void *entry;
	unsigned long flags;

	spin_lock_irqsave(&xa->xa_lock, flags);
	entry = radix_tree_lookup(&xa->xa_tree, index);
	spin_unlock_irqrestore(&xa->xa_lock, flags);
	return entry;
}

static inline void *xa_erase(struct xarray *xa, unsigned long index)
{
	void *entry;
	unsigned long flags;

	spin_lock_irqsave(&xa->xa_lock, flags);
	entry = radix_tree_delete(&xa->xa_tree, index);
	spin_unlock_irqrestore(&xa->xa_lock, flags);
	return entry;
}

static inline void *xa_store(struct xarray *xa, unsigned long index,
			     void *entry, gfp_t gfp)
{
	void __rcu **slot;
	void *old = NULL;
	unsigned long flags;
	int err;

	if (!entry)
		return xa_erase(xa, index);

	if (gfpflags_allow_blocking(gfp)) {
		err = radix_tree_preload(gfp);
		if (err)
			return XA_ERROR(err);
		spin_lock_irqsave(&xa->xa_lock, flags);
		slot = radix_tree_lookup_slot(&xa->xa_tree, index);
		if (slot) {
			old = radix_tree_deref_slot_protected(slot, &xa->xa_lock);
			radix_tree_replace_slot(&xa->xa_tree, slot, entry);
		} else {
			err = radix_tree_insert(&xa->xa_tree, index, entry);
			if (err)
				old = XA_ERROR(err);
		}
		spin_unlock_irqrestore(&xa->xa_lock, flags);
		radix_tree_preload_end();
		return old;
	}

	spin_lock_irqsave(&xa->xa_lock, flags);
	slot = radix_tree_lookup_slot(&xa->xa_tree, index);
	if (slot) {
		old = radix_tree_deref_slot_protected(slot, &xa->xa_lock);
		radix_tree_replace_slot(&xa->xa_tree, slot, entry);
	} else {
		err = radix_tree_insert(&xa->xa_tree, index, entry);
		if (err)
			old = XA_ERROR(err);
	}
	spin_unlock_irqrestore(&xa->xa_lock, flags);
	return old;
}

static inline void *ksmbd_xa_find_from(struct xarray *xa, unsigned long start,
				       unsigned long *indexp)
{
	struct radix_tree_iter iter;
	void __rcu **slot;
	void *entry = NULL;
	unsigned long flags;

	spin_lock_irqsave(&xa->xa_lock, flags);
	radix_tree_for_each_slot(slot, &xa->xa_tree, &iter, start) {
		entry = radix_tree_deref_slot_protected(slot, &xa->xa_lock);
		if (entry) {
			*indexp = iter.index;
			break;
		}
	}
	spin_unlock_irqrestore(&xa->xa_lock, flags);
	return entry;
}

static inline void xa_destroy(struct xarray *xa)
{
	unsigned long index;
	void *entry;

	while ((entry = ksmbd_xa_find_from(xa, 0, &index)) != NULL)
		xa_erase(xa, index);
}

#define xa_for_each(xa, index, entry)					\
	for ((entry) = ksmbd_xa_find_from((xa), 0, &(index));		\
	     (entry);							\
	     (entry) = ((index) == ULONG_MAX) ? NULL :			\
		       ksmbd_xa_find_from((xa), (index) + 1, &(index)))

#endif /* _KSMBD_XARRAY_COMPAT */

#ifndef lockdep_assert_not_held
#ifdef CONFIG_LOCKDEP
#define lockdep_assert_not_held(l) WARN_ON_ONCE(lockdep_is_held(l))
#else
#define lockdep_assert_not_held(l) do { (void)(l); } while (0)
#endif
#endif

#ifndef in_dev_for_each_ifa_rcu
#define in_dev_for_each_ifa_rcu(ifa, in_dev)				\
	for ((ifa) = rcu_dereference((in_dev)->ifa_list); (ifa);	\
	     (ifa) = rcu_dereference((ifa)->ifa_next))
#endif

#endif /* LINUX_VERSION_CODE < 4.20 */
#endif /* _KSMBD_COMPAT_414_H */
