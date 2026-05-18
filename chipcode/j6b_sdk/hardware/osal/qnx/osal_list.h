/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_LIST_H__
#define __OSAL_QNX_LIST_H__

#include <stddef.h>
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct list_head {
	struct list_head *next;
	struct list_head *prev;
} osal_list_head_t;

#define OSAL_LIST_POISON1  ((void *) 0x1AA)
#define OSAL_LIST_POISON2  ((void *) 0x1BB)


#define __OSAL_WRITE_ONCE(x, val)						\
do {									\
	*(volatile __typeof__(x) *)&(x) = (val);				\
} while (0)
#define __OSAL_READ_ONCE(x)	(*(const volatile __typeof__(x) *)&(x))
#define container_of(ptr, type, member) ({				\
	void *__mptr = (void *)(ptr);					\
	((type *)(__mptr - offsetof(type, member))); })

/**
 * @brief init list
 *
 * @param[in] list: list instance
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void osal_list_head_init(osal_list_head_t *list)
{
	list->next = list;
	list->prev = list;
}

static inline void __list_add(struct list_head *new,
			      struct list_head *prev,
			      struct list_head *next)
{
	next->prev = new;
	new->next = next;
	new->prev = prev;
	__OSAL_WRITE_ONCE(prev->next, new);
}

/**
 * @brief add a new entry, insert a new entry after the specified head.
 *
 * @param[in] new:  new entry to be added
 * @param[in] head: list head to add to
 */
 static inline void osal_list_add(osal_list_head_t *new, osal_list_head_t *head)
 {
	__list_add(new, head, head->next);
 }

/**
 * @brief add a new entry, insert a new entry before the specified head.
 *
 * @param[in] new:  new entry to be added
 * @param[in] head: list head to add to
 */
static inline void osal_list_add_tail(osal_list_head_t *new, osal_list_head_t *head)
{
	__list_add(new, head->prev, head);
}
static inline void __list_del(struct list_head * prev, struct list_head * next)
{
	next->prev = prev;
	__OSAL_WRITE_ONCE(prev->next, next);
}

/**
 * @brief delete entry from list
 *
 * @param[in] entry: the element to delete from the list
 */
static inline void osal_list_del(osal_list_head_t *entry)
{
	__list_del(entry->prev, entry->next);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	entry->next = OSAL_LIST_POISON1;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	entry->prev = OSAL_LIST_POISON2;
}

/**
 * @brief tests whether a list is empty
 *
 * @param[in] head the list to test
 */
static inline int32_t osal_list_empty(osal_list_head_t *head)
{
	return (__OSAL_READ_ONCE(head->next) == head) ? 1 : 0;
}


/**
 * @brief osal_list_entry -  get the struct for this entry
 * @param[in] ptr:    the &struct list_head pointer.
 * @param[in] type:   the type of the struct this is embedded in.
 * @param[in] member: the name of the list_head within the struct.
 */
#define osal_list_entry(ptr, type, member) \
        container_of(ptr, type, member)

/**
 * @brief osal_list_first_entry - get the first element from a list
 *        Note, that list is expected to be not empty.
 *
 * @param[in] ptr:    the list head to take the element from.
 * @param[in] type:   the type of the struct this is embedded in.
 * @param[in] member: the name of the list_head within the struct.
 *
 */
#define osal_list_first_entry(ptr, type, member) \
        osal_list_entry((ptr)->next, type, member)

/**
 * @brief osal_list_last_entry - get the last element from a list
 * @param[in] ptr:    the list head to take the element from.
 * @param[in] type:   the type of the struct this is embedded in.
 * @param[in] member: the name of the list_head within the struct.
 *
 * Note, that list is expected to be not empty.
 */
#define osal_list_last_entry(ptr, type, member) \
    osal_list_entry((ptr)->prev, type, member)

/**
 * @brief osal_list_prev_entry - get the prev element in list
 * @param[in] pos:    the type * to cursor
 * @param[in] member: the name of the list_head within the struct.
 */
#define osal_list_prev_entry(pos, member) \
    osal_list_entry((pos)->member.prev, __typeof__(*(pos)), member)

