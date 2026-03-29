/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_MUTEX_H__
#define __OSAL_QNX_MUTEX_H__

#include <pthread.h>
#include "osal_debug.h"

//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
typedef pthread_mutex_t osal_mutex_t;

/**
 * @brief initialize a mutex lock
 *
 * @param[in] lock: the mutex instance to be initialized
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void osal_mutex_init(osal_mutex_t *lock)
{
	int ret;
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	ret = pthread_mutex_init((pthread_mutex_t *)lock, NULL);
	if (ret != EOK) {
		osal_pr_err("osal_mutex_init failed, ret: %d\n", ret);
	}
}

/**
 * @brief lock a mutex lock, wait if the lock is on contention
 *
 * @param[in] lock: the mutex instance to operate
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void osal_mutex_lock(osal_mutex_t *lock)
{
	int ret;
	ret = pthread_mutex_lock((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_mutex_lock failed, ret: %d\n", ret);
	}
}

/**
 * @brief try lock a mutex lock, return
 *
 * @param[in] lock: the mutex instance to operate
 * @return 1 is the mutex is accquired, 0 on contention
 */
static inline int32_t osal_mutex_trylock(osal_mutex_t *lock)
{
	int ret;
	ret = pthread_mutex_trylock((pthread_mutex_t *)lock);
	if (ret == EOK)
		return 1;
	else
		return 0;
}

/**
 * @brief unlock a mutex lock
 *
 * @param[in] lock: the mutex instance to operate
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void osal_mutex_unlock(osal_mutex_t *lock)
{
	int ret;
	ret = pthread_mutex_unlock((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_mutex_unlock failed, ret: %d\n", ret);
	}
}

/**
 * @NO{S21E13C07U}
 * @ASIL{B}
 * @brief destroy a mutex lock
 *
 * @param[in] lock: the mutex instance to operate
 * @return 0 if success, negative if other errors
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline int32_t osal_mutex_destroy(osal_mutex_t *lock)
{
	int32_t ret;
	ret = pthread_mutex_destroy((pthread_mutex_t *)lock);
	if (ret != EOK)
		return (int32_t)-1 * ret;
	return 0;
}
#endif

