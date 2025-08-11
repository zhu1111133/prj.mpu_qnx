/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "acamera_isp_core_settings.h"
#include "acamera_isp_ctx.h"
#include "acamera_logger.h"
#include "acamera_out_format.h"
#include "acamera_out_format_lut_rgb_config.h"
#include "acamera_out_format_lut_yuv_y_config.h"
#include "acamera_out_format_lut_yuv_uv_config.h"
#include "isp_drv.h"

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_OUTPUT_FORMATTER
#else
#define CUR_MOD_NAME LOG_MODULE_OUTPUT_FORMATTER
#endif

/* AXI format configuration:
 * { AXI mode_select, msb align, out formatter mode width, axi data width, h. downsample factor, v. downsample factor }
 */
static const plane_hw_cfg_t axi_mode_data[OUT_FORMAT_AXI_FORMAT_MAX] = {
	[OUT_FORMAT_AXI_FORMAT_DISABLE] = { MODE_SEL_DISABLE, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_R14_LSB] = { MODE_SEL_RGB_R_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_R14_MSB] = { MODE_SEL_RGB_R_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_G14_LSB] = { MODE_SEL_RGB_G_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_G14_MSB] = { MODE_SEL_RGB_G_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_B14_LSB] = { MODE_SEL_RGB_B_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_B14_MSB] = { MODE_SEL_RGB_B_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
#if (ISP_RTL_VERSION_R == 2)
	[OUT_FORMAT_AXI_FORMAT_RGB_RGB24] = { MODE_SEL_RGB32, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_BGR24] = { MODE_SEL_BGR32, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_ARGB32] = { MODE_SEL_RGB32, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_BGRA32] = { MODE_SEL_BGR32, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_RGBA32] = { MODE_SEL_RGB32, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_ABGR32] = { MODE_SEL_BGR32, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
#else
	[OUT_FORMAT_AXI_FORMAT_RGB_RGB24] = { MODE_SEL_RGB32, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_BGR24] = { MODE_SEL_RGB32, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_ARGB32] = { MODE_SEL_RGB32, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_BGRA32] = { MODE_SEL_RGB32, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
#endif
	[OUT_FORMAT_AXI_FORMAT_YUV_Y8] = { MODE_SEL_YUV_Y_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_8, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_Y14_LSB] = { MODE_SEL_YUV_Y_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB] = { MODE_SEL_YUV_Y_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_U8] = { MODE_SEL_YUV_U_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_8, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_U14_LSB] = { MODE_SEL_YUV_U_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_U14_MSB] = { MODE_SEL_YUV_U_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_V8] = { MODE_SEL_YUV_V_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_8, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_V14_LSB] = { MODE_SEL_YUV_V_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_V14_MSB] = { MODE_SEL_YUV_V_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_UV88] = { MODE_SEL_YUV_UV88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED] = { MODE_SEL_YUV_UV88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 2, 2 },
	[OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H] = { MODE_SEL_YUV_YUYV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 2, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_VU88] = { MODE_SEL_YUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_VU88_DOWNSAMPLED] = { MODE_SEL_YUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 2, 2 },
	[OUT_FORMAT_AXI_FORMAT_YUV_VU88_DOWNSAMPLED_H] = { MODE_SEL_YUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 2, 1 },
	[OUT_FORMAT_AXI_FORMAT_S_S8] = { MODE_SEL_SS8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_8, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_S_S14_LSB] = { MODE_SEL_SS_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_S_S14_MSB] = { MODE_SEL_SS_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_HS_H14_LSB] = { MODE_SEL_HS_H_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_HS_H14_MSB] = { MODE_SEL_HS_H_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_HS_S14_LSB] = { MODE_SEL_HS_S_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_HS_S14_MSB] = { MODE_SEL_HS_S_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_HS_HS88] = { MODE_SEL_HS_HS88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_L14] = { MODE_SEL_LUV_L_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_U14_LSB] = { MODE_SEL_LUV_U_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_U14_MSB] = { MODE_SEL_LUV_U_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_V14_LSB] = { MODE_SEL_LUV_V_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_V14_MSB] = { MODE_SEL_LUV_V_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_UV88] = { MODE_SEL_LUV_UV88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_VU88] = { MODE_SEL_LUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_IR_IR8] = { MODE_SEL_SP_SSP2_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_8, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_IR_IR14_LSB] = { MODE_SEL_SP_SSP1_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_IR_IR14_MSB] = { MODE_SEL_SP_SSP1_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW8] = { MODE_SEL_RAW8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_8, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW10_LSB] = { MODE_SEL_RAW10, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW10_MSB] = { MODE_SEL_RAW10, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW10_DENSE] = { MODE_SEL_RAW10, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_10, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW12_LSB] = { MODE_SEL_RAW12, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW12_MSB] = { MODE_SEL_RAW12, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW12_DENSE] = { MODE_SEL_RAW12, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_12, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW16] = { MODE_SEL_RAW16, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW24] = { MODE_SEL_RAW24, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RAW_RAW24_DENSE] = { MODE_SEL_RAW24, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
#if (ISP_RTL_VERSION_R == 2)
	[OUT_FORMAT_AXI_FORMAT_RGB_A2R10G10B10] = { MODE_SEL_RGB_R10G10B10A2, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_R10G10B10A2] = { MODE_SEL_RGB_R10G10B10A2, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_A2B10G10R10] = { MODE_SEL_RGB_B10G10R10A2, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_RGB_B10G10R10A2] = { MODE_SEL_RGB_B10G10R10A2, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_UV1414_MSB] = { MODE_SEL_YUV_UV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_UV1414_LSB] = { MODE_SEL_YUV_UV_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_UV1212_MSB] = { MODE_SEL_YUV_UV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_12, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_VU1414_MSB] = { MODE_SEL_YUV_VU_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_VU1414_LSB] = { MODE_SEL_YUV_VU_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_VU1212_MSB] = { MODE_SEL_YUV_VU_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_12, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_UV1414_MSB] = { MODE_SEL_LUV_UV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_UV1414_LSB] = { MODE_SEL_LUV_UV_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_UV1212_MSB] = { MODE_SEL_LUV_UV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_12, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_VU1414_MSB] = { MODE_SEL_LUV_VU_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_VU1414_LSB] = { MODE_SEL_LUV_VU_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_LUV_VU1212_MSB] = { MODE_SEL_LUV_VU_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_12, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_YUYV_8] = { MODE_SEL_YUV_YUYV8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_YVYU_8] = { MODE_SEL_YUV_YVYU8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_16, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_YUYV_14_LSB] = { MODE_SEL_YUV_YUYV_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_YUYV_10_MSB] = { MODE_SEL_YUV_YUYV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_10, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_YVYU_14_MSB] = { MODE_SEL_YUV_YVYU_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 },
	[OUT_FORMAT_AXI_FORMAT_YUV_YVYU_10_MSB] = { MODE_SEL_YUV_YVYU_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_10, OUT_FORMAT_BUFFER_DATA_WIDTH_32, 1, 1 }
#endif
};

/* Streaming format configuration:
 * { Streaming mode, msb align, out formatter mode width, h. downsample factor, v. downsample factor }
 */
static const plane_hw_cfg_t streaming_mode_data[OUT_FORMAT_STREAMING_FORMAT_MAX] = {
	[OUT_FORMAT_STREAMING_FORMAT_DISABLE] = { MODE_SEL_DISABLE, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_R14_LSB] = { MODE_SEL_RGB_R_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_R14_MSB] = { MODE_SEL_RGB_R_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_R10_MSB] = { MODE_SEL_RGB_R_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_10, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_R8_MSB] = { MODE_SEL_RGB_R_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_G14_MSB] = { MODE_SEL_RGB_G_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_G10_MSB] = { MODE_SEL_RGB_G_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_10, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_G8_MSB] = { MODE_SEL_RGB_G_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_B14_MSB] = { MODE_SEL_RGB_B_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_B10_MSB] = { MODE_SEL_RGB_B_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_10, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_B8_MSB] = { MODE_SEL_RGB_B_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_Y8] = { MODE_SEL_YUV_Y_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_LSB] = { MODE_SEL_YUV_Y_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_MSB] = { MODE_SEL_YUV_Y_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_U8] = { MODE_SEL_YUV_U_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_U14_LSB] = { MODE_SEL_YUV_U_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_U14_MSB] = { MODE_SEL_YUV_U_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_V8] = { MODE_SEL_YUV_V_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_V14_LSB] = { MODE_SEL_YUV_V_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_V14_MSB] = { MODE_SEL_YUV_V_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_UV88] = { MODE_SEL_YUV_UV88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_UV88_DOWNSAMPLED] = { MODE_SEL_YUV_UV88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 2, 2 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_UV88_DOWNSAMPLED_H] = { MODE_SEL_YUV_YUYV_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 2, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_VU88] = { MODE_SEL_YUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_VU88_DOWNSAMPLED] = { MODE_SEL_YUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 2, 2 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_VU88_DOWNSAMPLED_H] = { MODE_SEL_YUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 2, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_S_S8] = { MODE_SEL_SS8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_S_S14_LSB] = { MODE_SEL_SS_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_S_S14_MSB] = { MODE_SEL_SS_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_HS_H14_LSB] = { MODE_SEL_HS_H_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_HS_H14_MSB] = { MODE_SEL_HS_H_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_HS_S14_LSB] = { MODE_SEL_HS_S_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_HS_S14_MSB] = { MODE_SEL_HS_S_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_HS_HS88] = { MODE_SEL_HS_HS88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_L14] = { MODE_SEL_LUV_L_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_U14_LSB] = { MODE_SEL_LUV_U_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_U14_MSB] = { MODE_SEL_LUV_U_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_V14_LSB] = { MODE_SEL_LUV_V_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_V14_MSB] = { MODE_SEL_LUV_V_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_UV88] = { MODE_SEL_LUV_UV88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_LUV_VU88] = { MODE_SEL_LUV_VU88, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_IR_IR8] = { MODE_SEL_SP_SSP2_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_8, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_IR_IR14_LSB] = { MODE_SEL_SP_SSP1_X, MODE_ALIGN_LSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_IR_IR14_MSB] = { MODE_SEL_SP_SSP1_X, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_14, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_RAW_RAW8_MSB] = { MODE_SEL_RAW8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_RAW_RAW10_MSB] = { MODE_SEL_RAW10, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_RAW_RAW12_MSB] = { MODE_SEL_RAW12, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_RAW_RAW16] = { MODE_SEL_RAW16, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_RAW_RAW24] = { MODE_SEL_RAW24, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_RAW_RAW24_DENSE] = { MODE_SEL_RAW24, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_24, 1, 1 },
#if (ISP_RTL_VERSION_R == 2)
	[OUT_FORMAT_STREAMING_FORMAT_YUV_YUYV_8] = { MODE_SEL_YUV_YUYV8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 },
	[OUT_FORMAT_STREAMING_FORMAT_YUV_YVYU_8] = { MODE_SEL_YUV_YVYU8, MODE_ALIGN_MSB, OUT_FORMAT_MODE_WIDTH_NA, OUT_FORMAT_BUFFER_DATA_WIDTH_NA, 1, 1 }
#endif
};

static const plane_hw_cfg_t *get_plane_hw_cfg(uint16_t plane_format, output_formatter_output_type_t type)
{
	if ((type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI) && (plane_format < OUT_FORMAT_AXI_FORMAT_MAX)) {
		return &axi_mode_data[plane_format];
	} else if ((type == OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING) && (plane_format < OUT_FORMAT_STREAMING_FORMAT_MAX)) {
		return &streaming_mode_data[plane_format];
	} else {
		LOG(LOG_ERR, "Error. Incorrect output type: %d or plane format: %d supplied.", type, plane_format);
		return NULL;
	}
}

// Resets AXI/Streaming outputs 1-2-3
inline static void output_formatter_reset_outputs(uint32_t isp_base, output_formatter_output_type_t type)
{
	if (type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI) {
		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_a1_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_mux_a2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_a2_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_a2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_a3_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MSB_ALIGN_DEFAULT);
	} else if (type == OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING) {
		acamera_isp_out_format_mux_1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_1_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_1_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_1_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_1_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_1_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_1_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_mux_2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_2_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_2_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_2_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_2_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_2_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_mux_3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_3_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_3_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_3_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_3_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_3_MSB_ALIGN_DEFAULT);
	} else {
		LOG(LOG_ERR, "Error. Incorrect output type supplied: %d", type);
	}
}

// Disable all output formatter modules (0=enabled, 1=disabled).
// They can then be selectively enabled as required by mode select.
inline static void output_formatter_reset_bypass_registers(uint32_t isp_base)
{
    // LU'V'
    acamera_isp_out_format_clip_luv_bypass_write( isp_base, 1 );
    acamera_isp_out_format_rgb2xyz_bypass_write( isp_base, 1 );
    acamera_isp_out_format_xyz2luv_bypass_write( isp_base, 1 );
    acamera_isp_out_format_lpf_luv_bypass_write( isp_base, 1 );
    acamera_isp_out_format_lut_luv_bypass_write( isp_base, 1 );
    // RGB
    acamera_isp_out_format_clip_rgb_bypass_write( isp_base, 1 );
    acamera_isp_out_format_rgb2rgb_bypass_write( isp_base, 1 );
    acamera_isp_out_format_lut_rgb_bypass_write( isp_base, 1 );
    // YUV
    acamera_isp_out_format_rgb2yuv_bypass_write( isp_base, 1 );
    acamera_isp_out_format_rgb2yuv_sp_bypass_write( isp_base, 1 );
    acamera_isp_out_format_lpf_yuv_bypass_write( isp_base, 1 );
    acamera_isp_out_format_lut_yuv_bypass_write( isp_base, 1 );
    // HS
    acamera_isp_out_format_rgb2ab_bypass_write( isp_base, 1 );
    acamera_isp_out_format_ab2hs_bypass_write( isp_base, 1 );
    acamera_isp_out_format_lpf_ab_bypass_write( isp_base, 1 );

    // S*
    acamera_isp_out_format_rgb2s_bypass_write( isp_base, 1 );

    /* Other defaults */
    acamera_isp_out_format_ir_ms_bypass_write( isp_base, 1 );
}

inline static void output_formatter_init_clipping(uint32_t isp_base, uint16_t output_mode_flags)
{
    if ( output_mode_flags & MODE_FLAG_HAS_LUV ) {
        acamera_isp_out_format_clip1_luv_write( isp_base, OUT_FORMAT_LUV_CLIP );
        acamera_isp_out_format_clip2_luv_write( isp_base, OUT_FORMAT_LUV_CLIP );
        acamera_isp_out_format_clip3_luv_write( isp_base, OUT_FORMAT_LUV_CLIP );
        acamera_isp_out_format_clip4_luv_write( isp_base, OUT_FORMAT_LUV_CLIP );
    }

    if ( output_mode_flags & MODE_FLAG_HAS_RGB ) {
        acamera_isp_out_format_clip1_rgb_write( isp_base, OUT_FORMAT_RGB_CLIP );
        acamera_isp_out_format_clip2_rgb_write( isp_base, OUT_FORMAT_RGB_CLIP );
        acamera_isp_out_format_clip3_rgb_write( isp_base, OUT_FORMAT_RGB_CLIP );
        acamera_isp_out_format_clip4_rgb_write( isp_base, OUT_FORMAT_RGB_CLIP );
        // YUV special mode
        if ( acamera_isp_out_format_rgb2yuv_sp_bypass_read( isp_base ) == 0 ) {
            acamera_isp_out_format_rgb2yuv_sp_clip_write( isp_base, 0x3fff );
        }
    }
}

inline static void output_formatter_init_subsampling( uint32_t isp_base, uint16_t axi_output_mode_flags, uint16_t streaming_output_mode_flags )
{
    uint8_t horizontal, vertical;
    uint16_t mask;

    // LUV
    mask = ( MODE_FLAG_HAS_LUV | MODE_FLAG_HAS_H_DOWNSAMPLING );
    horizontal = ( ( ( axi_output_mode_flags & mask ) == mask ) || ( ( streaming_output_mode_flags & mask ) == mask ) ) ? 1U : 0U;
    mask = ( MODE_FLAG_HAS_LUV | MODE_FLAG_HAS_V_DOWNSAMPLING );
    vertical = ( ( ( axi_output_mode_flags & mask ) == mask ) || ( ( streaming_output_mode_flags & mask ) == mask ) ) ? 1U : 0U;

    if ( horizontal || vertical ) {
        acamera_isp_out_format_lpf_luv_bypass_write( isp_base, 0 );
        acamera_isp_out_format_lpf_luv_enable_horiz_filter_write( isp_base, 1 );
        acamera_isp_out_format_lpf_luv_enable_horiz_downsample_write( isp_base, horizontal );
        acamera_isp_out_format_lpf_luv_enable_vert_downsample_write( isp_base, vertical );
    } else {
        acamera_isp_out_format_lpf_luv_bypass_write( isp_base, 1 );
        acamera_isp_out_format_lpf_luv_enable_horiz_filter_write( isp_base, 0 );
        acamera_isp_out_format_lpf_luv_enable_horiz_downsample_write( isp_base, 0 );
        acamera_isp_out_format_lpf_luv_enable_vert_downsample_write( isp_base, 0 );
    }

    // AB
    mask = ( MODE_FLAG_HAS_AB | MODE_FLAG_HAS_H_DOWNSAMPLING );
    horizontal = ( ( ( axi_output_mode_flags & mask ) == mask ) || ( ( streaming_output_mode_flags & mask ) == mask ) ) ? 1U : 0U;
    mask = ( MODE_FLAG_HAS_AB | MODE_FLAG_HAS_V_DOWNSAMPLING );
    vertical = ( ( ( axi_output_mode_flags & mask ) == mask ) || ( ( streaming_output_mode_flags & mask ) == mask ) ) ? 1U : 0U;

    if ( horizontal || vertical ) {
        acamera_isp_out_format_lpf_ab_bypass_write( isp_base, 0 );
        acamera_isp_out_format_lpf_ab_enable_horiz_filter_write( isp_base, 1 );
        acamera_isp_out_format_lpf_ab_enable_horiz_downsample_write( isp_base, horizontal );
        acamera_isp_out_format_lpf_ab_enable_vert_downsample_write( isp_base, vertical );
    } else {
        acamera_isp_out_format_lpf_ab_bypass_write( isp_base, 1 );
        acamera_isp_out_format_lpf_ab_enable_horiz_filter_write( isp_base, 0 );
        acamera_isp_out_format_lpf_ab_enable_horiz_downsample_write( isp_base, 0 );
        acamera_isp_out_format_lpf_ab_enable_vert_downsample_write( isp_base, 0 );
    }

    // YUV
    mask = ( MODE_FLAG_HAS_YUV | MODE_FLAG_HAS_H_DOWNSAMPLING );
    horizontal = ( ( ( axi_output_mode_flags & mask ) == mask ) || ( ( streaming_output_mode_flags & mask ) == mask ) ) ? 1U : 0U;
    mask = ( MODE_FLAG_HAS_YUV | MODE_FLAG_HAS_V_DOWNSAMPLING );
    vertical = ( ( ( axi_output_mode_flags & mask ) == mask ) || ( ( streaming_output_mode_flags & mask ) == mask ) ) ? 1U : 0U;

    if ( horizontal || vertical ) {
        acamera_isp_out_format_lpf_yuv_bypass_write( isp_base, 0 );
        acamera_isp_out_format_lpf_yuv_enable_horiz_downsample_write( isp_base, horizontal );
#ifdef ACAMERA_ISP_OUT_FORMAT_LPF_YUV_ENABLE_VERT_DOWNSAMPLE_DEFAULT
        acamera_isp_out_format_lpf_yuv_enable_horiz_filter_write( isp_base, 1 );
        acamera_isp_out_format_lpf_yuv_enable_vert_downsample_write( isp_base, vertical );
#endif
    } else {
        acamera_isp_out_format_lpf_yuv_bypass_write( isp_base, 1 );
        acamera_isp_out_format_lpf_yuv_enable_horiz_downsample_write( isp_base, 0 );
#ifdef ACAMERA_ISP_OUT_FORMAT_LPF_YUV_ENABLE_VERT_DOWNSAMPLE_DEFAULT
        acamera_isp_out_format_lpf_yuv_enable_horiz_filter_write( isp_base, 0 );
        acamera_isp_out_format_lpf_yuv_enable_vert_downsample_write( isp_base, 0 );
#endif
    }
}

static void output_formatter_init_output_planes(output_formatter_cfg_t *cfg, output_formatter_output_type_t type)
{
	uint8_t i;
	output_formatter_output_cfg_t *output_cfg = NULL;

	if (type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI) {
		output_cfg = &cfg->axi;
		output_cfg->output_mode = OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE;
	} else if (type == OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING) {
		output_cfg = &cfg->streaming;
		output_cfg->output_mode = OUT_FORMAT_STREAMING_OUTPUT_MODE_DISABLE;
	} else {
		LOG(LOG_ERR, "Error. Incorrect output type supplied: %d", type);
		return;
	}

	output_cfg->num_planes = 0;
	output_cfg->output_mode_flags = 0;

	for (i = 0; i < ISP_MCFE_HWIF_MAX_OUTPUTS; i++) {
		output_cfg->plane[i].hw_cfg.mode_select = MODE_SEL_DISABLE;
		output_cfg->plane[i].hw_cfg.data_width = 0;
		output_cfg->plane[i].hw_cfg.msb_align = MODE_ALIGN_LSB;
		output_cfg->plane[i].hw_cfg.h_subsampling = 1;
		output_cfg->plane[i].hw_cfg.v_subsampling = 1;
		output_cfg->plane[i].output_id = 0;
		output_cfg->plane[i].plane_format = (type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI) ? OUT_FORMAT_AXI_FORMAT_DISABLE : OUT_FORMAT_STREAMING_FORMAT_DISABLE;
	}
}

static void output_formatter_prepare_output_mode_flags(output_formatter_fsm_ptr_t p_fsm, output_formatter_output_type_t type)
{
	int i;
	output_formatter_output_cfg_t *cfg = NULL;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	if (type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI) {
		cfg = &p_fsm->output_formatter_cfg.axi;
	} else if (type == OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING) {
		cfg = &p_fsm->output_formatter_cfg.streaming;
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]Error. Incorrect output type supplied: %d", hw_id, slot_id, type);
		return;
	}

	for (i = 0; i < cfg->num_planes; i++) {
		switch (cfg->plane[i].hw_cfg.mode_select) {
		case MODE_SEL_DISABLE:
			break;
		case MODE_SEL_RGB_R_X:
		case MODE_SEL_RGB_G_X:
		case MODE_SEL_RGB_B_X:
		case MODE_SEL_RGB32: // Same as RGB888
#if (ISP_RTL_VERSION_R == 2)
		case MODE_SEL_BGR32:
		case MODE_SEL_RGB_R10G10B10A2:
		case MODE_SEL_RGB_B10G10R10A2:
#endif
			cfg->output_mode_flags |= MODE_FLAG_HAS_RGB;
			break;
#if (ISP_RTL_VERSION_R == 2)
		case MODE_SEL_YUV_YUYV8: // This mode is intrinsically downsampled, enabling it by default, no buffer width adjustment needed
		case MODE_SEL_YUV_YVYU8: // This mode is intrinsically downsampled, enabling it by default, no buffer width adjustment needed
		case MODE_SEL_YUV_YUYV_X: // This mode is intrinsically downsampled, enabling it by default, no buffer width adjustment needed
		case MODE_SEL_YUV_YVYU_X: // This mode is intrinsically downsampled, enabling it by default, no buffer width adjustment needed
			cfg->output_mode_flags |= (MODE_FLAG_HAS_RGB | MODE_FLAG_HAS_YUV | MODE_FLAG_HAS_H_DOWNSAMPLING); // Set H downsampling
			break;
		case MODE_SEL_YUV_UV_X:
		case MODE_SEL_YUV_VU_X:
#endif
		case MODE_SEL_YUV_Y_X: // Same as Y8
		case MODE_SEL_YUV_U_X: // Same as U8
		case MODE_SEL_YUV_V_X: // Same as V8
		case MODE_SEL_YUV_UV88:
		case MODE_SEL_YUV_VU88:
			cfg->output_mode_flags |= (MODE_FLAG_HAS_RGB | MODE_FLAG_HAS_YUV);
			break;
		case MODE_SEL_SP_SSP1_X:
		case MODE_SEL_SP_SSP2_X:
			break;
		case MODE_SEL_LUV_L_X:
		case MODE_SEL_LUV_U_X:
		case MODE_SEL_LUV_V_X:
		case MODE_SEL_LUV_UV88:
		case MODE_SEL_LUV_VU88:
#if (ISP_RTL_VERSION_R == 2)
		case MODE_SEL_LUV_UV_X:
		case MODE_SEL_LUV_VU_X:
#endif
			cfg->output_mode_flags |= MODE_FLAG_HAS_LUV;
			break;
		case MODE_SEL_SS8:
		case MODE_SEL_SS_X:
			cfg->output_mode_flags |= (MODE_FLAG_HAS_RGB | MODE_FLAG_HAS_S);
			break;
		case MODE_SEL_HS_H_X:
		case MODE_SEL_HS_S_X:
		case MODE_SEL_HS_HS88:
		case MODE_SEL_SH_SH88:
			cfg->output_mode_flags |= (MODE_FLAG_HAS_RGB | MODE_FLAG_HAS_HS | MODE_FLAG_HAS_AB);
			break;
#if (ISP_RTL_VERSION_R != 2)
		case MODE_SEL_UNDEF_1:
			break;
#endif
		case MODE_SEL_RAW10: // Same as Y10
		case MODE_SEL_RAW8:
		case MODE_SEL_RAW12:
		case MODE_SEL_RAW16:
		case MODE_SEL_RAW24:
			cfg->output_mode_flags |= MODE_FLAG_HAS_RAW;
			break;
		case MODE_SEL_UNDEF_2:
			break;
		case MODE_SEL_UNDEF_3:
			break;
		}

		if (cfg->plane[i].hw_cfg.h_subsampling > 1) {
			cfg->output_mode_flags |= MODE_FLAG_HAS_H_DOWNSAMPLING;
		}

		if (cfg->plane[i].hw_cfg.v_subsampling > 1) {
			cfg->output_mode_flags |= MODE_FLAG_HAS_V_DOWNSAMPLING;
		}
	}
}

static void output_formatter_configure_output_modules( output_formatter_fsm_ptr_t p_fsm, uint16_t axi_output_mode_flags, uint16_t streaming_output_mode_flags )
{
    const uint16_t common_output_mode_flags = axi_output_mode_flags | streaming_output_mode_flags;
	const uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);
		return;
	}

	if (common_output_mode_flags & MODE_FLAG_HAS_AB) {
		acamera_isp_out_format_rgb2ab_bypass_write(isp_base, 0);
	}

	if (common_output_mode_flags & MODE_FLAG_HAS_LUV) {
		acamera_isp_out_format_clip_luv_bypass_write(isp_base, 0);
		acamera_isp_out_format_rgb2xyz_bypass_write(isp_base, 0);
		acamera_isp_out_format_xyz2luv_bypass_write(isp_base, 0);
		acamera_isp_out_format_lut_luv_bypass_write(isp_base, 0);
	}

	if (common_output_mode_flags & MODE_FLAG_HAS_RGB) {
#if (ISP_RTL_VERSION_R == 2)
		acamera_isp_pipeline_bypass_color_matrix_write(isp_base, 0);
		acamera_isp_color_matrix_enable_write(isp_base, 1);
		acamera_isp_out_format_lut_rgb_bypass_write(isp_base, 0);

#else
		acamera_isp_out_format_clip_rgb_bypass_write(isp_base, 0);
		acamera_isp_out_format_rgb2rgb_bypass_write(isp_base, 0);
		acamera_isp_out_format_lut_rgb_bypass_write(isp_base, 0);
#endif
	}

	if (common_output_mode_flags & MODE_FLAG_HAS_YUV) {
		acamera_isp_out_format_rgb2yuv_bypass_write(isp_base, 0);
	}

	if (common_output_mode_flags & MODE_FLAG_HAS_HS) {
		acamera_isp_out_format_ab2hs_bypass_write(isp_base, 0);
	}

	/* S* mode */
	if (common_output_mode_flags & MODE_FLAG_HAS_S) {
		acamera_isp_out_format_rgb2s_bypass_write(isp_base, 0);
		acamera_isp_out_format_rgb2s_mode_write(isp_base, 0);
		acamera_isp_out_format_rgb2s_clip_write(isp_base, 255);
	}

    if ( common_output_mode_flags & MODE_FLAG_HAS_RAW ) {
        // acamera_isp_pipeline_isp_raw_bypass_write( isp_base, OUT_FORMAT_RAW_BYPASS_ENABLE );
    }

    if ( common_output_mode_flags & MODE_FLAG_HAS_YUV ) {
        // Max clipping values for inputs
        output_formatter_init_clipping( isp_base, common_output_mode_flags );

        // Low-pass filter and subsampling
        output_formatter_init_subsampling( isp_base, axi_output_mode_flags, streaming_output_mode_flags );

        // Select YUV mode - standard vs special
        if ( acamera_isp_out_format_rgb2yuv_sp_bypass_read( isp_base ) == 0 ) {
            acamera_isp_out_format_sel_yuv_sp_write( isp_base, 1 );
            acamera_isp_out_format_rgb2yuv_sp_mode_write( isp_base, 0x2 ); // Select special mode algorithm.
        } else {
            acamera_isp_out_format_sel_yuv_sp_write( isp_base, 0 ); // Reset to standard mode.
        }
    }
}

