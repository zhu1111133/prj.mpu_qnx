/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>

#include "ipcf_hal_data.h"
#include "hb_ipcfhal_interface.h"
#include "ipcf_hal.h"
#include "ipcf_hal_errno.h"

#define DEVICE_EER (-1)/**< device no exist*/
#define NAME_LENGTH (64u)/**< device no exist*/

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const char g_ipcf_dev_name[NAME_LENGTH] = "ipcdrv";

static int32_t device_exist(struct dev_info_t *dev)
{
	if (strcmp(g_ipcf_dev_name, dev->dev_name) == 0) {
		return 0;
	} else {
		IPCF_HAL_LOGERR("invalid dev name.\n");
		return DEVICE_EER;
	}
}

int32_t hb_ipcfhal_getchan_byjson(const char *name,
				ipcfhal_chan_t *channel,
				const char *json_file)
{
	const char *filename = json_file;
	char config_num[NAME_LENGTH] = {0};
	char channel_name[NAME_LENGTH] = {0};
	int32_t ret = 0;
	ipcfhal_chan_t tmp_channel = {0};

	if (channel == NULL || name == NULL || filename == NULL) {
		IPCF_HAL_LOGERR("config fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	snprintf(channel_name, sizeof(channel_name), "%s", name);
	if (strlen(channel_name) == 0U || strlen(filename) == 0U) {
		IPCF_HAL_LOGERR("config fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	// set channel
	ret = ipcf_get_channel_info(name, &tmp_channel);
	if (ret < 0) {
		IPCF_HAL_LOGERR("get channel information failed.\n");

		return -IPCF_HAL_E_NOK;
	}

	memcpy((void *)channel, (void *)&tmp_channel, sizeof(tmp_channel));

	IPCF_HAL_LOGINFO("config:%s name:%s instance:%d channel id:%d\n",
		config_num, channel->name, channel->instance, channel->id);
	IPCF_HAL_LOGINFO("\tpkg_size_max:%d fifo_size:%d fifo_type:%d dev:%s\n",
		channel->ipcf_hal.pkg_size_max, channel->fifo_size, channel->fifo_type, channel->ipcf_dev.dev_path);
	return channel->id;
}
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
		IPCF_HAL_LOGERR("[%d][%d] %s info error, init failed.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_NOK;
	}

	if (channel->ipcf_hal.init_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s already inited, skip init.\n",
				channel->instance, channel->id, channel->name);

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
		IPCF_HAL_LOGERR("[%d][%d] %s no device, ret %d.\n",
				channel->instance, channel->id, channel->name, ret);

		return -IPCF_HAL_E_NOK;
	}

	channel->ipcf_hal.init_state = true;
	IPCF_HAL_LOGINFO("[%d][%d] %s init success.\n",
				channel->instance, channel->id, channel->name);

	return ret;
}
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
		IPCF_HAL_LOGERR("[%d][%d] %s info error, config failed.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_NOK;
	}

	if (!channel->ipcf_hal.init_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s not init but config.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_UNINIT;
	}

	if (channel->ipcf_hal.vaild_state) {
		IPCF_HAL_LOGINFO("[%d][%d] %s re-config.\n",
				channel->instance, channel->id, channel->name);
		channel->ipcf_hal.vaild_state = false;
	}

	/* channel config */
	ret = ipcf_channel_config(channel);
	if (ret) {
		IPCF_HAL_LOGERR("[%d][%d] %s config failed, ret %d\n",
				channel->instance, channel->id, channel->name, ret);

		if (ret == -EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else if (ret == -ENOMEM)
			ret = -IPCF_HAL_E_ALLOC_FAIL;
		else
			ret = -IPCF_HAL_E_NOK;

		return ret;
	}

	channel->ipcf_hal.vaild_state = true;
	IPCF_HAL_LOGINFO("[%d][%d] %s config success.\n",
		channel->instance, channel->id, channel->name);

	return ret;
}

int32_t ipcfhal_channel_sendv(struct ipcf_bufv *bufv, uint32_t bufv_num, ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;
	struct ipcf_txinfo_t tx_info;

	memset(&tx_info, 0, sizeof(tx_info));
	if (channel == NULL) {
		IPCF_HAL_LOGERR("send fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
		(channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
		(strlen(channel->name)) == 0U) {
		IPCF_HAL_LOGERR("[%d][%d] %s info error, send failed.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_NOK;
	}

	if (!channel->ipcf_hal.init_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s not init but send.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_UNINIT;
	}

	if (!channel->ipcf_hal.vaild_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s not config but send.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_UNINIT;
	}

	ret = ipcfhal_sendv(channel->instance, channel->id, bufv, bufv_num);
	if (ret < 0) {
		if (ret == -EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else if (ret == -EAGAIN)
			ret = -IPCF_HAL_E_CHANNEL_INVALID;
		else if (ret == -EOVERFLOW)
			ret = -IPCF_HAL_E_BUFFER_OVERFLOW;
		else if (ret == -EBADE)
			ret = -IPCF_HAL_E_TIMEOUT;
		else
			ret = -IPCF_HAL_E_NOK;
	}

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t hb_ipcfhal_send(const uint8_t *data, uint32_t length,
			ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;
	struct ipcf_txinfo_t tx_info;

	memset(&tx_info, 0, sizeof(tx_info));
	if (channel == NULL || data == NULL) {
		IPCF_HAL_LOGERR("send fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
		(channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
		(strlen(channel->name)) == 0U) {
		IPCF_HAL_LOGERR("[%d][%d] %s info error, send failed.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_NOK;
	}

	if (!channel->ipcf_hal.init_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s not init but send.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_UNINIT;
	}

	if (!channel->ipcf_hal.vaild_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s not config but send.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_UNINIT;
	}

	if ((length == 0u) || ((uint32_t)length > channel->ipcf_hal.pkg_size_max)) {
		IPCF_HAL_LOGERR("[%d][%d] %s input param err, len %d\n",
					channel->instance, channel->id, channel->name, length);

		return -IPCF_HAL_E_PARAM_INVALID;
	}

	ret = ipcfhal_send(channel->instance, channel->id, data, (uint32_t)length);
	if (ret < 0) {
		if (ret == -EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else if (ret == -EAGAIN)
			ret = -IPCF_HAL_E_CHANNEL_INVALID;
		else if (ret == -EOVERFLOW)
			ret = -IPCF_HAL_E_BUFFER_OVERFLOW;
		else if (ret == -EBADE)
			ret = -IPCF_HAL_E_TIMEOUT;
		else
			ret = -IPCF_HAL_E_NOK;
	}

	return ret;
}

int32_t hb_ipcfhal_recv(uint8_t *data, uint32_t length, int32_t timeout,
			ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;
	struct ipcf_rxinfo_t rx_info;

	memset(&rx_info, 0, sizeof(rx_info));
	if (channel == NULL || data == NULL) {
		IPCF_HAL_LOGERR("recv fail, invalid param.\n");

		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) ||
		(channel->id < IPCFHAL_CHANNEL_CONFIG_MIN) ||
		(strlen(channel->name)) == 0U) {
		IPCF_HAL_LOGERR("[%d][%d] %s info error, recv failed.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_NOK;
	}

	if (!channel->ipcf_hal.vaild_state) {
		IPCF_HAL_LOGERR("[%d][%d] %s not config but recv.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_UNINIT;
	}

	if (length == 0u) {
		IPCF_HAL_LOGERR("[%d][%d] %s input param err, len %d\n",
					channel->instance, channel->id, channel->name, length);

		return -IPCF_HAL_E_PARAM_INVALID;
	}

	ret = ipcfhal_recv(channel->instance, channel->id, data, (uint32_t)length, timeout);
	if (ret < 0) {
		if (ret == -EINVAL)
			return -IPCF_HAL_E_PARAM_INVALID;
		else if (ret == -EAGAIN)
			return -IPCF_HAL_E_CHANNEL_INVALID;
		else if (ret == -EMSGSIZE)
			return -IPCF_HAL_E_BUFFER_OVERFLOW;
		else if (ret == -ETIMEDOUT || ret == -ERESTART)
			return -IPCF_HAL_E_TIMEOUT;
		else
			return -IPCF_HAL_E_NOK;
	} else if ((uint32_t)ret > channel->ipcf_hal.pkg_size_max) {
		IPCF_HAL_LOGWARN("Recv data too big, lenth[%d] > pkg_size_max[%u].\n",
			ret, channel->ipcf_hal.pkg_size_max);
	} else {
		//
	}

	return ret;
}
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
		(strlen(channel->name)) == 0U) {
		IPCF_HAL_LOGERR("[%d][%d] %s info error, deinit failed.\n",
				channel->instance, channel->id, channel->name);

		return -IPCF_HAL_E_NOK;
	}

	if (!channel->ipcf_hal.init_state) {
		IPCF_HAL_LOGINFO("[%d][%d] %s not init, no need to deinit.\n",
				channel->instance, channel->id, channel->name);

		return IPCF_HAL_E_OK;
	}

	/* channel deconfig */
	ret = ipcf_channel_deconfig(channel);
	if (ret) {
		IPCF_HAL_LOGWARN("[%d][%d] %s deconfig failed, ret %d\n",
				channel->instance, channel->id, channel->name, ret);
	} else {
		IPCF_HAL_LOGINFO("[%d][%d] %s deinit success.\n",
				channel->instance, channel->id, channel->name);
		channel->ipcf_hal.vaild_state = false;
		channel->ipcf_hal.init_state = false;
	}

	return ret;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t hb_ipcfhal_trans_err(int32_t err_code, char **err_str)
{
	char *plog = NULL;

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

	*err_str = (char *)plog;

	return IPCF_HAL_E_OK;
}

int32_t HorizonHal_IPCF_Init(struct IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_init(channel);
}

int32_t HorizonHal_IPCF_GetChannelbyJson(const char *name,
					struct IPCFHAL_Channel *channel,
					const char *json_file)
{
	return hb_ipcfhal_getchan_byjson(name, channel, json_file);
}

int32_t HorizonHal_IPCF_Config(struct IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_config(channel);
}

int32_t HorizonHal_IPCF_Send(const uint8_t *data, int16_t length,
				struct IPCFHAL_Channel *channel)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return hb_ipcfhal_send(data, length, channel);
}

int32_t HorizonHal_IPCF_Recv(uint8_t *data, int16_t length, int32_t timeout,
				struct IPCFHAL_Channel *channel)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return hb_ipcfhal_recv(data, length, timeout, channel);
}

int32_t HorizonHal_IPCF_Deinit(struct IPCFHAL_Channel *channel)
{
	return hb_ipcfhal_deinit(channel);
}

int32_t hb_ipcfhal_register_callback(uint8_t *user_data, user_cb_t user_cb,
					ipcfhal_chan_t *channel)
{
	int32_t ret = IPCF_HAL_E_OK;

	if (channel == NULL) {
		IPCF_HAL_LOGERR("channel is NULL, register_callback failed.\n");
		return -IPCF_HAL_E_NOK;
	}

	if ((channel->instance < 0) || (channel->id < 0)) {
		IPCF_HAL_LOGERR("[%d][%d] channel info error, register_callback failed.\n",
				channel->instance, channel->id);
		return -IPCF_HAL_E_NOK;
	}

	ret = ipcfhal_register_callback(channel->instance, channel->id, user_data, user_cb);
	if (ret < 0) {
		if (ret == -EINVAL)
			ret = -IPCF_HAL_E_PARAM_INVALID;
		else
			ret = -IPCF_HAL_E_NOK;
	}

	return ret;
}