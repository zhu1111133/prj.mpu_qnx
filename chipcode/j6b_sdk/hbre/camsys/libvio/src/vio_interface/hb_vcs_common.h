//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: 
 *
 */

#ifndef HB_VCS_COMMON_H__
#define HB_VCS_COMMON_H__

#include "vpm_pipeline.h"
#include "hb_camera_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "cJSON.h"
#include "hb_vio_log.h"
#include "hb_vio_list.h"

#define UNIX_DOMAIN "/var/vio_service.unix"
#define OPEN_FLAG_RO (0)
#define OPEN_FLAG_RW (2)
#define HB_VIN_MP_CMD (1)
#define HB_VPM_MP_CMD (100u)
#define CFG_FILE_PATH_LEN (256u)
#define HB_VCS_DIAG_MODULE_ID (248u)
#define HB_VCS_DIAG_ENV_LEN (4u)
#define VCS_LOW_8_BIT_MASK (0xFF)
#define VCS_SHIFT_8_BIT (8u)
#define HB_VCS_DIAG_ERR_LEVEL_1 (1u)
#define HB_VCS_DIAG_ERR_LEVEL_2 (2u)
#define HB_VCS_DIAG_ERR_LEVEL_3 (3u)
#define HB_VCS_OFFSET_BIT_16 (0xF)
#define HB_VCS_OFFSET_BIT_32 (0x1F)
#define HB_VCS_OFFSET_BIT_64 (0x3F)
#define HB_VCS_OFFSET_BIT_4k (0xFFF)

#define SubEvent0 (0)
#define SubEvent1 (1)
#define SubEvent2 (2)
#define SubEvent3 (3)
#define SubEvent4 (4)
#define SubEvent5 (5)
#define SubEvent6 (6)
#define SubEvent7 (7)
#define SubEvent8 (8)
#define SubEvent9 (9)
#define SubEvent10 (10)
#define SubEvent11 (11)
#define SubEvent12 (12)
#define SubEvent13 (13)
#define SubEvent14 (14)
#define SubEvent15 (15)
#define SubEvent16 (16)
#define SubEvent17 (17)
#define SubEvent18 (18)
#define SubEvent19 (19)
#define SubEvent20 (20)
#define SubEvent21 (21)
#define SubEvent22 (22)

/* vcs diag event id */
typedef enum vcs_event_id_s {
	EventIdServiceSocketErr = 33,
	EventIdServiceSendErr,
	EventIdServiceRecvErr,
	EventIdServiceParamErr,
	EventIdServiceInitErr,
	EventIdServiceGetDataThreadErr,
	EventIdServiceGetPymThreadErr,
	EventIdServiceFreePymThreadErr,
	EventIdServiceClientErr,
	EventIdClientSocketErr,
	EventIdClientSendErr,
	EventIdClientRecvErr,
	EventIdClientParamErr,
	EventIdClientParserErr,
	EventIdClientMapErr,
	EventIdClientMsgCreateErr,
	EventIdInterfaceProcessFlagErr,
	EventIdInterfaceStatusErr,
	EventIdInterfaceParamErr
} vcs_event_id_t;

/**
 * @enum VIN_CMD_MSG 
 * vin message command @NO{S09E06C01U}
 */

enum VIN_CMD_MSG {
	HB_VIN_MP_INIT = HB_VIN_MP_CMD,
	HB_VIN_MP_DEINIT,
	HB_VIN_MP_START,
	HB_VIN_MP_STOP,
	HB_VIN_MP_RESET,
	HB_VIN_MP_POWER_ON,
	HB_VIN_MP_POWER_OFF,
	HB_VIN_MP_GET_FPS,
	HB_VIN_MP_GET_DATA,
	HB_VIN_MP_FREE_DATA,
	HB_VIN_MP_BYPASS_ENABLE,
	HB_VIN_MP_DYNAMIC_SWITCH,
	HB_VIN_MP_DYNAMIC_SWITCH_FPS,
	HB_VIN_MP_DYNAMIC_SWITCH_MODE,
	HB_VIN_MP_I2C_READ,
	HB_VIN_MP_I2C_WRITE,
	HB_VIN_MP_IPI_RESET,
	HB_VIN_MP_GET_SNS_INFO,
	HB_VIN_MP_CMD_MAX,
};

