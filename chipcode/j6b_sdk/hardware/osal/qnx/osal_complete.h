/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_COMPLETE_H__
#define __OSAL_QNX_COMPLETE_H__

#include <pthread.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>

#undef ETIMEDOUT
#define ETIMEDOUT 260
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct completion {
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    uint32_t done;
} osal_complete_t;

/**
 * @brief initialise a complete
 *
 * @param[in] cmpl complete instance to be initialized
 *
 * @return 0 on success, an error code on failure.
 */
static inline int32_t osal_complete_init(osal_complete_t *cmpl)
{
	int32_t ret = 0;
	pthread_condattr_t attr;

	pthread_condattr_init(&attr);
	pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);

	ret = pthread_mutex_init(&cmpl->mutex, NULL);
	if (ret != 0)
		return ret;

	ret = pthread_cond_init(&cmpl->cond, &attr);
	if (ret != 0)
		return ret;

	cmpl->done = 0;

	return 0;
}

/**
 * @brief destroy a complete
 *
 * @param[in] cmpl complete instance to be destroyed
 *
 * @return 0 on success, an error code on failure.
 */
static inline int32_t osal_complete_destroy(osal_complete_t *cmpl)
{
	int32_t ret = 0;

	ret = pthread_mutex_destroy(&cmpl->mutex);
	if (ret != EOK) {
		osal_pr_err("osal_complete_destroy failed, ret: %d\n", ret);
	}

	return -ret;
}

/**
 * @brief reinitialise a complete, so it can be reused after interrupted or timeout
 *
 * @param[in] cmpl complete instance to be initialized
 *
 * @return 0 on success, an error code on failure.
 */
static inline int32_t osal_complete_reinit(osal_complete_t *cmpl)
{
	cmpl->done = 0;

	return 0;
}


/**
 * @brief deinit a complete
 *
 * @param[in] cmpl complete instance
 *
 * @return 0 on success, an error code on failure.
 */
static inline int32_t osal_complete_deinit(osal_complete_t *cmpl)
{
	return 0;
}

/**
 * @brief wait on a complete
 *
 * @param[in] cmpl complete instance
 *
 * @return 0 on success, an error code on failure.
 */
static inline int32_t osal_complete_wait_interruptible(osal_complete_t *cmpl)
{
    (void)pthread_mutex_lock(&cmpl->mutex);

    if (cmpl->done == 0U) {
        pthread_cond_wait(&cmpl->cond, &cmpl->mutex);
    }

	if (cmpl->done > 0U)
		cmpl->done--;

    (void)pthread_mutex_unlock(&cmpl->mutex);
	return 0;
}

/**
 * @brief wait a condition for timeout msecs
 *
 * @param[in] cmpl complete instance
 * @param[in] timeout wait for timeout in millseconds
 *
 * @return  -ERESTARTSYS if interrupted,
 *          0 if timed out,
 *          positive (at least 1, or number of msecs left till timeout) if completed.
 */
static inline int64_t osal_complete_wait_interruptible_timeout(osal_complete_t *cmpl, uint32_t timeout_ms)
{
	int ret = (int)timeout_ms;
    struct timespec timeout_abstime;

    (void)pthread_mutex_lock(&cmpl->mutex);

    clock_gettime(CLOCK_MONOTONIC, &timeout_abstime);
    timeout_abstime.tv_sec += ((long)timeout_ms) / 1000L;
    timeout_abstime.tv_nsec += (((long)timeout_ms) % 1000L) * 1000000L;

    if (timeout_abstime.tv_nsec >= 1000000000) {
        timeout_abstime.tv_nsec -= 1000000000;
        timeout_abstime.tv_sec ++;
    }

    if (cmpl->done == 0U) {
		ret = pthread_cond_timedwait(&cmpl->cond, &cmpl->mutex, &timeout_abstime);
        if (ret == ETIMEDOUT) {
            ret = 0;  // Return a negative error code indicating timeout
        } else if (ret == EOK) {
            ret = 1;
        } else {
            ret = -1 * ret;  // Return a negative error code for other errors
        }
    }

	if (cmpl->done > 0U)
		cmpl->done--;
    (void)pthread_mutex_unlock(&cmpl->mutex);

    return ret;
}

/**
 * @NO{S21E13C09U}
 * @ASIL{B}
 *
 * @brief wait a condition for timeout msecs, uninterruptible
 *
 * @param[in] cmpl complete instance
 * @param[in] timeout wait for timeout in millseconds
 *
 * @return  0 if timed out,
 *          positive (at least 1, or number of msecs left till timeout) if completed.
 *          negative if other errors
 */
static inline int64_t
osal_complete_wait_uninterruptible_timeout(osal_complete_t *cmpl,
					 uint32_t timeout_ms)
{
	int ret = (int)timeout_ms;
	struct timespec timeout_abstime;

	(void)pthread_mutex_lock(&cmpl->mutex);

	clock_gettime(CLOCK_MONOTONIC, &timeout_abstime);
	timeout_abstime.tv_sec += ((long)timeout_ms) / 1000L;
	timeout_abstime.tv_nsec += (((long)timeout_ms) % 1000L) * 1000000L;

	if (timeout_abstime.tv_nsec >= 1000000000) {
		timeout_abstime.tv_nsec -= 1000000000;
		timeout_abstime.tv_sec ++;
	}

	while (cmpl->done == 0U) {
		ret = pthread_cond_timedwait(&cmpl->cond, &cmpl->mutex, &timeout_abstime);
		if (ret == ETIMEDOUT) {
			ret = 0;
			break;
		} else if (ret == EOK) {
			ret = 1;
		} else {
			ret = -1 * ret;
			break;
		}
	}

	if (cmpl->done > 0U)
		cmpl->done--;
	(void)pthread_mutex_unlock(&cmpl->mutex);

	return ret;
}

/**
 * @brief wake up a process waiting on the completion object
 *
 * @param[in] cmpl complete instance
 */
static inline void osal_complete(osal_complete_t *cmpl)
{
   (void) pthread_mutex_lock(&cmpl->mutex);

	if (cmpl->done != UINT_MAX)
		cmpl->done++;
    (void)pthread_cond_signal(&cmpl->cond);

    (void)pthread_mutex_unlock(&cmpl->mutex);
}

static inline void osal_complete_all(osal_complete_t *cmpl)
{
    (void)pthread_mutex_lock(&cmpl->mutex);

    cmpl->done = 0;
    (void)pthread_cond_broadcast(&cmpl->cond);

    (void)pthread_mutex_unlock(&cmpl->mutex);
}


#endif
