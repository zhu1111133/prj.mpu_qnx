//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_deserial_lib.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#define pr_mod	"deserial_dev"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>

#include "hb_camera_error.h"

#include "camera_log.h"
#include "camera_env.h"
#include "camera_deserial_dev.h"

#include "cam_runtime.h"
#include "cam_module.h"
#include "cam_vpf.h"

#include "camera_i2c.h"
#include "hb_camsys_osal.h"

#define DERERIAL_STREAM_FLAG_ADDR   (0x108)
#define DERERIAL_STREAM_ON_FLAG     (BIT(5) | BIT(6))

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver open and perpare to work
 *
 * @param[in] des_if: deserial info struct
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
int32_t camera_deserial_dev_open(deserial_info_t *des_if)
{
	int32_t ret;
	char des_dev[DESERIAL_DEV_NAME_LEN];
	const char *dname;
	deserial_version_info_t ver = { 0 };

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (des_if->des_devfd > 0)
		return RET_OK;
	dname = des_if->deserial_name;
	(void)snprintf(des_dev, sizeof(des_dev), DESERIAL_DEV_PATH, des_if->index);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NODESERIAL, FALSE) != FALSE) {
		des_if->des_devfd = -2;
		cam_warn("open %s %s no driver as %d\n", des_dev, dname, des_if->des_devfd);
		return RET_OK;
	}

	ret = open((const char *)des_dev, O_RDWR);
	if (ret < 0) {
		cam_err("open %s %s error %d\n", des_dev, dname, ret);
		return -HBN_STATUS_CAM_INVALID_HWID;
	}
	des_if->des_devfd = ret;

	/* driver version check */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NOVERSION, FALSE) == FALSE) {
		/* driver version should >= lib driver version */
		ret = camera_deserial_dev_get_version(des_if, &ver);
		if ((ret < 0) || ((ver.major < DESERIAL_VER_MAJOR)
#if DESERIAL_VER_MINOR
			|| ((ver.major == DESERIAL_VER_MAJOR) && (ver.minor < DESERIAL_VER_MINOR))
#endif
			)) {
			if (ret == 0) {
				cam_err("check %s driver v%u.%u < v%u.%u error\n", des_dev,
						ver.major, ver.minor, DESERIAL_VER_MAJOR, DESERIAL_VER_MINOR);
				ret = -HBN_STATUS_CAM_INVALID_VERSION;
			} else {
				ret = -HBN_STATUS_CAM_GET_VERSION_ERROR;
			}
			close(des_if->des_devfd);
			des_if->des_devfd = -1;
			return ret;
		}
		cam_dbg("open %s v%u.%u %s as %d\n", des_dev,
			ver.major, ver.minor, dname, des_if->des_devfd);
	} else {
		cam_dbg("open %s %s as %d\n", des_dev, dname, des_if->des_devfd);
	}

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial driver is run in no driver mode?
 *
 * @param[in] des_if: deserial info struct
 *
 * @return 1:Yes, 0:No
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t camera_deserial_dev_nodrv(deserial_info_t *des_if)
{
	return ((des_if == NULL) || (des_if->des_devfd < -1)) ? 1 : 0;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver close and exit
 *
 * @param[in] des_if: deserial info struct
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
int32_t camera_deserial_dev_close(deserial_info_t *des_if)
{
	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (camera_deserial_dev_nodrv(des_if)) {
		cam_dbg("close " DESERIAL_DEV_PATH " %s no driver as %d\n",
			des_if->index, des_if->deserial_name, des_if->des_devfd);
		des_if->des_devfd = -1;
		return RET_OK;
	}
	if (des_if->des_devfd <= 0)
		return RET_OK;

	cam_dbg("close " DESERIAL_DEV_PATH " %s as %d\n",
		des_if->index, des_if->deserial_name, des_if->des_devfd);
	close(des_if->des_devfd);
	des_if->des_devfd = -1;

	return RET_OK;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief get deserial driver ioctl name by cmd
 *
 * @param[in] cmd: the ioctl cmd
 *
 * @return !NULL:the ioctl name string
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static const char *camera_deserial_dev_ioc_name(int32_t cmd)
{
	const char *deserial_ioc_names[] = DESERIAL_IOC_NAMES;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	int32_t nr = (_IOC_NR(cmd) < (uint32_t)ARRAY_SIZE(deserial_ioc_names)) ? _IOC_NR(cmd) : -1;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	const char *ioc_name = (nr < 0) ? "unknown" : deserial_ioc_names[_IOC_NR(cmd)];

	return ioc_name;
}

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief deserial driver ioctl operation
 *
 * @param[in] des_if: deserial info struct
 * @param[in] int32_t cmd: ioctl cmd
 * @param[in] void* arg: ioctl arg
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
static int32_t camera_deserial_dev_ioctl(deserial_info_t *des_if, int32_t cmd, void *arg, size_t size)
{
	int32_t ret;

	if (camera_deserial_dev_nodrv(des_if)) {
		cam_dbg("deserial%d %s ioctl %s no driver as ok\n",
			des_if->index, des_if->deserial_name, camera_deserial_dev_ioc_name(cmd));
		return RET_OK;
	}
	if (des_if->des_devfd <= 0) {
		cam_err("deserial%d %s ioctl %s not open error\n",
			des_if->index, des_if->deserial_name, camera_deserial_dev_ioc_name(cmd));
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	ret = osal_ioctl(des_if->des_devfd, cmd, arg, size);
	if (ret < 0) {
#if defined(__linux__)
		ret = errno;
		cam_dbg("deserial%d %s ioctl %s %p ret %d: %s\n",
			des_if->index, des_if->deserial_name, camera_deserial_dev_ioc_name(cmd),
			arg, -ret, strerror(ret));
		return -ret;
#elif defined(__QNX__)
		cam_dbg("deserial%d %s ioctl %s %p ret %d\n",
			des_if->index, des_if->deserial_name, camera_deserial_dev_ioc_name(cmd),
			arg, ret);
		return ret;
#endif
	}

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver hardware info init
 *
 * @param[in] des_if: deserial info struct
 * @param[in] fill: deserial info data callback func for fill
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t camera_deserial_dev_info_init(deserial_info_t *des_if, DESERIAL_INFO_DATA_FILL_FUNC fill)
{
	int32_t ret = RET_OK;
	const char *des_gpio_names[] = { VCON_GPIO_NAMES_DES };
	deserial_info_data_t data = { 0 };
	deserial_handle_st *hdes = NULL;
	sensor_info_t *sen_if;
	poc_info_t *poc_if;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t i, gpio_num, gpio;
	int32_t dindex;
	char *dname;
	const char *emode_name;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	dindex = (int32_t)des_if->index;
	dname = des_if->deserial_name;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	poc_if = (poc_info_t *)des_if->poc_info;

	cam_dbg("deserial%d %s i2c%d@0x%02x dev info init\n",
		dindex, dname, des_if->bus_num, des_if->deserial_addr);

	ret = camera_run_des_get(dindex, NULL, &hdes, NULL, NULL);
	if ((ret < 0) || (hdes == NULL)) {
		cam_err("deserial%d %s not in error\n", dindex, dname);
		return -HBN_STATUS_CAM_NOT_BINDED;
	}

	data.index = des_if->index;
	strncpy(data.deserial_name, dname, sizeof(data.deserial_name) - 1U);
	data.deserial_addr = des_if->deserial_addr;

	if (poc_if != NULL) {
		strncpy(data.poc_name, poc_if->poc_name, sizeof(data.poc_name) - 1U);
		data.poc_addr = poc_if->poc_addr;
		data.poc_map = poc_if->poc_map;
	}
	data.bus_num = des_if->bus_num;
	data.bus_type = des_if->bus_type;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	data.reg_width = CAM_MODULE_GET_FLAG_ALEN(DESERIAL_FLAGS(des_if));
	gpio_num = (DESERIAL_GPIO_NUM_MAX < (uint32_t)VGPIO_DES_NUM) ? (int32_t)DESERIAL_GPIO_NUM_MAX : (int32_t)VGPIO_DES_NUM;
	for (i = 0; i < gpio_num; i++) {
		gpio = 0;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = camera_vpf_vin_get_gpio(&hdes->vin_attr, des_if->gpio_enable,
					des_if->gpio_levels, (int32_t)VGPIO_DES_BASE + i, &gpio, NULL);
		if (ret < 0) {
			cam_err("deserial%d %s gpio %s get error %d\n",
				dindex, dname, des_gpio_names[i], ret);
			return ret;
		}
		data.gpios[i] = gpio;
	}
	data.gpio_enable = (uint32_t)des_if->gpio_enable;
	data.gpio_level = (uint32_t)des_if->gpio_levels;
	data.link_map = hdes->des_config.link_map;
	data.op_flags = (des_if->user_streaming == 0) ? 0x1U : 0x0U;
	for (i = 0; (uint32_t)i < DESERIAL_LINK_NUM_MAX; i++) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		sen_if = (sensor_info_t *)des_if->sensor_info[i];
		if (sen_if != NULL) {
			data.sensor_index[i] = (int32_t)sen_if->port;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
			//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
			emode_name = SENSOR_EMODE_NAME(sen_if);
			if (emode_name != NULL)
				snprintf(data.link_desp[i], DESERIAL_PORT_DESPLEN, "%s%c%s",
					sen_if->sensor_name, PDESP_F_SEN_EXTRA_MODE, emode_name);
			else
				strncpy(data.link_desp[i], sen_if->sensor_name, DESERIAL_PORT_DESPLEN);
		} else {
			data.sensor_index[i] = -1;
			if (des_if->port_desp[i] != NULL)
				strncpy(data.link_desp[i], des_if->port_desp[i], DESERIAL_PORT_DESPLEN);
		}
	}

	/* to fill by custom:
	 * chip_addr: the chip id reg addr
	 * chip_id: the chip id to read verify auto
	 * init/start/stop/deinit: operation reg list
	 */
	if (fill != NULL) {
		ret = fill(des_if, &data);
		if (ret < 0) {
			cam_err("deserial%d %s fill data_info error %d\n",
				dindex, des_if->deserial_name, ret);
			return ret;
		}
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_DATA_INIT, &data, sizeof(data));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", dindex, dname,
			camera_deserial_dev_ioc_name(DESERIAL_DATA_INIT), ret);
		return -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}

	des_if->data_info_inited = 1;

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver request to init the hardware
 *
 * @param[in] des_if: deserial info struct
 * @param[in] timeout: request wait timeout ms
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
int32_t camera_deserial_dev_init_req(deserial_info_t *des_if, int32_t timeout)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_INIT_REQ, &timeout, sizeof(timeout));
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s %d error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_INIT_REQ), timeout, ret);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver set result back after init operation
 *
 * @param[in] des_if: deserial info struct
 * @param[in] result: init result: 0-init done, <0-init failed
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
int32_t camera_deserial_dev_init_result(deserial_info_t *des_if, int32_t result)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_INIT_RESULT, &result, sizeof(result));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_INIT_RESULT), ret);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver requeset deinit and not need result
 *
 * @param[in] des_if: deserial info struct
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
int32_t camera_deserial_dev_deinit(deserial_info_t *des_if)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_DEINIT_REQ, NULL, 0);
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_DEINIT_REQ), ret);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver request start to hardware
 *
 * @param[in] des_if: deserial info struct
 * @param[in] timeout: request wait timeout ms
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
int32_t camera_deserial_dev_start_req(deserial_info_t *des_if, int32_t timeout)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_START_REQ, &timeout, sizeof(timeout));
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s %d error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_START_REQ), timeout, ret);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver set result back after start operation
 *
 * @param[in] des_if: deserial info struct
 * @param[in] result: start result: 0-init done, <0-init failed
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
int32_t camera_deserial_dev_start_result(deserial_info_t *des_if, int32_t result)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_START_RESULT, &result, sizeof(result));
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_START_RESULT), ret);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver request stop and not need result
 *
 * @param[in] des_if: deserial info struct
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t camera_deserial_dev_stop(deserial_info_t *des_if)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STOP_REQ, NULL, 0);
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STOP_REQ), ret);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial dev pre request operation
 *
 * @param[in] deserial_index: deerial info struct
 * @param[in] type: 0-init request, 1-start request
 * @param[in] timeout: the timeout ms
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
int32_t camera_deserial_dev_pre_req(int32_t deserial_index, int32_t type, int32_t timeout)
{
	int32_t ret;
	deserial_info_t *des_if;

	ret = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);
	if ((ret < 0) || (des_if == NULL))
		return RET_OK;
	if (type == 0)
		ret = camera_deserial_dev_init_req(des_if, timeout);
	else
		ret = camera_deserial_dev_start_req(des_if, timeout);

	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief deserial dev pre result operation
 *
 * @param[in] deserial_index: deserial info struct
 * @param[in] type: 0-init reseult, 1-start result
 * @param[in] result: 0-OK, <0-ERROR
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
int32_t camera_deserial_dev_pre_result(int32_t deserial_index, int32_t type, int32_t result)
{
	int32_t ret;
	deserial_info_t *des_if;

	ret = camera_run_des_get(deserial_index, NULL, NULL, &des_if, NULL);
	if ((ret < 0) || (des_if == NULL))
		return RET_OK;
	if (type == 0)
		ret = camera_deserial_dev_init_result(des_if, result);
	else
		ret = camera_deserial_dev_start_result(des_if, result);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver stream operation get (wait event return)
 *
 * @param[in] des_if: deserial info struct
 * @param[in] op_info: the deserial stream operation info struct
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t camera_deserial_dev_stream_get(deserial_info_t *des_if, deserial_op_info_t *op_info)
{
	int32_t ret;

	if ((des_if == NULL) || (op_info == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STREAM_GET, op_info, sizeof(*op_info));
	if (ret < 0) {
		if (ret == (-ESRCH))
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			cam_dbg("deserial%d %s %s cancel\n", des_if->index, des_if->deserial_name,
				camera_deserial_dev_ioc_name(DESERIAL_STREAM_GET));
		else if (ret == (-EAGAIN))
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			cam_dbg("deserial%d %s %s nop wake\n", des_if->index, des_if->deserial_name,
				camera_deserial_dev_ioc_name(DESERIAL_STREAM_GET));
		else
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
				camera_deserial_dev_ioc_name(DESERIAL_STREAM_GET), ret);
	}

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver stream operation put (set result back)
 *
 * @param[in] des_if: deserial info struct
 * @param[in] result: the result for get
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
int32_t camera_deserial_dev_stream_put(deserial_info_t *des_if, int32_t result)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STREAM_PUT, &result, sizeof(result));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STREAM_PUT), ret);

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver stream on operation
 *
 * @param[in] des_if: deserial info struct
 * @param[in] link: the deserial link to operation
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
int32_t camera_deserial_dev_stream_on(deserial_info_t *des_if, int32_t link)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STREAM_ON, &link, sizeof(link));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STREAM_ON), ret);
		ret = -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver stream off operation
 *
 * @param[in] des_if: deserial info struct
 * @param[in] link: the deserial link to operation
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
 //coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
