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
 * @file hobot_sensor_uapi.h
 *
 * @NO{S10E02C08}
 * @ASIL{B}
 */

#ifndef __HOBOT_SENSOR_UAPI_H__
#define __HOBOT_SENSOR_UAPI_H__

#ifdef __cplusplus
extern "C" {
#endif

/* ---- sensor common struct ---- */
/**
 * @struct sensor_version_info_s
 * sensor driver version info struct
 * @NO{S10E02C08}
 */
typedef struct sensor_version_info_s {
	uint32_t major;/**< the major version number >*/
	uint32_t minor;/**< the minor version number >*/
} sensor_version_info_t;

/* ---- sensor driver ---- */
#define SENSOR_VER_MAJOR	(1u)
#define SENSOR_VER_MINOR	(3u)

#define CAMERA_SENSOR_NAME	(20u)
#define MAX_SENSOR_EMB_FCNT_LENGTH	(8u)

/**
 * @enum sensor_mode_e
 * sensor device param of pixel raw mode
 * @NO{S10E02C08}
 */
enum sensor_mode_e {
	NORMAL_M = 1u,
	DOL2_M = 2u,
	DOL3_M = 3u,
	DOL4_M = 4u,
	PWL_M = 5u,
	INVALID_MOD,
};

/**
 * @struct enum_bayer_rggb_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rggb_start_e {
	BAYER_RGGB_START_RGGB = 0u,
	BAYER_START_R = 0u,
	BAYER_RGGB_START_GRBG = 1u,
	BAYER_START_GR = 1u,
	BAYER_RGGB_START_GBRG = 2u,
	BAYER_START_GB = 2u,
	BAYER_RGGB_START_BGGR = 3u,
	BAYER_START_B = 3u,

	BAYER_RGGB_START_BUTT
} bayer_rggb_start_e;

/**
 * @struct enum_bayer_rccc_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rccc_start_e {
	BAYER_RCCC_START_RCCC = 0u,
	BAYER_RCCC_START_CRCC = 1u,
	BAYER_RCCC_START_CCRC = 2u,
	BAYER_RCCC_START_CCCR = 3u,

	BAYER_RCCC_START_BUTT
} bayer_rccc_start_e;

/**
 * @struct enum_bayer_rccb_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rccb_start_e {
	BAYER_RCCB_START_RCCB = 0u,
	BAYER_RCCB_START_CRBC = 1u,
	BAYER_RCCB_START_CBRC = 2u,
	BAYER_RCCB_START_BCCR = 3u,

	BAYER_RCCB_START_BUTT
} bayer_rccb_start_e;

/**
 * @struct enum_bayer_rccg_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rccg_start_e {
	BAYER_RCCG_START_RCCG = 0u,
	BAYER_RCCG_START_CRGC = 1u,
	BAYER_RCCG_START_CGRC = 2u,
	BAYER_RCCG_START_GCCR = 3u,

	BAYER_RCCG_START_BUTT
} bayer_rccg_start_e;

/**
 * @struct enum_bayer_rgbir_2x2_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rgbir_2x2_start_e {
	BAYER_RGBIR_2x2_START_RGBIR = 0u,
	BAYER_RGBIR_2x2_START_GRIRB = 1u,
	BAYER_RGBIR_2x2_START_BIRRG = 2u,
	BAYER_RGBIR_2x2_START_IRBGR = 3u,

	BAYER_RGBIR_2x2_START_BUTT
} bayer_rgbir_2x2_start_e;

/**
 * @struct enum_bayer_rgbir_4x4_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rgbir_4x4_statr_e {
	BAYER_RGBIR_4x4_START_GRIRG = 0u,//BAYER_RGGB_START_GBRG
	BAYER_RGBIR_4x4_START_RGGIR = 1u,//BAYER_RGGB_START_BGGR
	BAYER_RGBIR_4x4_START_GBIRG = 2u,//BAYER_RGGB_START_GBRG
	BAYER_RGBIR_4x4_START_BGGIR = 3u,//BAYER_RGGB_START_BGGR
	BAYER_RGBIR_4x4_START_IRGGB = 4u,//BAYER_RGGB_START_RGGB
	BAYER_RGBIR_4x4_START_GIRBG = 5u,//BAYER_RGGB_START_GRBG
	BAYER_RGBIR_4x4_START_IRGGR = 6u,//BAYER_RGGB_START_RGGB
	BAYER_RGBIR_4x4_START_GIRRG = 7u,//BAYER_RGGB_START_GRBG

	BAYER_RGBIR_4x4_START_BUTT
} bayer_rgbir_4x4_start_e;

/**
 * @struct enum_bayer_ryycy_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_ryycy_start_e {
	BAYER_RYYCy_START_RYYCy = 0u,
	BAYER_RYYCy_START_YRCyY = 1u,
	BAYER_RYYCy_START_YCyRY = 2u,
	BAYER_RYYCy_START_CyYYR = 3u,

	BAYER_RYYCy_START_BUTT
} bayer_ryycy_start_e;

/**
 * @struct enum_bayer_ryyb_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_ryyb_start_e {
	BAYER_RYYB_START_RYYB = 0u,
	BAYER_RYYB_START_YRBY = 1u,
	BAYER_RYYB_START_YBRY = 2u,
	BAYER_RYYB_START_BYYR = 3u,

	BAYER_RYYB_START_BUTT
} bayer_ryyb_start_e;

/**
 * @struct enum_bayer_rgbw_start_e
 * sensor bayer pattern start type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_rgbw_start_e {
	BAYER_RGBW_START_RGBW = 0u,
	BAYER_RGBW_START_GRWB = 1u,
	BAYER_RGBW_START_BWRG = 2u,
	BAYER_RGBW_START_WBGR = 3u,

	BAYER_RGBW_START_BUTT
} bayer_rgbw_start_e;

typedef union union_bayer_start_u {
	bayer_rggb_start_e rggb;
	bayer_rccc_start_e rccc;
	bayer_rccb_start_e rccb;
	bayer_rccg_start_e rccg;
	bayer_rgbir_2x2_start_e rgbir_2x2;
	bayer_rgbir_4x4_start_e rgbir_4x4;
	bayer_ryycy_start_e ryycy;
	bayer_ryyb_start_e ryyb;
	bayer_rgbw_start_e rgbw;
} bayer_start_u;

/**
 * @struct enum_bayer_pattern_e
 * sensor bayer pattern type
 * @NO{S10E02C08}
 */
typedef enum enum_bayer_pattern_e {
	BAYER_PATTERN_RGGB = 0u,
	BAYER_PATTERN_RCCC = 1u,
	BAYER_PATTERN_RCCB = 2u,
	BAYER_PATTERN_RCCG = 3u,
	BAYER_PATTERN_CCCC = 4u,
	BAYER_PATTERN_RGBIR_2X2 = 5u,
	BAYER_PATTERN_GRBIR_4X4 = 6u,
	BAYER_PATTERN_RYYCy = 7u,
	BAYER_PATTERN_RYYB = 8u,
	BAYER_PATTERN_RGBW = 9u,

	BAYER_PATTERN_BUTT
} bayer_pattern_e;

/**
 * @struct sensor_priv
 * sensor private info struct
 * @NO{S10E02C08}
 */
typedef struct sensor_priv {
	uint32_t gain_num;
	uint32_t gain_buf[4];
	uint32_t dgain_num;
	uint32_t dgain_buf[4];
	uint32_t en_dgain;
	uint32_t line_num;
	uint32_t line_buf[4];
	uint32_t rgain;
	uint32_t bgain;
	uint32_t grgain;
	uint32_t gbgain;
	uint32_t temper;
	uint32_t  mode;
	uint32_t id;
} sensor_priv_t;

/**
 * @struct emb_fcnt_info
 * sensor common emb fcnt info struct
 * @NO{S10E02C08}
 */
typedef struct emb_pos_s {
	uint16_t src_offset;
	uint8_t dst_offset;
	uint8_t mask;
} emb_pos_t;

/**
 * @struct emb_fcnt_info
 * sensor common emb fcnt info struct
 * @NO{S10E02C08}
 */
typedef struct emb_pos_attr_s {
	emb_pos_t fcnt_pos[MAX_SENSOR_EMB_FCNT_LENGTH];
	//add exposure here
} emb_pos_attr_t;


/**
 * @struct sensor_data
 * sensor common info data struct
 * @NO{S10E02C08}
 */
typedef struct sensor_data_s {
	uint32_t  turning_type;
	uint32_t  step_gain;
	uint32_t  again_prec;
	uint32_t  dgain_prec;
	uint32_t  conversion;
	uint32_t  VMAX;
	uint32_t  HMAX;
	uint32_t  FSC_DOL2;
	uint32_t  FSC_DOL3;
	uint32_t  RHS1;
	uint32_t  RHS2;
	uint32_t  lane;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason SYSSW_V_5.7_01
	uint32_t  clk;
	uint32_t  fps;
	uint32_t  gain_max;
	uint32_t  lines_per_second;
	uint32_t  analog_gain_max;
	uint32_t  digital_gain_max;
	uint32_t  exposure_time_max;
	uint32_t  exposure_time_min;
	uint32_t  exposure_time_long_max;
	uint32_t  active_width;
	uint32_t  active_height;
	uint32_t  data_width;		// Bits per pixel.
	uint32_t  bayer_start;		// RGGB pattern start (R/Gr/Gb/B).
	uint32_t  bayer_pattern;	// CFA pattern type (RGGB/RCCC/RIrGB/RGIrB).
	uint32_t  exposure_max_bit_width; // pwl mode bits
	emb_pos_attr_t emb_pos_attr;
}sensor_data_t;

/**
 * @enum led_type
 * sensor led operation type
 * @NO{S10E02C08}
 */
enum led_type {
	INVALID,
	ON_OFF,
	LINEAR,
	LUT,
	LED_TYPE_MAX
};

/**
 * @struct sensor_led_s
 * sensor control operation arg
 * @NO{S10E02C08}
 */
typedef struct sensor_led_s {
	uint32_t type; //led type : 0 off/on ; 1 linear
	uint32_t pos_value;
	uint32_t neg_value;
	uint32_t reg_addr; // linear ratio
	uint32_t *led_lut;
} sensor_led_t;

/**
 * @struct sensor_arg
 * sensor control operation arg
 * @NO{S10E02C08}
 */
struct sensor_arg {
	uint32_t port;
	sensor_priv_t *sensor_priv;
	sensor_data_t *sensor_data;
	uint32_t *a_gain;
	uint32_t *d_gain;
	uint32_t  address;
	uint32_t  w_data;
	uint32_t  *r_data;
	uint32_t *integration_time;
};

/**
 * @struct ctrlp_s
 * sensor contrl line struct
 * line use y = ratio * x + offset;
 * input param:
 * ratio(0,1) : 0: -1, 1: 1
 * offset:
 * max:
 * @NO{S10E02C08}
 */
typedef struct ctrlp_s {
	int32_t ratio;
	uint32_t offset;
	//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS],	## violation reason SYSSW_V_5.5_01
	uint32_t max;
	//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS],	## violation reason SYSSW_V_5.5_01
	uint32_t min;
} ctrlp_t;

/*
 * distinguish between dgain and again
 * note1: a sensor could only have again or dgain
 * note2: some sensor again/dgain in the same register, could only use again
 *        eg. imx327
 * note3: some sensor the again is stepped, could noly use again.
 * note4: again/dgain could have multiple registers,
 * note5: again [0,255], actual = 2^(again/32)
 * note6: dgain [0,255], actual = 2^(dgain/32)
 * note7: dol2/dol3/dol4 used the same again/dgain
 */

/**
 * @struct dol3_s
 * sensor dol3 control info struct
 * @NO{S10E02C08}
 */
typedef struct dol3_s {
	uint32_t param_hold;
	uint32_t param_hold_length;
	ctrlp_t  line_p[3];
	uint32_t s_line;
	uint32_t s_line_length;
	uint32_t m_line;
	uint32_t m_line_length;
	uint32_t l_line;
	uint32_t l_line_length;
	uint32_t again_control_num;
	uint32_t again_control[4];
	uint32_t again_control_length[4];
	uint32_t dgain_control_num;
	uint32_t dgain_control[4];
	uint32_t dgain_control_length[4];
	uint32_t *again_lut;
	uint32_t *dgain_lut;
} dol3_t;

/**
 * @struct dol2_s
 * sensor dol2 control info struct
 * @NO{S10E02C08}
 */
typedef struct dol2_s {
	uint32_t param_hold;
	uint32_t param_hold_length;
	ctrlp_t  line_p[2];
	uint32_t s_line;
	uint32_t s_line_length;
	uint32_t m_line;
	uint32_t m_line_length;
	uint32_t again_control_num;
	uint32_t again_control[4];
	uint32_t again_control_length[4];
	uint32_t dgain_control_num;
	uint32_t dgain_control[4];
	uint32_t dgain_control_length[4];
	uint32_t *again_lut;
	uint32_t *dgain_lut;
}dol2_t;

/**
 * @struct normal_s
 * sensor normal(linear) control info struct
 * @NO{S10E02C08}
 */
typedef struct normal_s {
	uint32_t param_hold;
	uint32_t param_hold_length;
	ctrlp_t  line_p;
	uint32_t s_line;
	uint32_t s_line_length;
	uint32_t again_control_num;
	uint32_t again_control[4];
	uint32_t again_control_length[4];
	uint32_t dgain_control_num;
	uint32_t dgain_control[4];
	uint32_t dgain_control_length[4];
	uint32_t *again_lut;
	uint32_t *dgain_lut;
}normal_t;

/**
 * @struct pwl_s
 * sensor pwd(hdr) control info struct
 * @NO{S10E02C08}
 */
typedef struct pwl_s {
        uint32_t param_hold;
        uint32_t param_hold_length;
        uint32_t l_s_mode; //0 not use, 1 long; 2 short
        uint32_t line_num;
        ctrlp_t  line_p;
        ctrlp_t  line_p_ext[4];
        uint32_t line;
        uint32_t line_ext[4];
        uint32_t line_length;
        uint32_t line_length_ext[4];
        uint32_t again_control_num;
        uint32_t again_control[4];
        uint32_t again_control_length[4];
        uint32_t dgain_control_num;
        uint32_t dgain_control[4];
        uint32_t dgain_control_length[4];
        uint32_t *again_lut;
        uint32_t *dgain_lut;
}pwl_t;

/**
 * @struct stream_ctrl_s
 * sensor streaming operation register struct
 * @NO{S10E02C08}
 */
typedef struct stream_ctrl_s {
	uint32_t stream_on[10];
	uint32_t stream_off[10];
	uint32_t data_length;
}stream_ctrl_t;


/**
 * @struct sensor_awb_ctrl_s
 * sensor awb control operation struct
 * @NO{S10E02C08}
 */
typedef struct sensor_awb_ctrl_s {
	uint32_t rgain_addr[4];
	uint32_t rgain_length[4];
	uint32_t bgain_addr[4];
	uint32_t bgain_length[4];
	uint32_t grgain_addr[4];
	uint32_t grgain_length[4];
	uint32_t gbgain_addr[4];
	uint32_t gbgain_length[4];
	uint32_t rb_prec;
	uint32_t apply_lut_gain;
} sensor_awb_ctrl_t;

/**
 * @struct sensor_tuning_data_s
 * sensro tuning data struct
 * @NO{S10E02C08}
 */
typedef struct sensor_tuning_data_s {
	uint32_t  port;
	char      sensor_name[CAMERA_SENSOR_NAME];
	uint32_t  sensor_addr;
	uint32_t  bus_num;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],	## violation reason SYSSW_V_5.7_01
	uint32_t  bus_type;
	uint32_t  reg_width;
	uint32_t  chip_id;
	uint32_t  mode;
	uint32_t  cs;
	uint32_t  spi_mode;
	uint32_t  spi_speed;
	normal_t normal;
	dol2_t   dol2;
	dol3_t   dol3;
	pwl_t    pwl;
	sensor_awb_ctrl_t sensor_awb;
	stream_ctrl_t stream_ctrl;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	sensor_data_t sensor_data;
	sensor_led_t led_info;
}sensor_tuning_data_t;

