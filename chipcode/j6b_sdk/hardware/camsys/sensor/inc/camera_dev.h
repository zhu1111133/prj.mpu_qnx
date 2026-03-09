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
 * @file camera_dev.h
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#ifndef DRIVERS_MEDIA_PLATFORM_HOBOT_SENSOR_INC_CAMERA_DEV_H_
#define DRIVERS_MEDIA_PLATFORM_HOBOT_SENSOR_INC_CAMERA_DEV_H_

#include "hobot_sensor_osal.h"
#include "camera_subdev.h"

/**
 * @def SENSOR_DEV_NAME_LEN
 * sensor dev name string length
 */
#define SENSOR_DEV_NAME_LEN	(32u)
/**
 * @def SENSOR_NAME_LEN_MA
 * sensor chip name string length
 */
#define SENSOR_NAME_LEN_MAX	(32u)

/**
 * @struct _sensor_pre_state_t
 * sensor device pre operation lock state
 * @NO{S10E02C08}
 */
typedef enum _sensor_pre_state_t {
	SENSOR_PRE_STATE_LOCK = 0u,
	SENSOR_PRE_STATE_UNLOCK = 1u,
} sensor_pre_state_t;

/**
 * @struct sensor_pre_state_e
 * sensor device pre operation state
 * @NO{S10E02C08}
 */
enum sensor_pre_state_e {
	SEN_PRE_STATE_DEFAULT = 0u,
	SEN_PRE_STATE_INITING = 1u,
	SEN_PRE_STATE_INITED = 2u,
	SEN_PRE_STATE_STARTING = 3u,
	SEN_PRE_STATE_STARTED = 4u,
	SEN_PRE_STATE_MAX,
};

/**
 * @def SENSOR_PRE_STATE_NAMES
 * sensor pre state name strings
 */
#define SENSOR_PRE_STATE_NAMES { \
	"default", \
	"initing", \
	"inited", \
	"starting", \
	"started", \
}

/**
 * @struct sensor_ev_op_mode_e
 * sensor device user event operation mode
 * @NO{S10E02C08}
 */
enum sensor_ev_op_mode_e {
	SEN_EV_OP_MODE_AUTO = 0u,
	SEN_EV_OP_MODE_USER = 1u,
	SEN_EV_OP_MODE_DRIVER = 2u,
	SEN_EV_OP_MODE_MAX,
};

/**
 * @struct sensor_ev_state_e
 * sensor device user event operation state
 * @NO{S10E02C08}
 */
enum sensor_ev_state_e {
	SEN_EV_STATE_DEFAULT = 0u,
	SEN_EV_STATE_WAIT = 1u,
	SEN_EV_STATE_DOING_NOWAIT = 2u,
	SEN_EV_STATE_DOING = 3u,
	SEN_EV_STATE_DONE = 4u,
	SEN_EV_STATE_ERROR = 5u,
	SEN_EV_STATE_FINISH = 6u,
	SEN_EV_STATE_CANCEL = 7u,
	SEN_EV_STATE_NOP_WAKE = 8u,
	SEN_EV_STATE_MAX,
};

/**
 * @def SENSOR_EV_STATE_NAMES
 * sensor event op state name strings
 */
#define SENSOR_EV_STATE_NAMES { \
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
 * @struct sensor_user_s
 * sensor device user struct for operation
 * @NO{S10E02C08}
 */
struct sensor_user_s {
	osal_mutex_t open_mutex;
	osal_mutex_t ops_mutex;
	uint32_t open_cnt;
	uint32_t init_cnt;
	uint32_t start_cnt;
	uint32_t data_init;
	uint32_t pre_state;
	uint32_t ev_state;
	uint32_t evk_wait;
	uint32_t evu_wait;
	uint32_t stop_wait;
	uint32_t ctrl_wait;
	uint32_t devflag;
	bool pre_done;
	osal_waitqueue_t pre_wq;
	osal_waitqueue_t evu_wq;
	osal_waitqueue_t evk_wq;
	osal_waitqueue_t stop_wq;
	osal_waitqueue_t ctrl_wq;
	osal_waitqueue_t usr_info_wq;
	osal_waitqueue_t gev_wq;
	sensor_event_info_t *ev_info;
	sensor_event_info_t ev_store;
};

/**
 * @struct sensor_miscdev_s
 * sensor misc device struct for hw operation
 * @NO{S10E02C08}
 */
struct sensor_miscdev_s {
	char name[SENSOR_DEV_NAME_LEN];
	// int32_t minor_id;
	int32_t bus_num;
	int32_t addr;
	/* uint32_t devflag; */
	/* uint32_t writing_flag; */
	/* uint32_t reading_flag; */
	/* uint32_t stop_flag; */
	int32_t dummy_sensor;
	osal_mutex_t bus_mutex;
	// struct miscdevice miscdev;
	// struct i2c_client *client;
	// struct i2c_board_info board_info;
	void *client;
	char *client_name;
};

/**
 * @struct sensor_link_s
 * sensor device link struct for operation
 * @NO{S10E02C08}
 */
