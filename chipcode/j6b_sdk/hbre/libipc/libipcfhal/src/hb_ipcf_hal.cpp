//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2021-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

/**
 * @file hb_ipcf_hal.cpp
 *
 * @NO{S17E09C01U}
 * @ASIL{B}
 */

/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#include <sys/ioctl.h>
#include <dirent.h>
#include <stdint.h>
#include <fcntl.h>
#include <getopt.h>
#ifdef __QNX__
#include <devctl.h>
#else
#include <linux/types.h>
#endif
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <fstream>
#include <iostream>

#include "json/json.h"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_data.h"
#include "ipcf_hal_errno.h"
#include "ipcf_hal_log.h"
/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define DEVICE_EER  (-1)/**< device no exist*/
#define NAME_LENGTH (64u)

/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------- Function Prototypes -----------------------------*/
/******************************************************************************/
static int32_t device_exist(struct dev_info_t *dev);
static int32_t device_init(struct dev_info_t *dev, int32_t block);
static int32_t device_deinit(struct dev_info_t *dev);
static int32_t ipcf_channel_config(struct IPCFHAL_Channel *channel);
static int32_t ipcf_channel_deconfig(struct IPCFHAL_Channel *channel);
static int32_t ipcf_check_version(uint32_t fd, uint32_t major, uint32_t minor);