static void output_formatter_configure_output_muxes( output_formatter_fsm_ptr_t p_fsm, output_formatter_output_type_t type )
{
    const uint32_t isp_base = ACAMERA_FSM2ICTX_PTR( p_fsm )->settings.isp_base;
    int i;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

    output_formatter_output_cfg_t *cfg = NULL;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);
		return;
	}

    if ( type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI ) {
        cfg = &p_fsm->output_formatter_cfg.axi;
    } else if ( type == OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING ) {
        cfg = &p_fsm->output_formatter_cfg.streaming;
    } else {
        LOG( LOG_ERR, "Error. Incorrect output type supplied: %d", type );
        return;
    }

    for ( i = 0; i < cfg->num_planes; i++ ) {
        if ( type == OUTPUT_FORMATTER_OUTPUT_TYPE_AXI ) {
            switch ( cfg->plane[i].output_id ) {
            case 1:
                acamera_isp_out_format_mux_a1_mode_select_write( isp_base, cfg->plane[i].hw_cfg.mode_select );
#if defined( ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_WIDTH_DEFAULT )
                acamera_isp_out_format_mux_a1_mode_width_write( isp_base, cfg->plane[i].hw_cfg.mode_width );
#endif
                acamera_isp_out_format_mux_a1_msb_align_write( isp_base, cfg->plane[i].hw_cfg.msb_align );
                break;
            case 2:
                acamera_isp_out_format_mux_a2_mode_select_write( isp_base, cfg->plane[i].hw_cfg.mode_select );
#if defined( ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_WIDTH_DEFAULT )
                acamera_isp_out_format_mux_a2_mode_width_write( isp_base, cfg->plane[i].hw_cfg.mode_width );
#endif
                acamera_isp_out_format_mux_a2_msb_align_write( isp_base, cfg->plane[i].hw_cfg.msb_align );
                break;
            case 3:
                acamera_isp_out_format_mux_a3_mode_select_write( isp_base, cfg->plane[i].hw_cfg.mode_select );
#if defined( ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_WIDTH_DEFAULT )
                acamera_isp_out_format_mux_a3_mode_width_write( isp_base, cfg->plane[i].hw_cfg.mode_width );
#endif
                acamera_isp_out_format_mux_a3_msb_align_write( isp_base, cfg->plane[i].hw_cfg.msb_align );
                break;
            default:
                LOG( LOG_ERR, "Unsupported AXI output ID: %d for plane: %d", cfg->plane[i].output_id, i );
                break;
            }
        } else {
            switch ( cfg->plane[i].output_id ) {
            case 1:
                acamera_isp_out_format_mux_1_mode_select_write( isp_base, cfg->plane[i].hw_cfg.mode_select );
#if defined( ACAMERA_ISP_OUT_FORMAT_MUX_1_MODE_WIDTH_DEFAULT )
                acamera_isp_out_format_mux_1_mode_width_write( isp_base, cfg->plane[i].hw_cfg.mode_width );
#endif
                acamera_isp_out_format_mux_1_msb_align_write( isp_base, cfg->plane[i].hw_cfg.msb_align );
                break;
            case 2:
                acamera_isp_out_format_mux_2_mode_select_write( isp_base, cfg->plane[i].hw_cfg.mode_select );
#if defined( ACAMERA_ISP_OUT_FORMAT_MUX_2_MODE_WIDTH_DEFAULT )
                acamera_isp_out_format_mux_2_mode_width_write( isp_base, cfg->plane[i].hw_cfg.mode_width );
#endif
                acamera_isp_out_format_mux_2_msb_align_write( isp_base, cfg->plane[i].hw_cfg.msb_align );
                break;
	    case 3:
		// J donnot user steam output with plane 3
		acamera_isp_out_format_mux_3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_3_MODE_SELECT_DEFAULT);
#if defined(ACAMERA_ISP_OUT_FORMAT_MUX_3_MODE_WIDTH_DEFAULT)
		acamera_isp_out_format_mux_3_mode_width_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_3_MODE_WIDTH_DEFAULT);
#endif
		acamera_isp_out_format_mux_3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_3_MSB_ALIGN_DEFAULT);
		break;

            default:
                LOG( LOG_ERR, "Unsupported Streaming output ID: %d for plane: %d", cfg->plane[i].output_id, i );
                break;
            }
        }
    }

	if ((OUT_FORMAT_AXI_OUTPUT_MODE_RAW8 == cfg->output_mode) && (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode)) {
		cfg->num_planes = 1;
		cfg->plane[0].output_id = 1;
		cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW8;
		cfg->plane[0].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_8;

		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW8);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_MSB);

		acamera_isp_out_format_mux_a2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MSB_ALIGN_DEFAULT);
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_lpf_yuv_bypass_write(isp_base, 0);
	} else if ((OUT_FORMAT_AXI_OUTPUT_MODE_RAW10 == cfg->output_mode) && (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode)) {
		cfg->num_planes = 1;
		cfg->plane[0].output_id = 1;
		cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW10_DENSE;
		cfg->plane[0].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_10;

		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW10);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_MSB);

		acamera_isp_out_format_mux_a2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MSB_ALIGN_DEFAULT);
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_lpf_yuv_bypass_write(isp_base, 0);
	} else if ((OUT_FORMAT_AXI_OUTPUT_MODE_RAW24 == cfg->output_mode) && (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode)) {
		cfg->num_planes = 1;
		cfg->plane[0].output_id = 1;
		cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW24;
		cfg->plane[0].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_24;

		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW24);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_MSB);

		acamera_isp_out_format_mux_a2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MSB_ALIGN_DEFAULT);
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_lpf_yuv_bypass_write(isp_base, 0);
	} else if ((OUT_FORMAT_AXI_OUTPUT_MODE_RAW12 == cfg->output_mode) && (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode)) {
		cfg->num_planes = 1;
		cfg->plane[0].output_id = 1;
		cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_DENSE;
		cfg->plane[0].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_12;

		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW12);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_MSB);

		acamera_isp_out_format_mux_a2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MSB_ALIGN_DEFAULT);
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_lpf_yuv_bypass_write(isp_base, 0);
	} else if ((OUT_FORMAT_AXI_OUTPUT_MODE_RAW16 == cfg->output_mode) && (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode)) {
		cfg->num_planes = 1;
		cfg->plane[0].output_id = 1;
		cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_MSB;
		cfg->plane[0].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_16;

		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW16);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_MSB);

		acamera_isp_out_format_mux_a2_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a2_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MSB_ALIGN_DEFAULT);
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MODE_SELECT_DEFAULT);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A3_MSB_ALIGN_DEFAULT);

		acamera_isp_out_format_lpf_yuv_bypass_write(isp_base, 0);
	} else if (((OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1_RAW12 == cfg->output_mode) || (OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1_RAW16 == cfg->output_mode) ||
		(OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1 == cfg->output_mode) || (OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2_RAW12 == cfg->output_mode) ||
		(OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2_RAW16 == cfg->output_mode) || (OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2 == cfg->output_mode)) ) {

		acamera_isp_out_format_mux_a2_mode_select_write( isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A2_MODE_SELECT_YUVUV88 );
		acamera_isp_out_format_mux_a2_msb_align_write( isp_base, 1u );

	} else {
		//nothing to do
	}

	if (AXI_OUTPUT_MODE_RAW16 == p_isp_ctx->ochn_attr.axi_output_mode) {
		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW16);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_MSB);
	} else if (AXI_OUTPUT_MODE_RAW16_LSB == p_isp_ctx->ochn_attr.axi_output_mode) {
		acamera_isp_out_format_mux_a1_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW12);
		acamera_isp_out_format_mux_a1_mode_width_write( isp_base, OUT_FORMAT_MODE_WIDTH_NA );
		acamera_isp_out_format_mux_a1_msb_align_write(isp_base, MODE_ALIGN_LSB);
	} else if (AXI_OUTPUT_MODE_YUV420_RAW16 == p_isp_ctx->ochn_attr.axi_output_mode || AXI_OUTPUT_MODE_YUV422_RAW16 == p_isp_ctx->ochn_attr.axi_output_mode) {
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW16);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, MODE_ALIGN_MSB);
	} else if (AXI_OUTPUT_MODE_YUV420_RAW16_LSB == p_isp_ctx->ochn_attr.axi_output_mode || AXI_OUTPUT_MODE_YUV422_RAW16_LSB == p_isp_ctx->ochn_attr.axi_output_mode) {
		acamera_isp_out_format_mux_a3_mode_select_write(isp_base, ACAMERA_ISP_OUT_FORMAT_MUX_A1_MODE_SELECT_RAW12);
		acamera_isp_out_format_mux_a3_msb_align_write(isp_base, MODE_ALIGN_LSB);
	} else {
		//nothing to do
	}
}


