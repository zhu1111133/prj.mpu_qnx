/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * Be called by hb_idu_drv.c
 * @file hb_idu_hw.c
 *
 * @NO{S12E01C02}
 * @ASIL{B}
 *
 */
#ifdef __linux__
#include <linux/types.h>
#include <linux/dev_printk.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/export.h>
#include <linux/clockchips.h>
#include <linux/printk.h>
#include <linux/stddef.h>
#include <linux/timekeeper_internal.h>
#include <linux/io.h>
#include <linux/bits.h>
#include <linux/media-bus-format.h>
#include <linux/clk.h>
#include <linux/debugfs.h>
#include <drm/drm_print.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_plane.h>
#include <drm/drm_blend.h>
#include <drm/drm_atomic_helper.h>
#include <drm/hb_drm.h>
#endif

#include "hb_idu_type.h"
#include "hb_idu_drv.h"

#include "hb_idu_hw.h"
#include "hb_idu_debug.h"
#include "hardware/hb_idu_hardware.h"
#ifdef __linux__
#elif defined(HOBOT_MCU_CAMSYS)
#include <camsys_common.h>
#include "../hb_idu_type.h"
#elif defined(__QNX__)
#include "../hb_idu_type.h"
#endif

#ifdef  IDU_PRINT_INFO
#undef IDU_PRINT_INFO
#endif
#define IDU_PRINT_INFO "IDU_HW"
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct dc_hw idu_hw[IDU_DEV_NUM];

