#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <pthread.h>
#include "manager/list_func.h"
#include "manager/buf_manager.h"
#include "common/log_list.h"

int32_t init_receive_buf(buf_manager_info_t *receive_buf)
{
    int32_t ret = 0;

    ret = init_buf_manager_data(receive_buf, 1024);

    return ret;
}

int32_t deinit_receive_buf(buf_manager_info_t *receive_buf)
{
    uint32_t ret = 0;

    ret = deinit_buf_manager_data(receive_buf);

    return ret; 
}

int32_t get_free_receive_buf(buf_manager_info_t *receive_buf, data_info_t **list)
{
    int32_t ret = 0;

    ret = get_buf_by_producer(receive_buf, list);

    return ret;
}

int32_t set_free_receive_buf(buf_manager_info_t *receive_buf, data_info_t *list)
{
    int32_t ret = 0;

    ret = set_buf_by_producer(receive_buf, list);

    return ret;
}

int32_t backfill_free_receive_buf(buf_manager_info_t *receive_buf, data_info_t *list)
{
    int32_t ret = 0;

    ret = free_buf_by_producer(receive_buf, list);

    return ret;
}

int32_t get_busy_receive_buf(buf_manager_info_t *receive_buf, data_info_t **list)
{
    int32_t ret = 0;

    ret = get_buf_by_user(receive_buf, list);

    return ret;
}

int32_t set_busy_receive_buf(buf_manager_info_t *receive_buf, data_info_t *list)
{
    int32_t ret = 0;

    ret = free_buf_by_user(receive_buf, list);

    return ret;
}

int32_t check_receive_buf_size(data_info_t *list, uint32_t size)
{
    int32_t ret = 0;

    ret = check_buf_size(list, size);

    return ret;
}
