/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_QNX_ALLOC_H__
#define __OSAL_QNX_ALLOC_H__

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include "osal_debug.h"

/**
 * @def OSAL_KMALLOC_KERNEL
 * Mainly used for Linux, tell the allocator to use GFP_KERNEL
 *
 * @def OSAL_KMALLOC_ATOMIC
 * Mainly used for Linux, tell the allocator to use GFP_ATOMIC
 */
#define OSAL_KMALLOC_KERNEL ((uint32_t)1)
#define OSAL_KMALLOC_ATOMIC ((uint32_t)2)

struct osal_qnx_alloc_head {
	uint64_t vaddr;
	uint64_t len;
};

/**
 * @brief allocate physical continuous memory
 *
 * @param[in] size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *                   other OS can ignore this param
 * @return virutal address pointer.
 */
static inline void* osal_kmalloc(size_t size, uint32_t unused)
{
	struct osal_qnx_alloc_head *head;
	uint32_t flags = MAP_PRIVATE | MAP_NOINHERIT | MAP_PHYS | MAP_ANON;
	uint32_t prot = PROT_READ | PROT_WRITE;
	void* vaddr;

	if (size <= 0)
		return NULL;

	vaddr = mmap(NULL, size + sizeof(*head) , prot, flags, NOFD, 0);
	if(vaddr == MAP_FAILED) {
		osal_pr_err("mmap_device_memory failed");
		return NULL;
	}

	head = (struct osal_qnx_alloc_head *)vaddr;
	head->vaddr = (uint64_t)vaddr;
	head->len = size + sizeof(*head);

	return vaddr + sizeof(*head);
}

/**
 * @brief allocate physical continuous memory and initialized with all 0
 *
 * @param[in]  size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *
 * @return virutal address pointer.
 */
static inline void* osal_kzalloc(size_t size, uint32_t unused)
{
	void *p = osal_kmalloc(size, 0);

	if (p != NULL)
		memset(p, 0, size);

	return p;
}

/**
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
static inline void osal_kfree(void *ptr)
{
	struct osal_qnx_alloc_head *head;

	if (ptr == NULL)
		return;

	head = (struct osal_qnx_alloc_head *) (ptr - sizeof(*head));

	if ((uint64_t)head != head->vaddr) {
		osal_pr_err("osal_kfree vaddr verify failed, head:%p, head->vaddr:%ld\n", head, head->vaddr);
		return;
	}

	if (munmap_device_memory(head, head->len) == -1) {
		osal_pr_err("osal_kfree: munmap_device_memory failed");
	}
}

/**
 * @brief allocate physical non-continuous memory
 *
 * @param[in] size: memory size to allocate
 *
 * @return virutal address pointer.
 */
static inline void* osal_calloc(size_t nmem, size_t size)
{
	return calloc(nmem, size);
}


/**
 * @brief allocate physical non-continuous memory
 *
 * @param[in] size: memory size to allocate
 *
 * @return virutal address pointer.
 */
static inline void* osal_malloc(size_t size)
{
	return malloc(size);
}

/**
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
static inline void osal_free(void *ptr)
{
	free(ptr);
}

/**
 * @brief copy content form app
 *
 * @param[out]  to: pointer to dest address
 * @param[in] from: pointer to source address
 * @param[in]    n: the length to be copied
 *
 * @return the length already copied
 */
static inline size_t osal_copy_from_app(void *to, const void *from, size_t n)
{
	memcpy(to, from, n);
	return 0;
}

/**
 * @brief copy content to app
 *
 * @param[out]  to: pointer to dest address
 * @param[in] from: pointer to source address
 * @param[in]    n: the length to be copied
 *
 * @return the length already copied
 */
static inline size_t osal_copy_to_app(void *to, const void *from, size_t n)
{
	memcpy(to, from, n);
	return 0;
}

#endif
