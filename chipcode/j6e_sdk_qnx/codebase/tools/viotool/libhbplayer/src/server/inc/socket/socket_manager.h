#ifndef __SOCKET_MANAGER_H__
#define __SOCKET_MANAGER_H__

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_RESERVED_DATA 1024


void read_data_reset(socket_rec_t *rece_info);
int32_t read_data_from_pc(struct bufferevent *bev, tool_base_t * t_base);
int32_t write_data_to_pc(struct bufferevent *bev, tool_base_t * t_base);
int32_t socket_data_write(tool_base_t * t_base, void *p1, uint32_t size1, void *p2,
    uint32_t size2, void *p3, uint32_t size3);
void read_reserved_data(struct bufferevent *bev, tool_base_t * t_base, uint32_t len);
int32_t send_data_to_pc_limit_bd(tool_base_t * t_base, cmd_header_new_t *header,
    void *ptr, uint32_t size, void *ptr1, uint32_t size1, void *ptr2, uint32_t size2,
    void *ptr3, uint32_t size3);
int32_t send_data_to_pc_full_bd(tool_base_t * t_base, cmd_header_new_t *header,
    void *ptr, uint32_t size, void *ptr1, uint32_t size1, void *ptr2, uint32_t size2,
    void *ptr3, uint32_t size3);

void mutex_init(sys_mutex *send_mutex);
void mutex_deinit(sys_mutex send_mutex);
void acquire_mutex(sys_mutex send_mutex);
void release_mutex(sys_mutex send_mutex);

int32_t start_callback_service(tool_base_t *t_base);
void stop_callback_service(tool_base_t *t_base);

typedef struct param_balance_s {
	uint32_t type;
	uint32_t pipe;
	uint32_t chn;
	uint32_t flag;
	uint32_t out_count;
	uint32_t priority;
} param_balance_t;

#define MAX_BALANCE_PARAM_NUM     (48u)

#endif // __HTTP_SERVER_H__
