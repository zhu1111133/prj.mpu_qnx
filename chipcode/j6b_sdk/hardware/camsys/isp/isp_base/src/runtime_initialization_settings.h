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

#include "acamera_configuration.h"
#include "acamera_settings.h"

// extern functions for dummy sensor
extern void sensor_init_dummy(void **, uint8_t hw_id, uint8_t slot_id, sensor_control_t *ctrl, const sensor_options_t *const);
extern int32_t get_calibrations_dummy(uint32_t slot_id, uint32_t wdr_mode, void *param);

// Context settings
acamera_settings settings[ISP_IP_MAX][FIRMWARE_CONTEXT_NUMBER] = {
	{
#if ((FIRMWARE_SENSOR_NUMBER) >= 1)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 0,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 2)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 1,

			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 3)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 2,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 4)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 3,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 5)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 4,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},

#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 6)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 5,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},

#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 7)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 5,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},

#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 8)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 7,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},

#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 9)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 8,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 10)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 9,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 11)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 10,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 12)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 11,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 13)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 12,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 14)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 13,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 15)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 14,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 16)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 15,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
	},
	{
#if ((FIRMWARE_SENSOR_NUMBER) >= 1)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 0,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 2)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 1,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 3)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 2,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 4)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 0,
				.preset_mode = 3,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 5)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 4,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 6)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 5,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 7)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 5,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 8)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 7,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},
			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 9)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 8,
			},

			.get_calibrations = get_calibrations_dummy,
			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 10)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 9,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 11)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 10,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 12)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 11,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 13)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 12,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 14)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 13,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 15)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 14,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 16)
		{
			.sensor_init = sensor_init_dummy,
			.sensor_name = "DUMMY",

			.sensor_options = {
				.is_remote = 1,
				.preset_mode = 15,
			},

			.get_calibrations = get_calibrations_dummy,

			.context_options = {
				.cmd_if_is_passive_mode = 0,
			},

			.isp_base = 0,
		},
#endif
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	},
	{
#if ((FIRMWARE_SENSOR_NUMBER) >= 1)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 0,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 2)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 1,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 3)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 2,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 4)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 3,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 5)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 4,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 6)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 5,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 7)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 5,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 8)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 7,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 9)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 8,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 10)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 9,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 11)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 10,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 12)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 11,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 13)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 12,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 14)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 13,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 15)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 14,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 16)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 15,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
	},
	{
#if ((FIRMWARE_SENSOR_NUMBER) >= 1)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 0,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 2)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 1,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 3)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 2,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 4)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 0,
					.preset_mode = 3,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 5)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 4,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 6)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 5,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 7)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 5,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 8)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 7,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},
				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 9)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 8,
				},

				.get_calibrations = get_calibrations_dummy,
				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 10)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 9,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 11)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 10,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 12)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 11,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 13)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 12,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 14)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 13,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 15)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 14,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#if ((FIRMWARE_SENSOR_NUMBER) >= 16)
			{
				.sensor_init = sensor_init_dummy,
				.sensor_name = "DUMMY",

				.sensor_options = {
					.is_remote = 1,
					.preset_mode = 15,
				},

				.get_calibrations = get_calibrations_dummy,

				.context_options = {
					.cmd_if_is_passive_mode = 0,
				},

				.isp_base = 0,
			},
#endif
#endif
	}
};
