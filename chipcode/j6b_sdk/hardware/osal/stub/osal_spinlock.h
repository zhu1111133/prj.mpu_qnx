#ifndef __OSAL_SPINLOCK_H__
#define __OSAL_SPINLOCK_H__

typedef int osal_spinlock_t;
typedef int osal_raw_spinlock_t;
static inline void osal_spin_init(osal_spinlock_t *lock) {return;}
static inline void osal_spin_lock(osal_spinlock_t *lock) {return;}
static inline int32_t osal_spin_trylock(osal_spinlock_t *lock) {return 0;}
static inline void osal_spin_unlock(osal_spinlock_t *lock) {return;}
static inline void osal_spin_lock_irqsave(osal_spinlock_t *lock, uint64_t *flags) {return;}
static inline int32_t osal_spin_trylock_irqsave(osal_spinlock_t *lock, uint64_t *flags) {return 0;}
static inline void osal_spin_unlock_irqrestore(osal_spinlock_t *lock, uint64_t *flags) {return;}
static inline void osal_raw_spin_init(osal_raw_spinlock_t *lock) {return;}
static inline void osal_raw_spin_lock(osal_raw_spinlock_t *lock) {return;}
static inline void osal_raw_spin_unlock(osal_raw_spinlock_t *lock) {return;}
static inline void osal_raw_spin_lock_irqsave(osal_raw_spinlock_t *lock, uint64_t *flags) {return;}
static inline void osal_raw_spin_unlock_irqrestore(osal_raw_spinlock_t *lock, uint64_t *flags) {return;}

#endif //__OSAL_SPINLOCK_H__