/**
 * @struct sensor_event_type_e
 * sensor device user event type enum
 * @NO{S10E02C08}
 */
typedef enum sensor_event_type_e {
        SEN_EVENT_TYPE_INVALID = 0,
        SEN_EVENT_TYPE_STREAM = 1,
        SEN_EVENT_TYPE_MAX,
} sensor_event_type_t;

/**
 * @struct sensor_event_info_s
 * sensor device event info struct
 * @NO{S10E02C08}
 */
typedef struct sensor_event_info_s {
        int32_t type;
        int32_t data;
        int32_t reserved[2];
} sensor_event_info_t;

/**
 * @struct sensor_input_param_s
 * sensor device input info param struct
 * @NO{S10E02C08}
 */
typedef struct sensor_input_param_s {
	int32_t  ts_compensate;
	int32_t  reserved[3];
} sensor_input_param_t;

/**
 * @struct sensor_ae_info_s
 * camera device ae info struct
 */
typedef struct sensor_ae_info_s {
	uint32_t line;
	uint32_t again;
	uint32_t dgain;
} sensor_ae_info_t;

#ifndef CAMERA_FRAMEWORK_HBN
#define LEN_VENDOR_STR		(20u)
#define LEN_SENSOR_NAME_STR	(20u)
#define LEN_FOV_STR		(10u)
#define LEN_PATTERN_STR		(10u)
#define LEN_CALB_NAME_STR	(100u)
#define LEN_HW_VER_STR		(20u)

