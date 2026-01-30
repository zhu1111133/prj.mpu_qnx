/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#ifndef IPCF_HAL_DATA_H
#define IPCF_HAL_DATA_H

#include <xtensa/xos_types.h>
#include <xtensa/xos.h>
#include <stddef.h>
#include <stdint.h>

#include "hb_vdsp_log.h"
#include "hb_ipcfhal_interface.h"

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IPCF_HAL_LOGINFO(fmt, ...)    vdsp_log_print(INFO_TYPE_LEVEL, "ipcfhal: %s()[%d] info: "fmt, \
								__func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IPCF_HAL_LOGERR(fmt, ...)     vdsp_log_print(ERR_TYPE_LEVEL, "ipcfhal: %s()[%d] error: "fmt, \
								__func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IPCF_HAL_LOGWARN(fmt, ...)    vdsp_log_print(WARN_TYPE_LEVEL, "ipcfhal: %s()[%d] warn: "fmt, \
								__func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IPCF_HAL_LOGDEBUG(fmt, ...)     vdsp_log_print(DBG_TYPE_LEVEL, "ipcfhal: %s()[%d] debug: "fmt, \
								__func__, __LINE__, ##__VA_ARGS__)

#define IPCFHAL_CHANNEL_CONFIG_MIN (0)/**< min config channel id*/
#define CONFIG_FILE_PATH_LEN (128u)/**< max length of file path*/

#define USER_API_VERSION_MAJOR	1
#define USER_API_VERSION_MINOR	0
#define USER_API_VERSION_PATCH	0

/**
 * @enum device_open_mode_e
 * Define the descriptor of device open mode.
 * @NO{S17E09C01}
 */
enum device_open_mode_e {
	DEVICE_OPEN_NONBLOCK = 0,/**< open device in noblock mode*/
	DEVICE_OPEN_BLOCK = 1,/**< open device in block mode*/
};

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
	uint32_t channel_id;/**< channel id*/
	uint64_t buffer;/**< data*/
	uint32_t len;/**< data size*/
};

/**
 * @struct ipcf_rxinfo_t
 * @brief Define the descriptor of rx information.
 * @NO{S17E09C01}
 */
struct ipcf_rxinfo_t {
	uint32_t channel_id;/**< channel id*/
	uint64_t buffer;/**< data*/
	uint32_t len;/**< data size*/
	int32_t timeout;/**< timeout*/
	uint32_t pkg_num;/**< package count in data*/
};

/**
 * @struct config_info_t
 * @brief Define the descriptor of config information.
 * @NO{S17E09C01}
 */
struct config_info_t{
	uint32_t channel_id;/**< channel id*/
	uint32_t fifo_size;/**< channel fifo size*/
	uint32_t fifo_type;/**< fifo type*/
};

/**
 * @struct ipcf_bufv
 * @brief Define the descriptor of ipcf vdsp msg buf
 * @NO{S17E09C01}
 */
struct ipcf_bufv {
	const void *base;/**< msg base */
	uint32_t size;/**< msg size */
};

int32_t ipcf_get_channel_info(const char *name, ipcfhal_chan_t *channel);
int32_t ipcfhal_channel_sendv(struct ipcf_bufv *bufv, uint32_t bufv_num, ipcfhal_chan_t *channel);

#endif /* IPCF_HAL_DATA_H */
