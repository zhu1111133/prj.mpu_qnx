//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_sensor_dev.c
 *
 * @NO{S10E02C04}
 * @ASIL{B}
 */

#define pr_mod	"sensor_dev"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>

#include "hb_camera_data_info.h"
#include "hb_camera_error.h"

#include "cam_sensor_lib.h"

#include "camera_log.h"
#include "camera_env.h"
#include "camera_sensor_dev.h"
#include "camera_i2c.h"
#include "hb_camsys_osal.h"

#define DERERIAL_STREAM_FLAG_ADDR   (0x108)
#define DERERIAL_STREAM_ON_FLAG     (BIT(5) | BIT(6))
/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver open and prepare to work
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_open(sensor_info_t *sen_if)
{
	int32_t ret;
	const char *sname;
	char sen_dev[SENSOR_DEV_NAME_LEN];
	sensor_version_info_t ver = { 0 };

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (sen_if->sen_devfd > 0)
		return RET_OK;
	sname = sen_if->sensor_name;

	(void)snprintf(sen_dev, sizeof(sen_dev), SENSOR_DEV_PATH, sen_if->port);

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NOSENSOR, FALSE) != FALSE) {
		sen_if->sen_devfd = -2;
		cam_warn("open %s %s no driver as %d\n", sen_dev, sname, sen_if->sen_devfd);
		return RET_OK;
	}

	ret = open((const char *)sen_dev, O_RDWR);
	if (ret < 0) {
		cam_err("open %s %s error %d\n", sen_dev, sname, ret);
		return -HBN_STATUS_CAM_INVALID_CTXID;
	}
	sen_if->sen_devfd = ret;

	/* driver version check */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NOVERSION, FALSE) == FALSE) {
		/* driver version should >= lib driver version */
		ret = camera_sensor_dev_get_version(sen_if, &ver);
		if ((ret < 0) || ((ver.major < SENSOR_VER_MAJOR)
#if SENSOR_VER_MINOR
			|| ((ver.major == SENSOR_VER_MAJOR) && (ver.minor < SENSOR_VER_MINOR))
#endif
			)) {
			if (ret == 0) {
				cam_err("check %s driver v%u.%u < v%u.%u error\n", sen_dev,
					ver.major, ver.minor, SENSOR_VER_MAJOR, SENSOR_VER_MINOR);
				ret = -HBN_STATUS_CAM_INVALID_VERSION;
			} else {
				ret = -HBN_STATUS_CAM_GET_VERSION_ERROR;
			}
			close(sen_if->sen_devfd);
			sen_if->sen_devfd = -1;
			return ret;
		}
		cam_dbg("open %s v%u.%u %s as %d\n", sen_dev,
			ver.major, ver.minor, sname, sen_if->sen_devfd);
	} else {
		cam_dbg("open %s %s as %d\n", sen_dev, sname, sen_if->sen_devfd);
	}
	return RET_OK;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver is run in no driver mode?
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_nodrv(sensor_info_t *sen_if)
{
	return ((sen_if == NULL) || (sen_if->sen_devfd < -1)) ? 1 : 0;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver close and exit
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_close(sensor_info_t *sen_if)
{
	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (camera_sensor_dev_nodrv(sen_if)) {
		cam_dbg("close " SENSOR_DEV_PATH " %s no driver as %d\n",
			sen_if->port, sen_if->sensor_name, sen_if->sen_devfd);
		sen_if->sen_devfd = -1;
		return RET_OK;
	}
	if (sen_if->sen_devfd <= 0)
		return RET_OK;

	cam_dbg("close " SENSOR_DEV_PATH " %s as %d\n",
		sen_if->port, sen_if->sensor_name, sen_if->sen_devfd);
	close(sen_if->sen_devfd);
	sen_if->sen_devfd = -1;

	return RET_OK;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief get sensor driver ioctl name by cmd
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
static const char *camera_sensor_dev_ioc_name(int32_t cmd)
{
	const char *sensor_ioc_names[] = SENSOR_IOC_NAMES;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	int32_t nr = (_IOC_NR(cmd) < (uint32_t)ARRAY_SIZE(sensor_ioc_names)) ? _IOC_NR(cmd) : -1;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	const char *ioc_name = (nr < 0) ? "unknown" : sensor_ioc_names[_IOC_NR(cmd)];

	return ioc_name;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor driver ioctl operation
 *
 * @param[in] sen_if: sensor info struct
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
static int32_t camera_sensor_dev_ioctl(sensor_info_t *sen_if, int32_t cmd, void *arg, size_t size)
{
	int32_t ret;

	if (camera_sensor_dev_nodrv(sen_if)) {
		cam_dbg("sensor%d %s ioctl %s no driver as ok\n",
			sen_if->port, sen_if->sensor_name, camera_sensor_dev_ioc_name(cmd));
		return RET_OK;
	}
	if (sen_if->sen_devfd <= 0) {
		cam_err("sensor%d %s ioctl %s not open error\n",
			sen_if->port, sen_if->sensor_name, camera_sensor_dev_ioc_name(cmd));
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	ret = osal_ioctl(sen_if->sen_devfd, cmd, arg, size);
	if (ret < 0) {
#if defined(__linux__)
		ret = errno;
		cam_dbg("sensor%d %s ioctl %s %p ret %d: %s\n",
			sen_if->port, sen_if->sensor_name,
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			camera_sensor_dev_ioc_name(cmd), arg, -ret, strerror(ret));
		return -ret;
#elif defined(__QNX__)
		cam_dbg("sensor%d %s ioctl %s %p ret %d\n",
			sen_if->port, sen_if->sensor_name,
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			camera_sensor_dev_ioc_name(cmd), arg, ret);
		return ret;
#endif
	}

	return RET_OK;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro tuning data struct updata to driver
 *
 * @param[in] sen_if: sensor_info struct
 * @param[out] pdata: tuning data struct to update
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
int32_t camera_sensor_dev_tuning_init(sensor_info_t *sen_if, sensor_tuning_data_t *pdata)
{
	int32_t ret;

	if ((sen_if == NULL) || (pdata == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_TUNING_PARAM, pdata, sizeof(*pdata));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_TUNING_PARAM), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	sen_if->tuning_inited = 1u;

	return ret;
}


/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro tuning data struct fill with self-defined function
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] snsf: sensor base info fill function
 * @param[in] awbf: sensor awb info fill function
 * @param[in] aef: sensor ae info fill function
 * @param[in] ctlf: sensor ctrl info fill function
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t camera_sensor_dev_tuning_fill_init(sensor_info_t *sen_if, sensor_data_fill snsf, sensor_awb_fill awbf, sensor_ae_fill aef, sensor_ctrl_fill ctlf)
{
	int32_t ret = 0;
	sensor_tuning_data_t pdata = { 0 };

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if ((ret == 0) && (snsf != NULL))
		ret = snsf(sen_if, &pdata.sensor_data);
	if ((ret == 0) && (awbf != NULL))
		ret = awbf(sen_if, &pdata.sensor_awb);
	if ((ret == 0) && (aef != NULL))
		ret = aef(sen_if, NULL /*&pdata->sensor_ae*/);
	if ((ret == 0) && (aef != NULL)) {
		switch (sen_if->sensor_mode) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		case NORMAL_M:
			ret = aef(sen_if, &pdata.normal);
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		case DOL2_M:
			ret = aef(sen_if, &pdata.dol2);
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		case DOL3_M:
			ret = aef(sen_if, &pdata.dol3);
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		case PWL_M:
			ret = aef(sen_if, &pdata.pwl);
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
		case DOL4_M:
		default:
			cam_err("sensor%d %s tuning fill sensor_mode %d not support\n",
				sen_if->port, sen_if->sensor_name, sen_if->sensor_mode);
			return -HBN_STATUS_CAM_NOT_SUPPORT;
		}
	}

	if (ret < 0) {
		cam_err("sensor%d %s tuning fill sensor_mode %d error\n",
			sen_if->port, sen_if->sensor_name, sen_if->sensor_mode);
		ret = -HBN_STATUS_CAM_SENSOR_OP_ERROR;
		return ret;
	}
	ret = camera_sensor_dev_tuning_init(sen_if, &pdata);
	if (ret < 0) {
		cam_err("sensor%d %s tuning fill sensor_mode %d init error\n",
			sen_if->port, sen_if->sensor_name, sen_if->sensor_mode);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver set ae share
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] ae_share_flag: ae share flage to set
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
int32_t camera_sensor_dev_ae_share(sensor_info_t *sen_if, uint32_t ae_share_flag)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_AE_SHARE, &ae_share_flag, sizeof(ae_share_flag));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s 0x%x error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_AE_SHARE), ae_share_flag, ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver set input param
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] ae_share_flag: ae share flage to set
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
int32_t camera_sensor_dev_input_param(sensor_info_t *sen_if, sensor_input_param_t *input_param)
{
	int32_t ret;

	if ((sen_if == NULL) || (input_param == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_INPUT_PARAM, input_param, sizeof(*input_param));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s %d error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_INPUT_PARAM), input_param->ts_compensate, ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver set intrinsic param
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] sp: the user sensor parm struct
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
int32_t camera_sensor_dev_set_intrinsic_param(sensor_info_t *sen_if,  cam_usr_info_t *sp)
{
	int32_t ret;

	if ((sen_if == NULL) || (sp == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_SET_INTRINSIC_PARAM, sp, sizeof(*sp));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_SET_INTRINSIC_PARAM), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver get intrinsic param
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] sp: the user sensor parm struct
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
int32_t camera_sensor_dev_get_intrinsic_param(sensor_info_t *sen_if,  cam_usr_info_t *sp)
{
	int32_t ret;

	if ((sen_if == NULL) || (sp == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_GET_INTRINSIC_PARAM, sp, sizeof(*sp));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, (sen_if->sensor_name == NULL) ? "NULL" : sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_GET_INTRINSIC_PARAM), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver request to do hardware init operation
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_init_req(sensor_info_t *sen_if)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_INIT_REQ, NULL, 0);
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_INIT_REQ), ret);

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver set result of init operation to driver
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] result: 0-init done, <0-init failed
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
int32_t camera_sensor_dev_init_result(sensor_info_t *sen_if, int32_t result)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_INIT_RESULT, &result, sizeof(result));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_INIT_RESULT), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver request to do hardware deinit operation and not need result
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_deinit(sensor_info_t *sen_if)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_DEINIT_REQ, NULL, 0);
	if (ret == -HBN_STATUS_CAM_NOT_PERM)
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_DEINIT_REQ), ret);
	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver stream start operation to call
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_start(sensor_info_t *sen_if)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_START, NULL, 0);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_START), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver stream stop operation to call
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_dev_stop(sensor_info_t *sen_if)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_STOP, NULL, 0);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_STOP), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}
	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver get event call
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] event: event info struct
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
int32_t camera_sensor_dev_event_get(sensor_info_t *sen_if, sensor_event_info_t *event)
{
	int32_t ret;

	if ((sen_if == NULL) || (event == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_EVENT_GET, event, sizeof(*event));
	if (ret < 0) {
		if (ret == (-ESRCH))
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			cam_dbg("sensor%d %s %s cancel\n", sen_if->port, sen_if->sensor_name,
				camera_sensor_dev_ioc_name(SENSOR_EVENT_GET));
		else if (ret == (-EAGAIN))
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			cam_dbg("sensor%d %s %s nop wake\n", sen_if->port, sen_if->sensor_name,
				camera_sensor_dev_ioc_name(SENSOR_EVENT_GET));
		else
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
				camera_sensor_dev_ioc_name(SENSOR_EVENT_GET), ret);
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver set event result call
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] result: event result to set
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
int32_t camera_sensor_dev_event_put(sensor_info_t *sen_if, int32_t result)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_EVENT_PUT, &result, sizeof(result));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s %d error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_EVENT_PUT), result, ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}
	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensro driver update ae info
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] ae_info: ae info struct to update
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
int32_t camera_sensor_dev_update_ae_info(sensor_info_t *sen_if, camera_ae_info_t *ae_info)
{
	int32_t ret;

	if ((sen_if == NULL) || (ae_info == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_UPDATE_AE_INFO, ae_info, sizeof(*ae_info));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_UPDATE_AE_INFO), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver version info get
 *
 * @param[in] sen_if: sensor info struct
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
int32_t camera_sensor_dev_get_version(sensor_info_t *sen_if, sensor_version_info_t *ver)
{
	int32_t ret;

	if ((sen_if == NULL) || (ver == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_GET_VERSION, ver, sizeof(*ver));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_GET_VERSION), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver wait frame end done
 *
 * @param[in] sen_if: sensor info struct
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
int32_t camera_sensor_dev_wait_fe(sensor_info_t *sen_if)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_WAIT_FE, NULL, 0);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_WAIT_FE), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor driver set pre start
 *
 * @param[in] sen_if: sensor info struct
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
int32_t camera_sensor_dev_pre_start(sensor_info_t *sen_if)
{
	int32_t ret;

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_dev_ioctl(sen_if, SENSOR_PRE_START, NULL, 0);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_dev_ioc_name(SENSOR_PRE_START), ret);
		ret = -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	return ret;
}
/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor ctrl driver open to prepare to work for userspace control
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_cdev_open(sensor_info_t *sen_if)
{
	int32_t ret;
	int32_t sindex;
	const char *sname;
	const char *cdev_path = SENSOR_CDEV_PATH;
	sensor_version_info_t ver = { 0 };

	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (sen_if->sen_cdevfd > 0)
		return RET_OK;
	sindex = (int32_t)sen_if->port;
	sname = sen_if->sensor_name;

	ret = open(cdev_path, O_RDWR);
	if (ret < 0) {
		cam_err("open %s for sensor%d %s error %d\n",
			cdev_path, sindex, sname, ret);
		return -HBN_STATUS_CAM_INVALID_CTXID;
	}
	sen_if->sen_cdevfd = ret;

	/* driver version check */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NOVERSION, FALSE) == FALSE) {
		ret = camera_sensor_cdev_get_version(sen_if, &ver);
		if ((ret < 0) || ((ver.major < SENSOR_CTRL_VER_MAJOR)
#if SENSOR_CTRL_VER_MINOR
			|| ((ver.major == SENSOR_CTRL_VER_MAJOR) && (ver.minor < SENSOR_CTRL_VER_MINOR))
#endif
			)) {
			if (ret == 0) {
				cam_err("check %s driver v%u.%u < v%u.%u error\n", cdev_path,
					ver.major, ver.minor, SENSOR_CTRL_VER_MAJOR, SENSOR_CTRL_VER_MINOR);
				ret = -HBN_STATUS_CAM_INVALID_VERSION;
			} else {
				ret = -HBN_STATUS_CAM_GET_VERSION_ERROR;
			}
			close(sen_if->sen_cdevfd);
			sen_if->sen_cdevfd = -1;
			return ret;
		}
		cam_dbg("open %s v%u.%u for sensor%d %s as %d\n",
			cdev_path, ver.major, ver.minor, sindex, sname, sen_if->sen_cdevfd);
	} else {
		cam_dbg("open %s for sensor%d %s as %d\n",
			cdev_path, sindex, sname, sen_if->sen_cdevfd);
	}
	return RET_OK;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor ctrl driver close to exit
 *
 * @param[in] sen_if: sensor_info struct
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
int32_t camera_sensor_cdev_close(sensor_info_t *sen_if)
{
	if (sen_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (sen_if->sen_cdevfd <= 0)
		return RET_OK;

	cam_dbg("close " SENSOR_CDEV_PATH " for sensor%d %s as %d\n",
		sen_if->port, sen_if->sensor_name, sen_if->sen_cdevfd);
	close(sen_if->sen_cdevfd);
	sen_if->sen_cdevfd = -1;

	return RET_OK;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief get sensor ctrl driver ioctl name by cmd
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
static const char *camera_sensor_cdev_ioc_name(int32_t cmd)
{
	const char *sensor_ctrl_ioc_names[] = SENSOR_CTRL_IOC_NAMES;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	int32_t nr = _IOC_NR(cmd) - CAMERA_CTRL_IOC_BASE;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	nr = (nr < ARRAY_SIZE(sensor_ctrl_ioc_names)) ? nr : -1;
	const char *ioc_name = (nr < 0) ? "unknown" : sensor_ctrl_ioc_names[nr];

	return ioc_name;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor ctrl driver ioctl operation
 *
 * @param[in] sen_if: sensor info struct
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
static int32_t camera_sensor_cdev_ioctl(sensor_info_t *sen_if, int32_t cmd, void *arg, size_t size)
{
	int32_t ret;

	if (sen_if->sen_cdevfd <= 0) {
		cam_err("sensor%d %s ctrl ioctl %s not open error\n",
			sen_if->port, sen_if->sensor_name, camera_sensor_cdev_ioc_name(cmd));
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	ret = osal_ioctl(sen_if->sen_cdevfd, cmd, arg, size);
	if (ret < 0) {
#if defined(__linux__)
		ret = errno;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		cam_dbg("sensor%d %s ctrl ioctl %s %p ret %d: %s\n",
			sen_if->port, sen_if->sensor_name,
			camera_sensor_cdev_ioc_name(cmd), arg, -ret, strerror(ret));
		return -ret;
#elif defined(__QNX__)
		cam_dbg("sensor%d %s ctrl ioctl %s %p ret %d\n",
			sen_if->port, sen_if->sensor_name,
			camera_sensor_cdev_ioc_name(cmd), arg, ret);
		return ret;
#endif
	}
	return RET_OK;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor ctrl wait control info update
 *
 * @param[in] sen_if: sensor_info struct
 * @param[out] info: control info struct to store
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
int32_t camera_sensor_cdev_info_sync(sensor_info_t *sen_if, sensor_ctrl_info_t *info)
{
	int32_t ret;

	if ((sen_if == NULL) || (info == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	ret = camera_sensor_cdev_ioctl(sen_if, SENSOR_CTRL_INFO_SYNC, info, sizeof(*info));

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor ctrl set control result
 *
 * @param[in] sen_if: sensor_info struct
 * @param[in] res: control result struct to set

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
extern int32_t camera_sensor_cdev_result(sensor_info_t *sen_if, sensor_ctrl_result_t *res)
{
	int32_t ret;

	if ((sen_if == NULL) || (res == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_cdev_ioctl(sen_if, SENSOR_CTRL_RESULT, res, sizeof(*res));

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor ctrl driver version info get
 *
 * @param[in] sen_if: sensor info struct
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
int32_t camera_sensor_cdev_get_version(sensor_info_t *sen_if, sensor_version_info_t *ver)
{
	int32_t ret;

	if ((sen_if == NULL) || (ver == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_cdev_ioctl(sen_if, SENSOR_CTRL_GET_VERSION, ver, sizeof(*ver));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s ctrl %s error %d\n", sen_if->port, sen_if->sensor_name,
			camera_sensor_cdev_ioc_name(SENSOR_CTRL_GET_VERSION), ret);

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor calib(iq) dev open driver
 *
 * @param[in] cal_if: calib_info struct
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
int32_t camera_sensor_idev_open(calib_info_t *cal_if)
{
	int32_t ret;
	int32_t sindex;
	const char *sname;
	const char *idev_path = SENSOR_IDEV_PATH;
	sensor_version_info_t ver = { 0 };

	if (cal_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (cal_if->cal_idevfd > 0)
		return RET_OK;
	sindex = cal_if->port;
	sname = cal_if->sensor_name;

	ret = open(idev_path, O_RDWR);
	if (ret < 0) {
		cam_err("open %s for sensor%d %s error %d\n",
			idev_path, sindex, sname, ret);
		return -HBN_STATUS_CAM_INVALID_CTXID;
	}
	cal_if->cal_idevfd = ret;

	/* driver version check */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	if (camera_env_get_bool(CAMENV_DRIVER_NOVERSION, FALSE) == FALSE) {
		ret = camera_sensor_idev_get_version(cal_if, &ver);
		if ((ret < 0) || ((ver.major < SENSOR_IQ_VER_MAJOR)
#if SENSOR_IQ_VER_MINOR
			|| ((ver.major == SENSOR_IQ_VER_MAJOR) && (ver.minor < SENSOR_IQ_VER_MINOR))
#endif
			)) {
			if (ret == 0) {
				cam_err("check %s driver v%u.%u < v%u.%u error\n", idev_path,
					ver.major, ver.minor, SENSOR_IQ_VER_MAJOR, SENSOR_IQ_VER_MINOR);
				ret = -HBN_STATUS_CAM_INVALID_VERSION;
			} else {
				ret = -HBN_STATUS_CAM_GET_VERSION_ERROR;
			}
			close(cal_if->cal_idevfd);
			cal_if->cal_idevfd = -1;
			return ret;
		}
		cam_dbg("open %s v%u.%u for sensor%d %s as %d\n",
			idev_path, ver.major, ver.minor, sindex, sname, cal_if->cal_idevfd);
	} else {
		cam_dbg("open %s for sensor%d %s as %d\n",
			idev_path, sindex, sname, cal_if->cal_idevfd);
	}

	return RET_OK;

}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor calib(iq) dev close driver
 *
 * @param[in] cal_if: calib_info struct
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
int32_t camera_sensor_idev_close(calib_info_t *cal_if)
{
	if (cal_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	if (cal_if->cal_idevfd <= 0)
		return RET_OK;

	cam_dbg("close " SENSOR_IDEV_PATH " for sensor%d %s as %d\n",
		cal_if->port, cal_if->sensor_name, cal_if->cal_idevfd);
	close(cal_if->cal_idevfd);
	cal_if->cal_idevfd = -1;

	return RET_OK;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief get sensor iq driver ioctl name by cmd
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
static const char *camera_sensor_idev_ioc_name(int32_t cmd)
{
	const char *sensor_iq_ioc_names[] = SENSOR_IQ_IOC_NAMES;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	int32_t nr = (_IOC_NR(cmd) < (uint32_t)ARRAY_SIZE(sensor_iq_ioc_names)) ? _IOC_NR(cmd) : -1;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
	const char *ioc_name = (nr < 0) ? "unknown" : sensor_iq_ioc_names[_IOC_NR(cmd)];

	return ioc_name;
}

/**
 * @NO{S10E02C04}
 * @ASIL{B}
 * @brief sensor iq driver ioctl operation
 *
 * @param[in] cal_if: calib_info struct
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
static int32_t camera_sensor_idev_ioctl(calib_info_t *cal_if, int32_t cmd, void *arg, size_t size)
{
	int32_t ret;

	if (cal_if->cal_idevfd <= 0) {
		cam_err("sensor%d %s iq ioctl %s not open error\n",
			cal_if->port, cal_if->sensor_name, camera_sensor_idev_ioc_name(cmd));
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	//coverity[misra_c_2012_rule_22_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
	ret = osal_ioctl(cal_if->cal_idevfd, cmd, arg, size);
	if (ret < 0) {
#if defined(__linux__)
		ret = errno;
		cam_dbg("sensor%d %s iq ioctl %s %p ret %d: %s\n",
			cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(cmd), arg, -ret, strerror(ret));
		return -ret;
#elif defined(__QNX__)
		cam_dbg("sensor%d %s iq ioctl %s %p ret %d\n",
			cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(cmd), arg, ret);
		return ret;
#endif
	}

	return RET_OK;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor calib(irq) gget total size and check if valid
 *
 * @param[in] cal_if: calib_info struct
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
int32_t camera_sensor_idev_totalsize(calib_info_t *cal_if)
{
	int32_t ret = 0;
	uint32_t i = 0u;
	uint32_t total_size = 0u;

	if (cal_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_idev_ioctl(cal_if, AC_CALIB_TOTAL_SIZE, &total_size, sizeof(total_size));
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s iq %s error %d\n", cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(AC_CALIB_TOTAL_SIZE), ret);
		return -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}
	if (total_size > LIBISP_CALIBRATION_TOTAL_SIZE) {
		cam_err("sensor%d %s iq total size %d > %d error\n",
			cal_if->port, cal_if->sensor_name,
			total_size, LIBISP_CALIBRATION_TOTAL_SIZE);
		return -HBN_STATUS_CAM_SENSOR_DEV_ERROR;
	}

	for (i = 0; i < (uint32_t)CALIBRATION_MULTI_NUM; i++) {
		cal_if->calib_total_size[i] = total_size;
	}
	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor calib(irq) init by calib data update to driver
 *
 * @param[in] cal_if: calib_info struct
 * @param[in] pcalib: camera calib struct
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
int32_t camera_sensor_idev_init(calib_info_t *cal_if, camera_calib_t *pcalib)
{
	int32_t ret;

	if ((cal_if == NULL) || (pcalib == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_idev_ioctl(cal_if, AC_CALIB_INIT, pcalib, sizeof(*pcalib));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s iq %s error %d\n", cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(AC_CALIB_INIT), ret);

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor calib(irq) deinit by empty calib data update to driver
 *
 * @param[in] cal_if: calib_info struct
 * @param[in] pcalib: empty camera calib struct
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
int32_t camera_sensor_idev_deinit(calib_info_t *cal_if, camera_calib_t *pcalib)
{
	int32_t ret;

	if ((cal_if == NULL) || (pcalib == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_idev_ioctl(cal_if, AC_CALIB_RELEASE, pcalib, sizeof(*pcalib));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s iq %s error %d\n", cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(AC_CALIB_RELEASE), ret);

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor iq driver version info get
 *
 * @param[in] cal_if: calib_info struct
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
int32_t camera_sensor_idev_get_version(calib_info_t *cal_if, sensor_version_info_t *ver)
{
	int32_t ret;

	if ((cal_if == NULL) || (ver == NULL))
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_idev_ioctl(cal_if, AC_CALIB_GET_VERSION, ver, sizeof(*ver));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s iq %s error %d\n", cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(AC_CALIB_GET_VERSION), ret);

	return ret;
}

/**
 * @NO{S10E02C04I}
 * @ASIL{B}
 * @brief sensor get mcu init flag
 *
 * @param[in] sen_if: sensor_info struct
 *
 * @return 0: The mcu did not initialize the sensor, >0: The mcu has initialized the sensor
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
int32_t sensor_check_registers_changed(uint8_t bus_num, uint8_t device_addr)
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
            return 0;
        }
    }
    return 1;
}
#endif

int32_t camera_sensor_dev_get_mcu_init_flag(sensor_info_t *sen_if)
{
	int32_t is_mcu_init = 0;
	deserial_info_t *des_if;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04s
	des_if = (deserial_info_t *)sen_if->deserial_info;

#ifdef RLC_SERDES_SUPPORT
	if (strncmp(des_if->deserial_name, "rlc", 3) == 0) {
        is_mcu_init = sensor_check_registers_changed(des_if->bus_num, des_if->deserial_addr);
         if (is_mcu_init == 1) {
           cam_info("RLC MCU initialized successfully (registers changing)\n");
         } else {
           cam_info("RLC MCU not initialized or inactive (registers static)\n");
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

#ifdef __QNX__
int32_t camera_sensor_idev_get_share_handle(calib_info_t *cal_if, calib_buf_t *arg)
{
	int32_t ret = RET_OK;
	if (cal_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_idev_ioctl(cal_if, AC_CALIB_GET_MAP_SHARE, arg, sizeof(*arg));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s iq %s error %d\n", cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(AC_CALIB_GET_MAP_SHARE), ret);
	return ret;
}

int32_t camera_sensor_idev_put_share_handle(calib_info_t *cal_if, calib_buf_t *arg)
{
	int32_t ret = RET_OK;
	if (cal_if == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = camera_sensor_idev_ioctl(cal_if, AC_CALIB_PUT_MAP_SHARE, arg, sizeof(*arg));
	if (ret < 0)
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		cam_err("sensor%d %s iq %s error %d\n", cal_if->port, cal_if->sensor_name,
			camera_sensor_idev_ioc_name(AC_CALIB_PUT_MAP_SHARE), ret);
	return ret;
}
#endif
