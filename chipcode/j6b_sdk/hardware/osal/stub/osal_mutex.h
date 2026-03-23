#ifndef __OSAL_MUTEX_H__
#define __OSAL_MUTEX_H__

typedef int osal_mutex_t;
static inline void osal_mutex_init(osal_mutex_t *lock) {return;}
static inline void osal_mutex_lock(osal_mutex_t *lock) {return;}
static inline int32_t osal_mutex_trylock(osal_mutex_t *lock) {return 0;}
static inline void osal_mutex_unlock(osal_mutex_t *lock) {return;}

#endif //__OSAL_MUTEX_H__
