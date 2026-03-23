/*
 * Copyright (c) 2019, Chips&Media
 * All rights reserved.
 * 
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 
 * 1. Redistributions of source code must retain the above copyright notice, this
 * list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 * this list of conditions and the following disclaimer in the documentation
 * and/or other materials provided with the distribution.
 * 
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "main_helper.h"
#define FILE_TAG "[QUEUE]"
Queue *Queue_Create(Uint32 itemCount, Uint32 itemSize)
{
	Queue *queue = NULL;

	if ((queue = (Queue *) osal_malloc(sizeof(Queue))) == NULL)
		return NULL;
	osal_memset(queue, 0x00, sizeof(*queue));
	queue->size = itemCount;
	queue->itemSize = itemSize;
	queue->count = 0;
	queue->front = 0;
	queue->rear = 0;
	queue->lock = NULL;
	queue->lock_attr = NULL;
	queue->buffer = (Uint8 *) osal_malloc(itemCount * itemSize);
	if (!queue->buffer) {
		Queue_Destroy(queue);
		return NULL;
	}
	osal_memset(queue->buffer, 0x00, itemCount * itemSize);

	return queue;
}

Queue *Queue_Create_With_Lock(Uint32 itemCount, Uint32 itemSize)
{
	Queue *queue = NULL;

	if ((queue = (Queue *) osal_malloc(sizeof(Queue))) == NULL)
		return NULL;
	osal_memset(queue, 0x00, sizeof(*queue));
	queue->size = itemCount;
	queue->itemSize = itemSize;
	queue->count = 0;
	queue->front = 0;
	queue->rear = 0;
	queue->buffer = (Uint8 *) osal_malloc(itemCount * itemSize);
	if (!queue->buffer) {
		Queue_Destroy(queue);
		queue = NULL;
		return queue;
	}
	osal_memset(queue->buffer, 0x00, itemCount * itemSize);

	queue->lock_attr = osal_mutex_attr_create();
	if (!queue->lock_attr) {
		Queue_Destroy(queue);
		queue = NULL;
		return queue;
	}

	queue->lock = osal_mutex_create_with_attr(queue->lock_attr);
	if (!queue->lock) {
		Queue_Destroy(queue);
		queue = NULL;
		return queue;
	}

	return queue;
}

void Queue_Destroy(Queue * queue)
{
	if (queue == NULL)
		return;

	if (queue->buffer)
		osal_free(queue->buffer);
	queue->buffer = NULL;
	if (queue->lock)
		osal_mutex_destroy(queue->lock);
	queue->lock = NULL;

	if (queue->lock_attr)
		osal_mutex_attr_destroy(queue->lock_attr);
	queue->lock_attr = NULL;

	osal_free(queue);
	queue = NULL;
}

BOOL Queue_Enqueue(Queue * queue, void *data)
{
	Uint8 *ptr;
	Uint32 offset;

	if (queue == NULL)
		return FALSE;
	if (data == NULL)
		return FALSE;

	if (queue->lock)
		osal_mutex_lock(queue->lock);

	/* Queue is full */
	if ((queue->count == queue->size) || (!queue->buffer)
	    || (queue->size <= 0)) {
		if (queue->lock)
			osal_mutex_unlock(queue->lock);
		//VLOG(ERR, "%s Failed to enqueue(count=%d, size=%d).\n", FILE_TAG, queue->count, queue->size);
		return FALSE;
	}
	offset = queue->rear * queue->itemSize;

	ptr = &queue->buffer[offset];
	osal_memcpy(ptr, data, queue->itemSize);
	queue->rear++;
	queue->rear %= queue->size;
	queue->count++;

	if (queue->lock)
		osal_mutex_unlock(queue->lock);

	return TRUE;
}

