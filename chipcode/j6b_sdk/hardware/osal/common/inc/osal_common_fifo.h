/*
 * Copyright 2022, Horizon Robotics
 */

#ifndef __OSAL_COMMON_FIFO_H__
#define __OSAL_COMMON_FIFO_H__

#ifdef OSAL_POSIX_TEST
#include "../test/osal_common_test.h"
#endif

#ifdef OSAL_FREERTOS
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include "osal_debug.h"
#include "osal_alloc.h"
#include "osal_spinlock.h"
#include "FreeRTOS.h"

#ifndef EINVAL
#define EINVAL pdFREERTOS_ERRNO_EINVAL
#endif

#ifndef ENOMEM
#define ENOMEM pdFREERTOS_ERRNO_ENOMEM
#endif

#ifndef EFAULT
#define EFAULT pdFREERTOS_ERRNO_EFAULT
#endif

#endif

// return 0 if success
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define copy_from_user(to, from, n) (memcpy(to, from, n), 0)
#define copy_to_user(to, from, n) (memcpy(to, from, n), 0)

// define two empty macro for compatity
#define smp_wmb() __sync_synchronize()
#ifndef __user
#define __user
#endif

#define osal_cmn_likely(x)       __builtin_expect((x), 1)
#define osal_cmn_unlikely(x)     __builtin_expect((x), 0)

typedef struct osal_fifo {
	uint32_t	in;
	uint32_t	out;
	uint32_t	mask;
	uint32_t	ready;
	void		*data;
} osal_fifo_t;

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_02
#define CHECK_OR_RETURN(cond, ret) \
	if (!(cond)) { \
		osal_pr_err("osal: %s:%d %s check failed\n", __func__, __LINE__, #cond); \
		return ret; \
	}


/**
 * @def OSAL_KMALLOC_KERNEL
 * Mainly used for Linux, tell the allocator to use GFP_KERNEL
 *
 * @def OSAL_KMALLOC_ATOMIC
 * Mainly used for Linux, tell the allocator to use GFP_ATOMIC
 */
#ifndef OSAL_KMALLOC_KERNEL
#define OSAL_KMALLOC_KERNEL ((uint32_t)1)
#define OSAL_KMALLOC_ATOMIC ((uint32_t)2)
#endif

int32_t osal_cmn_fifo_init(osal_fifo_t *fifo, void *buffer, uint32_t size);
int32_t osal_cmn_fifo_alloc(osal_fifo_t *fifo, uint32_t size, uint32_t flags);
void osal_cmn_fifo_free(osal_fifo_t *fifo);
uint32_t osal_cmn_fifo_in(osal_fifo_t *fifo, void *buf, uint32_t len);
uint32_t osal_cmn_fifo_out(osal_fifo_t *fifo, void *buf, uint32_t len);
uint32_t osal_cmn_fifo_out_peek(osal_fifo_t *fifo, void *buf, uint32_t len);
void osal_cmn_fifo_skip_n(osal_fifo_t *fifo, uint32_t n);
int32_t osal_cmn_fifo_copy_from_user(struct osal_fifo *fifo, const void __user *from, uint32_t len, uint32_t *copied);
int32_t osal_cmn_fifo_copy_to_user(struct osal_fifo *fifo, void __user *to, uint32_t len, uint32_t *copied);
bool osal_cmn_fifo_initialized(osal_fifo_t *fifo);
uint32_t osal_cmn_fifo_size(osal_fifo_t *fifo);
void osal_cmn_fifo_reset(osal_fifo_t *fifo);
uint32_t osal_cmn_fifo_len(osal_fifo_t *fifo);
bool osal_cmn_fifo_is_empty(osal_fifo_t *fifo);
bool osal_cmn_fifo_is_empty_spinlocked(osal_fifo_t *fifo, osal_spinlock_t *lock);
bool osal_cmn_fifo_is_full(osal_fifo_t *fifo);
uint32_t osal_cmn_fifo_in_spinlocked(osal_fifo_t *fifo, void *buf, uint32_t n, osal_spinlock_t *lock);
uint32_t osal_cmn_fifo_out_spinlocked(osal_fifo_t *fifo, void *buf, uint32_t n, osal_spinlock_t *lock);


#endif