struct sensor_link_s {
	int32_t attach;
	int32_t flow_id;
	int32_t ctx_id;
};

/**
 * @struct sensor_param_s
 * sensor device param struct for debug
 * @NO{S10E02C08}
 */
struct sensor_param_s {
	/* must be int32_t or uint32_t */
	int32_t i2c_debug;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	uint32_t frame_debug;
	int32_t stop_wait_ms;
	uint32_t ctrl_mode;
	uint32_t ae_share_flag;
	uint32_t ae_event_flag;
	int32_t ts_compensate;
	int32_t iparam_timeout_ms;
	int32_t ctrl_timeout_ms;
	int32_t ev_timeout_ms;
	int32_t ev_retry_max;
	int32_t ev_op_mode;
	int32_t vtime_percent;
};

/**
 * @def SENSOR_PARAM_NAMES
 * the sensor param name string array
 */
#define SENSOR_PARAM_NAMES { \
	"i2c_debug", \
	"frame_debug", \
	"stop_wait_ms", \
	"ctrl_mode", \
	"ae_share_flag", \
	"ae_event_flag", \
	"ts_compensate", \
	"iparam_timeout_ms", \
	"ctrl_timeout_ms", \
	"ev_timeout_ms", \
	"ev_retry_max", \
	"ev_op_mode", \
	"vtime_percent", \
}

/**
 * @def SENSOR_PARAM_OPEN_RESET_MASK
 * the sensor param mask which should reset when open first:
 *  ctrl_mode, ts_compensate
 */
#define SENSOR_PARAM_OPEN_RESET_MASK	(0x48u)

#define SENSOR_FRAME_DEBUG_TIME_EVENT	(0x1u)
#define SENSOR_FRAME_DEBUG_TIME_2A	(0x2u)
#define SENSOR_FRAME_DEBUG_FPS_RECORD	(0x4u)
#define SENSOR_FRAME_DEBUG_FPS_RECMIS	(0x8u)
#define SENSOR_FRAME_DEBUG_CFG_SHOW	(0x10u)
#define SENSOR_FRAME_DEBUG_ALL_DISABLE	(0x0u)
#define SENSOR_FRAME_DEBUG_ALL_ENABLE	(0x1Fu)
#define SENSOR_FRAME_DEBUG_ALL_RECORD	(0xFu)

/**
 * @enumct sensor_ctrl_mode_e
 * sensor device ctrl mode enum
 * @NO{S10E02C08}
 */
typedef enum sensor_ctrl_mode_e {
	SENSOR_CTRLM_AUTO = 0u,
	SENSOR_CTRLM_USER = 1u,
	SENSOR_CTRLM_DRIVER = 2u,
	SENSOR_CTRLM_INVALID = 3u,
} sensor_ctrl_mode_t;

/**
 * @def SENSOR_CTRLM_NAMES
 * the sensor ctrl mode name string array
 */
#define SENSOR_CTRLM_NAMES { \
	"auto", \
	"user", \
	"driver", \
	"invalid", \
}

#define SENSOR_PARAM_FRAME_DEBUG_DEFAULT	(SENSOR_FRAME_DEBUG_ALL_RECORD)
#define SENSOR_PARAM_STOP_WAIT_MS_DEFAULT	(100)
#define SENSOR_PARAM_VTIME_PERCENT_DEFAULT	(90)
#define SENSOR_PARAM_CATL_MODE_DEFAULT		(SENSOR_CTRLM_AUTO)
#define SENSOR_PARAM_AE_EVENT_FLAG_DEFAULT	(SENSOR_FRAME_START)
#define SENSOR_PARAM_CTRL_TIMEOOUT_MS_DEFAULT	(200)
#define SENSOR_PARAM_EV_TIMEOOUT_MS_DEFAULT	(500)
#define SENSOR_PARAM_GEV_TIMEOOUT_MS_DEFAULT	(100)
#define SENSOR_PARAM_EV_RETRY_MAX_DEFAULT	(3)

/**
 * @struct sensor_frame_record_s
 * sensor device frame record struct for debug
 * @NO{S10E02C08}
 */
struct sensor_frame_record_s {
	uint32_t warn;
	uint32_t count;
	uint32_t count_max;
	uint32_t count_min;
	uint32_t diff_ns_min;
	uint32_t diff_ns_max;
	uint64_t diff_ns_all;
	uint64_t ts_ns_last;
};

/**
 * @enumct sensor_frame_2a_step_e
 * sensor device frame 2a operation step enum
 * @NO{S10E02C08}
 */
typedef enum sensor_frame_2a_step_e {
	SENSOR_F2AS_UPDATE,
	SENSOR_F2AS_TRIGGER,
	SENSOR_F2AS_DONE,
	SENSOR_F2AS_UPDATE_WARN,
	SENSOR_F2AS_TRIGGER_WARN,
	SENSOR_F2AS_DONE_WARN,
	SENSOR_F2AS_INVALID,
} sensor_frame_2a_step_t;

/**
 * @struct sensor_frame_s
 * sensor device frame info struct for debug
 * @NO{S10E02C08}
 */
