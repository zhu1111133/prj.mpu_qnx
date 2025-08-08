/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#include "hb_vpm_common.h"
#include "isp_vnode.h"
#include "hbn_api_isp.h"
#include "vpf_ioctl.h"
#include "hb_isp_internal.h"
#include "hb_utils.h"

/**
* Purpose: store isp sysfs fd value
* Value: fixed string value
* Range: hb_api_isp.c
* Attention: NA
*/

osal_static hbn_vnode_handle_t g_isp_fd[ISP_SOC_SLOTS_MAX] = { [0 ...(ISP_SOC_SLOTS_MAX - 1)] = ISP_INVAILD_VALUE };

/**
 * @file hb_api_isp.c
 *
 * @NO{S08E06C01}
 * @ASIL{B}
 */

/**
 * @NO{S08E06C01U}
 * @ASIL{B}
 * @brief check input pipeline_id is valid
 *
 * @param[in] const uint32_t pipeline_id: data path id
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t isp_check_pipe(const uint32_t pipeline_id)
{
	if (pipeline_id >= ISP_IP_SENSOR_SLOTS_MAX) {
		vio_err("Err isp isp_pipe %d!\n", pipeline_id);
		return -HB_VIO_ISP_ILLEGAL_PARAM;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E06C02U}
 * @ASIL{B}
 * @brief check point address valid
 *
 * @param[in] const void *ptr：ptr address
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
osal_static int32_t isp_check_null_pointer(const void *ptr)
{
	if ((void *)HB_NULL == ptr) {
		vio_err("Null Pointer!\n");
		return -HB_VIO_ISP_NULL_POINTER;
	}

	return HB_SUCCESS;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief Get isp node fd via pipeline_id
 *
 * @param[in] uint32_t pipeline_id: software data path id
 * @param[in] hbn_vnode_handle_t p_isp_fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t set_isp_pipe(uint32_t pipeline_id, hbn_vnode_handle_t p_isp_fd)
{
	int32_t ret = HB_SUCCESS;

	ret = isp_check_pipe(pipeline_id);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	g_isp_fd[pipeline_id] = p_isp_fd;

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief Get isp node fd via pipeline_id
 *
 * @param[in] uint32_t pipeline_id: software data path id
 * @param[in] hbn_vnode_handle_t p_isp_fd
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t clear_isp_pipe(uint32_t pipeline_id, hbn_vnode_handle_t p_isp_fd)
{
	int32_t ret = HB_SUCCESS;

	ret = isp_check_pipe(pipeline_id);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	g_isp_fd[pipeline_id] = ISP_INVAILD_VALUE;

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief Get isp node fd via pipeline_id
 *
 * @param[in] uint32_t pipeline_id: software data path id
 * @param[out] hbn_vnode_handle_t vnode_fd:vnode fd
 *
 * @retval zero: Success
 * @retval less than zero: Fail，return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t get_isp_pipe(uint32_t pipeline_id, hbn_vnode_handle_t *p_isp_fd)
{
	int32_t ret = HB_SUCCESS;
	isp_attach_pipe_t attach_pipe = { 0 };
	hbn_vnode_handle_t vnode_magic_id;
	vpf_ext_ctrl_t ext_data;

	ret = isp_check_pipe(pipeline_id);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	if (p_isp_fd == HB_NULL) {
		ret = -HB_VIO_ISP_NULL_POINTER;
		return ret;
	}

	*p_isp_fd = g_isp_fd[pipeline_id];

	if (g_isp_fd[pipeline_id] == ISP_INVAILD_VALUE) {
		attach_pipe.pipeline_id = pipeline_id;
		attach_pipe.hw_id = 0;

		vio_log("[hw%d][flow%d]ctx id set to -1\n", attach_pipe.hw_id, pipeline_id);
		ret = hbn_vnode_open(HB_ISP, attach_pipe.hw_id, -1, &vnode_magic_id);
		if (ret < 0)
			return -HB_VIO_ISP_NOT_INIT;
		vio_log("[hw%d][flow%d]get ctxid= %d, ret = %d!\n", attach_pipe.hw_id, pipeline_id, attach_pipe.ctx_id, ret);

		ext_data.id = (uint32_t)supply_id_get_ctx_id;
		ext_data.arg = &attach_pipe;
		ext_data.data_size = (int32_t)sizeof(isp_attach_pipe_t);

		ret = hbn_vnode_get_ctrl(vnode_magic_id, &ext_data);
		vio_log("[hw%d][flow%d]get ctxid= %d, ret = %d!\n", attach_pipe.hw_id, pipeline_id, attach_pipe.ctx_id, ret);
		if (ret != HB_SUCCESS) {
			hbn_vnode_close(vnode_magic_id);
			attach_pipe.pipeline_id = pipeline_id;
			attach_pipe.hw_id = 1;

			ret = hbn_vnode_open(HB_ISP, attach_pipe.hw_id, -1, &vnode_magic_id);
			if (HB_SUCCESS != ret) {
				return -HB_VIO_ISP_NOT_INIT;
			}
			vio_log("[hw%d][flow%d]get ctxid= %d, ret = %d!\n", attach_pipe.hw_id, pipeline_id, attach_pipe.ctx_id, ret);

			ext_data.id = (uint32_t)supply_id_get_ctx_id;
			ext_data.arg = &attach_pipe;
			ext_data.data_size = (int32_t)sizeof(isp_attach_pipe_t);

			ret = hbn_vnode_get_ctrl(vnode_magic_id, &ext_data);
			if (ret != HB_SUCCESS) {
				vio_err("[hw%d][flow%d]get ctxid  fail!\n", attach_pipe.hw_id, pipeline_id);
				return -HB_VIO_ISP_NOT_INIT;
			}
		}

		if (((uint32_t)ISP_INVAILD_VALUE == attach_pipe.ctx_id) || (pipeline_id != attach_pipe.pipeline_id)) {
			vio_err("[hw%d][flow%d]attach_pipe.ctx_id = %d attach_pipe.pipeline_id = %d is error!\n",
				attach_pipe.hw_id, pipeline_id, attach_pipe.ctx_id, attach_pipe.pipeline_id);
			hbn_vnode_close(vnode_magic_id);
			return -HB_VIO_ISP_NOT_INIT;
		} else {
			hbn_vnode_close(vnode_magic_id);
			ret = hbn_vnode_open(HB_ISP, attach_pipe.hw_id, (int32_t)attach_pipe.ctx_id, p_isp_fd);
			vio_log("[hw%d][flow%d]attach_pipe.ctx_id = %d *p_isp_fd = %lld, ret = %d!\n",
				attach_pipe.hw_id, pipeline_id, attach_pipe.ctx_id, *p_isp_fd, ret);
			if (ret < 0) {
				vio_err("[hw%d][flow%d]attach_pipe.ctx_id = %d *p_isp_fd = %lld, ret = %d!\n",
					attach_pipe.hw_id, pipeline_id, attach_pipe.ctx_id, *p_isp_fd, ret);
				return -HB_VIO_ISP_NOT_INIT;
			}
			g_isp_fd[pipeline_id] = *p_isp_fd;
		}
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get current isp,2a, calibration version; 获取当前系统的ISP版本，ISP算法版本和较准参数版本
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] char* isp_ver: isp系统软件版本
 * @param[out] char* algo_ver: 2a算法版本
 * @param[out] char* calib_ver: tuning参数的版本号，尺寸必须大于100byte
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_version(uint32_t pipeline_id, char *isp_ver, char *algo_ver, char *calib_ver)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if (isp_ver == NULL || algo_ver == NULL || calib_ver == NULL) {
		vio_err("Input version ptr is null!");
		ret = -HB_VIO_ISP_NULL_POINTER;
		return ret;
	}
	ret = hbn_isp_get_version(vnode_magic_id, isp_ver, algo_ver, calib_ver);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set 2a manual on/off; 设置算法manual模式
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id：range：[0, 15]，default：0
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_run_algo(uint32_t pipeline_id)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = hbn_isp_set_algo(vnode_magic_id, ISP_ALGO_AE, OPT_MODE_AUTO);
	if (HB_SUCCESS != ret) {
		return ret;
	}
	ret = hbn_isp_set_algo(vnode_magic_id, ISP_ALGO_AWB, OPT_MODE_AUTO);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get 2a manual on/off status; 设置算法auto模式
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_pause_algo(uint32_t pipeline_id)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = hbn_isp_set_algo(vnode_magic_id, ISP_ALGO_AE, OPT_MODE_MANUAL);
	if (HB_SUCCESS != ret) {
		return ret;
	}
	ret = hbn_isp_set_algo(vnode_magic_id, ISP_ALGO_AWB, OPT_MODE_MANUAL);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief control isp modual bypass or not; 提供设置ISP子模块bypass与否的接口
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] isp_module_ctrl_u *mod_ctrl: module control value; 设置ISP内部模块运行与否状态
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_module_control(uint32_t pipeline_id, isp_module_ctrl_u *mod_ctrl)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)mod_ctrl);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_set_module_control(vnode_magic_id, mod_ctrl);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get isp modual bypass status; 获取设置ISP子模块bypass与否状态的接口
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] isp_module_ctrl_u *mod_ctrl: module control value; 获取ISP内部模块运行与否状态
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_module_control(uint32_t pipeline_id, isp_module_ctrl_u *mod_ctrl)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)mod_ctrl);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_module_control(vnode_magic_id, mod_ctrl);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get ae statistics; 获取当前通路的ae统计数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_statistics_t *ae_statistics: ae statistics; ae统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_ae_statistics(uint32_t pipeline_id, isp_statistics_t *ae_statistics, int32_t time_out)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ae_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_ae_statistics(vnode_magic_id, ae_statistics, time_out);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief relese ae statistics; 释放已获取的当前通路的ae统计数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] isp_statistics_t *ae_statistics: ae statistics; ae统计数据
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_release_ae_statistics(uint32_t pipeline_id, isp_statistics_t *ae_statistics)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ae_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_release_ae_statistics(vnode_magic_id, ae_statistics);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get awb statistics; 获取当前通路的awb统计数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_statistics_t *awb_statistics: awb statistics; awb统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_awb_statistics(uint32_t pipeline_id, isp_statistics_t *awb_statistics, int32_t time_out)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id = 0;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		vio_err("ret = %d, vnode_magic_id = %ld\n", ret, vnode_magic_id);
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)awb_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_awb_statistics(vnode_magic_id, awb_statistics, time_out);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief release awb statistics; 释放已获取的当前通路的awb统计数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] isp_statistics_t *awb_statistics: awb statistics; awb统计数据
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_release_awb_statistics(uint32_t pipeline_id, isp_statistics_t *awb_statistics)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)awb_statistics);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_release_awb_statistics(vnode_magic_id, awb_statistics);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set isp command with api and value; 动态设置ISP cmd的对应的参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] isp_cmd_api_t *cmd_api: isp cmd api and data vale; 对应isp提供的cmd的id值和对应的参数
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_command(uint32_t pipeline_id, isp_cmd_api_t *cmd_api)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)cmd_api);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_command(vnode_magic_id, cmd_api);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set isp context value; 动态设置isp ctx数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const isp_context_t *ptx: store context data point; isp ctx数据对应的地址，需外部提前申请好
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_context(uint32_t pipeline_id, const isp_context_t *ptx)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;
	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ptx);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ptx->ptr);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_set_context(vnode_magic_id, ptx);
	if (ret != HB_SUCCESS) {
		vio_err("[flow%d]isp set context failed!\n", pipeline_id);
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get isp context value; 动态获取isp ctx数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] const isp_context_t *ptx: store context data point; isp ctx数据对应的地址，需外部提前申请好
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_context(uint32_t pipeline_id, isp_context_t *ptx)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ptx);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_context(vnode_magic_id, ptx);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set isp ae info value; 设置isp ae相关参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] ae_info_t *ae_info:ae info value; ae info 参数
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_ae_info(uint32_t pipeline_id, ae_info_t *ae_info)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ae_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_set_ae_info(vnode_magic_id, ae_info);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get isp ae info value; 获取isp ae相关参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] ae_info_t *ae_info:ae info value; ae info参数
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_ae_info(uint32_t pipeline_id, ae_info_t *ae_info)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)ae_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_ae_info(vnode_magic_id, ae_info);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set isp awb info value; 设置isp awb相关参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] awb_info_t *awb_info: awb info value; awb参数
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_awb_info(uint32_t pipeline_id, awb_info_t *awb_info)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)awb_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_set_awb_info(vnode_magic_id, awb_info);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get isp awb info value; 获取isp awb相关参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] awb_info_t *awb_info: awb info value; awb参数
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_awb_info(uint32_t pipeline_id, awb_info_t *awb_info)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)awb_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_awb_info(vnode_magic_id, awb_info);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get isp 2a info value; 获取isp 2a相关参数信息
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] int32_t time_out: timeout value; 接口超时时间; range：[0, 2147483647], default:3000
 * @param[out] isp_info_t *isp_info: isp 2a info; isp 2a统计数据信息
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_2a_info(uint32_t pipeline_id, isp_info_t *isp_info, int time_out)
{
	int32_t ret = HB_SUCCESS;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_info);
	if (HB_SUCCESS != ret) {
		vio_err("[flow%d]isp isp_info is null!\n", pipeline_id);
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_info->ae_5bin_ptr);
	if (HB_SUCCESS != ret) {
		vio_err("[flow%d]isp isp_info ae_5bin_ptr is null!\n", pipeline_id);
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_info->awb_ptr);
	if (HB_SUCCESS != ret) {
		vio_err("[flow%d]isp isp_info awb_ptr is null!\n", pipeline_id);
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_info->ae_ptr);
	if (HB_SUCCESS != ret) {
		vio_err("[flow%d]isp isp_info ae_ptr is null!\n", pipeline_id);
		return ret;
	}

	ret = hbn_isp_get_2a_info(vnode_magic_id, isp_info, time_out);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get ae 5bin statustics value; 获取ae 5bin统计数据
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] isp_ae5bin_stats_t *isp_ae5bin_stats: ae 5bin statistics value; ae5bin统计数据
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_ae5bin_statistics(uint32_t pipeline_id, isp_ae5bin_stats_t *isp_ae5bin_stats)
{
	int32_t ret;
	hbn_vnode_handle_t vnode_magic_id;
	int32_t time_out = 3000;//ms
	isp_statistics_t hbn_isp_ae5bin = {0};

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_ae5bin_stats);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_ae5bin_stats->ae_5bin_ptr);
	if (HB_SUCCESS != ret) {
		return ret;
	}


	ret = hbn_isp_get_ae5bin_statistics(vnode_magic_id, &hbn_isp_ae5bin, time_out);
	if (ret != HB_SUCCESS) {
		vio_err("[flow%d]isp get ae5bin statistics failed!\n", pipeline_id);
		ret = HB_FAILURE;
		return ret;
	}

	memcpy(isp_ae5bin_stats->ae_5bin_ptr, hbn_isp_ae5bin.data, hbn_isp_ae5bin.len);
	isp_ae5bin_stats->frame_id = hbn_isp_ae5bin.frame_id;
	isp_ae5bin_stats->timestamp = hbn_isp_ae5bin.timestamp;
	isp_ae5bin_stats->len = hbn_isp_ae5bin.len;

	ret = hbn_isp_release_ae5bin_statistics(vnode_magic_id, &hbn_isp_ae5bin);
	if (ret != HB_SUCCESS) {
		ret = HB_FAILURE;
		vio_err("[flow%d]isp get ae5bin statistics failed!\n", pipeline_id);
		return ret;
	}

	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set histgram thresh info; 设置histgram区间门限信息
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] isp_hist_thresh_info_t *isp_hist_thresh_info: isp hist thresh info; isp hist分区门限参数：range: [0, 255], default: 0
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_hist_thresh_info(uint32_t pipeline_id, isp_hist_thresh_info_t *isp_hist_thresh_info)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_hist_thresh_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_set_hist_thresh_info(vnode_magic_id, isp_hist_thresh_info);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get histgram thresh info; 获取histgram区间门限信息
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[out] isp_hist_thresh_info_t *isp_hist_thresh_info: isp hist thresh info; isp hist分区门限参数：range: [0, 255], default: 0
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_hist_thresh_info(uint32_t pipeline_id, isp_hist_thresh_info_t *isp_hist_thresh_info)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)isp_hist_thresh_info);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_hist_thresh_info(vnode_magic_id, isp_hist_thresh_info);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get zone info value; 获取ae zone区域信息
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] isp_info_type_e type: isp zone type; isp统计信息的类型
 * @param[out] isp_zone_info_t *zoneinfo:isp zone inof; isp 统计区域范围信息: range: [0, 15], default: 0
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_zone_info(uint32_t pipeline_id, isp_info_type_e type, isp_zone_info_t *zoneinfo)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)zoneinfo);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_zone_info(vnode_magic_id, type, zoneinfo);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set calibration param;设置calibration 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const char *name: lut table name ; calibration lut table name参数
 * @param[in] uint32_t param_type: param type ; 参数类型
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[in] void *ptr: ptr data ; calibration lut数据指针
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_calibration_param(uint32_t pipeline_id, const char *name, uint32_t param_type, uint32_t param_size,
				     void *ptr)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		vio_err("Null Pointer!\n");
		return -HB_VIO_ISP_NULL_POINTER;
	}

	ret = hbn_isp_set_calibration_param(vnode_magic_id, name, param_type, param_size, ptr);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C02}
 * @ASIL{B}
 * @brief get calibration param; 获取calibration 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const char *name: lut table name ; calibration lut table name参数
 * @param[in] uint32_t param_type: param type ; 参数类型
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[out] void *ptr: ptr data ; calibration lut数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_calibration_param(uint32_t pipeline_id, const char *name, uint32_t param_type, uint32_t param_size,
				     void *ptr)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		vio_err("Null Pointer!\n");
		return -HB_VIO_ISP_NULL_POINTER;
	}

	ret = hbn_isp_get_calibration_param(vnode_magic_id, name, param_type, param_size, ptr);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C02}
 * @ASIL{B}
 * @brief set command param; 设置ISP command 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[in] uint32_t data: data数值 ; command对应得参数数值
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_command_param(uint32_t pipeline_id, uint32_t section, uint32_t command, uint32_t data)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = hbn_isp_set_command_param(vnode_magic_id, section, command, data);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get command param; 获取calibration 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[out] void *ptr: ptr data ; calibration lut数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_command_param(uint32_t pipeline_id, uint32_t section, uint32_t command, uint32_t *data)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)data);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_command_param(vnode_magic_id, section, command, data);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get command range; 获取calibration 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] uint32_t section: api section(not used) ; api section(目前没有实际使用)
 * @param[in] uint32_t command: command value ; command参数
 * @param[out] void *max: ptr max ; command max 数据指针
 * @param[out] void *min: ptr min ; command min 数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_command_range(uint32_t pipeline_id, uint32_t section, uint32_t command, uint32_t *max, uint32_t *min)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)max);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = isp_check_null_pointer((const HB_VOID *)min);
	if (HB_SUCCESS != ret) {
		return ret;
	}

	ret = hbn_isp_get_command_range(vnode_magic_id, section, command, max, min);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get hardware param; hardware 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const char *name: hardware param name ; hardware参数得标识
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[out] void *ptr: ptr data ; calibration lut数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_hardware_param(uint32_t pipeline_id, const char *name, uint32_t param_size, uint32_t *ptr)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		vio_err("Null Pointer!\n");
		return -HB_VIO_ISP_NULL_POINTER;
	}
	ret = hbn_isp_get_hardware_param(vnode_magic_id, name, param_size, ptr);
	if (HB_SUCCESS != ret) {
		return HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief set hardware param; 设置hardware 参数
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const char *name: hardware param name ; hardware参数得标识
 * @param[in] uint32_t param_size: param size ; 参数大小
 * @param[in] void *ptr: ptr data ; calibration lut数据指针
 * @param[out] None
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_set_hardware_param(uint32_t pipeline_id, const char *name, uint32_t param_size, uint32_t *ptr)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if ((ptr == NULL) || (name == NULL)) {
		vio_err("Null Pointer!\n");
		return -HB_VIO_ISP_NULL_POINTER;
	}
	ret = hbn_isp_set_hardware_param(vnode_magic_id, name, param_size, ptr);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;
}

/**
 * @NO{S08E06C01I}
 * @ASIL{B}
 * @brief get hardware range; 获取hardware 参数范围
 *
 * @param[in] uint32_t pipeline_id：pipeline id ; 软件通道id；range：[0, 15]，default：0
 * @param[in] const char *name：param name ; 参数名称；range：无，default：无
 * @param[out] void *max: ptr max ; command max 数据指针
 * @param[out] void *min: ptr min ; command min 数据指针
 *
 * @retval zero: Success；成功
 * @retval less than zero: Fail，return error code；失败，返回错误码
 *
 * @data_read zone_info
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hb_isp_get_hardware_range(uint32_t pipeline_id, const char *name, uint32_t *max, uint32_t *min)
{
	int ret = 0;
	hbn_vnode_handle_t vnode_magic_id;

	ret = get_isp_pipe(pipeline_id, &vnode_magic_id);
	if (ret != HB_SUCCESS) {
		return ret;
	}

	if ((max == NULL) || (name == NULL) || (min == NULL)) {
		vio_err("Null Pointer!\n");
		return -HB_VIO_ISP_NULL_POINTER;
	}
	ret = hbn_isp_get_hardware_range(vnode_magic_id, name, max, min);
	if (HB_SUCCESS != ret) {
		ret = HB_FAILURE;
	}
	return ret;

}