/**
 * @enum VPM_CMD_MSG
 * vpm message command @NO{S09E06C01U}
 */

enum VPM_CMD_MSG {
	HB_VPM_MP_INIT = HB_VPM_MP_CMD, // 100 FOR VPM
	HB_VPM_MP_DEINIT,
	HB_VPM_MP_START_PIPE,
	HB_VPM_MP_STOP_PIPE,
	HB_VPM_MP_SET_CALL_BACK,
	HB_VPM_MP_SET_PARAM,
	HB_VPM_MP_GET_PARAM,
	HB_VPM_MP_GET_DATA,
	HB_VPM_MP_GET_DATA_CONDITIONAL,
	HB_VPM_MP_RUN_PYM,
	HB_VPM_MP_FREE_ISPBUF,
	HB_VPM_MP_FREE_PYMBUF,
	HB_VPM_MP_GEN_GDC_CFG, // 113 FOR GDC
	HB_VPM_MP_SET_GDC_CFG,
	HB_VPM_MP_SET_GDC_CFG_OPT,
	HB_VPM_MP_FREE_GDC_CFG,
	HB_VPM_MP_RUN_GDC,
	HB_VPM_MP_RUN_GDC_OPT,
	HB_VPM_MP_RUN_GDC_ADV,
	HB_VPM_MP_FREE_GDCBUF,
	HB_VPM_MP_RUN_RAW,
	HB_VPM_MP_GET_ISP_AE,
	HB_VPM_MP_GET_ISP_AWB,
	HB_VPM_MP_CLIENT_EIXT,
	HB_VPM_MP_CMD_MAX,
};

/**
 * @struct vcs_isp_cfg_s
 * @brief Define the descriptor of vio service isp config
 * @NO{S09E06C01U}
 */

typedef struct vcs_isp_cfg_s {
	int32_t hw_id; /**< isp hardware id  */
	int32_t sched_mode; /**< isp schedule mode */
	int32_t output_format; /**< isp output format */
} vcs_isp_cfg_t;

/**
 * @struct vcs_pym_cfg_s
 * @brief Define the descriptor of vio service pym config
 * @NO{S09E06C01U}
 */
typedef struct vcs_pym_cfg_s {
	int32_t pym_hw_id; /**< pym hardware id  */
	int32_t pym_mode; /**< pym mode  */
	int32_t output_buf_num; /**< pym output buffer number  */
	int32_t src_in_w; /**< pym source input width  */
	int32_t src_in_h; /**< pym source input height  */
	int32_t src_in_s; /**< pym source input stride  */
	int32_t pingpong_ring; /**< pym pingpong ring buffer control  */
} vcs_pym_cfg_t;

/**
 * @struct vcs_gdc_cfg_s
 * @brief Define the descriptor of vio service gdc config
 * @NO{S09E06C01U}
 */

typedef struct vcs_gdc_cfg_s {
	int32_t buf_num; /**< gdc output buffer number   */
	int32_t fb_buf_num; /**< gdc input buffer number  */
} vcs_gdc_cfg_t;

/**
 * @struct vcs_vpm_cfg_s
 * @brief Define the descriptor of vio service vpm config
 * @NO{S09E06C01U}
 */

typedef struct vcs_vpm_cfg_s {
	uint32_t pipe_en[HB_VIO_PIPELINE_MAX]; /**< pipeline enable flag  */
	uint32_t isp_pipe_en[HB_VIO_PIPELINE_MAX]; /**< isp enable flag  */
	uint32_t pym_pipe_en[HB_VIO_PIPELINE_MAX]; /**< pym enable flag  */
	uint32_t gdc_pipe_en[HB_VIO_PIPELINE_MAX]; /**< gdc enable flag  */
	vcs_isp_cfg_t isp_cfg[HB_VIO_PIPELINE_MAX]; /**< isp config struct */
	vcs_pym_cfg_t pym_cfg[HB_VIO_PIPELINE_MAX]; /**< pym config struct  */
	vcs_gdc_cfg_t gdc_cfg[HB_VIO_PIPELINE_MAX]; /**< gdc config struct  */
} vcs_vpm_cfg_t;

