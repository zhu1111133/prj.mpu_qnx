//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_data_queue.c 
 *
 * @NO{S21E04C02U}
 * @ASIL{B}
 */
#include <stdlib.h>
#include <string.h>
#include "hb_mem_err.h"
#include "mem_data_queue.h"
#include "utils/mem_log.h"

#define TAG "[QUEUE]"

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief create a memory queue
 *
 * @param[in] item_count: item count
 * @param[in] item_size: item size
 *
 * @retval queue: succeed
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
mem_queue_t *queue_create(uint32_t item_count, uint32_t item_size)
{
	mem_queue_t *queue = NULL;

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	queue = (mem_queue_t *) malloc(sizeof(mem_queue_t));/* PRQA S 5118,2707 */
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Fail to allocate queue.\n",
			TAG, __FUNCTION__, __LINE__);
		return NULL;
	}
	(void)memset(queue, 0x00, sizeof(mem_queue_t));

	queue->size = item_count;
	queue->item_size = item_size;
	queue->count = 0;
	queue->front = 0;
	queue->rear = 0;
	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	queue->buffer = (uint8_t *) malloc((size_t)item_count * item_size);/* PRQA S 5118,2707 */
	if (queue->buffer == NULL) {
		(void)queue_destroy(queue);
		return NULL;
	}
	(void)memset(queue->buffer, 0x00, (size_t)item_count * item_size);

	(void)pthread_mutexattr_init(&queue->lock_attr);
	(void)pthread_mutexattr_setprotocol(&queue->lock_attr, PTHREAD_PRIO_INHERIT);

	if (pthread_mutex_init(&queue->lock, &queue->lock_attr) != 0) {
		MEMLOG(ERR, "%s <%s:%d> Fail to pthread_mutex_init(%s).\n",
			TAG, __FUNCTION__, __LINE__, strerror(errno));
		(void)queue_destroy(queue);
		return NULL;
	}

	return queue;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief destroy the memory queue
 *
 * @param[in] queue: the memory queue
 *
 * @retval "=0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t queue_destroy(mem_queue_t * queue)
{
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)pthread_mutex_destroy(&queue->lock);
	(void)pthread_mutexattr_destroy(&queue->lock_attr);

	if (queue->buffer != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(queue->buffer);/* PRQA S 5118 */
	}

	(void)memset(queue, 0x00, sizeof(*queue));
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(queue);/* PRQA S 5118 */

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief enqueue the data to the memory queue
 *
 * @param[in] queue: the memory queue
 * @param[in] data: the item data
 *
 * @retval "=0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t queue_enqueue(mem_queue_t * queue, void *data)
{
	uint8_t * ptr;
	uint32_t offset;

	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	if (data == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL data.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)pthread_mutex_lock(&queue->lock);
	/* mem_queue_t is full */
	if ((queue->count == queue->size) || (queue->buffer == NULL) ||
		(queue->size == 0U)) {
		(void)pthread_mutex_unlock(&queue->lock);
		MEMLOG(ERR, "%s <%s:%d> Fail to enqueue(count=%u, size=%u).\n",
			TAG, __FUNCTION__, __LINE__, queue->count, queue->size);
		return HB_MEM_ERR_INVALID_PARAMS;
	}
	offset = queue->rear * queue->item_size;

	ptr = &queue->buffer[offset];
	(void)memcpy((void *)ptr, data, queue->item_size);
	queue->rear++;
	queue->rear %= queue->size;
	queue->count++;
	(void)pthread_mutex_unlock(&queue->lock);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief dequeue the data from the memory queue
 *
 * @param[in] queue: the memory queue
 *
 * @retval data: succeed
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void *queue_dequeue(mem_queue_t * queue)
{
	void *data;
	uint32_t offset;

	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	(void)pthread_mutex_lock(&queue->lock);
	/* mem_queue_t is empty */
	if ((queue->count == 0U) || (queue->buffer == NULL)) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue count %d or buffer is null.\n", TAG, __FUNCTION__, __LINE__,
			queue->count);
		(void)pthread_mutex_unlock(&queue->lock);
		return NULL;
	}
	offset = queue->front * queue->item_size;
	data = (void *)&queue->buffer[offset];
	queue->front++;
	queue->front %= queue->size;
	queue->count--;
	(void)pthread_mutex_unlock(&queue->lock);

	return data;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief clear the memory queue
 *
 * @param[in] queue: the memory queue
 *
 * @retval "=0": succeed
 * @retval "HB_MEM_ERR_INVALID_PARAMS": invalid parameter
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t queue_flush(mem_queue_t * queue)
{
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return HB_MEM_ERR_INVALID_PARAMS;
	}

	(void)pthread_mutex_lock(&queue->lock);
	queue->count = 0;
	queue->front = 0;
	queue->rear = 0;
	(void)memset(queue->buffer, 0x00, (size_t)queue->size * queue->item_size);
	(void)pthread_mutex_unlock(&queue->lock);

	return 0;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief peek in front item from the memory queue
 *
 * @param[in] queue: the memory queue
 *
 * @retval temp: succeed
 * @retval "NULL": failed
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void *queue_peek(mem_queue_t * queue)
{
	uint32_t offset;
	void *temp;

	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return NULL;
	}

	(void)pthread_mutex_lock(&queue->lock);
	/* mem_queue_t is empty */
	if ((queue->count == 0U) || (queue->buffer == NULL)) {
		(void)pthread_mutex_unlock(&queue->lock);
		return NULL;
	}
	offset = queue->front * queue->item_size;
	temp = (void *)&queue->buffer[offset];
	(void)pthread_mutex_unlock(&queue->lock);

	return temp;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief get the item count in the memory queue
 *
 * @param[in] queue: the memory queue
 *
 * @retval "=0": item count = 0 or Invalid NULL queue
 * @retval ">0": item count
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint32_t queue_get_cnt(mem_queue_t * queue)
{
	uint32_t cnt;

	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	(void)pthread_mutex_lock(&queue->lock);
	cnt = queue->count;
	(void)pthread_mutex_unlock(&queue->lock);

	return cnt;
}

/**
 * @NO{S21E04C02U}
 * @ASIL{B}
 * @brief Determine whether the queue is full
 *
 * @param[in] queue: the memory queue
 *
 * @retval "=0": not full or Invalid NULL queue
 * @retval "=1": full
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t queue_is_full(mem_queue_t * queue)
{
	int32_t is_full;
	if (queue == NULL) {
		MEMLOG(ERR, "%s <%s:%d> Invalid NULL queue.\n", TAG, __FUNCTION__, __LINE__);
		return 0;
	}

	(void)pthread_mutex_lock(&queue->lock);
	is_full = (queue->count == queue->size) ? 1 : 0;
	(void)pthread_mutex_unlock(&queue->lock);

	return is_full;
}

