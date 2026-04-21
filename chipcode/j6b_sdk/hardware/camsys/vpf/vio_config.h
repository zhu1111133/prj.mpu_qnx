/**
 * @file: vio_config.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_VIO_CONFIG_H
#define HOBOT_VIO_CONFIG_H

#include "osal.h"

#ifdef HOBOT_MCU_CAMSYS
#include <camsys_common.h>
#else

#ifndef __FILENAME__
#define __FILENAME__ (&(__builtin_strrchr(__FILE__, '/')[1]))
#endif

#ifndef IP_NAME
#define IP_NAME "VPF"
#endif

#if defined __linux__
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt, IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt, IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_dbg(fmt, ...)	osal_pr_debug("[D|%s|%s+%d]: "fmt, IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt, IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#elif defined __QNX__
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_err(fmt, ...)	(void)osal_pr_err("[E|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_warn(fmt, ...)	(void)osal_pr_warn("[W|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_dbg(fmt, ...)	osal_pr_debug("[D|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define vio_info(fmt, ...)	(void)osal_pr_info("[I|%s|%s+%d]: "fmt "\n", IP_NAME, __FILENAME__, __LINE__, ##__VA_ARGS__)
#endif
#endif

#define VIO_MAX_STREAM	64u
#define VIO_FLOW_ID_RESERVED 8u
#define VIO_STREAM_MASK 0xFFFFFFFFFFFFFFFFULL

#define HW_FORMAT_YUV422_8BIT	0x1Eu
#define HW_FORMAT_YUV422_10BIT	0x1Fu
#define HW_FORMAT_RAW8		0x2Au
#define HW_FORMAT_RAW10 	0x2Bu
#define HW_FORMAT_RAW12 	0x2Cu
#define HW_FORMAT_RAW14 	0x2Du
#define HW_FORMAT_RAW16 	0x2Eu
#define HW_FORMAT_RAW20 	0x2Fu
#define HW_FORMAT_RAW24		0x27u

#define INVALID_FLOW_ID 	0xFFFFu
#define INVALID_CTX_ID 		0xFFFFu
#define INVALID_CTX_INDEX 		0xFFFFu

#define MIPI_RX0 0u
#define MIPI_RX1 1u
#define MIPI_RX2 2u
#define MIPI_RX3 3u
#define MIPI_VC_MASK 0xf

#define FUSA_RBACK_TIMES 3u
#define FUSA_SW_ERR_CODE 0xffffu
#define FUSA_ENV_LEN 4u

#define MASK_8BIT 0xffu
#define BIT_8 8u

/**
 * @enum vio_video_state
 * Describe vio api status
 * @NO{S09E05C01}
 */
enum vio_video_state {
	VIO_VIDEO_CLOSE,
	VIO_VIDEO_OPEN,
	VIO_VIDEO_S_INPUT,
	VIO_VIDEO_INIT_ATTR,
	VIO_VIDEO_CHN_ATTR,
	VIO_VIDEO_REBUFS,
	VIO_VIDEO_STOP,
	VIO_VIDEO_START,
};

/**
 * @enum vio_subdev_state
 * Describe vio subdev status
 * @NO{S09E05C01}
 */
enum vio_subdev_state {
	VIO_SUBDEV_INIT_ATTR,
	VIO_SUBDEV_CHN_ATTR,
	VIO_SUBDEV_REQBUF,
	VIO_SUBDEV_STREAM_ON,
	VIO_SUBDEV_STREAM_OFF,
	VIO_SUBDEV_BIND_DONE,
	VIO_SUBDEV_DMA_OUTPUT,
};

/**
 * @enum FrameEventType
 * Describe frame event for poll
 * @NO{S09E05C01}
 */
enum FrameEventType {
	VIO_FRAME_NONE = 0,
	VIO_FRAME_DONE = 1,
	VIO_FRAME_NDONE = 2,
	VIO_FRAME_PREINT = 3,
	VIO_FRAME_DROP = 4,
	VIO_FRAME_HUP = 5,
};

#if defined __QNX__
typedef struct vpf_shm_buf_s {
	int32_t use_shm;
	int32_t shm_fd;
	int32_t size;
	uint64_t handle;
	uint8_t *buf;
} vpf_shm_buf_t;
#endif
/**
 * @struct vpf_ext_ctrl
 * @brief Define rxtra control command.
 * @NO{S09E05C01}
 */
struct vpf_ext_ctrl {
	uint32_t id;
	void *arg;
#if defined __QNX__
	int32_t need_return;
	int32_t data_size;
	vpf_shm_buf_t shm_buf;
#endif
};

