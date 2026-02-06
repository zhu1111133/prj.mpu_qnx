/*
 * Copyright 2023, Horizon Robotics
 */
#ifndef __OSAL_QNX_WAIT_EVENT_H__
#define __OSAL_QNX_WAIT_EVENT_H__
#include <sys/iofunc.h>
typedef struct waitqueue {
    pthread_mutex_t lock;
    pthread_cond_t cond;
	iofunc_notify_t notify[3];
	iofunc_attr_t *attr;
} osal_waitqueue_t;

#define OSAL_ERESTARTSYS 512

/**
 * @brief initialize wait queue
 *
 * @param[in] wq: waitqueue instance to be initialized
 */
static inline void osal_waitqueue_init(osal_waitqueue_t *wq)
{
	pthread_condattr_t attr;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_05
	IOFUNC_NOTIFY_INIT(wq->notify);
	(void)pthread_mutex_init(&wq->lock, NULL);
	(void)pthread_condattr_init(&attr);
	(void)pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
	(void)pthread_cond_init(&wq->cond, &attr);
}

/**
 * @brief destroy a waitqueue
 *
 * @param[in] wq: waitqueue instance to be destroyed
 *
 * @return 0 on success, an error code on failure.
 */
static inline int32_t osal_waitqueue_destroy(osal_waitqueue_t *wq)
{
	int32_t ret = 0;

	ret = pthread_mutex_destroy(&wq->lock);
	if (ret != EOK) {
		osal_pr_err("osal_waitqueue_destroy failed, ret: %d\n", ret);
	}
	return -ret;
}


/**
 * @brief wait for event with condition
 *
 * @param[in]        wq: osal_waitqueue_t, waitqueue instance
 * @param[in] condition: bool expression for waking up
 */
#define osal_wait_event(wq, condition) 	\
do {                                    \
	int32_t _tmp_owe_ret = 0;							\
	if (condition)                      \
		break;                          \
										\
	(void)pthread_mutex_lock(&wq.lock);			\
	if (!(condition))							\
		_tmp_owe_ret = pthread_cond_wait(&wq.cond, &wq.lock);	\
	(void)pthread_mutex_unlock(&wq.lock);			\
	if (_tmp_owe_ret != 0) {											\
		osal_pr_debug("%s: pthread_cond_wait return %d\n", __func__, _tmp_owe_ret);	\
		break;												\
	}														\
} while(1);



/**
 * @brief wait for event and is interrruptibe by signal
 *
 * @param[in]         wq: osal_waitqueue_t, waitqueue instance
 * @param[in]  condition: bool expression for waking up
 *
 * @return = 0 normal wait or interrupted by signal,
 *         < 0 errno
 */
#define osal_wait_event_interruptible(wq, condition)	\
({														\
	int32_t _tmp_owei_ret = 0;									\
	do {												\
		if (condition)									\
			break;										\
														\
		(void)pthread_mutex_lock(&wq.lock); 			\
		if (!(condition))									\
			_tmp_owei_ret = pthread_cond_wait(&wq.cond, &wq.lock);	\
		(void)pthread_mutex_unlock(&wq.lock);			\
	} while (0);										\
						\
	if (condition)		\
		_tmp_owei_ret = 0;		\
	else				\
		_tmp_owei_ret = -OSAL_ERESTARTSYS; /* Align to linux ERESTARTSYS */	\
						\
	_tmp_owei_ret;				\
})



#define OSAL_CAL_TIMEOUT(tm_abs, timeout_ms)				\
	clock_gettime(CLOCK_MONOTONIC, &(tm_abs));				\
	(tm_abs).tv_sec += (timeout_ms) / 1000; 				\
	(tm_abs).tv_nsec += ((timeout_ms) % 1000) * 1000000;	\
	if ((tm_abs).tv_nsec > 1000000000) {					\
		(tm_abs).tv_nsec -= 1000000000;						\
		(tm_abs).tv_sec++;									\
	}

#define OSAL_CAL_LEFT(tm_abs, tm_abs2, tm_diff)				\
	clock_gettime(CLOCK_MONOTONIC, &(tm_abs));				\
	if ((tm_abs2).tv_nsec < (tm_abs).tv_nsec) {				\
		(tm_diff).tv_nsec = 1000000000 - ((tm_abs).tv_nsec - (tm_abs2).tv_nsec);	\
		(tm_diff).tv_sec = (tm_abs2).tv_sec - 1 - (tm_abs).tv_sec;				\
	} else {																	\
		(tm_diff).tv_nsec = (tm_abs2).tv_nsec - (tm_abs).tv_nsec; 				\
		(tm_diff).tv_sec = (tm_abs2).tv_sec - (tm_abs).tv_sec;					\
	}



/**
 * @brief wait for event with condition with timeout
 *
 * @param[in]         wq: osal_waitqueue_t, waitqueue instance
 * @param[in]  condition: bool expression for waking up
 * @param[in] timeout_ms: uint64_t, timeout time in microseconds
 *
 * @return = 0 when timeout while condition is false
 *         = 1 when timeout while condition is true
 *         > 1 the remaining time in milliseconds
 */
