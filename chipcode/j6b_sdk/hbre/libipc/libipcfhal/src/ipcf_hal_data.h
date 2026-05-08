//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file ipcf_hal_data.h
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#ifndef IPCF_HAL_DATA_H
#define IPCF_HAL_DATA_H
#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include <stdint.h>

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define IPCF_IOC_MAGIC                'i'/**< ioctl magic number*/
#ifdef __QNX__
#define IPCF_IO_MASK_CHANNEL_CONFIG    _IOW(IPCF_IOC_MAGIC, 8, struct config_info_t)/**< ioctl config channel command*/
#define IPCF_IO_MASK_CHANNEL_DISABLE   _IOW(IPCF_IOC_MAGIC, 9, struct deconfig_info_t)/**< ioctl disable channel command*/
#define IPCF_IO_CHECK_VERSION          _IOWR(IPCF_IOC_MAGIC, 10, struct ipcf_ver_check_info)/**< ioctl check version*/
#define	IPCF_IO_DATA_READ	       _IOWR(IPCF_IOC_MAGIC, 11, struct ipcf_rxinfo_t)
#define	IPCF_IO_DATA_WRITE	       _IOWR(IPCF_IOC_MAGIC, 12, struct ipcf_txinfo_t)
#else
#define IPCF_IO_MASK_CHANNEL_CONFIG    _IO(IPCF_IOC_MAGIC, 8)/**< ioctl config channel command*/
#define IPCF_IO_MASK_CHANNEL_DISABLE   _IO(IPCF_IOC_MAGIC, 9)/**< ioctl disable channel command*/
#define IPCF_IO_CHECK_VERSION          _IOWR(IPCF_IOC_MAGIC, 10, struct ipcf_ver_check_info)/**< ioctl check version*/
#endif
#define	IPCF_IO_MASK_CHANNEL_REQUEST	_IOWR(IPCF_IOC_MAGIC, 13, struct request_chan_info_t)

#define IPCFHAL_CHANNEL_CONFIG_MIN (0)/**< min config channel id*/
#define CONFIG_FILE_PATH_LEN (128u)/**< max length of file path*/
#define IPCF_TOVDSP_DEF_FIFO_SIZE	(64000)/**< tovdsp default channel fifo size*/
#define IPCF_TOVDSP_DEF_FIFO_TYPE	(0)/**< tovdsp default channel fifo size*/
#define IPCF_TOVDSP_DEF_PKG_SIZE_MAX	(4096u)/**< tovdsp default channel pkg size max*/
#define IPCF_TOVDSP_DEF_NAME		"request_tovdsp_chan"/**< tovdsp default channel name*/
#define IPCF_TOVDSP_DEF_DEV_PATH	"/dev/ipcdrv"/**< tovdsp default channel device path*/
#define IPCF_TOVDSP_DEF_DEV_NAME	"ipcdrv"/**< tovdsp default channel device name*/

#define VDSP0_IDX			(0)/**< vdsp0 id*/
#define VDSP1_IDX			(1)/**< vdsp1 id*/
#define VDSP_NUM			(2)/**< vdsp number*/
/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/
/* open device file by block / noblock */

/**
 * @enum device_open_mode_e
 * Define the descriptor of device open mode.
 * @NO{S17E09C01}
 */
enum device_open_mode_e {
	DEVICE_OPEN_NONBLOCK = 0,/**< open device in noblock mode*/
	DEVICE_OPEN_BLOCK = 1,/**< open device in block mode*/
};

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/
/**
 * @struct ipcf_ver_check_info
 * Define the descriptor of IPCF version check
 * @NO{S17E09C01}
 */
struct ipcf_ver_check_info {
	uint32_t major;/**< the major version number*/
	uint32_t minor;/**< the minor version number*/
};

/**
 * @struct ipcf_txinfo_t
 * @brief Define the descriptor of tx information.
 * @NO{S17E09C01}
 */
struct ipcf_txinfo_t {
	int32_t instance;/**< insance id*/
	uint32_t channel_id;/**< channel id*/
	uint64_t buffer;/**< data*/
	uint32_t len;/**< data size*/
#ifdef __QNX__
	char data[0];
#endif
};

/**
 * @struct ipcf_rxinfo_t
 * @brief Define the descriptor of rx information.
 * @NO{S17E09C01}
 */
struct ipcf_rxinfo_t {
	int32_t instance;/**< insance id*/
	uint32_t channel_id;/**< channel id*/
	uint64_t buffer;/**< data*/
	uint32_t len;/**< data size*/
	int32_t timeout;/**< timeout*/
	uint32_t pkg_num;/**< package count in data*/
#ifdef __QNX__
	char data[0];
#else
	uint64_t valid_size;/**< recv valid data size*/
#endif
};

/**
 * @struct config_info_t
 * @brief Define the descriptor of config information.
 * @NO{S17E09C01}
 */
struct config_info_t{
	int32_t instance;/**< insance id*/
	uint32_t channel_id;/**< channel id*/
	uint32_t fifo_size;/**< channel fifo size*/
	uint32_t fifo_type;/**< fifo type*/
};

struct deconfig_info_t {
	uint32_t instance;
	uint32_t channel_id;
};

/**
 * @struct request_chan_info_t
 * Define the descriptor of request channel information.
 * @NO{S17E09C01}
 */
struct request_chan_info_t {
	int32_t instance;/**< instance id*/
	int32_t channel_id;/**< channel id */
	int32_t dsp_id;/**< dsp id */
};

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/

#ifdef __cplusplus
}
#endif

#endif/*IPCF_HAL_DATA_H*/
