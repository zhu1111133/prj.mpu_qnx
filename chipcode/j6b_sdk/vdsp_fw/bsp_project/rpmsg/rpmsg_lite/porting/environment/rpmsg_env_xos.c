/*
 * Copyright (c) 2014, Mentor Graphics Corporation
 * Copyright (c) 2015 Xilinx, Inc.
 * Copyright (c) 2016 Freescale Semiconductor, Inc.
 * Copyright 2022 NXP
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 * 3. Neither the name of the copyright holder nor the names of its
 *    contributors may be used to endorse or promote products derived from this
 *    software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/**************************************************************************
 * FILE NAME
 *
 *       rpmsg_env_xos.c
 *
 *
 * DESCRIPTION
 *
 *       This file is XOS Implementation of env layer for RPMsg_Lite.
 *
 *
 *************************************************************************
 */

#include <stdlib.h>
#include <assert.h>
#include <sys/time.h>
#include <platform.h>
#include <rpmsg_lite.h>
#include <xtensa/xtutil.h>
#include "xtensa/xos.h"
#include <hb_vdsp_log.h>
#include <string.h>

#include "hb_mbox.h"

#define RESOURCE_ERR (-1)


/* RL_ENV_MAX_MUTEX_COUNT is an arbitrary count greater than 'count'
   if the inital count is 1, this function behaves as a mutex
   if it is greater than 1, it acts as a "resource allocator" with
   the maximum of 'count' resources available.
   Currently, only the first use-case is applicable/applied in RPMsg-Lite.
 */
#define RL_ENV_MAX_MUTEX_COUNT (10)

/* Max supported ISR counts */
#define ISR_COUNT (32U)


/*!
 * Structure to keep track of registered ISR's.
 */
struct isr_info
{
    void *data;//virtqueue
};

/*
 *  Below is interrupt table
 *   value/range
 *   Attention:None
 */
static struct isr_info isr_table[ISR_COUNT];
unsigned int int_handler_vic(uint32_t dsp_id);

#if defined(RL_USE_ENVIRONMENT_CONTEXT) && (RL_USE_ENVIRONMENT_CONTEXT == 1)
#error "This RPMsg-Lite port requires RL_USE_ENVIRONMENT_CONTEXT set to 0"
#endif

#if 0
/*!
 * env_in_isr
 *
 * returns - true, if currently in ISR
 *
 */
static int32_t env_in_isr(void)
{
    return 0;
}
#endif
/*!
 * env_init
 *
 * Initializes OS/BM environment.
 *
 */
int32_t env_init(void)
{

    return RL_SUCCESS;

}

/*!
 * env_deinit
 *
 * Uninitializes OS/BM environment.
 *
 * returns - execution status
 */
int32_t env_deinit(void)
{
    return 0;
}

/*!
 * env_allocate_memory - implementation
 *
 * param size
 */
void *env_allocate_memory(uint32_t size)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	return malloc((size_t)size); /*PRQA S 5118*/
}

/*!
 * env_free_memory - implementation
 *
 * param ptr
 */
void env_free_memory(void *ptr)
{
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(ptr); /*PRQA S 5118*/
		  /*ptr CAN NOT set NULL,else QAC will report warning*/
}

/*!
 *
 * env_memset - implementation
 *
 * param ptr
 * param value
 * param size
 */
void env_memset(void *ptr, int32_t value, uint32_t size)
{
    (void)memset(ptr, value, size);
}

/*!
 *
 * env_memcpy - implementation
 *
 * param dst
 * param src
 * param len
 */
void env_memcpy(void *dst, void const *src, uint32_t len)
{
    (void)memcpy(dst, src, len);
}

/*!
 *
 * env_strcmp - implementation
 *
 * param dst
 * param src
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t env_strcmp(const char *dst, const char *src)
{
    return (strcmp(dst, src));
}

/*!
 *
 * env_strncpy - implementation
 *
 * param dest
 * param src
 * param len
 */
void env_strncpy(char *dest, const char *src, uint32_t len)
{
    (void)strncpy(dest, src, len);
}

/*!
 *
 * env_strncmp - implementation
 *
 * param dest
 * param src
 * param len
 */

/*
* Interpretation of QACwarning:
* This is third-party open source code ,DO NOT change interface
*/
int32_t env_strncmp(const char *dest, const char *src, uint32_t len)
{
    return (strncmp(dest, src, len));
}

/*!
 *
 * env_mb - implementation
 *
 */
void env_mb(void)
{
	UNUSED(0);
}

/*!
 * env_rmb - implementation
 */
void env_rmb(void)
{
	UNUSED(0);
}

/*!
 * env_wmb - implementation
 */
void env_wmb(void)
{
	UNUSED(0);
}

/*!
 * env_map_vatopa - implementation
 *
 * param address
 */
uint32_t env_map_vatopa(void *address)
{
//	return (uint32_t)(platform_patova((uint32_t)address) + VDSP_ARM_ADDR_OFFSET);/*PRQA S 0497*/
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	return (uint32_t)(platform_patova((uint32_t)address));/*PRQA S 0497*/
}

