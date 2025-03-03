#ifndef __OSAL_ALLOC_H__
#define __OSAL_ALLOC_H__

#define OSAL_KMALLOC_KERNEL ((uint32_t)1)
#define OSAL_KMALLOC_ATOMIC ((uint32_t)2)

static inline void *osal_kmalloc(size_t size, uint32_t flags) {return NULL;}
static inline void *osal_kzalloc(size_t size, uint32_t flags) {return NULL;}
static inline void osal_kfree(void *ptr) {return;}
static inline void *osal_malloc(size_t size) {return NULL;}
static inline void osal_free(void *ptr) {return;}
static inline size_t osal_copy_from_app(void *to, const void __user *from, size_t n) {return 0;}
static inline size_t osal_copy_to_app(void __user *to, const void *from, size_t n) {return 0;}

#endif //__OSAL_ALLOC_H__
