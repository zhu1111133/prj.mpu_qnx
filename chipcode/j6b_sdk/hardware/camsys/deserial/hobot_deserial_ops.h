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
 * @file hobot_deserial_ops.h
 *
 * @NO{S10E02C11}
 * @ASIL{B}
 */

#ifndef __HOBOT_DESERIAL_OPS_H__
#define __HOBOT_DESERIAL_OPS_H__

#include "hobot_deserial_osal.h"
#include "hobot_vin_vcon_sub.h"
#include "hobot_deserial_uapi.h"

/**
 * @def DESERIAL_NUM_MAX
 * deserial max number
 */
#define DESERIAL_NUM_MAX	(12U)

/**
 * @def DESERIAL_DEV_NAME
 * deserial device name string
 */
#define DESERIAL_DEV_NAME	"deserial_"

#ifdef CONFIG_HOBOT_DESERIAL_NUM
#define DESERIAL_NUM_DEFAULT	CONFIG_HOBOT_DESERIAL_NUM
#else
#define DESERIAL_NUM_DEFAULT	(6U)
#endif
/**
 * @def DESERIAL_DEV_NAME_LEN
 * deserial dev name string length
 */
#define DESERIAL_DEV_NAME_LEN	(32U)

/**
 * @def DESERIAL_COP_MODULE
 * the module id of deserial drivers ops to used
 */
#define DESERIAL_COP_MODULE	VCON_COP_MODULE
/**
 * @def DESERIAL_VCON_COP_TYPE
 * the type id of deserial drivers for vcon ops to used
 */
#define DESERIAL_VCON_COP_TYPE	VCON_COPT_DESERIAL
/**
 * @def DESERIAL_COPS_MAGIC
 * the type id of sensor drivers for vcon ops to used
 */
#define DESERIAL_COPS_MAGIC	(0x40446573U)

/**
 * @struct deseial_pre_state_e
 * deserial device pre operation state
 * @NO{S10E02C11}
 */
enum deseial_pre_state_e {
	DES_PRE_STATE_DEFAULT = 0,
	DES_PRE_STATE_INITING,
	DES_PRE_STATE_INITED,
	DES_PRE_STATE_STARTING,
	DES_PRE_STATE_STARTED,
	DES_PRE_STATE_MAX,
};

/**
 * @def DESERIAL_PRE_STATE_NAMES
 * deserial pre state name strings
 */
#define DESERIAL_PRE_STATE_NAMES { \
	"default", \
	"initing", \
	"inited", \
	"starting", \
	"started", \
}

/**
 * @struct deseial_op_state_e
 * deserial device user operation state
 * @NO{S10E02C11}
 */
enum deseial_op_state_e {
	DES_OP_STATE_DEFAULT = 0,
	DES_OP_STATE_WAIT,
	DES_OP_STATE_DOING_NOWAIT,
	DES_OP_STATE_DOING,
	DES_OP_STATE_DONE,
	DES_OP_STATE_ERROR,
	DES_OP_STATE_FINISH,
	DES_OP_STATE_CANCEL,
	DES_OP_STATE_NOP_WAKE,
	DES_OP_STATE_MAX,
};

/**
 * @def DESERIAL_OP_STATE_NAMES
 * deserial op state name strings
 */
#define DESERIAL_OP_STATE_NAMES { \
	"default", \
	"wait", \
	"doing_nowait", \
	"doing", \
	"done", \
	"error", \
	"finish", \
	"cancel", \
	"nop_wake", \
}

/**
 * @struct deserial_user_s
 * deserial device user struct for operation
 * @NO{S10E02C11}
 */
struct deserial_user_s {
	osal_mutex_t open_mutex;
	osal_mutex_t ops_mutex;
	uint32_t open_cnt;
	uint32_t init_cnt;
	uint32_t start_cnt;
	uint32_t data_init;
	uint32_t pre_state;
	uint32_t nop_state;
	uint32_t op_state;
	uint32_t opk_wait;
	uint32_t opu_wait;
	bool pre_done;
	osal_waitqueue_t pre_wq;
	osal_waitqueue_t opu_wq;
	osal_waitqueue_t opk_wq;
	deserial_op_info_t *op_info;
	deserial_op_info_t op_store;
};

