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

#include "isp_params.h"
#include "acamera_command_api.h"
#include "acamera_configuration.h"
#include "revision.h"

// External parameter handler functions declaration
extern uint8_t system_logger_level(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value);
extern uint8_t system_logger_mask(void *instance, uint32_t value, uint8_t direction, uint32_t *ret_value);

// SYSTEM_LOGGER_LEVEL_PARAM values list
static param_list_value system_logger_level_param_values_list[] = {
	// List size
	{ 9, 0x0 },
	{ SYSTEM_LOGGER_DEBUG, 0x0 },
	{ SYSTEM_LOGGER_INFO, 0x0 },
	{ SYSTEM_LOGGER_NOTICE, 0x0 },
	{ SYSTEM_LOGGER_WARNING, 0x0 },
	{ SYSTEM_LOGGER_ERROR, 0x0 },
	{ SYSTEM_LOGGER_CRITICAL, 0x0 },
	{ SYSTEM_LOGGER_ALERT, 0x0 },
	{ SYSTEM_LOGGER_EMERG, 0x0 },
	{ SYSTEM_LOGGER_NOTHING, 0x0 }
};

// Initialize isp parameters with default values
void init_isp_params(isp_params *params)
{
	if (params == NULL) {
		return;
	}

	// ACTIVE_CONTEXT_PARAM
	params->params[0].value = 0x00000000;
	params->params[0].default_value = 0x00000000;
	params->params[0].min = 0;
	params->params[0].max = (FIRMWARE_SENSOR_NUMBER - 1);
	params->params[0].flags = (PARAM_FLAG_READ | PARAM_FLAG_WRITE);
	params->params[0].values_list = NULL;
	params->params[0].param_handler = NULL;

	// CONTEXT_NUMBER_PARAM
	params->params[1].value = FIRMWARE_SENSOR_NUMBER;
	params->params[1].default_value = FIRMWARE_SENSOR_NUMBER;
	params->params[1].min = 0x00000000;
	params->params[1].max = 0xFFFFFFFF;
	params->params[1].flags = (PARAM_FLAG_READ);
	params->params[1].values_list = NULL;
	params->params[1].param_handler = NULL;

	// FW_REVISION_PARAM
	params->params[2].value = FIRMWARE_REVISION;
	params->params[2].default_value = FIRMWARE_REVISION;
	params->params[2].min = 0x00000000;
	params->params[2].max = 0xFFFFFFFF;
	params->params[2].flags = (PARAM_FLAG_READ);
	params->params[2].values_list = NULL;
	params->params[2].param_handler = NULL;

	// SYSTEM_LOGGER_LEVEL_PARAM
	params->params[3].value = SYSTEM_LOGGER_NOTICE;
	params->params[3].default_value = SYSTEM_LOGGER_NOTICE;
	params->params[3].min = 0x00000000;
	params->params[3].max = 0xFFFFFFFF;
	params->params[3].flags = (PARAM_FLAG_HANDLER_FUNCTION | PARAM_FLAG_READ | PARAM_FLAG_WRITE);
	params->params[3].values_list = system_logger_level_param_values_list;
	params->params[3].param_handler = system_logger_level;

	// SYSTEM_LOGGER_MASK_PARAM
	params->params[4].value = 0xFFFFFFFF;
	params->params[4].default_value = 0xFFFFFFFF;
	params->params[4].min = 0;
	params->params[4].max = 0xFFFFFFFF;
	params->params[4].flags = (PARAM_FLAG_HANDLER_FUNCTION | PARAM_FLAG_READ | PARAM_FLAG_WRITE);
	params->params[4].values_list = NULL;
	params->params[4].param_handler = system_logger_mask;

	// ACTIVE_HARDWARE_PARAM
	params->params[5].value = 0x00000000;
	params->params[5].default_value = 0x00000000;
	params->params[5].min = 0;
	params->params[5].max = (ISP_IP_MAX - 1);
	params->params[5].flags = (PARAM_FLAG_READ | PARAM_FLAG_WRITE);
	params->params[5].values_list = NULL;
	params->params[5].param_handler = NULL;

	// CONTEXT_MASK_PARAM
	params->params[6].value = 0;
	params->params[6].default_value = 0;
	params->params[6].min = 0x00000000;
	params->params[6].max = 0xFFFFFFFF;
	params->params[6].flags = ( PARAM_FLAG_READ | PARAM_FLAG_WRITE );
	params->params[6].values_list = NULL;
	params->params[6].param_handler = NULL;

	// OSD_ACTIVE_PARAM
	params->params[7].value = 0;
	params->params[7].default_value = 0;
	params->params[7].min = 0;
	params->params[7].max = 1;
	params->params[7].flags = ( PARAM_FLAG_READ | PARAM_FLAG_WRITE );
	params->params[7].values_list = NULL;
	params->params[7].param_handler = NULL;
}