/**
 * @struct sensor_parameter_s
 * sensor device basic param struct
 */
typedef struct sensor_parameter_s {
	uint32_t frame_length;
	uint32_t line_length;
	uint32_t width;
	uint32_t height;
	float    fps;
	uint32_t pclk;
	uint32_t exp_num;
	uint32_t lines_per_second;
	char     version[10];
	char     vendor[LEN_VENDOR_STR];
	char     sensor_name[LEN_SENSOR_NAME_STR];
	char     fov[LEN_FOV_STR];
	char     bayer_pattern[LEN_PATTERN_STR];
	char     calb_name[LEN_CALB_NAME_STR];
	char     sensor_hw_version[LEN_HW_VER_STR];  // reserved
	char     reserved[64];
} sensor_parameter_t;

/**
 * @struct sensor_intrinsic_parameter_s
 * sensor device intrinasic param struct
 */
typedef struct sensor_intrinsic_parameter_s {
	uint8_t major_version;
	uint8_t minor_version;
	uint16_t vendor_id;
	uint16_t module_id;
	uint32_t module_serial;
	uint16_t year;
	uint8_t month;
	uint8_t day;
	uint8_t cam_type;
	uint8_t module_falg;
	uint8_t efl_flag;
	uint8_t cod_flag;
	uint8_t pp_flag;
	uint8_t distortion_flag;
	uint16_t image_height;
	uint16_t image_width;
	uint32_t crc32_1;
	uint32_t crc_group1;
	uint8_t distort_params;
	uint8_t distort_model_type;
	uint8_t serial_num[40];
	double pp_x;
	double pp_y;
	double cam_skew;
	double focal_u;
	double focal_v;
	double center_u;
	double center_v;
	double hfov;
	double k1;
	double k2;
	double p1;
	double p2;
	double k3;
	double k4;
	double k5;
	double k6;
	double k7;
	double k8;
	double k9;
	double k10;
	double k11;
	double k12;
	double k13;
	double k14;
	double focal_u_2;
	double focal_v_2;
	double center_u_2;
	double center_v_2;
	double k1_2;
	double k2_2;
	double k3_2;
	double k4_2;
} sensor_intrinsic_parameter_t;

