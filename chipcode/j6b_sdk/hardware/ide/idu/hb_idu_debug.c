/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifdef __linux__
#include <linux/device.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/debugfs.h>
#include <drm/drm_print.h>
#endif
#include "osal.h"
#include "hb_idu_hw.h"
#include "hb_idu_debug.h"

#ifdef  IDU_PRINT_INFO
#undef IDU_PRINT_INFO
#endif
#define IDU_PRINT_INFO "IDU_DEBUG"

struct hb_dc_debug_priv *g_idu_debug[IDU_DEV_NUM];

static int store_trace_log_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc_debug_priv *debug = (struct hb_dc_debug_priv *)data;

	debug->trace_log = (uint32_t)val;

	return 0;
}
static int show_trace_log_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc_debug_priv *debug = (struct hb_dc_debug_priv *)data;

	*val = debug->trace_log;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(trace_log_enable, show_trace_log_enable, store_trace_log_enable, "%llu\n");

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_debug_config_show(struct seq_file *s, void *unused)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc_debug_priv *debug = (struct hb_dc_debug_priv *)s->private;
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct dc_hw *hw = container_of(debug, struct dc_hw, debug);
	struct dc_hw_plane *plane;
	struct dc_hw_display *display;
	struct dc_hw_capture_cfg *capture;
	uint32_t i;

	for (i = 0; i < hw->info->plane_num; i++) {
		plane = &hw->plane[i];
		seq_printf(s, "Layer %d:\n", i);
		seq_printf(s, "  Base config:\n");
		seq_printf(s, "\t enable: %d\n", plane->chan_base.enable);
		seq_printf(s, "\t format: %d\n", plane->chan_base.format);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
		if (i  ==  (uint32_t)IDU_CHANNEL3 || i == (uint32_t)IDU_CHANNEL4) {
			seq_printf(s, "\t endian_sel: %d\n", plane->chan_base.endian_sel);
			seq_printf(s, "\t 565_convert: %d\n", plane->chan_base.rgb565_convert_sel);
		}
#endif
		seq_printf(s, "\t width: %d\n", plane->chan_base.img_width);
		seq_printf(s, "\t height: %d\n", plane->chan_base.img_height);
		seq_printf(s, "\t xposition: %d\n",  plane->pos.xposition);
		seq_printf(s, "\t yposition: %d\n", plane->pos.yposition);
		seq_printf(s, "\t roi_x: %d\n",  plane->roi.x);
		seq_printf(s, "\t roi_y: %d\n", plane->roi.y);
		seq_printf(s, "\t roi_w: %d\n",  plane->roi.width);
		seq_printf(s, "\t roi_h: %d\n", plane->roi.height);
		seq_printf(s, "\t threshold: %d\n", plane->chan_base.threshold);
		seq_printf(s, "  Alpha-blending config:\n");
		seq_printf(s, "\t overlay_en: %d\n", plane->alpha_blending.ov_en);
		seq_printf(s, "\t overlay_mode: %d\n", plane->alpha_blending.ov_mode);
		seq_printf(s, "\t priority: %d\n", plane->alpha_blending.priority);
		seq_printf(s, "\t alpha_en: %d\n", plane->alpha_blending.alpha_en);
		seq_printf(s, "\t alpha_sel: %d\n", plane->alpha_blending.alpha_sel);
		seq_printf(s, "\t alpha_val: %d\n", plane->alpha_blending.global_alpha);
#ifdef CONFIG_HOBOT_CHIP_J5
		seq_printf(s, "\t keycolor: %d\n", plane->keycolor.keycolor);
#endif
#ifdef CONFIG_HOBOT_CHIP_J6X
		seq_printf(s, "\t keycolor_low: %d\n", plane->keycolor.low);
		seq_printf(s, "\t keycolor_hig: %d\n", plane->keycolor.high);
#endif
		seq_printf(s, "  Pre-process config:\n");
		seq_printf(s, "\t flip: %d\n", plane->chan_base.flip_en);
		seq_printf(s, "\t mirror: %d\n", plane->chan_base.mirror_en);
		seq_printf(s, "\t scale_src_width: %d\n", plane->scale.src_width);
		seq_printf(s, "\t scale_src_height: %d\n", plane->scale.src_height);
		seq_printf(s, "\t scale_dst_width: %d\n", plane->scale.dst_width);
		seq_printf(s, "\t scale_dst_height: %d\n", plane->scale.dst_height);
	}

	display = &hw->display;
	seq_printf(s, "Dpi timing:\n");
	seq_printf(s, "\t Width:%d\n", display->h_active);
	seq_printf(s, "\t Height:%d\n", display->v_active);
	seq_printf(s, "\t HBP:%d\n", display->h_total - display->h_sync_end);
	seq_printf(s, "\t HFP:%d\n", display->h_sync_start - display->h_active);
	seq_printf(s, "\t HS:%d\n", display->h_sync_end - display->h_sync_start);
	seq_printf(s, "\t VBP:%d\n", display->v_total - display->v_sync_end);
	seq_printf(s, "\t VFP:%d\n", display->v_sync_start - display->v_active);
	seq_printf(s, "\t VS:%d\n", display->v_sync_end - display->v_sync_start);
	seq_printf(s, "\t dpi clock:%d\n", display->mode_clock);

	seq_printf(s, "Post-process config:\n");
	seq_printf(s, "   background\n");
	seq_printf(s, "\t mode:%d\n", display->bg.mode);
	seq_printf(s, "\t color:%d\n", display->bg.color);
	seq_printf(s, "   contrast\n");
	seq_printf(s, "\t con_en:%d\n", display->bchs.contrast_en);
	seq_printf(s, "\t con_val:%d\n", display->bchs.contrast_val);
	seq_printf(s, "\t off_con:%d\n", display->bchs.off_contrast);
	seq_printf(s, "   satuation\n");
	seq_printf(s, "\t sat_en:%d\n", display->bchs.saturation_en);
	seq_printf(s, "\t sat_val:%d\n", display->bchs.saturation_val);
	seq_printf(s, "   bright\n");
	seq_printf(s, "\t bri_en:%d\n", display->bchs.bright_en);
	seq_printf(s, "\t bri_val:%d\n", display->bchs.off_bright);
	seq_printf(s, "   hue\n");
	seq_printf(s, "\t hue_en:%d\n", display->bchs.hue_en);
	seq_printf(s, "\t sign:%d\n", display->bchs.theta_sign);
	seq_printf(s, "\t abs:%d\n", display->bchs.theta_abs);
	seq_printf(s, "   gamma\n");
	seq_printf(s, "\t gamma_en:%d\n", display->gamma.enable);
	seq_printf(s, "   dither\n");
	seq_printf(s, "\t dither_en:%d\n", display->dither.enable);
	seq_printf(s, "\t dither_flag:%d\n", display->dither.dither_flag);

	capture = &hw->capture;
	seq_printf(s, "Capture config:\n");
	seq_printf(s, "\t enable:%d\n", capture->base.enable);
	seq_printf(s, "\t source:%d\n", capture->base.source);
	seq_printf(s, "\t format:%d\n", capture->base.format);

	return 0;
}