#define osal_wait_event_timeout(wq, condition, timeout_ms) 	\
({															\
	int64_t _tmp_owet_ret = (int64_t)timeout_ms;											\
	do {													\
		if (condition)										\
			break;											\
															\
		(void)pthread_mutex_lock(&wq.lock);				\
														\
		if (condition) {								\
			(void)pthread_mutex_unlock(&wq.lock);		\
			break;										\
		}												\
															\
		struct timespec tm_abs, tm_abs2, tm_diff;			\
		clock_gettime(CLOCK_MONOTONIC, &(tm_abs));			\
		OSAL_CAL_TIMEOUT(tm_abs2, timeout_ms);				\
																		\
		_tmp_owet_ret = pthread_cond_timedwait(&wq.cond, &wq.lock, &tm_abs2);	\
		if (_tmp_owet_ret == ETIMEDOUT) {											\
			if (condition)												\
				_tmp_owet_ret = 1;												\
			else														\
				_tmp_owet_ret = 0;												\
		} else if (_tmp_owet_ret == 0) {											\
			OSAL_CAL_LEFT(tm_abs, tm_abs2, tm_diff);					\
			_tmp_owet_ret = (tm_diff.tv_sec * 1000000000 + tm_diff.tv_nsec) / 1000000;			\
			_tmp_owet_ret = (_tmp_owet_ret > 1) ? _tmp_owet_ret : 1;													\
		} else {																		\
			osal_pr_debug("%s: pthread_cond_timedwait return %ld\n", __func__, _tmp_owet_ret);	\
			_tmp_owet_ret = -1;							\
		}										\
		(void)pthread_mutex_unlock(&wq.lock);	\
												\
		if (condition || (_tmp_owet_ret == 0))				\
			break;								\
	} while (1);								\
												\
	_tmp_owet_ret;										\
})


/**
 * @brief wait for event with condition with timeout and is interruptible
 *
 * @param[in]         wq: osal_waitqueue_t, waitqueue instance
 * @param[in]  condition: bool expression for waking up
 * @param[in] timeout_ms: timeout time in microseconds
 *
 * @return = 0 when timeout while condition is false
 *         = 1 when timeout while condition is true
 *         > 1 the remaining time in milliseconds while condition is true
 *         < 0 errno if interrupted while condition is false
 */
#define osal_wait_event_interruptible_timeout(wq, condition, timeout_ms)	\
({															\
	int64_t _tmp_oweit_ret = (int64_t)timeout_ms;			\
	do {													\
		if (condition)										\
			break;											\
															\
		(void)pthread_mutex_lock(&wq.lock);				\
														\
		if (condition) {								\
			(void)pthread_mutex_unlock(&wq.lock);		\
			break;										\
		}												\
															\
		struct timespec tm_abs;			\
		OSAL_CAL_TIMEOUT(tm_abs, timeout_ms);				\
																		\
		_tmp_oweit_ret = pthread_cond_timedwait(&wq.cond, &wq.lock, &tm_abs);		\
		if (_tmp_oweit_ret == ETIMEDOUT) {											\
			if (condition)												\
				_tmp_oweit_ret = 1;												\
			else														\
				_tmp_oweit_ret = 0;												\
		} else if (_tmp_oweit_ret == 0) {											\
			if (condition)														\
				_tmp_oweit_ret = 1;														\
			else																\
				_tmp_oweit_ret = -OSAL_ERESTARTSYS; /* Align to linux ERESTARTSYS */		\
		} else {																\
			osal_pr_debug("%s: pthread_cond_timedwait return %ld\n", __func__, _tmp_oweit_ret);	\
			_tmp_oweit_ret = -_tmp_oweit_ret;							\
		}										\
		(void)pthread_mutex_unlock(&wq.lock);	\
												\
	} while (0);								\
												\
	_tmp_oweit_ret;										\
})

/**
 * @brief wake up a process in  waitqueue
 *
 * @param[in] wq: waitqueue instance
 */
static inline void osal_wake_up(osal_waitqueue_t *wq)
{
	(void)pthread_mutex_lock(&wq->lock);

	(void)pthread_cond_signal(&wq->cond);

	(void)pthread_mutex_unlock(&wq->lock);

}
static inline void osal_wake_up_poll(osal_waitqueue_t *wq)
{
	iofunc_attr_lock(wq->attr);
	iofunc_notify_trigger(wq->notify, 1, IOFUNC_NOTIFY_INPUT);
	iofunc_attr_unlock(wq->attr);
}

static inline void osal_wake_up_all_poll(osal_waitqueue_t *wq)
{
	iofunc_notify_trigger(wq->notify, INT_MAX, IOFUNC_NOTIFY_INPUT);
}

/**
 * @brief wake up all processes in waitqueue
 *
 * @param[in] wq: waitqueue instance
 */
static inline void osal_wake_up_all(osal_waitqueue_t *wq)
{
	(void)pthread_mutex_lock(&wq->lock);

	(void)pthread_cond_broadcast(&wq->cond);

	(void)pthread_mutex_unlock(&wq->lock);
}

#endif
