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
 * @file hobot_deserial_uapi.h
 *
 * @NO{S10E02C11}
 * @ASIL{B}
 */

#ifndef __HOBOT_DESERIAL_UAPI_H__
#define __HOBOT_DESERIAL_UAPI_H__

#include "hobot_camera_reg.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- deserial common struct ---- */
/**
 * @struct deserial_version_info_s
 * deserial driver version info struct
 * @NO{S10E02C11}
 */
typedef struct deserial_version_info_s {
	uint32_t major;/**< the major version number >*/
	uint32_t minor;/**< the minor version number >*/
} deserial_version_info_t;

/* ---- deserial driver ---- */
#define DESERIAL_VER_MAJOR	(1u)
#define DESERIAL_VER_MINOR	(2u)

/**
 * @def DESERIAL_LINK_NUM_MAX
 * deserial link number maaxl
 */
#define DESERIAL_LINK_NUM_MAX	(4U)
/**
 * @def DESERIAL_NAME_LEN_MA
 * deserial chip name string length
 */
#define DESERIAL_NAME_LEN_MAX	(32U)
/**
 * @def DESERIAL_GPIO_NUM_MAX
 * deserial gpio number max
 */
#define DESERIAL_GPIO_NUM_MAX	(32U)
/**
 * @def DESERIAL_PORT_DESPLEN
 * deserial port description string length
 */
#define DESERIAL_PORT_DESPLEN	(64U)

/**
 * @struct deserial_info_data_s
 * deserial device info data struct
 * @NO{S10E02C11}
 */
typedef struct deserial_info_data_s {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t  index;
	char      deserial_name[DESERIAL_NAME_LEN_MAX];
	uint32_t  deserial_addr;
	char      poc_name[DESERIAL_NAME_LEN_MAX];
	uint32_t  poc_addr;
	uint32_t  bus_num;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t  bus_type;
	uint32_t  reg_width;
	uint32_t  chip_addr;
	uint32_t  chip_id;
	int32_t  gpios[DESERIAL_GPIO_NUM_MAX];
	uint32_t  gpio_enable;
	uint32_t  gpio_level;
	uint32_t  poc_map;
	uint32_t  link_map;
	uint32_t  op_flags;
	uint32_t  reserved[8];
	int32_t sensor_index[DESERIAL_LINK_NUM_MAX];
	char link_desp[DESERIAL_LINK_NUM_MAX][DESERIAL_PORT_DESPLEN];
	camera_reg_t init;
	camera_reg_t start;
	camera_reg_t stop;
	camera_reg_t deinit;
} deserial_info_data_t;

/**
 * @struct deserial_op_state_e
 * deserial device user operation state
 * @NO{S10E02C11}
 */
typedef enum deserial_op_type_e {
	DES_OP_TYPE_INVALID = 0,
	DES_OP_TYPE_STREAM,
	DES_OP_TYPE_MAX,
} deserial_op_type_t;

/**
 * @struct deserial_op_info_s
 * deserial device operation info struct
 * @NO{S10E02C11}
 */
typedef struct deserial_op_info_s {
	int32_t type;
	int32_t data;
	int32_t reserved[2];
} deserial_op_info_t;

#ifndef HOBOT_MCU_CAMSYS
#define DESERIAL_IOC_MAGIC      's'
#define DESERIAL_DATA_INIT      _IOW((uint32_t)DESERIAL_IOC_MAGIC, 0U, deserial_info_data_t)
#define DESERIAL_INIT_REQ       _IOW((uint32_t)DESERIAL_IOC_MAGIC, 1U, int32_t)
#define DESERIAL_INIT_RESULT    _IOW((uint32_t)DESERIAL_IOC_MAGIC, 2U, int32_t)
#define DESERIAL_DEINIT_REQ     _IOW((uint32_t)DESERIAL_IOC_MAGIC, 3U, int32_t)
#define DESERIAL_START_REQ      _IOW((uint32_t)DESERIAL_IOC_MAGIC, 4U, int32_t)
#define DESERIAL_START_RESULT   _IOW((uint32_t)DESERIAL_IOC_MAGIC, 5U, int32_t)
#define DESERIAL_STOP_REQ       _IOW((uint32_t)DESERIAL_IOC_MAGIC, 6U, int32_t)
#if defined __linux__
#define DESERIAL_STREAM_GET     _IOR((uint32_t)DESERIAL_IOC_MAGIC, 7U, deserial_op_info_t)
#elif defined __QNX__
#define DESERIAL_STREAM_GET     _IOWR((uint32_t)DESERIAL_IOC_MAGIC, 7U, deserial_op_info_t)
#endif
#define DESERIAL_STREAM_PUT     _IOW((uint32_t)DESERIAL_IOC_MAGIC, 8U, int32_t)
#define DESERIAL_STREAM_ON      _IOW((uint32_t)DESERIAL_IOC_MAGIC, 9U, int32_t)
#define DESERIAL_STREAM_OFF     _IOW((uint32_t)DESERIAL_IOC_MAGIC, 10U, int32_t)
#if defined __linux__
#define DESERIAL_GET_VERSION    _IOR((uint32_t)DESERIAL_IOC_MAGIC, 11U, deserial_version_info_t)
#define DESERIAL_STATE_CHECK    _IOR((uint32_t)DESERIAL_IOC_MAGIC, 12U, uint32_t)
#elif defined __QNX__
#define DESERIAL_GET_VERSION    _IOWR((uint32_t)DESERIAL_IOC_MAGIC, 11U, deserial_version_info_t)
#define DESERIAL_STATE_CHECK    _IOWR((uint32_t)DESERIAL_IOC_MAGIC, 12U, uint32_t)
#endif
#define DESERIAL_STATE_CONFIRM  _IOW((uint32_t)DESERIAL_IOC_MAGIC, 13U, uint32_t)
#define DESERIAL_STATE_CLEAR    _IOW((uint32_t)DESERIAL_IOC_MAGIC, 14U, uint32_t)

/**
 * @def DESERIAL_IONAMES
 * deserial ioctl command name string array
 */
#define DESERIAL_IOC_NAMES { \
	"DESERIAL_DATA_INIT", \
	"DESERIAL_INIT_REQ", \
	"DESERIAL_INIT_RESULT", \
	"DESERIAL_DEINIT_REQ", \
	"DESERIAL_START_REQ", \
	"DESERIAL_START_RESULT", \
	"DESERIAL_STOP_REQ", \
	"DESERIAL_STREAM_GET", \
	"DESERIAL_STREAM_PUT", \
	"DESERIAL_STREAM_ON", \
	"DESERIAL_STREAM_OFF", \
	"DESERIAL_GET_VERSION", \
	"DESERIAL_STATE_CHECK", \
	"DESERIAL_STATE_CONFIRM", \
	"DESERIAL_STATE_CLEAR", \
}
#endif /* HOBOT_MCU_CAMSYS */

#ifdef __cplusplus
}
#endif

#endif /* __HOBOT_DESERIAL_UAPI_H__ */