#ifdef __linux__
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const uint32_t yuv_format[] = {
	DRM_FORMAT_UYVY, DRM_FORMAT_VYUY,DRM_FORMAT_YUYV, DRM_FORMAT_YVYU,
	DRM_FORMAT_NV16, DRM_FORMAT_NV61, DRM_FORMAT_NV12, DRM_FORMAT_NV21,
	DRM_FORMAT_YUV422, DRM_FORMAT_YVU422, DRM_FORMAT_YUV420, DRM_FORMAT_YVU420,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const uint32_t rgb_format[] = {
	DRM_FORMAT_R8,
	DRM_FORMAT_RGB565,
	DRM_FORMAT_XRGB8888,
	DRM_FORMAT_RGB888,
	DRM_FORMAT_ARGB8888,
	DRM_FORMAT_RGBA8888,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const uint32_t wb_formats[] = {
	DRM_FORMAT_UYVY,
	DRM_FORMAT_VYUY,
	DRM_FORMAT_YUYV,
	DRM_FORMAT_YVYU,
	DRM_FORMAT_NV12,
	DRM_FORMAT_NV21,
	DRM_FORMAT_XRGB8888,
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const u64 format_modifier0[] = {
	DRM_FORMAT_MOD_LINEAR,
	DRM_FORMAT_MOD_INVALID
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const u64 wb_modifier[] = {
	DRM_FORMAT_MOD_LINEAR,
	DRM_FORMAT_MOD_INVALID,
};

#define FRAC_16_16(mult, div) (((mult) << 16) / (div))
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_plane_info dc_hw_planes[] = {
	{
		.name = "yuv layer 0",
		.id = YUV_PLANE_0,
		.type = DRM_PLANE_TYPE_OVERLAY,
		.num_formats = (uint32_t)ARRAY_SIZE(yuv_format),
		.formats = yuv_format,
		.num_modifiers = (uint32_t)ARRAY_SIZE(format_modifier0),
		.modifiers = format_modifier0,
		.min_width = 0,
		.min_height = 0,
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.rotation = DRM_MODE_ROTATE_0 | DRM_MODE_REFLECT_X |
			    DRM_MODE_REFLECT_Y,
		.blend_mode = (uint32_t)(BIT(DRM_MODE_BLEND_PIXEL_NONE) |
			      BIT(DRM_MODE_BLEND_PREMULTI) |
			      BIT(DRM_MODE_BLEND_COVERAGE)),
		.color_encoding = (uint32_t)(BIT(DRM_COLOR_YCBCR_BT709) |
				  BIT(DRM_COLOR_YCBCR_BT601)),
		.color_range = (uint32_t)BIT(DRM_COLOR_YCBCR_LIMITED_RANGE),
		.min_scale = FRAC_16_16(1, 3),
		.max_scale = FRAC_16_16(10, 1),
		.zpos = 0,
		.watermark = (uint32_t)true,
		.color_mgmt = (uint32_t)true,
		.roi = (uint32_t)true,
	},
	{
		.name = "yuv layer 1",
		.id = YUV_PLANE_1,
		.type = DRM_PLANE_TYPE_OVERLAY,
		.num_formats = (uint32_t)ARRAY_SIZE(yuv_format),
		.formats = yuv_format,
		.num_modifiers = (uint32_t)ARRAY_SIZE(format_modifier0),
		.modifiers = format_modifier0,
		.min_width = 0,
		.min_height = 0,
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.rotation = DRM_MODE_ROTATE_0 | DRM_MODE_REFLECT_X |
			    DRM_MODE_REFLECT_Y,
		.blend_mode = (uint32_t)(BIT(DRM_MODE_BLEND_PIXEL_NONE) |
			      BIT(DRM_MODE_BLEND_PREMULTI) |
			      BIT(DRM_MODE_BLEND_COVERAGE)),
		.color_encoding = (uint32_t)(BIT(DRM_COLOR_YCBCR_BT709) |
				  BIT(DRM_COLOR_YCBCR_BT601)),
		.color_range = (uint32_t)BIT(DRM_COLOR_YCBCR_LIMITED_RANGE),
		.min_scale = FRAC_16_16(1, 3),
		.max_scale = FRAC_16_16(10, 1),
		.zpos = 1,
		.watermark = (uint32_t)true,
		.color_mgmt = (uint32_t)true,
		.roi = (uint32_t)true,
	},
	{
		.name = "Primary",
		.id = RGB_PLANE_0,
		.type = DRM_PLANE_TYPE_PRIMARY,
		.num_formats = (uint32_t)ARRAY_SIZE(rgb_format),
		.formats = rgb_format,
		.num_modifiers = (uint32_t)ARRAY_SIZE(format_modifier0),
		.modifiers = format_modifier0,
		.min_width = 0,
		.min_height = 0,
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.rotation = DRM_MODE_ROTATE_0,
		.blend_mode = (uint32_t)(BIT(DRM_MODE_BLEND_PIXEL_NONE) |
			      BIT(DRM_MODE_BLEND_PREMULTI) |
			      BIT(DRM_MODE_BLEND_COVERAGE)),
		.color_encoding = (uint32_t)(BIT(DRM_COLOR_YCBCR_BT709) |
				  BIT(DRM_COLOR_YCBCR_BT601)),
		.color_range = (uint32_t)BIT(DRM_COLOR_YCBCR_LIMITED_RANGE),
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
		.min_scale = DRM_PLANE_HELPER_NO_SCALING,
		.max_scale = DRM_PLANE_HELPER_NO_SCALING,
#else
		.min_scale = DRM_PLANE_NO_SCALING,
		.max_scale = DRM_PLANE_NO_SCALING,
#endif
		.zpos = 2,
		.watermark = (uint32_t)true,
		.color_mgmt = (uint32_t)true,
		.roi = (uint32_t)true,
	},
	{
		.name = "rgb layer 1",
		.id = RGB_PLANE_1,
		.type = DRM_PLANE_TYPE_OVERLAY,
		.num_formats = (uint32_t)ARRAY_SIZE(rgb_format),
		.formats = rgb_format,
		.num_modifiers = (uint32_t)ARRAY_SIZE(format_modifier0),
		.modifiers = format_modifier0,
		.min_width = 0,
		.min_height = 0,
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.rotation = DRM_MODE_ROTATE_0,
		.blend_mode = (uint32_t)(BIT(DRM_MODE_BLEND_PIXEL_NONE) |
			      BIT(DRM_MODE_BLEND_PREMULTI) |
			      BIT(DRM_MODE_BLEND_COVERAGE)),
		.color_encoding = (uint32_t)(BIT(DRM_COLOR_YCBCR_BT709) |
				  BIT(DRM_COLOR_YCBCR_BT601)),
		.color_range = (uint32_t)BIT(DRM_COLOR_YCBCR_LIMITED_RANGE),
		.min_scale = FRAC_16_16(1, 3),
		.max_scale = FRAC_16_16(10, 1),
		.zpos = 3,
		.watermark = (uint32_t)true,
		.color_mgmt = (uint32_t)true,
		.roi = (uint32_t)true,
	},
	{
		.name = "yuv layer 2",
		.id = YUV_PLANE_2,
		.type = DRM_PLANE_TYPE_OVERLAY,
		.num_formats = (uint32_t)ARRAY_SIZE(yuv_format),
		.formats = yuv_format,
		.num_modifiers = (uint32_t)ARRAY_SIZE(format_modifier0),
		.modifiers = format_modifier0,
		.min_width = 0,
		.min_height = 0,
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.rotation = DRM_MODE_ROTATE_0 | DRM_MODE_REFLECT_X |
			    DRM_MODE_REFLECT_Y,
		.blend_mode = (uint32_t)(BIT(DRM_MODE_BLEND_PIXEL_NONE) |
			      BIT(DRM_MODE_BLEND_PREMULTI) |
			      BIT(DRM_MODE_BLEND_COVERAGE)),
		.color_encoding = (uint32_t)(BIT(DRM_COLOR_YCBCR_BT709) |
				  BIT(DRM_COLOR_YCBCR_BT601)),
		.color_range = (uint32_t)BIT(DRM_COLOR_YCBCR_LIMITED_RANGE),
		.min_scale = FRAC_16_16(1, 3),
		.max_scale = FRAC_16_16(10, 1),
		.zpos = 4,
		.watermark = (uint32_t)true,
		.color_mgmt = (uint32_t)true,
		.roi = (uint32_t)true,
	},
	{
		.name = "yuv layer 3",
		.id = YUV_PLANE_3,
		.type = DRM_PLANE_TYPE_OVERLAY,
		.num_formats = (uint32_t)ARRAY_SIZE(yuv_format),
		.formats = yuv_format,
		.num_modifiers = (uint32_t)ARRAY_SIZE(format_modifier0),
		.modifiers = format_modifier0,
		.min_width = 0,
		.min_height = 0,
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.rotation = DRM_MODE_ROTATE_0 | DRM_MODE_REFLECT_X |
			    DRM_MODE_REFLECT_Y,
		.blend_mode = (uint32_t)(BIT(DRM_MODE_BLEND_PIXEL_NONE) |
			      BIT(DRM_MODE_BLEND_PREMULTI) |
			      BIT(DRM_MODE_BLEND_COVERAGE)),
		.color_encoding = (uint32_t)(BIT(DRM_COLOR_YCBCR_BT709) |
				  BIT(DRM_COLOR_YCBCR_BT601)),
		.color_range = (uint32_t)BIT(DRM_COLOR_YCBCR_LIMITED_RANGE),
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,10,59)
		.min_scale = DRM_PLANE_HELPER_NO_SCALING,
		.max_scale = DRM_PLANE_HELPER_NO_SCALING,
#else
		.min_scale = DRM_PLANE_NO_SCALING,
		.max_scale = DRM_PLANE_NO_SCALING,
#endif
		.zpos = 5,
		.watermark = (uint32_t)true,
		.color_mgmt = (uint32_t)true,
		.roi = (uint32_t)true,
	},
	/* DC_REV_2 */
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_display_info dc_hw_displays[1] = {
	/* For DC8200: DC_REV_0, DC_REV_1 and DC_REV_2
     	 * can share a set of display configuration
     	 */
	{
		.name = "Out_ctrl0",
		.id = (uint32_t)DISPLAY_0,
#ifdef CONFIG_HOBOT_CHIP_J5
		.color_formats =
			DRM_COLOR_FORMAT_RGB444 | DRM_COLOR_FORMAT_YCRCB444 |
			DRM_COLOR_FORMAT_YCRCB422 | DRM_COLOR_FORMAT_YCRCB420,
#endif

#ifdef CONFIG_HOBOT_CHIP_J6X
		.color_formats =
			DRM_COLOR_FORMAT_RGB444 | DRM_COLOR_FORMAT_YCBCR444 |
			DRM_COLOR_FORMAT_YCBCR422 | DRM_COLOR_FORMAT_YCBCR420,
#endif
		.max_width = MAX_FRAME_IN_WIDTH,
		.max_height = MAX_FRAME_IN_HIGHT,
		.min_scale = FRAC_16_16(1, 1),
		.max_scale = FRAC_16_16(1, 1),
		.background = (uint32_t)true,
		.gamma = (uint32_t)true,
		.bchs = (uint32_t)true,
		.dither = (uint32_t)true,
	},

};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_wb_info dc_hw_wbs[WB_NUM] = {
	/* For DC8200: DC_REV_0, DC_REV_1 and DC_REV_2
	* can share a set of writeback configuration
	*/
	{
		.name = "Write_back0",
		.id = (uint32_t)WB_0,
		.num_formats = (uint32_t)ARRAY_SIZE(wb_formats),
		.formats = wb_formats,
		.modifiers = wb_modifier,
		.max_width = MAX_FRAME_OUTPUT_WIDTH,
		.max_height = MAX_FRAME_OUTPUT_HIGHT,
		.rotation = 0,
		.min_scale = FRAC_16_16(1, 1),
		.max_scale = FRAC_16_16(1, 1),
		.src_mask = 0x1,
	},
	{
		.name = "Write_back1",
		.id = (uint32_t)WB_1,
		.num_formats = (uint32_t)ARRAY_SIZE(wb_formats),
		.formats = wb_formats,
		.modifiers = wb_modifier,
		.max_width = MAX_FRAME_OUTPUT_WIDTH,
		.max_height = MAX_FRAME_OUTPUT_HIGHT,
		.rotation = 0,
		.min_scale = FRAC_16_16(1, 1),
		.max_scale = FRAC_16_16(1, 1),
		.src_mask = 0x2,
	},
};
#endif
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct hb_dc_info dc_info[] = {
	{
#ifdef __linux__
		/* DC_REV_0 */
		.name = "hobot-idu",
		.plane_num = (uint32_t)IDU_CHANNEL_NUM,
		.planes = dc_hw_planes,
		.layer_num = (uint32_t)IDU_CHANNEL_NUM,
		.display_num = 1,
		.displays = dc_hw_displays,
		.wb_num = 2,
		.write_back = dc_hw_wbs,
		.max_bpc = 8,
		.pitch_alignment = 128,
		.addr_alignment = 32,
		.max_blend_layer = (uint32_t)IDU_CHANNEL_NUM,
		.max_gamma_size = 256,
		.gamma_bits = 8,
		.std_color_lut = (uint32_t)true,
		.pipe_sync = (uint32_t)false,
		.mmu_prefetch = (uint32_t)false,
#else
		/* DC_REV_0 */
		.name = "hobot-idu",
		.plane_num = (uint32_t)IDU_CHANNEL_NUM,
		.layer_num = (uint32_t)IDU_CHANNEL_NUM,
		.display_num = 1,
#endif
	},
};

static const struct dc_hw_funcs hw_func;

struct dc_hw *dc_hw_get_hw_data(uint32_t id)
{
	if (id >= IDU_DEV_NUM) {
		return NULL;
	}

	return &idu_hw[id];
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_get_hw_data);

int32_t dc_hw_set_regbase(uint32_t id, void *base)
{
	if (id >= IDU_DEV_NUM) {
		return -EINVAL;
	}

	idu_hw[id].reg_base = base;

	idu_set_ioreg_addr(id, idu_hw[id].reg_base);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t dc_hw_init(uint32_t id)
{
	int32_t ret = 0;
	struct idu_bg_cfg bg = { 0 };
	struct dc_hw *hw;
	/* TBD!
	 * need to get correct chip revision from HW.
	 */
	if (id >= IDU_DEV_NUM) {
		return -EINVAL;
	}

	hw = &idu_hw[id];
	hw->rev = DC_REV_0;
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	hw->info = (struct hb_dc_info *)&dc_info[hw->rev];
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11_8_02
	hw->func = (struct dc_hw_funcs *)&hw_func;
	hw->status = (int32_t)IDU_HW_IDLE;
	osal_spin_init(&hw->hw_lock);

	hw->debugfs = hb_dc_create_debugfs(&hw->debug, (uint8_t)hw->port);
	if (IS_ERR_OR_NULL(hw->debugfs)) {
		IDU_ERR("[P%d]failed to create debugfs\n", id);
		return -EFAULT;
	}

	bg.color = 0x648080; // default is gray
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	bg.dirty = true;
#ifdef CONFIG_HOBOT_CHIP_J5
	ret = clk_prepare_enable(hw->pix_clk);
	if (ret < 0) {
		IDU_ERR("[P%d]Failed to prepare/enable pix_clk [%d].\n", id, ret);
		return ret;
	}

	ret = clk_prepare_enable(hw->ipi_clk);
	if (ret < 0) {
		IDU_ERR("[P%d]Failed to prepare/enable ipi_clk [%d].\n", id, ret);
		goto err_unprepare_pix_clk;
	}

	hw->pix_clk_rate = clk_get_rate(hw->pix_clk);
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	ret = clk_prepare_enable(hw->dpi_clk);
	if (ret < 0) {
		IDU_ERR("[P%d]Failed to prepare/enable dpi_clk [%d].\n", id, ret);
		return ret;
	}

	ret = clk_prepare_enable(hw->apb_clk);
	if (ret < 0) {
		IDU_ERR("[P%d]Failed to prepare/enable apb_clk [%d].\n", id, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unprepare_dpi_clk;
	}

	ret = clk_prepare_enable(hw->axi_clk);
	if (ret < 0) {
		IDU_ERR("[P%d]Failed to prepare/enable apb_clk [%d].\n", id, ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unprepare_apb_clk;

	}

	hw->pix_clk_rate = clk_get_rate(hw->dpi_clk);
#else
	hw->pix_clk_rate = MAX_DPI_CLK;
#endif

	// step1: disable output
	ret = idu_hw_enable_refresh(id, 0);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unprepare_clk;
	}

	// step2: set background
	ret = idu_hw_config_background(id, &bg);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_unprepare_clk;
	}

	return 0;

err_unprepare_clk:

#ifdef CONFIG_HOBOT_CHIP_J5
	clk_disable_unprepare(hw->ipi_clk);

err_unprepare_pix_clk:
	clk_disable_unprepare(hw->pix_clk);
#else
#ifndef CONFIG_DISP_SPARKLER_DEBUG
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	clk_disable_unprepare(hw->axi_clk);
err_unprepare_apb_clk:
	clk_disable_unprepare(hw->apb_clk);
err_unprepare_dpi_clk:
	clk_disable_unprepare(hw->dpi_clk);
#endif
#endif
#endif

	return ret;
}

struct dc_hw* dc_hw_register(uint32_t id, struct device *dev)
{
	struct dc_hw *hw;

	if (id >= IDU_DEV_NUM) {
		return NULL;
	}

	hw = &idu_hw[id];
	osal_spin_lock(&hw->hw_lock);
	if (hw->status & IDU_HW_USED) {
		osal_spin_unlock(&hw->hw_lock);
		return NULL;
	}
	hw->status = (hw->status | IDU_HW_USED);
	hw->cur_dev = dev;
	osal_spin_unlock(&hw->hw_lock);

	return hw;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_register);

int32_t dc_hw_unregister(struct dc_hw *hw)
{
	if (IS_ERR_OR_NULL(hw)) {
		return -ENOMEM;
	}

	osal_spin_lock(&hw->hw_lock);
	hw->status = (hw->status & (~IDU_HW_USED));
	hw->cur_dev = NULL;
	osal_spin_unlock(&hw->hw_lock);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_unregister);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t dc_hw_fusa_register(int32_t port, struct dc_hw_fusa_ops *ops)
{
	struct dc_hw *hw = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port < 0 || port >= IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	hw = &idu_hw[port];
	hw->fusa_ops.fusa_start = ops->fusa_start;
	hw->fusa_ops.fusa_stop = ops->fusa_stop;
	hw->fusa_ops.fusa_clear = ops->fusa_clear;
	hw->fusa_ops.monitor_start = ops->monitor_start;
	hw->fusa_ops.monitor_stop = ops->monitor_stop;
	hw->fusa_ops.input_status_report = ops->input_status_report;
	hw->fusa_ops.output_status_report = ops->output_status_report;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_fusa_register);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t dc_hw_fusa_unregister(int32_t port)
{
	struct dc_hw *hw = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port < 0 || port >= IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	hw = &idu_hw[port];
	hw->fusa_ops.fusa_start = NULL;
	hw->fusa_ops.fusa_stop = NULL;
	hw->fusa_ops.fusa_clear = NULL;
	hw->fusa_ops.monitor_start = NULL;
	hw->fusa_ops.monitor_stop = NULL;
	hw->fusa_ops.input_status_report = NULL;
	hw->fusa_ops.output_status_report = NULL;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_fusa_unregister);

int32_t dc_hw_fusa_suspend(int32_t port)
{
	struct dc_hw *hw = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port < 0 || port >= IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	hw = &idu_hw[port];
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS],  ## violation reason SYSSW_V_11.9_01
	if (hw->fusa_ops.fusa_stop)
		(void)hw->fusa_ops.fusa_stop(port);

	return 0;
}

int32_t dc_hw_fusa_resume(int32_t port)
{
	struct dc_hw *hw = NULL;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (port < 0 || port >= IDU_DEV_NUM) {
		IDU_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	hw = &idu_hw[port];
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS],  ## violation reason SYSSW_V_11.9_01
	if (hw->fusa_ops.fusa_clear)
		(void)hw->fusa_ops.fusa_clear(port);
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS],  ## violation reason SYSSW_V_11.9_01
	if (hw->fusa_ops.fusa_start)
		(void)hw->fusa_ops.fusa_start(port);

	return 0;
}

int32_t dc_hw_deinit(uint32_t id)
{
	struct dc_hw *hw = &idu_hw[id];

#ifdef CONFIG_HOBOT_CHIP_J5
	/* Nothing to do */

	clk_disable_unprepare(hw->pix_clk);
	clk_disable_unprepare(hw->ipi_clk);
#else
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	clk_disable_unprepare(hw->dpi_clk);
	clk_disable_unprepare(hw->apb_clk);
	clk_disable_unprepare(hw->axi_clk);
#endif
#endif
	debugfs_remove(hw->debugfs);

	return 0;
}

int32_t dc_hw_update_plane(struct dc_hw *hw, uint32_t plane_index, struct idu_channel_base_cfg *chan_base,
			struct idu_channel_address_cfg *chan_addr,
			struct idu_scaling_ex_cfg *scale,
			struct idu_position_cfg *pos)
{
	struct dc_hw_plane *plane = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -EINVAL;
	}

	plane = &hw->plane[plane_index];

	if (NULL != plane) {
		if (NULL != chan_addr) {
			memcpy(&plane->chan_addr, chan_addr, sizeof(*chan_addr) - sizeof(chan_addr->dirty));
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			plane->chan_addr.dirty = true;
		}

		if (NULL != chan_base) {
			memcpy(&plane->chan_base, chan_base, sizeof(*chan_base) - sizeof(chan_base->dirty));
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			plane->chan_base.dirty = true;
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if (NULL != scale) {
			if (plane_index != (uint32_t)IDU_CHANNEL3 && plane_index != (uint32_t)IDU_CHANNEL4) {
				memcpy(&plane->scale, scale, sizeof(*scale) - sizeof(scale->dirty));
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				plane->scale.dirty = true;
			}
		}
#endif
		if (NULL != pos) {
			memcpy(&plane->pos, pos,
			       sizeof(*pos) - sizeof(pos->dirty));
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			plane->pos.dirty = true;
		}
	}

	return 0;
}

int32_t dc_hw_update_roi(struct dc_hw *hw, uint32_t plane_index, struct idu_roi_cfg *roi)
{
	struct dc_hw_plane *plane = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -ENODEV;
	}

	plane = &hw->plane[plane_index];

	if (NULL != plane) {
		memcpy(&plane->roi, roi, sizeof(*roi) - sizeof(roi->dirty));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		plane->roi.dirty = true;
	} else {
		IDU_ERR("[P%d][L%d]ROI is NULL.\n", hw->port, plane_index);
		return -EINVAL;
	}

	return 0;
}

int32_t dc_hw_update_display_bchs(struct dc_hw *hw, struct idu_bchs_cfg *bchs)
{
	struct dc_hw_display *display = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -EINVAL;
	}

	display = &hw->display;

	if (NULL != display && NULL != bchs) {
		memcpy(&display->bchs, bchs,
		       sizeof(*bchs) - sizeof(bchs->dirty));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		display->bchs.dirty = true;
	} else {
		IDU_ERR("[P%d]BCHS is NULL.\n", hw->port);
		return -EINVAL;
	}

	return 0;
}

int32_t dc_hw_update_display_dither(struct dc_hw *hw,  struct idu_dither_cfg *dither)
{
	struct dc_hw_display *display = &hw->display;

	if (NULL != display && NULL != dither) {
		memcpy(&display->dither, dither,
		       sizeof(*dither) - sizeof(dither->dirty));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		display->dither.dirty = true;
	} else {
		IDU_ERR("[P%d]Dither is NULL.\n", hw->port);
		return -EINVAL;
	}

	return 0;
}

int32_t dc_hw_update_keycolor(struct dc_hw *hw, uint32_t plane_index,
			   struct idu_keycolor_cfg *keycolor)
{
	struct dc_hw_plane *plane = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -EINVAL;
	}

	plane = &hw->plane[plane_index];

	if (NULL != plane && NULL != keycolor) {
		memcpy(&plane->keycolor, keycolor,
			sizeof(*keycolor) - sizeof(keycolor->dirty));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		plane->keycolor.dirty = true;
	} else {
		IDU_ERR("[P%d]Keycolor is NULL.\n", hw->port);
		return -EINVAL;
	}

	return 0;
}