BOOL Queue_Enqueue_With_Dequeue_Lock(Queue * queue, void *data,
	void *dequeued)
{
	Uint8 *ptr;
	Uint32 offset;

	if (queue == NULL || (!queue->buffer)
		|| (queue->size <= 0))
		return FALSE;
	if (data == NULL)
		return FALSE;

	if (queue->lock)
		osal_mutex_lock(queue->lock);

	/* Queue is full */
	if (queue->count == queue->size) {
		offset = queue->front * queue->itemSize;
		osal_memcpy(dequeued, &queue->buffer[offset], queue->itemSize);
		queue->front++;
		queue->front %= queue->size;
		queue->count--;
	}
	offset = queue->rear * queue->itemSize;

	ptr = &queue->buffer[offset];
	osal_memcpy(ptr, data, queue->itemSize);
	queue->rear++;
	queue->rear %= queue->size;
	queue->count++;

	if (queue->lock)
		osal_mutex_unlock(queue->lock);

	return TRUE;
}

void *Queue_Dequeue(Queue * queue)
{
	void *data;
	Uint32 offset;

	if (queue == NULL)
		return NULL;

	if (queue->lock)
		osal_mutex_lock(queue->lock);

	/* Queue is empty */
	if ((queue->count == 0) || (!queue->buffer)) {
		if (queue->lock)
			osal_mutex_unlock(queue->lock);
		//VLOG(ERR, "Failed to dequeue(count=%d, size=%d).\n", queue->count, queue->size);
		return NULL;
	}
	offset = queue->front * queue->itemSize;
	data = (void *)&queue->buffer[offset];
	queue->front++;
	queue->front %= queue->size;
	queue->count--;

	if (queue->lock)
		osal_mutex_unlock(queue->lock);
	return data;
}

void Queue_Flush(Queue * queue)
{
	if (queue == NULL)
		return;
	if (queue->lock)
		osal_mutex_lock(queue->lock);
	queue->count = 0;
	queue->front = 0;
	queue->rear = 0;
	if (queue->lock)
		osal_mutex_unlock(queue->lock);
	return;
}

void *Queue_Peek(Queue * queue)
{
	Uint32 offset;
	void *temp;

	if (queue == NULL)
		return NULL;

	if (queue->lock)
		osal_mutex_lock(queue->lock);

	/* Queue is empty */
	if ((queue->count == 0) || (!queue->buffer)) {
		if (queue->lock)
			osal_mutex_unlock(queue->lock);
		return NULL;
	}
	offset = queue->front * queue->itemSize;
	temp = (void *)&queue->buffer[offset];

	if (queue->lock)
		osal_mutex_unlock(queue->lock);
	return temp;
}

Uint32 Queue_Get_Cnt(Queue * queue)
{
	Uint32 cnt;

	if (queue == NULL)
		return 0;
	if (queue->lock)
		osal_mutex_lock(queue->lock);
	cnt = queue->count;
	if (queue->lock)
		osal_mutex_unlock(queue->lock);
	return cnt;
}

BOOL Queue_IsFull(Queue * queue)
{
	if (queue == NULL) {
		return FALSE;
	}

	return (queue->count == queue->size);
}

Queue *Queue_Copy(Queue * dstQ, Queue * srcQ)
{
	Queue *queue = NULL;
	Uint32 bufferSize;

	if (dstQ == NULL) {
		if ((queue = (Queue *) osal_malloc(sizeof(Queue))) == NULL)
			return NULL;
		osal_memset((void *)queue, 0x00, sizeof(Queue));
	} else {
		queue = dstQ;
	}

	bufferSize = srcQ->size * srcQ->itemSize;
	queue->size = srcQ->size;
	queue->itemSize = srcQ->itemSize;
	queue->count = srcQ->count;
	queue->front = srcQ->front;
	queue->rear = srcQ->rear;
	if (queue->buffer) {
		osal_free(queue->buffer);
		queue->buffer = NULL;
	}
	queue->buffer = (Uint8 *) osal_malloc(bufferSize);
	if (queue->buffer) {
		osal_memcpy(queue->buffer, srcQ->buffer, bufferSize);
	} else {
		if (!dstQ) {
			osal_free(queue);
			queue = NULL;
		}
	}

	return queue;
}
