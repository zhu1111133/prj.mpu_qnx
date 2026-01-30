#ifndef __OSAL_IO_H__
#define __OSAL_IO_H__

static inline void *osal_iomap(uint64_t paddr, size_t size) {return 0;}
static inline void osal_iounmap(void *vaddr) {return;}

#endif //__OSAL_IO_H__