/*!
 * env_map_patova - implementation
 *
 * param address
 */
//0x0105c000(pa) + 0x3F00000000 = 0x4005c000(lsp va)
//0x0115c000(pa) + 0x3EF00000 = 0x4005c000(lsp va)
#define HBVR_BUFFER_SIZE	(RL_VRING_OVERHEAD + 2u*(RL_BUFFER_COUNT * (RL_BUFFER_PAYLOAD_SIZE + 16UL)))
void *env_map_patova(uint32_t address)
{
//	return (void *)(platform_patova(address) - VDSP_ARM_ADDR_OFFSET);/*PRQA S 0497*/
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if ((address >= VDSP_IPC_MEM_ADDR_ACORE) && (address < (VDSP_IPC_MEM_ADDR_ACORE + HBVR_BUFFER_SIZE))) {
		// printf("%s-%d 0x%x.\n.", __func__, __LINE__, address);
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		return (void *)(VDSP_IPC_MEM_ADDR_VDSP + (address - VDSP_IPC_MEM_ADDR_ACORE));
	}
	return (void *)(platform_patova(address));/*PRQA S 0497*/
}

/*!
 * env_create_mutex
 *
 * Creates a mutex with the given initial count.
 *
 */

int32_t env_create_mutex(void **lock, int32_t count)//This rpmsg framework,NO need change
{

	int32_t  ret;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	*lock = malloc(sizeof(XosMutex)); /*PRQA S 5118, 2707*/
	if (*lock == ((void *)0))
	{
	   return RESOURCE_ERR;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = xos_mutex_create((XosMutex *)*lock, XOS_MUTEX_WAIT_PRIORITY, 0);
	if(ret != XOS_OK)
	{
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	    free(*lock); /*PRQA S 5118*/
	    *lock = ((void *)0);
	    return RESOURCE_ERR;
	}

    return ret;
}

/*!
 * env_delete_mutex
 *
 * Deletes the given lock
 *
 */
void env_delete_mutex(void *lock)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	(void)xos_mutex_delete((XosMutex *)lock);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(lock); /*PRQA S 5118*/
	//lock NOT seyt null,else QAC will report warning
}

/*!
 * env_lock_mutex
 *
 * Tries to acquire the lock, if lock is not available then call to
 * this function will suspend.
 */
void env_lock_mutex(void *lock)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	(void)xos_mutex_lock((XosMutex *)lock);
}

/*!
 * env_unlock_mutex
 *
 * Releases the given lock.
 */
void env_unlock_mutex(void *lock)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	(void)xos_mutex_unlock((XosMutex *)lock);
}

/*!
 * env_create_sync_lock
 *
 * Creates a synchronization lock primitive. It is used
 * when signal has to be sent from the interrupt context to main
 * thread context.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t env_create_sync_lock(void **lock, int32_t state)
{
    return env_create_mutex(lock, state);
}

/*!
 * env_delete_sync_lock
 *
 * Deletes the given lock
 *
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void env_delete_sync_lock(void *lock)
{
	if (lock != ((void *)0))
	{
	     env_delete_mutex(lock);
	}
}

/*!
 * env_acquire_sync_lock
 *
 * Tries to acquire the lock, if lock is not available then call to
 * this function waits for lock to become available.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void env_acquire_sync_lock(void *lock)
{
	env_lock_mutex(lock);
}

/*!
 * env_release_sync_lock
 *
 * Releases the given lock.
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void env_release_sync_lock(void *lock)
{
	env_unlock_mutex(lock);
}

/*!
 * env_sleep_msec
 *
 * Suspends the calling thread for given time , in msecs.
 */
