/*
 * Copyright 2022, Horizon Robotics
 */
#ifndef __OSAL_ALLOC_H__
#define __OSAL_ALLOC_H__

#include <linux/gfp.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/uaccess.h>

/**
 * @def OSAL_KMALLOC_KERNEL
 * @brief Mainly used for Linux, tell the allocator to use GFP_KERNEL
 */
#define OSAL_KMALLOC_KERNEL ((uint32_t)1)

/**
 * @def OSAL_KMALLOC_ATOMIC
 * @brief Mainly used for Linux, tell the allocator to use GFP_ATOMIC
 */
#define OSAL_KMALLOC_ATOMIC ((uint32_t)2)

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief allocate memory from slub cache
 *
 * @param[in] size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *                   other OS can ignore this param
 * @return virtual address.
 */
static inline void *osal_kmalloc(size_t size, uint32_t flags)
{
	if (flags & OSAL_KMALLOC_KERNEL)
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		return kmalloc(size, GFP_KERNEL);

	if (flags & OSAL_KMALLOC_ATOMIC)
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		return kmalloc(size, GFP_ATOMIC);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	return kmalloc(size, GFP_KERNEL);
}

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief allocate memory from slub cache and initialized with all 0
 *
 * @param[in]  size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *
 * @return virtual address.
 */
static inline void *osal_kzalloc(size_t size, uint32_t flags)
{
	if (flags & OSAL_KMALLOC_KERNEL)
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		return kzalloc(size, GFP_KERNEL);

	if (flags & OSAL_KMALLOC_ATOMIC)
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		return kzalloc(size, GFP_ATOMIC);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	return kzalloc(size, GFP_KERNEL);
}

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
static inline void osal_kfree(void *ptr)
{
	kfree(ptr);
}


/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief allocate physical continuous memory
 *
 * @param[in] size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *                   other OS can ignore this param
 * @return virtual address.
 */
#define osal_kmalloc_pmc(size, flags) osal_kmalloc(size, flags)



/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief allocate physical continuous memory and initialized with all 0
 *
 * @param[in]  size: memory size to allocate
 * @param[in] flags: allocation flags, mainly used to align linux GFP_ATOMIC and GFP_KERNEL
 *
 * @return virtual address.
 */
#define osal_kzalloc_pmc(size, flags) osal_kzalloc(size, flags)


/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memor
 */
#define osal_kfree_pmc(ptr) osal_kfree(ptr)


/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief allocate physical non-continuous memory
 *
 * @param[in] size: memory size to allocate
 *
 * @return virtual address.
 */
static inline void *osal_malloc(size_t size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	return vmalloc(size);
}

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief allocate n * size physical non-continuous memory, init zero
 *
 * @param[in] n: number of chunk to allocate
 * @param[in] size: sizeof each chunk
 *
 * @return virtual address.
 */
static inline void *osal_calloc(size_t n, size_t size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	return vcalloc(n, size);
}

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief deallocate memory
 *
 * @param[in] ptr: pointer to memory
 */
static inline void osal_free(void *ptr)
{
	vfree(ptr);
}

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief copy content form app
 *
 * @param[out]  to: pointer to dest address
 * @param[in] from: pointer to source address
 * @param[in]    n: the length to be copied
 *
 * @return the length already copied
 */
static inline size_t osal_copy_from_app(void *to, const void __user *from,
					size_t n)
{
	return copy_from_user(to, from, n);
}

/**
 * @NO{S21E13C01U}
 * @ASIL{B}
 * @brief copy content to app
 *
 * @param[out]  to: pointer to dest address
 * @param[in] from: pointer to source address
 * @param[in]    n: the length to be copied
 *
 * @return the length already copied
 */
static inline size_t osal_copy_to_app(void __user *to, const void *from,
				      size_t n)
{
	return copy_to_user(to, from, n);
}

#endif
