/**
 * @file: vio_pm_api.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef VIO_RESOURCE_API_H
#define VIO_RESOURCE_API_H

#include "vio_node_api_os.h"

#define MAX_CAM_APB_FREQ	307200000
#define MAX_CAM_SYS_FREQ	648000000
#define MAX_CIM_DMA_FREQ	768000000

#define SOFT_PRST 0x1u
#define SOFT_VRST 0x2u
#define SOFT_ARST 0x4u
#define SOFT_RST_ALL 0xfu

enum J5_RST_ID {
	CIM_DMA_RST,
	ERM_RST,
	CMM_RST,
	IAR1_RST,
	IAR0_RST,
	CIM_RST,
	DVP_RST,
	MIPI_TX1_RST,
	MIPI_TX0_RST,
	MIPI_RX3_RST,
	MIPI_RX2_RST,
	MIPI_RX1_RST,
	MIPI_RX0_RST,
	STL_RST,
	GDC_RST,
	PYM2_RST,
	PYM1_RST,
	ISP1_RST,
	IPE1_RST,
	PYM0_RST,
	ISP0_RST,
	IPE0_RST,
};

#define VIN_MODULE 0u
#define ISP_MODULE 1u
#define YNR_MODULE 2u
#define PYM_MODULE 3u
#define GDC_MODULE 4u
#define STH_MODULE 5u
#define CODEC_MODULE 6u
#define DPU_MODULE 7u
#define MODULE_NUM 8u

struct camsys_ip_info {
	s8 chip_name[8];
	u8 ip_version[8][MODULE_NUM]; //0 means no this ip;
};
/**
 * @enum vio_err_type
 * @brief vio error type for recovery.
 * @NO{S09E05C01}
 */
enum vio_err_type {
	VIO_WIDTH_ERR,
	VIO_HEIGHT_ERR,
	VIO_OVERFLOW,
};

char *vio_get_ip_name(u32 module_id);
struct camsys_ip_info *vio_get_camsys_info(void);
s32 vio_clk_enable(const char *name);
s32 vio_clk_disable(const char *name);
s32 vio_set_clk_rate(const char *name, u64 frequency);
u64 vio_get_clk_rate(const char *name);
void vio_reset_module(u32 module_id, u32 cfg);
u32 vio_get_hw_id(u32 alias_id);
u32 vio_get_alias_id(u32 hw_id);

s32 vio_hw_resource_get(struct vio_hw_resource *vresource);
s32 vio_hw_resource_put(struct vio_hw_resource *vresource);
u64 vio_hw_get_clk_gate(u32 module_id, u32 hw_id, const char *name);
s32 vio_reset_control(u32 module_id, u32 hw_id, const char *name);
#endif