static int32_t output_formatter_config_axi_format(output_formatter_fsm_ptr_t p_fsm)
{
	int32_t result = 0;
	int i;

	const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	output_formatter_output_cfg_t *cfg = &p_fsm->output_formatter_cfg.axi;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);

		return HB_FAILURE;
	}

	cfg->output_mode = get_context_param(acamera_isp_ctx_ptr, OUTPUT_AXI_MODE_ID_PARAM);

#if ISP_MCFE_HWIF_MAX_OUTPUTS <= 3
	static const uint32_t axi_format_param_ids[] = {
		OUTPUT_AXI1_FORMAT_ID_PARAM,
		OUTPUT_AXI2_FORMAT_ID_PARAM,
		OUTPUT_AXI3_FORMAT_ID_PARAM
	};
#else
#error "Number of OUTPUT_AXI#_FORMAT_ID_PARAM params is less than ISP_MCFE_HWIF_MAX_OUTPUTS"
#endif

	if (cfg->output_mode == OUT_FORMAT_AXI_OUTPUT_MODE_MANUAL) {
		uint32_t cur_plane_format = 0;

		for (i = 0; i < ISP_MCFE_HWIF_MAX_OUTPUTS; i++) {
			if ((cur_plane_format = get_context_param(acamera_isp_ctx_ptr, axi_format_param_ids[i]))) {
				cfg->plane[cfg->num_planes].output_id = i + 1;
				cfg->plane[cfg->num_planes].plane_format = cur_plane_format;
				cfg->num_planes++;
			}
		}
	} else {
		switch (cfg->output_mode) {
		case OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE:
			break;

		// RAW formats
		case OUT_FORMAT_AXI_OUTPUT_MODE_RAW8:
			if (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode) {
				cfg->num_planes = 3;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
			#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
				if (hw_id != ISP_HW1)
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
				else
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#endif
				cfg->plane[2].output_id = 3;
				cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW8;
			} else {
				cfg->num_planes = 1;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW8;
			}
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RAW10:
			if (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode) {
				cfg->num_planes = 3;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
			#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
				if (hw_id != ISP_HW1)
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
				else
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#endif
				cfg->plane[2].output_id = 3;
				cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW10_DENSE;
			} else {
				cfg->num_planes = 1;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW10_DENSE;
			}
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RAW12:
			if (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode) {
				cfg->num_planes = 3;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
			#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
				if (hw_id != ISP_HW1)
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
				else
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#endif
				cfg->plane[2].output_id = 3;
				cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_DENSE;
			} else {
				cfg->num_planes = 1;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_DENSE;
			}
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RAW16:
			if (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode) {
				cfg->num_planes = 3;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
			#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
				if (hw_id != ISP_HW1)
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
				else
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#endif
				cfg->plane[2].output_id = 3;
				cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_MSB;
			} else {
				cfg->num_planes = 1;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_MSB;
			}
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RAW24:
			if (STREAM_OUTPUT_MODE_ENABLE == p_isp_ctx->ochn_attr.stream_output_mode) {
				cfg->num_planes = 3;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
			#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
				cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
				if (hw_id != ISP_HW1)
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
				else
					cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			#endif
				cfg->plane[2].output_id = 3;
				cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW24;
			} else {
				cfg->num_planes = 1;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW24;
			}
			break;

		// LU'V' packed
		case OUT_FORMAT_AXI_OUTPUT_MODE_L14UV88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_UV88;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_L14VU88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_VU88;
			break;

		// LU'V' planar
		case OUT_FORMAT_AXI_OUTPUT_MODE_L14U14V14:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_U14_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_V14_MSB;
			break;

		// RGB planar
		case OUT_FORMAT_AXI_OUTPUT_MODE_R14G14B14:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_R14_LSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_G14_LSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_B14_LSB;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_AXI_OUTPUT_MODE_Y14UV88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y14VU88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_VU88;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8VU88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_VU88;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8VU88_2X1:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_VU88_DOWNSAMPLED_H;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8VU88_2X2:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_VU88_DOWNSAMPLED;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8U8V8:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_U8;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_V8;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y14U14V14_LSB:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_LSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_U14_LSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_V14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y14U14V14_MSB:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_U14_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_V14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_L14MSB_U14LSB_V14LSB:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_U14_LSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_LUV_V14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_IR14LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_IR_IR14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_IR14MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_IR_IR14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_IR8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_IR_IR8;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_R14LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_R14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_R14MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_R14_MSB;
			break;

		// HS packed
		case OUT_FORMAT_AXI_OUTPUT_MODE_HS88:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_HS_HS88;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_H_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_HS_H14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_H_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_HS_H14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_S_14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_HS_S14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_S_14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_HS_S14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_S2_8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_S_S8;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_S2_14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_S_S14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_S2_14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_S_S14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_BGR888:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_BGR24;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RGB888:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_RGB24;
			break;

#if (ISP_RTL_VERSION_R == 2)
		case OUT_FORMAT_AXI_OUTPUT_MODE_RGBA32:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_RGBA32;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_ABGR32:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_ABGR32;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RGB_A2R10G10B10:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_A2R10G10B10;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RGB_R10G10B10A2:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_R10G10B10A2;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RGB_A2B10G10R10:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_A2B10G10R10;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_RGB_B10G10R10A2:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_B10G10R10A2;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_Y14UV1414:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV1414_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_Y14VU1414:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_VU1414_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_YUYV_8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_YUYV_8;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_YVYU_8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_YVYU_8;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_YUYV_14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_YUYV_14_LSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_YUYV_10_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_YUYV_10_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_YVYU_14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_YVYU_14_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_YUV_YVYU_10_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_YVYU_10_MSB;
			break;
#endif
		case OUT_FORMAT_AXI_OUTPUT_MODE_BGRA32:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_BGRA32;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2_RAW12:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_DENSE;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1_RAW12:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_DENSE;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X2_RAW16:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_MSB;
			break;

		case OUT_FORMAT_AXI_OUTPUT_MODE_Y8UV88_2X1_RAW16:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_AXI_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_AXI_FORMAT_RAW_RAW12_MSB;
			break;
		case OUT_FORMAT_AXI_OUTPUT_MODE_ARGB32:
		default:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_AXI_FORMAT_RGB_ARGB32;
			break;
		}

		for (i = 0; i < ISP_MCFE_HWIF_MAX_OUTPUTS; i++) {
			set_context_param(acamera_isp_ctx_ptr, axi_format_param_ids[i], cfg->plane[i].plane_format);
		}
	}

	for (i = 0; i < cfg->num_planes; i++) {
		const plane_hw_cfg_t *plane_hw_cfg = get_plane_hw_cfg(cfg->plane[i].plane_format, OUTPUT_FORMATTER_OUTPUT_TYPE_AXI);
		cfg->plane[i].hw_cfg.mode_select = plane_hw_cfg->mode_select;
		cfg->plane[i].hw_cfg.mode_width = plane_hw_cfg->mode_width;
		cfg->plane[i].hw_cfg.data_width = plane_hw_cfg->data_width;

		if ((AXI_OUTPUT_MODE_RAW16_LSB == p_isp_ctx->ochn_attr.axi_output_mode && 0u == i)
		    || (AXI_OUTPUT_MODE_YUV420_RAW16_LSB == p_isp_ctx->ochn_attr.axi_output_mode && 2u == i)
		    || (AXI_OUTPUT_MODE_YUV422_RAW16_LSB == p_isp_ctx->ochn_attr.axi_output_mode && 2u == i)) {
			cfg->plane[i].hw_cfg.msb_align = MODE_ALIGN_LSB;
		} else {
			cfg->plane[i].hw_cfg.msb_align = plane_hw_cfg->msb_align;
		}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		if (AXI_OUTPUT_MODE_YUV420_10_8_8 == p_isp_ctx->ochn_attr.axi_output_mode && 0u == i) {
			cfg->plane[i].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_16;
			cfg->plane[i].hw_cfg.mode_width = OUT_FORMAT_MODE_WIDTH_10;
		} else if (AXI_OUTPUT_MODE_YUV420_12_8_8 == p_isp_ctx->ochn_attr.axi_output_mode && 0u ==i) {
			cfg->plane[i].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_16;
			cfg->plane[i].hw_cfg.mode_width = OUT_FORMAT_MODE_WIDTH_12;
		}

		if (AXI_OUTPUT_MODE_YUV422_10_8_8 == p_isp_ctx->ochn_attr.axi_output_mode && 0u == i) {
			cfg->plane[i].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_16;
			cfg->plane[i].hw_cfg.mode_width = OUT_FORMAT_MODE_WIDTH_10;
		} else if (AXI_OUTPUT_MODE_YUV422_12_8_8 == p_isp_ctx->ochn_attr.axi_output_mode && 0u ==i) {
			cfg->plane[i].hw_cfg.data_width = OUT_FORMAT_BUFFER_DATA_WIDTH_16;
			cfg->plane[i].hw_cfg.mode_width = OUT_FORMAT_MODE_WIDTH_12;
		}
#endif
		cfg->plane[i].hw_cfg.h_subsampling = plane_hw_cfg->h_subsampling;
		cfg->plane[i].hw_cfg.v_subsampling = plane_hw_cfg->v_subsampling;
	}

	return result;
}

