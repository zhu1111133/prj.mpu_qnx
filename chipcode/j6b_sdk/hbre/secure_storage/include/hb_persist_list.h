//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/

#ifndef HB_PERSIST_LIST_H__
#define HB_PERSIST_LIST_H__

#include <stdio.h>

#ifndef offsetof
#define offsetof(TYPE, MEMBER) ((size_t) &(((TYPE *)0)->MEMBER))
#endif
#define container_of(ptr, type, member) ({ \
		const typeof(((type *)0)->member) *__mptr = (ptr); \
		(type *)((char *)__mptr - offsetof(type, member)); \
})

#define list_entry(ptr, type, member) \
		container_of(ptr, type, member)

#define list_for_each_safe(pos, n, persist_head) \
	for ((pos) = (persist_head)->next, (n) = (pos)->next; (pos) != (persist_head); \
		(pos) = (n), (n) = (pos)->next)

struct persist_list_head {
	struct persist_list_head *prev;
	struct persist_list_head *next;
};

/*  */
static inline void init_list_head(struct persist_list_head *persist_list)
{
	persist_list->next = persist_list;
	persist_list->prev = persist_list;
}

static inline void __list_add(struct persist_list_head *addd_entry, struct persist_list_head *prev,  struct persist_list_head *next)
{
	next->prev = addd_entry;
	addd_entry->next = next;
	addd_entry->prev = prev;
	prev->next = addd_entry;
}

static inline void list_add(struct persist_list_head *addd_entry, struct persist_list_head *persist_head)
{
	__list_add(addd_entry, persist_head, persist_head->next);
}

static inline void list_add_tail(struct persist_list_head *addd_entry, struct persist_list_head *persist_head)
{
	__list_add(addd_entry, persist_head->prev, persist_head);
}

static inline void __list_del(struct persist_list_head *prev, struct persist_list_head *next)
{
	next->prev = prev;
	prev->next = next;
}

static inline void __list_del_entry(struct persist_list_head *persist_entry)
{
	__list_del(persist_entry->prev, persist_entry->next);
}

static inline void list_del(struct persist_list_head *persist_entry)
{
	__list_del(persist_entry->prev, persist_entry->next);
	persist_entry->prev = NULL;
	persist_entry->next = NULL;
}

static inline void list_del_init(struct persist_list_head *persist_entry)
{
	__list_del(persist_entry->prev, persist_entry->next);
	init_list_head(persist_entry);
}

static inline int list_empty(struct persist_list_head *persist_head)
{
	int ret;
	if (persist_head->next == persist_head) {
		ret = 1;
	}
	else {
		ret = 0;
	}
	return ret;
}

static inline void list_move(struct persist_list_head *persist_list, struct persist_list_head *persist_head)
{
	__list_del(persist_list->prev, persist_list->next);
	list_add(persist_list, persist_head);
}

static inline void list_move_tail(struct persist_list_head *persist_list,
				  struct persist_list_head *persist_head)
{
	__list_del(persist_list->prev, persist_list->next);
	list_add_tail(persist_list, persist_head);
}

static inline int list_is_last(const struct persist_list_head *persist_list,
				const struct persist_list_head *persist_head)
{
	int ret;
	if (persist_list->next == persist_head) {
		ret = 1;
	}
	else {
		ret = 0;
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static inline void list_replace(struct persist_list_head *replaced_entry,
				struct persist_list_head *replace_entry)
{
	replace_entry->next = replaced_entry->next;
	replace_entry->next->prev = replace_entry;
	replace_entry->prev = replaced_entry->prev;
	replace_entry->prev->next = replace_entry;
}

static inline void list_replace_init(struct persist_list_head *replaced_entry,
					struct persist_list_head *replace_entry)
{
	list_replace(replaced_entry, replace_entry);
	init_list_head(replaced_entry);
}

#endif // HB_PERSIST_LIST_H__