/******************************************************************************/
/*---------------------------- Global variables  -----------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Local variables  ------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*---------------------------- Global Function -------------------------------*/
/******************************************************************************/
__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_ipcfhal_getchan_byjson(const char *name,
				ipcfhal_chan_t *channel,
				const char *json_file)
{
	const char *filename = json_file;
	char config_num[NAME_LENGTH] = {0};
	char channel_name[NAME_LENGTH] = {0};
	int32_t i = 0;
	int32_t instance = 0;/**< default use instance 0*/
	int32_t channel_id = -(int32_t)IPCFHAL_CHANNEL_ID_UNUSED;
	int32_t log_level = 0;  ///< log_level setup by json
	int32_t number = 0, number_max = 0;
	Json::CharReaderBuilder json_builder;
	Json::Value jsonRoot = Json::Value::null;
	Json::Value jsonConfig = Json::Value::null;
	std::string errs;

	if (channel == NULL || name == NULL || filename == NULL) {
		IPCF_HAL_LOGERR("config fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	snprintf(channel_name, sizeof(channel_name), "%s", name);
	if (strlen(channel_name) == 0U || strlen(filename) == 0U) {
		IPCF_HAL_LOGERR("config fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	std::ifstream ifs(filename, std::ios::in);
	if (!parseFromStream(json_builder, ifs, &jsonRoot, &errs)) {
		IPCF_HAL_LOGERR("read json file failed\n");
		ifs.close();

		return -IPCF_HAL_E_CONFIG_FAIL;
	}
	// set log level
	log_level = jsonRoot["log_level"].asInt();
	if (setenv(LOGLEVEL_ENV, std::to_string(log_level).c_str(), 1) < 0) {
		IPCF_HAL_LOGWARN("set log level error\n");
	}
	// set channel
	number = jsonRoot["config_num"].asInt();
	number_max = jsonRoot["config_num_max"].asInt();
	if (number > number_max) {
		number = number_max;
		IPCF_HAL_LOGWARN("%s config number %d degenerates to number_max %d\n",
				  json_file, number, number_max);
	}

	for (i = IPCFHAL_CHANNEL_CONFIG_MIN; i < number; ++i) {
		snprintf(config_num, sizeof(config_num), "config_%d", i);
		jsonConfig = jsonRoot[config_num];
		if (jsonConfig.isNull()) {
			IPCF_HAL_LOGWARN("%s json is empty.\n", config_num);
			continue;
		}

		std::string cha_name = jsonConfig["name"].asString();
		if (cha_name.compare(channel_name))
			continue;
		if (jsonConfig.isMember("instance")) {
			instance = jsonConfig["instance"].asInt();
		} else {
			/**
			* The instance field is not configured for compatibility with some existing applications,
			* default initial value of instance is 0.
			*/
			instance = 0;
		}
		if (instance < 0) {
			IPCF_HAL_LOGERR("name %s channel %d max allowed %d.\n",
					channel_name, channel_id, number_max);
			ifs.close();

			return -IPCF_HAL_E_CONFIG_FAIL;
		}

		if (jsonConfig.isMember("channel")) {
			channel_id = jsonConfig["channel"].asInt();
		} else {
			channel_id = -(int32_t)IPCFHAL_CHANNEL_ID_UNUSED;
		}

		if ((channel_id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
			(channel_id >= number_max)) {
			IPCF_HAL_LOGERR("name %s channel %d max allowed %d.\n",
					channel_name, channel_id, number_max);
			ifs.close();

			return -IPCF_HAL_E_CONFIG_FAIL;
		}
		memcpy(channel->name, channel_name, sizeof(channel_name));
		channel->instance = instance;
		channel->id = channel_id;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_04
		channel->ipcf_hal.pkg_size_max = jsonConfig["pkg_size_max"].asInt();
		channel->fifo_size = jsonConfig["fifo_size"].asInt();
		channel->fifo_type = jsonConfig["fifo_type"].asInt();
		std::string ipcf_dev_path = jsonConfig["ipcf_dev_path"].asString();
		if (ipcf_dev_path.length() < CONFIG_FILE_PATH_LEN) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			memcpy(channel->ipcf_dev.dev_path, ipcf_dev_path.c_str(), \
				ipcf_dev_path.length());
		} else {
			IPCF_HAL_LOGERR("dev path %s too long.\n", ipcf_dev_path.c_str());
			ifs.close();

			return -IPCF_HAL_E_CONFIG_FAIL;
		}

		std::string ipcf_dev_name = jsonConfig["ipcf_dev_name"].asString();
		if (ipcf_dev_name.length() < CONFIG_FILE_PATH_LEN) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			memcpy(channel->ipcf_dev.dev_name, ipcf_dev_name.c_str(), \
				ipcf_dev_name.length());
		} else {
			IPCF_HAL_LOGERR("dev name %s too long.\n", ipcf_dev_name.c_str());
			ifs.close();

			return -IPCF_HAL_E_CONFIG_FAIL;
		}

		IPCF_HAL_LOGDEBUG("config: %s\n", config_num);
		IPCF_HAL_LOGDEBUG("name: %s\n", channel->name);
		IPCF_HAL_LOGDEBUG("instance: %d\n", channel->instance);
		IPCF_HAL_LOGDEBUG("channel id: %d\n", channel->id);
		IPCF_HAL_LOGDEBUG("pkg_size_max: %d\n", channel->ipcf_hal.pkg_size_max);
		IPCF_HAL_LOGDEBUG("fifo_size: %d\n", channel->fifo_size);
		IPCF_HAL_LOGDEBUG("fifo_type: %d\n", channel->fifo_type);
		IPCF_HAL_LOGDEBUG("dev: %s\n", channel->ipcf_dev.dev_path);
		break;
	}

	if (channel_id == -(int32_t)IPCFHAL_CHANNEL_ID_UNUSED) {
		IPCF_HAL_LOGERR("%s get config info by json fail, not in json.\n", name);
	}

	ifs.close();

	return channel_id;
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_ipcfhal_init(ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;

	if (channel == NULL) {
		IPCF_HAL_LOGERR("init fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
	    (channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
	    (strlen(channel->name) == 0U)) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d info error, init failed.\n",
				channel->name, channel->instance, channel->id);

		return -IPCF_HAL_E_NOK;
	}

	if (channel->ipcf_hal.init_state) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d already inited, skip init.\n",
				channel->name, channel->instance, channel->id);

		return -IPCF_HAL_E_REINIT;
	} else {  // reset state
		channel->ipcf_dev.users = 0;
		channel->ipcf_dev.vaild_state = false;
		channel->ipcf_hal.init_state = false;
		channel->ipcf_hal.vaild_state = false;
	}

	/* init device */
	ret = device_exist(&channel->ipcf_dev);
	if (ret) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d no device, ret %d.\n",
				channel->name, channel->instance, channel->id, ret);

		return -IPCF_HAL_E_NOK;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = device_init(&channel->ipcf_dev, DEVICE_OPEN_NONBLOCK);
	if (ret) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d device %s init failed, ret %d.\n",
				channel->name, channel->instance, channel->id, channel->ipcf_dev.dev_path, ret);

		return -IPCF_HAL_E_NOK;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = ipcf_check_version(channel->ipcf_dev.fd, USER_API_VERSION_MAJOR, USER_API_VERSION_MINOR);
	if (ret < 0) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d device %s version no match, ret %d.\n",
				channel->name, channel->instance, channel->id, channel->ipcf_dev.dev_path, ret);

		return ret;
	}

	channel->ipcf_hal.init_state = true;
	IPCF_HAL_LOGINFO("[channel] %s [ins] %d [id] %d init success.\n",
				channel->name, channel->instance, channel->id);

	return ret;
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_ipcfhal_config(ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;

	if (channel == NULL) {
		IPCF_HAL_LOGERR("config fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
	    (channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
	    (strlen(channel->name) == 0U)) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d info error, config failed.\n",
				channel->name, channel->instance, channel->id);

		return -IPCF_HAL_E_NOK;
	}

	if (channel->ipcf_hal.init_state == false) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d not init but config.\n",
				channel->name, channel->instance, channel->id);

		return -IPCF_HAL_E_UNINIT;
	}

	if (channel->ipcf_hal.vaild_state) {
		IPCF_HAL_LOGINFO("[channel] %s [ins] %d [id] %d re-config.\n",
				channel->name, channel->instance, channel->id);
		channel->ipcf_hal.vaild_state = false;
	}

	/* channel config */
	ret = ipcf_channel_config(channel);
	if (ret) {
		IPCF_HAL_LOGWARN("[channel] %s [ins] %d [id] %d can't config, ret %d\n",
				channel->name, channel->instance, channel->id, ret);

		return ret;
	}

	channel->ipcf_hal.vaild_state = true;
	IPCF_HAL_LOGINFO("[channel] %s [ins] %d [id] %d config success.\n",
		channel->name, channel->instance, channel->id);

	return ret;
}
__attribute__((no_sanitize("address")))
__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t hb_ipcfhal_send(const uint8_t *data, uint32_t length,
			ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK, err = 0;
#ifdef __QNX__
	int32_t __ret_value = 0;
	size_t total_len = sizeof(struct ipcf_txinfo_t) + length;
	struct ipcf_txinfo_t *tx_info = (struct ipcf_txinfo_t *)malloc(total_len);
#else
	struct ipcf_txinfo_t tx_info;
#endif

#ifdef __QNX__
	memset(tx_info, 0, total_len);
#else
	memset(&tx_info, 0, sizeof(tx_info));
#endif
	if (channel == NULL || data == NULL) {
		IPCF_HAL_LOGERR("send fail, invalid param.\n");
#ifdef __QNX__
		free(tx_info);
#endif
		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
	    (channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
	    (strlen(channel->name) == 0U)) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d info error, send failed.\n",
				channel->name, channel->instance, channel->id);
#ifdef __QNX__
		free(tx_info);
#endif
		return -IPCF_HAL_E_NOK;
	}

	if (channel->ipcf_hal.init_state == false) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		IPCF_HAL_LOGRatelimited(LOG_ERROR, "[channel] %s [ins] %d [id] %d not init but send.\n",
				channel->name, channel->instance, channel->id);
