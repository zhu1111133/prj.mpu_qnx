/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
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

/**************************************************
 * headers
 **************************************************/

#include "module_mcfe_service.h"
#include "module_mcfe_common.h"
#include "module_mcfe_hwif.h"

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_MCFE
#else
#define CUR_MOD_NAME LOG_MODULE_MCFE
#endif

/**************************************************
 * general functions
 **************************************************/
int module_mcfe_scheduler_init(uint32_t hw_id);
extern int module_mcfe_input_init(uint32_t hw_id);
extern int module_mcfe_slot_init(uint32_t hw_id);
extern int module_mcfe_bufset_init(uint32_t hw_id);

int module_mcfe_service_init(uint32_t hw_id)
{
	int rc = MCFE_ERR_NONE;

	// initialize all mcfe service sub-modules
	mcfe_hwif_scheduler_mode_write(hw_id, 1);

	module_mcfe_input_init(hw_id);
	module_mcfe_slot_init(hw_id);
	module_mcfe_scheduler_init(hw_id);
	module_mcfe_bufset_init(hw_id);

	return rc;
}

/**************************************************
 * scheduler control interface
 **************************************************/
static module_mcfe_sched_mode_t sched_mode[ISP_IP_MAX] = { MODULE_MCFE_SCHED_MODE_MAX, MODULE_MCFE_SCHED_MODE_MAX };

int module_mcfe_scheduler_init(uint32_t hw_id)
{
	mcfe_hwif_scheduler_mode_write(hw_id, 0);
	sched_mode[hw_id] = MODULE_MCFE_SCHED_MODE_MAX;

	return MCFE_ERR_NONE;
}

int module_mcfe_scheduler_set_mode(uint32_t hw_id, module_mcfe_sched_mode_t mode)
{
	int rc = MCFE_ERR_NONE;

	// error handler
	if (mcfe_hwif_scheduler_mode_read(hw_id) != 0) {
		LOG(LOG_ERR, "[hw%d]Error, can't config while scheduler is running.", hw_id);
		return MCFE_ERR_BUSY;
	} else if (mode >= MODULE_MCFE_SCHED_MODE_MAX) {
		LOG(LOG_ERR, "[hw%d]Error, invalid scheduler mode.", hw_id);
		return MCFE_ERR_INV_PARM;
	}

	// configure scheduler with parameter
	sched_mode[hw_id] = mode;

	return rc;
}

int module_mcfe_scheduler_start(uint32_t hw_id)
{
	int rc = MCFE_ERR_NONE;

	// error handler
	if (mcfe_hwif_scheduler_mode_read(hw_id) != 0) {
		LOG(LOG_ERR, "[hw%d]Error, scheduler is already running.", hw_id);
		return MCFE_ERR_BUSY;
	} else if (sched_mode[hw_id] >= MODULE_MCFE_SCHED_MODE_MAX) {
		LOG(LOG_ERR, "[hw%d]Error, scheduler is not configured yet.", hw_id);
		return MCFE_ERR_INV_PARM;
	}

	// start scheduler
	mcfe_hwif_scheduler_mode_write(hw_id, sched_mode[hw_id]);

	return rc;
}

int module_mcfe_scheduler_stop(uint32_t hw_id)
{
	int rc = MCFE_ERR_NONE;

	// error handler
	if (mcfe_hwif_scheduler_mode_read(hw_id) == 0) {
		LOG(LOG_ERR, "[hw%d]Error, scheduler is not running.", hw_id);
		return MCFE_ERR_NOT_RUN;
	}

	// stop scheduler
	mcfe_hwif_scheduler_mode_write(hw_id, 0);

	return rc;
}
