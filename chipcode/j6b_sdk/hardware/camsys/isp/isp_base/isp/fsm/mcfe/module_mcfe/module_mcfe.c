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
 * Headers
 **************************************************/
#include "module_mcfe.h"
#include "system_stdlib.h"
#include "module_mcfe_common.h"
#include "module_mcfe_service.h"
#include "isp.h"
#include "acamera_frontend_config.h"
#include "isp_supply_driver.h"

/**************************************************
 * Static globals
 **************************************************/
static module_mcfe_config_t mcfe_module_config[ISP_IP_MAX] = { 0 };

// External functions
int module_mcfe_get_slot_id_for_input(uint32_t hw_id, int input, int first_only)
{
	// Error handler
	if (mcfe_module_config[hw_id].initialized == 0) {
		return -1;
	} else if ((input < 0) || (input >= MODULE_MCFE_INPUT_PORT_MAX)) {
		return -1;
	}

	if (first_only) {
		int i, slot_id;
		if ((slot_id = mcfe_module_config[hw_id].video_input_table[input]) != -1) {
			for (i = 0; i < input; i++) {
				if (mcfe_module_config[hw_id].video_input_table[i] == slot_id) {
					return -1;
				}
			}
		}
	}

	return mcfe_module_config[hw_id].video_input_table[input];
}

int module_mcfe_get_input_for_slot_id(uint32_t hw_id, int slot_id)
{
	int input;
	int retval = -1;

	// Error handler
	if (mcfe_module_config[hw_id].initialized == 0) {
		return retval;
	}

	for (input = 0; input < MODULE_MCFE_INPUT_PORT_MAX; input++) {
		if (mcfe_module_config[hw_id].video_input_table[input] == slot_id) {
			retval = input;
		}
	}

	return retval;
}

int module_mcfe_get_free_inputs_for_slot_id(uint32_t hw_id, int slot_id)
{
	int i, retval = 0;

	// Error handler
	if (mcfe_module_config[hw_id].initialized == 0) {
		return retval;
	}

	// Look for slots on all inputs
	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		if ((mcfe_module_config[hw_id].video_input_table[i] == -1) || (mcfe_module_config[hw_id].video_input_table[i] == slot_id)) {
			retval++;
		}
	}

	return retval;
}

/**************************************************
 * Init, deinit
 **************************************************/
int module_mcfe_init(uint32_t hw_id)
{
	int i, rc = MCFE_ERR_NONE;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
	if ((isp_hw_ctx_t *)HB_NULL == p_hw_ctx) {
		LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null!\n", hw_id, p_hw_ctx);
		return HB_FAILURE;
	}

	// Check if MCFE is already initialized.
	if (mcfe_module_config[hw_id].initialized != 0) {
		return rc;
	}

	LOG(LOG_INFO, "[hw%d]Initializing module_mcfe : E", hw_id);

	// Initialize MCFE instance.
	system_memset(&mcfe_module_config[hw_id], 0x0, sizeof(module_mcfe_config_t));

	// Initialize video input table. All inputs are free
	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		mcfe_module_config[hw_id].video_input_table[i] = -1;
	}

	mcfe_module_config[hw_id].initialized = 1;
	mcfe_module_config[hw_id].running = 0;

	// initialize service layer
	module_mcfe_service_init(hw_id);

	if ((ISP_HBLANK_MIN <= p_hw_ctx->isp_blanking) && (ISP_HBLANK_MAX >= p_hw_ctx->isp_blanking)) {
		mcfe_hwif_mcfe_output_hblank_write(hw_id, p_hw_ctx->isp_blanking);
	} else {
		mcfe_hwif_mcfe_output_hblank_write(hw_id, ISP_HBLANK_DEFAULT);
	}

	system_isp_write_32(phy_addr_isp(hw_id) + 0x404, 0x03c001e0);
	system_isp_write_32(phy_addr_isp(hw_id) + 0x408, 0x03c001e0);
	system_isp_write_32(phy_addr_isp(hw_id) + 0x40c, 0x03c001e0);
	system_isp_write_32(phy_addr_isp(hw_id) + 0x410, 0x03c001e0);
	acamera_frontend_mcfe_enable_flow_control_write(phy_addr_isp(hw_id), 1);

	system_isp_write_32(phy_addr_isp(hw_id) + 0x72c, 0x00f000f0);
	system_isp_write_32(phy_addr_isp(hw_id) + 0x730, 0x00f000f0);
	acamera_frontend_mcbe_enable_flow_control_write(phy_addr_isp(hw_id), 1);
	acamera_frontend_mcbe_enable_output_3_control_write(phy_addr_isp(hw_id), 0);

	LOG(LOG_INFO, "[hw%d]Initializing module_mcfe : X", hw_id);

	return rc;
}