int32_t dc_hw_update_plane_alpha_blending(
	struct dc_hw *hw, uint32_t plane_index, struct idu_alpha_blending_cfg *alpha_blending)
{
	struct dc_hw_plane *plane = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -EINVAL;
	}

	plane = &hw->plane[plane_index];

	if (NULL != plane && NULL != alpha_blending) {
		memcpy(&plane->alpha_blending, alpha_blending,
		       sizeof(*alpha_blending) - sizeof(alpha_blending->dirty));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		plane->alpha_blending.dirty = true;
	} else {
		IDU_ERR("[P%d]Alpha blending is NULL.\n", hw->port);
		return -EINVAL;
	}

	return 0;
}

int32_t dc_hw_update_display_background(struct dc_hw *hw, struct idu_bg_cfg *bgcolor)
{
	struct dc_hw_display *display = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -EINVAL;
	}

	display = &hw->display;

	if (NULL != display && NULL != bgcolor) {
		memcpy(&display->bg, bgcolor,
		       sizeof(*bgcolor) - sizeof(bgcolor->dirty));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		display->bg.dirty = true;
	} else {
		IDU_ERR("[P%d]Background is NULL.\n", hw->port);
		return -EINVAL;
	}

	return 0;
}

int32_t dc_hw_update_gamma(struct dc_hw *hw, uint16_t index, uint16_t r, uint16_t g, uint16_t b)
{
	struct dc_hw_display *display = &hw->display;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("[P%d]dc hw is NULL.\n", index);
		return -EINVAL;
	}

	if (index >= (uint16_t)hw->info->max_gamma_size) {
		IDU_ERR("[P%d]Gamma size is error.\n", hw->port);
		return -EINVAL;
	}

	display->gamma.gamma_val[index][0] = r;
	display->gamma.gamma_val[index][1] = g;
	display->gamma.gamma_val[index][2] = b;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	display->gamma.dirty = true;

	return 0;
}

