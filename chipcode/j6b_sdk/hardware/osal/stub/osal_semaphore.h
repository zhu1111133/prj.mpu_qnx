#ifndef __OSAL_SEMAPHORE_H__
#define __OSAL_SEMAPHORE_H__

typedef int osal_sem_t;
static inline void osal_sema_init(osal_sem_t *sema, int32_t val) {return;}
static inline void osal_sema_up(osal_sem_t *sema) {return;}
static inline int32_t osal_sema_down_interruptible(osal_sem_t *sema) {return 0;}
static inline int32_t osal_sema_down_timeout(osal_sem_t *sema, uint32_t time_ms) {return 0;}

#endif //__OSAL_SEMAPHORE_H__
