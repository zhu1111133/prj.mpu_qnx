/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * called by DRM Core callbacks
 * @file hb_dc.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#include <linux/component.h>
#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/media-bus-format.h>
#include <linux/err.h>
#include <linux/types.h>
#include <linux/bits.h>
#include <linux/version.h>
#include <linux/pm_runtime.h>
#include <linux/pm.h>

#include <drm/drm_framebuffer.h>
#include <drm/drm_atomic.h>
#include <drm/drm_atomic_helper.h>
#include <drm/hb_drm.h>
#include <drm/drm_crtc.h>
#include <drm/drm_print.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 5, 0)
#include <drm/drm_fourcc.h>
#include <drm/drm_vblank.h>
#endif

#include "hb_idu_type.h"
#include "hb_idu_crtc.h"
#include "hb_ide_drv.h"
#include "hb_idu_writeback.h"
#include "hb_idu_fb.h"
#include "hb_idu_drv.h"

static void print_drm_format(u32 format) {
	char format_str[5];

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	format_str[0] = format & 0xffU;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	format_str[1] = (format >> 8) & 0xffU;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	format_str[2] = (format >> 16) & 0xffU;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	format_str[3] = (format >> 24) & 0xffU;
	format_str[4] = '\0';

	IDU_INFO("DRM Format: %s\n", format_str);
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static inline uint32_t update_format(uint32_t format)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	uint32_t img_fmt = FORMAT_MAX_NUM;

	// RGB format
	switch (format) {
		case DRM_FORMAT_R8:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_8BPP;
			break;
		case DRM_FORMAT_RGB565:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_RGB565;
			break;
		case DRM_FORMAT_RGB888:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_RGB888UP;
			break;
		case DRM_FORMAT_XRGB8888:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_ARGB8888;
			break;
		case DRM_FORMAT_ARGB8888:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_ARGB8888;
			break;
		case DRM_FORMAT_RGBA8888:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_RGBA8888;
			break;

		// YUV format
		case DRM_FORMAT_UYVY:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422_UYVY;
			break;
		case DRM_FORMAT_VYUY:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422_VYUY;
			break;
		case DRM_FORMAT_YUYV:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422_YUYV;
			break;
		case DRM_FORMAT_YVYU:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422_YVYU;
			break;
		case DRM_FORMAT_NV16:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422SP_UV;
			break;
		case DRM_FORMAT_NV61:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422SP_VU;
			break;
		case DRM_FORMAT_NV12:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV420SP_UV;
			break;
		case DRM_FORMAT_NV21:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV420SP_VU;
			break;
		case DRM_FORMAT_YUV422:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422P_UV;
			break;
		case DRM_FORMAT_YVU422:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV422P_VU;
			break;
		case DRM_FORMAT_YUV420:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV420P_UV;
			break;
		case DRM_FORMAT_YVU420:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			img_fmt = FORMAT_YUV420P_VU;
			break;
		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			DRM_ERROR("No match format[%d]\n", format);
			print_drm_format(format);
			break;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return img_fmt;
}

static inline uint32_t to_hb_rotation(uint32_t rotation)
{
	uint8_t rot = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	switch (rotation & (uint32_t)DRM_MODE_REFLECT_MASK) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DRM_MODE_REFLECT_X:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			rot = FLIP_X;
			break;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DRM_MODE_REFLECT_Y:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			rot = FLIP_Y;
			break;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		case DRM_MODE_REFLECT_X | DRM_MODE_REFLECT_Y:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			rot = FLIP_XY;
			break;
		default:
			rot = 0;
			break;
	}

	return rot;
}

static inline enum dc_hw_yuv_color_space to_hb_yuv_color_space(enum drm_color_encoding color_space)
{
	enum dc_hw_yuv_color_space colorspace;

	switch (color_space) {
		case DRM_COLOR_YCBCR_BT601:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			colorspace = COLOR_SPACE_601;
			break;
		case DRM_COLOR_YCBCR_BT709:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			colorspace = COLOR_SPACE_709;
			break;
		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			colorspace = COLOR_SPACE_601;
			break;
	}

	return colorspace;
}

static inline uint32_t to_hb_display_id(struct hb_dc *dc, struct drm_crtc *crtc)
{
	uint32_t index = drm_crtc_index(crtc);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	DRM_DEV_DEBUG_DRIVER(crtc->dev->dev, "Find idu index %d.\n", index);

	return index;
}

static int32_t dc_deinit(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);

	dc_hw_deinit(dc->port);

	return 0;
}

static int32_t dc_init(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct dc_hw *hw;
	int32_t ret;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dc->first_frame = true;

	ret = dc_hw_init(dc->port);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Failed to init DC HW.[%d]\n", ret);
		return ret;
	}
	hw = dc_hw_get_hw_data(dc->port);
	if (IS_ERR_OR_NULL(hw)) {
		DRM_DEV_ERROR(dev, "Failed to get DC HW.[%d]\n", ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(hw);
	}
	dc->info = hw->info;

	return 0;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief
*
* @param[in] hw:
* @param[in] id:
* @param[in] blob:
*
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static void update_display_bchs(struct hb_dc *dc, uint32_t id,
				struct hb_crtc_state *crtc_state)
{
	struct drm_hb_bchs *data;
	struct idu_bchs_cfg bchs;
	int32_t ret = 0;

	if (crtc_state->bchs != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		data = crtc_state->bchs->data;
		memcpy((struct drm_hb_bchs *)&bchs, data, sizeof(*data));
		ret = dc_hw_update_display_bchs(dc->hw, &bchs);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update display bchs config failed\n");
		}
	}


	return ;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief update dither property
*
* @param[in] hw: record dither configuration
* @param[in] id: idu id, 0 idu0, 1 idu1
* @param[in] blob:
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static void update_display_dither(struct hb_dc *dc, uint32_t id,
				  struct hb_crtc_state *crtc_state)
{
	struct drm_hb_dither_cfg *data;
	struct idu_dither_cfg dither;
	int32_t ret = 0;

	if (crtc_state->dither != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		data = crtc_state->dither->data;
		memcpy((struct drm_hb_dither_cfg *)&dither, data, sizeof(*data));
		ret = dc_hw_update_display_dither(dc->hw, &dither);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update display dither config failed\n");
		}
	}

	return ;
}