/**
 * @struct cam_parameter_s
 * sensor device param struct
 * @NO{S10E02C08}
 */
typedef struct cam_parameter_s {
	sensor_parameter_t sns_param;
	sensor_intrinsic_parameter_t sns_intrinsic_param;
} cam_parameter_t;
#endif /* CAMERA_FRAMEWORK_HBN */

/**
 * camera user parameter info state
 */
enum cam_usr_info_state {
	CAM_SP_STATE_UNKNOWN,
	CAM_SP_STATE_SUCCESS,
	CAM_SP_STATE_FAILED,
	CAM_SP_STATE_ERROR,
	CAM_SP_STATE_NOT_SUPPROT,
	CAM_SP_STATEA_MAX,
};

/**
 * camera parameter state name string
 */
#define CAM_SP_STATE_NAMES { \
	"UNKNOWN", \
	"SUCCESS", \
	"FAILED", \
	"ERROR", \
	"NOT_SUPPORT", \
}

/**
 * @struct cam_usr_info_s
 * sensor device param struct for user
 * @NO{S10E02C08}
 */
typedef struct cam_usr_info_s {
	int32_t state;
	cam_parameter_t iparam;
} cam_usr_info_t;

#ifndef HOBOT_MCU_CAMSYS
#define SENSOR_IOC_MAGIC      'x'
#define SENSOR_TUNING_PARAM   _IOW(SENSOR_IOC_MAGIC, 0U, sensor_tuning_data_t)
#define SENSOR_OPEN_CNT       _IOR(SENSOR_IOC_MAGIC, 1U, int32_t)
#define SENSOR_SET_START_CNT  _IOW(SENSOR_IOC_MAGIC, 2U, int32_t)
#define SENSOR_GET_START_CNT  _IOR(SENSOR_IOC_MAGIC, 3U, int32_t)
#define SENSOR_USER_LOCK      _IOW(SENSOR_IOC_MAGIC, 4U, int32_t)
#define SENSOR_USER_UNLOCK    _IOW(SENSOR_IOC_MAGIC, 5U, int32_t)
#define SENSOR_AE_SHARE       _IOW(SENSOR_IOC_MAGIC, 6U, int32_t)

