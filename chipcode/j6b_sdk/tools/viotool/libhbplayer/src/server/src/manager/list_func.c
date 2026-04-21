#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <pthread.h>
#include "manager/list_func.h"
#include "common/log_list.h"

int buf_list_empty(struct buf_list *list)
{
	int ret = 1;

	if (list != NULL) {
		if (list->num > 0) {
			ret = 0;
		}
	}

	return ret;
}

uint32_t get_list_length(struct buf_list *list)
{
	if (list == NULL)
		return 0;
	return list->num;
}

int buf_list_init(struct buf_list *list)
{
	int ret = 0;

	if (list == NULL)
		return -1;

	pthread_mutex_init(&list->list_mutex, NULL);

	list->num = 0;
	list->head.back_node = NULL;
	list->head.prev_node = NULL;

	return ret;
}

int buf_list_add_node(struct buf_list *list, struct buf_list_node **node)
{
	int ret = 0;
	struct buf_list_node *temp = NULL;
	struct buf_list_node *temp_node = *node;

	if (list == NULL)
		return -1;

	pthread_mutex_lock(&list->list_mutex);
	if (list->num == 0) {
		list->head.back_node = temp_node;
		list->head.prev_node = temp_node;
		temp_node->back_node = NULL;
		temp_node->prev_node = NULL;
	} else {
		temp = (struct buf_list_node *)list->head.back_node;
		temp->back_node = (void *)temp_node;
		temp_node->prev_node = temp;
		list->head.back_node = (void *)temp_node;
	}
	list->num++;
	pthread_mutex_unlock(&list->list_mutex);
	vmon_dbg("%s--num is %d--\n", list->name, list->num);

	return ret;
}

int buf_list_remove_node(struct buf_list *list, struct buf_list_node **node)
{
	int ret = 0;
	struct buf_list_node *temp = NULL;
	struct buf_list_node *temp_node = NULL;

	if (list == NULL)
		return -1;

	pthread_mutex_lock(&list->list_mutex);

	if (buf_list_empty(list)) {
		vmon_err("%s--list is empty--\n", list->name);
		ret = -1;
	} else {
		temp_node = (struct buf_list_node *)list->head.prev_node;
		if (list->num == 1) {
			list->head.back_node = NULL;
			list->head.prev_node = NULL;
		} else {
			temp = temp_node->back_node;
			list->head.prev_node = temp;
			temp->prev_node = NULL;
		}
		list->num--;
		*node = temp_node;
	}
	pthread_mutex_unlock(&list->list_mutex);
	vmon_dbg("%s--num is %d--\n", list->name, list->num);

	return ret;
}

void buf_list_free(struct buf_list *list)
{
	struct buf_list_node *node = NULL;

	if (list == NULL)
		return;

	while (list->num > 0) {
		buf_list_remove_node(list, &node);
	}
}

void buf_list_deinit(struct buf_list *list)
{
	if (list == NULL)
		return;

	buf_list_free(list);
}