#ifdef __QNX__
		free(tx_info);
#endif
		return -IPCF_HAL_E_UNINIT;
	}

	if (!channel->ipcf_hal.vaild_state) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		IPCF_HAL_LOGRatelimited(LOG_ERROR, "[channel] %s [ins] %d [id] %d not config but send.\n",
				channel->name, channel->instance, channel->id);
#ifdef __QNX__
		free(tx_info);
#endif
		return -IPCF_HAL_E_UNINIT;
	}

	if ((length == IPCFHAL_CHANNEL_PACKAGE_SIZE_MIN) ||
		(length > channel->ipcf_hal.pkg_size_max)) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		IPCF_HAL_LOGRatelimited(LOG_ERROR, "[channel] %s [ins] %d [id] %d input param err, len %u\n",
					channel->name, channel->instance, channel->id, length);
#ifdef __QNX__
		free(tx_info);
#endif
		return -IPCF_HAL_E_PARAM_INVALID;
	}

#ifdef __QNX__
	tx_info->instance = channel->instance;
	tx_info->channel_id = (uint32_t)channel->id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	tx_info->buffer = (uint64_t)data;
	tx_info->len = (uint32_t)length;
	memcpy(tx_info->data, data, length);

	ret = devctl(channel->ipcf_dev.fd, IPCF_IO_DATA_WRITE, tx_info, total_len, &__ret_value);
	ret = (ret == EOK) ? __ret_value : ret;
	errno = -ret;
	free(tx_info);
