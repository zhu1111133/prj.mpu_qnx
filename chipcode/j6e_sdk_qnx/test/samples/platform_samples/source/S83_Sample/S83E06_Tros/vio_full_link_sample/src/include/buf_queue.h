/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2024 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef VIO_TEST_BUF_QUEUE
#define VIO_TEST_BUF_QUEUE

#include <pthread.h>
#include "hb_vpm_data_info.h"
#include "hb_videostitch_interface.h"
#include "list.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef struct list_head queue_head;
#define QUEUE_DEPTH 32u

#define buf_ctl_en_lock(this)                    \
	do {                                     \
		pthread_mutex_lock(&this->lock); \
	} while (0)

#define buf_ctl_un_lock(this)                      \
	do {                                       \
		pthread_mutex_unlock(&this->lock); \
	} while (0)

typedef enum trans_state { FREE, READY, PROCESS, DONE, MAX_STATE } trans_state_e;

typedef struct queue_node_s {
	queue_head node;
	trans_state_e state;
	uint32_t node_id;
	union {
		hb_vio_buffer_t normal_buf;
		pym_buffer_v3_t pym_buf_v3;
		result_addr_t result_addr; //stitch dst buf
	};
} queue_node_t;

typedef struct buf_trans_control_s {
	VIO_DATA_TYPE_E data_type;
	uint32_t id;
	uint32_t node_num;
	queue_node_t *queue_nodes;
	uint32_t queued_count[MAX_STATE];
	queue_head buf_queue[MAX_STATE];
	pthread_mutex_t lock;
} buf_trans_controler;

buf_trans_controler *buf_trans_controler_init(uint32_t id, VIO_DATA_TYPE_E buf_type, uint32_t buf_num);
void buf_trans_controler_deinit(buf_trans_controler *ctl);
int push_queue(buf_trans_controler *ctl, queue_head *node, trans_state_e state);
queue_head *pop_queue(buf_trans_controler *ctl, trans_state_e state);
int trans_buf_queue(buf_trans_controler *ctl, queue_head *node, trans_state_e state);
int queue_flush_Alltofree(buf_trans_controler *ctl);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
