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

#include "system_semaphore.h"
#include "hb_comm_isp.h"

//int32_t init_semaphore(semaphore_t *sem)
int32_t system_semaphore_init(semaphore_t *sem, uint32_t init_val)
{
	osal_sem_t *sys_sem = osal_kmalloc(sizeof(osal_sem_t), OSAL_KMALLOC_KERNEL| __GFP_NOFAIL);
	*sem = sys_sem;
	osal_sema_init(sys_sem, init_val);
	return 0;
}

//int32_t raise_semaphore(semaphore_t sem)
int32_t system_semaphore_raise(semaphore_t sem)
{
	osal_sem_t *sys_sem = (osal_sem_t *)sem;
	osal_sema_up(sys_sem);
	return 0;
}

//int32_t wait_semaphore(semaphore_t sem, uint32_t timeout_ms)
int32_t system_semaphore_wait(semaphore_t sem, uint32_t timeout_ms)
{
	osal_sem_t *sys_sem = (osal_sem_t *)sem;

	if (timeout_ms) {
		return osal_sema_down_timeout(sys_sem, timeout_ms);
	} else {
		return osal_sema_down_interruptible(sys_sem);
	}
}

int32_t system_semaphore_destroy(semaphore_t sem)
{
	osal_sem_t *sys_sem = (osal_sem_t *)sem;
	osal_kfree(sys_sem);
	sys_sem = NULL;
	return 0;
}