static int32_t output_formatter_config_streaming_format(output_formatter_fsm_ptr_t p_fsm)
{
	int32_t result = 0;
	int i;

	const acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	output_formatter_output_cfg_t *cfg = &p_fsm->output_formatter_cfg.streaming;
	isp_ctx_t *p_isp_ctx = (isp_ctx_t *)HB_NULL;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	p_isp_ctx = isp_drv_get_ctx(hw_id, slot_id);
	if (p_isp_ctx == (isp_ctx_t *)HB_NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]p_isp_ctx is null!\n", hw_id, slot_id);

		return HB_FAILURE;
	}

	cfg->output_mode = get_context_param(acamera_isp_ctx_ptr, OUTPUT_STREAMING_MODE_ID_PARAM);

#if ISP_MCFE_HWIF_MAX_OUTPUTS <= 3
	static const uint32_t streaming_format_param_ids[] = {
		OUTPUT_STREAMING1_FORMAT_ID_PARAM,
		OUTPUT_STREAMING2_FORMAT_ID_PARAM,
		OUTPUT_STREAMING3_FORMAT_ID_PARAM
	};
#else
#error "Number of OUTPUT_STREAMING#_FORMAT_ID_PARAM params is less than ISP_MCFE_HWIF_MAX_OUTPUTS"
#endif

	if (cfg->output_mode == OUT_FORMAT_STREAMING_OUTPUT_MODE_MANUAL) {
		uint32_t cur_plane_format = 0;

		for (i = 0; i < ISP_MCFE_HWIF_MAX_OUTPUTS; i++) {
			if ((cur_plane_format = get_context_param(acamera_isp_ctx_ptr, streaming_format_param_ids[i]))) {
				cfg->plane[cfg->num_planes].output_id = i + 1;
				cfg->plane[cfg->num_planes].plane_format = cur_plane_format;
				cfg->num_planes++;
			}
		}
	} else {
		switch (cfg->output_mode) {
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_DISABLE:
			break;

		// RAW formats
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_RAW8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW8_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_RAW10:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW10_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_RAW12:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW12_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_RAW16:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW16;
			break;

		// LU'V' packed
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_L14UV88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_UV88;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_L14VU88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_VU88;
			break;

		// LU'V' planar
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_L14U14V14:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_U14_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_V14_MSB;
			break;

		// RGB planar
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_R14G14B14:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_R14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_G14_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_B14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_B14G14R14:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_B14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_G14_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_R14_MSB;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y14UV88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_UV88;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y14VU88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_VU88;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_UV88;
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88_2X1:
			if (AXI_OUTPUT_MODE_DISABLE != p_isp_ctx->ochn_attr.axi_output_mode) {
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
				cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_UV88_DOWNSAMPLED_H;
				switch (p_isp_ctx->ochn_attr.axi_output_mode) {
				case AXI_OUTPUT_MODE_RAW8:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW8_MSB;
					break;
				case AXI_OUTPUT_MODE_RAW10:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW10_MSB;
					break;
				case AXI_OUTPUT_MODE_RAW12:
				case AXI_OUTPUT_MODE_YUV422_RAW12:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW12_MSB;
					break;
				case AXI_OUTPUT_MODE_RAW16:
				case AXI_OUTPUT_MODE_RAW16_LSB:
				case AXI_OUTPUT_MODE_YUV422_RAW16:
				case AXI_OUTPUT_MODE_YUV422_RAW16_LSB:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW16;
					break;
				case AXI_OUTPUT_MODE_RAW24:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW24;
					break;
				default:
					cfg->num_planes = 2;
					break;
				}
			} else {
				cfg->num_planes = 2;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
				cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_UV88_DOWNSAMPLED_H;
			}
			break;

		// YUV - planar Y, packed UV
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8UV88_2X2:
			if (AXI_OUTPUT_MODE_DISABLE != p_isp_ctx->ochn_attr.axi_output_mode) {
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
				cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_UV88_DOWNSAMPLED;
				switch (p_isp_ctx->ochn_attr.axi_output_mode) {
				case AXI_OUTPUT_MODE_RAW8:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW8_MSB;
					break;
				case AXI_OUTPUT_MODE_RAW10:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW10_MSB;
					break;
				case AXI_OUTPUT_MODE_RAW12:
				case AXI_OUTPUT_MODE_YUV420_RAW12:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW12_MSB;
					break;
				case AXI_OUTPUT_MODE_RAW16:
				case AXI_OUTPUT_MODE_RAW16_LSB:
				case AXI_OUTPUT_MODE_YUV420_RAW16:
				case AXI_OUTPUT_MODE_YUV420_RAW16_LSB:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW16;
					break;
				case AXI_OUTPUT_MODE_RAW24:
					cfg->num_planes = 3;
					cfg->plane[2].output_id = 3;
					cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_RAW_RAW24;
					break;
				default:
					cfg->num_planes = 2;
					break;
				}
			} else {
				cfg->num_planes = 2;
				cfg->plane[0].output_id = 1;
				cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
				cfg->plane[1].output_id = 2;
				cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_UV88_DOWNSAMPLED;
			}
			break;
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8VU88:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_VU88;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8VU88_2X1:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_VU88_DOWNSAMPLED_H;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8VU88_2X2:
			cfg->num_planes = 2;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_VU88_DOWNSAMPLED;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8U8V8:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_U8;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_V8;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y14U14V14_LSB:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_LSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_U14_LSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_V14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y14U14V14_MSB:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_U14_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_V14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_Y8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_Y8;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_L14MSB_U14LSB_V14LSB:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_L14;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_U14_LSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_LUV_V14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_IR14LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_IR_IR14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_IR14MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_IR_IR14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_IR8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_IR_IR8;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_R14LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_R14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_R14MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_R14_MSB;
			break;

		// HS packed
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_HS88:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_HS_HS88;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_H_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_HS_H14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_H_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_HS_H14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_S_14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_HS_S14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_S_14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_HS_S14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_S2_8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_S_S8;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_S2_14_LSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_S_S14_LSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_S2_14_MSB:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_S_S14_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_B8G8R8:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_B8_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_G8_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_R8_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_B10G10R10:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_B10_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_G10_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_R10_MSB;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_R10G10B10:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_R10_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_G10_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_B10_MSB;
			break;

#if (ISP_RTL_VERSION_R == 2)
		case OUT_FORMAT_STREAMING_OUTPUT_MODE_YUV_YUYV_8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_YUYV_8;
			break;

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_YUV_YVYU_8:
			cfg->num_planes = 1;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_YUV_YVYU_8;
			break;
#endif

		case OUT_FORMAT_STREAMING_OUTPUT_MODE_R8G8B8:
		default:
			cfg->num_planes = 3;
			cfg->plane[0].output_id = 1;
			cfg->plane[0].plane_format = OUT_FORMAT_STREAMING_FORMAT_R8_MSB;
			cfg->plane[1].output_id = 2;
			cfg->plane[1].plane_format = OUT_FORMAT_STREAMING_FORMAT_G8_MSB;
			cfg->plane[2].output_id = 3;
			cfg->plane[2].plane_format = OUT_FORMAT_STREAMING_FORMAT_B8_MSB;
			break;
		}

		for (i = 0; i < ISP_MCFE_HWIF_MAX_OUTPUTS; i++) {
			set_context_param(acamera_isp_ctx_ptr, streaming_format_param_ids[i], cfg->plane[i].plane_format);
		}
	}

	for (i = 0; i < cfg->num_planes; i++) {
		const plane_hw_cfg_t *plane_hw_cfg = get_plane_hw_cfg(cfg->plane[i].plane_format, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING);
		cfg->plane[i].hw_cfg.mode_select = plane_hw_cfg->mode_select;
		cfg->plane[i].hw_cfg.mode_width = plane_hw_cfg->mode_width;
		cfg->plane[i].hw_cfg.data_width = plane_hw_cfg->data_width;
		cfg->plane[i].hw_cfg.msb_align = plane_hw_cfg->msb_align;
		cfg->plane[i].hw_cfg.h_subsampling = plane_hw_cfg->h_subsampling;
		cfg->plane[i].hw_cfg.v_subsampling = plane_hw_cfg->v_subsampling;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		if (0u == i) {
			cfg->plane[i].hw_cfg.mode_width = OUT_FORMAT_MODE_WIDTH_12;
		}
#endif
	}

	return result;
}

