//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef HOBOT_MCU_CAMSYS
#include <dlfcn.h>
#endif
#include "isp_vnode.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
#include "hbn_isp_cfg.h"
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief isp 2a vnode init
 *
 * @param[in] vnode_entity_t *vnode: vnode struct
 * @param[in] isp_attr_t *isp_attr: isp attr param
 * @param[out] None
 *
 * @retval large than zero: vnode handle value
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
osal_static int32_t isp_vnode_2a_init(hbn_vnode_handle_t vnode_fd)
{
	isp_algo_t *p_algo;
	int32_t ret = 0;
	isp_attr_t isp_attr;
	vnode_entity_t *vnode;
	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_algo = (isp_algo_t *)vnode->priv_data;
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret != 0) {
		ret = -HBN_STATUS_ISP_ILLEGAL_ATTR;
		return ret;
	}
	//tmp deinit 2a use isp_ctg.isp_attr.channel.hw_id/isp_ctg.isp_attr.channel.ctx_id
	if (isp_attr.algo_state == 0u) {
		vpf_log("[hw%d][slot%d]disable 2a.\n", vnode->hw_id, isp_attr.channel.slot_id);
		return 0;
	}
	if ((p_algo == NULL) || (p_algo->func == NULL)) {
		vpf_err("[hw%d][slot%d]invaild algo fd.\n", vnode->hw_id, isp_attr.channel.slot_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	if (p_algo->func->algo_init == NULL) {
		vpf_err("[hw%d][slot%d]invalid algo func is null.\n", vnode->hw_id, isp_attr.channel.slot_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	ret = p_algo->func->algo_init(vnode->hw_id, isp_attr.channel.slot_id);
	if (ret != 0) {
		vpf_err("[hw%d][slot%d]algo_init failed\n", vnode->hw_id, isp_attr.channel.slot_id);
		ret = -HBN_STATUS_ISP_2A_ERROR;
		return ret;
	}
	p_algo->algo_start = HB_TRUE;
	return ret;
}
/**
 * @NO{S08E06C03U}
 * @ASIL{B}
 * @brief isp 2a vnode deinit
 *
 * @param[in] hbn_vnode_handle_t vnode_fd:vnode fd
 * @param[out] None
 *
 * @retval large than zero: vnode handle value
 * @retval less than zero: Fail, return error code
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
osal_static int32_t isp_vnode_2a_deinit(hbn_vnode_handle_t vnode_fd)
{
	vnode_entity_t *vnode;
	isp_attr_t isp_attr;
	isp_algo_t *p_algo;
	int32_t ret = 0;

	vnode = magic_fd_trans_vnode(vnode_fd);
	if (vnode == NULL) {
		vpf_err("%s vnode is null\n", __func__);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_algo = (isp_algo_t *)vnode->priv_data;
	ret = hbn_vnode_get_attr(vnode_fd, &isp_attr);
	if (ret != 0) {
		ret = -HBN_STATUS_ISP_ILLEGAL_ATTR;
		return ret;
	}
	//tmp deinit 2a use isp_ctg.isp_attr.channel.hw_id/isp_ctg.isp_attr.channel.ctx_id
	if (isp_attr.algo_state == 0u) {
		return 0;
	}
	if ((p_algo == NULL) || (p_algo->func == NULL)) {
		vpf_err("[hw%d][slot%d]invaild algo fd.\n", vnode->hw_id, isp_attr.channel.slot_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	if (p_algo->func->algo_deinit == NULL) {
		vpf_err("[hw%d][slot%d]invalid algo func is null.\n", vnode->hw_id, isp_attr.channel.slot_id);
		return -HBN_STATUS_ISP_INVALID_NULL_PTR;
	}
	ret = p_algo->func->algo_deinit(vnode->hw_id, isp_attr.channel.slot_id);
	if (ret != 0) {
		vpf_err("[hw%d][slot%d]algo_deinit failed\n", vnode->hw_id, isp_attr.channel.slot_id);
		ret = -HBN_STATUS_ISP_2A_ERROR;
		return ret;
	}
	return ret;
}
/**
 * @NO{S08E06C03I}
 * @ASIL{B}
 * @brief hbn isp open operate
 *
 * @param[in] vnode_entity_t *vnode: vnode entity point
 * @param[out] None
 *
 * @retval zero: Success
 * @retval less than zero: Fail, return error code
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
int32_t isp_vnode_open(vnode_entity_t *vnode)
{
	static hbn_version_t g_isp_version = { 1, 2 };
	char name[60];
	int32_t ret;
	static isp_algo_t algo[ISP_IP_MAX][ISP_IP_SENSOR_SLOTS];
	isp_algo_t *p_algo = NULL;
	(void)snprintf(vnode->name, sizeof(vnode->name), "isp%d", vnode->hw_id);

	(void)snprintf(name, sizeof(name), "/dev/isp%d_cap", vnode->hw_id);
	vnode->ochn_fd[0] = vpf_node_open(name);
	if (vnode->ochn_fd[0] < 0) {
		vpf_err("[hw%d]Can't open isp cap fd [file path = %s]\n", vnode->hw_id, name);
		ret = -HBN_STATUS_ISP_NODE_UNEXIST;
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
	vnode->ochn_active |= 1u << 0;

	(void)snprintf(name, sizeof(name), "/dev/isp%d_src", vnode->hw_id);
	vnode->ichn_fd[0] = vpf_node_open(name);
	if (vnode->ichn_fd[0] < 0) {
		vpf_err("[hw%d]Can't open isp src fd [file path = %s]\n", vnode->hw_id, name);
		ret = -HBN_STATUS_ISP_NODE_UNEXIST;
		return ret;
	}
	vnode->ichn_active |= 1u << 0;

	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("[hw%d]isp src fd Can't bind ctx id %d\n", vnode->hw_id, vnode->ctx_id);
		ret = -HBN_STATUS_ISP_BIND_NODE_FAIL;
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[0], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("[hw%d]isp cap fd Can't bind ctx id %d\n", vnode->hw_id, vnode->ctx_id);
		ret = -HBN_STATUS_ISP_BIND_NODE_FAIL;
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
	ret = hbn_check_version(vnode->ichn_fd[0], &g_isp_version);
	if (ret < 0) {
		vpf_err("[hw%d]check version failed\n", vnode->hw_id);
		ret = -HBN_STATUS_ISP_INVALID_VERSION;
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
	vpf_log("[hw%d]%s ichn_active 0x%x, ochn_active 0x%x\n", vnode->hw_id, vnode->name, vnode->ichn_active,
		vnode->ochn_active);
	vnode->image_group = 1;
#ifdef HOBOT_MCU_CAMSYS
// TBD
#else
	// init 2a func
	p_algo = &algo[vnode->hw_id][vnode->ctx_id];
	p_algo->isp_algo_fd = dlopen("libisp_algo.so", RTLD_LAZY);
	if (p_algo->isp_algo_fd == NULL) {
		vpf_err("[hw%d]dlopen get error %s\n", vnode->hw_id, dlerror());
		ret = -HBN_STATUS_ISP_NODE_UNEXIST;
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
	(void)dlerror();
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	p_algo->func = (isp_algo_module_t *)dlsym(p_algo->isp_algo_fd, "isp_algo_module");
	if (p_algo->func == NULL) {
		(void)dlclose(p_algo->isp_algo_fd);
		p_algo->isp_algo_fd = NULL;
		vpf_err("[hw%d]dlsym get error %s\n", vnode->hw_id, dlerror());
		ret = -HBN_STATUS_ISP_INVALID_NULL_PTR;
		vpf_node_close(vnode->ochn_fd[0]);
		vpf_node_close(vnode->ichn_fd[0]);
		return ret;
	}
#endif
	vnode->priv_data = (void *)(p_algo);
	vnode->vnode_ex_start = isp_vnode_2a_init;
	return 0;
}

int32_t isp_vnode_close(vnode_entity_t *vnode)
{
	int32_t ret = HB_SUCCESS;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	isp_algo_t *p_algo = (isp_algo_t *)vnode->priv_data;
#ifdef HOBOT_MCU_CAMSYS
// TBD
#else
	if (p_algo == NULL) {
		vpf_err("[hw%d]invaild algo fd.\n", vnode->hw_id);
		return -1;
	}
	if (p_algo->algo_start == HB_TRUE)
		isp_vnode_2a_deinit(vnode->magic_id);
	(void)dlclose(p_algo->isp_algo_fd);
#endif
	p_algo->isp_algo_fd = NULL;
	p_algo->func = NULL;
	vnode->priv_data = NULL;
	ret = clear_isp_stat_fd(vnode);

	return ret;
}
/**
 * @NO{S08E06C03I}
 * @ASIL{B}
 * @brief isp vnode init
 *
 * @param[in] vflow_entity_t *vflow: vflow entity point
 * @param[in] cJSON *isp: isp cjson root
 * @param[out] None
 *
 * @retval large than zero: vnode handle value
 * @retval less than zero: Fail, return error code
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t isp_vnode_init(void *isp)
{
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	isp_cfg_t *isp_cfg = (isp_cfg_t*)isp;
	uint32_t hw_id = isp_cfg->isp_attr.channel.hw_id;
	uint32_t slot_id = isp_cfg->isp_attr.channel.slot_id;
	int32_t ctx_id = isp_cfg->isp_attr.channel.ctx_id;
	uint32_t buf_num;
	hbn_vnode_handle_t vnode_magic_id;
	hbn_buf_alloc_attr_t alloc_attr = { 0 };
	if ((hw_id > ISP_IP_MAX) || (slot_id >= ISP_IP_SENSOR_SLOTS)) {
		vpf_err("hw_id(%d) or slot_id(%d) invaild.\n", hw_id, slot_id);
		return -HBN_STATUS_ISP_INVALID_PARAMETER;
	}
	ret = hbn_vnode_open(HB_ISP, hw_id, ctx_id, &vnode_magic_id);
	if (ret < 0) {
		vpf_err("[hw%d][slot%d]HB_ISP open failed ret = %d\n", hw_id, slot_id, ret);
		return -HBN_STATUS_ISP_NODE_UNEXIST;
	}
	ret = hbn_vnode_set_attr(vnode_magic_id, &isp_cfg->isp_attr);
	if (ret < 0) {
		vpf_err("[hw%d][slot%d]HB_ISP set_attr failed ret = %d\n", hw_id, slot_id, ret);
		hbn_vnode_close(vnode_magic_id);
		return -HBN_STATUS_ISP_ILLEGAL_ATTR;
	}
	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, &isp_cfg->ichn_attr);
	if (ret < 0) {
		vpf_err("[hw%d][slot%d]HB_ISP set_ichn_attr failed ret = %d\n", hw_id, slot_id, ret);
		hbn_vnode_close(vnode_magic_id);
		return -HBN_STATUS_ISP_ILLEGAL_ATTR;
	}
	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, 0, &isp_cfg->ochn_attr);
	if (ret < 0) {
		vpf_err("[hw%d][slot%d]HB_ISP set_ochn_attr failed ret = %d\n", hw_id, slot_id, ret);
		hbn_vnode_close(vnode_magic_id);
		return -HBN_STATUS_ISP_ILLEGAL_ATTR;
	}
	buf_num = isp_cfg->ochn_attr.buf_num;
	if (buf_num > 0u) {
		alloc_attr.buffers_num = buf_num;
		alloc_attr.is_contig = 1;
		if (isp_cfg->ochn_attr.out_buf_noncached == 0u)
			alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN |
					     (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED);
		else
			alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN |
						 (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
		ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, 0, &alloc_attr);
		if (ret < 0) {
			vpf_err("[hw%d][slot%d]HB_ISP set_ochn_buf_attr failed ret = %d\n", hw_id, slot_id, ret);
			hbn_vnode_close(vnode_magic_id);
			return -HBN_STATUS_ISP_INVALID_PARAMETER;
		}
	}
	vpf_log("[hw%d][slot%d]done alloc_attr.flags = %ld, cfg size %ld\n", hw_id, slot_id, alloc_attr.flags, sizeof(isp_cfg_t));
	return vnode_magic_id;
}
/**
 * @NO{S08E06C03I}
 * @ASIL{B}
 * @brief isp vnode cfg init
 *
 * @param[in] root: isp cjson root
 * @param[out] None
 *
 * @retval large than zero: vnode handle value
 * @retval less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
hbn_vnode_handle_t isp_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	isp_cfg_t isp_cfg = { 0 };
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = isp_node_parser_config(root, &isp_cfg);
	if (ret == 0) {
		ret = (int32_t)isp_vnode_init(&isp_cfg);
	}
	return ret;
}