int32_t dc_hw_enable_gamma(struct dc_hw *hw, bool enable)
{
	struct dc_hw_display *display = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -ENODEV;
	}
	display = &hw->display;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	display->gamma.enable = enable;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	display->gamma.dirty = true;

	return 0;
}

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief copy dc_hw_display structure and call set display set function
*
* @param[in] hw:
* @param[in] display:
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
int32_t dc_hw_setup_display(struct dc_hw *hw, struct dc_hw_display *display)
{
	int32_t ret;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -ENODEV;
	}

	memcpy(&hw->display, display, sizeof(*display));

	ret = hw->func->display(hw); // setup_display
	if (ret != 0) {
		IDU_ERR("[P%d]Set DC configuration error.\n", hw->port);
		return -EINVAL;
	}

	ret = hw->func->enable(hw);
	if (ret != 0) {
		IDU_ERR("[P%d]Control DC output error.\n", hw->port);
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_setup_display);

int32_t dc_hw_enable_interrupt(uint32_t id, bool enable)
{
	int32_t ret;

	ret = idu_hw_enable_irq(id, enable, 0xFFFFFFFF);
	if (ret != 0) {
		IDU_ERR("[%d]Enable irq error.\n", id);
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_enable_interrupt);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t dc_hw_ctrl_interrupt(uint32_t id, uint32_t mask, bool enable)
{
	int32_t ret;

	ret = idu_hw_enable_irq(id, enable, mask);
	if (ret != 0) {
		IDU_ERR("[%d]Ctrl irq error.\n", id);
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_ctrl_interrupt);

int32_t dc_hw_clear_interrupt(uint32_t id)
{
	uint32_t regval;
	int32_t ret;

	ret = idu_hw_get_irq_status(id, &regval);
	if (ret != 0) {
		IDU_ERR("[P%d]Get irq error.\n", id);
		return -EINVAL;
	}

	ret = idu_hw_clear_irq_status(id, regval);
	if (ret != 0) {
		IDU_ERR("[P%d]Clear irq error.\n", id);
		return -EINVAL;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_clear_interrupt);

uint32_t dc_hw_get_irq_status(uint32_t id)
{
	uint32_t irq_status = 0;

	idu_hw_get_irq_status(id, &irq_status);

	return  irq_status;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_get_irq_status);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t dc_hw_clear_irq_status(uint32_t id, uint32_t irq_status)
{
	int32_t ret;

	ret = idu_hw_clear_irq_status(id, irq_status);
	if (ret != 0) {
		IDU_ERR("[P%d]Clear irq error.\n", id);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_clear_irq_status);

static int32_t gamma_ex_commit(struct dc_hw *hw)
{
	uint32_t ret = 0;

	if (hw->display.gamma.dirty != false) {
		ret = (uint32_t)idu_hw_config_gamma(hw->port, &hw->display.gamma);
		if (ret != 0U) {
			return -EINVAL;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		hw->display.gamma.dirty = false;
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t dc_hw_plane_set_rd_channel(struct dc_hw *hw, int32_t layer)
{
	int32_t ret = 0;
	uint32_t idu_index = hw->port;
	struct dc_hw_plane *plane = &hw->plane[layer];
	if ((0U != plane->chan_addr.yuv_address[0]) && (plane->chan_base.enable != 0u)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = idu_hw_config_rd_address(idu_index, layer,
						 plane->chan_addr.yuv_address);
		if (0 != ret) {
			IDU_ERR("[P%d]Set layer%d rdaddr %pK filed[%d].\n", hw->port, layer, plane->chan_addr.yuv_address, ret);
			return ret;
		}

		ret = dc_hw_plane_enable(hw, (uint32_t)layer, plane->chan_base.enable);
		if (ret < 0) {
			IDU_ERR("[P%d]enable plane%d failed[%d]\n", hw->port, layer, ret);
			return ret;
		}
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]Set plane%d read addr 0x%x\n", hw->port, layer, plane->chan_addr.yuv_address[0]);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]Disable rd channel%d, because (set disable = %d || no addr = %d)\n", hw->port, layer,
			 plane->chan_base.enable,
			 plane->chan_addr.yuv_address[0] == 0U);
		ret = dc_hw_plane_enable(hw, (uint32_t)layer, 0);	//can't enable rd without addr config
		if (ret < 0) {
			IDU_ERR("[P%d]diable plane%d failed[%d]\n", idu_index, layer, ret);
			return ret;
		}
	}


	idu_hw_update(idu_index);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_plane_set_rd_channel);
#if 0
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t dc_hw_soft_reset_rd_channel(struct dc_hw *hw, uint32_t channel_id)
{
	return idu_hw_reset_rd_config(hw->port, channel_id);
}
#endif
int32_t dc_hw_soft_reset_rd(struct dc_hw *hw)
{
	int32_t ret;
	uint32_t i;
	struct dc_hw_plane *plane;
	struct idu_bg_cfg *bg;

	for (i = 0; i < hw->info->plane_num; i++) {
		plane = &hw->plane[i];
		plane->chan_addr.yuv_address[0] = 0;
		plane->chan_addr.yuv_address[1] = 0;
		plane->chan_addr.yuv_address[2] = 0;

		ret = idu_hw_reset_rd_config(hw->port, i);
		if (0 != ret) {
			IDU_ERR("[S%d]Filed to reset channel%d", hw->port, i);
			return ret;
		}
	}

	bg = &hw->display.bg;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	bg->mode = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	bg->color = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	bg->dirty = true;
	ret = idu_hw_config_background(hw->port, bg);
	if (0 != ret) {
		IDU_ERR("[S%d]Filed to reset background", hw->port);
		return ret;
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_soft_reset_rd);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t dc_hw_plane_enable(struct dc_hw *hw, uint32_t layer, uint32_t enable)
{
	struct dc_hw_plane *plane = NULL;
	int32_t ret = 0;
	uint32_t idu_index = 0;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("struct dc_hw is NULL or ERR\n");
		return -EINVAL;
	}

	plane = &hw->plane[layer];
	idu_index = hw->port;

	if ((0U != plane->chan_addr.yuv_address[0]) && (enable != 0u)) {
		ret = idu_hw_config_channel_enable(idu_index, layer, 1);
		if (ret) {
			IDU_ERR("[P%d]Set layer config enable %d failed\n", idu_index, 1);
			return -EINVAL;
		}

		if (plane->chan_base.mirror_en) {
			ret = idu_hw_config_mirror_enable(idu_index, layer, 1);
			if (ret) {
				IDU_ERR("[P%d]Set layer mirror enable %d failed\n", idu_index, 1);
				return -EINVAL;
			}
		}

		if (plane->chan_base.flip_en) {
			ret = idu_hw_config_flip_enable(idu_index, layer, 1);
			if (ret) {
				IDU_ERR("[P%d]Set layer flip enable %d failed\n", idu_index, 1);
				return -EINVAL;
			}
		}

	} else {
		ret = idu_hw_config_channel_enable(idu_index, layer, 0);
		if (ret) {
			IDU_ERR("[P%d]Set layer config enable %d failed\n", idu_index, enable);
			return -EINVAL;
		}

		ret = idu_hw_config_mirror_enable(idu_index, layer, 0);
		if (ret) {
			IDU_ERR("[P%d]Set layer mirror enable %d failed\n", idu_index, enable);
			return -EINVAL;
		}

		ret = idu_hw_config_flip_enable(idu_index, layer, 0);
		if (ret) {
			IDU_ERR("[P%d]Set layer flip enable %d failed\n", idu_index, enable);
			return -EINVAL;
		}
	}

	idu_hw_update(idu_index);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_plane_enable);

static int32_t plane_base_commit(struct dc_hw *hw, uint32_t layer)
{
	struct dc_hw_plane *plane = NULL;
	int32_t ret = 0;

	plane = &hw->plane[layer];

	if (plane->chan_base.dirty) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]config layer%d channel base\n", hw->port, layer);
		// step1. set framebuffer's physical address, need fixup

		// step2. set width and height

		// step3. set input format, big endian, yuv color space, flip/mirror
		// enable plane
		// set image width, set plane threshold
		// set format
		// when it is RGB channel, configure endian, rgb565torgb888, bt601to709
		// when format is FORMAT_8BPP, configure color palette
		ret = idu_hw_config_base(hw->port, layer, &plane->chan_base);
		if (ret < 0) {
			IDU_ERR("[P%d]Config idu%d_ich%d error, ret %d.\n", hw->port, hw->port, layer, ret);
			return ret;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		plane->chan_base.dirty = false;

	}

	return 0;
}

static int32_t plane_pos_commit(struct dc_hw *hw, uint32_t layer)
{
	struct dc_hw_plane *plane = NULL;
	uint32_t port = hw->port;
	int32_t ret = 0;

	plane = &hw->plane[layer];

	if (plane->pos.dirty) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]config layer%d pos\n", port, layer);
		ret = idu_hw_config_position(port, layer, &plane->pos);
		if (ret < 0) {
			return ret;
		}
	}

	return 0;
}

static int32_t plane_alphablend_commit(struct dc_hw *hw, uint32_t layer)
{
	struct dc_hw_plane *plane = NULL;
	uint32_t port = hw->port;
	int32_t ret = 0;

	plane = &hw->plane[layer];

	if (plane->alpha_blending.dirty) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]config layer%d alpha_blending\n", port, layer);
		ret = idu_hw_config_alpha_blend(port,
						layer,
						&plane->alpha_blending);
		if (ret < 0) {
			return ret;
		}
	}

	return 0;
}

