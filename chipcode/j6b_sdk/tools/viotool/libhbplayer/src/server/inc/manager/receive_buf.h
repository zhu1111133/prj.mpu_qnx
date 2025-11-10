#ifndef __RECEIVE_BUF_H__
#define __RECEIVE_BUF_H__

#include <unistd.h>
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "manager/buf_manager.h"

int32_t init_receive_buf(buf_manager_info_t *receive_buf);
int32_t deinit_receive_buf(buf_manager_info_t *receive_buf);
int32_t get_free_receive_buf(buf_manager_info_t *receive_buf, data_info_t **list);
int32_t set_free_receive_buf(buf_manager_info_t *receive_buf, data_info_t *list);
int32_t backfill_free_receive_buf(buf_manager_info_t *receive_buf, data_info_t *list);
int32_t get_busy_receive_buf(buf_manager_info_t *receive_buf, data_info_t **list);
int32_t set_busy_receive_buf(buf_manager_info_t *receive_buf, data_info_t *list);
int32_t check_receive_buf_size(data_info_t *list, uint32_t size);

#endif // __ACCESS_MANAGER_H__
