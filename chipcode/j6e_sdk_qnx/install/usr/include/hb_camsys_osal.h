/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/

#ifndef HB_COMM_OSAL_H_
#define HB_COMM_OSAL_H_ /*PRQA S 0603*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <devctl.h>
#include <pthread.h>

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#if defined(__linux__)
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#elif defined(__QNX__)
#define osal_ioctl(handle, cmd, data, size)					\
	({																															\
		int __ret, __ret_value = -1;                       					\
		__ret = devctl((handle), (cmd), (data), (size), &__ret_value);  \
		(__ret == EOK) ? __ret_value : __ret;							\
	})
#else
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#endif


typedef struct cam_waitqueue {
    pthread_mutex_t lock;
    pthread_cond_t cond;
} cam_waitqueue_t;

#define CAM_ERESTARTSYS 512

/**
 * @brief initialize wait queue
 *
 * @param[in] wq: waitqueue instance to be initialized
 */
static inline void cam_waitqueue_init(cam_waitqueue_t *wq)
{
	(void)pthread_mutex_init(&wq->lock, NULL);
	(void)pthread_cond_init(&wq->cond, NULL);
}

static inline void cam_waitqueue_deinit(cam_waitqueue_t *wq)
{
	(void)pthread_cond_destroy(&wq->cond);
	(void)pthread_mutex_destroy(&wq->lock);
}

/**
 * @brief wait for event and is interrruptibe by signal
 *
 * @param[in]         wq: osal_waitqueue_t, waitqueue instance
 * @param[in]  condition: bool expression for waking up
 *
 * @return = 0 normal wait or interrupted by signal,
 *         < 0 errno
 */
#define cam_wait_event_interruptible(wq, condition)	\
({														\
	int32_t ret = 0;									\
	do {												\
		if (condition)									\
			break;										\
														\
		(void)pthread_mutex_lock(&wq.lock); 			\
		ret = pthread_cond_wait(&wq.cond, &wq.lock);	\
		(void)pthread_mutex_unlock(&wq.lock);			\
	} while (0);										\
						\
	if (condition)		\
		ret = 0;		\
	else				\
		ret = -CAM_ERESTARTSYS; /* Align to linux ERESTARTSYS */	\
						\
	ret;				\
})


/**
 * @brief wake up a process in  waitqueue
 *
 * @param[in] wq: waitqueue instance
 */
static inline void cam_wake_up(cam_waitqueue_t *wq)
{
	(void)pthread_mutex_lock(&wq->lock);
	(void)pthread_cond_signal(&wq->cond);
	(void)pthread_mutex_unlock(&wq->lock);

}

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#ifdef __QNX__
#define CLOCK_MONOTONIC_RAW  CLOCK_MONOTONIC
#endif

#endif // HB_COMM_OSAL_H_
