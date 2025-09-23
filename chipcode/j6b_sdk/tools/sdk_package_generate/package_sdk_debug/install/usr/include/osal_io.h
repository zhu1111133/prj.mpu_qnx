/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_IO_H__
#define __OSAL_QNX_IO_H__

#include <stdint.h>
#include <sys/mman.h>
#include <errno.h>
#include <pthread.h>
#include <osal_list.h>
#include <osal_mutex.h>
#include <osal_alloc.h>
#include <osal_debug.h>

#define memset_io memset

int osal_iomap_init(void);
int osal_iomap_deinit(void);

/**
 * @brief map the specified physical address to virtual
 *
 * @param[in] paddr physical address
 * @param[in] size memory size
 *
 * @return virutal address pointer.
 */
void *osal_iomap(uint64_t paddr, size_t size);

/**
 * @brief unmap the specified virtual address
 *
 * @param[in] vaddr virtual address
 */
// fixme: munmap_device_io need len param, similar case as osal_kmalloc, deal with it later
void osal_iounmap(void *vaddr);

#endif