static void output_formatter_config_formats(output_formatter_fsm_ptr_t p_fsm)
{
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr = ACAMERA_FSM2ICTX_PTR(p_fsm);
	output_formatter_output_cfg_t *axi = &p_fsm->output_formatter_cfg.axi;
	output_formatter_output_cfg_t *streaming = &p_fsm->output_formatter_cfg.streaming;
	const uint32_t isp_base = acamera_isp_ctx_ptr->settings.isp_base;
	uint32_t hw_id = (int)ACAMERA_FSM2ICTX_PTR(p_fsm)->hw_id;
	uint32_t slot_id = ACAMERA_FSM_GET_FW_ID(p_fsm);

	// Reset to default state - clears registers that keep previous value on reset.
	acamera_isp_pipeline_isp_raw_bypass_write(isp_base, OUT_FORMAT_RAW_BYPASS_DISABLE);
	output_formatter_reset_bypass_registers(isp_base);

	output_formatter_reset_outputs(isp_base, OUTPUT_FORMATTER_OUTPUT_TYPE_AXI);
	output_formatter_reset_outputs(isp_base, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING);

	output_formatter_init_output_planes(&p_fsm->output_formatter_cfg, OUTPUT_FORMATTER_OUTPUT_TYPE_AXI);
	output_formatter_init_output_planes(&p_fsm->output_formatter_cfg, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING);

	output_formatter_config_axi_format(p_fsm);
	output_formatter_config_streaming_format(p_fsm);

	// Process plane configuration and prepare output mode flags for output pipeline configuration
	output_formatter_prepare_output_mode_flags(p_fsm, OUTPUT_FORMATTER_OUTPUT_TYPE_AXI);
	output_formatter_prepare_output_mode_flags(p_fsm, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING);

    // In case the same output format mode is selected for AXI and streaming output, check for subsampling settings conflicts
    // AXI has a higher priority so we reset streaming configuration in case of conflict
    // Format flags currently supporting subsampling:
    //  - MODE_FLAG_HAS_YUV
    //  - MODE_FLAG_HAS_LUV
    //  - MODE_FLAG_HAS_AB
    if ( ( axi->output_mode_flags & streaming->output_mode_flags & ( MODE_FLAG_HAS_YUV | MODE_FLAG_HAS_LUV | MODE_FLAG_HAS_AB ) ) &&
         ( ( axi->output_mode_flags ^ streaming->output_mode_flags ) & ( MODE_FLAG_HAS_H_DOWNSAMPLING | MODE_FLAG_HAS_V_DOWNSAMPLING ) ) ) {
		LOG(LOG_WARNING, "[hw%d][slot%d]Output formatter AXI configuration (0x%x) conflicts with Streaming configuration (0x%x). Streaming configuration will be discarded.",
		    hw_id, slot_id, axi->output_mode_flags, streaming->output_mode_flags);

        output_formatter_init_output_planes( &p_fsm->output_formatter_cfg, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING );
        override_context_param( acamera_isp_ctx_ptr, OUTPUT_STREAMING_MODE_ID_PARAM, OUT_FORMAT_STREAMING_OUTPUT_MODE_DISABLE );
        output_formatter_config_streaming_format( p_fsm );
        output_formatter_prepare_output_mode_flags( p_fsm, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING );
    }

    output_formatter_configure_output_modules( p_fsm, axi->output_mode_flags, streaming->output_mode_flags );
    output_formatter_configure_output_muxes( p_fsm, OUTPUT_FORMATTER_OUTPUT_TYPE_AXI );
    output_formatter_configure_output_muxes( p_fsm, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING );
}