#define SENSOR_SET_INIT_CNT   _IOW(SENSOR_IOC_MAGIC, 8U, int32_t)
#define SENSOR_GET_INIT_CNT   _IOR(SENSOR_IOC_MAGIC, 9U, int32_t)
#define SENSOR_INPUT_PARAM    _IOW(SENSOR_IOC_MAGIC, 10U, sensor_input_param_t)
#define SENSOR_SET_INTRINSIC_PARAM _IOW(SENSOR_IOC_MAGIC, 11U, cam_usr_info_t)
#define SENSOR_GET_INTRINSIC_PARAM _IOR(SENSOR_IOC_MAGIC, 12U, cam_usr_info_t)

#define SENSOR_INIT_REQ       _IOW(SENSOR_IOC_MAGIC, 16U, int32_t)
#define SENSOR_INIT_RESULT    _IOW(SENSOR_IOC_MAGIC, 17U, int32_t)
#define SENSOR_DEINIT_REQ     _IOW(SENSOR_IOC_MAGIC, 18U, int32_t)
#define SENSOR_START          _IOW(SENSOR_IOC_MAGIC, 19U, int32_t)
#define SENSOR_STOP           _IOW(SENSOR_IOC_MAGIC, 20U, int32_t)
#define SENSOR_EVENT_GET      _IOR(SENSOR_IOC_MAGIC, 21U, sensor_event_info_t)
#define SENSOR_EVENT_PUT      _IOW(SENSOR_IOC_MAGIC, 22U, int32_t)
#define SENSOR_UPDATE_AE_INFO _IOW(SENSOR_IOC_MAGIC, 23U, sensor_ae_info_t)
#define SENSOR_GET_VERSION    _IOR(SENSOR_IOC_MAGIC, 24U, sensor_version_info_t)
#define SENSOR_WAIT_FE        _IOR(SENSOR_IOC_MAGIC, 25U, int32_t)
#define SENSOR_PRE_START      _IOR(SENSOR_IOC_MAGIC, 26U, int32_t)

