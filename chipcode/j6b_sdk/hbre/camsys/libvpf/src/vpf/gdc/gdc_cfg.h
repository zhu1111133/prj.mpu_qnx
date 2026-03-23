//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file: hbn_gdc_cfg_interface.h
 * @
 * @NO{S090E03C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef __HBN_GDC_CFG_INTERFACE_H__
#define __HBN_GDC_CFG_INTERFACE_H__

#include <stdint.h>
#include "hb_gdc_cfg.h"

/**
 * @struct gdc_cfg_s
 * @brief gdc cfg parameters.
 * @NO{S09E03C02}
 */
typedef struct gdc_cfg_s {
    /**
    * @var gdc_cfg_s::input_width
    * gdc input width resolution parameters.
    * range:N/A; default: N/A
    */
    uint32_t input_width;
    /**
    * @var gdc_cfg_s::input_height
    * gdc input height resolution parameters.
    * range:N/A; default: N/A
    */
    uint32_t input_height;
    /**
    * @var gdc_cfg_s::output_width
    * gdc output width resolution parameters.
    * range:N/A; default: N/A
    */
    uint32_t output_width;
    /**
    * @var gdc_cfg_s::output_height
    * gdc output height resolution parameters.
    * range:N/A; default: N/A
    */
    uint32_t output_height;
    /**
    * @var gdc_cfg_s::buf_num
    * gdc out buffer number parameters.
    * range:N/A; default: N/A
    */
    uint32_t buf_num;
    /**
    * @var gdc_cfg_s::fb_buf_num
    * gdc feedback buffer number parameters.
    * range:N/A; default: N/A
    */
    uint32_t fb_buf_num;
    /**
    * @var gdc_cfg_s::timeout
    * timeout(milliseconds) period for waiting for output buffer.
    * range:N/A; default: N/A
    */
    uint32_t time_out;
    /**
    * @var gdc_cfg_s::in_buf_noclean
    * gdc input buffer not clean parameters.
    * range:N/A; default: N/A
    */
    uint32_t in_buf_noclean;
    /**
    * @var gdc_cfg_s::in_buf_noncached
    * gdc input buffer not cached parameters.
    * range:N/A; default: N/A
    */
    uint32_t in_buf_noncached;
    /**
    * @var gdc_cfg_s::out_buf_noinvalid
    * gdc output buffer not invalid parameters.
    * range:N/A; default: N/A
    */
    uint32_t out_buf_noinvalid;
    /**
    * @var gdc_cfg_s::out_buf_noncached
    * gdc output buffer not cached parameters.
    * range:N/A; default: N/A
    */
    uint32_t out_buf_noncached;
    /**
    * @var gdc_cfg_s::gdc_pipeline
    * gdc pipline parameters.
    * range:N/A; default: N/A
    */
    uint32_t gdc_pipeline;
    /**
    * @var gdc_cfg_s::hw_id
    * gdc pipline parameters.
    * range:N/A; default: N/A
    */
	uint32_t hw_id;
    /**
    * @var gdc_cfg_s::format
    * it define pixel bit witdh of y plane(0->8bit, 1->10bit, 2->12bit).
    * range:0/1/2; default: 0
    */
	uint32_t format;
} gdc_cfg_t;

#define GDC_MIN_WIDTH 96u
#define GDC_MIN_HEIGHT 96u
#define GDC_MAX_WIDTH 3840u
#define GDC_MAX_HEIGHT 2160u

#define GDC_DIVIDE_2 2u
#define GDC_MAX_BUF 32u
#define GDC_ALIGN_16 16u
#define GDC_MAX_HW_ID (1u)
#define GDC_SIGIB_Y8_UV88_FORMAT 0u
#define GDC_SIGIB_Y10_UV88_FORMAT 1u
#define GDC_SIGIB_Y12_UV88_FORMAT 2u

extern int32_t gdc_node_parser_config(const void *root, gdc_cfg_t *cfg);

#endif
