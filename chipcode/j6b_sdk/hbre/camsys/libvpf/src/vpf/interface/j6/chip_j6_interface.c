//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: chip_j6_interface.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include <stdio.h>
#include <string.h>
#include "vpf_log.h"
#include "vpf_ioctl.h"
#include "interface/chip_module_interface.h"
#include "pym/pym_vnode.h"
#include "gdc/gdc_vnode.h"
#include "sth/sth_vnode.h"
#include "ynr/ynr_vnode.h"
#include "isp/isp_vnode.h"
#include "vin/vin_vnode.h"
#include "codec/codec_vnode.h"
#include "idu/hbn_idu_vnode.h"

#define VIN_MODULE 0u
#define ISP_MODULE 1u
#define YNR_MODULE 2u
#define PYM_MODULE 3u
#define GDC_MODULE 4u
#define STH_MODULE 5u
#define CODEC_MODULE 6u
#define IDU_MODULE 7u
#define MODULE_NUM 8u


#define MAX_HW_ID 8u
struct camsys_ip_info {
	char chip_name[8];
	uint8_t ip_version[MAX_HW_ID][MODULE_NUM]; //0 means no this ip, vin, isp, ynr, pym, gdc, sth, codec, idu;
};
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
static struct camsys_ip_info g_cam_ip_info = {
	{ 0 },
	{
		{1, 1, 0, 1, 1, 1, 0, 0},
		{1, 1, 1, 1, 0, 0, 0, 0},
	}
};
#ifdef HOBOT_MCU_CAMSYS
osal_static vnode_module_t g_vnode_mod[] = {
	{
		.vnode_type = HB_VIN,
		.node_name = "vin_node",
		.vnode_cfg_init = NULL,
		.vnode_open = vin_vnode_open,
		.vnode_close = vin_vnode_close,
	},
	{
		.vnode_type = HB_ISP,
		.node_name = "isp_node",
		.vnode_cfg_init = NULL,
		.vnode_open = isp_vnode_open,
		.vnode_close = isp_vnode_close,
	},
	{
		.vnode_type = HB_YNR,
		.node_name = "ynr_node",
		.vnode_cfg_init = NULL,
		.vnode_open = NULL,
		.vnode_close = NULL,
	},
	{
		.vnode_type = HB_PYM,
		.node_name = "pym_node",
		.vnode_cfg_init = NULL,
		.vnode_open = pym_vnode_open,
		.vnode_close = pym_vnode_close,
	},
	{
		.vnode_type = HB_GDC,
		.node_name = "gdc_node",
		.vnode_cfg_init = NULL,
		.vnode_open = gdc_vnode_open,
		.vnode_close = gdc_vnode_close,
	},
	{
		.vnode_type = HB_STITCH,
		.node_name = "sth_node",
		.vnode_cfg_init = NULL,
		.vnode_open = sth_vnode_open,
		.vnode_close = sth_vnode_close,
	},
	{
		.vnode_type = HB_IDU,
		.node_name = "idu_node",
		.vnode_cfg_init = NULL,
		.vnode_open = idu_vnode_open,
		.vnode_close = idu_vnode_close,
	},
	{
		.vnode_type = HB_CODEC,
		.node_name = "codec_node",
		.vnode_cfg_init = NULL,
		.vnode_open = NULL,
		.vnode_close = NULL,
	},
};
#else
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
osal_static vnode_module_t g_vnode_mod[] = {
	{
		.vnode_type = HB_VIN,
		.node_name = "vin_node",
		.vnode_cfg_init = vin_vnode_cfg_init,
		.vnode_open = vin_vnode_open,
		.vnode_close = vin_vnode_close,
	},
	{
		.vnode_type = HB_ISP,
		.node_name = "isp_node",
		.vnode_cfg_init = isp_vnode_cfg_init,
		.vnode_open = isp_vnode_open,
		.vnode_close = isp_vnode_close,
	},
	{
		.vnode_type = HB_YNR,
		.node_name = "ynr_node",
		.vnode_cfg_init = ynr_vnode_cfg_init,
		.vnode_open = ynr_vnode_open,
		.vnode_close = ynr_vnode_close,
	},
	{
		.vnode_type = HB_PYM,
		.node_name = "pym_node",
		.vnode_cfg_init = pym_vnode_cfg_init,
		.vnode_open = pym_vnode_open,
		.vnode_close = pym_vnode_close,
		.vnode_attr_check = pym_attr_check,
	},
	{
		.vnode_type = HB_GDC,
		.node_name = "gdc_node",
		.vnode_cfg_init = gdc_vnode_cfg_init,
		.vnode_open = gdc_vnode_open,
		.vnode_close = gdc_vnode_close,
		.vnode_attr_check = gdc_attr_check,
	},
	{
		.vnode_type = HB_STITCH,
		.node_name = "sth_node",
		.vnode_cfg_init = sth_vnode_cfg_init,
		.vnode_open = sth_vnode_open,
		.vnode_close = sth_vnode_close,
	},
	{
		.vnode_type = HB_IDU,
		.node_name = "idu_node",
		.vnode_cfg_init = idu_vnode_cfg_init,
		.vnode_open = idu_vnode_open,
		.vnode_close = idu_vnode_close,
	},
	{
		.vnode_type = HB_CODEC,
		.node_name = "codec_node",
		.vnode_cfg_init = codec_vnode_cfg_init,
		.vnode_open = codec_vnode_open,
		.vnode_close = codec_vnode_close,
	},
};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
osal_static hb_vnode_type g_support_vnode[] = {
	HB_VIN,
	HB_ISP,
	HB_YNR,
	HB_PYM,
	HB_GDC,
	HB_STITCH,
	HB_CODEC,
	HB_IDU,
};

