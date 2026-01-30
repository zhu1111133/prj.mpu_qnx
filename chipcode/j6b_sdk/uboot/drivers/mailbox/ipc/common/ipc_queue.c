/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file ipc_queue.c
 *
 * @NO{S17E09C06U}
 * @ASIL{B}
 */

#include "ipc_os.h"

/**
 * @ASIL{B}
 * @brief removes element from queue
 *
 * @param[in] queue: queue pointer
 * @param[in] buf: pointer where to copy the removed element
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_queue_pop(struct ipc_queue *queue, void *buf)
{
	uint32_t write_idx; /* cache write index for thread-safety */
	uint32_t read_idx; /* cache read index for thread-safety */
	void *src;

	if ((queue == NULL) || (buf == NULL)) {
		ipc_err("invalid parameter\n");

		return -EINVAL;
	}

#ifdef IPC_UBOOT_DCACHE
	invalidate_dcache_range((unsigned long)(queue->pop_ring),
				(unsigned long)((unsigned long)(queue->pop_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_invalidate((const void *)queue->pop_ring, sizeof(struct ipc_ring));
#endif
	write_idx = queue->pop_ring->write_idx;

	/* read indexes of push/pop rings are swapped (interference freedom) */
	read_idx = queue->push_ring->read_idx;
	ipc_dbg("read_idx %d, write_idx %d\n", read_idx, write_idx);

	/* check if queue is empty */
	if (read_idx == write_idx) {
		ipc_dbg("no empty buffer: read_idx %d, write_idx %d\n", read_idx, write_idx);

		return -ENOBUFS;
	}

	/* copy queue element in buffer */
	src = &queue->pop_ring->data[read_idx * queue->elem_size];
	ipc_os_memcpy_fromio(buf, src, queue->elem_size);

	/* increment read index with wrap around */
	queue->push_ring->read_idx = (read_idx + 1u) % queue->elem_num;
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)(queue->push_ring),
			(unsigned long)((unsigned long)(queue->push_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)queue->push_ring, sizeof(struct ipc_ring));
#endif

	return 0;
}

/**
 * @ASIL{B}
 * @brief pushes element into the queue
 *
 * @param[in] queue: queue pointer
 * @param[in] buf: pointer to element to be pushed into the queue
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_queue_push(struct ipc_queue *queue, const void *buf)
{
	uint32_t write_idx; /* cache write index for thread-safety */
	uint32_t read_idx; /* cache read index for thread-safety */
	void *dst;

	if ((queue == NULL) || (buf == NULL)) {
		ipc_err("invalid parameter\n");

		return -EINVAL;
	}

#ifdef IPC_UBOOT_DCACHE
	invalidate_dcache_range((unsigned long)(queue->pop_ring),
				(unsigned long)((unsigned long)(queue->pop_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_invalidate((const void *)queue->pop_ring, sizeof(struct ipc_ring));
#endif
	write_idx = queue->push_ring->write_idx;

	/* read indexes of push/pop rings are swapped (interference freedom) */
	read_idx = queue->pop_ring->read_idx;

	/* check if queue is full ([write_idx + 1 == read_idx] because of sentinel) */
	if (((write_idx + 1u) % queue->elem_num) == read_idx) {
		ipc_dbg("no empty buffer, write_idx %d, read_idx %d\n", write_idx, read_idx);

		return -ENOMEM;
	}

	/* copy element from buffer in queue */
	dst = &queue->push_ring->data[write_idx * queue->elem_size];
	ipc_os_memcpy_toio(dst, buf, queue->elem_size);

	/* increment write index with wrap around */
	queue->push_ring->write_idx = (write_idx + 1u) % queue->elem_num;
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)(queue->push_ring),
			(unsigned long)((unsigned long)(queue->push_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)queue->push_ring, sizeof(struct ipc_ring));
#endif

	return 0;
}

/**
 * @ASIL{B}
 * @brief initializes queue and maps push/pop rings in memory
 *
 * @param[in] queue: queue pointer
 * @param[in] elem_num: number of elements in queue
 * @param[in] elem_size: element size in bytes (8-byte multiple)
 * @param[in] push_ring_addr: local addr where to map the push buffer ring
 * @param[in] pop_ring_addr: remote addr where to map the pop buffer ring
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ipc_queue_init(struct ipc_queue *queue,
		   uint16_t elem_num, uint16_t elem_size,
		   uint64_t push_ring_addr, uint64_t pop_ring_addr)
{
	if ((queue == NULL) || (push_ring_addr == 0UL) ||
		(pop_ring_addr == 0UL) || (elem_num == 0u) ||
		(elem_size == 0u) || ((elem_size % 8u) != 0u)) {
		ipc_err("invalid parameter\n");

		return -EINVAL;
	}

	/* add 1 sentinel element in queue for lock-free thread-safety */
	queue->elem_num = elem_num + 1u;
	queue->elem_size = elem_size;

	/* map and init push ring in local memory */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	queue->push_ring = (struct ipc_ring *) push_ring_addr;
	queue->push_ring->write_idx = 0;
	queue->push_ring->read_idx = 0;

	/* map pop ring in remote memory (init is done by remote) */
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	queue->pop_ring = (struct ipc_ring *) pop_ring_addr;
#ifdef IPC_UBOOT_DCACHE
	flush_dcache_range((unsigned long)(queue->push_ring),
			(unsigned long)((unsigned long)(queue->push_ring) + sizeof(struct ipc_ring)));
#elif defined(IPC_FREERTOS)
	osal_dma_cache_clean((const void *)queue->push_ring, sizeof(struct ipc_ring));
#endif

	return 0;
}