static int idu_debug_config_open(struct inode *config_inode, struct file *fl)
{
	return single_open(fl, idu_debug_config_show, config_inode->i_private);
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static const struct file_operations debug_config_fops = {
	.open = idu_debug_config_open,
	.read = seq_read,
	.llseek = seq_lseek,
	.release = single_release,
};


static int store_user_palette_enable(void *data, u64 val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc_debug_priv *debug = (struct hb_dc_debug_priv *)data;

	debug->user_palette = (uint32_t)val;

	return 0;
}
static int show_user_palette_enable(void *data, u64 *val)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_dc_debug_priv *debug = (struct hb_dc_debug_priv *)data;

	*val = debug->user_palette;

	return 0;
}
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
DEFINE_SIMPLE_ATTRIBUTE(palette_enable, show_user_palette_enable, store_user_palette_enable, "%llu\n");

struct dentry *hb_dc_create_debugfs(struct hb_dc_debug_priv *debug_priv, uint8_t id)
{
	struct dentry *debugfs = NULL;
	char	devname[16] = {0, };

	snprintf(devname, sizeof(devname), "%s%d", "idu_hw", id);
	debugfs = debugfs_create_dir(devname, NULL);
	if (NULL == debugfs) {
		IDU_ERR("[P%d]%s create debugfs fail\n", id, devname);
		return NULL;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	debugfs_create_file("trace_log", 0644, debugfs, debug_priv, &trace_log_enable);
	debugfs_create_file("config", 0644, debugfs, debug_priv, &debug_config_fops);
	debugfs_create_file("palette", 0644, debugfs, debug_priv, &palette_enable);
	g_idu_debug[id] = debug_priv;
	g_idu_debug[id]->id = id;

	return debugfs;
}