#ifndef __OSAL_ATOMIC_H__
#define __OSAL_ATOMIC_H__

typedef int osal_atomic_t;

static inline void osal_atomic_set(osal_atomic_t *v, int32_t i) {return;}
static inline void osal_atomic_inc(osal_atomic_t *v) {return;}
static inline void osal_atomic_dec(osal_atomic_t *v) {return;}
static inline void osal_atomic_add(int32_t val, osal_atomic_t *v) {return;}
static inline int32_t osal_atomic_read(osal_atomic_t *v) {return 0;}
static inline int32_t osal_atomic_dec_return(osal_atomic_t *v) {return 0;}
static inline int32_t osal_atomic_inc_return(osal_atomic_t *v) {return 0;}
static inline bool osal_atomic_try_cmpxchg(osal_atomic_t *v, int32_t *oldp, int32_t new) {return 0;}

#endif //__OSAL_ATOMIC_H__