static int32_t plane_keycolor_commit(struct dc_hw *hw, uint32_t layer)
{
	struct dc_hw_plane *plane = NULL;
	uint32_t port = hw->port;
	int32_t ret = 0;

	plane = &hw->plane[layer];

	if (plane->keycolor.dirty) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]config layer%d keycolor\n", port, layer);
		ret = idu_hw_config_keycolor(port, layer,
					&plane->keycolor);
		if (ret < 0) {
			return ret;
		}
	}

	return 0;
}

static int32_t plane_roi_commit(struct dc_hw *hw, uint32_t layer)
{
	struct dc_hw_plane *plane = NULL;
	uint32_t port = hw->port;
	int32_t ret = 0;

	plane = &hw->plane[layer];

	if (plane->roi.dirty) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]config layer%d roi\n", port, layer);
		ret = idu_hw_config_roi(port, layer,
					&plane->roi);
		if (ret < 0) {
			return ret;
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		plane->scale.src_width = plane->roi.width;
		plane->scale.src_height = plane->roi.height;
		if (layer != (uint32_t)IDU_CHANNEL3 && layer != (uint32_t)IDU_CHANNEL4)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			plane->scale.dirty = true;
#endif
	}

	return 0;
}
#ifdef CONFIG_HOBOT_CHIP_J6X
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t plane_scale_commit(struct dc_hw *hw, uint32_t layer)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	struct dc_hw_plane *plane = NULL;
	uint32_t port = hw->port;
	int32_t ret = 0;

	plane = &hw->plane[layer];

	if (plane->scale.dirty) {
		if (layer != (uint32_t)IDU_CHANNEL3 && layer != (uint32_t)IDU_CHANNEL4) {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			IDU_DBG("[P%d]config layer%d scale\n", port, layer);
			ret = idu_hw_config_scaling_ex(port, layer, &plane->scale);
			if (ret < 0) {
				return ret;
			}
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			plane->scale.dirty = false;
			IDU_WARN("[P%d]Plane-%d don't support upscale\n", port, layer);
		}

	}
