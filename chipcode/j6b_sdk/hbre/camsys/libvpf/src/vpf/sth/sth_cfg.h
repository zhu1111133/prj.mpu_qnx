//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: sth_vnode.h
 * @
 * @NO{S09E04C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef __HBN_STH_CFG_INTERFACE_H__
#define __HBN_STH_CFG_INTERFACE_H__
#include <stdint.h>
#include "hbn_sth_cfg.h"

#define MAX_STH_ICH 4u /**< stitch注册的输入通道数量*/
#define MAX_STH_SRC_GAIN 2047u
#define MAX_STH_MARGIN 127u
#define MAX_VNODE_CTX 5u
#define MAX_STH_ROI_WIDTH (2000u)
#define MAXC_STH_ROI_HEIGHT (2000u)
#define MAX_STH_IMG_WIDTH (3840u)
#define MAX_STH_IMG_HEIGHT (3840u)

typedef struct stitch_cfg {
	uint32_t ctx_id;
	struct stitch_base_attr base_attr; //init_attr
	struct stitch_ch_attr inch_attr[MAX_STH_ICH]; //in channal attr
	struct stitch_ch_attr och_attr; //out channal attr
} stitch_cfg_t;


int32_t sth_cfg_check(struct stitch_base_attr *base_attr, struct stitch_ch_attr *inch_attr,
		      struct stitch_ch_attr *och_attr);
int32_t sth_node_parser_config(const void *root, stitch_cfg_t *sth_cfg);
#endif