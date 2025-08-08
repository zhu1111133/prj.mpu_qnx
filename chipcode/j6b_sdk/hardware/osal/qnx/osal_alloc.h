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
 * @brief allocate slab memory
 *
 * @param[in] size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *                   other OS can ignore this param
 * @return virutal address pointer.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01

static inline void* osal_kmalloc(size_t size, uint32_t unused)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return malloc(size);
}

/**
 * @brief allocate slab memory and initialized with all 0
 *
 * @param[in]  size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *
 * @return virutal address pointer.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void* osal_kzalloc(size_t size, uint32_t unused)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return calloc((size_t)1, size);
}

/**
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
static inline void osal_kfree(void *ptr)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ptr);
}


/**
 * @brief allocate physical continuous memory
 *
 * @param[in] size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *                   other OS can ignore this param
 * @return virutal address pointer.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void* osal_kmalloc_pmc(size_t size, uint32_t unused)
{
	struct osal_qnx_alloc_head *head;
	uint32_t flags = (uint32_t)MAP_PRIVATE | (uint32_t)MAP_NOINHERIT | (uint32_t)MAP_PHYS | (uint32_t)MAP_ANON;
	uint32_t prot = (uint32_t)PROT_READ | (uint32_t)PROT_WRITE;
	void* vaddr;

	if (size <= 0UL)
		return NULL;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	vaddr = mmap(NULL, size + sizeof(*head) , (int)prot, (int)flags, NOFD, 0);
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if(vaddr == MAP_FAILED) {
		osal_pr_err("mmap_device_memory failed");
		return NULL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	head = (struct osal_qnx_alloc_head *)vaddr;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	head->vaddr = (uint64_t)vaddr;
	head->len = size + sizeof(*head);
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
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
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static inline void* osal_kzalloc_pmc(size_t size, uint32_t unused)
{
	void *p = osal_kmalloc_pmc(size, 0);

	if (p != NULL)
		memset(p, 0, size);

	return p;
}

/**
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
static inline void osal_kfree_pmc(void *ptr)
{
	struct osal_qnx_alloc_head *head;

	if (ptr == NULL)
		return;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	head = (struct osal_qnx_alloc_head *) (ptr - sizeof(*head));

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	if ((uint64_t)head != head->vaddr) {
		osal_pr_err("osal_kfree_pmc vaddr verify failed, head:%p, head->vaddr:%ld\n", head, head->vaddr);
		return;
	}

	if (munmap(head, head->len) == -1) {
		osal_pr_err("osal_kfree_pmc: munmap memory failed, %s\n", strerror(errno));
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
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return calloc(nmem, size);
}


/**
 * @brief allocate physical non-continuous memory
 *
 * @param[in] size: memory size to allocate
 *
 * @return virutal address pointer.
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void* osal_malloc(size_t size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	return malloc(size);
}

/**
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static inline void osal_free(void *ptr)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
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