int32_t camera_deserial_dev_stream_off(deserial_info_t *des_if, int32_t link)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STREAM_OFF, &link, sizeof(link));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STREAM_OFF), ret);
		ret = -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial driver version info get
 *
 * @param[in] des_if: deserial info struct
 * @param[out] ver: the version info to store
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
int32_t camera_deserial_dev_get_version(deserial_info_t *des_if, deserial_version_info_t *ver)
{
	int32_t ret;

	if ((des_if == NULL) || (ver == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_GET_VERSION, ver, sizeof(*ver));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_GET_VERSION), ret);
		ret = -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}

	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_deserial_dev_state_check(deserial_info_t *des_if, uint32_t check_id)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STATE_CHECK, &check_id, sizeof(check_id));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STATE_CHECK), ret);
		ret = -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_deserial_dev_state_confirm(deserial_info_t *des_if, uint32_t confirm_id)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STATE_CONFIRM, &confirm_id, sizeof(confirm_id));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STATE_CONFIRM), ret);
		ret = -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_deserial_dev_state_clear(deserial_info_t *des_if, uint32_t clear_id)
{
	int32_t ret;

	if (des_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = camera_deserial_dev_ioctl(des_if, DESERIAL_STATE_CLEAR, &clear_id, sizeof(clear_id));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_err("deserial%d %s %s error %d\n", des_if->index, des_if->deserial_name,
			camera_deserial_dev_ioc_name(DESERIAL_STATE_CLEAR), ret);
		ret = -HBN_STATUS_CAM_DESERIAL_DEV_ERROR;
	}
	return ret;
}

