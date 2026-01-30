/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_SPINLOCK_H__
#define __OSAL_QNX_SPINLOCK_H__
#include <string.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include "osal_debug.h"

typedef pthread_mutex_t osal_spinlock_t;
typedef intrspin_t osal_raw_spinlock_t;

/**
 * @brief initialize a spin lock
 *
 * @param[in] lock: the spinlock instance to be initialized
 */
static inline void osal_spin_init(osal_spinlock_t *lock)
{
	int ret;

	ret = pthread_mutex_init((pthread_mutex_t *)lock, NULL);
	if (ret != EOK) {
		osal_pr_err("osal_spin_init failed, lock: %p, ret: %d\n", lock, ret);
	}
}

/**
 * @brief destroy a spin lock
 *
 * @param[in] lock: the spinlock instance to be destroyed
 */
static inline void osal_spin_destroy(osal_spinlock_t *lock)
{
	int ret;
	ret = pthread_mutex_destroy((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_spin_destroy failed, ret: %d\n", ret);
	}
}


/**
 * @brief lock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 */
static inline void osal_spin_lock(osal_spinlock_t *lock)
{
	int ret;

	ret = pthread_mutex_lock((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_spin_lock failed, lock: %p, ret: %d\n", lock, ret);
	}
}

/**
 * @brief try to lock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 *
 * @return 1 if lock is accquired, 0 if on contention
 */
static inline int32_t osal_spin_trylock(osal_spinlock_t *lock)
{
	int32_t ret;
	ret = pthread_mutex_trylock((pthread_mutex_t *)lock);
	if (ret == EOK)
		return 1;
	else
		return 0;
}

/**
 * @brief unlock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 */
static inline void osal_spin_unlock(osal_spinlock_t *lock)
{
	int ret;

	ret = pthread_mutex_unlock((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_spin_unlock failed, lock: %p, ret: %d\n", lock, ret);
	}
}


/**
 * @brief lock a spinlock and disable irq, busyloop if the lock is on contention
 *
 * @param[in]  lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to save irq status
 */
static inline void osal_spin_lock_irqsave(osal_spinlock_t *lock, uint64_t *unsed)
{
	int ret;

	ret = pthread_mutex_lock((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_spin_lock_irqsave failed, lock: %p, ret: %d\n", lock, ret);
	}
}

/**
 * @brief try to lock a spinlock and disable irq, busyloop if the lock is on contention
 *
 * @param[in]  lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to save irq status
 *
 * @return 1 if lock is accquired, 0 if on contention
 */
static inline int32_t osal_spin_trylock_irqsave(osal_spinlock_t *lock, uint64_t *unsed)
{
	int ret;

	ret = pthread_mutex_trylock((pthread_mutex_t *)lock);
	if (ret == EOK)
		return 1;
	else
		return 0;
}

/**
 * @brief unlock a spinlock and enable irq
 *
 * @param[in] lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to restore irq status
 */
static inline void osal_spin_unlock_irqrestore(osal_spinlock_t *lock, uint64_t *unsed)
{
	int ret;

	ret = pthread_mutex_unlock((pthread_mutex_t *)lock);
	if (ret != EOK) {
		osal_pr_err("osal_spin_unlock_irqrestore failed, lock: %p, ret: %d\n", lock, ret);
	}
}


/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief initialize a raw spin lock
 *
 * @param[in] lock: the raw spinlock instance to be initialized
 */
static inline void osal_raw_spin_init(osal_raw_spinlock_t *lock)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );
    memset(lock, 0, sizeof(*lock));
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief lock a raw spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the raw spinlock instance to operate
 */
static inline void osal_raw_spin_lock(osal_raw_spinlock_t *lock)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1);
	InterruptLock((intrspin_t *)lock);
}


/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief unlock a raw spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the raw spinlock instance to operate
 */
static inline void osal_raw_spin_unlock(osal_raw_spinlock_t *lock)
{
	InterruptUnlock((intrspin_t *)lock);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief lock a raw spinlock and disable irq, busyloop if the lock is on contention
 *
 * @param[in]  lock: the raw spinlock instance to operate
 * @param[in] flags: the flags variable to save irq status
 */
static inline void osal_raw_spin_lock_irqsave(osal_raw_spinlock_t *lock,
                      uint64_t *flags)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ThreadCtl(_NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1);
	InterruptLock((intrspin_t *)lock);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief unlock a raw spinlock and enable irq
 *
 * @param[in] lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to restore irq status
 */
static inline void osal_raw_spin_unlock_irqrestore(osal_raw_spinlock_t *lock,
                           uint64_t *flags)
{
	InterruptUnlock((intrspin_t *)lock);
}


#endif
