/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_SEMAPHORE_H__
#define __OSAL_QNX_SEMAPHORE_H__

#include <semaphore.h>
#include <errno.h>

typedef sem_t osal_sem_t;

/**
 * @brief init a semaphore
 *
 * @param[in]  sem: the semaphore instance to init
 * @param[in]  val: the semaphore instance to init
 */
static inline void osal_sema_init(osal_sem_t *sema, int32_t val)
{
	int ret;
	if (sema == NULL) {
		osal_pr_err("osal_sema_init: sema is NULL\n");
		return;
	}
	ret = sem_init((sem_t *)sema, 0, (unsigned int)val);
	if (ret == -1) {
		osal_pr_err("sem init failed, %s\n", strerror(errno));
	}
}

/**
 * @NO{S21E13C08U}
 * @ASIL{B}
 * @brief destroy a semaphore
 *
 * @param[in]  sem: the semaphore instance to destroy
 */
static inline void osal_sema_destroy(osal_sem_t *sema)
{
	int ret;
	if (sema == NULL) {
		osal_pr_err("osal_sema_destroy: sema is NULL\n");
		return;
	}
	ret = sem_destroy((sem_t *)sema);
	if (ret == -1) {
		osal_pr_err("sem_destroy failed, %s\n", strerror(errno));
	}
}

/**
 * @brief increase 1 to a semaphore and wakeup waiting process if it becomes 0
 *
 * @param[in]  sem: the semaphore instance to operate
 */
static inline void osal_sema_up(osal_sem_t *sema)
{
	int ret;
	ret = sem_post((sem_t *)sema);
	if (ret == -1) {
		osal_pr_err("sem post failed, %s\n", strerror(errno));
	}
}

/**
 * @brief decrease 1 to a semaphore if counter > 0, sleep if counter is 0.
 *        this interface is interruptible by signal
 *
 * @param[in]  sem: the semaphore instance to operate
 *
 * @retval      0: when success
 *         -EINTR: when interrupted by signal
 */
static inline int32_t osal_sema_down_interruptible(osal_sem_t *sema)
{
	int ret;

	ret = sem_wait((sem_t *)sema);
	if (ret == -1) {
		osal_pr_err("sem_wait error, %s\n", strerror(errno));
		ret = -errno;
	}

	return ret;
}

/**
 * @brief decrease 1 to a semaphore if counter > 0, sleep with timeout if counter is 0
 *
 * @param[in]     sem: the semaphore instance to operate
 * @param[in] time_ms: max time to sleep
 *
 * @retval      0: when success
 *         -EINTR: when interrupted by signal
 */
static inline int32_t osal_sema_down_timeout(osal_sem_t *sema, uint32_t time_ms)
{
	struct timespec tmp_timespec;
	int ret;

	clock_gettime(CLOCK_MONOTONIC, &tmp_timespec);
	tmp_timespec.tv_sec += ((long)time_ms) / 1000L;
	tmp_timespec.tv_nsec += (((long)time_ms) % 1000L) * 1000000L;

	if (tmp_timespec.tv_nsec >= 1000000000) {
		tmp_timespec.tv_nsec -= 1000000000;
		tmp_timespec.tv_sec ++;
	}

	ret = sem_timedwait_monotonic((sem_t *)sema, &tmp_timespec);
	if (ret == -1) {
		if (errno != ETIMEDOUT)
			osal_pr_err("sem_timedwait_monotonic error: %s\n", strerror(errno));
		ret = -errno;
	}

	return ret;
}

#endif
