//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef HB_X2A_VIO_HB_VIO_BUFFER_MGR_H
#define HB_X2A_VIO_HB_VIO_BUFFER_MGR_H

#ifdef __cplusplus
extern "C" {
#endif

#include <semaphore.h>
#include "hb_vpm_interface.h"
#include "list.h"
//#include "ion.h"
#include "hb_utils.h"
#include "hb_mem_mgr.h"

#define ALIGN_WIDTH_16 16u /**< align width 16  @NO{S09E06C01U} */
#define UV_PLANE_SHIFT 2u /**< uv plane shift  @NO{S09E06C01U} */
#define BUF_CONSECUTIVE /**< buffer plane consecutive flag  @NO{S09E06C01U} */

typedef struct list_head queue_node;

/**
 * @enum mgr_lock_state
 * buffer manager lock state @NO{S09E06C01U}
 */

typedef enum mgr_lock_state { MGR_NO_LOCK = 0, MGR_LOCK } mgr_lock_state_e;

/**
 * @struct buf_offset_s
 * @brief Define the descriptor of buffer offset
 * @NO{S09E06C01U}
 */

typedef struct buf_offset_s {
	uint32_t width; /**< buffer width */
	uint32_t height; /**< buffer height */
	uint32_t stride_size; /**< buffer stride size */
	uint32_t offset[3]; /**< buffer offset */
} buf_offset_t;

/**
 * @struct buffer_node_s
 * @brief Define the descriptor of buffer node
 * @NO{S09E06C01U}
 */
typedef struct buffer_node_s {
	queue_node node; /**< buffer node */
	hb_vio_buffer_t vio_buf; /**< buffer struct entity */
} buf_node_t;

/**
 * @struct buffer_mgr_s
 * @brief Define the descriptor of buffer manager
 * @NO{S09E06C01U}
 */
typedef struct buffer_mgr_s {
	VIO_DATA_TYPE_E buffer_type; /**< buffer type */
	uint32_t pipeline_id; /**< pipeline id */
	uint32_t num_buffers; /**< numbers of buffer */
	void *buf_nodes; /**< buffer nodes */
	uint32_t queued_count[BUFFER_INVALID]; /**< buffer queued count */
	queue_node buffer_queue[BUFFER_INVALID]; /**< buffer queue node  */
	sem_t sem[BUFFER_INVALID]; /**< buffer control semaphore */
	pthread_mutex_t lock; /**< buffer manager operation lock */
	BOOL buffer_no_cached; /**< buffer cached flag */
} buffer_mgr_t;

int32_t buffer_mgr_buf_enqueue(buffer_mgr_t *this_mgr, queue_node *node, buffer_state_e state, mgr_lock_state_e lock);
queue_node *buffer_mgr_buf_dequeue(buffer_mgr_t *this_mgr, buffer_state_e state, mgr_lock_state_e lock);
int32_t buffer_mgr_trans_buffer(buffer_mgr_t *this_mgr, queue_node *node, buffer_state_e state, mgr_lock_state_e lock);
queue_node *buffer_mgr_peek_buffer(buffer_mgr_t *this_mgr, buffer_state_e state, mgr_lock_state_e lock);
queue_node *buffer_mgr_find_pop_buffer(buffer_mgr_t *this_mgr, buffer_state_e state, int32_t buf_index,
				       mgr_lock_state_e lock);
buffer_mgr_t *buffer_mgr_create(uint32_t pipeline_id, VIO_DATA_TYPE_E buffer_type);
void buffer_mgr_destroy(buffer_mgr_t *this_mgr); //no need return value for check
int32_t buffer_mgr_init(buffer_mgr_t *this_mgr, uint32_t buffer_num);
void buffer_mgr_deinit(buffer_mgr_t *this_mgr); //no need return value for check
int32_t buffer_mgr_ion_alloc(buffer_mgr_t *this_mgr, const void *img_info, int32_t format);
int32_t buffer_mgr_ion_free(const buffer_mgr_t *this_mgr);
int32_t vpm_hb_mem_alloc_phy(uint32_t size, int32_t *fd, uint32_t buf_type, char **vaddr, uint64_t *paddr,
			     BOOL no_cached);
int32_t vpm_hb_mem_buf_free(int32_t *fd, uint32_t size, char **addr);

int32_t buffer_mgr_ion_buffer_cache_invalid(uint64_t vaddr, uint64_t len);
int32_t buffer_mgr_ion_buffer_cache_flush(uint64_t vaddr, uint64_t len);
int32_t buffer_mgr_put_done_buf(buffer_mgr_t *mgr, const hb_vio_buffer_t *buf);

#ifdef __cplusplus
}
#endif


#endif //HB_X2A_VIO_HB_VIO_BUFFER_MGR_H