#else
	tx_info.instance = channel->instance;
	tx_info.channel_id = (uint32_t)channel->id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	tx_info.buffer = (uint64_t)data;
	tx_info.len = (uint32_t)length;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = write(channel->ipcf_dev.fd, reinterpret_cast<char *>(&tx_info),
			sizeof(tx_info));
	ret = (ret >= 0) ? (int32_t)length : ret;
#endif
	if (ret < 0) {
		err = errno;
		if (err == EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else if (err == EAGAIN)
			ret = -IPCF_HAL_E_CHANNEL_INVALID;
		else if (err == EOVERFLOW)
			ret = -IPCF_HAL_E_BUFFER_OVERFLOW;
		else if (err == EBADE)
			ret = -IPCF_HAL_E_TIMEOUT;
		else
			ret = -IPCF_HAL_E_NOK;
	}

	/* for debug */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	IPCF_HAL_print_timestamp("[channel] %s [ins] %d [id] %d send [len] %u ",
		channel->name, channel->instance, channel->id, length);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	IPCF_HAL_print(data, length, "[channel] %s [ins] %d [id] %d send [len] %u [ret] %d\n",
		channel->name, channel->instance, channel->id, length, ret);

	return ret;
}
__attribute__((no_sanitize("address")))
__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
int32_t hb_ipcfhal_recv(uint8_t *data, uint32_t length, int32_t timeout,
			ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK, err = 0;
#ifdef __QNX__
	int32_t __ret_value = 0;
	size_t total_len = sizeof(struct ipcf_rxinfo_t) + length;
	struct ipcf_rxinfo_t *rx_info = (struct ipcf_rxinfo_t *)malloc(total_len);
#else
	struct ipcf_rxinfo_t rx_info;
	int32_t valid_size = 0;
#endif

#ifdef __QNX__
	memset(rx_info, 0, total_len);
#else
	memset(&rx_info, 0, sizeof(rx_info));
#endif
	if (channel == NULL || data == NULL) {
		IPCF_HAL_LOGERR("recv fail, invalid param.\n");
#ifdef __QNX__
		free(rx_info);
#endif
		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
	    (channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
	    (strlen(channel->name) == 0U)) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d info error, recv failed.\n",
				channel->name, channel->instance, channel->id);
#ifdef __QNX__
		free(rx_info);
#endif
		return -IPCF_HAL_E_NOK;
	}

	if (!channel->ipcf_hal.vaild_state) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		IPCF_HAL_LOGRatelimited(LOG_ERROR, "[channel] %s [ins] %d [id] %d not config but recv.\n",
				channel->name, channel->instance, channel->id);
#ifdef __QNX__
		free(rx_info);
#endif
		return -IPCF_HAL_E_UNINIT;
	}

	if (length == IPCFHAL_CHANNEL_PACKAGE_SIZE_MIN) {
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
		IPCF_HAL_LOGRatelimited(LOG_ERROR, "[channel] %s [ins] %d [id] %d input param err, len %u\n",
					channel->name, channel->instance, channel->id, length);
#ifdef __QNX__
		free(rx_info);
#endif
		return -IPCF_HAL_E_PARAM_INVALID;
	}

