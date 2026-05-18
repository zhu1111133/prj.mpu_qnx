/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef _VIO_TEST_LIST_H
#define _VIO_TEST_LIST_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define container_of(ptr, type, member)                            \
	({                                                         \
		const __typeof__(((type *)0)->member) *__mptr = (ptr); \
		(type *)((char *)__mptr - offsetof(type, member)); \
	})

struct list_head {
	struct list_head *next, *prev;
};

#define LIST_HEAD_INIT(name)     \
	{                        \
		&(name), &(name) \
	}

#define LIST_HEAD(name) struct list_head name = LIST_HEAD_INIT(name)

#define INIT_LIST_HEAD(ptr)          \
	do {                         \
		(ptr)->next = (ptr); \
		(ptr)->prev = (ptr); \
	} while (0)

#define list_first(head) ((head)->next)

void vio_test_list_add(struct list_head *node, struct list_head *head);
void vio_test_list_add_tail(struct list_head *node, struct list_head *head);
void vio_test_list_move_tail(struct list_head *list, struct list_head *head);
void vio_test_list_del(struct list_head *entry);
int vio_test_list_empty(const struct list_head *head);

/**
 * list_entry - get the struct for this entry
 * @ptr:	the &struct list_head pointer.
 * @type:	the type of the struct this is embedded in.
 * @member:	the name of the list_struct within the struct.
 */
#define list_entry(ptr, type, member) container_of(ptr, type, member)

/**
 * list_for_each	-	iterate over a list
 * @pos:	the &struct list_head to use as a loop counter.
 * @head:	the head for your list.
 */

#define list_for_each(pos, head) for (pos = (head)->next; pos != (head); pos = pos->next)

/**
   * list_for_each_safe   -   iterate over a list safe against removal of list entry
   * @pos:	  the &struct list_head to use as a loop counter.
   * @n:	  another &struct list_head to use as temporary storage
   * @head:   the head for your list.
   */
#define list_for_each_safe(pos, n, head) for (pos = (head)->next, n = pos->next; pos != (head); pos = n, n = pos->next)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
