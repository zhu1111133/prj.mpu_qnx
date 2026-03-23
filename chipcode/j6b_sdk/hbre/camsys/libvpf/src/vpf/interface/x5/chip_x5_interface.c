//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: chip_x5_interface.c
 * @
 * @NO{S09E05C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#include <stdio.h>
#include "vpf_log.h"
#include "interface/chip_module_interface.h"
#include "vin_vnode.h"
#include "isp_vnode.h"
#include "vse_vnode.h"
#include "n2d_vnode.h"

#define VIN_RB_MODULE 0u
#define ISP_RB_MODULE 1u
#define VSE_MODULE 2u
#define N2D_MODULE 3u
#define MODULE_NUM 4u

osal_static vnode_module_t g_vnode_mod[HB_VNODE_TYPE_MAX] = {
	{
		.vnode_type = HB_VIN_RB,
		.node_name = "vin_rb_node",
		.vnode_cfg_init = vin_vnode_cfg_init,
		.vnode_open = vin_vnode_open,
		.vnode_close = vin_vnode_close,
	},
	{
		.vnode_type = HB_ISP_RB,
		.node_name = "isp_rb_node",
		.vnode_cfg_init = isp_vnode_cfg_init,
		.vnode_open = isp_vnode_open,
		.vnode_close = isp_vnode_close,
	},
	{
		.vnode_type = HB_VSE,
		.node_name = "vse_node",
		.vnode_cfg_init = vse_vnode_cfg_init,
		.vnode_open = hbn_vse_open,
		.vnode_close = hbn_vse_close,
	},
	{
		.vnode_type = HB_N2D,
		.node_name = "n2d_node",
		.vnode_cfg_init = n2d_vnode_cfg_init,
		.vnode_open = hbn_n2d_open,
		.vnode_close = hbn_n2d_close,
	},
};

osal_static hb_vnode_type g_support_vnode[] = {
	HB_VIN_RB,
	HB_ISP_RB,
	HB_VSE,
	HB_N2D,
};

hobot_status codec_vnode_get_channel_idx_jx(hbn_vnode_handle_t vnode_fd, int32_t encoder, int32_t *channel_idx)
{
	return 0;
}

uint32_t vpf_get_support_list(hb_vnode_type **type_list)
{
	uint32_t size = 0;

	*type_list = g_support_vnode;
	size = sizeof(g_support_vnode) / sizeof(hb_vnode_type);

	return size;
}

uint32_t vpf_get_module_list(vnode_module_t **module_list)
{
	uint32_t size = 0;

	*module_list = g_vnode_mod;
	size = sizeof(g_vnode_mod) / sizeof(vnode_module_t);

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
    case HB_VIN_RB:
        module_id = VIN_RB_MODULE;
        break;
    case HB_ISP_RB:
        module_id = ISP_RB_MODULE;
        break;
    case HB_VSE:
        module_id = VSE_MODULE;
        break;
    case HB_N2D:
        module_id = N2D_MODULE;
        break;
	default:
		vpf_err("not support vnode type(%d)\n", vnode_type);
		break;
	}

	return module_id;
}