/**
 * @NO{S10E02C05I}
 * @ASIL{B}
 * @brief deserial get mcu init flag
 *
 * @param[in] des_if: deserial info struct
 *
 * @return 0: The mcu did not initialize the deserial, >0: The mcu has initialized the deserial
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
#ifdef RLC_SERDES_SUPPORT
int32_t des_check_registers_changed(uint8_t bus_num, uint8_t device_addr)
{
    const uint16_t reg_list[] = {
        0x58b8,
        0x5cb8,
        0x60b8,
        0x64b8
    };

    const int reg_count = sizeof(reg_list) / sizeof(reg_list[0]);
    int32_t first_readings[reg_count];
    int32_t second_readings[reg_count];
    int i;

    for (i = 0; i < reg_count; i++) {
        first_readings[i] = camera_i2c_read_reg16_data8(bus_num, device_addr, reg_list[i]);
        if (first_readings[i] < 0) {
            return 0;
        }
    }

    usleep(100 * 1000);

    for (i = 0; i < reg_count; i++) {
        second_readings[i] = camera_i2c_read_reg16_data8(bus_num, device_addr, reg_list[i]);
        if (second_readings[i] < 0) {
            return 0;
        }
    }

    for (i = 0; i < reg_count; i++) {
        if (first_readings[i] == second_readings[i]) {
			cam_err("notice:No data available for the link%d! \n",i);
            return 0;
        }
    }
    return 1;
}
#endif

int32_t camera_deserial_dev_get_mcu_init_flag(deserial_info_t *des_if)
{
	int32_t is_mcu_init = 0;
#ifdef RLC_SERDES_SUPPORT
	if (strncmp(des_if->deserial_name, "rlc", 3) == 0) {
		is_mcu_init = des_check_registers_changed(des_if->bus_num, des_if->deserial_addr);

        if (is_mcu_init == 1) {
            cam_info("RLC MCU initialized successfully\n");
        } else {
            cam_info("RLC MCU not initialized or inactive\n");
        }
	}
	else
	{
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	    is_mcu_init = camera_i2c_read_reg16_data8(des_if->bus_num, des_if->deserial_addr, DERERIAL_STREAM_FLAG_ADDR);
	    if (is_mcu_init < 0) {
		    is_mcu_init = 0;
	    } else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			is_mcu_init = (uint32_t)is_mcu_init & DERERIAL_STREAM_ON_FLAG;
	    }
#ifdef RLC_SERDES_SUPPORT
	}
#endif
	return is_mcu_init;
}
