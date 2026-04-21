//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
/**
 * @file mem_data_queue.h
 *
 * @NO{S21E04C02I}
 * @ASIL{B}
 */
#ifndef HB_MEM_DATA_QUEUE_H
#define HB_MEM_DATA_QUEUE_H

#include <stdint.h>
#include <pthread.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * @enum queue_buffer_state_t
 * @brief Define the queue buffer state.
 * @NO{S21E04C02I}
 */
	typedef enum {
		QUEUE_BUFFER_STATE_FREE = 0,	/**< FREE indicates that the buffer is available to be dequeued.*/
		QUEUE_BUFFER_STATE_DEQUEUED = 1,	/**< DEQUEUED indicates that the buffer has been dequeued by the
											 * producer, but has not yet been queued or canceled.
											 */
		QUEUE_BUFFER_STATE_QUEUED = 2,	/**< QUEUED indicates that the buffer has been filled by the
										 * producer and queued for use by the consumer.
										 */
		QUEUE_BUFFER_STATE_REQUESTED = 3	/**< REQUESTE indicates that the buffer has been requestedd by the
											 * consumer.
											 */
	} queue_buffer_state_t;

/**
 * @struct mem_array_item_t
 * Define the memory array item.
 * @NO{S21E04C02I}
 */
	typedef struct mem_array_item_t {
		int32_t idx;	/**< the index in the array.*/
		queue_buffer_state_t state;	/**< the queue buffer state.*/
		uint8_t * buffer;	/**< the buffer address.*/
	} mem_array_item_t;

/**
 * @struct mem_array_item_t
 * Define the memory array.
 * @NO{S21E04C02I}
 */
	typedef struct mem_array_t {
		uint32_t count;		/**< the array length.*/
		uint32_t item_size;	/**< the array item size.*/
		mem_array_item_t * items;	/**< the arrat item pointer.*/
	} mem_array_t;

/**
 * @struct mem_array_item_t
 * Define the memory queue.
 * @NO{S21E04C02I}
 */
	typedef struct mem_queue_t {
		uint8_t*          buffer;		/**< the queue buffer.*/
		uint32_t          size;			/**< the queue size.*/
		uint32_t          item_size;	/**< the item size.*/
		uint32_t          count;		/**< the item number.*/
		uint32_t          front;		/**< the front item.*/
		uint32_t          rear;			/**< the back item.*/
		pthread_mutex_t    lock;		/**< the mutex lock for memory queue.*/
		pthread_mutexattr_t lock_attr;	/**< the attribute mutex lock.*/
	} mem_queue_t;

	mem_queue_t * queue_create(uint32_t item_count, uint32_t item_size);
	int32_t queue_destroy(mem_queue_t * queue);
	int32_t queue_enqueue(mem_queue_t * queue, void *data);
	void *queue_dequeue(mem_queue_t * queue);
	int32_t queue_flush(mem_queue_t * queue);
	void *queue_peek(mem_queue_t * queue);
	uint32_t queue_get_cnt(mem_queue_t * queue);
	int32_t queue_is_full(mem_queue_t * queue);

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* HB_MEM_DATA_QUEUE_H */