/**
 * @brief osal_list_next_entry - get the next element in list
 * @param[in] pos:    the type * to cursor
 * @param[in] member: the name of the list_head within the struct.
 */
#define osal_list_next_entry(pos, member) \
        osal_list_entry((pos)->member.next, __typeof__(*(pos)), member)

/**
 * @brief osal_list_for_each    -   iterate over a list
 * @param[in] pos:    the &struct list_head to use as a loop cursor.
 * @param[in] head:   the head for your list.
 */
#define osal_list_for_each(pos, head) \
        for (pos = (head)->next; pos != (head); pos = pos->next)

/**
 * @brief osal_list_for_each_safe - iterate over a list safe against removal of list entry
 * @param[in] pos:    the &struct list_head to use as a loop cursor.
 * @param[in] n:      another &struct list_head to use as temporary storage
 * @param[in] head:   the head for your list.
 */
#define osal_list_for_each_safe(pos, n, head) \
		for (pos = (head)->next, n = pos->next; pos != (head); \
				pos = n, n = pos->next)

/**
 * @brief osal_list_for_each_prev   -   iterate over a list backwards
 * @param[in] pos:    the &struct list_head to use as a loop cursor.
 * @param[in] head:   the head for your list.
 */
#define osal_list_for_each_prev(pos, head) \
        for (pos = (head)->prev; pos != (head); pos = pos->prev)

/**
 * @brief osal_list_for_each_prev_safe - iterate over a list backwards safe against removal of list entry
 * @param[in] pos:    the &struct list_head to use as a loop cursor.
 * @param[in] n:      another &struct list_head to use as temporary storage
 * @param[in] head:   the head for your list.
 */
#define osal_list_for_each_prev_safe(pos, n, head) \
        for (pos = (head)->prev, n = pos->prev; pos != (head); \
                pos = n, n = pos->prev)

/**
 * @brief osal_list_for_each_entry  -   iterate over list of given type
 * @param[in] pos:    the type * to use as a loop cursor.
 * @param[in] head:   the head for your list.
 * @param[in] member: the name of the list_head within the struct.
 */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define osal_list_for_each_entry(pos, head, member) for ((pos) = osal_list_first_entry(head, __typeof__(*(pos)), member); &(pos)->member != (head); (pos) = osal_list_next_entry(pos, member))

/**
 * @brief osal_list_for_each_entry_safe - iterate over list of given type safe against removal of list entry
 * @param[in] pos:    the type * to use as a loop cursor.
 * @param[in] n:      another type * to use as temporary storage
 * @param[in] head:   the head for your list.
 * @param[in] member: the name of the list_head within the struct.
 */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define osal_list_for_each_entry_safe(pos, n, head, member) for ((pos) = osal_list_first_entry(head, __typeof__(*(pos)), member), (n) = osal_list_next_entry(pos, member); &(pos)->member != (head); (pos) = (n), (n) = osal_list_next_entry(n, member))

/**
 * @brief osal_list_for_each_entry_reverse - iterate backwards over list of given type.
 * @param[in] pos:    the type * to use as a loop cursor.
 * @param[in] head:   the head for your list.
 * @param[in] member: the name of the list_head within the struct.
 */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define osal_list_for_each_entry_reverse(pos, head, member) for ((pos) = osal_list_last_entry(head, __typeof__(*(pos)), member); &(pos)->member != (head); (pos) = osal_list_prev_entry(pos, member))

/**
 * @brief osal_list_for_each_entry_safe_reverse - iterate backwards over list safe against removal
 *        Iterate backwards over list of given type, safe against removal of list entry.
 * @param[in] pos:    the type * to use as a loop cursor.
 * @param[in] n:      another type * to use as temporary storage
 * @param[in] head:   the head for your list.
 * @param[in] member: the name of the list_head within the struct.
 *

 */
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#define osal_list_for_each_entry_safe_reverse(pos, n, head, member) for ((pos) = osal_list_last_entry(head, __typeof__(*(pos)), member), (n) = osal_list_prev_entry(pos, member); &(pos)->member != (head); (pos) = (n), (n) = osal_list_prev_entry(n, member))

#endif
