//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file cam_diag_list.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#include "cam_diag_list.h"

void diag_init_list_head(struct list_node *list)
{
	list->next = list;
	list->prev = list;
}

static inline void __list_add(struct list_node *new_node,
			struct list_node *prev, struct list_node *next)
{
	next->prev = new_node;
	new_node->next = next;
	new_node->prev = prev;
	prev->next = new_node;
}

void diag_list_add(struct list_node *new_node, struct list_node *head)
{
	__list_add(new_node, head, head->next);
}

void diag_list_add_tail(struct list_node *new_node, struct list_node *head)
{
	__list_add(new_node, head->prev, head);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void diag_list_add_before(struct list_node *new_node, struct list_node *head)
{
	__list_add(new_node, head->prev->prev, head->prev);
}

void diag_list_add_prev(struct list_node *new_node, struct list_node *head)
{
	__list_add(new_node, head->prev, head);
}

static inline void __list_del(struct list_node *prev, struct list_node *next)
{
	if ( (prev != NULL) && (next != NULL)) {
		next->prev = prev;
		prev->next = next;
	}
}

void diag_list_del(struct list_node *entry)
{
	__list_del(entry->prev, entry->next);
	entry->next = NULL;
	entry->prev = NULL;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int diag_list_is_last(const struct list_node *list, const struct list_node *head)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	return list->next == head;
}

int diag_list_empty(const struct list_node *head)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	return head->next == head;
}
