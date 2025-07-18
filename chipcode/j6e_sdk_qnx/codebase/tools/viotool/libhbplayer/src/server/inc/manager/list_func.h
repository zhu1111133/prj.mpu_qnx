#ifndef __LIST_FUNC_H__
#define __LIST_FUNC_H__

#include <unistd.h>
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct buf_list_node {
	void *p_user; // user data
	void *prev_node;
	void *back_node;
};

struct buf_list {
	char name[100];
	uint32_t num;
	pthread_mutex_t list_mutex;
	struct buf_list_node head;
};

int buf_list_empty(struct buf_list *list);

// get buf len
uint32_t get_list_length(struct buf_list *list);

// buf init
int buf_list_init(struct buf_list *list);
int buf_list_add_node(struct buf_list *list, struct buf_list_node **node);
int buf_list_remove_node(struct buf_list *list, struct buf_list_node **node);
void buf_list_free(struct buf_list *list);
void buf_list_deinit(struct buf_list *list);


#endif // __ACCESS_MANAGER_H__
