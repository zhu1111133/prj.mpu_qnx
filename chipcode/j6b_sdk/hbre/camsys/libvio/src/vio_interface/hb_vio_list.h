//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 * Copyright (C) 2020 Horizon Robotics Inc.
 * All rights reserved.
 * Author: 
 *
 */

#ifndef HB_VIO_LIST_H__
#define HB_VIO_LIST_H__

#include <stdio.h>

#ifndef offsetof
#define offsetof(TYPE, MEMBER) ((size_t) & (((TYPE *)0)->MEMBER))
#endif
#define container_of(ptr, type, member)                            \
	({                                                         \
		const typeof(((type *)0)->member) *__mptr = (ptr); \
		(type *)((char *)__mptr - offsetof(type, member)); \
	})

#define list_entry(ptr, type, member) container_of(ptr, type, member)

#define list_for_each_safe(pos, n, head) for ((pos) = ((head)->next), (n) = ((pos)->next); (pos) != (head); (pos) = (n), (n) = ((pos)->next))

struct vcs_list_head {
	struct vcs_list_head *prev;
	struct vcs_list_head *next;
};

/*  */
static inline void init_list_head(struct vcs_list_head *list)
{
	list->next = list;
	list->prev = list;
}

static inline void __list_add(struct vcs_list_head *new, struct vcs_list_head *prev, struct vcs_list_head *next)
{
	next->prev = new;
	new->next = next;
	new->prev = prev;
	prev->next = new;
}

static inline void list_add(struct vcs_list_head *new, struct vcs_list_head *head)
{
	__list_add(new, head, head->next);
}

static inline void list_add_tail(struct vcs_list_head *new, struct vcs_list_head *head)
{
	__list_add(new, head->prev, head);
}

static inline void __list_del(struct vcs_list_head *prev, struct vcs_list_head *next)
{
	next->prev = prev;
	prev->next = next;
}

static inline void __list_del_entry(struct vcs_list_head *entry)
{
	__list_del(entry->prev, entry->next);
}

static inline void list_del(struct vcs_list_head *entry)
{
	__list_del_entry(entry);
	entry->prev = NULL;
	entry->next = NULL;
}

static inline void list_del_init(struct vcs_list_head *entry)
{
	__list_del_entry(entry);
	init_list_head(entry);
}

static inline int list_empty(struct vcs_list_head *head)
{
	return (head->next == head || head->next == NULL) ? 1 : 0;
}

static inline void list_move(struct vcs_list_head *list, struct vcs_list_head *head)
{
	__list_del_entry(list);
	list_add(list, head);
}

static inline void list_move_tail(struct vcs_list_head *list, struct vcs_list_head *head)
{
	__list_del_entry(list);
	list_add_tail(list, head);
}

static inline int list_is_last(const struct vcs_list_head *list, const struct vcs_list_head *head)
{
	return (list->next == head) ? 1 : 0;
}
//coverity[HIS_metric_violation:SUPPRESS]
static inline void list_replace(struct vcs_list_head *old, struct vcs_list_head *new)
{
	new->next = old->next;
	new->next->prev = new;
	new->prev = old->prev;
	new->prev->next = new;
}

static inline void list_replace_init(struct vcs_list_head *old, struct vcs_list_head *new)
{
	list_replace(old, new);
	init_list_head(old);
}

#endif // HB_VIO_LIST_H__
