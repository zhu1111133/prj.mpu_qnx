#ifndef __OSAL_WAITQUEUE_H__
#define __OSAL_WAITQUEUE_H__

typedef int osal_waitqueue_t;
static inline void osal_waitqueue_init(osal_waitqueue_t *wq) {return;}
static inline void osal_wake_up(osal_waitqueue_t *wq) {return;}
static inline void osal_wake_up_all(osal_waitqueue_t *wq) {return;}

#define osal_wait_event(wq, condition) 0
#define osal_wait_event_timeout(wq, condition, timeout_ms) 0
#define osal_wait_event_interruptible(wq, condition) 0
#define osal_wait_event_interruptible_timeout(wq, condition, timeout_ms) 0


#endif //__OSAL_WAITQUEUE_H__
