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

static const uint32_t reserved_space = RESERVED_SPACE;
static const uint32_t buf_num = GDATA_LEN;

static char free_header[] = "free_header";
static char busy_header[] = "busy_header";
int32_t init_buf_manager_data(buf_manager_info_t *buf, uint32_t buf_size)
{
    int32_t ret = 0;
    uint32_t i = 0;
    struct buf_list_node *node = NULL;

    buf->buf_ready = 0;

    memcpy(buf->free.name, free_header, sizeof(free_header));
    memcpy(buf->busy.name, busy_header, sizeof(busy_header));
    ret = buf_list_init(&buf->busy);
    ret = buf_list_init(&buf->free);
    for (i = 0; i < buf_num; i++) {
        buf->data[i].ptr = malloc(buf_size + reserved_space);
        if (buf->data[i].ptr == NULL) {
            goto buf_malloc_failed;
        }
        node = &buf->node[i];
        node->p_user = &buf->data[i];
        buf->data[i].total_size = buf_size + reserved_space;
        buf->data[i].use_size = 0;
        buf->data[i].list_num = i;
        ret = buf_list_add_node(&buf->free, &node);
    }

    return ret;

buf_malloc_failed:
    buf_list_free(&buf->busy);
    buf_list_deinit(&buf->busy);
    buf_list_free(&buf->free);
    buf_list_deinit(&buf->free);

    for (i = 0; i < buf_num; i++) {
        if (buf->data[i].ptr != NULL) {
            free(buf->data[i].ptr);
            buf->data[i].ptr = NULL;
            buf->data[i].total_size = 0;
            buf->data[i].use_size = 0;
        }
    }

    return -1;
}

int32_t deinit_buf_manager_data(buf_manager_info_t *buf)
{
    uint32_t i = 0;

    buf_list_free(&buf->busy);
    buf_list_deinit(&buf->busy);
    buf_list_free(&buf->free);
    buf_list_deinit(&buf->free);

    for (i = 0; i < buf_num; i++) {
        if (buf->data[i].ptr != NULL) {
            free(buf->data[i].ptr);
            buf->data[i].ptr = NULL;
            buf->data[i].total_size = 0;
            buf->data[i].use_size = 0;
            buf->data[i].list_num = 0;
        }
    }

    return 0; 
}

int32_t get_buf_by_user(buf_manager_info_t *buf, data_info_t **list)
{
    int ret = -1;
    struct buf_list_node *node = NULL;

    if (get_list_length(&buf->busy) == 0) {
        // std::unique_lock<std::mutex> lk(mutex);
        // wready.wait(lk);
        // wready.wait_for(lk, 200ms);
    }

    if (get_list_length(&buf->busy) > 0) {
        ret = buf_list_remove_node(&buf->busy, &node);
        *list = (data_info_t *)node->p_user;
    }

    return ret;
}

int32_t free_buf_by_user(buf_manager_info_t *buf, data_info_t *list)
{
    int32_t ret = 0;
    struct buf_list_node *node = NULL;
    if (list == NULL) {
        return -1;
    }
    uint32_t c = list->list_num;

    if (c >= buf_num) {
        return -1;
    }

    node = &buf->node[c];
    ret = buf_list_add_node(&buf->free, &node);

    return ret;
}

int32_t get_buf_by_producer(buf_manager_info_t *buf, data_info_t **list)
{
    int32_t ret = -1;
    struct buf_list_node *node = NULL;
       
    if (get_list_length(&buf->free) > 0) {
        ret = buf_list_remove_node(&buf->free, &node);
        *list = (data_info_t *)node->p_user;
    }

    return ret;
}

int32_t set_buf_by_producer(buf_manager_info_t *buf, data_info_t *list)
{
    int32_t ret = 0;
    struct buf_list_node *node = NULL;
    if (list == NULL) {
        return -1;
    }
    uint32_t c = list->list_num;

    if (c >= buf_num) {
        return -1;
    }

    node = &buf->node[c];
    ret = buf_list_add_node(&buf->busy, &node);

    return ret;
}

int32_t free_buf_by_producer(buf_manager_info_t *buf, data_info_t *list)
{
    int32_t ret = 0;
    struct buf_list_node *node = NULL;
    if (list == NULL) {
        return -1;
    }
    uint32_t c = list->list_num;

    if (c >= buf_num) {
        return -1;
    }

    node = &buf->node[c];
    ret = buf_list_add_node(&buf->free, &node);

    return ret;
}

int32_t check_buf_size(data_info_t *list, uint32_t size)
{
    int32_t ret = 0;

    if (list == NULL) {
        return -1;
    }

    if (list->total_size >= size) {
        return 0;
    } else {
        if (list->ptr != NULL) {
            free(list->ptr);
            list->ptr = NULL;
            list->total_size = 0;
        }

        list->ptr = malloc(size + reserved_space);
        if (list->ptr == NULL) {
            return -1;
        }
        list->total_size = size + reserved_space;
    }

    return ret;
}
