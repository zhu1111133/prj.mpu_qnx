/*    Copyright (C) 2018 Horizon Inc.
 *
 *    This program is free software; you can redistribute it and/or modify
 *    it under the terms of the GNU General Public License as published by
 *    the Free Software Foundation; either version 2 of the License, or
 *    (at your option) any later version.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    GNU General Public License for more details.
 */

/**
 * @file camera_subdev.h
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#ifndef DRIVERS_MEDIA_PLATFORM_HOBOT_SENSOR_INC_CAMERA_SUBDEV_H_
//coverity[misra_c_2012_rule_5_4_violation:SUPPRESS], ## violation reason SYSSW_V_5.4_01
#define DRIVERS_MEDIA_PLATFORM_HOBOT_SENSOR_INC_CAMERA_SUBDEV_H_

#include "common_camera.h"
#include "hobot_sensor_uapi.h"
#if defined __QNX__
#include "camsys.h"
#endif

#ifdef CONFIG_HOBOT_SENSOR_NUM
#define CAMERA_TOTAL_NUMBER  	CONFIG_HOBOT_SENSOR_NUM
#else
#define CAMERA_TOTAL_NUMBER	(24u)
#endif
#define FIRMWARE_CONTEXT_NUMBER CAMERA_TOTAL_NUMBER
#define HARDWARE_BUF_NUMBER 4u
#define SENSOR_WRITE_ENABLE (1u)
#define SENSOR_WRITE_DISABLE (0u)

#define I2C_BUS  0u
#define SPI_BUS  1u
#define SENSOR_ADDR_IGNORE 0xFFu

#define CALL_CISOPS(s, op, args...) (((s)->cis_ops->op) ? ((s)->cis_ops->op(args)) : 0)

/**
 * @enumt camera_IOCTL
 * sensro ioctl for isp operaiton callback
 * @NO{S10E02C08}
 */
enum camera_IOCTL {
	SENSOR_INVALID = 0,
	SENSOR_UPDATE = 1,
	SENSOR_WRITE,
	SENSOR_READ,
	SENSOR_GET_PARAM,
	SENSOR_STREAM_ON,
	SENSOR_STREAM_OFF,
	SENSOR_ALLOC_ANALOG_GAIN,
	SENSOR_ALLOC_DIGITAL_GAIN,
	SENSOR_ALLOC_INTEGRATION_TIME,
	SENSOR_AWB_UPDATE
};

/**
 * @struct sensor_event_header_s
 * sensro event handle struct for control
 * @NO{S10E02C08}
 */
typedef struct sensor_event_header_s{
        osal_list_head_t list_free;
        osal_list_head_t list_busy;
        osal_spinlock_t lock;
        struct work_struct updata_work;
	uint32_t ctx_id;
} sensor_event_header_t;

/**
 * @struct sensor_event_node_s
 * sensro event node struct for control
 * @NO{S10E02C08}
 */
typedef struct sensor_event_node_s{
        osal_list_head_t  list_node;
        uint32_t port;
        uint32_t cmd;
        sensor_priv_t priv_param;
} sensor_event_node_t;

extern struct sensor_isp_ops_s sensor_isp_ops;
extern struct sensor_cim_ops_s sensor_cim_ops;

int32_t camera_subdev_init(void);
void camera_subdev_exit(void);
int common_init(uint8_t chn, uint8_t mode);
void common_exit(uint8_t chn);
extern void wake_up_release_work(uint32_t pipeline);
extern int32_t common_get_param(uint32_t chn, struct _setting_param_t *user_para);
#endif // DRIVERS_MEDIA_PLATFORM_HOBOT_SENSOR_INC_CAMERA_SUBDEV_H_
