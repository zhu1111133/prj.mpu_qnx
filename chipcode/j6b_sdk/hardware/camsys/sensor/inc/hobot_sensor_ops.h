/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_sensor_ops.h
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#ifndef __HOBOT_SENSOR_OPS_H__
#define __HOBOT_SENSOR_OPS_H__

#include "hobot_sensor_osal.h"
#include "hobot_vin_vcon_sub.h"
#include "camera_dev.h"

/**
 * @def SENSOR_NUM_MAX
 * sensor max number
 */
#define SENSOR_NUM_MAX	(32)

/**
 * @def SENSOR_DEV_NAME
 * sensor device name string
 */
#define SENSOR_DEV_NAME	"port_"

#if CAMERA_TOTAL_NUMBER > SENSOR_NUM_MAX
#error CAMERA_TOTAL_NUMBER over SENSOR_NUM_MAX error
#else
#define SENSOR_NUM_DEFAULT	CAMERA_TOTAL_NUMBER
#endif

#define SENSOR_NS2S(ns)		((uint64_t)((ns) / 1000000000U))
#define SENSOR_NS2SNS(ns)	((ns) % 1000000000U)
#define SENSOR_NS2MS(ns)	((ns) / 1000000U)
#define SENSOR_NS2MSNS(ns)	((ns) % 1000000U)
#define SENSOR_NS2FPKS(ns)	((uint32_t)(1000000000000ULL / (ns)))

/**
 * @struct sensor_s
 * sensor driver struct
 * @NO{S10E02C08}
 */
struct sensor_s {
	struct sensor_version_info_s ver;
	struct sensor_device_s *sen;
	struct sensor_device_s *sen_flow[SENSOR_NUM_MAX];
	uint32_t sen_num;
	vcon_cb vcon_event_cb;
};

/* inter apis */
extern struct sensor_s* sensor_global(void);
extern struct sensor_device_s* sensor_dev_get(uint32_t port);
extern struct os_dev* sensor_osdev_get(uint32_t port);
extern struct sensor_device_s* sensor_dev_get_by_flow(int32_t flow_id);
extern int32_t sensor_device_open(struct sensor_device_s *sen);
extern int32_t sensor_device_close(struct sensor_device_s *sen);
extern int32_t sensor_device_ioctl(struct sensor_device_s *sen, uint32_t cmd, unsigned long arg);
extern int32_t sensor_device_status_info_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_cfg_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_iparam_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_regs_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_user_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_frame_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_fps_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_status_fps_record_show(struct sensor_device_s *sen, char *buf);
extern int32_t sensor_device_param_show(struct sensor_device_s *sen, const char *name, char *buf);
extern int32_t sensor_device_param_store(struct sensor_device_s *sen, const char *name, const char *buf, int32_t count);
extern int32_t sensor_streaming_do(struct sensor_device_s *sen, int32_t state);
extern int32_t sensor_device_init(struct sensor_device_s *sen);
extern void sensor_device_exit(struct sensor_device_s *sen);
extern int32_t sensor_release_func(struct sensor_device_s *sen);
extern int32_t sensor_driver_init(void);
extern void sensor_driver_exit(void);
#ifdef __QNX__
extern int sensor_fop_unblock(struct inode *pinode, struct file *pfile);
#endif

#endif /* __HOBOT_SENSOR_OPS_H__ */
