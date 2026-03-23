//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file cam_common.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef __CAM_COMMON_H__
#define __CAM_COMMON_H__

/* dummy for legacy header */
#include "hb_camera_data_info.h"
#include "hb_camera_error.h"

#include "camera_mod_sensor.h"
#include "camera_mod_deserial.h"
#include "camera_sensor_dev.h"

#include "cam_data_info.h"

#define CAM_MAX_NUM		(CAM_CONFIG_CAMERA_MAX)
#define DES_MAX_NUM		(CAM_CONFIG_DESERIAL_MAX)
#define MAX_NUM_LENGTH		(128)
#define I2C_BLOCK_MAX		(30)

typedef sensor_tuning_data_t	sensor_turning_data_t;
#define SENSOR_TURNING_PARAM    SENSOR_TUNING_PARAM

/* deserail driver adapt */
#if defined HOBOT_MCU_CAMSYS || !defined CAMERA_FRAMEWORK_HBN
#define vin_deserial_state_check(des_if, id)		({int32_t __ret = 0; __ret;})
#define vin_deserial_state_confirm(des_if, id)		({int32_t __ret = 0; __ret;})
#define vin_deserial_state_clear(des_if, id)		({int32_t __ret = 0; __ret;})
#else
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include "camera_deserial_dev.h"
#define vin_deserial_state_check(des_if, id)		camera_deserial_dev_state_check(des_if, id)
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define vin_deserial_state_confirm(des_if, link)	camera_deserial_dev_state_confirm(des_if, link)
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#define vin_deserial_state_clear(des_if, link)		camera_deserial_dev_state_clear(des_if, link)
#endif

/* sensor driver adapt */
#ifdef CAMERA_FRAMEWORK_HBN
#define vin_sensor_tuning_init(sen_if, pdata)		camera_sensor_dev_tuning_init(sen_if, pdata)
#endif

/* compatibility legacy camera error macro */
#define HB_CAM_PARSE_BOARD_CFG_FAIL	HBN_STATUS_CAM_PRIV_ERROR(0)
#define HB_CAM_PARSE_MIPI_CFG_FAIL	HBN_STATUS_CAM_PRIV_ERROR(1)
#define HB_CAM_DLOPEN_LIBRARY_FAIL	HBN_STATUS_CAM_PRIV_ERROR(2)
#define HB_CAM_INIT_FAIL		HBN_STATUS_CAM_PRIV_ERROR(3)
#define HB_CAM_DEINIT_FAIL		HBN_STATUS_CAM_PRIV_ERROR(4)
#define HB_CAM_START_FAIL		HBN_STATUS_CAM_PRIV_ERROR(5)
#define HB_CAM_STOP_FAIL		HBN_STATUS_CAM_PRIV_ERROR(6)
#define HB_CAM_I2C_WRITE_FAIL		HBN_STATUS_CAM_PRIV_ERROR(7)
#define HB_CAM_I2C_WRITE_BYTE_FAIL	HBN_STATUS_CAM_PRIV_ERROR(8)
#define HB_CAM_I2C_WRITE_BLOCK_FAIL	HBN_STATUS_CAM_PRIV_ERROR(9)
#define HB_CAM_I2C_READ_BLOCK_FAIL	HBN_STATUS_CAM_PRIV_ERROR(10)
#define HB_CAM_DYNAMIC_SWITCH_FAIL	HBN_STATUS_CAM_PRIV_ERROR(11)
#define HB_CAM_DYNAMIC_SWITCH_FPS_FAIL	HBN_STATUS_CAM_PRIV_ERROR(12)
#define HB_CAM_SERDES_POWERON_FAIL	HBN_STATUS_CAM_PRIV_ERROR(13)
#define HB_CAM_SERDES_CONFIG_FAIL	HBN_STATUS_CAM_PRIV_ERROR(14)
#define HB_CAM_SERDES_STREAM_ON_FAIL	HBN_STATUS_CAM_PRIV_ERROR(15)
#define HB_CAM_SERDES_STREAM_OFF_FAIL	HBN_STATUS_CAM_PRIV_ERROR(16)
#define HB_CAM_SENSOR_POWERON_FAIL	HBN_STATUS_CAM_PRIV_ERROR(17)
#define HB_CAM_SENSOR_POWEROFF_FAIL	HBN_STATUS_CAM_PRIV_ERROR(18)
#define HB_CAM_START_PHYSICAL_FAIL	HBN_STATUS_CAM_PRIV_ERROR(19)
#define HB_CAM_SPI_WRITE_BLOCK_FAIL	HBN_STATUS_CAM_PRIV_ERROR(20)
#define HB_CAM_SPI_READ_BLOCK_FAIL	HBN_STATUS_CAM_PRIV_ERROR(21)
#define HB_CAM_INVALID_PARAM		HBN_STATUS_CAM_PRIV_ERROR(22)
#define HB_CAM_SET_EX_GAIN_FAIL		HBN_STATUS_CAM_PRIV_ERROR(23)
#define HB_CAM_SET_AWB_FAIL		HBN_STATUS_CAM_PRIV_ERROR(24)
#define HB_CAM_I2C_READ_FAIL		HBN_STATUS_CAM_PRIV_ERROR(25)
#define HB_CAM_I2C_READ_BYTE_FAIL	HBN_STATUS_CAM_PRIV_ERROR(26)
#define HB_CAM_RESET_FAIL		HBN_STATUS_CAM_PRIV_ERROR(27)
#define HB_CAM_OPS_NOT_SUPPORT		HBN_STATUS_CAM_PRIV_ERROR(28)
#define HB_CAM_ISP_POWERON_FAIL		HBN_STATUS_CAM_PRIV_ERROR(29)
#define HB_CAM_ISP_POWEROFF_FAIL	HBN_STATUS_CAM_PRIV_ERROR(30)
#define HB_CAM_ISP_RESET_FAIL		HBN_STATUS_CAM_PRIV_ERROR(31)
#define HB_CAM_ENABLE_CLK_FAIL		HBN_STATUS_CAM_PRIV_ERROR(32)
#define HB_CAM_DISABLE_CLK_FAIL		HBN_STATUS_CAM_PRIV_ERROR(33)
#define HB_CAM_SET_CLK_FAIL		HBN_STATUS_CAM_PRIV_ERROR(34)
#define HB_CAM_DYNAMIC_SWITCH_MODE_FAIL	HBN_STATUS_CAM_PRIV_ERROR(35)
#define HB_CAM_INVALID_OPERATION	HBN_STATUS_CAM_PRIV_ERROR(36)
#define HB_CAM_IPI_RESET_FAIL		HBN_STATUS_CAM_PRIV_ERROR(37)
#define HB_CAM_SERDES_LIB_OPEN_FAIL	HBN_STATUS_CAM_PRIV_ERROR(38)
#define HB_CAM_SERDES_LIB_OPS_FAIL	HBN_STATUS_CAM_PRIV_ERROR(39)
#define HB_CAM_SERDES_INFO_FAIL		HBN_STATUS_CAM_PRIV_ERROR(40)
#define HB_CAM_EMB_INFO_FAIL		HBN_STATUS_CAM_PRIV_ERROR(41)

#endif /* __CAM_COMMON_H__ */