#endif
	return 0;
}
#endif


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t dc_hw_plane_commit(struct dc_hw *hw, uint32_t layer)
{
	struct dc_hw_plane *plane = NULL;
	int32_t ret = 0;
	uint32_t idu_index = 0;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("struct dc_hw is NULL or ERR\n");
		return -EINVAL;
	}

	plane = &hw->plane[layer];
	idu_index = hw->port;

	ret = plane_base_commit(hw, layer);
	if (ret)
		return ret;

	// step5. set display position
	ret = plane_pos_commit(hw, layer);
	if (ret)
		return ret;

	// step6. set alpha blending
	ret = plane_alphablend_commit(hw, layer);
	if (ret)
		return ret;


	// step7. set keycolor
	ret = plane_keycolor_commit(hw, layer);
	if (ret)
		return ret;

	// step8. set roi
	ret = plane_roi_commit(hw, layer);
	if (ret)
		return ret;


	ret = dc_hw_plane_set_rd_channel(hw, (int32_t)layer);
	if (ret != 0) {
		IDU_ERR("[P%d]set rd channel failed\n", idu_index);
		return ret;
	}

#ifdef CONFIG_HOBOT_CHIP_J6X
	// step9. set up-scaling
	ret = plane_scale_commit(hw, layer);
	if (ret) {
		return ret;
	}
