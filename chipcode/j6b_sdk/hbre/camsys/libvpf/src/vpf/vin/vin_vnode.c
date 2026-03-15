//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "vpf_inter_data_info.h"
#include <sys/stat.h>
#include <stdint.h>
#include "vin_vnode.h"
#include "vpf_ioctl.h"
#include "vpf_log.h"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static hbn_version_t g_vin_node_version = { 1, 6 };

/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief Open vin_node device node and bind context;
 *
 * @param[in] *vnode: point to vnode_entity_t instance;
 * @param[out] None
 *
 * @retval "< 0": failure
 * @retval "= 0": success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t vin_vnode_open(vnode_entity_t *vnode)
{
	char name[60];
	int32_t ret;

	(void)snprintf(vnode->name, sizeof(vnode->name), "vin%d", vnode->hw_id);
	(void)snprintf(name, sizeof(name), "/dev/vin%d_src", vnode->hw_id);
	vnode->ichn_fd[VIN_MAIN_FRAME] = vpf_node_open(name);
	if (vnode->ichn_fd[VIN_MAIN_FRAME] < 0) {
		vpf_err("Can't open vin_node src fd [file path = %s]\n", name);
		ret = -HBN_STATUS_VIN_OPEN_ICHN_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	vnode->ichn_active |= 1u << (uint8_t)VIN_MAIN_FRAME;

	(void)snprintf(name, sizeof(name), "/dev/vin%d_cap", vnode->hw_id);
	vnode->ochn_fd[VIN_MAIN_FRAME] = vpf_node_open(name);
	if (vnode->ochn_fd[VIN_MAIN_FRAME] < 0) {
		vpf_err("Can't open vin_node cap fd [file path = %s]\n", name);
		ret = -HBN_STATUS_VIN_OPEN_OCHN_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err1;
	}
	vnode->ochn_active |= 1u << (uint8_t)VIN_MAIN_FRAME;

	(void)snprintf(name, sizeof(name), "/dev/vin%d_emb", vnode->hw_id);
	vnode->ochn_fd[VIN_EMB] = vpf_node_open(name);
	if (vnode->ochn_fd[VIN_EMB] < 0) {
		vpf_err("Can't open vin_node emb fd [file path = %s]\n", name);
		ret = -HBN_STATUS_VIN_OPEN_OCHN_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err2;
	}
	vnode->ochn_active |= 1u << (uint8_t)VIN_EMB;

	(void)snprintf(name, sizeof(name), "/dev/vin%d_roi", vnode->hw_id);
	vnode->ochn_fd[VIN_ROI] = vpf_node_open(name);
	if (vnode->ochn_fd[VIN_ROI] < 0) {
		vpf_err("Can't open vin_node cap fd [file path = %s]\n", name);
		ret = -HBN_STATUS_VIN_OPEN_OCHN_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err3;
	}
	vnode->ochn_active |= 1u << (uint8_t)VIN_ROI;

	ret = vpf_ioc_bind_ctx(vnode->ichn_fd[VIN_MAIN_FRAME], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("vin_node src fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err4;
	}
	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[VIN_MAIN_FRAME], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("vin_node cap fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err4;
	}

	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[VIN_EMB], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("vin_node emb fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err4;
	}

	ret = vpf_ioc_bind_ctx(vnode->ochn_fd[VIN_ROI], &vnode->ctx_id);
	if (ret < 0) {
		vpf_err("vin_node roi fd Can't bind ctx id %d\n", vnode->ctx_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err4;
	}

	ret = hbn_check_version(vnode->ichn_fd[0], &g_vin_node_version);
	if (ret < 0) {
		vpf_err("check version failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err4;
	}

	return 0;

err4:
	close(vnode->ochn_fd[VIN_ROI]);
err3:
	close(vnode->ochn_fd[VIN_EMB]);
err2:
	close(vnode->ochn_fd[VIN_MAIN_FRAME]);
err1:
	close(vnode->ichn_fd[VIN_MAIN_FRAME]);
err:
	return ret;
}

int32_t vin_vnode_close(vnode_entity_t *vnode)
{
	return 0;
}
/**
 * @NO{S10E01C03U}
 * @ASIL{B}
 * @brief set vnode output channel attribute
 *
 * @param[in] *vflow: point to vflow_entity_t instance;
 * @param[in] *vin: point to root node;
 * @param[out] None
 *
 * @retval "<= 0": failure
 * @retval "> 0": success
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
hbn_vnode_handle_t vin_vnode_init(void *vin)
{
	int32_t ret = 0;
	vin_attr_t *vin_attr;
	vin_ichn_attr_t *vin_ichn_attr;
	vin_ochn_attr_t *vin_ochn_attr;
	hbn_vnode_handle_t vnode_magic_id;
	hbn_buf_alloc_attr_t alloc_attr;
	uint32_t hw_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	vin_attr = (vin_attr_t *)vin;
	hw_id = vin_attr->vin_node_attr.cim_attr.mipi_rx;
	vin_ochn_attr = &vin_attr->vin_ochn_attr[VIN_MAIN_FRAME];
	vin_ichn_attr = &vin_attr->vin_ichn_attr;
	vin_attr->vin_node_attr.magicNumber = MAGIC_NUMBER;
	vin_ochn_attr->magicNumber = MAGIC_NUMBER;
	ret = hbn_vnode_open(HB_VIN, hw_id, AUTO_ALLOC_ID, &vnode_magic_id);
	if (ret < 0) {
		vpf_err("hbn_vnode_open fail ret %d\n", ret);
		return ret;
	}

	ret = hbn_vnode_set_attr(vnode_magic_id, vin_attr);
	if (ret < 0) {
		vpf_err("hbn_vnode_set_attr fail ret %d, size 0x%lx\n", ret, sizeof(vin_node_attr_t));
		hbn_vnode_close(vnode_magic_id);
		return ret;
	}

	ret = hbn_vnode_set_ichn_attr(vnode_magic_id, 0, vin_ichn_attr);
	if (ret < 0) {
		vpf_err("hbn_vnode_set_ichn_attr fail ret %d\n", ret);
		hbn_vnode_close(vnode_magic_id);
		return ret;
	}

	ret = hbn_vnode_set_ochn_attr(vnode_magic_id, (uint32_t)VIN_MAIN_FRAME, vin_ochn_attr);
	if (ret < 0) {
		vpf_err("hbn_vnode_set_ochn_attr fail ret %d\n", ret);
		hbn_vnode_close(vnode_magic_id);
		return ret;
	}

	memset(&alloc_attr, 0, sizeof(hbn_buf_alloc_attr_t));
	alloc_attr.buffers_num = vin_attr->vin_ochn_buff_attr[VIN_MAIN_FRAME].buffers_num;
	alloc_attr.is_contig = 1;
	alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN | (uint64_t)HB_MEM_USAGE_CACHED);

	if (vin_ochn_attr->ddr_en) {
		ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, (uint32_t)VIN_MAIN_FRAME, &alloc_attr);
		if (ret < 0) {
			vpf_err("hbn_vnode_set_ochn_buf_attr fail ret %d\n", ret);
			hbn_vnode_close(vnode_magic_id);
			return ret;
		}
	}

	vin_ochn_attr = &vin_attr->vin_ochn_attr[VIN_ROI];
	vin_ochn_attr->magicNumber = MAGIC_NUMBER;
	if (vin_ochn_attr->roi_en) {
		ret = hbn_vnode_set_ochn_attr(vnode_magic_id, (uint32_t)VIN_ROI, vin_ochn_attr);
		if (ret < 0) {
			vpf_err("hbn_vnode_set_ochn_attr VIN_ROI fail ret %d\n", ret);
			hbn_vnode_close(vnode_magic_id);
			return ret;
		}
		ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, (uint32_t)VIN_ROI, &alloc_attr);
		if (ret < 0) {
			vpf_err("hbn_vnode_set_ochn_buf_attr VIN_ROI fail ret %d\n", ret);
			hbn_vnode_close(vnode_magic_id);
			return ret;
		}
	}

	vin_ochn_attr = &vin_attr->vin_ochn_attr[VIN_EMB];
	alloc_attr.flags = (int64_t)((uint64_t)HB_MEM_USAGE_CPU_READ_OFTEN | (uint64_t)HB_MEM_USAGE_CPU_WRITE_OFTEN);
	vin_ochn_attr->magicNumber = MAGIC_NUMBER;
	if (vin_ochn_attr->emb_en) {
		ret = hbn_vnode_set_ochn_attr(vnode_magic_id, (uint32_t)VIN_EMB, vin_ochn_attr);
		if (ret < 0) {
			vpf_err("hbn_vnode_set_ochn_attr VIN_EMB fail ret %d\n", ret);
			hbn_vnode_close(vnode_magic_id);
			return ret;
		}
		ret = hbn_vnode_set_ochn_buf_attr(vnode_magic_id, (uint32_t)VIN_EMB, &alloc_attr);
		if (ret < 0) {
			vpf_err("hbn_vnode_set_ochn_buf_attr VIN_EMB fail ret %d\n", ret);
			hbn_vnode_close(vnode_magic_id);
			return ret;
		}
	}

	return vnode_magic_id;
}

hbn_vnode_handle_t vin_vnode_cfg_init(void *root)
{
	int32_t ret = 0;
	vin_attr_t vin_attr;

	ret = vin_node_parser_config(root, &vin_attr);
	if (ret < 0)
		return ret;

	return vin_vnode_init(&vin_attr);
}
