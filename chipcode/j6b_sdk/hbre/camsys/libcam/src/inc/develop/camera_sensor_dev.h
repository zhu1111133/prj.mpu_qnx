//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_sensor_dev.h
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#ifndef __CAMERA_SENSOR_DEV_H__
#define __CAMERA_SENSOR_DEV_H__

#include <stdint.h>
#ifndef HOBOT_MCU_CAMSYS
#include <sys/ioctl.h>
#endif

#include "hb_camera_data_info.h"

#include "camera_mod_sensor_data.h"
#include "camera_mod_calib_data.h"

#include "cam_config.h"

#include "hobot_sensor_uapi.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @def SENSOR_DEV_PATH
 * sensor dev path fromat string
 */
#ifdef CAM_CONFIG_SENSOR_DEV_PATH
#define SENSOR_DEV_PATH		CAM_CONFIG_SENSOR_DEV_PATH
#else
#define SENSOR_DEV_PATH		"/dev/port_%d"
#endif

/**
 * @def SENSOR_CDEV_PATH
 * sensor ctrl dev path string
 */
#ifdef CAM_CONFIG_SENSOR_CDEV_PATH
#define SENSOR_CDEV_PATH	CAM_CONFIG_SENSOR_CDEV_PATH
#else
#define SENSOR_CDEV_PATH	"/dev/sensor_ctrl"
#endif

/**
 * @def SENSOR_IDEV_PATH
 * sensor iq(calib) dev path string
 */
#ifdef CAM_CONFIG_SENSOR_IDEV_PATH
#define SENSOR_IDEV_PATH	CAM_CONFIG_SENSOR_IDEV_PATH
#else
#define SENSOR_IDEV_PATH	"/dev/sensor_iq_calib"
#endif

#define CAM_SENSOR_CPHY_LANE_DEFAULT		(3u)
#define CAM_SENSOR_DPHY_LANE_DEFAULT		(4u)
#define CAM_SENSOR_CSI_SPEED_1V_DEFAULT	(1200u)
#define CAM_SENSOR_CSI_DATATYPE_DEFAULT	(0x2C)

/**
 * @def SENSOR_DEV_NAME_LEN
 * sensor dev name string length
 */
#define SENSOR_DEV_NAME_LEN	(32)

#define SENSOR_SHARE_AE_FLAG	(0xA0u)
#define SENSOR_AE_SHARE_FLAG(src, user) \
				(((SENSOR_SHARE_AE_FLAG | (src)) << 16) | (user))
#define SENSOR_AE_SHARE_SRC(flag) ((((((uint32_t)flag) >> 16U) & 0xE0U) == SENSOR_SHARE_AE_FLAG) ? \
				(((flag) >> 16) & 0x1F) : (int32_t)-1);
#define SENSOR_AE_SHARE_USER(flag) ((((((uint32_t)flag) >> 16U) & 0xE0U) == SENSOR_SHARE_AE_FLAG) ? \
				((flag) & 0xFFFF) : (int32_t)-1);

static void inline sensor_data_bayer_fill(sensor_data_t *sd,
	uint32_t data_width, uint32_t bayer_start, uint32_t bayer_pattern) {
	sd->data_width = data_width;
	sd->bayer_start = bayer_start;
	sd->bayer_pattern = bayer_pattern;
}
static void inline sensor_data_bits_fill(sensor_data_t *sd, uint32_t exposure_max_bit_width) {
	sd->exposure_max_bit_width = exposure_max_bit_width;
}

/* funcs call for fill */
typedef int32_t (*sensor_data_fill)(sensor_info_t *sen_if, sensor_data_t *sensor_data);
typedef int32_t (*sensor_awb_fill)(sensor_info_t *sen_if, sensor_awb_ctrl_t *sensor_awb);
typedef int32_t (*sensor_ae_fill)(sensor_info_t *sen_if, void *sensor_ae);
typedef int32_t (*sensor_ctrl_fill)(sensor_info_t *sen_if, stream_ctrl_t *stream_ctrl);

/* internal dev apis */
extern int32_t camera_sensor_dev_open(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_nodrv(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_close(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_tuning_init(sensor_info_t *sen_if, sensor_tuning_data_t *pdata);
extern int32_t camera_sensor_dev_tuning_fill_init(sensor_info_t *sen_if, sensor_data_fill snsf, sensor_awb_fill awbf, sensor_ae_fill aef, sensor_ctrl_fill ctlf);
extern int32_t camera_sensor_dev_ae_share(sensor_info_t *sen_if, uint32_t ae_share_flag);
extern int32_t camera_sensor_dev_input_param(sensor_info_t *sen_if, sensor_input_param_t *input_param);
extern int32_t camera_sensor_dev_set_intrinsic_param(sensor_info_t *sen_if,  cam_usr_info_t *sp);
extern int32_t camera_sensor_dev_get_intrinsic_param(sensor_info_t *sen_if,  cam_usr_info_t *sp);
extern int32_t camera_sensor_dev_init_req(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_init_result(sensor_info_t *sen_if, int32_t result);
extern int32_t camera_sensor_dev_deinit(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_start(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_stop(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_event_get(sensor_info_t *sen_if, sensor_event_info_t *event);
extern int32_t camera_sensor_dev_event_put(sensor_info_t *sen_if, int32_t result);
extern int32_t camera_sensor_dev_update_ae_info(sensor_info_t *sen_if, camera_ae_info_t *ae_info);
extern int32_t camera_sensor_dev_get_version(sensor_info_t *sen_if, sensor_version_info_t *ver);
extern int32_t camera_sensor_dev_wait_fe(sensor_info_t *sen_if);
extern int32_t camera_sensor_dev_pre_start(sensor_info_t *sen_if);

/* internal cdev apis */
extern int32_t camera_sensor_cdev_open(sensor_info_t *sen_if);
extern int32_t camera_sensor_cdev_close(sensor_info_t *sen_if);
extern int32_t camera_sensor_cdev_info_sync(sensor_info_t *sen_if, sensor_ctrl_info_t *info);
extern int32_t camera_sensor_cdev_result(sensor_info_t *sen_if, sensor_ctrl_result_t *res);
extern int32_t camera_sensor_cdev_get_version(sensor_info_t *sen_if, sensor_version_info_t *ver);

/* internale idev apis */
extern int32_t camera_sensor_idev_open(calib_info_t *cal_if);
extern int32_t camera_sensor_idev_close(calib_info_t *cal_if);
extern int32_t camera_sensor_idev_totalsize(calib_info_t *cal_if);
extern int32_t camera_sensor_idev_init(calib_info_t *cal_if, camera_calib_t *pcalib);
extern int32_t camera_sensor_idev_deinit(calib_info_t *cal_if, camera_calib_t *pcalib);
extern int32_t camera_sensor_idev_get_version(calib_info_t *cal_if, sensor_version_info_t *ver);
#ifdef __QNX__
extern int32_t camera_sensor_idev_get_share_handle(calib_info_t *cal_if, calib_buf_t *arg);
extern int32_t camera_sensor_idev_put_share_handle(calib_info_t *cal_if, calib_buf_t *arg);
#endif

/*get mcu init flag*/
extern int32_t camera_sensor_dev_get_mcu_init_flag(sensor_info_t *sen_if);
#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_SENSOR_DEV_H__ */

