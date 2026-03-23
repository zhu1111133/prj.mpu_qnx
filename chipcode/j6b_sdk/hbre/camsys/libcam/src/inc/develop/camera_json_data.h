//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_json_data.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef __CAMERA_JSON_DATA_H__
#define __CAMERA_JSON_DATA_H__

#include "hb_camera_data_config.h"
#include "cam_config.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @struct camera_json_attach_s
 * camera config attach struct from json file parse
 * @NO{S10E02C07}
 */
typedef struct camera_json_attach_s {
	int32_t deserial_index;
	int32_t deserial_link;
} camera_json_attach_t;

/**
 * @struct camera_json_bypass_s
 * camera config bypass struct from json file parse
 * @NO{S10E02C07}
 */
typedef struct camera_json_bypass_s {
	int32_t csi_from[CAMERA_TXS_CSIMAX];
} camera_json_bypass_t;

/**
 * @struct camera_json_cfg_s
 * camera config struct from json file parse
 * @NO{S10E02C07}
 */
typedef struct camera_json_cfg_s {
	deserial_config_t *deserial[CAM_CONFIG_DESERIAL_MAX];
	camera_config_t *sensor[CAM_CONFIG_CAMERA_MAX];
	txser_config_t *txser[CAM_CONFIG_TXSER_MAX];
	camera_global_config_t gconfig;
	camera_json_attach_t attach[CAM_CONFIG_CAMERA_MAX];
	camera_json_bypass_t bypass[CAM_CONFIG_TXSER_MAX];
} camera_json_cfg_t;

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_JSON_DATA_H__ */
