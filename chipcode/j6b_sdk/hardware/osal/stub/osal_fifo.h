#ifndef __OSAL_FIFO_H__
#define __OSAL_FIFO_H__

typedef int osal_fifo_t;
static inline int32_t osal_fifo_init(osal_fifo_t *fifo, void *buffer,  uint32_t size) {return 0;}
static inline int32_t osal_fifo_alloc(osal_fifo_t *fifo, uint32_t size, uint32_t flags) {return 0;}
static inline void osal_fifo_free(osal_fifo_t *fifo) {return;}
static inline uint32_t osal_fifo_in(osal_fifo_t *fifo, void *buf, uint32_t len) {return 0;}
static inline uint32_t osal_fifo_in_spinlocked(osal_fifo_t *fifo, void *buf, uint32_t len, osal_spinlock_t *slock) {return 0;}
static inline uint32_t osal_fifo_out(osal_fifo_t *fifo, void *buf, uint32_t len) {return 0;}
static inline uint32_t osal_fifo_out_spinlocked(osal_fifo_t *fifo, void *buf,  uint32_t len, osal_spinlock_t *slock) {return 0;}
static inline void osal_fifo_reset(osal_fifo_t *fifo) {return;}
static inline bool osal_fifo_initialized(osal_fifo_t *fifo) {return 0;}
static inline bool osal_fifo_is_full(osal_fifo_t *fifo) {return 0;}
static inline bool osal_fifo_is_empty(osal_fifo_t *fifo) {return 0;}
static inline bool osal_fifo_is_empty_spinlocked(osal_fifo_t *fifo, osal_spinlock_t *slock) {return 0;}
static inline uint32_t osal_fifo_size(osal_fifo_t *fifo) {return 0;}
static inline uint32_t osal_fifo_len(osal_fifo_t *fifo) {return 0;}
static inline uint32_t osal_fifo_copy_from_user(osal_fifo_t *fifo,
							const void __user *from, uint32_t len, uint32_t *copied) {return 0;}
static inline int32_t osal_fifo_copy_to_user(osal_fifo_t *fifo, void __user *to, uint32_t len, uint32_t *copied) {return 0;}

#endif //__OSAL_FIFO_H__
