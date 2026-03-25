//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_env.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#include <errno.h>
#define pr_mod	"camera_env"

#include "hb_camera_error.h"

#include "camera_env.h"

#ifdef CAM_CONFIG_ENV_EN
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "camera_log.h"

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get env string value
 *
 * @param[in] name: env name string
 * @param[in] dft: the default value if env not set
 *
 * @return !NULL:env value string, NULL:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
const char* camera_env_get(const char *name, const char *dft)
{
	const char *str;

	if (name == NULL)
		return NULL;

	str = getenv(name);
	if ((str == NULL) || (str[0] == '\0')) {
		return dft;
	}

	return str;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get env bool value
 *
 * @param[in] name: env name string
 * @param[in] dft: the default value if env not set
 *
 * @return TRUE:bool true, FALSE:bool false;
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
bool_t camera_env_get_bool(const char *name, int32_t dft)
{
	const char *str = camera_env_get(name, NULL);
	int32_t ret;

	if (str == NULL) {
		ret = dft;
	} else {
		if (strcasecmp(str, "true") == 0)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = TRUE;
		else if (strcasecmp(str, "false") == 0)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = FALSE;
		else {
			errno = 0;
			ret = (int32_t)strtol(str, NULL, 0);
			if (errno != 0) {
				cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
			}
		}
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return ((ret != FALSE) ? TRUE : FALSE);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get env long value
 *
 * @param[in] name: env name string
 * @param[in] dft: the default value if env not set
 *
 * @return get long value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
int32_t camera_env_get_long(const char *name, int32_t dft)
{
	const char *str = camera_env_get(name, NULL);
	int32_t ret;

	if (str == NULL) {
		ret = dft;
	} else {
		errno = 0;
		ret = (int32_t)strtol(str, NULL, 0);
		if (errno != 0) {
			//No action necessary
		}
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get env unsigned long value
 *
 * @param[in] name: env name string
 * @param[in] dft: the default value if env not set
 *
 * @return get unsinged long value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint32_t camera_env_get_ulong(const char *name, uint32_t dft)
{
	const char *str = camera_env_get(name, NULL);
	uint32_t ret;

	if (str == NULL) {
		ret = dft;
	} else {
		errno = 0;
		ret = (uint32_t)strtoul(str, NULL, 0);
		if (errno != 0) {
			cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
		}
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get env duoble value
 *
 * @param[in] name: env name string
 * @param[in] dft: the default value if env not set
 *
 * @return get double value
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
double camera_env_get_double(const char *name, double dft)
{
	const char *str = camera_env_get(name, NULL);
	double ret;

	if (str == NULL) {
		ret = dft;
	} else {
		errno = 0;
		ret = strtod(str, NULL);
		if (errno != 0) {
			cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
		}
	}

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set env as value string
 *
 * @param[in] name: env name string
 * @param[in] value: env value to set, NULL to unset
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
int32_t camera_env_set(const char *name, const char *value)
{
	if (name == NULL)
		return -1;

	// cam_dbg("env: %s = %s\n", name, value);

	if ((value == NULL) || (value[0] == '\0'))
		return unsetenv(name);
	else
		return setenv(name, value, 1);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set env as value bool
 *
 * @param[in] name: env name string
 * @param[in] value: env bool value to set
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_env_set_bool(const char *name, bool_t value)
{
	return camera_env_set(name, ((value == FALSE) ? "false" : "true"));
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set env as value long
 *
 * @param[in] name: env name string
 * @param[in] value: env long value to set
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_env_set_long(const char *name, int32_t value)
{
	char valstr[32];

	snprintf(valstr, sizeof(valstr), "%d", value);
	return camera_env_set(name, valstr);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set env as value unsigned long
 *
 * @param[in] name: env name string
 * @param[in] value: env unsigned long value to set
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_env_set_ulong(const char *name, uint32_t value)
{
	char valstr[32];

	snprintf(valstr, sizeof(valstr), "0x%x", value);
	return camera_env_set(name, valstr);
}


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief set env as value double
 *
 * @param[in] name: env name string
 * @param[in] value: env double value to set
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_env_set_double(const char *name, double value)
{
	char valstr[32];

	snprintf(valstr, sizeof(valstr), "%f", value);
	return camera_env_set(name, valstr);
}


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get env value and call func if set
 *
 * @param[in] name: env name string
 * @param[in] type: env type
 * @param[in] env_func: the func to be called
 * @param[in] data: the data used by func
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_env_call(const char *name, camera_env_type_t type, camera_env_func env_func, void *data)
{
	int32_t ret;
	camera_env_val_t val = {0};
	const char *str = camera_env_get(name, NULL);

	if (str == NULL)
		return RET_OK;
	if (env_func == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	errno = 0;
	switch (type) {
	case CAMERA_ENV_STRING:
		val.vstring = str;
		break;
	case CAMERA_ENV_BOOL:
		if (strcasecmp(str, "true") == 0)
			val.vbool = TRUE;
		else if (strcasecmp(str, "false") == 0)
			val.vbool = FALSE;
		else {
			errno = 0;
			//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
			val.vbool = ((strtol(str, NULL, 0) != (int64_t)FALSE) ? TRUE: FALSE);
			if (errno != 0) {
				cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
			}
		}
		break;
	case CAMERA_ENV_LONG:
		val.vlong = (int32_t)strtol(str, NULL, 0);
		if (errno != 0) {
			cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
		}
		break;
	case CAMERA_ENV_ULONG:
		val.vulong = (uint32_t)strtoul(str, NULL, 0);
		if (errno != 0) {
			cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
		}
		break;
	case CAMERA_ENV_DOUBLE:
		val.vdouble = strtod(str, NULL);
		if (errno != 0) {
			cam_info("name = %s, str = %s, errno = %d\n", name, str, errno);
		}
		break;
	case CAMERA_ENV_INVALID:
	default:
		cam_err("env %s invalid type %d error\n", name, type);
		return -1;
	}

	ret = env_func(name, &val, data);
	cam_info("%s = %s called(0x%p) %d\n", name, str, data, ret);

	return ret;
}
#endif

