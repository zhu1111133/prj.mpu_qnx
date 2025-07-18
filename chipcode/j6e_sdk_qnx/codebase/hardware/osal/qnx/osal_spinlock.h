/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_SPINLOCK_H__
#define __OSAL_QNX_SPINLOCK_H__
#include <string.h>
#include <pthread.h>
#include <sys/neutrino.h>

typedef pthread_spinlock_t osal_spinlock_t;
typedef intrspin_t osal_raw_spinlock_t;

/**
 * @brief initialize a spin lock
 *
 * @param[in] lock: the spinlock instance to be initialized
 */
static inline void osal_spin_init(osal_spinlock_t *lock)
{
	pthread_spin_init((pthread_spinlock_t *)lock, PTHREAD_PROCESS_PRIVATE);
}

/**
 * @brief lock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 */
static inline void osal_spin_lock(osal_spinlock_t *lock)
{
	pthread_spin_lock((pthread_spinlock_t *)lock);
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
	ret = pthread_spin_trylock((pthread_spinlock_t *)lock);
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
	pthread_spin_unlock((pthread_spinlock_t *)lock);
}


/**
 * @brief lock a spinlock and disable irq, busyloop if the lock is on contention
 *
 * @param[in]  lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to save irq status
 */
static inline void osal_spin_lock_irqsave(osal_spinlock_t *lock, uint64_t *unsed)
{
	pthread_spin_lock((pthread_spinlock_t *)lock);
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
	return pthread_spin_trylock((pthread_spinlock_t *)lock);
}

/**
 * @brief unlock a spinlock and enable irq
 *
 * @param[in] lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to restore irq status
 */
static inline void osal_spin_unlock_irqrestore(osal_spinlock_t *lock, uint64_t *unsed)
{
	pthread_spin_unlock((pthread_spinlock_t *)lock);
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
