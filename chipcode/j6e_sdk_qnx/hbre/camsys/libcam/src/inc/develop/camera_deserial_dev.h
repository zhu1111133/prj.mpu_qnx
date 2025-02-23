/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_deserial_dev.h
 *
 * @NO{S10E02C05}
 * @ASIL{B}
 */

#ifndef __CAMERA_DESERIAL_DEV_H__
#define __CAMERA_DESERIAL_DEV_H__

#include <stdint.h>
#ifndef HOBOT_MCU_CAMSYS
#include <sys/ioctl.h>
#ifndef _IOC_NR
#define _IOC_NR(nr)		(((nr) >> 0) & ((1 << 8) - 1))
#endif
#endif

#include "camera_mod_deserial_data.h"
#include "bosch_camera_deserial_dev.h"
#include "hobot_deserial_uapi.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @def CAM_CONFIG_DESERIAL_DEV_PATH
 * deserial dev path fromat string
 */
#ifdef CAM_CONFIG_DESERIAL_DEV_PATH
#define DESERIAL_DEV_PATH	CAM_CONFIG_DESERIAL_DEV_PATH
#else
#define DESERIAL_DEV_PATH	"/dev/deserial_%d"
#endif

/**
 * @def DESERIAL_DEV_NAME_LEN
 * deserial dev name string length
 */
#define DESERIAL_DEV_NAME_LEN	(32)

typedef int32_t (*DESERIAL_INFO_DATA_FILL_FUNC)(deserial_info_t *des_if, deserial_info_data_t *data);

/* internal apis */
extern int32_t camera_deserial_dev_open(deserial_info_t *des_if);
extern int32_t camera_deserial_dev_nodrv(deserial_info_t *des_if);
extern int32_t camera_deserial_dev_close(deserial_info_t *des_if);
extern int32_t camera_deserial_dev_info_init(deserial_info_t *des_if, DESERIAL_INFO_DATA_FILL_FUNC fill);
extern int32_t camera_deserial_dev_init_req(deserial_info_t *des_if, int32_t timeout);
extern int32_t camera_deserial_dev_init_result(deserial_info_t *des_if, int32_t result);
extern int32_t camera_deserial_dev_deinit(deserial_info_t *des_if);
extern int32_t camera_deserial_dev_start_req(deserial_info_t *des_if, int32_t timeout);
extern int32_t camera_deserial_dev_start_result(deserial_info_t *des_if, int32_t result);
extern int32_t camera_deserial_dev_stop(deserial_info_t *des_if);
extern int32_t camera_deserial_dev_pre_req(int32_t deserial_index, int32_t type, int32_t timeout);
extern int32_t camera_deserial_dev_pre_result(int32_t deserial_index, int32_t type, int32_t result);
extern int32_t camera_deserial_dev_stream_get(deserial_info_t *des_if, deserial_op_info_t *op_info);
extern int32_t camera_deserial_dev_stream_is_onging(deserial_info_t *des_if, int32_t *allow_start);
extern int32_t camera_deserial_dev_poll_wait(deserial_info_t *des_if);
extern int32_t camera_deserial_dev_stream_put(deserial_info_t *des_if, int32_t result);
extern int32_t camera_deserial_dev_stream_on(deserial_info_t *des_if, int32_t link);
extern int32_t camera_deserial_dev_stream_off(deserial_info_t *des_if, int32_t link);
extern int32_t camera_deserial_dev_get_version(deserial_info_t *des_if, deserial_version_info_t *ver);
extern int32_t camera_deserial_dev_state_check(deserial_info_t *des_if, uint32_t check_id);
extern int32_t camera_deserial_dev_state_confirm(deserial_info_t *des_if, uint32_t confirm_id);
extern int32_t camera_deserial_dev_state_clear(deserial_info_t *des_if, uint32_t clear_id);

/*get mcu init flag*/
extern int32_t camera_deserial_dev_get_mcu_init_flag(deserial_info_t *des_if);

#ifdef __cplusplus
}
#endif

#endif /* __CAMERA_DESERIAL_DEV_H___CAMERA_SENSOR_DEV_H__ */


