//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef __MCU_CAMERA_SENSOR_H__
#define __MCU_CAMERA_SENSOR_H__

#include "hb_camera_data_config.h"
#include "camera_sensor_common.h"
#include "camera_mod_common.h"
#include "camera_mod_deserial_data.h"
#include "camera_mod_sensor_data.h"
#include "camera_sensor_dev.h"

#define BIT(nr)                ((1u) << (nr))

int32_t camera_sensor_dev_tuning_init(sensor_info_t *sen_if, sensor_tuning_data_t *pdata);

int32_t camera_sensor_ops_bind(sensor_info_t *sen_if, calib_info_t *cal_if, deserial_info_t *des_if, int32_t link);

int32_t camera_sensor_config_parse(uint32_t port, camera_config_t *cfg, vcon_attr_t *vcon, sensor_info_t *sen_if);

int32_t camera_sensor_get_csi_attr(sensor_info_t *sen_if, csi_attr_t *csi_attr);

int32_t camera_sensor_init(sensor_info_t *sen_if);

int32_t camera_sensor_deinit(sensor_info_t *sen_if);

int32_t camera_sensor_start(sensor_info_t *sen_if);

int32_t camera_sensor_stop(sensor_info_t *sen_if);

#endif // __MCU_CAMERA_SENSOR_H__