#ifdef __QNX__
	rx_info->instance = channel->instance;
	rx_info->channel_id = (uint32_t)channel->id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	rx_info->buffer = (uint64_t)data;
	rx_info->len = (uint32_t)length;
	rx_info->timeout = timeout;
	ret = devctl(channel->ipcf_dev.fd, IPCF_IO_DATA_READ, rx_info, total_len, &__ret_value);
	ret = (ret == EOK) ? __ret_value : ret;
	errno = -ret;
#else
	rx_info.instance = channel->instance;
	rx_info.channel_id = (uint32_t)channel->id;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	rx_info.buffer = (uint64_t)data;
	rx_info.len = (uint32_t)length;
	rx_info.timeout = timeout;
	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	rx_info.valid_size = (uint64_t)&valid_size;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = read(channel->ipcf_dev.fd, reinterpret_cast<char *>(&rx_info),
		   sizeof(rx_info));
	ret = (ret >= 0) ? valid_size : ret;
#endif
	if (ret < 0) {
#ifdef __QNX__
		free(rx_info);
#endif
		err = errno;
		if (err == EINVAL)
			return -IPCF_HAL_E_PARAM_INVALID;
		else if (err == EAGAIN)
			return -IPCF_HAL_E_CHANNEL_INVALID;
		else if (err == EMSGSIZE)
			return -IPCF_HAL_E_BUFFER_OVERFLOW;
		else if (err == ETIMEDOUT || err == ERESTART)
			return -IPCF_HAL_E_TIMEOUT;
		else
			return -IPCF_HAL_E_NOK;
	} else if ((uint32_t)ret > channel->ipcf_hal.pkg_size_max) {
		IPCF_HAL_LOGWARN("Recv data too big, lenth[%d] > pkg_size_max[%u].\n",
			ret, channel->ipcf_hal.pkg_size_max);
	} else {
		IPCF_HAL_LOGDEBUG("Recv data length[%d]\n", ret);
	}

#ifdef __QNX__
	memcpy(data, rx_info->data, length);
	free(rx_info);
