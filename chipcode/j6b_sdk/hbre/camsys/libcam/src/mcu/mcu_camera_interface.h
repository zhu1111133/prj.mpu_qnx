//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef __MCU_CAMERA_INTERFACE_H__
#define __MCU_CAMERA_INTERFACE_H__

#include "camera_json_data.h"

#define BIT_24       (0xFFFFFF)
#define BIT_8        (0xFF)
#define BIT_6        (0x3F)
#define BIT_2        (0x3)

typedef struct {
    uint32_t deserial_en;      // bit en, bit:0 - 5
    uint32_t port_en;          // bit en, bit:0 - 23
} camera_cfg_status_t;

typedef struct {
    uint32_t vin_node_en;      // bit en, bit:0 - 7
    uint32_t isp_node_en;      // bit en, bit:0 - 7
    uint32_t pym_node_en;      // bit en, bit:0 - 7
    uint32_t gdc_node_en;      // bit en, bit:0 - 7
} pipeline_cfg_status_t;

typedef struct {
    uint32_t pipeline_en[24];
} vpf_cfg_status_t;

typedef struct {
    camera_cfg_status_t  camera_cfg_status;
    vpf_cfg_status_t     vpf_cfg_status;
} camsys_cfg_status;

typedef struct {
	sensor_info_t *sen[CAM_CONFIG_CAMERA_MAX];
	calib_info_t *calib[CAM_CONFIG_CAMERA_MAX];
	deserial_info_t *des[CAM_CONFIG_DESERIAL_MAX];
	poc_info_t *poc[CAM_CONFIG_DESERIAL_MAX];
	txser_info_t *txs[CAM_CONFIG_TXSER_MAX];
} camera_global_data_t;

int32_t hbn_camera_start(int32_t port);

int32_t hbn_camera_stop(int32_t port);

int32_t hbn_camera_reset(int32_t port);

int32_t hbn_camera_deinit(void);

int32_t hbn_camera_init(camera_json_cfg_t *jcfg);

#endif // __MCU_CAMERA_INTERFACE_H__

