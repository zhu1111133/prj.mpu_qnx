#ifndef __BUF_MANAGER_H__
#define __BUF_MANAGER_H__

#include <unistd.h>
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "manager/list_func.h"
#include "hb_tool_server.h"

#define GDATA_LEN 12
#define RESERVED_SPACE (128)

typedef struct data_info_s {
    cmd_header_new_t message;
    void *ptr; // malloc mem
    uint32_t list_num;
    uint32_t total_size;
    uint32_t use_size;
	void *arg;
} data_info_t;

typedef struct buf_manager_info_s {
    struct buf_list busy;
    struct buf_list free;
    uint32_t buf_ready;
    data_info_t data[GDATA_LEN];
    struct buf_list_node node[GDATA_LEN]; 
} buf_manager_info_t;

int32_t check_buf_size(data_info_t *list, uint32_t size);
int32_t free_buf_by_producer(buf_manager_info_t *buf, data_info_t *list);
int32_t set_buf_by_producer(buf_manager_info_t *buf, data_info_t *list);
int32_t get_buf_by_producer(buf_manager_info_t *buf, data_info_t **list);
int32_t free_buf_by_user(buf_manager_info_t *buf, data_info_t *list);
int32_t get_buf_by_user(buf_manager_info_t *buf, data_info_t **list);
int32_t deinit_buf_manager_data(buf_manager_info_t *buf);
int32_t init_buf_manager_data(buf_manager_info_t *buf, uint32_t buf_size);

#endif // __ACCESS_MANAGER_H__