/**
 * @struct deserial_miscdev_s
 * deserial misc device struct for hw operation
 * @NO{S10E02C11}
 */
struct deserial_miscdev_s {
	char name[DESERIAL_DEV_NAME_LEN];
	int32_t bus_num;
	int32_t addr;
	uint32_t devflag;
	void *client;
	// struct miscdevice miscdev;
	// struct i2c_client *client;
	// struct i2c_board_info board_info;
};

/**
 * @struct deserial_link_s
 * deserial device link struct for operation
 * @NO{S10E02C11}
 */
struct deserial_link_s {
	int32_t attach;
	int32_t linked;
	int32_t flow_id;
	int32_t sensor_id;
	int32_t poc_id;
	int32_t init_by_pid;
	char *desp;
};

/**
 * @struct deserial_param_s
 * deserial device param struct for debug
 * @NO{S10E02C11}
 */
struct deserial_param_s {
	/* must be int32_t */
	int32_t op_timeout_ms;
	int32_t op_retry_max;
};

/**
 * @def DESERIAL_PARAM_NAMES
 * the deserial param name string array
 */
#define DESERIAL_PARAM_NAMES { \
	"op_timeout_ms", \
	"op_retry_max", \
}

/**
 * @def DESERIAL_PARAM_OPEN_RESET_MASK
 * the deserial param mask which should reset when open first:
 */
#define DESERIAL_PARAM_OPEN_RESET_MASK	(0x0U)

#define DESERIAL_PARAM_OP_TIMEOOUT_MS_DEFAULT	(500)
#define DESERIAL_PARAM_OP_RETRY_MAX_DEFAULT	(3)

/**
 * @struct deserial_device_s
 * deserial device struct
 * @NO{S10E02C11}
 */
struct deserial_device_s {
	uint32_t index;
	uint32_t attach_link;
	struct os_dev osdev;
	struct deserial_user_s muser;
	struct deserial_miscdev_s mdev;
	struct deserial_param_s param;
	deserial_info_data_t deserial_info;
	struct deserial_link_s link[DESERIAL_LINK_NUM_MAX];
};

/**
 * @struct deserial_s
 * deserial driver struct
 * @NO{S10E02C11}
 */
struct deserial_s {
	struct deserial_version_info_s ver;
	struct deserial_device_s *des;
	uint32_t des_num;
	vcon_cb vcon_event_cb;
};

/* inter  apis */
extern struct deserial_s* deserial_global(void);
extern int32_t deserial_device_open(struct deserial_device_s *des);
extern int32_t deserial_device_close(struct deserial_device_s *des);
#if defined __linux__
extern int32_t deserial_device_ioctl(struct deserial_device_s *des, uint32_t cmd, unsigned long arg);
#elif defined __QNX__
extern int32_t deserial_device_ioctl(struct deserial_device_s *des, uint32_t cmd, unsigned long arg, int32_t client_pid);
#endif
extern int32_t deserial_device_status_info_show(struct deserial_device_s *des, char *buf);
extern int32_t deserial_device_status_cfg_show(struct deserial_device_s *des, char *buf);
extern int32_t deserial_device_status_regs_show(struct deserial_device_s *des, char *buf);
extern int32_t deserial_device_status_user_show(struct deserial_device_s *des, char *buf);
extern int32_t deserial_device_param_show(struct deserial_device_s *des, const char *name, char *buf);
extern int32_t deserial_device_param_store(struct deserial_device_s *des, const char *name, const char *buf, int32_t count);
extern int32_t deserial_device_init(struct deserial_device_s *des);
extern void deserial_device_exit(struct deserial_device_s *des);
extern int32_t deserial_driver_init(void);
extern void deserial_driver_exit(void);
#ifdef __QNX__
extern int32_t hobot_deserial_module_init(void);
extern void  hobot_deserial_module_exit(void);
extern int deserial_fop_unblock(struct inode *pinode, struct file *pfile);
extern void deserial_op_cancel(struct deserial_device_s *des);
#endif

#endif /* __HOBOT_DESERIAL_OPS_H__ */