static void update_display_background(struct hb_dc *dc, uint32_t id,
				      struct hb_crtc_state *crtc_state)
{
	// data is uapi data structure
	// bgcolor is driver data structure
	struct drm_hb_color *data;
	struct idu_bg_cfg bgcolor = {0};
	int32_t ret = 0;

	if (crtc_state->bg_color != NULL) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		data = crtc_state->bg_color->data;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		bgcolor.mode = (uint32_t)data->mode;
		bgcolor.color = data->color;
		ret = dc_hw_update_display_background(dc->hw, &bgcolor);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update background config filed\n");
		}
	}

	return;
}

static enum dc_hw_out_format panel_format_to_idu_output_fmt(uint32_t fmt)
{
	enum dc_hw_out_format out_fmt;

	switch (fmt) {
		case	MEDIA_BUS_FMT_RGB888_1X24:
			out_fmt = OUT_RGB888;
			break;
		case	MEDIA_BUS_FMT_UYVY8_1X16:
		case	MEDIA_BUS_FMT_YUYV8_1X16:
			out_fmt = OUT_YUV422;
			break;
		default:
			DRM_WARN("No match output format, default YUV422\n");
			out_fmt = OUT_YUV422;
	}

	return  out_fmt;
}

/**
 * @NO{S12E01C02U}
 * @ASIL{B}
 * @brief set display controller's mode and enable display controller
 *
 * @param[in] dev: drm device
 * @param[in] crtc: drm crtc
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t hb_dc_enable(struct device *dev, struct drm_crtc *crtc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(crtc->state);
	struct drm_display_mode *mode = &crtc->state->adjusted_mode;
	struct dc_hw_display *display = &dc->hw->display;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	display->bus_format = panel_format_to_idu_output_fmt(crtc_state->output_fmt);
	display->h_active = mode->hdisplay;
	display->h_total = mode->htotal;
	display->h_sync_start = mode->hsync_start;
	display->h_sync_end = mode->hsync_end;
	display->v_active = mode->vdisplay;
	display->v_total = mode->vtotal;
	display->v_sync_start = mode->vsync_start;
	display->v_sync_end = mode->vsync_end;
	display->mode_clock = mode->clock;
	display->id = to_hb_display_id(dc, crtc);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	display->enable = true;

	ret = dc_hw_setup_display(dc->hw, display);
	if (ret != 0) {
		DRM_DEV_ERROR(dc->dev, "Update display config filed\n");
	}

	dc->frame_time_ms = ((uint32_t)display->v_total * (uint32_t)display->h_total) / (uint32_t)display->mode_clock;

	return ret;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief disable panel output
*
* @param[in] dev: drm device
* @param[in] crtc: drm crtc
*
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t hb_dc_disable(struct device *dev, struct drm_crtc *crtc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct dc_hw_display display = {0};
	int32_t ret = 0;

	display.id = to_hb_display_id(dc, crtc);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	display.enable = false;

	ret = dc_hw_setup_display(dc->hw, &display);
	if (ret != 0) {
		DRM_DEV_ERROR(dc->dev, "Disable display filed\n");
	}

	//TODO: use wait_event
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_usleep(1000 * (dc->frame_time_ms * 2));	//wait 2 frame for real hardware stop

	return ret;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief fixup pixel clock
*
* @param[in] dev drm device
* @param[in] mode DRM kernel-internal display mode structure
* @param[in] adjusted_mode the mode to be adjusted, DRM kernel-internal display mode structure
*
* @retval "= true" fixup successfully
*
* @callgraph
* @callergraph
* @data_read NULL
* @data_updated NULL
* @design
*/
static bool hb_dc_mode_fixup(struct device *dev,
			     const struct drm_display_mode *mode,
			     struct drm_display_mode *adjusted_mode)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_dc *dc = dev_get_drvdata(dev);
	long clk_rate;

	if (IS_ERR_OR_NULL(dc->hw)) {
		IDU_ERR("dc hw is NULL.\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return false;
	}

#ifdef CONFIG_HOBOT_CHIP_J5
	if (dc->hw && dc->hw->pix_clk) {
		clk_rate = clk_round_rate(dc->hw->pix_clk,
					  adjusted_mode->clock * 1000);
#else
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	if ((dc->hw != NULL) && (dc->hw->dpi_clk != NULL)) {
		clk_rate = clk_round_rate(dc->hw->dpi_clk,
					  ((ulong)adjusted_mode->clock * (ulong)1000U));
#else
		clk_rate = SPARKLER_CLK;
#endif
#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		adjusted_mode->clock = DIV_ROUND_UP(clk_rate, 1000);
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	}
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return true;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief update gamma loop up table entries
*
* @param[in] dev: drm device
* @param[in] crtc: drm crtc
* @param[in] lut: gamma look up table, userspace values
* @param[in] size: number of gamma look up table entries
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph_
* @design
*/
static int32_t hb_dc_set_gamma(struct device *dev, struct drm_crtc *crtc,
			    struct drm_color_lut *lut, uint32_t size)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	uint32_t i;
	uint32_t bits;
	uint16_t r, g, b;
	int32_t ret = 0;

	if (IS_ERR_OR_NULL(dc->hw)) {
		DRM_DEV_ERROR(dev, "dc hw is NULL.\n");
		return -ENODEV;
	}

	if (size != (uint32_t)dc->hw->info->max_gamma_size) {
		DRM_DEV_ERROR(dev, "gamma size does not match!\n");
		return -EINVAL;;
	}

	bits = dc->hw->info->gamma_bits;
	for (i = 0; i < size; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		r = drm_color_lut_extract(lut[i].red, bits);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		g = drm_color_lut_extract(lut[i].green, bits);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		b = drm_color_lut_extract(lut[i].blue, bits);
		ret = dc_hw_update_gamma(dc->hw, i, r, g, b);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update gamma config filed\n");
		}
	}

	return ret;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief flag that gamma has been changed
*
* @param[in] dev: drm device
* @param[in] crtc: drm crtc
* @param[in] enable: enable gamma field
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t hb_dc_enable_gamma(struct device *dev, struct drm_crtc *crtc,
			       bool enable)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = dc_hw_enable_gamma(dc->hw, enable);
	if (ret != 0) {
		DRM_DEV_ERROR(dc->dev, "Enable gamma config filed\n");
	}

	return ret;
}