hobot_status codec_vnode_get_channel_idx_jx(hbn_vnode_handle_t vnode_fd, int32_t encoder, int32_t *channel_idx)
{
	return codec_vnode_get_channel_idx(vnode_fd, encoder, channel_idx);
}

uint32_t vpf_get_support_list(hb_vnode_type **type_list)
{
	uint32_t size = 0;

	*type_list = g_support_vnode;
	size = (uint32_t)sizeof(g_support_vnode) / (uint32_t)sizeof(hb_vnode_type);

	return size;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t vpf_get_module_list(vnode_module_t **module_list)
{
	uint32_t size = 0;

	*module_list = g_vnode_mod;
	size = (uint32_t)sizeof(g_vnode_mod) / (uint32_t)sizeof(vnode_module_t);

	return size;
}
/**
 * @NO{S09E05C02U}
 * @ASIL{B}
 * @brief convert vnode type to vnode id
 *
 * @param[in] hb_vnode_type vnode_type:vnode type
 * @param[in] uint32_t hw_id:vnode hw id

 * @param[out] hbn_vflow_handle_t *vflow_fd: vflow fd
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t vnode_type_cov_module_id(hb_vnode_type vnode_type)
{
	int32_t module_id = 0;

	switch (vnode_type) {
	case HB_VIN:
		module_id = (int32_t)VIN_MODULE;
		break;
	case HB_ISP:
		module_id = (int32_t)ISP_MODULE;
		break;
	case HB_YNR:
		module_id = (int32_t)YNR_MODULE;
		break;
	case HB_PYM:
		module_id = (int32_t)PYM_MODULE;
		break;
	case HB_GDC:
		module_id = (int32_t)GDC_MODULE;
		break;
	case HB_STITCH:
		module_id = (int32_t)STH_MODULE;
		break;
	case HB_CODEC:
		module_id = (int32_t)CODEC_MODULE;
		break;
	case HB_IDU:
		module_id = (int32_t)IDU_MODULE;
		break;
	default:
		vpf_err("not support vnode type(%d)\n", vnode_type);
		break;
	}

	return module_id;
}

int32_t vpf_init_ip_version(int32_t flow_fd)
{
	int32_t ret = 0;
	uint32_t len;
	len = (uint32_t)strlen(g_cam_ip_info.chip_name);
	if (len == 0u) {
		ret = vpf_ioc_get_sys_info(flow_fd, &g_cam_ip_info, sizeof(g_cam_ip_info));
		if (ret < 0 ) {
			vpf_err("get sys info failed");
		} else if (ret == 1) {
			vpf_warn("no sys info: use J6E as default");
			(void)snprintf(g_cam_ip_info.chip_name, 8, "J6E");
		} else {
			vpf_log("get sys info success");
		}
	}
	vpf_log("SOC chip name: %s", g_cam_ip_info.chip_name);
	return ret;
}

uint32_t vpf_get_ip_version(hb_vnode_type vnode_type, uint32_t hw_id)
{
	if (hw_id >= MAX_HW_ID)
		return 0;

	return g_cam_ip_info.ip_version[hw_id][vnode_type_cov_module_id(vnode_type)];
}