/**
 * @struct vpm_info_s
 * @brief Define the descriptor of vio service vpm information
 * @NO{S09E06C01U}
 */

typedef struct vpm_info_s {
	pid_t pid; /**< pthread id  */
	int32_t client_fd; /**< client file descriptor  */
	int32_t client_id; /**< client id  */
	uint32_t cmd; /**< message command  */
	int32_t ret; /**< message return value */
	uint64_t client_addr; /**< client address */
	vcs_pym_info_t pym_info[HB_VIO_PIPELINE_MAX]; /**< pym information struct  */
	vcs_gdc_info_t gdc_info[HB_VIO_PIPELINE_MAX]; /**< gdc information struct  */
} vpm_info_t;

/**
 * @struct vpm_msg_s
 * @brief Define the descriptor of vio service vpm message
 * @NO{S09E06C01U}
 */

typedef struct vpm_msg_s {
	char vpm_cfg_file[CFG_FILE_PATH_LEN]; /**< vpm config file path  */
	vcs_vpm_cfg_t vpm_cfg; /**< vpm config struct  */
	uint32_t pipe_id; /**< pipeline id  */
	VIO_DATA_TYPE_E data_type; /**< vpm data type  */
	uint32_t gdc_id; /**< gdc hardware id  */
	int32_t rotate; /**< gdc rotation  */
	gdc_config_t gdc_cfg; /**< gdc binary config  */
	uint32_t cfg_buf; /**< gdc binary buffer  */
	uint64_t cfg_size; /**< gdc binary buffer size  */
	uint64_t paddr; /**< gdc binary buffer physical address  */
	hb_mem_common_buf_t gdc_cfg_buf; /**< gdc binary buffer */
	hb_mem_graphic_buf_t src_buf; /**< source buffer */
	hb_vio_buffer_t src_data; /**< gdc_in & pym_src buffer  */
	hb_vio_buffer_t dst_data; /**< gdc output buffer  */
	pym_buffer_v3_t pym_data_v3; /**< pym buffer information  */
	int32_t times; /**< for pym conditional api  */
	ae_info_t isp_ae; /**< for isp 2a share*/
	awb_info_t isp_awb; /**< for isp 2a share*/
} vpm_msg_t;

/* for vin data */

/**
 * @struct vpm_msg_s
 * @brief Define the descriptor of vio service vpm message
 * @NO{S09E06C01U}
 */

typedef struct vin_msg_s {
	char vin_cfg_file[CFG_FILE_PATH_LEN]; /**< vin config file path  */
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t index; /**< vin config file index  */
	uint32_t port; /**< vin port  */
	int32_t bypass_en; /**< vin bypass enable control  */
	uint32_t fps; /**< vin fps */
	CAM_DATA_TYPE_E data_type; /**< vin data type  */
	hb_vio_buffer_t data_info; /**< vin cim buffer information  */
	cam_img_info_t cam_img_info; /**< for vcam info(may only support in xj2)  */
	uint32_t mipi_entry_num; /**< vin mipi entry number  */
	uint32_t mipi_ipi_index; /**< vin mipi ipi index  */
	uint32_t mipi_ipi_enable; /**< vin mipi ipi enable control  */
	cam_parameter_t sp; /**< vin camera parameter  */
	uint8_t sns_type; /**< vin sensor type  */
} vin_msg_t;

/* for client <---> server */

/**
 * @struct vio_msg_s
 * @brief Define the descriptor of vio service message
 * @NO{S09E06C01U}
 */

typedef struct vio_msg_s {
	pid_t pid; /**< pthread id  */
	int32_t client_fd; /**< client file descriptor  */
	int32_t client_id; /**< client id  */
	uint32_t cmd; /**< message command  */
	int32_t ret; /**< message return value */
	uint64_t client_addr; /**< client address */
	vpm_msg_t vpm_msg; /**< vpm message control struct */
	vin_msg_t vin_msg; /**< vin message control struct */
} vio_msg_t;

#endif // HB_VCS_COMMON_H__