static int32_t hb_dc_conf_display(struct device *dev, struct drm_crtc *crtc)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	struct hb_crtc_state *crtc_state = to_hb_crtc_state(crtc->state);
	int32_t ret = 0;

	if (dc->hw == NULL) {
		DRM_DEV_ERROR(dc->dev, "dc hw is NULL, may be unregister.\n");
		return -EINVAL;
	}

	update_display_background(dc, hobot_crtc->id, crtc_state);

	update_display_bchs(dc, hobot_crtc->id, crtc_state);

	update_display_dither(dc, hobot_crtc->id, crtc_state);

	return ret;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief enable dc interrupt
*
* @param[in] dev: drm device
* @param[in] enable: whether enable interrupt or not, 1 enable, 0 disable
*
* @retval None
*
* @data_updated None
* @data_read None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t hb_dc_enable_vblank(struct device *dev, struct drm_crtc *crtc,
				bool enable)
{
	struct hb_crtc *hobot_crtc = to_hb_crtc(crtc);
	int32_t ret = 0;

	ret = dc_hw_enable_interrupt(hobot_crtc->id, enable);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Enable vblank filed\n");
	}

	return ret;
}

static int32_t update_scale(struct drm_plane_state *state, struct idu_roi_cfg *roi,
			 struct idu_scaling_ex_cfg *scale)
{
	uint32_t dst_w = (uint32_t)drm_rect_width(&state->dst); // whether need to >> 16
	uint32_t dst_h = (uint32_t)drm_rect_height(&state->dst);
	uint32_t src_w, src_h;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	scale->enable = false;

	if ((roi->width) == 0U || (roi->height) == 0U) {
		return -EINVAL;
	}
	src_w = roi->width;
	src_h = roi->height;

	if (src_w > dst_w) {
		DRM_WARN("dst width small than src width, force set dst_w = %d\n", src_w);
		dst_w = src_w;
	}

	if (src_h > dst_h) {
		DRM_WARN("dst height small than src height, force set dst_h = %d\n", src_h);
		dst_h = src_h;
	}

	if (((uint32_t)scale->dst_width != dst_w) || ((uint32_t)scale->dst_height != dst_h)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		scale->enable = true;
		scale->dst_width = dst_w;
		scale->dst_height = dst_h;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		scale->dirty = true;
	}

	return 0;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief update dc_hw_fb, e.g. image address, stride, zpos, display_id, format etc.
*
* @param[in] plane: hobot plane
* @param[in] display_id: idu0 or idu1
* @param[in] fb:
*
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t update_fb(struct hb_plane *plane, uint32_t display_id,
		      struct idu_channel_base_cfg *chan_base, struct idu_channel_address_cfg *chan_addr)
{
	struct drm_plane_state *state = plane->base.state;
	//    struct hb_plane_state *plane_state = to_hb_plane_state(state);
	struct drm_framebuffer *drm_fb = state->fb;
	struct drm_rect *src = &state->src;

	chan_addr->display_id = display_id;
	chan_addr->yuv_address[0] = (uint32_t)plane->dma_addr[0];
	if (drm_fb->format->format == DRM_FORMAT_YVU420) {
		chan_addr->yuv_address[1] = (uint32_t)plane->dma_addr[2];
		chan_addr->yuv_address[2] = (uint32_t)plane->dma_addr[1];
	} else {
		chan_addr->yuv_address[1] = (uint32_t)plane->dma_addr[1];
		chan_addr->yuv_address[2] = (uint32_t)plane->dma_addr[2];
	}

	// update base config
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	chan_base->enable = state->visible;

	chan_base->img_width = (uint32_t)drm_rect_width(src) >> 16;
	chan_base->img_height = (uint32_t)drm_rect_height(src) >> 16;
	chan_base->mirror_en = (uint8_t)(to_hb_rotation(state->rotation) & (uint32_t)FLIP_X);
	chan_base->flip_en = (uint8_t)(to_hb_rotation(state->rotation) & (uint32_t)FLIP_Y);
	chan_base->threshold = 0; // TBD