static void output_formatter_rgb_lut_reload(output_formatter_fsm_ptr_t p_fsm)
{
	const uint32_t *gamma_lut = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA);
	const uint32_t gamma_lut_len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_GAMMA);

	uint32_t i;
	for (i = 0; i < (gamma_lut_len - 1); i++) {
		acamera_out_format_lut_rgb_array_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, gamma_lut[i]);
	}

	acamera_isp_out_format_lut_rgb_mem_data_r_last_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, gamma_lut[gamma_lut_len - 1]);
}

static void output_formatter_yuv_lut_reload(output_formatter_fsm_ptr_t p_fsm)
{
    uint32_t i;
    /* enable control y lut & uv lut */
    const uint32_t *yuv_lut_y = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_OUTPUT_YUV_Y_LUT);
    const uint32_t *yuv_lut_uv = calib_mgr_u32_lut_get(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_OUTPUT_YUV_UV_LUT);
    const uint32_t yuv_lut_y_len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_OUTPUT_YUV_Y_LUT);
    const uint32_t yuv_lut_uv_len = calib_mgr_lut_len(ACAMERA_FSM2CM_PTR(p_fsm), CALIBRATION_OUTPUT_YUV_UV_LUT);

    if ((yuv_lut_y_len != ((ACAMERA_OUT_FORMAT_LUT_RGB_SIZE >> 2) + 1))
		    || (yuv_lut_uv_len != ((ACAMERA_OUT_FORMAT_LUT_RGB_SIZE >> 2) + 1))) {
            LOG(LOG_INFO, "yuv_lut_y or uv calibration should be %d, but now y is  %d, uv is %d",
			    ((ACAMERA_OUT_FORMAT_LUT_RGB_SIZE >> 2) + 1), yuv_lut_y_len, yuv_lut_uv_len);

	    acamera_isp_out_format_lut_yuv_bypass_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
	    acamera_isp_out_format_lut_yuv_y_bypass_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 1);
	    return;
    }

    if (acamera_isp_out_format_rgb2yuv_bypass_read(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base) == 0) {
	acamera_isp_out_format_lut_yuv_bypass_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 0);
	acamera_isp_out_format_lut_yuv_y_bypass_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, 0);
	// update lut y
	for (i = 0; i < yuv_lut_y_len - 1; i++) {
		acamera_out_format_lut_yuv_y_array_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, yuv_lut_y[i]);
	}
	acamera_isp_out_format_lut_yuv_mem_data_r_last_y_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, yuv_lut_y[yuv_lut_y_len - 1]);

	// update lut uv
	for (i = 0; i < yuv_lut_uv_len - 1; i++) {
		acamera_out_format_lut_yuv_uv_array_data_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, i, yuv_lut_uv[i]);
	}
	acamera_isp_out_format_lut_yuv_mem_data_r_last_u_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, yuv_lut_uv[yuv_lut_uv_len - 1]);
	acamera_isp_out_format_lut_yuv_mem_data_r_last_v_write(ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base, yuv_lut_uv[yuv_lut_uv_len - 1]);
    }
}