#endif
	idu_hw_update(idu_index);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_plane_commit);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t plane_commit(struct dc_hw *hw)
{
	uint32_t layer_num = hw->info->layer_num;
	uint32_t i;
	uint32_t idu_index = hw->port;
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	IDU_DBG("[P%d][L%d]plane commit begin\n", idu_index, layer_num);

	for (i = 0; i < layer_num; i++) {
		ret = dc_hw_plane_commit(hw, i);
		if (ret != 0) {
			IDU_ERR("[P%d][L%d]plane commit failed\n", idu_index, i);
			return ret;
		}

	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	IDU_DBG("[P%d][L%d]plane commit end\n", idu_index, layer_num);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hb_dc_hw_ctrl_display(struct dc_hw *hw)
{
	uint32_t id = hw->port;
	int32_t ret = 0;

	if (hw->display.enable) {
		if (hw->debug.trace_log) {
			idu_dump_reg(hw->port);
		}

		ret = idu_hw_enable_refresh(id, 1);
		if (ret < 0) {
			return ret;
		}
#ifdef CONFIG_HOBOT_CHIP_J5
		ret = idu_hw_config_output_sel(id, 1);
		if (ret < 0) {
			return ret;
		}
#endif
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]Enable display output.\n", id);
	} else {
		ret = idu_hw_enable_refresh(id, 0);
		if (ret < 0) {
			return ret;
		}
#ifdef CONFIG_HOBOT_CHIP_J5
		ret = idu_hw_config_output_sel(id, 0);
		if (ret < 0) {
			return ret;
		}
#endif
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]Disable display output.\n", id);
	}

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_dc_hw_ctrl_display);

static enum idu_format_dpi_e bus_format_to_dpi_format(uint32_t format)
{
	enum idu_format_dpi_e dpi_cfg;

	switch (format) {
#ifdef __linux__
			case MEDIA_BUS_FMT_RGB565_1X16:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = DPI_RGB888;
				break;
			case MEDIA_BUS_FMT_RGB666_1X18:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = DPI_RGB666CFG1;
				break;
			case MEDIA_BUS_FMT_RGB666_1X24_CPADHI:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = DPI_RGB666CFG2;
				break;
			case MEDIA_BUS_FMT_RGB888_1X24:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = DPI_RGB888;
				break;
			case MEDIA_BUS_FMT_RGB101010_1X30:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = DPI_RGB565_CFG2;
				break;
			case MEDIA_BUS_FMT_RGB121212_1X36:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = DPI_RGB565_CFG3;
				break;
#endif
			default:
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				dpi_cfg = format; // if j5, default need modify
				break;
		}

