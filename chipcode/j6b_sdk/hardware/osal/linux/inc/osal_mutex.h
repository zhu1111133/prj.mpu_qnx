/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_MUTEX_H__
#define __OSAL_MUTEX_H__

#include <linux/mutex.h>

typedef struct mutex osal_mutex_t;

/**
 * @NO{S21E13C07U}
 * @ASIL{B}
 * @brief initialize a mutex lock
 *
 * @param[in] lock: the mutex instance to be initialized
 */
#define osal_mutex_init(lock) mutex_init((struct mutex *)(lock))

/**
 * @NO{S21E13C07U}
 * @ASIL{B}
 * @brief lock a mutex lock, wait if the lock is on contention
 *
 * @param[in] lock: the mutex instance to operate
 */
static inline void osal_mutex_lock(osal_mutex_t *lock)
{
	mutex_lock((struct mutex *)lock);
}

/**
 * @NO{S21E13C07U}
 * @ASIL{B}
 * @brief try lock a mutex lock, return
 *
 * @param[in] lock: the mutex instance to operate
 * @return 1 is the mutex is accquired, 0 on contention
 */
static inline int32_t osal_mutex_trylock(osal_mutex_t *lock)
{
	return mutex_trylock((struct mutex *)lock);
}

/**
 * @NO{S21E13C07U}
 * @ASIL{B}
 * @brief unlock a mutex lock
 *
 * @param[in] lock: the mutex instance to operate
 */
static inline void osal_mutex_unlock(osal_mutex_t *lock)
{
	mutex_unlock((struct mutex *)lock);
}

/**
 * @NO{S21E13C07U}
 * @ASIL{B}
 * @brief destroy a mutex lock
 *
 * @param[in] lock: the mutex instance to operate
 * @return 0 if success, negative if other errors
 */
static inline int32_t osal_mutex_destroy(osal_mutex_t *lock)
{
	mutex_destroy((struct mutex *)lock);
	return 0;
}

#endif