/**
 *   @brief     Initialise output formatter.
 *
 *   @param     p_fsm Pointer to FSM private data
 *
 *   @details   Initialise output formatter to default settings.
 */
void output_formatter_init(output_formatter_fsm_ptr_t p_fsm)
{
	const uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	output_formatter_config_formats(p_fsm);

	acamera_isp_pipeline_bypass_out_format_write(isp_base, 0);
}

/**
 *   @brief     Configure output formatter.
 *
 *   @param     p_fsm Pointer to FSM private data
 *
 *   @details   Configure output formatter on <fsm_config> event.
 */
void output_formatter_config(output_formatter_fsm_ptr_t p_fsm)
{
	output_formatter_config_formats(p_fsm);
}

/**
 *   @brief     Reload static calibration LUTs.
 *
 *   @param     p_fsm Pointer to FSM private data
 *
 *   @details   Reload static calibration lookup tables.
 */
void output_formatter_reload_calibration(output_formatter_fsm_ptr_t p_fsm)
{
	output_formatter_rgb_lut_reload(p_fsm);
	output_formatter_yuv_lut_reload(p_fsm);
}

/**
 *   @brief     Deinitialize output formatter.
 *
 *   @param     p_fsm Pointer to FSM private data
 *
 *   @details   Deinitialize output formatter.
 */
void output_formatter_deinit(output_formatter_fsm_ptr_t p_fsm)
{
	const uint32_t isp_base = ACAMERA_FSM2ICTX_PTR(p_fsm)->settings.isp_base;

	output_formatter_reset_outputs(isp_base, OUTPUT_FORMATTER_OUTPUT_TYPE_AXI);
	output_formatter_reset_outputs(isp_base, OUTPUT_FORMATTER_OUTPUT_TYPE_STREAMING);

	acamera_isp_pipeline_bypass_out_format_write(isp_base, 1);
}