/**
 * @def SENSOR_IOC_NAMES
 * sensor ioctl command name string array
 */
#define SENSOR_IOC_NAMES { \
	"SENSOR_TUNING_PARAM", \
	"SENSOR_OPEN_CNT", \
	"SENSOR_SET_START_CNT", \
	"SENSOR_GET_START_CNT", \
	"SENSOR_USER_LOCK", \
	"SENSOR_USER_UNLOCK", \
	"SENSOR_AE_SHARE", \
	"NC7", \
	"SENSOR_SET_INIT_CNT", \
	"SENSOR_GET_INIT_CNT", \
	"SENSOR_INPUT_PARAM", \
	"SENSOR_SET_INTRINSIC_PARAM", \
	"SENSOR_GET_INTRINSIC_PARAM", \
	"NC13", \
	"NC14", \
	"NC15", \
	"SENSOR_INIT_REQ", \
	"SENSOR_INIT_RESULT", \
	"SENSOR_DEINIT_REQ", \
	"SENSOR_START", \
	"SENSOR_STOP", \
	"SENSOR_EVENT_GET", \
	"SENSOR_EVENT_PUT", \
	"SENSOR_UPDATE_AE_INFO", \
	"SENSOR_GET_VERSION", \
	"SENSOR_WAIT_FE", \
	"SENSOR_PRE_START", \
}
#endif /* HOBOT_MCU_CAMSYS */

