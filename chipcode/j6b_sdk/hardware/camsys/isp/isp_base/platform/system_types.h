/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2021 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#ifndef __SYSTEM_TYPES_H__
#define __SYSTEM_TYPES_H__

#include "osal.h"

#define memcpy_fromio(a,c,l)	__memcpy_fromio((a),(c),(l))

#ifdef __linux__
#define osal_mutex_lock_interruptible(lock)     mutex_lock_interruptible(lock)
#define osal_wake_up_interruptible(queue)	wake_up_interruptible(queue)
#elif defined(__QNX__)
#define osal_mutex_lock_interruptible(lock)	({ int32_t ret = 0; osal_mutex_lock(lock); ret; })
#define osal_wake_up_interruptible(queue)	osal_wake_up(queue)
#endif

#ifdef HOBOT_MCU_CAMSYS
/***************************freertos**************************************/
#include "stdint.h"
#include "stddef.h"
#include "stdarg.h"
#include "errno.h"
#include "camsys_common_types.h"

/* raw_spinlock */
typedef osal_spinlock_t osal_raw_spinlock_t;
#define osal_raw_spin_init(lock)			osal_spin_init(lock);
#define osal_raw_spin_lock_irqsave(lock, flag)		osal_spin_lock(lock)
#define osal_raw_spin_unlock_irqrestore(lock, flag)	osal_spin_unlock(lock)

/* mutex_lock_interruptible */
#define osal_mutex_lock_interruptible(lock) ({ int32_t ret = 0; osal_mutex_lock(lock); ret; })

/* wait */
#define wake_up(n)
#define wake_up_interruptible(n)	wake_up(n)


/* memory */
#define dma_addr_t uint32_t

#define kzalloc(size, flag) malloc(size)
#define kmalloc(size, flag) malloc(size)
#define vmalloc_user(size) malloc(size)
#define vmalloc(size) malloc(size)

#define kfree(ptr) free(ptr)
#define vfree(ptr) free(ptr)

#define osal_iomap( ddr, size )	ddr
#define osal_iounmap( ptr )

#define osal_copy_from_app(to, from, n)   ({ int64_t ret = 0; memcpy(to, from, n); ret; })
#define osal_copy_to_app(to, from, n)     ({ int64_t ret = 0; memcpy(to, from, n); ret; })
#define memcpy_fromio(to, from, n)        ({ int64_t ret = 0; memcpy(to, from, n); ret; })

#define PAGE_SIZE (64 * 1024)
#define PAGE_MASK (~(PAGE_SIZE - 1))

/* thread */
#define osal_thread_should_stop()      ({ int32_t ret = 0; ; ret; })//osal_thread_destory()

/* file */
struct file {
	void *private_data;
	uint32_t f_flags;
};

struct device {
	uint32_t dev;
};

struct resource {
	uint32_t resource;
};

struct platform_device {
      const char      *name;
      uint32_t	      id;
      struct device   dev;
      uint32_t	      num_resources;
      struct resource *resource;
};

/* irq */
#define irqreturn_t uint32_t

#define IRQ_HANDLED		(1)
#define IRQF_TRIGGER_HIGH	(2)
#define IRQF_TRIGGER_MASK	(3)
#define IRQF_NO_THREAD		(4)

/* time */
#define HZ configTICK_RATE_HZ
#define jiffies xTaskGetTickCount()


/* return values */
#define ERESTARTSYS (-1)


/* io write/read*/
//#define ISP_WRITE_REG(b, addr)	({*(addr) = b})
//#define ISP_READ_REG(addr)		({ uint32_t ret = 0; ret = *(addr); ret; })

uint32_t ioread32(uint32_t u32Addr)
{
	uint32_t u32Value;
	//u32Value = ISP_READ_REG(u32Addr);

	return u32Value;
}

void iowrite32(uint32_t u32Addr, uint32_t u32Value)
{
	//ISP_WRITE_REG(u32Value, u32Addr);
}


uint16_t ioread16(uint16_t u16Addr)
{
	uint16_t u16Value;

	return u16Value;
}

void iowrite16(uint16_t u16Addr, uint16_t u16Value)
{
}

uint8_t ioread8(uint8_t u8Addr)
{
	uint8_t u8Value;

	return u8Value;
}

void iowrite8(uint8_t u8Addr, uint8_t u8Value)
{
}

/* others */
#define __user
#define loff_t void
#define wmb()
#define THIS_MODULE   (1)
#define GFP_KERNEL    (1)

#define		pr_info		printf
#define		pr_debug	printf
#define		pr_warn		printf
#define		pr_err		printf

#define		pr_crit		printf
#define		pr_alert	printf
#define		pr_emerg	printf

#endif

/**@}*/

#endif /*__SYSTEM_TYPES_H__*/
