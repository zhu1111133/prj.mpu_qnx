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

#include "system_control.h"
#include "system_interrupts.h"
#include "system_isp_io.h" //system_isp_init, system_isp_deinit
#include "acamera_interrupts.h" // For acamera_interrupt_*
#include "isp_interrupt_work.h"
#include "hb_comm_isp.h"
void bsp_init(uint32_t hw_id)
{
	system_isp_init(hw_id);

	/* Register access is now ready so we can setup interrupt registers. */
	acamera_interrupt_disable(hw_id);
	system_interrupts_set_handler(hw_id, acamera_interrupt_handler, NULL);

	acamera_interrupt_init(hw_id);

	/* Only enable interrupts once the system handler is ready. */
	acamera_interrupt_enable(hw_id);
}

void bsp_interrupts_destroy(uint32_t hw_id)
{
	acamera_interrupt_deinit(hw_id);
	system_interrupts_clear_handler(hw_id);
}
void bsp_destroy(uint32_t hw_id)
{
	system_isp_deinit(hw_id);
}
