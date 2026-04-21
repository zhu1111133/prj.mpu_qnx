#ifndef __OSAL_COMPLETE_H__
#define __OSAL_COMPLETE_H__

typedef int osal_complete_t;
static inline int32_t osal_complete_init(osal_complete_t *cmpl) {return 0;}
static inline int32_t osal_complete_deinit(osal_complete_t *cmpl) {return 0;}
static inline int32_t osal_complete_wait_interruptible(osal_complete_t *cmpl) {return 0;}
static inline int64_t osal_complete_wait_interruptible_timeout(osal_complete_t *cmpl, uint32_t timeout_ms) {return 0;}
static inline void osal_complete(osal_complete_t *cmpl) {return;}
static inline int32_t osal_complete_reinit(osal_complete_t *cmpl) {return 0;}

#endif //__OSAL_COMPLETE_H__