	chan_base->format = update_format(drm_fb->format->format);
	if (chan_base->format > (uint32_t)FORMAT_YUV420P_VU) {
		DRM_DEV_ERROR(drm_fb->dev->dev, "Fail to update image format[%d].\n", chan_base->format);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	chan_base->dirty = true;

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t update_roi(struct hb_dc *dc, uint32_t id,
		       struct hb_plane_state *plane_state,
		       struct idu_roi_cfg *roi)
{
	struct drm_hb_roi *data;
	struct drm_rect *src = &plane_state->base.src;
	uint32_t src_w = (uint32_t)drm_rect_width(src) >> 16;
	uint32_t src_h = (uint32_t)drm_rect_height(src) >> 16;
	int32_t ret = 0;

	if (NULL != plane_state->roi) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		data = plane_state->roi->data;

		switch (data->mode) {
		case HB_ROI_NONE:
			roi->x = 0;
			roi->y = 0;
			roi->width = src_w;
			roi->height = src_h;
			break;
		case HB_ROI_ONE_RECT:
			roi->x = data->in_rect.x;
			roi->y = data->in_rect.y;
			roi->width =
				(((uint32_t)data->in_rect.x + (uint32_t)data->in_rect.w) > src_w) ?
					(src_w - (uint32_t)data->in_rect.x) :
					(uint32_t)data->in_rect.w;
			roi->height =
				(((uint32_t)data->in_rect.y + (uint32_t)data->in_rect.h) > src_h) ?
					(src_h - (uint32_t)data->in_rect.y) :
					(uint32_t)data->in_rect.h;
			break;
		default:
			DRM_DEV_ERROR(dc->dev, "Invalid ROI mode\n");
			return -EINVAL;
		}

		ret = dc_hw_update_roi(dc->hw, id, roi);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update roi config filed\n");
			return ret;
		}
	} else {
		roi->x = 0;
		roi->y = 0;
		roi->width = src_w;
		roi->height = src_h;
		ret = dc_hw_update_roi(dc->hw, id, roi);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update roi config filed\n");
			return ret;
		}
	}

	return 0;
}

static int32_t update_keycolor(struct hb_dc *dc, uint32_t id,
			    struct hb_plane_state *plane_state)
{
	struct drm_hb_keycolor *data;
	struct idu_keycolor_cfg keycolor = {0};
	int32_t ret = 0;

	if (NULL != plane_state->keycolor) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		data = plane_state->keycolor->data;
#ifdef CONFIG_HOBOT_CHIP_J6X
		keycolor.low = data->keycolor_low;
		keycolor.high = data->keycolor_high;
#elif CONFIG_HOBOT_CHIP_J5
		keycolor.keycolor = data->keycolor;
#endif
		ret = dc_hw_update_keycolor(dc->hw, id, &keycolor);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update keycolor config filed\n");
		}
	}

	return ret;
}

static int32_t update_plane_alpha_blending(struct hb_dc *dc, uint32_t id,
					struct hb_plane_state *plane_state)
{
	struct idu_alpha_blending_cfg alpha_blending = { 0 };
	struct drm_hb_alpha_blending *data;
	int32_t ret = 0;

	if (NULL != plane_state->alpha_blending) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
		data = plane_state->alpha_blending->data;
		memcpy((struct drm_hb_alpha_blending *)&alpha_blending, data, sizeof(*data));
		ret = dc_hw_update_plane_alpha_blending(dc->hw, id, &alpha_blending);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update plane blending config filed\n");
			return ret;
		}
	}

	return 0;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief update plane properties, e.g. roi, scale
*
* @param[in] dc: hobot dc structure
* @param[in] plane: hobot plane structure
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t update_plane(struct hb_dc *dc, struct hb_plane *plane)
{
	struct idu_channel_address_cfg chan_addr = { 0 };
	struct idu_channel_base_cfg chan_base = { 0 };
	struct idu_scaling_ex_cfg scale = { 0 };
	struct idu_position_cfg pos = { 0 };
	// struct idu_alpha_blending_cfg alpha_blending;
	struct idu_roi_cfg roi = { 0 };
	struct drm_plane_state *state = plane->base.state;
	struct hb_plane_state *plane_state = to_hb_plane_state(state);
	struct drm_rect *dest = &state->dst;
	struct device *dev = state->plane->dev->dev;
	uint32_t display_id = 0;
	uint32_t layer_no = plane->id;
	int32_t ret = 0;

	display_id = to_hb_display_id(dc, state->crtc);

	ret = update_fb(plane, display_id, &chan_base, &chan_addr);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Fail to update FB config.\n");
		return ret;
	}

	ret = update_roi(dc, layer_no, plane_state, &roi);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Fail to update ROI.\n");
		return ret;
	}

	ret = update_scale(state, &roi, &scale);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Fail to update scale.\n");
		return ret;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	pos.xposition = dest->x1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	pos.yposition = dest->y1;
	ret = update_keycolor(dc, layer_no, plane_state);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Fail to update keycolor.\n");
		return ret;
	}

	ret = update_plane_alpha_blending(dc, layer_no, plane_state);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Fail to update alpha_blending.\n");
		return ret;
	}

	ret = dc_hw_update_plane(dc->hw, layer_no, &chan_base, &chan_addr, &scale, &pos);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Fail to update position.\n");
		return ret;
	}

	return 0;
}

static int32_t hb_dc_update_plane(struct device *dev, struct hb_plane *plane)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	enum drm_plane_type type = plane->base.type;
	int32_t ret = 0;

	switch (type) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case DRM_PLANE_TYPE_PRIMARY:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case DRM_PLANE_TYPE_OVERLAY:
		ret = update_plane(dc, plane);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Update plane config filed\n");
		}
		break;
	default:
		DRM_DEV_ERROR(dc->dev, "Invalid plane type %d\n", type);
		ret = -EINVAL;
		break;
	}

	return ret;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief disable plane
