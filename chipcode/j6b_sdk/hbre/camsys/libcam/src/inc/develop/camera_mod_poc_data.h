//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_mod_poc_data.h
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#ifndef __CAMERA_MOD_POC_DATA_H__
#define __CAMERA_MOD_POC_DATA_H__

#include <stdint.h>

#include "cam_config.h"

#ifdef __cplusplus
extern "C" {
#endif
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define POC_LINK_TO_PORT(map, link) (((map) >> ((link) * 4U)) & 0x3U)

#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
#define GPIO_NUMBER 6
#endif

/**
 * @struct poc_info_s
 * poc module data info struct
 * @NO{S10E02C05}
 */
typedef struct poc_info_s {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7.01
	uint32_t bus_type;
	uint32_t bus_num;
	uint32_t poc_addr;
#ifdef CAM_CONFIG_INFO_LEGACY_COMPATIBLE
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t gpio_num;
	int32_t gpio_pin[GPIO_NUMBER];
	int32_t gpio_level[GPIO_NUMBER];
#endif
	uint32_t gpio_enable;
	uint32_t gpio_levels;
	uint32_t power_delay;
	uint32_t poc_map;
	char *poc_name;
	void *poc_ops;
	void *poc_fd;
	uint32_t poc_mode;
	uint32_t reserved[15];
} poc_info_t;

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_MOD_POC_DATA_H__ */