#define MAGIC_NUMBER	0x12345678u
#define VIO_IOC_MAGIC 'p'

#define VIO_IOC_BIND_CTX         _IOWR(VIO_IOC_MAGIC, 0, int)
#define VIO_IOC_SET_ATTR    	 _IOW(VIO_IOC_MAGIC, 1, int)
#define VIO_IOC_GET_ATTR         _IOWR(VIO_IOC_MAGIC, 2, int)
#define VIO_IOC_SET_ATTR_EX      _IOW(VIO_IOC_MAGIC, 3, int)
#if defined __linux__
#define VIO_IOC_GET_ATTR_EX      _IOW(VIO_IOC_MAGIC, 4, int)
#else
#define VIO_IOC_GET_ATTR_EX      _IOWR(VIO_IOC_MAGIC, 4, int)
#endif

#define VIO_IOC_SET_ICH_ATTR     _IOW(VIO_IOC_MAGIC, 5, int)
#define VIO_IOC_SET_ICH_ATTR_EX  _IOW(VIO_IOC_MAGIC, 6, int)
#define VIO_IOC_GET_ICH_ATTR     _IOR(VIO_IOC_MAGIC, 7, int)
#define VIO_IOC_SET_OCH_ATTR     _IOW(VIO_IOC_MAGIC, 8, int)
#define VIO_IOC_SET_OCH_ATTR_EX  _IOW(VIO_IOC_MAGIC, 9, int)
#define VIO_IOC_GET_OCH_ATTR	 _IOR(VIO_IOC_MAGIC, 10, int)
#define VIO_IOC_QUERYBUF       	 _IOWR(VIO_IOC_MAGIC, 11, int)
#define VIO_IOC_REQBUFS     	 _IOW(VIO_IOC_MAGIC, 12, int)
#define VIO_IOC_START		 _IOW(VIO_IOC_MAGIC, 13, int)
#define VIO_IOC_STOP      	 _IOW(VIO_IOC_MAGIC, 14, int)
#define VIO_IOC_DQBUF     	 _IOR(VIO_IOC_MAGIC, 15, int)
#define VIO_IOC_QBUF       	 _IOW(VIO_IOC_MAGIC, 16, int)
#if defined __linux__
#define VIO_IOC_SET_CTRL     	 _IOW(VIO_IOC_MAGIC, 17, int)
#define VIO_IOC_GET_CTRL	 _IOWR(VIO_IOC_MAGIC, 18, int)
#else
#define VIO_IOC_SET_CTRL     	 _IOWR(VIO_IOC_MAGIC, 17, struct vpf_ext_ctrl)
#define VIO_IOC_GET_CTRL	 _IOWR(VIO_IOC_MAGIC, 18, struct vpf_ext_ctrl)
#endif
#define VIO_IOC_FLUSH_FRAME    	 _IO(VIO_IOC_MAGIC, 19)
#define VIO_IOC_SET_INTER_ATTR   _IOW(VIO_IOC_MAGIC, 20, int)
#define VIO_IOC_GET_VERSION      _IOR(VIO_IOC_MAGIC, 21, int)
#define VIO_IOC_EVENT_CB     	 _IOWR(VIO_IOC_MAGIC, 22, int)
#define VIO_IOC_EVENT_FILTER     _IOW(VIO_IOC_MAGIC, 23, int)

#define VIO_IOC_BIND_FLOW        _IOWR(VIO_IOC_MAGIC, 30, int)
#define VIO_IOC_BIND_NODE        _IOWR(VIO_IOC_MAGIC, 31, int)
#define VIO_IOC_ADD_NODE         _IOW(VIO_IOC_MAGIC, 32, int)
#define VIO_IOC_SET_CALLBACK     _IOR(VIO_IOC_MAGIC, 33, int)
#define VIO_IOC_CHK_HW_STATUS    _IO(VIO_IOC_MAGIC, 34)
#define VIO_IOC_UNBIND_NODE      _IOWR(VIO_IOC_MAGIC, 35, int)
#define VIO_IOC_DEL_NODE         _IOW(VIO_IOC_MAGIC, 36, int)

#define VIO_IOC_DBG_CTRL     	 _IOWR(VIO_IOC_MAGIC, 50, int)
#define VIO_IOC_SYS_INFO         _IOWR(VIO_IOC_MAGIC, 51, int)

#endif /* HOBOT_VIO_CONFIG_H */