*
* @param[in] dev drm device
* @param[in] plane hobot plane structure
* @param[in] old_state drm plane state
*
* @retval None
*
* @callgraph
* @callergraph
* @data_read NULL
* @data_updated NULL
* @design
*/
static int32_t hb_dc_disable_plane(struct device *dev, struct hb_plane *plane,
				struct drm_plane_state *old_state)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	enum drm_plane_type type = plane->base.type;
	struct idu_channel_base_cfg chan_base  = { 0 };
	int32_t ret = 0;

	switch (type) {
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case DRM_PLANE_TYPE_PRIMARY:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	case DRM_PLANE_TYPE_OVERLAY:
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		chan_base.enable = false;
		ret = dc_hw_update_plane(dc->hw, plane->id, &chan_base, NULL, NULL, NULL);
		if (ret != 0) {
			DRM_DEV_ERROR(dc->dev, "Disable plane filed\n");
		}
		break;
	default:
		DRM_DEV_ERROR(dc->dev, "Invalid plane type %d\n", type);
		ret = -EINVAL;
		break;
	}

	return ret;
}

static bool hb_dc_mod_supported(const struct hb_plane_info *plane_info,
				u64 modifier)
{
	const u64 *mods;

	if (plane_info->modifiers == NULL)
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return false;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (mods = plane_info->modifiers; *mods != DRM_FORMAT_MOD_INVALID;
	     mods++) {
		if (*mods == modifier)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			return true;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return false;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief check the parameter's validation of plane
*
* @param[in] dev: drm device
* @param[in] plane: hobot plane structure
* @param[in] state: drm plane state
*
* @retval "< 0": invalid parameter
* @retval "= 0": valid parameter
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t hb_dc_check_plane(struct device *dev, struct hb_plane *plane,
			     struct drm_plane_state *state)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct drm_framebuffer *fb = state->fb;
	const struct hb_plane_info *plane_info;
	struct drm_crtc *crtc = state->crtc;
	struct drm_crtc_state *crtc_state;

	if (IS_ERR_OR_NULL(dc->hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -EINVAL;
	}

	plane_info = &dc->hw->info->planes[plane->id];
	if (IS_ERR_OR_NULL(plane_info))
		return -EINVAL;

	if (fb->width < plane_info->min_width ||
	    fb->width > plane_info->max_width ||
	    fb->height < plane_info->min_height ||
	    fb->height > plane_info->max_height)
		DRM_DEV_ERROR(dev, "buffer size may not support on plane%d.\n",
			     plane->id);

	if ((plane->base.type != DRM_PLANE_TYPE_CURSOR) &&
	    (!hb_dc_mod_supported(plane_info, fb->modifier))) {
		DRM_DEV_ERROR(dev, "unsupported modifier on plane%d.\n", plane->id);
		return -EINVAL;
	}

	crtc_state = drm_atomic_get_existing_crtc_state(state->state, crtc);
	if (IS_ERR_OR_NULL(crtc_state)) {
		DRM_DEV_ERROR(dev, "Fail to get crtc state\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return drm_atomic_helper_check_plane_state(state, crtc_state,
						   plane_info->min_scale,
						   //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
						   (int)plane_info->max_scale, true,
						   //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
						   true);
}

static irqreturn_t dc_isr(int32_t irq, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hb_dc *dc = data;
	uint32_t i;
	uint32_t irq_status;

	if (!IS_ERR_OR_NULL(dc->hw)) {
		irq_status = dc_hw_get_irq_status(dc->port);

#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
		if (irq_status & BIT(23)) {
			hb_writeback_handle_vblank(dc->writeback);
		}
#endif

		if (irq_status & BIT(0)) {
			for (i = 0; i < dc->hw->info->display_num; i++) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				hb_crtc_handle_vblank(&dc->crtc[i]->base,
						irq_status & BIT(5));
			}
		}

		dc_hw_clear_interrupt(dc->port);
	}

	return IRQ_HANDLED;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief commit crtc config
*
* @param[in] dev: drm device, can get driver data from drm device
*
* @retval None
*
* @data_read None
* @data_updated None
* @compatibility HW: J6
* @compatibility SW: 1.0.0
*
* @callgraph
* @callergraph
* @design
*/
static int32_t hb_dc_commit(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	int32_t ret = 0;

	ret = dc_hw_commit(dc->hw);
	if (ret != 0) {
		DRM_DEV_ERROR(dc->dev, "Commit idu config filed\n");
		return ret;
	}

	if (dc->first_frame)
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		dc->first_frame = false;

	return ret;
}

#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief config writeback address
*
* @param[in] wb_connector writeback connector structure
* @param[in] fb drm framebuffer
*
* @retval None
*
* @callgraph
* @callergraph
* @data_read NULL
* @data_updated NULL
* @design
*/
static int32_t hb_dc_conf_writeback(struct hb_writeback_connector *wb_connector,
                                struct drm_framebuffer *fb)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct device *dev = wb_connector->dev;
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct dc_hw *hw = dc->hw;
	int32_t ret = 0;

	ret = dc_hw_setup_capture(hw);
	if (0 != ret)
		DRM_DEV_ERROR(dev, "Failed to config writeback.[%d]", ret);

	return ret;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief disable writeback
*
* @param[in] wb_connector writeback connector structure
*
* @retval None
*
* @callgraph
* @callergraph
* @data_read NULL
* @data_updated NULL
* @design
*/
static void
hb_dc_disable_writeback(struct hb_writeback_connector *wb_connector)
{
	struct device *dev = wb_connector->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);

	dc_hw_disable_capture(dc->hw);
}

static int32_t hb_dc_check_wb_mod(const struct hb_wb_info *wb_info, u64 modifier)
{
	const u64 *mods = NULL;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	for (mods = wb_info->modifiers; *mods != DRM_FORMAT_MOD_INVALID; mods++) {
	if (*mods == modifier)
		return 0;
	}

	return -EINVAL;
}

/**
* @NO{S12E01C02I}
* @ASIL{B}
* @brief check writeback buffer is consistent with the output
*
* @param[in] wb_connector writeback connector structure
*
* @retval None
*
* @callgraph
* @callergraph
* @data_read NULL
* @data_updated NULL
* @design
*/
static int hb_dc_check_writeback(struct hb_writeback_connector *wb_connector,
                                struct drm_framebuffer *fb,
                                struct drm_display_mode *mode)
{
	struct device *dev = wb_connector->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	const struct hb_wb_info *wb_info;
	int ret = 0;

	if ((fb->width != mode->hdisplay) ||
	(fb->height != mode->vdisplay)) {
		DRM_DEV_ERROR(dev, "Invalid framebuffer size %ux%u for writeback\n",
			fb->width, fb->height);
		return -EINVAL;
	}

	if (IS_ERR_OR_NULL(dc->hw)) {
		DRM_DEV_ERROR(dev, "dc hw is NULL.\n");
		return -EINVAL;
	}

	wb_info = dc->hw->info->write_back;
	ret = hb_dc_check_wb_mod(wb_info, fb->modifier);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "Invalid framebuffer modifier for writeback\n");
		return ret;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_writeback_funcs dc_writeback_funcs = {
	.config     = hb_dc_conf_writeback,
	.disable    = hb_dc_disable_writeback,
	.check      = hb_dc_check_writeback,
};
#endif // CONFIG_HOBOT_DISPLAY_WRITEBACK
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_crtc_funcs dc_crtc_funcs = {
	.enable = hb_dc_enable,
	.disable = hb_dc_disable,
	.mode_fixup = hb_dc_mode_fixup,
	.set_gamma = hb_dc_set_gamma,
	.enable_gamma = hb_dc_enable_gamma,
	.enable_vblank = hb_dc_enable_vblank,
	.commit = hb_dc_commit,
	.config = hb_dc_conf_display,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_plane_funcs dc_plane_funcs = {
	.update = hb_dc_update_plane,
	.disable = hb_dc_disable_plane,
	.check = hb_dc_check_plane,
};

static int32_t dc_crtc_init(struct device *dev, struct drm_device *drm_dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct hb_dc_info *dc_info = NULL;
	struct hb_crtc *crtc = NULL;
	struct device_node *port;
	const struct hb_display_info *display_info;
	uint32_t i;
	uint32_t crtc_mask = 0;

	port = of_get_child_by_name(dev->of_node, "port");
	if (NULL == port) {
		DRM_DEV_ERROR(dev, "No port node found.\n");
		return -ENOMEM;
	}
	of_node_put(port);

	dc_info = dc->info;
	for (i = 0; i < dc_info->display_num; i++) {
		crtc = hb_crtc_create(drm_dev, dc_info, i);
		if (NULL == crtc) {
			DRM_DEV_ERROR(dev, "Failed to create CRTC.\n");
			return -ENOMEM;
		}

		crtc->base.port = port;
		crtc->dev = dev;
		crtc->funcs = &dc_crtc_funcs;
		crtc->id = dc->port;
		dc->crtc[i] = crtc;
		crtc_mask |= drm_crtc_mask(&crtc->base);

		display_info = (const struct hb_display_info *)&dc_info->displays[i];
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
		drm_dev->mode_config.max_width = ((uint32_t)drm_dev->mode_config.max_width < display_info->max_width) ?
					(int32_t)display_info->max_width :
					drm_dev->mode_config.max_width;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
		drm_dev->mode_config.max_height = ((uint32_t)drm_dev->mode_config.max_height < display_info->max_height) ?
					(int32_t)display_info->max_height :
					drm_dev->mode_config.max_height;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_04
static int32_t dc_plane_init(struct device *dev, struct drm_device *drm_dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct hb_dc_info *dc_info = NULL;
	struct hb_crtc *crtc = NULL;
	struct hb_plane *plane;
	uint32_t crtc_mask = 0;
	const struct hb_plane_info *plane_info;
	struct drm_mode_config *mode_config;
	uint32_t i;

	dc_info = dc->info;
	crtc = dc->crtc[0];
	crtc_mask |= drm_crtc_mask(&crtc->base);
	mode_config = &drm_dev->mode_config;

	for (i = 0; i < dc_info->plane_num; i++) {
		plane_info = (const struct hb_plane_info *)&dc_info->planes[i];
		plane = hb_plane_create(drm_dev, dc_info, i, crtc_mask);
		if (NULL == plane) {
			DRM_DEV_ERROR(dev, "Failed to create plane.\n");
			return -ENOMEM;
		}

		plane->id = i;
		dc->planes[i].id = plane_info->id;

		plane->funcs = &dc_plane_funcs;

		if (plane_info->type == DRM_PLANE_TYPE_PRIMARY) {
			if (0 == strncmp(plane_info->name, "Primary", sizeof("Primary")))
				dc->crtc[0]->base.primary = &plane->base;

			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
			mode_config->min_width = ((uint32_t)mode_config->min_width > plane_info->min_width) ?
					    (int32_t)plane_info->min_width :
					    mode_config->min_width;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
			mode_config->min_height = ((uint32_t)mode_config->min_height > plane_info->min_height) ?
					     (int32_t)plane_info->min_height :
					     mode_config->min_height;
			/*
			 * Note: these values are used for multiple independent things:
			 * hw display mode filtering, plane buffer sizes, writeback buffer size ...
			 * Use the combined maximum values here to cover all use cases, and do more
			 * specific checking in the respective code paths.
			 */
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
			mode_config->max_width = ((uint32_t)mode_config->max_width < plane_info->max_width) ?
					    (int32_t)plane_info->max_width :
					    mode_config->max_width;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
			mode_config->max_height = ((uint32_t)mode_config->max_height < plane_info->max_height) ?
					     (int32_t)plane_info->max_height :
					     mode_config->max_height;
		}
	}

	return 0;
}

static int32_t dc_writeback_init(struct device *dev, struct drm_device *drm_dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct hb_dc_info *dc_info = NULL;
	struct hb_writeback_connector *writeback;
	const struct hb_wb_info *wb_info;
	uint32_t valid_crtcs = 0;

	dc_info = dc->info;
	wb_info = (const struct hb_wb_info *)dc_info->write_back;

	valid_crtcs |= drm_crtc_mask(&dc->crtc[0]->base);

	writeback = hb_writeback_create(drm_dev, wb_info, (int32_t)valid_crtcs);
	if (IS_ERR_OR_NULL(writeback)) {
		DRM_DEV_ERROR(dev, "Failed to create writeback connector.\n");
		return -ENOMEM;
	}
	DRM_DEV_INFO(dev, "writeback %d encoder %d\n", writeback->base.base.connector_type, writeback->base.encoder.encoder_type);
	writeback->id = 0;
	writeback->dev = dev;
	writeback->funcs = &dc_writeback_funcs;
	dc->writeback = writeback;

	/*
		* Note: these values are used for multiple independent things:
		* hw display mode filtering, plane buffer sizes, writeback buffer size ...
		* Use the combined maximum values here to cover all use cases, and do more
		* specific checking in the respective code paths.
		*/
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
	drm_dev->mode_config.max_width = ((uint32_t)drm_dev->mode_config.max_width < wb_info->max_width) ?
				(int32_t)wb_info->max_width :
				drm_dev->mode_config.max_width;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],  ## violation reason SYSSW_V_10.3_03
	drm_dev->mode_config.max_height = ((uint32_t)drm_dev->mode_config.max_height < wb_info->max_height) ?
				(int32_t)wb_info->max_height :
				drm_dev->mode_config.max_height;

	return 0;
}


static int32_t dc_bind(struct device *dev, struct device *master, void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct drm_device *drm_dev = data;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc *dc = dev_get_drvdata(dev);
	struct drm_crtc *_drm_crtc;
	struct hb_dc_info *dc_info;
	struct drm_plane *_drm_plane, *tmp;
	int32_t ret;
	uint32_t crtc_mask = 0;
	struct hb_drm_private *priv;

	if (NULL == drm_dev || NULL == dc) {
		DRM_DEV_ERROR(dev, "Devices are not created, invalid.\n");
		return -ENODEV;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	priv = drm_dev->dev_private;
	priv->idu_dev[dc->port] = dev;

	ret = dc_init(dev);
	if (ret < 0) {
		DRM_DEV_ERROR(dev, "Failed to initialize DC hardware, ret %d.\n", ret);
		return ret;
	}

	drm_dev->mode_config.min_width = 0xffff;
	drm_dev->mode_config.min_height = 0xffff;
	drm_dev->mode_config.max_width = 0;
	drm_dev->mode_config.max_height = 0;
	dc_info = dc->info;

	ret = dc_crtc_init(dev, drm_dev);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_detach_dev;
	crtc_mask |= drm_crtc_mask(&dc->crtc[0]->base);

	ret = dc_plane_init(dev, drm_dev);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_cleanup_planes;

	ret = dc_writeback_init(dev, drm_dev);
	if (ret)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_cleanup_planes;

	ret = hb_drm_update_alignment(drm_dev, dc_info->pitch_alignment,
				dc_info->addr_alignment);
	if (ret < 0) {
		DRM_DEV_ERROR(dev, "Failed to update alignment.\n");
		return ret;
	}

	return 0;

err_cleanup_planes:
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	list_for_each_entry_safe(_drm_plane, tmp,
				 &drm_dev->mode_config.plane_list, head)
		if (_drm_plane->possible_crtcs & crtc_mask)
			hb_plane_destory(_drm_plane);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	drm_for_each_crtc(_drm_crtc, drm_dev)
		hb_crtc_destroy(_drm_crtc);
err_detach_dev:
	dc_deinit(dev);
	return ret;
}

static void dc_unbind(struct device *dev, struct device *master, void *data)
{
	dc_deinit(dev);
}

static const struct component_ops dc_component_ops = {
	.bind = dc_bind,
	.unbind = dc_unbind,
};

static const struct of_device_id dc_driver_dt_match[] = {
	{
		.compatible = "hobot,hobot-drm-idu",
	},
	{},
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, dc_driver_dt_match);

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
static bool idu_rpm_enable = true;
module_param(idu_rpm_enable, bool, 0444);
MODULE_PARM_DESC(idu_rpm_enable, "idu enable runtime pm support");

static int32_t hb_idu_runtime_probe(struct platform_device *pdev)
{
	pm_runtime_use_autosuspend(&pdev->dev);
	pm_runtime_set_autosuspend_delay(&pdev->dev, 500);
	pm_runtime_set_active(&pdev->dev);
	if (idu_rpm_enable) {
		pm_runtime_enable(&pdev->dev);
	} else {
		pm_runtime_disable(&pdev->dev);
	}

	return 0;
}

static int32_t hb_idu_reset_init(struct platform_device *pdev, struct dc_hw *hw)
{
	char rst_name[20];
	struct device *dev = &pdev->dev;
	int32_t ret = 0;

	(void)snprintf(rst_name, sizeof(rst_name), "idu%d_rst", hw->port);
	hw->rst = devm_reset_control_get(dev, rst_name);
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->rst)) {
		DRM_DEV_ERROR(dev, "failed to get %s\n", rst_name);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->rst);
	}

	ret = reset_control_reset(hw->rst);
	if (ret != 0) {
		DRM_DEV_ERROR(dev, "failed to reset apb\n");
		return ret;
	}

	return ret;
}
#endif

static int32_t dc_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct hb_dc *dc;
	struct dc_hw *hw;
	int32_t ret;
	void __iomem *base;
	struct resource *res;

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	ret =hb_idu_runtime_probe(pdev);
	if (ret) {
		DRM_ERROR("failed to init idu pm runtime\n");
		return ret;
	}
#endif
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	dc = devm_kzalloc(dev, sizeof(*dc), GFP_KERNEL);
	if (NULL == dc)
		return -ENOMEM;

	dc->dev = dev;
	dc->port = (uint32_t)of_alias_get_id(dev->of_node, "idu");
	if (dc->port >= IDU_DEV_NUM) {
		DRM_ERROR("failed to parse port %d\n", dc->port);
		return -EFAULT;
	}

	res = platform_get_resource(pdev, IORESOURCE_MEM, 0);

	base = devm_ioremap_resource(&pdev->dev, res);
	if (IS_ERR_OR_NULL(base)) {
		return -ENOMEM;
	}

	ret = dc_hw_set_regbase(dc->port, base);
	if (ret < 0) {
		DRM_DEV_ERROR(dev, "Failed to set register base addr.\n");
		return ret;
	}

	dc->irq = (uint32_t)platform_get_irq(pdev, 0);
	ret = devm_request_irq(dev, dc->irq, dc_isr, (uint32_t)IRQF_TRIGGER_HIGH | (uint32_t)IRQF_SHARED,
			       dev_name(dev), dc);
	if (ret < 0) {
		DRM_DEV_ERROR(dev, "Failed to install irq:%u.\n", dc->irq);
		return ret;
	}
	hw = dc_hw_get_hw_data(dc->port);
	if (IS_ERR_OR_NULL(hw)) {
		DRM_DEV_ERROR(dev, "Failed to get dc_hw data\n");
		return -ENOMEM;
	}
	hw->port = dc->port;

#ifdef CONFIG_HOBOT_CHIP_J5
	hw->pix_clk = devm_clk_get_optional(dev, "idu_pix_clk");
	if (IS_ERR_OR_NULL(hw->pix_clk)) {
		DRM_DEV_ERROR(dev, "failed to get pix_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(hw->pix_clk);
	}

	hw->ipi_clk = devm_clk_get_optional(dev, "idu_ipi_clk");
	if (IS_ERR_OR_NULL(hw->ipi_clk)) {
		DRM_DEV_ERROR(dev, "failed to get ipi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return PTR_ERR(hw->ipi_clk);
	}
#else
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	hw->dpi_clk = devm_clk_get_optional(dev, "idu_dpi");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->dpi_clk)) {
		DRM_DEV_ERROR(dev, "failed to get dpi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->dpi_clk);
	}

	hw->axi_clk = devm_clk_get_optional(dev, "idu_axi");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->axi_clk)) {
		DRM_DEV_ERROR(dev, "failed to get ipi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->axi_clk);
	}

	hw->apb_clk = devm_clk_get_optional(dev, "idu_apb");
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
	if (IS_ERR_OR_NULL(hw->apb_clk)) {
		DRM_DEV_ERROR(dev, "failed to get ipi_clk source\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_02
		return PTR_ERR(hw->apb_clk);
	}
#endif
#endif

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	ret = hb_idu_reset_init(pdev, hw);
	if (ret != 0)
		return ret;
#endif

	dev_set_drvdata(dev, dc);
	disable_irq(dc->irq);

	return component_add(dev, &dc_component_ops);
}

static int32_t dc_remove(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;

	component_del(dev, &dc_component_ops);

	dev_set_drvdata(dev, NULL);

#if  IS_ENABLED(CONFIG_HOBOT_CHIP_J6X) && !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG)
	if (idu_rpm_enable) {
		pm_runtime_disable(&pdev->dev);
	}
	pm_runtime_set_suspended(&pdev->dev);
#endif

	return 0;
}

// #ifdef CONFIG_PM_SLEEP
// static int32_t hb_dc_suspend(struct device *dev)
// {
// 	struct hb_dc *dc = dev_get_drvdata(dev);

// 	DRM_DEV_INFO(dev, "idu%d suspend.\n", dc->port);

// 	disable_irq(dc->irq);

// 	return 0;
// }

// static int32_t hb_dc_resume(struct device *dev)
// {
// 	struct hb_dc *dc = dev_get_drvdata(dev);

// 	DRM_DEV_INFO(dev, "idu%d resume.\n", dc->port);

// 	enable_irq(dc->irq);

// 	return 0;
// }

// static int32_t hb_dc_runtime_suspend(struct device *dev)
// {
// 	struct hb_dc *dc = dev_get_drvdata(dev);

// 	DRM_DEV_INFO(dev, "idu%d runtime suspend.\n", dc->port);

// 	disable_irq(dc->irq);

// 	return 0;
// }

// static int32_t hb_dc_runtime_resume(struct device *dev)
// {
// 	struct hb_dc *dc = dev_get_drvdata(dev);

// 	DRM_DEV_INFO(dev, "idu%d runtime resume.\n", dc->port);

// 	enable_irq(dc->irq);

// 	return 0;
// }

// _DEFINE_DEV_PM_OPS(hb_dc_pm, hb_dc_suspend, hb_dc_resume, hb_dc_runtime_suspend, hb_dc_runtime_resume, NULL);
// #endif

struct platform_driver dc_platform_driver = {
	.probe = dc_probe,
	.remove = dc_remove,
	.driver = {
		.name = "hb-dc",
		.of_match_table = of_match_ptr(dc_driver_dt_match),
// #ifdef CONFIG_PM_SLEEP
// 		.pm = &hb_dc_pm,
// #endif
	},
};

MODULE_DESCRIPTION("Hobot IDU Driver");
MODULE_LICENSE("GPL v2");