#endif
	/* for debug */
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	IPCF_HAL_print_timestamp("[channel] %s [ins] %d [id] %d recv [len] %u ",
		channel->name, channel->instance, channel->id, length);
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	IPCF_HAL_print(data, ret, "[channel] %s [ins] %d [id] %d recv [len] %u [ret] %d\n",
		channel->name, channel->instance, channel->id, length, ret);

	return ret;
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_ipcfhal_deinit(ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;

	if (channel == NULL) {
		IPCF_HAL_LOGERR("deinit fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
	    (channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
	    (strlen(channel->name) == 0U)) {
		IPCF_HAL_LOGERR("[channel] %s [ins] %d [id] %d info error, deinit failed.\n",
				channel->name, channel->instance, channel->id);

		return -IPCF_HAL_E_NOK;
	}

	if (channel->ipcf_hal.init_state == false) {
		IPCF_HAL_LOGINFO("[channel] %s [ins] %d [id] %d not init, no need to deinit.\n",
				channel->name, channel->instance, channel->id);

		return IPCF_HAL_E_OK;
	}

	/* channel deconfig */
	ret = ipcf_channel_deconfig(channel);
	if (ret) {
		IPCF_HAL_LOGWARN("[channel] %s [ins] %d [id] %d deconfig failed, ret %d\n",
				channel->name, channel->instance, channel->id, ret);
	}

	ret = device_deinit(&channel->ipcf_dev);
	if (ret) {
		IPCF_HAL_LOGWARN("[channel] %s [ins] %d [id] %d device %s deinit failed, ret %d.\n",
			channel->name, channel->instance, channel->id, channel->ipcf_dev.dev_path, ret);
	}else {
		IPCF_HAL_LOGINFO("[channel] %s [ins] %d [id] %d deinit success.\n",
			channel->name, channel->instance, channel->id);
		channel->ipcf_hal.vaild_state = false;
		channel->ipcf_hal.init_state = false;
	}

	return ret;
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_ipcfhal_get_version(uint32_t *major, uint32_t *minor, uint32_t *patch)
{
	if ((major == NULL) || (minor == NULL) || (patch == NULL)) {
		IPCF_HAL_LOGERR("invalid paramter.\n");

		return -IPCF_HAL_E_NOK;
	}

	*major = USER_API_VERSION_MAJOR;
	*minor = USER_API_VERSION_MINOR;
	*patch = USER_API_VERSION_PATCH;

	return IPCF_HAL_E_OK;
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_ipcfhal_trans_err(int32_t err_code, char **err_str)
{
	const char *plog = NULL;

	if (err_str == NULL) {
		IPCF_HAL_LOGERR("err_str is NULL\n");

		return -IPCF_HAL_E_NOK;
	}

	*err_str = NULL;

	switch (err_code) {
	case IPCF_HAL_E_OK:
		plog = "General OK\n";
		break;
	case -IPCF_HAL_E_NOK:
		plog = "General Not OK\n";
		break;
	case -IPCF_HAL_E_CONFIG_FAIL:
		plog = "Config fail\n";
		break;
	case -IPCF_HAL_E_WRONG_CONFIGURATION:
		plog = "Wrong configuration\n";
		break;
	case -IPCF_HAL_E_NULL_POINTER:
		plog = "A null pointer was passed as an argument\n";
		break;
	case -IPCF_HAL_E_PARAM_INVALID:
		plog = "A parameter was invalid\n";
		break;
	case -IPCF_HAL_E_LENGTH_TOO_SMALL:
		plog = "Length too small\n";
		break;
	case -IPCF_HAL_E_INIT_FAILED:
		plog = "Initialization failed\n";
		break;
	case -IPCF_HAL_E_UNINIT:
		plog = "Called before initialization\n";
		break;
	case -IPCF_HAL_E_BUFFER_OVERFLOW:
		plog = "Source address or destination address Buffer overflow\n";
		break;
	case -IPCF_HAL_E_ALLOC_FAIL:
		plog = "Source alloc fail\n";
		break;
	case -IPCF_HAL_E_TIMEOUT:
		plog = "Expired the time out\n";
		break;
	case -IPCF_HAL_E_REINIT:
		plog = "Re initilize\n";
		break;
	case -IPCF_HAL_E_BUSY:
		plog = "Busy\n";
		break;
	case -IPCF_HAL_E_CHANNEL_INVALID:
		plog = "Channel is invalid\n";
		break;
	default:
		IPCF_HAL_LOGERR("err_code %d is invalid\n", err_code);

		return -IPCF_HAL_E_PARAM_INVALID;
	}
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	*err_str = (char *)plog;

	return IPCF_HAL_E_OK;
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t HorizonHal_IPCF_Init(IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_init(channel);
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t HorizonHal_IPCF_GetChannelbyJson(const char *name,
					IPCFHAL_Channel *channel,
					const char *json_file)
{
	return hb_ipcfhal_getchan_byjson(name, channel, json_file);
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t HorizonHal_IPCF_Config(IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_config(channel);
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t HorizonHal_IPCF_Send(const uint8_t *data, uint32_t length,
				IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_send(data, length, channel);
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t HorizonHal_IPCF_Recv(uint8_t *data, uint32_t length, int32_t timeout,
				IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_recv(data, length, timeout, channel);
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t HorizonHal_IPCF_Deinit(IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_deinit(channel);
}

__attribute__((visibility("default")))
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_ipcfhal_request_channel_tovdsp(int32_t dsp_id, ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK, err = 0;
	struct request_chan_info_t info = {0,};
	ipcfhal_chan_t local_channel;
	int32_t fd = 0;

	if ((dsp_id < 0) || (dsp_id >= VDSP_NUM) || (channel == NULL)) {
		IPCF_HAL_LOGERR("invalid param: dsp_id[%d] out of range[0, 1] or channel is NULL\n", dsp_id);
		return -IPCF_HAL_E_PARAM_INVALID;
	}

	/*init local channel info*/
	local_channel.fifo_size = IPCF_TOVDSP_DEF_FIFO_SIZE;
	local_channel.fifo_type = IPCF_TOVDSP_DEF_FIFO_TYPE;
	local_channel.ipcf_hal.pkg_size_max = IPCF_TOVDSP_DEF_PKG_SIZE_MAX;
	memcpy(local_channel.name, IPCF_TOVDSP_DEF_NAME, sizeof(IPCF_TOVDSP_DEF_NAME));
	memcpy(local_channel.ipcf_dev.dev_path, IPCF_TOVDSP_DEF_DEV_PATH, sizeof(IPCF_TOVDSP_DEF_DEV_PATH));
	memcpy(local_channel.ipcf_dev.dev_name, IPCF_TOVDSP_DEF_DEV_NAME, sizeof(IPCF_TOVDSP_DEF_DEV_NAME));
	info.dsp_id = dsp_id;

	while (true) {
		// reset state
		local_channel.ipcf_dev.fd = -1;
		local_channel.ipcf_dev.users = 0;
		local_channel.ipcf_dev.vaild_state = false;
		local_channel.ipcf_hal.init_state = false;
		local_channel.ipcf_hal.vaild_state = false;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		fd = open(IPCF_TOVDSP_DEF_DEV_PATH, O_RDWR | O_NONBLOCK);
		if (fd < 0) {
			err = errno;
			IPCF_HAL_LOGERR("Open device failed, errno = %d\n", err);
			return -IPCF_HAL_E_NOK;
		}

		/*query unused channel*/
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		ret = ioctl(fd, IPCF_IO_MASK_CHANNEL_REQUEST, &info);
#ifdef __QNX__
		errno = -ret;
#endif
		if (ret < 0) {
			err = errno;
			if (err == EBUSY)
				ret = -IPCF_HAL_E_BUSY;
			else
				ret = -IPCF_HAL_E_NOK;
			IPCF_HAL_LOGWARN("dsp_id[%d] no unused channels were found, errno = %d\n", dsp_id, err);
			close(fd);
			return ret;
		}
		close(fd);
		local_channel.instance = info.instance;
		local_channel.id = info.channel_id;

		/*take up channel*/
		ret = hb_ipcfhal_init(&local_channel);
		if (ret < 0) {
			IPCF_HAL_LOGERR("hb_ipcfhal_init(ins %d ch %d) failed, ret = %d\n",
				local_channel.instance, local_channel.id, ret);
			return ret;
		}
		ret = hb_ipcfhal_config(&local_channel);
		if (ret < 0) {
			(void)device_deinit(&local_channel.ipcf_dev);
			continue;
		}
		snprintf(local_channel.name, sizeof(local_channel.name), IPCF_TOVDSP_DEF_NAME"_ins%dch%d",
			local_channel.instance, local_channel.id);
		memcpy(channel, &local_channel, sizeof(local_channel));
		IPCF_HAL_LOGINFO("[DSP] %d [channel] %s [ins] %d [id] %d request success.\n",
			dsp_id, channel->name, channel->instance, channel->id);

		return IPCF_HAL_E_OK;
	}
}

/******************************************************************************/
/*---------------------------- Local Function --------------------------------*/
/******************************************************************************/
/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief Test device whether exist.
 *
 * @param[in] instance: device
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t device_exist(struct dev_info_t *dev)
{
	DIR *dp = NULL;
	struct dirent *dirp = NULL;

	dp = opendir("/dev");
	if (dp == NULL) {
		IPCF_HAL_LOGERR("open dir error\n");

		return DEVICE_EER;
	}

	dirp = readdir(dp);
	while (dirp) {
		if (strcmp(dirp->d_name, dev->dev_name) == 0)
			break;
		dirp = readdir(dp);
	}

	closedir(dp);
	if (dirp) {
		dev->vaild_state = true;
	} else {
		dev->vaild_state = false;

		return DEVICE_EER;
	}

	return 0;
}

/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief Device init.
 *
 * @param[in] dev: device.
 * @param[in] block: block or noblock.
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t device_init(struct dev_info_t *dev, int32_t block)
{
	int32_t err = 0;

	if (dev->vaild_state == false)
		return -1;

	if (dev->users == 0U) {
		if (block) {
			dev->fd = open(dev->dev_path, O_RDWR);
		} else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			dev->fd = open(dev->dev_path, O_RDWR | O_NONBLOCK);
		}

		if (dev->fd < 0) {
			err = errno;
			IPCF_HAL_LOGERR("Open device failed, %s\n", strerror(err));

			return DEVICE_EER;
		}
	}

	++dev->users;

	return 0;
}

/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief Device deinit.
 *
 * @param[in] dev: device.
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t device_deinit(struct dev_info_t *dev)
{
	if (!dev->vaild_state)
		return -1;

	--dev->users;
	if (dev->users == 0U) {
		close(dev->fd);
		dev->fd = -1;
	}

	return 0;
}

/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief channel config mask.
 *
 * @param[in] channel: channel.
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipcf_channel_config(struct IPCFHAL_Channel *channel)
{
	int32_t ret = IPCF_HAL_E_OK, err = 0;
	struct config_info_t info;

	info.instance = channel->instance;
	info.channel_id = (uint32_t)channel->id;
	info.fifo_size = (uint32_t)channel->fifo_size;
	info.fifo_type = (uint32_t)channel->fifo_type;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(channel->ipcf_dev.fd, IPCF_IO_MASK_CHANNEL_CONFIG, &info);
#ifdef __QNX__
	errno = -ret;
#endif
	if (ret < 0) {
		err = errno;
		if (err == EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else if (err == ENOMEM)
			ret = -IPCF_HAL_E_ALLOC_FAIL;
		else
			ret = -IPCF_HAL_E_NOK;
		IPCF_HAL_LOGWARN("channel can't config fd %d, errno = %d\n", channel->ipcf_dev.fd, err);
	}

	return ret;
}

/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief channel deconfig mask.
 *
 * @param[in] channel: channel.
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipcf_channel_deconfig(struct IPCFHAL_Channel *channel)
{
	int32_t ret = IPCF_HAL_E_OK, err = 0;
	struct deconfig_info_t config;

	config.instance = (uint32_t)channel->instance;
	config.channel_id = (uint32_t)channel->id;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(channel->ipcf_dev.fd, IPCF_IO_MASK_CHANNEL_DISABLE, &config);
#ifdef __QNX__
	errno = -ret;
#endif
	if (ret < 0) {
		err = errno;
		IPCF_HAL_LOGERR("channel deconfig failed, %s\n", strerror(err));
		if (err == EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else
			ret = -IPCF_HAL_E_NOK;
	}

	return ret;
}

/**
 * @NO{S17E09C01U}
 * @ASIL{B}
 * @brief check ipc driver version
 *
 * @param[in] fd: file descriptor
 * @param[in] major: major number
 * @param[in] minor: minor number
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ipcf_check_version(uint32_t fd, uint32_t major, uint32_t minor)
{
	int32_t ret;

	struct ipcf_ver_check_info ver = {
		.major = 0,
		.minor = 0,
	};
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = ioctl(fd, IPCF_IO_CHECK_VERSION, (void *)&ver);
	if (ret < 0) {
		IPCF_HAL_LOGERR("IPCF_IO_CHECK_VERSION is failed: %d\n", ret);

		return -IPCF_HAL_E_PARAM_INVALID;
	}

	if (ver.major != major || ver.minor != minor) {
		IPCF_HAL_LOGERR("version no match, lib major: %d, lib minor %d, drv major: %d, drv minor: %d\n",
			major, minor, ver.major, ver.minor);

		return -IPCF_HAL_E_NOK;
	}

	return 0;
}
