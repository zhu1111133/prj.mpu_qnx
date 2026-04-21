//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_sensor_common.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#define pr_mod	"sensor_comm"

#include <stdio.h>
#include <string.h>

#include "hb_camera_error.h"

#include "camera_mod_sensor.h"
#include "camera_sensor_common.h"
#include "camera_log.h"

#include "cam_runtime.h"
#include "cam_data_info.h"

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor private json config field parse
 *
 * @param[in] sen_if: sensor info struct
 * @param[in] field_name: the config field name string
 * @param[in] datatype: the config datatype to parse
 * @param[out] data: the parsed date return
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HOBOT_MCU_CAMSYS
int32_t camera_sensor_param_parse(sensor_info_t *sen_if,
		char *field_name, int32_t datatype, void *data)
{
	return -HBN_STATUS_CAM_NOT_SUPPORT;
}

#else /* HOBOT_MCU_CAMSYS */
#include "camera_json.h"
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_sensor_param_parse(sensor_info_t *sen_if,
		char *field_name, int32_t datatype, void *data)
{
	int32_t ret;
	if (sen_if == NULL) {
		cam_err("sen_if is NULL\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	if (sen_if->sensor_param_root == NULL)
		return -HBN_STATUS_CAM_INVALID_PARAMETER;

	cam_dbg("sensor%d %s sensor_param_root valid parse %s\n",
		sen_if->port, sen_if->sensor_name, field_name);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	ret = camera_json_string_parse((const char *)sen_if->sensor_param_root,
				field_name, datatype, data);
	return ret;
}
#endif /* HOBOT_MCU_CAMSYS */

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor emode name string attr parse with flag char
 *
 * @param[in] str: the emode name string to parse
 * @param[in] flag: the flag char to parse
 *
 * @return 0:Success-parsed value, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_sensor_emode_string_parse(const char *str, const char flag)
{
	const char *s = NULL;
	int32_t v = 0, f = 0, ret = RET_OK;

	if (str == NULL) {
		cam_err("invalid args, str is NULL\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	 }
	s = str;
	while (*s) {
		if (v == 0) {
			if (*s == '_')
				v = 1;
		} else if (*s >= '0' && *s <= '9') {
			if (f)
				ret = (ret * 10) + (*s - '0');
		} else if (f) {
			break;
		} else if (*s == flag) {
			f = 1;
		} else {
			/* Do Nothing */
		}
		s++;
	}
	return (f != 0) ? ret : -FLAG_NOT_FIND;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor emode parse by sen_if
 *
 * @param[in] sen_if: the sensor info struct to parse
 * @param[in] flag: the flag char to parse
 *
 * @return 0:Success-parsed value, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t camera_sensor_emode_parse(sensor_info_t *sen_if, const char flag)
{
	int32_t ret = RET_OK;
	const char *sensor_emode_name;

	if ((sen_if == NULL) || (flag == (char)0)) {
		cam_err("invalid args\n");
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	sensor_emode_name = SENSOR_EMODE_NAME(sen_if);
	if (sensor_emode_name == NULL) {
		cam_warn("sensor %s extra_mode %d emode name is NULL\n",
			sen_if->sensor_name, sen_if->extra_mode);
		return -HBN_STATUS_CAM_NOT_CONFIG;
	}
	ret = camera_sensor_emode_string_parse(sensor_emode_name, flag);
	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor port mask get by sen_if
 *
 * @param[in] sen_if: the sensor info struct to parse
 *
 * @return 0:error, !0:bit mask of sensor port index
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t camera_sensor_port_mask(sensor_info_t *sen_if)
{
	return ((sen_if != NULL) ? BIT((uint32_t)sen_if->dev_port) : 0U);
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor info get by port(camera_index)
 *
 * @param[in] port: the sensor port(camera_index) to get
 *
 * @return !NULL:Success, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef HOBOT_MCU_CAMSYS
sensor_info_t *camera_sensor_info_by_port(int32_t port)
{
	sensor_info_t *sen_if = NULL;

	// TBD
	return sen_if;
}
#else
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
sensor_info_t *camera_sensor_info_by_port(int32_t port)
{
	sensor_info_t *sen_if = NULL;

	(void)camera_run_cam_get(port, NULL, NULL, &sen_if, NULL);

	return sen_if;
}
#endif
/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor emode parse datatype as hex format
 *
 * @param[in] sen_if: the sensor info struct to parse
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_sensor_emode_datatype_hex(int32_t type)
{
	int32_t ret;
	switch (type) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case EMODE_YUV422:
		ret = 0x1E;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case EMODE_RAW8:
		ret = 0x2A;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case EMODE_RAW10:
		ret = 0x2B;
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
	case EMODE_RAW12:
		ret = 0x2C;
		break;
	default:
		ret = -HBN_STATUS_CAM_NOT_SUPPORT;
		break;
	}

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor params get from camera module
 *
 * @param[in] sen_if: the sensor info struct to parse
 * @param[out] csp: camera sensor params struct to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t camera_sensor_param_get(sensor_info_t *sen_if, cam_parameter_t *csp)
{
	/* sen_if & emode to cam_parameter_t */
	int32_t fov = 0, bayer_pattern = 0;
	int32_t ret = RET_OK;
	const char *emode_name = NULL;
	const char *calb_name = NULL;
	const char *bayer_pattern_name[] = emode_bayer_names;
	uint8_t i = 0;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	emode_name = SENSOR_EMODE_NAME(sen_if);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	calb_name = SENSOR_EMODE_CALIB_LNAME(sen_if);
	if ((sen_if == NULL) || (emode_name == NULL) || calb_name == NULL) {
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	while ((i < LEN_VENDOR_STR) &&
			emode_name[i] != '\0' &&
			emode_name[i] != '_') {
		csp->sns_param.vendor[i] = emode_name[i];
		i++;
	}

	strncpy(csp->sns_param.sensor_name, sen_if->sensor_name,
			sizeof(csp->sns_param.sensor_name) - 1U);

	strncpy(csp->sns_param.calb_name, calb_name, sizeof(csp->sns_param.calb_name) - 1U);

	fov = camera_sensor_emode_string_parse(emode_name, EMODE_F_SEN_FOV);
	if (fov > 0) {
		(void)snprintf(csp->sns_param.fov, LEN_FOV_STR, "%d", (uint16_t)fov);
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		ret |= fov;
	}

	bayer_pattern = camera_sensor_emode_string_parse(emode_name, EMODE_F_SEN_BAYER);
	if ((bayer_pattern >= 0) && (bayer_pattern < (int32_t)EMODE_BAYER_MAX)) {
		strncpy(csp->sns_param.bayer_pattern, bayer_pattern_name[bayer_pattern],
				sizeof(csp->sns_param.bayer_pattern) - 1U);
	} else {
		/* default RGGB */
		strncpy(csp->sns_param.bayer_pattern, bayer_pattern_name[0],
				sizeof(csp->sns_param.bayer_pattern) - 1U);
	}

	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor config_index bit func call by mask
 *
 * @param[in] sen_if: the sensor info struct to used
 * @param[in] mask: the bit mask to enable call
 * @param[in] funcs: then func array to be called
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_sensor_config_do(sensor_info_t *sen_if, int32_t mask, sensor_config_func *funcs)
{
	int32_t i, ret = 0;
	int32_t config_mask = mask;
	const char *config_name[B_CONFIG_INDEX_MAX] = CONFIG_INDEX_BNAME;
	if ((sen_if == NULL) || (mask == 0) || (funcs == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	for (i = 0; i < (int32_t)B_CONFIG_INDEX_MAX; i++) {
		if (((((uint32_t)mask & BIT((uint32_t)i)) != 0U) && SENSOR_CONFIG_ISEN(sen_if, BIT((uint32_t)i)))) {
			if (funcs[i] != NULL) {
				ret = funcs[i](sen_if);
			} else {
				cam_err("config_index[%d]: %s not support\n", i, config_name[i]);
				ret = -1;
			}
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		config_mask = ((uint32_t)config_mask & (~BIT((uint32_t)i)));
		if ((ret < 0) || (config_mask == 0))
			break;
	}
	return ret;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor lut table value byte swap
 *
 * @param[in] x: the value pointer to operation
 * @param[in] n: the whole byte number of value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void camera_sensor_lut_byte_swap(uint32_t *x, uint32_t n)
{
	switch (n) {
	case 2:
	*x = ((((*x) & 0xff00U) >> 8U) | (((*x) & 0xffU) << 8U));
	break;
	case 3:
	*x = (((*x) & 0x0000ff00U) + (((*x) & 0xff0000U) >> 16U) + (((*x) & 0xffU) << 16U));
	break;
	case 4:
	*x = ((((((*x) & 0xff000000U) >> 8U) + (((*x) & 0xff0000U) << 8U)) >> 16U) |
		(((((*x) & 0xff00U) >> 8U) + (((*x) & 0xffU) << 8U)) << 16U));
	break;
	default:
	cam_warn("byte number:%d not support\n", n);
	break;
	}
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor tuning common data fill by sensor_info_t struct
 *
 * @param[in] sen_if: the sensor info struct to used
 * @param[out] tuning_data: the tuning data to fill store
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_0
void camera_sensor_tuning_common_data_fill(sensor_info_t *sen_if, sensor_tuning_data_t *tuning_data)
{
	if ((sen_if == NULL) || (tuning_data == NULL))
		return;

	tuning_data->bus_num = sen_if->bus_num;
	tuning_data->bus_type = sen_if->bus_type;
	tuning_data->port = sen_if->port;
	tuning_data->reg_width = sen_if->reg_width;
	tuning_data->mode = sen_if->sensor_mode;
	tuning_data->sensor_addr = sen_if->sensor_addr;
	if (tuning_data->sensor_data.fps == 0u)
		tuning_data->sensor_data.fps = sen_if->fps;
	if (tuning_data->sensor_data.active_width == 0u)
		tuning_data->sensor_data.active_width = sen_if->width;
	if (tuning_data->sensor_data.active_height == 0u)
		tuning_data->sensor_data.active_height = sen_if->height;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_0
	strncpy(tuning_data->sensor_name, sen_if->sensor_name,
		sizeof(tuning_data->sensor_name) - 1);
	return;
}

