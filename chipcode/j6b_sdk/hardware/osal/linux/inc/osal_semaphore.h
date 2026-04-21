/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_SEMAPHORE_H__
#define __OSAL_SEMAPHORE_H__

#include <linux/jiffies.h>
#include <linux/semaphore.h>

typedef struct semaphore osal_sem_t;

/**
 * @NO{S21E13C08U}
 * @ASIL{B}
 * @brief init a semaphore
 *
 * @param[in]  sem: the semaphore instance to init
 * @param[in]  val: the semaphore value to init
 */
#define osal_sema_init(sema, val) sema_init((struct semaphore *)(sema), (val))

/**
 * @NO{S21E13C08U}
 * @ASIL{B}
 * @brief destroy a semaphore
 *
 * @param[in]  sem: the semaphore instance to destroy
 */
static inline void osal_sema_destroy(osal_sem_t *sema)
{
	return;
}

/**
 * @NO{S21E13C08U}
 * @ASIL{B}
 * @brief increase 1 to a semaphore and wakeup waiting process if it becomes 0
 *
 * @param[in]  sem: the semaphore instance to operate
 */
static inline void osal_sema_up(osal_sem_t *sema)
{
	up((struct semaphore *)sema);
}

/**
 * @NO{S21E13C08U}
 * @ASIL{B}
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
	return down_interruptible((struct semaphore *)sema);
}

/**
 * @NO{S21E13C08U}
 * @ASIL{B}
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
	return down_timeout((struct semaphore *)sema,
			    (long)msecs_to_jiffies(time_ms));
}

#endif