int module_mcfe_deinit(uint32_t hw_id)
{
	int rc = MCFE_ERR_NONE;

	LOG(LOG_INFO, "[hw%d]De-initializing module_mcfe : E", hw_id);

	// Error handler
	if (mcfe_module_config[hw_id].initialized == 0) {
		LOG(LOG_ERR, "[hw%d]Error, MCFE module is not initialized.", hw_id);
		return MCFE_ERR_NOT_INIT;
	} else if (mcfe_module_config[hw_id].running != 0) {
		LOG(LOG_ERR, "[hw%d]Error, MCFE module is still running.", hw_id);
		return MCFE_ERR_NOT_RUN;
	}

	// Initialize service layer with defaults
	//module_mcfe_service_init(hw_id);

	// Deinitialize MCFE instance.
	mcfe_module_config[hw_id].initialized = 0;

	LOG(LOG_INFO, "[hw%d]De-initializing module_mcfe : X", hw_id);

	return rc;
}

int module_mcfe_start(uint32_t hw_id)
{
	int rc = MCFE_ERR_NONE;

	LOG(LOG_INFO, "[hw%d]Starting module_mcfe : E", hw_id);

	// Error handler
	if (mcfe_module_config[hw_id].initialized == 0) {
		LOG(LOG_ERR, "[hw%d]Error, MCFE module is not initialized.", hw_id);
		return MCFE_ERR_NOT_INIT;
	} else if (mcfe_module_config[hw_id].running != 0) {
		LOG(LOG_ERR, "[hw%d]Error, MCFE module is already running.", hw_id);
		return MCFE_ERR_NOT_RUN;
	}

	// Update mcfe scheduler mode
	rc = module_mcfe_scheduler_set_mode(hw_id, MODULE_MCFE_SCHED_MODE_MANUAL);
	if (rc != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d]Error, failed to set scheduler mode.", hw_id);
		return rc;
	}

	rc = module_mcfe_scheduler_start(hw_id);
	if (rc != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d]Error, failed to start scheduler.", hw_id);
		return rc;
	}

	mcfe_module_config[hw_id].running = 1;
	LOG(LOG_INFO, "[hw%d]Starting module_mcfe : X", hw_id);

	return rc;
}

int module_mcfe_stop(uint32_t hw_id)
{
	int rc = MCFE_ERR_NONE;

	LOG(LOG_INFO, "[hw%d]Stopping module_mcfe : E", hw_id);

	// Error handler
	if (mcfe_module_config[hw_id].initialized == 0) {
		LOG(LOG_ERR, "[hw%d]Error, MCFE module is not initialized.", hw_id);
		return MCFE_ERR_NOT_INIT;
	} else if (mcfe_module_config[hw_id].running == 0) {
		LOG(LOG_ERR, "[hw%d]Error, MCFE module is not running.", hw_id);
		return MCFE_ERR_NOT_RUN;
	}

	module_mcfe_scheduler_stop(hw_id);
	rc = module_mcfe_check_scheduler_status(hw_id, 0, 20, 1000);
	if (rc != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d]Error, failed to stop MCFE scheduler.", hw_id);
		return rc;
	}

	// Update MCFE status.
	mcfe_module_config[hw_id].running = 0;

	LOG(LOG_INFO, "[hw%d]Stopping module_mcfe : X", hw_id);

	return rc;
}

int module_mcfe_update_inputs(uint32_t hw_id)
{
	int i;

	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		mcfe_slot_id_t slot_id;

		// search slot id with input id
		int rc = module_mcfe_slot_get_slot_id_with_input_id(hw_id, &slot_id, i);
		if (rc == MCFE_ERR_NO_RES) {
			mcfe_module_config[hw_id].video_input_table[i] = -1;
			continue;
		}

		if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to get slot id for input %d (rc = %d)\n", hw_id, slot_id, i, rc);
			return rc;
		}

		// update table
		mcfe_module_config[hw_id].video_input_table[i] = slot_id;
	}

	return MCFE_ERR_NONE;
}