	return dpi_cfg;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t hb_dc_hw_setup_display(struct dc_hw *hw)
{
	uint32_t id = hw->port;
	enum idu_format_dpi_e dpi_cfg;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint64_t clk_rate;
	uint64_t get_clk = 0;
#endif
	struct idu_output_cfg output_cfg;

	int32_t ret = 0;
#ifdef CONFIG_HOBOT_CHIP_J5
	if (hw->pix_clk_rate != hw->display.mode_clock * 1000) {
		clk_rate = clk_round_rate(hw->pix_clk,  hw->display.mode_clock * 1000U);
		clk_set_rate(hw->pix_clk, clk_rate);
		hw->pix_clk_rate = clk_get_rate(hw->pix_clk);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_DBG("[P%d]Enable actual pix_clk = %lld\n", id, hw->pix_clk_rate);
		clk_set_rate(hw->ipi_clk, clk_rate);
		hw->ipi_clk_rate = clk_get_rate(hw->ipi_clk);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_DBG("[P%d]Enable actual ipi_clk = %lld\n", id, hw->ipi_clk_rate);
	}
#else
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	get_clk = clk_get_rate(hw->dpi_clk);
	if (hw->pix_clk_rate != ((uint64_t)hw->display.mode_clock * 1000U)
		 || get_clk != hw->pix_clk_rate) {
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_DBG("[P%d] Try to set pix clk = %d", id, hw->display.mode_clock);
		clk_rate = (uint64_t)clk_round_rate(hw->dpi_clk,  ((ulong)hw->display.mode_clock * (ulong)1000U));
		clk_set_rate(hw->dpi_clk, clk_rate);
		hw->pix_clk_rate = clk_get_rate(hw->dpi_clk);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		IDU_DBG("[P%d]Enable actual pix_clk = %lld\n", id, hw->pix_clk_rate);
	}
#endif
#endif
	if (hw->display.enable) {
		dpi_cfg = bus_format_to_dpi_format(hw->display.bus_format);
#ifdef  CONFIG_HOBOT_CHIP_J5
		dpi_cfg = hw->display.bus_format;
#endif
		output_cfg.one_shot_en = (uint8_t)hw->display.oneshot_en;
		output_cfg.bt601_709_sel = hw->display.bt601_709_sel;
		output_cfg.format = dpi_cfg;
		output_cfg.width = hw->display.h_active;
		output_cfg.height = hw->display.v_active;

		// the relationship between hbp/hfp.hsw and h_sync_start/h_sync_end/h_total is as follows
		/*
	*              Active                 Front           Sync           Back
	*              Region                 Porch                          Porch
	*     <-----------------------><----------------><-------------><-------------->
	*       //////////////////////|
	*      ////////////////////// |
	*     //////////////////////  |..................               ................
	*                                                _______________
	*     <----- [hv]display ----->
	*     <------------- [hv]sync_start ------------>
	*     <--------------------- [hv]sync_end --------------------->
	*     <-------------------------------- [hv]total ----------------------------->*
	*/
		output_cfg.hbp = ((uint32_t)hw->display.h_total - (uint32_t)hw->display.h_sync_end);
		output_cfg.hfp = ((uint32_t)hw->display.h_sync_start - (uint32_t)hw->display.h_active);
		output_cfg.hsw = ((uint32_t)hw->display.h_sync_end - (uint32_t)hw->display.h_sync_start);
		output_cfg.vbp = ((uint32_t)hw->display.v_total - (uint32_t)hw->display.v_sync_end);
		output_cfg.vfp = ((uint32_t)hw->display.v_sync_start - (uint32_t)hw->display.v_active);
		output_cfg.vsw = ((uint32_t)hw->display.v_sync_end -  (uint32_t)hw->display.v_sync_start);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		output_cfg.dirty = true;

		//1 configure one-shot, output format, output width/height, display timings
		ret = idu_hw_config_output(id, &output_cfg);
		if (ret < 0) {
			return ret;
		}

		//2 configure bg/bchs/gamma/dither
		ret = idu_hw_config_background(id, &hw->display.bg);
		if (ret < 0) {
			return ret;
		}

		ret = idu_hw_config_bchs(id, &hw->display.bchs);
		if (ret < 0) {
			return ret;
		}

		ret = idu_hw_config_gamma(id, &hw->display.gamma);
		if (ret < 0) {
			return ret;
		}

		ret = idu_hw_config_dither(id, &hw->display.dither);
		if (ret < 0) {
			return ret;
		}
	}
	idu_hw_update(hw->port);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_dc_hw_setup_display);
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct dc_hw_funcs hw_func = {
	.gamma = &gamma_ex_commit,
	.plane = &plane_commit,
	.display = &hb_dc_hw_setup_display,
	.enable = &hb_dc_hw_ctrl_display,
};

/**
* @NO{S12E01C02U}
* @ASIL{B}
* @brief config gamma and plane register
*
* @param[in] hw: display controller hardware abstract structure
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
int32_t dc_hw_commit(struct dc_hw *hw)
{
	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -ENODEV;
	}

	hw->func->gamma(hw); // gamma_ex_commit(struct dc_hw *hw)
	hw->func->plane(hw); // plane_commit(struct dc_hw *hw)
	idu_hw_update(hw->port);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t dc_hw_trigger_oneshot(struct dc_hw *hw)
{
	int32_t ret = 0;

	ret = idu_hw_enable_refresh(hw->port, 1);
	if (ret != 0) {
		IDU_ERR("[P%d]trigger oneshot send failed.\n", hw->port);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_trigger_oneshot);


#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
int32_t dc_hw_setup_capture(struct dc_hw *hw)
{
	int32_t ret;
	struct dc_hw_capture_cfg *capture = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -ENODEV;
	}

	capture = &hw->capture;

	if (hw->capture.paddr[0]) {
		ret = idu_hw_config_wr_address(hw->port, capture->paddr);
		if (0 != ret) {
			IDU_ERR("[P%d]Setup capture config failed.[%d]\n", hw->port, ret);
			return ret;
		}
	}

	ret = idu_hw_config_capture(hw->port, &capture->base);
	if (0 != ret)
		IDU_ERR("[P%d]Setup capture config failed.[%d]\n", hw->port, ret);
	idu_hw_update(hw->port);

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_setup_capture);

void dc_hw_disable_capture(struct dc_hw *hw)
{
	int32_t ret;
	struct dc_hw_capture_cfg *capture = NULL;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return;
	}

	capture = &hw->capture;

	hw->capture.base.enable = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	hw->capture.base.dirty = true;
	ret = idu_hw_config_capture(hw->port, &capture->base);	//Memory may be trampled
	if (0 != ret)
		IDU_ERR("[P%d]Setup capture config failed.[%d]\n", hw->port, ret);
	idu_hw_update(hw->port);

	return;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_disable_capture);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t dc_hw_get_capture_crc(struct dc_hw *hw , uint32_t *crc)
{
	int32_t ret;

	if (IS_ERR_OR_NULL(hw)) {
		IDU_ERR("dc hw is NULL.\n");
		return -ENODEV;
	}

	ret = idu_hw_get_writeback_crc(hw->port, crc);
	if (ret) {
		IDU_ERR("Failed to get writeback crc.[%d]\n", ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20_7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dc_hw_get_capture_crc);
#endif