/* ---- sensor ctrl driver ---- */
#define SENSOR_CTRL_VER_MAJOR	(1u)
#define SENSOR_CTRL_VER_MINOR	(1u)

/**
 * @struct sensor_ctrl_info_s
 * camera sensor control info struct
 * @NO{S10E02C08}
 */
typedef struct sensor_ctrl_info_s {
	uint32_t port;
	uint32_t gain_num;
	uint32_t gain_buf[4];
	uint32_t dgain_num;
	uint32_t dgain_buf[4];
	uint32_t en_dgain;
	uint32_t line_num;
	uint32_t line_buf[4];
	uint32_t rgain;
	uint32_t bgain;
	uint32_t grgain;
	uint32_t gbgain;
	uint32_t af_pos;
	uint32_t zoom_pos;
	uint32_t mode;
	uint32_t color_temper;
	uint32_t id;
	uint32_t reserverd[7];
} sensor_ctrl_info_t;

/**
 * @struct sensor_ctrl_result_s
 * camera sensor control result struct
 * @NO{S10E02C08}
 */
typedef struct sensor_ctrl_result_s {
	uint32_t port;
	uint32_t id;
	uint32_t ops;
	int32_t result;
} sensor_ctrl_result_t;

#ifndef HOBOT_MCU_CAMSYS
#define CAMERA_CTRL_IOC_MAGIC    'x'
#define CAMERA_CTRL_IOC_BASE   (40)
#define SENSOR_CTRL_INFO_SYNC	_IOWR(CAMERA_CTRL_IOC_MAGIC, 40, sensor_ctrl_info_t)
#define SENSOR_CTRL_RESULT	_IOW(CAMERA_CTRL_IOC_MAGIC, 41, sensor_ctrl_result_t)
#define SENSOR_CTRL_GET_VERSION _IOR(CAMERA_CTRL_IOC_MAGIC, 48, sensor_version_info_t)

/**
 * @def SENSOR_CTRL_IOC_NAMES
 * sensor ctrl ioctl command name string array
 */
#define SENSOR_CTRL_IOC_NAMES { \
	"SENSOR_CTRL_INFO_SYNC", \
	"SENSOR_CTRL_RESULT", \
	"NC2", "NC3",  "NC4", "NC5", "NC6", "NC7",\
	"SENSOR_CTRL_GET_VERSION", \
}
#endif /* HOBOT_MCU_CAMSYS */

/* ---- sensor iq driver ---- */
#define SENSOR_IQ_VER_MAJOR	(1u)
#define SENSOR_IQ_VER_MINOR	(1u)

