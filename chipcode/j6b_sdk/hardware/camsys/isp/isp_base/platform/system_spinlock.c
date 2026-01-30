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


#include "system_spinlock.h"
#include "osal_spinlock.h"

int system_spinlock_init(sys_spinlock *lock)
{
	osal_spinlock_t *slock = osal_kmalloc(sizeof(osal_spinlock_t), OSAL_KMALLOC_KERNEL| __GFP_NOFAIL);

	if (slock) {
		*lock = slock;
		osal_spin_init(slock);
	}

	return slock ? 0 : -1;
}

unsigned long long system_spinlock_lock(sys_spinlock lock)
{
	unsigned long long flags = 0;
	osal_spinlock_t *slock = (osal_spinlock_t *)lock;

	osal_spin_lock_irqsave(slock, (uint64_t *)&flags);

	return flags;
}

void system_spinlock_unlock(sys_spinlock lock, unsigned long long flags)
{
	osal_spinlock_t *slock = (osal_spinlock_t *)lock;

	osal_spin_unlock_irqrestore(slock, (uint64_t *)&flags);
}

void system_spinlock_destroy(sys_spinlock lock)
{
	osal_spinlock_t *slock = (osal_spinlock_t *)lock;

	if (slock) {
		osal_kfree(slock);
		slock = NULL;
	}
}
