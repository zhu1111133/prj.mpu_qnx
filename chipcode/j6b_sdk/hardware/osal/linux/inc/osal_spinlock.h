/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_SPINLOCK_H__
#define __OSAL_SPINLOCK_H__

#include <linux/spinlock.h>

typedef spinlock_t osal_spinlock_t;
typedef raw_spinlock_t osal_raw_spinlock_t;

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief initialize a spin lock
 *
 * @param[in] lock: the spinlock instance to be initialized
 */
#define osal_spin_init(lock) spin_lock_init((spinlock_t *)(lock))

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief destroy a spin lock
 *
 * @param[in] lock: the spinlock instance to be destroyed
 */
#define osal_spin_destroy(lock)

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief lock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 */
static inline void osal_spin_lock(osal_spinlock_t *lock)
{
	spin_lock((spinlock_t *)lock);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief try to lock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 *
 * @return 1 if lock is accquired, 0 if on contention
 */
static inline int32_t osal_spin_trylock(osal_spinlock_t *lock)
{
	return spin_trylock((spinlock_t *)lock);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief unlock a spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the spinlock instance to operate
 */
static inline void osal_spin_unlock(osal_spinlock_t *lock)
{
	spin_unlock((spinlock_t *)lock);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief lock a spinlock and disable irq, busyloop if the lock is on contention
 *
 * @param[in]  lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to save irq status
 */
static inline void osal_spin_lock_irqsave(osal_spinlock_t *lock,
					  uint64_t *flags)
{
	spin_lock_irqsave((spinlock_t *)lock, *(unsigned long *)flags);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief try to lock a spinlock and disable irq, busyloop if the lock is on contention
 *
 * @param[in]  lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to save irq status
 *
 * @return 1 if lock is accquired, 0 if on contention
 */
static inline int32_t osal_spin_trylock_irqsave(osal_spinlock_t *lock,
						uint64_t *flags)
{
	return spin_trylock_irqsave((spinlock_t *)lock,
				    *(unsigned long *)flags);
}

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief unlock a spinlock and enable irq
 *
 * @param[in] lock: the spinlock instance to operate
 * @param[in] flags: the flags variable to restore irq status
 */
static inline void osal_spin_unlock_irqrestore(osal_spinlock_t *lock,
					       uint64_t *flags)
{
	spin_unlock_irqrestore((spinlock_t *)lock, *(unsigned long *)flags);
}


/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief initialize a raw spin lock
 *
 * @param[in] lock: the raw spinlock instance to be initialized
 */
#define osal_raw_spin_init(lock) raw_spin_lock_init((raw_spinlock_t *)(lock))

/**
 * @NO{S21E13C06U}
 * @ASIL{B}
 * @brief lock a raw spinlock, busyloop if the lock is on contention
 *
 * @param[in] lock: the raw spinlock instance to operate
 */
static inline void osal_raw_spin_lock(osal_raw_spinlock_t *lock)
{
	raw_spin_lock((raw_spinlock_t *)lock);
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
	raw_spin_unlock((raw_spinlock_t *)lock);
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
	raw_spin_lock_irqsave((raw_spinlock_t *)lock, *(unsigned long *)flags);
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
	raw_spin_unlock_irqrestore((raw_spinlock_t *)lock, *(unsigned long *)flags);
}


#endif