void env_sleep_msec(uint32_t num_msec)
{
	(void)xos_thread_sleep_msec((uint64_t)num_msec);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
unsigned int int_handler_vic(uint32_t dsp_id)
{
	uint32_t rval, int_reason;
	// uint32_t hwspinlock_id;
	uint32_t vdsp_vic;

	if (dsp_id == 0u) {
		vdsp_vic = VDSP0_VIC;
	} else if (dsp_id == 1u) {
		vdsp_vic = VDSP1_VIC;
	} else {
		printf("%s:err: invalid dsp id %d, should not be here!\n",
		__func__, dsp_id);
		assert(false);
	}

	// TODO(nan03.zhao): blocked in int_handler_vic() if locked
	// need to investigate
	// hobot_hwspinlock_lock(hwspinlock_id);
	rval = __raw_readl(vdsp_vic);
	int_reason = rval;

	if ((rval & CONST_0X100) == CONST_0X100) {
		rval &= ~(0x1u << BIT_8);
		__raw_writel(rval, vdsp_vic);
	}
	// hobot_hwspinlock_unlock(hwspinlock_id);

	return int_reason;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void rpmsg_handler(void* arg)//This rpmsg framework,NO need change
{
	uint32_t rval;

	rval = int_handler_vic(xthal_get_prid());
	if ((rval & CONST_0X100) == CONST_0X100) {
		env_isr(0);
		env_isr(1);
	}
}

/*!
 * env_register_isr
 *
 * Registers interrupt handler data for the given interrupt vector.
 *
 * param vector_id - virtual interrupt vector number
 * param data      - interrupt handler data (virtqueue)
 */
void env_register_isr(uint32_t vector_id, void *data)
{
	if (vector_id < ISR_COUNT)
	{
		isr_table[vector_id].data = data;
	}
}

/*!
 * env_unregister_isr
 *
 * Unregisters interrupt handler data for the given interrupt vector.
 *
 * param vector_id - virtual interrupt vector number
 */
void env_unregister_isr(uint32_t vector_id)
{
	if (vector_id < ISR_COUNT)
	{
		isr_table[vector_id].data = ((void *)0);
	}
}

/*!
 * env_enable_interrupt
 *
 * Enables the given interrupt
 *
 * param vector_id   - virtual interrupt vector number
 */

void env_enable_interrupt(uint32_t vector_id)
{
	(void)platform_interrupt_enable(vector_id);
}

/*!
 * env_disable_interrupt
 *
 * Disables the given interrupt
 *
 * param vector_id   - virtual interrupt vector number
 */

void env_disable_interrupt(uint32_t vector_id)
{
	(void)platform_interrupt_disable(vector_id);
}

void env_register_dsp_int(void)
{
	mbox_config_chan_rpmsg();
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t env_send_notify_bymbox(void)
{
	int32_t ret = 0;

	ret = mbox_send_notify_rpmsg();

	return ret;
}

#if 0
/*!
 * env_map_memory
 *
 * Enables memory mapping for given memory region.
 *
 * param pa   - physical address of memory
 * param va   - logical address of memory
 * param size - memory size
 * param flags - flags for cache/uncached  and access type
 */
void env_map_memory(uint32_t pa, uint32_t va, uint32_t size, uint32_t flags)
{

}

/*!
 * env_disable_cache
 *
 * Disables system caches.
 *
 */
void env_disable_cache(void)
{

}

/*!
 *
 * env_get_timestamp
 *
 * Returns a 64 bit time stamp.
 *
 *
 */
uint64_t env_get_timestamp(void)
{
      return 0;

}
#endif

/*========================================================= */
/* Util data / functions  */

void env_isr(uint32_t vector)
{
	struct isr_info *info;
	if (vector < ISR_COUNT)
	{
		info = &isr_table[vector];
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		virtqueue_notification((struct virtqueue *)info->data);
	}
}



/*
 * env_create_queue
 *
 * Creates a message queue.
 *
 * param queue -  pointer to created queue
 * param length -  maximum number of elements in the queue
 * param element_size - queue element size in bytes
 *
 * return - status of function execution
 */
int32_t env_create_queue(void **queue, int32_t length, int32_t element_size)
{
	int32_t ret;
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	*queue = malloc(sizeof(XosMsgQueue) + ((uint32_t)length * (uint32_t)element_size)); /*PRQA S 5118, 2706*/
	if (*queue == ((void *)0))
	{
		return RESOURCE_ERR;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = xos_msgq_create((XosMsgQueue *)*queue, (uint16_t)length,(uint32_t)element_size, 0);

	return ret;
}

/*!
 * env_delete_queue
 *
 * Deletes the message queue.
 *
 * param queue - queue to delete
 */

void env_delete_queue(void *queue)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	(void)xos_msgq_delete((XosMsgQueue *)queue);
}

/*!
 * env_put_queue
 *
 * Put an element in a queue.
 *
 * param queue - queue to put element in
 * param msg - pointer to the message to be put into the queue
 * param timeout_ms - timeout in ms
 *
 * return - status of function execution
 */

int32_t env_put_queue(void *queue, void *msg, uint32_t timeout_ms) //This rpmsg framework,NO need change
{
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = xos_msgq_put((XosMsgQueue *)queue, (uint32_t *)msg);
	if(ret == XOS_OK)
		return 1;//should NOT be 0 if success
	else
		return 0;//timeout or other error
}

/*!
 * env_get_queue
 *
 * Get an element out of a queue.
 *
 * param queue - queue to get element from
 * param msg - pointer to a memory to save the message
 * param timeout_ms - timeout in ms
 *
 * return - status of function execution
 */

int32_t env_get_queue(void *queue, void *msg, uint32_t timeout_ms)
{
	int32_t ret;
	if(timeout_ms == 0u){//no block
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = xos_msgq_get_timeout((XosMsgQueue *)queue, (uint32_t *)msg, 1);//only 1 cycle
	}
	else{
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		ret = xos_msgq_get_timeout((XosMsgQueue *)queue, (uint32_t *)msg, xos_msecs_to_cycles((uint64_t)timeout_ms));
	}

	if(ret == XOS_OK)
		return 1;//should NOT be 0 if success
	else
		return 0;//timeout or other error
}

/*!
 * env_get_current_queue_size
 *
 * Get current queue size.
 *
 * param queue - queue pointer
 *
 * return - Number of queued items in the queue
 */

int32_t env_get_current_queue_size(void *queue)//This rpmsg framework,NO need change
{
	return 0;
}