struct sensor_frame_s {
	struct sensor_frame_record_s fs;
	struct sensor_frame_record_s fe;
	struct sensor_frame_record_s fs_fe;
	struct sensor_frame_record_s update_2a;
	struct sensor_frame_record_s start_2a;
	struct sensor_frame_record_s trig_2a;
	struct sensor_frame_record_s done_2a;
	uint32_t event;
	uint32_t vtime_warn;
};

/**
 * @enum sensor_frame_type_e
 * sensor device frame type enum
 * @NO{S10E02C08}
 */
typedef enum sensor_frame_type_e {
	SENSOR_FTYPE_FS,
	SENSOR_FTYPE_FE,
	SENSOR_FTYPE_FDONE,
	SENSOR_FTYPE_2A_UPD,
	SENSOR_FTYPE_2A_START,
	SENSOR_FTYPE_2A_DONE,
	SENSOR_FTYPE_2A_TRIG,
	SENSOR_FTYPE_MAX,
} sensor_frame_type_t;

#define SENSOR_FPS_RECORD_MAX	(2u)
#define SENSOR_FPS_RECMIS_MAX	(100u)

/**
 * @struct sensor_fps_record_s
 * sensor device fps record struct for debug
 * @NO{S10E02C08}
 */
struct sensor_fps_record_s {
	uint32_t count;
	uint32_t start;
	uint64_t ts_s;
};

/**
 * @struct sensor_frame_info_s
 * sensor device frame info struct for debug
 * @NO{S10E02C08}
 */
struct sensor_fps_s {
	uint32_t fps_target;
	uint32_t rec_index;
	uint32_t mis_index;
	uint32_t mis_count;
	uint64_t ts_ns_first;
	uint64_t ts_ns_last;
	struct sensor_fps_record_s record[SENSOR_FPS_RECORD_MAX];
	struct sensor_fps_record_s recmis[SENSOR_FPS_RECMIS_MAX];
};

/**
 * @struct sensor_device_s
 * sensor device struct
 * @NO{S10E02C08}
 */
struct sensor_device_s {
	uint32_t port;
	struct os_dev osdev;
	struct sensor_user_s muser;
	struct sensor_miscdev_s mdev;
	struct sensor_link_s link;
	struct sensor_frame_s frame;
	struct sensor_fps_s fps;
	struct sensor_param_s param;
	struct cam_usr_info_s user_info;
	struct sensor_tuning_data_s camera_param;
};

/**
 * @struct sensor_ctrl_ops
 * camera sensor gain operation functions
 * @NO{S10E02C08}
 */
struct sensor_ctrl_ops {
	char ctrl_name[20];
	void (*camera_gain_control)(uint32_t port, sensor_priv_t *priv_param,
			uint32_t *a_gain, uint32_t *d_gain, uint32_t *a_line);
	void (*camera_line_control)(uint32_t port, sensor_priv_t *priv_param,
			uint32_t *a_line);
	void (*camera_alloc_again)(uint32_t port, uint32_t *a_gain);
	void (*camera_alloc_dgain)(uint32_t port, uint32_t *a_gain);
};

/**
 * @struct _x3_camera_i2c_t
 * camera sensor i2c operation struct
 * @NO{S10E02C08}
 */
typedef struct _x3_camera_i2c_t {
	uint32_t i2c_addr;
	uint32_t reg_size;
	uint32_t reg;
	uint32_t data;
} x3_camera_i2c_t;

/* internal apis */
extern void camera_dev_param_init(struct sensor_device_s *sen);
extern int32_t camera_dev_open(struct sensor_device_s *sen);
extern int32_t camera_dev_release(struct sensor_device_s *sen);

extern int32_t sensor_stream_reg_do(struct sensor_device_s *sen, int32_t on);
extern void sensor_ctrl_done_wait(struct sensor_device_s *sen, uint32_t wait_done_ms);
extern void sensor_frame_end_stop_wait(struct sensor_device_s *sen);
extern uint32_t sensor_frame_count_get(struct sensor_device_s *sen, sensor_frame_type_t type);
extern void sensor_frame_event_record(struct sensor_device_s *sen, enum _sensor_frame_event_e event);
extern void sensor_frame_2a_record(struct sensor_device_s *sen, uint32_t status);
extern int32_t sensor_frame_2a_check(struct sensor_device_s *sen, uint32_t id);
extern int32_t sensor_ctrl_mode_set(struct sensor_device_s *sen, uint32_t ctrl_mode);
extern uint32_t sensor_ctrl_mode_get(struct sensor_device_s *sen);
extern void sensor_ev_cancel(struct sensor_device_s *sen);

extern int32_t camera_tuning_update_param(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_set_ae_share(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_set_input_param(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_init_req(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_init_result(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_deinit_req(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_start(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_stop(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_event_get(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_event_put(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_update_ae_info(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_set_intrinsic_param(struct sensor_device_s *sen, unsigned long arg);
extern int32_t camera_get_intrinsic_param(struct sensor_device_s *sen, unsigned long arg);

#endif // DRIVERS_MEDIA_PLATFORM_HOBOT_SENSOR_INC_CAMERA_DEV_H_
