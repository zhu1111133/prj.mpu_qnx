//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include "list.h"
#include "vpf_osal.h"

/**
 * @file list.c 
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Judge whether the two headers are equal
 *
 * @param[in] const struct list_head * next: the header to compare
 * @param[in] const struct list_head * head: the header to be compared
 * @param[out] None
 *
 * @retval 0:The two headers are not equal
 * @retval 1:The two headers are equal
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

static int32_t vio_list_node_cmp(const struct list_head *next, const struct list_head *head)
{
	int32_t ret = 0;
	if (next == head) {
		ret = 1;
	}
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Initialize chain header
 *
 * @param[in] struct list_head *list：Linked list pointer
 * @param[out] struct list_head *list：Linked list pointer
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void vio_init_list_head(struct list_head *list)
{
	list->next = list;
	list->prev = list;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Add a new node to the linked list
 *
 * @param[in] struct list_head * new: new node
 * @param[in] struct list_head * prev: the end of the linked list
 * @param[in] struct list_head * next: linked list head
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void list_add(struct list_head *new, struct list_head *prev, struct list_head *next)
{
	next->prev = new;
	new->next = next;
	new->prev = prev;
	prev->next = new;
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Add new nodes at the beginning and end of the linked list
 *
 * @param[in] struct list_head *new: list head to be added
 * @param[in] struct list_head *head: list head to add
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void vio_list_add_tail(struct list_head *new, struct list_head *head)
{
	list_add(new, head->prev, head);
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Remove nodes from the table
 *
 * @param[in] const struct list_head * prev: the previous header to be removed
 * @param[in] const struct list_head * next: the next header to be removed
 * @param[out] None
 *
 * @retval 0:The two headers are not equal
 * @retval 1:The two headers are equal
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

osal_static osal_inline void list_del(struct list_head *prev, struct list_head *next)
{
	if ((prev != NULL) && (next != NULL)) {
		next->prev = prev;
		prev->next = next;
	}
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Remove nodes from the table
 *
 * @param[in] struct list_head *entry:list table to remove link nodes
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void vio_list_del(struct list_head *entry)
{
	list_del(entry->prev, entry->next);
	entry->next = NULL;
	entry->prev = NULL;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief Judge whether the linked list is empty
 *
 * @param[in] const struct list_head *head: linked list
 * @param[out] None
 *
 * @retval 0:linked list is not empty
 * @retval 1:linked list is empty
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t vio_list_empty(const struct list_head *head)
{
	int32_t ret = 0;
	if (vio_list_node_cmp(head->next, head) == 1) {
		ret = 1;
	}
	return ret;
}