#define IQ_CALIBRATION_MAX_ID (4u) /**< calibration lut rows total size */
#define IQ_CALIB_NUM_LENGTH (100u) /**< calibration name length */
#ifdef __QNX__
#define IQ_CALIBRATION_TOTAL_SIZE (500u) /**< calibration lut cols total size */

//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
typedef struct LookupTable {
	void *ptr;
	uint16_t rows;
	uint16_t cols;
	uint16_t width;
//coverity[misra_c_2012_rule_5_5_violation:SUPPRESS], ## violation reason SYSSW_V_5.5_01
} LookupTable;
#endif
/**
 * @struct camra_calib_s
 * Define the descriptor of camera calibration
 * @NO{S10E02C09}
 */
typedef struct camera_calib_s {
	char name[IQ_CALIB_NUM_LENGTH]; /**< calibration name;*/
	uint32_t flow_id; /**< data flow path number. range: [0, SENSOR_IQ_MAX_CTX_NUM);*/
	uint32_t total_calib; /**< the num of calibration groups. range: [0, IQ_CALIBRATION_MAX_ID);*/
	uint32_t total_size
		[IQ_CALIBRATION_MAX_ID]; /**< the num of diff calibrations. range: [0, IQ_CALIBRATION_TOTAL_SIZE);*/
	uint32_t mem_size
		[IQ_CALIBRATION_MAX_ID]; /**< mem size of diff calibrations. range: [0, IQ_CALIBRATION_TOTAL_SIZE);*/
#ifdef __linux__
	void *plut[IQ_CALIBRATION_MAX_ID]; /**< calibration data;*/
#elif defined (__QNX__)
	LookupTable plut[IQ_CALIBRATION_MAX_ID][IQ_CALIBRATION_TOTAL_SIZE];
#endif
} camera_calib_t;
#ifdef __QNX__
typedef struct camera_calib_buf_s {
	int mem_size;
	int64_t handle;
	uint32_t flow_id;
} calib_buf_t;
#endif
#ifndef HOBOT_MCU_CAMSYS
#define AC_CALIB_IOC_MAGIC 'd'
#define AC_CALIB_INIT _IOW(AC_CALIB_IOC_MAGIC, 0u, camera_calib_t)
#define AC_CALIB_RELEASE _IOW(AC_CALIB_IOC_MAGIC, 1u, camera_calib_t)
#define AC_CALIB_TOTAL_SIZE _IOWR(AC_CALIB_IOC_MAGIC, 4u, uint32_t)
#define AC_CALIB_GET_VERSION _IOR(AC_CALIB_IOC_MAGIC, 5u, sensor_version_info_t)
#ifdef __QNX__
#define AC_CALIB_GET_MAP_SHARE _IOWR(AC_CALIB_IOC_MAGIC, 6u, calib_buf_t)
#define AC_CALIB_PUT_MAP_SHARE _IOW(AC_CALIB_IOC_MAGIC, 7u, calib_buf_t)
#endif
/**
 * @def SENSOR_IQ_IOC_NAMES
 * sensor iq ioctl command name string array
 */
#if defined __linux__
#define SENSOR_IQ_IOC_NAMES { \
	"AC_CALIB_INIT", \
	"AC_CALIB_RELEASE", \
	"NC3", \
	"AC_CALIB_TOTAL_SIZE", \
	"AC_CALIB_GET_VERSION", \
}
#elif defined __QNX_
#define SENSOR_IQ_IOC_NAMES { \
	"AC_CALIB_INIT", \
	"AC_CALIB_RELEASE", \
	"NC3", \
	"AC_CALIB_TOTAL_SIZE", \
	"AC_CALIB_GET_VERSION", \
	"AC_CALIB_GET_MAP_SHARE", \
	"AC_CALIB_PUT_MAP_SHARE",	\
}
#endif
#endif /* HOBOT_MCU_CAMSYS */

#ifdef __cplusplus
}
#endif

#endif /* __HOBOT_SENSOR_UAPI_H__ */
