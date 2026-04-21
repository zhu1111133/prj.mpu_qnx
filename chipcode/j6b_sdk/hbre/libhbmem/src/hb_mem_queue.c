//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file hb_mem_queue.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <stdlib.h>
#include <string.h>
#include "hb_mem_mgr.h"
#include "hb_mem_err.h"
#include "hb_mem_manager.h"
#include "utils/mem_log.h"
#include "utils/mem_tree_node.h"
#include "hb_mem_queue.h"

#define TAG "[MEM_QUEUE]"

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free queue manager structure
 *
 * @param[in] manager: queue manager structure
 *
 * @retval "0": succeed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_free_queue_mgr(mem_queue_mgr_t *manager)
{
	int32_t i;

	if (manager->free_queue != NULL) {
		(void)queue_destroy(manager->free_queue);
		manager->free_queue = NULL;
	}
	if (manager->queued_queue != NULL) {
		(void)queue_destroy(manager->queued_queue);
		manager->queued_queue = NULL;
	}

	if (manager->array.items != NULL) {
		for (i = 0; (uint32_t)i < manager->array.count; i++) {
			if (manager->array.items[i].buffer != NULL) {
				//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
				free(manager->array.items[i].buffer);/* PRQA S 5118,2721 */
				manager->array.items[i].buffer = NULL;
			}
		}
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(manager->array.items);/* PRQA S 5118 */
		manager->array.items = NULL;
	}

	(void)pthread_mutex_destroy(&manager->lock);
	(void)pthread_cond_destroy(&manager->freeq_cond);
	(void)pthread_cond_destroy(&manager->queuedq_cond);
	(void)pthread_condattr_destroy(&manager->cond_attr);
	(void)pthread_mutexattr_destroy(&manager->lock_attr);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(manager);/* PRQA S 5118 */

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief increase the queue manager ref count
 *
 * @param[in] manager: queue manager structure
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void mem_queue_inc_ref(mem_queue_mgr_t * manager)
{
	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
	} else {
		__sync_fetch_and_add(&manager->ref_cnt, 1);/* PRQA S 3335 */
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief decrease the queue manager ref count
 *
 * @param[in] manager: queue manager structure
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static inline void mem_queue_dec_ref(mem_queue_mgr_t * manager)
{
	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int32_t ref_cnt = __sync_sub_and_fetch(&manager->ref_cnt, 1);/* PRQA S 3335 */
		if (ref_cnt == 0) {
			MEMLOG(TRACE, "%s <%s:%d> Queue reference count is 0. Releasing queue!\n",
				TAG, __FUNCTION__, __LINE__);
			(void)mem_free_queue_mgr(manager);
		}
	}
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief init the lock resource in queue manager structure
 *
 * @param[in] queue_mgr: queue manager structure
 *
 * @retval "0": succeed
 * @retval "<0": Linux errno
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_init_lock_res(mem_queue_mgr_t *queue_mgr)
{
	int32_t ret = 0;

	(void)pthread_mutexattr_init(&queue_mgr->lock_attr);
	(void)pthread_mutexattr_setprotocol(&queue_mgr->lock_attr, PTHREAD_PRIO_INHERIT);
	(void)pthread_condattr_init(&queue_mgr->cond_attr);
	(void)pthread_condattr_setclock(&queue_mgr->cond_attr, CLOCK_MONOTONIC);

	if (pthread_mutex_init(&queue_mgr->lock, &queue_mgr->lock_attr) != 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_init(%s).\n",
			TAG, __FUNCTION__, __LINE__, strerror(ret));
		(void)pthread_condattr_destroy(&queue_mgr->cond_attr);
		(void)pthread_mutexattr_destroy(&queue_mgr->lock_attr);
		return -ret;
	}

	if (pthread_cond_init(&queue_mgr->freeq_cond, &queue_mgr->cond_attr)!= 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to pthread_cond_init(%s).\n",
			TAG, __FUNCTION__, __LINE__, strerror(ret));
		(void)pthread_mutex_destroy(&queue_mgr->lock);
		(void)pthread_condattr_destroy(&queue_mgr->cond_attr);
		(void)pthread_mutexattr_destroy(&queue_mgr->lock_attr);
		return -ret;
	}

	if (pthread_cond_init(&queue_mgr->queuedq_cond, &queue_mgr->cond_attr)!= 0) {
		ret = errno;
		MEMLOG(ERR, "%s <%s:%d> Fail to pthread_cond_init(%s).\n",
			TAG, __FUNCTION__, __LINE__, strerror(ret));
		(void)pthread_cond_destroy(&queue_mgr->freeq_cond);
		(void)pthread_mutex_destroy(&queue_mgr->lock);
		(void)pthread_condattr_destroy(&queue_mgr->cond_attr);
		(void)pthread_mutexattr_destroy(&queue_mgr->lock_attr);
		return -ret;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create free queue
 *
 * @param[in] queue_mgr: queue manager structure
 * @param[in] count: slot count
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_create_free_queue(mem_queue_mgr_t *queue_mgr,
				uint32_t count)
{
	int32_t ret = 0, i;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	queue_mgr->free_queue = queue_create(count, sizeof(mem_array_item_t));
	if (queue_mgr->free_queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate freeQ.\n", TAG, __FUNCTION__, __LINE__);
		(void)mem_free_queue_mgr(queue_mgr);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	for (i = 0; (uint32_t)i < count; i++) {
		ret = queue_enqueue(queue_mgr->free_queue, &queue_mgr->array.items[i]);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to queue freeQ.\n", TAG, __FUNCTION__, __LINE__);
			(void)mem_free_queue_mgr(queue_mgr);
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create queue manager structure
 *
 * @param[in] manager: pointer of queue manager structure
 * @param[in] count: slot count
 * @param[in] item_size: item size
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t mem_allocate_queue_mgr(mem_queue_mgr_t **manager,
				uint32_t count, uint32_t item_size)
{
	int32_t ret = 0, i;
	mem_queue_mgr_t *queue_mgr;
	mem_array_item_t * items;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	queue_mgr = (mem_queue_mgr_t *) malloc(sizeof(mem_queue_mgr_t));/* PRQA S 5118,2707 */
	if (queue_mgr == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate queue.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(queue_mgr, 0x00, sizeof(*queue_mgr));

	ret = mem_init_lock_res(queue_mgr);
	if (ret != 0) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(queue_mgr);/* PRQA S 5118 */
		return ret;
	}

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	items = malloc(count * sizeof(mem_array_item_t));/* PRQA S 5118,2707 */
	if (items == NULL) {
		(void)mem_free_queue_mgr(queue_mgr);
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate items.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	(void)memset(items, 0x00, count * sizeof(mem_array_item_t));
	for (i = 0; (uint32_t)i < count; i++) {
		items[i].idx = i;
		items[i].state = QUEUE_BUFFER_STATE_FREE;
		//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		items[i].buffer = (void *)malloc(item_size);/* PRQA S 5118 */
		if (items[i].buffer == NULL) {
			(void)mem_free_queue_mgr(queue_mgr);
			MEMLOG(ERR, "%s <%s:%d> Fail to allocate items.\n", TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_INSUFFICIENT_MEM;
		}
		(void)memset(items[i].buffer, 0x00, sizeof(*(items[i].buffer)));
	}
	queue_mgr->array.items = items;
	queue_mgr->array.count = count;
	queue_mgr->array.item_size = item_size;

	ret = mem_create_free_queue(queue_mgr, count);
	if (ret != 0) {
		return ret;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	queue_mgr->queued_queue = queue_create(count, sizeof(mem_array_item_t));
	if (queue_mgr->queued_queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate dequeueQ.\n", TAG, __FUNCTION__, __LINE__);
		(void)mem_free_queue_mgr(queue_mgr);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	*manager = queue_mgr;

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the memory queue.manager structure 
 *
 * @param[in] ctx: the module manager structure
 * @param[in] vaddr: virtual address
 *
 * @retval queue_mgr: succeed
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static mem_queue_mgr_t * mem_get_queue_mgr(mem_manager_ctx_t * ctx, uint64_t vaddr)
{
	mem_queue_mgr_t *queue_mgr;
	mem_tree_queue_node_t * node;

	(void)pthread_mutex_lock(&ctx->mem_queue_mutex);
	node = mem_search_queue_node_with_vaddr(&ctx->queue_node_tree, vaddr);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);
		/* silent log */
		return NULL;
	}
	queue_mgr = node->mgr;
	mem_queue_inc_ref(queue_mgr);
	(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);

	return queue_mgr;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief check the undynamic parameters
 *
 * @param[in] queue: the memory queue
 * @param[in] manager: the queue manager
 *
 * @retval "=0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_check_undynamic_params(hb_mem_buf_queue_t *queue, mem_queue_mgr_t *manager)
{
	int32_t ret;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_NOT_FOUND;
	} else if (queue->count != manager->array.count) {
		MEMLOG(ERR, "%s <%s:%d> Changed queue count %u. Should be %u.\n",
			TAG, __FUNCTION__, __LINE__, queue->count, manager->array.count);
	} else if (queue->item_size != manager->array.item_size) {
		MEMLOG(ERR, "%s <%s:%d> Changed queue item size %u. Should be %u.\n",
			TAG, __FUNCTION__, __LINE__, queue->item_size, manager->array.item_size);
	} else {
		ret = 0;
	}

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Create a memory queue.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] queue: hbmem buffer queue structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_create_buf_queue_locked(mem_manager_ctx_t * ctx, hb_mem_buf_queue_t *queue)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr = NULL;
	mem_tree_queue_node_t * node;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	ret = mem_allocate_queue_mgr(&queue_mgr, queue->count, queue->item_size);
	if ((ret != 0) || (queue_mgr == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate queue manager(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	queue_mgr->unique_id = (uint64_t)queue_mgr;

	ret = mem_create_queue_node(&node, (uint64_t)queue_mgr->unique_id, queue_mgr);
	if (ret != 0) {
		(void)mem_free_queue_mgr(queue_mgr);
		MEMLOG(ERR, "%s <%s:%d> Fail to create queue node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}

	(void)pthread_mutex_lock(&ctx->mem_queue_mutex);
	ret = mem_insert_queue_node(&ctx->queue_node_tree, node);
	if (ret != 0) {
		(void)mem_destroy_queue_node(node);
		(void)mem_free_queue_mgr(queue_mgr);
		(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to insert queue node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		return HB_MEM_ERR_INSUFFICIENT_MEM;
	}
	queue->unique_id = queue_mgr->unique_id;
	mem_queue_inc_ref(queue_mgr);
	(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Create a memory queue.
 *
 * @param[in] queue: hbmem buffer queue structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_INSUFFICIENT_MEM": out of memory
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_create_buf_queue(hb_mem_buf_queue_t *queue)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr;
	mem_manager_ctx_t * ctx;

	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_queue_mgr(ctx, queue->unique_id);
	if (queue_mgr == NULL) {
		ret = mem_try_create_buf_queue_locked(ctx, queue);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to create buffer queue(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}
	} else {
		ret = HB_MEM_ERR_QUEUE_ALREADY_EXIST;
		MEMLOG(ERR, "%s <%s:%d> Input queue has been created.\n", TAG, __FUNCTION__, __LINE__);
		mem_queue_dec_ref(queue_mgr);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Destroy the memory queue.
 *
 * @param[in] ctx: Memory management structure, including opening/dev/ion handle, etc
 * @param[in] queue: memory queue
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static mem_queue_mgr_t * mem_get_and_release_queue(mem_manager_ctx_t * ctx,
							hb_mem_buf_queue_t * queue)
{
	int32_t ret = 0;
	mem_queue_mgr_t * queue_mgr;
	mem_tree_queue_node_t * node;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	(void)pthread_mutex_lock(&ctx->mem_queue_mutex);
	node = mem_search_queue_node_with_vaddr(&ctx->queue_node_tree, queue->unique_id);
	if (node == NULL) {
		(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);
		MEMLOG(ERR, "%s <%s:%d> Fail to find queue.\n",
			TAG, __FUNCTION__, __LINE__);
		return NULL;
	}
	queue_mgr = node->mgr;

	ret = mem_check_undynamic_params(queue, queue_mgr);
	if (ret != 0) {
		(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);
		return NULL;
	}
	mem_queue_inc_ref(queue_mgr);

	ret = mem_erase_queue_node(&ctx->queue_node_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase queue node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	ret = mem_destroy_queue_node(node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}
	(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);

	return queue_mgr;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destory a memory queue.
 *
 * @param[in] manager: the queue manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_destroy_queue_locked(mem_queue_mgr_t * manager)
{
	int32_t ret = 0, destroyed = 0;
	mem_queue_mgr_t * queue_mgr = manager;

	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)pthread_mutex_lock(&queue_mgr->lock);
	if (queue_mgr->terminated == 0) {
		queue_mgr->terminated = 1;
		destroyed = 1;
		(void)pthread_cond_signal(&queue_mgr->freeq_cond);
		(void)pthread_cond_signal(&queue_mgr->queuedq_cond);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Queue 0x%llx has been terminated.\n",
			TAG, __FUNCTION__, __LINE__, queue_mgr->unique_id);
		ret = HB_MEM_ERR_QUEUE_DESTROYED;
	}
	(void)pthread_mutex_unlock(&queue_mgr->lock);

	if (destroyed == 1) {
		mem_queue_dec_ref(queue_mgr);
	}

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief destory a memory queue.
 *
 * @param[in] queue: memory queue
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_POOL_DESTROYED": Memory pool has been destroyed
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_destroy_buf_queue(hb_mem_buf_queue_t *queue)
{
	int32_t ret = 0;
	mem_queue_mgr_t * queue_mgr;
	mem_manager_ctx_t * ctx;

	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_and_release_queue(ctx, queue);
	ret = mem_try_destroy_queue_locked(queue_mgr);
	if (queue_mgr != NULL) {
		mem_queue_dec_ref(queue_mgr);
	}
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy buffer queue(ret=%d).\n",
			TAG, __FUNCTION__, __LINE__, ret);
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Producers obtain available slot information
 *
 * @param[in] manager: memory queue manager
 * @param[out] slot: Memory queue element index
 * @param[out] buf: Element information
 * @param[in] timeout: Timeout (ms)
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT": No slots available
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_dequeue_buf_locked(mem_queue_mgr_t * manager,
				int32_t *slot, void * buf, int64_t timeout)
{
	int32_t ret = 0, pthreadRet;
	mem_queue_mgr_t *queue_mgr = manager;
	mem_array_item_t * item;
	mem_array_item_t * array_item;
	void * item_buf;
	struct timespec monotime;
	pthread_mutex_t *queue_lock;
	uint32_t item_count;
	pthread_cond_t *freeq_cond_p;
	int32_t item_idx;

	if (timeout > 0) {
		(void)clock_gettime(CLOCK_MONOTONIC, &monotime);
		monotime.tv_sec += (timeout / 1000LL);
		monotime.tv_nsec += (timeout % 1000LL) * 1000LL * 1000LL;
		if (monotime.tv_nsec > 1000000000) {
			monotime.tv_sec += 1;
			monotime.tv_nsec -= 1000000000;
		}
	}

	queue_lock = &queue_mgr->lock;
	(void)pthread_mutex_lock(queue_lock);
	freeq_cond_p = &queue_mgr->freeq_cond;
	while (((item_buf = queue_dequeue(queue_mgr->free_queue)) == NULL) &&
		(queue_mgr->terminated == 0) && (timeout != 0)) {
		if (timeout < 0) {
			pthreadRet = pthread_cond_wait(freeq_cond_p,
							queue_lock);
		} else {
			pthreadRet = pthread_cond_timedwait(freeq_cond_p,
							queue_lock, &monotime);
		}

		if (pthreadRet != 0) {
			//MEMLOG(ERR, "%s <%s:%d> There is wrong during dequeuing input buffer.(errno=%d)\n",
			//	TAG, __FUNCTION__, __LINE__, pthreadRet);
			break;
		}
	}
	if (item_buf == NULL) {
		if (queue_mgr->terminated != 0) {
			MEMLOG(ERR, "%s <%s:%d> Queue has been destroyed!\n",
				TAG, __FUNCTION__, __LINE__);
			ret = HB_MEM_ERR_QUEUE_DESTROYED;
		} else if (timeout != 0) {
			ret = HB_MEM_ERR_TIMEOUT;
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to dequeue buffer for no available slot!\n",
				TAG, __FUNCTION__, __LINE__);
			ret = HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT;
		}
		(void)pthread_mutex_unlock(queue_lock);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	item = (mem_array_item_t *) item_buf;
	item_count = queue_mgr->array.count;
	item_idx = item->idx;
	if ((item->state != QUEUE_BUFFER_STATE_FREE) || (item_idx < 0) ||
		((uint32_t)item_idx >= item_count)) {
		(void)pthread_mutex_unlock(queue_lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(Should be %d) or idx=%d(Should be [%d, %d)) "
			"for dequeue operation.\n",
			TAG, __FUNCTION__, __LINE__, item->state, QUEUE_BUFFER_STATE_FREE,
			item_idx, 0, item_count);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}

	array_item = &queue_mgr->array.items[item_idx];
	if (array_item->state != QUEUE_BUFFER_STATE_FREE) {
		(void)pthread_mutex_unlock(queue_lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(%d) for dequeue operation.\n",
			TAG, __FUNCTION__, __LINE__, array_item->state, QUEUE_BUFFER_STATE_DEQUEUED);
		return HB_MEM_ERR_UNKNOWN;
	}
	array_item->state = QUEUE_BUFFER_STATE_DEQUEUED;
	*slot = item_idx;
	(void)memcpy(buf, (void *)array_item->buffer, queue_mgr->array.item_size);
	(void)pthread_mutex_unlock(queue_lock);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Producers obtain available slot information
 *
 * @param[in] queue: memory queue
 * @param[out] slot: Memory queue element index
 * @param[out] buf: Element information
 * @param[in] timeout: Timeout (ms)
					   range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT": No slots available
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_dequeue_buf(hb_mem_buf_queue_t * queue, int32_t *slot,
			void * buf, int64_t timeout)
{
	int32_t ret = 0;
	mem_queue_mgr_t *queue_mgr;
	mem_manager_ctx_t * ctx;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (slot == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL slot.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n",
			TAG, __FUNCTION__, __LINE__);
	} else {
		ret  =0;
	}
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_queue_mgr(ctx, queue->unique_id);
	if (queue_mgr != NULL) {
		ret = mem_check_undynamic_params(queue, queue_mgr);
		if (ret == 0) {
			ret = mem_try_dequeue_buf_locked(queue_mgr, slot, buf, timeout);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to dequeue buffer queue(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}

		mem_queue_dec_ref(queue_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief The producer fills in the element information and queues it into the slot
 *
 * @param[in] manager: memory queue manager
 * @param[in] slot: Memory queue element index
 * @param[in] buf: Element information
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_queue_buf_locked(mem_queue_mgr_t * manager,
				int32_t slot, const void * buf)
{
	int32_t ret = 0;
	mem_queue_mgr_t *queue_mgr = manager;
	mem_array_item_t * array_item;

	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	(void)pthread_mutex_lock(&queue_mgr->lock);
	if ((slot < 0) || ((uint32_t)slot >= queue_mgr->array.count)) {
		(void)pthread_mutex_unlock(&queue_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer slot %d for queue operation. "
			"Should be [%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, slot, 0, queue_mgr->array.count);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}
	if (queue_mgr->array.items[slot].state != QUEUE_BUFFER_STATE_DEQUEUED) {
		(void)pthread_mutex_unlock(&queue_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(Should be %d) for queue operation.\n",
			TAG, __FUNCTION__, __LINE__,
			queue_mgr->array.items[slot].state, QUEUE_BUFFER_STATE_DEQUEUED);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}
	if (queue_mgr->terminated == 0) {
		array_item = &queue_mgr->array.items[slot];
		array_item->state = QUEUE_BUFFER_STATE_QUEUED;
		(void)memcpy((void *)array_item->buffer, buf, queue_mgr->array.item_size);
		ret = queue_enqueue(queue_mgr->queued_queue, array_item);
		if (ret != 0) {
			(void)pthread_mutex_unlock(&queue_mgr->lock);
			MEMLOG(ERR, "%s <%s:%d> Fail to enqueue buffer.\n", TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_UNKNOWN;
		}
		(void)pthread_cond_signal(&queue_mgr->queuedq_cond);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Queue has been destroyed!\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_DESTROYED;
	}
	(void)pthread_mutex_unlock(&queue_mgr->lock);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief The producer fills in the element information and queues it into the slot
 *
 * @param[in] queue: memory queue
 * @param[in] slot: Memory queue element index
					range: [0, ); default: 0
 * @param[in] buf: Element information
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_queue_buf(hb_mem_buf_queue_t * queue, int32_t slot, const void * buf)
{
	int32_t ret = 0;
	mem_queue_mgr_t *queue_mgr;
	mem_manager_ctx_t * ctx;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (slot < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid slot %d. Should be [0, ).\n", TAG, __FUNCTION__, __LINE__, slot);
	} else if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n",
			TAG, __FUNCTION__, __LINE__);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_queue_mgr(ctx, queue->unique_id);
	if (queue_mgr != NULL) {
		ret = mem_check_undynamic_params(queue, queue_mgr);
		if (ret == 0) {
			ret = mem_try_queue_buf_locked(queue_mgr, slot, buf);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to queue buffer queue(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}

		mem_queue_dec_ref(queue_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief The consumer obtains the element information of the producer from the queue
 *
 * @param[in] manager: memory queue manager
 * @param[out] slot: Memory queue element index
 * @param[out] buf: Element information
 * @param[in] timeout: Timeout (ms)
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT": No slots available
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_request_buf_locked(mem_queue_mgr_t * manager,
				int32_t *slot, void * buf, int64_t timeout)
{
	int32_t ret = 0, pthreadRet;
	mem_queue_mgr_t *queue_mgr = manager;
	mem_array_item_t * item;
	mem_array_item_t * array_item;
	void * item_buf;
	struct timespec monotime;
	pthread_mutex_t *queue_lock;
	uint32_t item_count;
	pthread_cond_t *queuedq_cond_p;

	if (timeout > 0) {
		(void)clock_gettime(CLOCK_MONOTONIC, &monotime);
		monotime.tv_sec += (timeout / 1000LL);
		monotime.tv_nsec += (timeout % 1000LL) * 1000LL * 1000LL;
		if (monotime.tv_nsec > 1000000000) {
			monotime.tv_sec += 1;
			monotime.tv_nsec -= 1000000000;
		}
	}

	queue_lock = &queue_mgr->lock;
	(void)pthread_mutex_lock(queue_lock);
	queuedq_cond_p = &queue_mgr->queuedq_cond;
	while (((item_buf = queue_dequeue(queue_mgr->queued_queue)) == NULL) &&
		(queue_mgr->terminated == 0) && (timeout != 0)) {
		if (timeout < 0) {
			pthreadRet = pthread_cond_wait(queuedq_cond_p,
							queue_lock);
		} else {
			pthreadRet = pthread_cond_timedwait(queuedq_cond_p,
							queue_lock, &monotime);
		}

		if (pthreadRet != 0) {
			//MEMLOG(ERR, "%s <%s:%d> There is wrong during request input buffer.(errno=%d)\n",
			//	TAG, __FUNCTION__, __LINE__, pthreadRet);
			break;
		}
	}
	if (item_buf == NULL) {
		if (queue_mgr->terminated != 0) {
			MEMLOG(ERR, "%s <%s:%d> Queue has been destroyed!\n",
				TAG, __FUNCTION__, __LINE__);
			ret = HB_MEM_ERR_QUEUE_DESTROYED;
		} else if (timeout != 0) {
			ret = HB_MEM_ERR_TIMEOUT;
		} else {
			MEMLOG(ERR, "%s <%s:%d> Fail to request buffer for no available slot!\n",
				TAG, __FUNCTION__, __LINE__);
			ret = HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT;
		}
		(void)pthread_mutex_unlock(queue_lock);
		return ret;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	item = (mem_array_item_t *) item_buf;
	item_count = queue_mgr->array.count;
	if ((item->state != QUEUE_BUFFER_STATE_QUEUED) || (item->idx < 0) ||
		((uint32_t)item->idx >= item_count)) {
		(void)pthread_mutex_unlock(queue_lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(Should be %d) or idx=%d(Should be [%d, %d)) "
			"for dequeue operation.\n",
			TAG, __FUNCTION__, __LINE__, item->state, QUEUE_BUFFER_STATE_QUEUED,
			item->idx, 0, item_count);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}

	array_item = &queue_mgr->array.items[item->idx];
	if (array_item->state != QUEUE_BUFFER_STATE_QUEUED) {
		(void)pthread_mutex_unlock(queue_lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(%d) for dequeue operation.\n",
			TAG, __FUNCTION__, __LINE__,
			array_item->state, QUEUE_BUFFER_STATE_DEQUEUED);
		return HB_MEM_ERR_UNKNOWN;
	}
	array_item->state = QUEUE_BUFFER_STATE_REQUESTED;
	*slot = item->idx;
	(void)memcpy(buf, (void *)array_item->buffer, queue_mgr->array.item_size);
	(void)pthread_mutex_unlock(queue_lock);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief The consumer obtains the element information of the producer from the queue
 *
 * @param[in] queue: memory queue
 * @param[out] slot: Memory queue element index
 * @param[out] buf: Element information
 * @param[in] timeout: Timeout (ms)
					   range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_NO_AVAILABLE_SLOT": No slots available
 * @retval "HB_MEM_ERR_TIMEOUT": Wait timeout
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_request_buf(hb_mem_buf_queue_t * queue, int32_t *slot,
			void * buf, int64_t timeout)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr;
	mem_manager_ctx_t * ctx;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (slot == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL slot.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (buf == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL buf.\n",
			TAG, __FUNCTION__, __LINE__);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_queue_mgr(ctx, queue->unique_id);
	if (queue_mgr != NULL) {
		ret = mem_check_undynamic_params(queue, queue_mgr);
		if (ret == 0) {
			ret = mem_try_request_buf_locked(queue_mgr, slot, buf, timeout);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to request buffer queue(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}

		mem_queue_dec_ref(queue_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Consumer releases the used element index.
 *
 * @param[in] manager: memory queue manager
 * @param[in] slot: Memory queue element index
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_release_buf_locked(mem_queue_mgr_t * manager,
				int32_t slot)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr = manager;
	mem_array_item_t * array_item;

	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	(void)pthread_mutex_lock(&queue_mgr->lock);
	if ((slot < 0) || ((uint32_t)slot >= queue_mgr->array.count)) {
		(void)pthread_mutex_unlock(&queue_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer slot %d for release operation. "
			"Should be [%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, slot, 0, queue_mgr->array.count);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}
	if (queue_mgr->array.items[slot].state != QUEUE_BUFFER_STATE_REQUESTED) {
		(void)pthread_mutex_unlock(&queue_mgr->lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(Should be %d) for queue operation.\n",
			TAG, __FUNCTION__, __LINE__,
			queue_mgr->array.items[slot].state, QUEUE_BUFFER_STATE_REQUESTED);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}

	if (queue_mgr->terminated == 0) {
		array_item = &queue_mgr->array.items[slot];
		array_item->state = QUEUE_BUFFER_STATE_FREE;
		ret = queue_enqueue(queue_mgr->free_queue, array_item);
		if (ret != 0) {
			(void)pthread_mutex_unlock(&queue_mgr->lock);
			MEMLOG(ERR, "%s <%s:%d> Fail to enqueue buffer.\n",
				TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_UNKNOWN;
		}
		(void)pthread_cond_signal(&queue_mgr->freeq_cond);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Queue has been destroyed!\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_DESTROYED;
	}
	(void)pthread_mutex_unlock(&queue_mgr->lock);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief Consumer releases the used element index.
 *
 * @param[in] queue: memory queue
 * @param[in] slot: Memory queue element index
					range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_release_buf(hb_mem_buf_queue_t * queue, int32_t slot)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr;
	mem_manager_ctx_t * ctx;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (slot < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid slot %d. Should be [0, ).\n", TAG, __FUNCTION__, __LINE__, slot);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_queue_mgr(ctx, queue->unique_id);
	if (queue_mgr != NULL) {
		ret = mem_check_undynamic_params(queue, queue_mgr);
		if (ret == 0) {
			ret = mem_try_release_buf_locked(queue_mgr, slot);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to release buffer queue(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}

		mem_queue_dec_ref(queue_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief The producer cancels the slot obtained by exiting the queue or the consumer cancels the requested slot information.
 *
 * @param[in] manager: memory queue manager
 * @param[in] slot: Memory queue element index
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t mem_try_cancel_buf_locked(mem_queue_mgr_t * manager,
				int32_t slot)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr = manager;
	mem_array_item_t * array_item;
	mem_queue_t *active_queue;
	pthread_mutex_t *queue_lock;
	queue_buffer_state_t qbuffer_state;

	if (manager == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	queue_lock = &queue_mgr->lock;
	(void)pthread_mutex_lock(queue_lock);
	if ((slot < 0) || ((uint32_t)slot >= queue_mgr->array.count)) {
		(void)pthread_mutex_unlock(queue_lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid buffer slot %d for cancel operation. "
			"Should be [%d, %d).\n",
			TAG, __FUNCTION__, __LINE__, slot, 0, queue_mgr->array.count);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}
	qbuffer_state = queue_mgr->array.items[slot].state;
	if ((qbuffer_state != QUEUE_BUFFER_STATE_DEQUEUED) &&
		(qbuffer_state != QUEUE_BUFFER_STATE_REQUESTED)) {
		(void)pthread_mutex_unlock(queue_lock);
		MEMLOG(ERR, "%s <%s:%d> Invalid item state=%d(Should be %d or %d) for cancel operation.\n",
			TAG, __FUNCTION__, __LINE__, qbuffer_state,
			QUEUE_BUFFER_STATE_DEQUEUED, QUEUE_BUFFER_STATE_REQUESTED);
		return HB_MEM_ERR_QUEUE_WRONG_SLOT;
	}

	if (queue_mgr->terminated == 0) {
		array_item = &queue_mgr->array.items[slot];
		if (array_item->state == QUEUE_BUFFER_STATE_DEQUEUED) {
			array_item->state = QUEUE_BUFFER_STATE_FREE;
			active_queue = queue_mgr->free_queue;
		} else {
			array_item->state = QUEUE_BUFFER_STATE_QUEUED;
			active_queue = queue_mgr->queued_queue;
		}
		ret = queue_enqueue(active_queue, array_item);
		if (ret != 0) {
			(void)pthread_mutex_unlock(queue_lock);
			MEMLOG(ERR, "%s <%s:%d> Fail to enqueue buffer.\n", TAG, __FUNCTION__, __LINE__);
			return HB_MEM_ERR_UNKNOWN;
		}
		if (array_item->state == QUEUE_BUFFER_STATE_FREE) {
			(void)pthread_cond_signal(&queue_mgr->freeq_cond);
		} else {
			(void)pthread_cond_signal(&queue_mgr->queuedq_cond);
		}
	} else {
		MEMLOG(ERR, "%s <%s:%d> Queue has been destroyed!\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_DESTROYED;
	}
	(void)pthread_mutex_unlock(queue_lock);

	return ret;
}

/**
 * @NO{S21E04C02I}
 * @ASIL{B}
 * @brief The producer cancels the slot obtained by exiting the queue or the consumer cancels the requested slot information.
 *
 * @param[in] queue: memory queue
 * @param[in] slot: Memory queue element index
					range: [0, ); default: 0
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: XJ3/J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_mem_cancel_buf(hb_mem_buf_queue_t * queue, int32_t slot)
{
	int32_t ret;
	mem_queue_mgr_t *queue_mgr;
	mem_manager_ctx_t * ctx;

	ret = HB_MEM_ERR_INVALID_PARAMS;
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n",
			TAG, __FUNCTION__, __LINE__);
	} else if (queue->count == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue count 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (queue->item_size == 0U) {
		MEMLOG(ERR, "%s <%s:%d> Invalid queue item size 0.\n", TAG, __FUNCTION__, __LINE__);
	} else if (slot < 0) {
		MEMLOG(ERR, "%s <%s:%d> Invalid slot %d. Should be [0, ).\n", TAG, __FUNCTION__, __LINE__, slot);
	} else {
		ret = 0;
	}
	if (ret != 0) {
		return ret;
	}

	ctx = mem_manager_get_ctx();
	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}

	queue_mgr = mem_get_queue_mgr(ctx, queue->unique_id);
	if (queue_mgr != NULL) {
		ret = mem_check_undynamic_params(queue, queue_mgr);
		if (ret == 0) {
			ret = mem_try_cancel_buf_locked(queue_mgr, slot);
		}
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to cancel buffer queue(ret=%d).\n",
				TAG, __FUNCTION__, __LINE__, ret);
		}

		mem_queue_dec_ref(queue_mgr);
	} else {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL manager.\n",
			TAG, __FUNCTION__, __LINE__);
		ret = HB_MEM_ERR_QUEUE_NOT_FOUND;
	}

	mem_manager_dec_ref(ctx);

	return ret;
}

// should be used with lock
/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief release and fetch the queue manager node in rbtree of ctx.
 *
 * @param[in] ctx: the module manager structure
 * @param[in] rb_nd: the rbtree node
 *
 * @retval queue_mgr: succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static mem_queue_mgr_t * mem_release_and_fetch_queue(mem_manager_ctx_t * ctx,
							struct hbmem_rb_node * rb_nd)
{
	int32_t ret = 0;
	mem_tree_queue_node_t *node = NULL;
	mem_queue_mgr_t * queue_mgr;
	char mem_err_str[HB_MEM_ERR_MAX_STR_SIZE];

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	node = container_of(rb_nd, mem_tree_queue_node_t, node);/* PRQA S 2810,0311,3305 */
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free queue 0x%llx.\n",
			TAG, __FUNCTION__, __LINE__, node->vaddr);
	}
#endif

	queue_mgr = node->mgr;
	mem_queue_inc_ref(queue_mgr);

	ret = mem_erase_queue_node(&ctx->queue_node_tree, node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to erase queue node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	ret = mem_destroy_queue_node(node);
	if (ret != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to destroy memory node(%s).\n",
			TAG, __FUNCTION__, __LINE__,
			hb_mem_make_error_string(ret, mem_err_str,
			sizeof(mem_err_str)/sizeof(mem_err_str[0])));
		//return ret;
	}

	return queue_mgr;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief free the memory queue manager rbtree in ctx.
 *
 * @param[in] ctx: the module manager structure
 *
 * @retval "0": succeed
 * @retval "HB_MEM_ERR_MODULE_NOT_FOUND": The memory module is not open
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 * @retval "HB_MEM_ERR_QUEUE_NOT_FOUND": Unable to find the specified queue
 * @retval "HB_MEM_ERR_QUEUE_DESTROYED": The queue has been destroyed
 * @retval "HB_MEM_ERR_QUEUE_WRONG_SLOT":slot error
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_mem_free_mem_queue_tree(mem_manager_ctx_t * ctx)
{
	int32_t ret = 0, count = 0;
	struct hbmem_rb_node *rb_nd;
	mem_queue_mgr_t * queue_mgr;

	if (ctx == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Memory module is not found.\n",
			TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_MODULE_NOT_FOUND;
	}
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		MEMLOG(TRACE, "%s <%s:%d> Try to free queue node tree.\n",
			TAG, __FUNCTION__, __LINE__);
	}
#endif

	(void)pthread_mutex_lock(&ctx->mem_queue_mutex);
	while ((rb_nd = hbmem_rb_first(&ctx->queue_node_tree)) != NULL) {
		count++;
		queue_mgr = mem_release_and_fetch_queue(ctx, rb_nd);
#ifdef CONFIG_HBMEM_DEBUG
		if (ctx->debug != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Try to free queue manager unique id 0x%llx.\n",
				TAG, __FUNCTION__, __LINE__,
				(queue_mgr != NULL) ? queue_mgr->unique_id : 0ULL);
		}
#endif
		ret = mem_try_destroy_queue_locked(queue_mgr);
		if (ret != 0) {
			MEMLOG(ERR, "%s <%s:%d> Fail to destroy queue manager(0x%llx).\n",
				TAG, __FUNCTION__, __LINE__, (queue_mgr != NULL) ? queue_mgr->unique_id : 0ULL);
		}
		if (queue_mgr != NULL) {
			mem_queue_dec_ref(queue_mgr);
		}
	}
	(void)pthread_mutex_unlock(&ctx->mem_queue_mutex);
#ifdef CONFIG_HBMEM_DEBUG
	if (ctx->debug != 0) {
		if (count != 0) {
			MEMLOG(TRACE, "%s <%s:%d> Free queue tree member %d.\n",
				TAG, __FUNCTION__, __LINE__, count);
		}
	}
#endif

	return 0;
}

