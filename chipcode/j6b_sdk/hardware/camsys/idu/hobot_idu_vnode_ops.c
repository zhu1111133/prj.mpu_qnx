/*
 * hobot-drivers/camsys/idu/hobot_idu_vnode_ops.c
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <osal.h>
#include <vio_config.h>
#include <vio_framemgr.h>
#include <vio_node_api.h>
#include <hobot_vpf_manager.h>
#include <hb_idu_hw.h>
#include <hb_idu_common.h>
#include <hb_mipi_dsi_host.h>
#include <hb_mipi_dsi_host_ops.h>

#include "hb_mipi_csi_device.h"
#include "idu_cfg.h"
#include "hobot_idu_vnode_dev.h"
#include "hobot_idu_vnode_ops.h"
#include "hobot_idu_vnode_debug.h"
#include "hobot_camsys_ops.h"
#if IS_ENABLED(CONFIG_HOBOT_IDE_WRAPPER)
#include "hb_ide_wrapper_drv.h"
#endif

// #define pr_fmt(fmt)    "[IDU_VNODE ops]:" fmt
#define idu_MODULE (13)
#define RST_FLAG (0x3)

#ifdef CONFIG_HOBOT_CHIP_J5
#define MAX_TIMING_PAR (0x3FFu)
#define MAX_CONTRAST_VAL (63u)
#define MAX_UINT8_VAL (255u)
#define MAX_BRIGHT_VAL (0x7fu)
#define MIN_BRIGHT_VAL (0xFFFFFF80u)
#define MAX_CAM_IDU_FREQ (307200000U)
#endif

#ifdef CONFIG_HOBOT_CHIP_J6X
#define MAX_TIMING_PAR (0xFFFu)
#define MAX_CONTRAST_VAL (63u)
#define MAX_UINT8_VAL (255u)
#define MAX_THETA_ABS (180u)
#define MAX_BRIGHT_VAL (0x7fu)
#define MIN_BRIGHT_VAL (0xFFFFFF80u)
#define MAX_CAM_IDU_FREQ (307200000U)
#define DEFAULT_MON_FRAME_CNT (10U)
#endif

static int32_t mipi_csi_tx_pixel_format_to_ide_path_config(uint32_t  fmt,
							uint32_t *datatype);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t disp_channel_cfg_log(struct hobot_idu_dev * idu, channel_base_cfg_t *channel)
{
	uint32_t flow_id = idu->vnode.flow_id;
	uint32_t port = idu->port;

	if (channel->channel >= (uint32_t)IDU_ICHN_NUM) {
		IDU_VNODE_ERR("[S%d][P%d]Invalid channel id %d\n", flow_id, port, channel->channel);
		return -EINVAL;
	}

	IDU_VNODE_INFO("[S%d][P%d]channel%d config:\n", flow_id, port, channel->channel);
	IDU_VNODE_INFO("[S%d][P%d]\t enable: %d\n", flow_id, port, channel->enable);
	IDU_VNODE_INFO("[S%d][P%d]\t pri: %d\n", flow_id, port, channel->pri);
	IDU_VNODE_INFO("[S%d][P%d]\t width: %d\n", flow_id, port, channel->width);
	IDU_VNODE_INFO("[S%d][P%d]\t height: %d\n", flow_id, port, channel->height);
	IDU_VNODE_INFO("[S%d][P%d]\t xposition: %d\n", flow_id, port, channel->xposition);
	IDU_VNODE_INFO("[S%d][P%d]\t yposition: %d\n", flow_id, port, channel->yposition);
	IDU_VNODE_INFO("[S%d][P%d]\t format: %d\n", flow_id, port, channel->format);
	IDU_VNODE_INFO("[S%d][P%d]\t alpha: %d\n", flow_id, port, channel->alpha);
#ifdef CONFIG_HOBOT_CHIP_J6X
	IDU_VNODE_INFO("[S%d][P%d]\t keycolor_low: %d\n", flow_id, port, channel->keycolor_low);
	IDU_VNODE_INFO("[S%d][P%d]\t keycolor_hig: %d\n", flow_id, port, channel->keycolor_hig);
#endif
#ifdef CONFIG_HOBOT_CHIP_J5
	IDU_VNODE_INFO("[S%d][P%d]\t keycolor_hig: %d\n", flow_id, port, channel->keycolor);
#endif
	IDU_VNODE_INFO("[S%d][P%d]\t alpha_sel: %d\n", flow_id, port, channel->alpha_sel);
	IDU_VNODE_INFO("[S%d][P%d]\t ov_en: %d\n", flow_id, port, channel->ov_en);
	IDU_VNODE_INFO("[S%d][P%d]\t ov_mode: %d\n", flow_id, port, channel->ov_mode);
	IDU_VNODE_INFO("[S%d][P%d]\t alpha_en: %d\n", flow_id, port, channel->alpha_en);
	IDU_VNODE_INFO("[S%d][P%d]\t global_alpha: %d\n", flow_id, port, channel->global_alpha);
#ifdef CONFIG_HOBOT_CHIP_J6X
	IDU_VNODE_INFO("[S%d][P%d]\t crop_x: %d\n", flow_id, port, channel->crop_x);
	IDU_VNODE_INFO("[S%d][P%d]\t crop_y: %d\n", flow_id, port, channel->crop_y);
#endif
	IDU_VNODE_INFO("[S%d][P%d]\t crop_width: %d\n", flow_id, port, channel->crop_width);
	IDU_VNODE_INFO("[S%d][P%d]\t crop_height: %d\n", flow_id, port, channel->crop_height);
	IDU_VNODE_INFO("[S%d][P%d]\t rotation: %d\n", flow_id, port, channel->rotation);
#ifdef CONFIG_HOBOT_CHIP_J6X
	IDU_VNODE_INFO("[S%d][P%d]\t up_scaling_enable: %d\n", flow_id, port, channel->up_scaling_enable);
	IDU_VNODE_INFO("[S%d][P%d]\t dst_width: %d\n", flow_id, port, channel->dst_width);
	IDU_VNODE_INFO("[S%d][P%d]\t dst_height: %d\n", flow_id, port, channel->dst_height);
#endif

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void disp_capture_cfg_log(struct hobot_idu_dev * idu, struct writeback_channel_cfg_s *cfg)
{
	uint32_t flow_id = idu->vnode.flow_id;
	uint32_t port = idu->port;

	IDU_VNODE_INFO("[S%d][P%d]capture config:\n", flow_id, port);
	IDU_VNODE_INFO("[S%d][P%d]\t enable: %d\n", flow_id, port, cfg->enable);
	IDU_VNODE_INFO("[S%d][P%d]\t point: %d\n", flow_id, port, cfg->point);
	IDU_VNODE_INFO("[S%d][P%d]\t format: %d\n", flow_id, port, cfg->format);
	IDU_VNODE_INFO("[S%d][P%d]\t external_buf: %d\n", flow_id, port, 0);
	IDU_VNODE_INFO("[S%d][P%d]\t buf paddr[0]: 0x%x\n", flow_id, port, cfg->paddr[0]);
	IDU_VNODE_INFO("[S%d][P%d]\t buf paddr[1]: 0x%x\n", flow_id, port, cfg->paddr[1]);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static void disp_output_cfg_log(struct hobot_idu_dev * idu, struct output_cfg_s *cfg)
{
	uint32_t flow_id = idu->vnode.flow_id;
	uint32_t port = idu->port;

	IDU_VNODE_INFO("[S%d][P%d]output config:\n", flow_id, port);
	IDU_VNODE_INFO("[S%d][P%d]\t enable: %d\n", flow_id, port, cfg->enable);
	IDU_VNODE_INFO("[S%d][P%d]\t out format: %d\n", flow_id, port, cfg->out_format);
	IDU_VNODE_INFO("[S%d][P%d]\t bgcolor: %d\n", flow_id, port, cfg->bgcolor);
	IDU_VNODE_INFO("[S%d][P%d]\t bgmode: %d\n", flow_id, port, cfg->bgmode);
	IDU_VNODE_INFO("[S%d][P%d]\t out_sel: %d\n", flow_id, port, cfg->out_sel);
	IDU_VNODE_INFO("[S%d][P%d]\t width: %d\n", flow_id, port, cfg->width);
	IDU_VNODE_INFO("[S%d][P%d]\t height: %d\n", flow_id, port, cfg->height);

	IDU_VNODE_INFO("[S%d][P%d]\t ppcon1 config\n", flow_id, port);
	IDU_VNODE_INFO("[S%d][P%d]\t\t dithering_flag: %d\n", flow_id, port, cfg->ppcon1.dithering_flag);
	IDU_VNODE_INFO("[S%d][P%d]\t\t dithering_en: %d\n", flow_id, port, cfg->ppcon1.dithering_en);
	IDU_VNODE_INFO("[S%d][P%d]\t\t gamma_en: %d\n", flow_id, port, cfg->ppcon1.gamma_en);
	IDU_VNODE_INFO("[S%d][P%d]\t\t hue_en: %d\n", flow_id, port, cfg->ppcon1.hue_en);
	IDU_VNODE_INFO("[S%d][P%d]\t\t sat_en: %d\n", flow_id, port, cfg->ppcon1.sat_en);
	IDU_VNODE_INFO("[S%d][P%d]\t\t con_en: %d\n", flow_id, port, cfg->ppcon1.con_en);
	IDU_VNODE_INFO("[S%d][P%d]\t\t bright_en: %d\n", flow_id, port, cfg->ppcon1.bright_en);
	IDU_VNODE_INFO("[S%d][P%d]\t\t theta_sign: %d\n", flow_id, port, cfg->ppcon1.theta_sign);
	IDU_VNODE_INFO("[S%d][P%d]\t\t contrast: %d\n", flow_id, port, cfg->ppcon1.contrast);

	IDU_VNODE_INFO("[S%d][P%d]\t ppcon2 config\n", flow_id, port);
	IDU_VNODE_INFO("[S%d][P%d]\t\t theta_abs: %d\n", flow_id, port, cfg->ppcon2.theta_abs);
	IDU_VNODE_INFO("[S%d][P%d]\t\t saturation: %d\n", flow_id, port, cfg->ppcon2.saturation);
	IDU_VNODE_INFO("[S%d][P%d]\t\t off_contrast: %d\n", flow_id, port, cfg->ppcon2.off_contrast);
	IDU_VNODE_INFO("[S%d][P%d]\t\t off_bright: %d\n", flow_id, port, cfg->ppcon2.off_bright);

	IDU_VNODE_INFO("[S%d][P%d]\t display timing config\n", flow_id, port);
	IDU_VNODE_INFO("[S%d][P%d]\t\t hbp: %d\n", flow_id, port, cfg->timing.hbp);
	IDU_VNODE_INFO("[S%d][P%d]\t\t hfp: %d\n", flow_id, port, cfg->timing.hfp);
	IDU_VNODE_INFO("[S%d][P%d]\t\t hs: %d\n", flow_id, port, cfg->timing.hs);
	IDU_VNODE_INFO("[S%d][P%d]\t\t vbp: %d\n", flow_id, port, cfg->timing.vbp);
	IDU_VNODE_INFO("[S%d][P%d]\t\t vfp: %d\n", flow_id, port, cfg->timing.vfp);
	IDU_VNODE_INFO("[S%d][P%d]\t\t vs: %d\n", flow_id, port, cfg->timing.vs);
	IDU_VNODE_INFO("[S%d][P%d]\t\t vfp_cnt: %d\n", flow_id, port, cfg->timing.vfp_cnt);
	IDU_VNODE_INFO("[S%d][P%d]\t\t pixel rate: %d\n", flow_id, port, cfg->timing.pix_rate);

	if ((uint32_t)OCHN_MIPI_CSI_DEV == cfg->out_sel) {
		IDU_VNODE_INFO("[S%d][P%d]\t MIPI CSI DEV config\n", flow_id, port);
		IDU_VNODE_INFO("[S%d][P%d]\t\t enable: %d\n", flow_id, port, cfg->csi_tx_cfg.enable);
		IDU_VNODE_INFO("[S%d][P%d]\t\t lanes: %d\n", flow_id, port, cfg->csi_tx_cfg.lanes);
		IDU_VNODE_INFO("[S%d][P%d]\t\t fps: %d\n", flow_id, port, cfg->csi_tx_cfg.fps);
		IDU_VNODE_INFO("[S%d][P%d]\t\t datatype: %d\n", flow_id, port, cfg->csi_tx_cfg.datatype);
		IDU_VNODE_INFO("[S%d][P%d]\t\t bpp: %d\n", flow_id, port, cfg->csi_tx_cfg.bpp);
		IDU_VNODE_INFO("[S%d][P%d]\t\t mipiclk: %d\n", flow_id, port, cfg->csi_tx_cfg.mipiclk);
		IDU_VNODE_INFO("[S%d][P%d]\t\t width: %d\n", flow_id, port, cfg->csi_tx_cfg.width);
		IDU_VNODE_INFO("[S%d][P%d]\t\t height: %d\n", flow_id, port, cfg->csi_tx_cfg.height);
		IDU_VNODE_INFO("[S%d][P%d]\t\t linelenth: %d\n", flow_id, port, cfg->csi_tx_cfg.linelenth);
		IDU_VNODE_INFO("[S%d][P%d]\t\t framelenth: %d\n", flow_id, port, cfg->csi_tx_cfg.framelenth);
		IDU_VNODE_INFO("[S%d][P%d]\t\t settle: %d\n", flow_id, port, cfg->csi_tx_cfg.settle);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vpg: %d\n", flow_id, port, cfg->csi_tx_cfg.vpg);
		IDU_VNODE_INFO("[S%d][P%d]\t\t ipi_lines: %d\n", flow_id, port, cfg->csi_tx_cfg.ipi_lines);
		IDU_VNODE_INFO("[S%d][P%d]\t\t channel_num: %d\n", flow_id, port, cfg->csi_tx_cfg.channel_num);
		IDU_VNODE_INFO("[S%d][P%d]\t\t lpclk_mode: %d\n", flow_id, port, cfg->csi_tx_cfg.lpclk_mode);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vpg_mode: %d\n", flow_id, port, cfg->csi_tx_cfg.vpg_mode);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vpg_hsyncpkt_en: %d\n", flow_id, port, cfg->csi_tx_cfg.vpg_hsyncpkt_en);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	}
#else
	} else if ((uint32_t)OCHN_MIPI_DSI == cfg->out_sel) {
		IDU_VNODE_INFO("[S%d][P%d]\t MIPI DSI HOST config\n", flow_id, port);
		IDU_VNODE_INFO("[S%d][P%d]\t\t enable: %d\n", flow_id, port, cfg->dsi_cfg.enable);
		IDU_VNODE_INFO("[S%d][P%d]\t\t lanes: %d\n", flow_id, port, cfg->dsi_cfg.lanes);
		IDU_VNODE_INFO("[S%d][P%d]\t\t mipiclk: %d\n", flow_id, port, cfg->dsi_cfg.mipiclk);
		IDU_VNODE_INFO("[S%d][P%d]\t\t eotp_rx_en: %d\n", flow_id, port, cfg->dsi_cfg.eotp_rx_en);
		IDU_VNODE_INFO("[S%d][P%d]\t\t eotp_tx_en: %d\n", flow_id, port, cfg->dsi_cfg.eotp_tx_en);
		IDU_VNODE_INFO("[S%d][P%d]\t\t cntmode: %d\n", flow_id, port, cfg->dsi_cfg.cntmode);
		IDU_VNODE_INFO("[S%d][P%d]\t\t color_coding: %d\n", flow_id, port, cfg->dsi_cfg.color_coding);
		IDU_VNODE_INFO("[S%d][P%d]\t\t channel: %d\n", flow_id, port, cfg->dsi_cfg.channel);
		IDU_VNODE_INFO("[S%d][P%d]\t\t cmd_channel: %d\n", flow_id, port, cfg->dsi_cfg.cmd_channel);
		IDU_VNODE_INFO("[S%d][P%d]\t\t hsync_low: %d\n", flow_id, port, cfg->dsi_cfg.hsync_low);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vsync_low: %d\n", flow_id, port, cfg->dsi_cfg.vsync_low);
		IDU_VNODE_INFO("[S%d][P%d]\t\t dataen_low: %d\n", flow_id, port, cfg->dsi_cfg.dataen_low);
		IDU_VNODE_INFO("[S%d][P%d]\t\t width: %d\n", flow_id, port, cfg->dsi_cfg.width);
		IDU_VNODE_INFO("[S%d][P%d]\t\t heigth: %d\n", flow_id, port, cfg->dsi_cfg.height);
		IDU_VNODE_INFO("[S%d][P%d]\t\t hsa: %d\n", flow_id, port, cfg->dsi_cfg.hsa);
		IDU_VNODE_INFO("[S%d][P%d]\t\t hbp: %d\n", flow_id, port, cfg->dsi_cfg.hbp);
		IDU_VNODE_INFO("[S%d][P%d]\t\t hline: %d\n", flow_id, port, cfg->dsi_cfg.hline);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vsa: %d\n", flow_id, port, cfg->dsi_cfg.vsa);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vbp: %d\n", flow_id, port, cfg->dsi_cfg.vbp);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vfp: %d\n", flow_id, port, cfg->dsi_cfg.vfp);
		IDU_VNODE_INFO("[S%d][P%d]\t\t video_mode: %d\n", flow_id, port, cfg->dsi_cfg.video_mode);
		IDU_VNODE_INFO("[S%d][P%d]\t\t vpg: %d\n", flow_id, port, cfg->dsi_cfg.vpg);
	} else {
		vio_err("invalid config\n");
	}
#endif
	disp_capture_cfg_log(idu, &cfg->wb_cfg);
}

// This function is a port of a J5-driven implementation
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_channel_base_cfg_size_check(const struct channel_base_cfg_s *cfg)
{
	if ((cfg->width > MAX_FRAME_BUF_WIDTH) ||
	    (cfg->xposition > MAX_FRAME_OUTPUT_WIDTH) ||
	    (cfg->crop_width > MAX_FRAME_IN_WIDTH)) {
		IDU_VNODE_ERR("channel width exceed the max limit, exit!!\n");
		return -EINVAL;
	}
	if ((cfg->height > MAX_FRAME_BUF_HIGHT) ||
	    (cfg->yposition > MAX_FRAME_OUTPUT_HIGHT) ||
	    (cfg->crop_height > MAX_FRAME_IN_HIGHT)) {
		IDU_VNODE_ERR("%d %d %d channel height exceed the max limit, exit!!\n",
					cfg->height,
					cfg->yposition,
					cfg->crop_height);
		return -EINVAL;
	}

	if ((cfg->width * cfg->height) >
	    (MAX_FRAME_BUF_WIDTH * MAX_FRAME_BUF_HIGHT)) {
		IDU_VNODE_ERR("channel width*height exceed the max limit, exit!!\n");
		return -EINVAL;
	}

	return 0;
}

static int32_t hbmem_format_to_capture(uint32_t format)
{
	enum idu_format_capture_e fmt;

	switch (format) {
		case (uint32_t)MEM_PIX_FMT_RGB24:
		case (uint32_t)MEM_PIX_FMT_ARGB:
			fmt = CAPTURE_FORMAT_RGB888;
			break;
		case (uint32_t)MEM_PIX_FMT_YUYV422:
			fmt = CAPTURE_FORMAT_YUV422_YUYV;
			break;
		case (uint32_t)MEM_PIX_FMT_NV12:
			fmt = CAPTURE_FORMAT_YUV420SP_UV;
			break;
		case (uint32_t)MEM_PIX_FMT_NV21:
			fmt = CAPTURE_FORMAT_YUV420SP_VU;
			break;
		default:
			IDU_VNODE_ERR("Unsupport capture format %d\n", format);
			return -EINVAL;
	}

	return (int32_t)fmt;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_rgbformat_to_hbmem(uint32_t format)
{
	enum mem_pixel_format_t img_fmt;

	switch (format) {
		case (uint32_t)FORMAT_RGB565:
			img_fmt = MEM_PIX_FMT_RGB565;
			break;
		case (uint32_t)FORMAT_RGB888P:
			img_fmt = MEM_PIX_FMT_RGB24;
			break;
		case (uint32_t)FORMAT_ARGB8888:
			img_fmt = MEM_PIX_FMT_ARGB;
			break;
		case (uint32_t)FORMAT_RGBA8888:
			img_fmt = MEM_PIX_FMT_RGBA;
			break;
		case (uint32_t)FORMAT_8BPP:
			img_fmt = MEM_PIX_FMT_RAW8;
			break;
		default:
			vio_err("Unsupport format %d.", format);
			return -EINVAL;
	}

	return (int32_t)img_fmt;
}

int32_t idu_yuvformat_to_hbmem(uint32_t format)
{
	enum mem_pixel_format_t img_fmt;

	// RGB format
	switch (format) {
		// YUV format
		case (uint32_t)FORMAT_YUV422_UYVY:
			img_fmt = MEM_PIX_FMT_UYVY422;
			break;
		case (uint32_t)FORMAT_YUV422_VYUY:
			img_fmt = MEM_PIX_FMT_VYUY422;
			break;
		case (uint32_t)FORMAT_YUV422_YUYV:
			img_fmt = MEM_PIX_FMT_YUYV422;
			break;
		case (uint32_t)FORMAT_YUV422_YVYU:
			img_fmt = MEM_PIX_FMT_YVYU422;
			break;
		case (uint32_t)FORMAT_YUV422SP_UV:
			img_fmt = MEM_PIX_FMT_NV16;
			break;
		case (uint32_t)FORMAT_YUV422SP_VU:
			img_fmt = MEM_PIX_FMT_NV61;
			break;
		case (uint32_t)FORMAT_YUV420SP_UV:
			img_fmt = MEM_PIX_FMT_NV12;
			break;
		case (uint32_t)FORMAT_YUV420SP_VU:
			img_fmt = MEM_PIX_FMT_NV21;
			break;
		case (uint32_t)FORMAT_YUV422P_UV:
			img_fmt = MEM_PIX_FMT_YUV422P;
			break;
		case (uint32_t)FORMAT_YUV420P_UV:
			img_fmt = MEM_PIX_FMT_YUV420P;
			break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		case (uint32_t)FORMAT_YUV420SP_UV_10_8_8:
			img_fmt = MEM_PIX_FMT_NV12_10_8_8;
			break;
		case (uint32_t)FORMAT_YUV420SP_UV_12_8_8:
			img_fmt = MEM_PIX_FMT_NV12_12_8_8;
			break;
		case (uint32_t)FORMAT_YUV422SP_UV_10_8_8:
			img_fmt = MEM_PIX_FMT_NV16_10_8_8;
			break;
		case (uint32_t)FORMAT_YUV422SP_UV_12_8_8:
			img_fmt = MEM_PIX_FMT_NV16_12_8_8;
			break;
#endif
		default:
			vio_err("Unsupport format %d.", format);
			return -EINVAL;
	}

	return (int32_t)img_fmt;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t hbmem_format_to_idu(uint32_t format)
{
	int32_t img_fmt = (int32_t)FORMAT_YUV420SP_UV;

	// RGB format
	switch (format) {
		case (uint32_t)MEM_PIX_FMT_RGB565:
			img_fmt = (int32_t)FORMAT_RGB565;
			break;
		case (uint32_t)MEM_PIX_FMT_RGB24:
			img_fmt = (int32_t)FORMAT_RGB888P;
			break;
		case (uint32_t)MEM_PIX_FMT_ARGB:
			img_fmt = (int32_t)FORMAT_ARGB8888;
			break;
		case (uint32_t)MEM_PIX_FMT_RGBA:
			img_fmt = (int32_t)FORMAT_RGBA8888;
			break;
		case (uint32_t)MEM_PIX_FMT_RAW8:
			img_fmt = (int32_t)FORMAT_8BPP;
			break;

		// YUV format
		case (uint32_t)MEM_PIX_FMT_UYVY422:
			img_fmt = (int32_t)FORMAT_YUV422_UYVY;
			break;
		case (uint32_t)MEM_PIX_FMT_VYUY422:
			img_fmt = (int32_t)FORMAT_YUV422_VYUY;
			break;
		case (uint32_t)MEM_PIX_FMT_YUYV422:
			img_fmt = (int32_t)FORMAT_YUV422_YUYV;
			break;
		case (uint32_t)MEM_PIX_FMT_YVYU422:
			img_fmt = (int32_t)FORMAT_YUV422_YVYU;
			break;
		case (uint32_t)MEM_PIX_FMT_NV16:
			img_fmt = (int32_t)FORMAT_YUV422SP_UV;
			break;
		case (uint32_t)MEM_PIX_FMT_NV61:
			img_fmt = (int32_t)FORMAT_YUV422SP_VU;
			break;
		case (uint32_t)MEM_PIX_FMT_NV12:
			img_fmt = (int32_t)FORMAT_YUV420SP_UV;
			break;
		case (uint32_t)MEM_PIX_FMT_NV21:
			img_fmt = (int32_t)FORMAT_YUV420SP_VU;
			break;
		case (uint32_t)MEM_PIX_FMT_YUV422P:
			img_fmt = (int32_t)FORMAT_YUV422P_UV;
			break;
		case (uint32_t)MEM_PIX_FMT_YUV420P:
			img_fmt = (int32_t)FORMAT_YUV420P_UV;
			break;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		case (uint32_t)MEM_PIX_FMT_NV12_10_8_8:
			img_fmt = (int32_t)FORMAT_YUV420SP_UV_10_8_8;
			break;
		case (uint32_t)MEM_PIX_FMT_NV12_12_8_8:
			img_fmt = (int32_t)FORMAT_YUV420SP_UV_12_8_8;
			break;
		case (uint32_t)MEM_PIX_FMT_NV16_10_8_8:
			img_fmt = (int32_t)FORMAT_YUV422SP_UV_10_8_8;
			break;
		case (uint32_t)MEM_PIX_FMT_NV16_12_8_8:
			img_fmt = (int32_t)FORMAT_YUV422SP_UV_12_8_8;
			break;
#endif
		default:
			vio_err("Unsupport format %d.", format);
			return -EINVAL;
	}

	return img_fmt;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t idu_capture_to_hbmem(uint32_t format)
{
	enum mem_pixel_format_t fmt;

	switch (format) {
		case (uint32_t)CAPTURE_FORMAT_YUV422_UYVY:
			fmt = MEM_PIX_FMT_UYVY422;
			break;
		case (uint32_t)CAPTURE_FORMAT_YUV422_VYUY:
			fmt = MEM_PIX_FMT_VYUY422;
			break;
		case (uint32_t)CAPTURE_FORMAT_YUV422_YUYV:
			fmt = MEM_PIX_FMT_YUYV422;
			break;
		case (uint32_t)CAPTURE_FORMAT_YUV422_YVYU:
			fmt = MEM_PIX_FMT_YVYU422;
			break;
		case (uint32_t)CAPTURE_FORMAT_YUV420SP_UV:
			fmt = MEM_PIX_FMT_NV12;
			break;
		case (uint32_t)CAPTURE_FORMAT_YUV420SP_VU:
			fmt = MEM_PIX_FMT_NV21;
			break;
		case (uint32_t)CAPTURE_FORMAT_RGB888:
			fmt = MEM_PIX_FMT_ARGB;
			break;
		default:
			IDU_VNODE_ERR("Unsupport capture format %d.", format);
			return -EINVAL;
	}

	return (int32_t)fmt;
}

// This function is a port of a J5-driven implementation
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_channel_base_cfg_par_check(const struct channel_base_cfg_s *cfg)
{
	if (cfg->channel >= (uint32_t)IDU_ICHN_NUM) {
		IDU_VNODE_ERR("error channel number, exit!!\n");
		return -EINVAL;
	}

	if (idu_channel_base_cfg_size_check(cfg) != 0) { // mark_hb
		IDU_VNODE_ERR("error channel number, exit!!\n");
		return -EINVAL;
	}

	if (cfg->pri >= (uint32_t)IDU_PRI_MAX) {
		IDU_VNODE_ERR("error channel priority %d, exit!!\n", cfg->pri);
		return -EINVAL;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)  || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if ((cfg->channel == (uint32_t)IDU_ICHN3) || (cfg->channel == (uint32_t)IDU_ICHN4)) {
		if (hbmem_format_to_idu(cfg->format) > (int32_t)FORMAT_RGBA8888) {
			IDU_VNODE_ERR("error rgb channel format, excceed the max limit, exit!!\n");
			return -EINVAL;
		}
	} else {
		if (hbmem_format_to_idu(cfg->format) > (int32_t)FORMAT_YUV420P_VU) {
			IDU_VNODE_ERR("error yuv channel format, excceed the max limit,  exit!!\n");
			return -EINVAL;
		}
	}
#else
	if (hbmem_format_to_idu(cfg->format) > (int32_t)FORMAT_YUV420SP_VU_12_8_8) {
		IDU_VNODE_ERR("error yuv channel format, excceed the max limit,  exit!!\n");
		return -EINVAL;
	}
#endif
	if (cfg->alpha > 255U) {
		IDU_VNODE_ERR("error channel alpha value, exit!!\n");
		return -EINVAL;
	}
	if (cfg->ov_mode > (uint32_t)OV_MODE_INV) {
		IDU_VNODE_ERR("error channel ov mode, exit!!\n");
		return -EINVAL;
	}

	return 0;
}

static int32_t idu_ichn_attr_param_check(struct vio_video_ctx	   *vctx,
					 struct channel_base_cfg_s *cfg)
{
	int32_t ret;
	struct hobot_idu_dev *idu;

	if (vctx->id - VNODE_ID_SRC != cfg->channel) {
		IDU_VNODE_ERR("Invalid channel id %d != %d.\n", vctx->id, cfg->channel);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
	if (g_debug_priv[idu->port]->config_log) {
		disp_channel_cfg_log(idu, cfg);
	}

	ret = idu_channel_base_cfg_par_check(cfg);
	if (ret < 0) {
		IDU_VNODE_ERR("[S%d][P%d]channel%d configuration is error!!\n", cfg->channel, idu->vnode.flow_id, idu->port);
		return -EINVAL;
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_ichn_attr_layer_cfg_update(struct vio_video_ctx *vctx, struct layer_ctrl_s *layer_ctrl)
{
	struct hobot_idu_dev *idu;
	struct dc_hw_plane   *hw_plane;

	if (layer_ctrl->layer_no >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_VNODE_ERR("idu%d channel invalid (%d > %d)\n", vctx->id, layer_ctrl->layer_no, IDU_CHANNEL_NUM);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = vctx->device;
	if (idu == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d device is NULL!!\n", vctx->id, layer_ctrl->layer_no);
		return -EINVAL;
	}

	if (idu->hw == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d open fail!!\n", vctx->id, layer_ctrl->layer_no);
		return -EINVAL;
	}

	hw_plane = &idu->hw->plane[layer_ctrl->layer_no];

	hw_plane->chan_base.img_width = layer_ctrl->width;
	hw_plane->chan_base.img_height = layer_ctrl->height;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->chan_base.dirty = true;

	hw_plane->pos.xposition = layer_ctrl->pos_x;
	hw_plane->pos.yposition = layer_ctrl->pos_y;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->pos.dirty = true;

	hw_plane->roi.width = hw_plane->chan_base.img_width;
	hw_plane->roi.height = hw_plane->chan_base.img_height;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->roi.dirty = true;

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void idu_ochn_display_timing_attr_update(struct disp_timing_s *timing, struct dc_hw_display *display)
{
	// get back width/height from display
	uint16_t width = display->h_active;
	uint16_t height = display->v_active;

	display->h_total =
		(uint16_t)(timing->hbp + timing->hfp + timing->hs + width);
	display->h_sync_start = (uint16_t)(width + timing->hfp);
	display->h_sync_end = (uint16_t)(display->h_sync_start + timing->hs);

	display->v_total = (uint16_t)(timing->vbp + timing->vfp + timing->vs + height);
	display->v_sync_start = (uint16_t)(height + timing->vfp);
	display->v_sync_end = (uint16_t)(display->v_sync_start + timing->vs);
	display->mode_clock = (int32_t)timing->pix_rate;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_set_upscale_attr_ex_update(struct upscaling_cfg_s *upscale_cfg, struct dc_hw_plane *hw_plane)
{
#ifdef CONFIG_HOBOT_CHIP_J6X
	hw_plane->scale.enable = (uint8_t)upscale_cfg->enable;
	hw_plane->scale.src_width = upscale_cfg->src_width;
	hw_plane->scale.src_height = upscale_cfg->src_height;
	hw_plane->scale.dst_width = upscale_cfg->tgt_width;
	hw_plane->scale.dst_height = upscale_cfg->tgt_height;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->scale.dirty = true;
#else
	IDU_VNODE_ERR("idu upscale is not supported\n");
#endif

	hw_plane->roi.width = hw_plane->scale.src_width;
	hw_plane->roi.height = hw_plane->scale.src_height;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->roi.dirty = true;

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_ichn_attr_param_update(struct vio_video_ctx	    *vctx,
					  struct channel_base_cfg_s *cfg)
{
	struct hobot_idu_dev *idu;
	struct dc_hw_plane   *hw_plane;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = vctx->device;

	if (cfg->channel >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_VNODE_ERR("idu%d channel invalid (%d > %d)\n", vctx->id, cfg->channel, IDU_CHANNEL_NUM);
		return -EINVAL;
	}

	if (idu == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d device is NULL!!\n", vctx->id, cfg->channel);
		return -EINVAL;
	}

	// Copy the configuration of struct channel_base_cfg_s to the fields of B
	if (idu->hw == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d open fail!!\n", vctx->id, cfg->channel);
		return -EINVAL;
	}

	hw_plane = &idu->hw->plane[cfg->channel];

	// update base config
	hw_plane->chan_base.enable = (uint8_t)cfg->enable;
	if (cfg->enable) {
		osal_set_bit(cfg->channel, &idu->layer_state);
	} else {
		osal_clear_bit(cfg->channel, &idu->layer_state);
	}
	hw_plane->chan_base.format = (uint32_t)hbmem_format_to_idu(cfg->format);
	hw_plane->chan_base.endian_sel = cfg->argb_endian_sel;
	hw_plane->chan_base.rgb565_convert_sel = cfg->rgb565_convert_sel;
	memcpy(hw_plane->chan_base.palette, cfg->palette, sizeof(cfg->palette));
	hw_plane->chan_base.img_width = cfg->width;
	hw_plane->chan_base.img_height = cfg->height;
	hw_plane->chan_base.mirror_en = (uint8_t)(cfg->rotation & (uint32_t)FLIP_X);
	hw_plane->chan_base.flip_en = (uint8_t)((cfg->rotation & (uint32_t)FLIP_Y) == (uint32_t)FLIP_Y ? 1 : 0 );
	hw_plane->chan_base.threshold = cfg->height;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->chan_base.dirty = true;


	// update position
	hw_plane->pos.xposition = cfg->xposition;
	hw_plane->pos.yposition = cfg->yposition;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->pos.dirty = true;

	// update roi
#ifdef CONFIG_HOBOT_CHIP_J6X
	hw_plane->roi.x = cfg->crop_x;
	hw_plane->roi.y = cfg->crop_y;
#endif
	hw_plane->roi.width = cfg->crop_width;
	hw_plane->roi.height = cfg->crop_height;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->roi.dirty = true;

	// update keycolor
#ifdef CONFIG_HOBOT_CHIP_J6X
	hw_plane->keycolor.low = cfg->keycolor_low;
	hw_plane->keycolor.high = cfg->keycolor_hig;
#elif CONFIG_HOBOT_CHIP_J5
	hw_plane->keycolor.keycolor = cfg->keycolor;
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->keycolor.dirty = true;

	// update alpha_blending
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->alpha_blending.priority = cfg->pri;
	hw_plane->alpha_blending.ov_en = 1U;
	hw_plane->alpha_blending.ov_mode = OV_MODE_OR;
	hw_plane->alpha_blending.alpha_en = (uint8_t)cfg->alpha_en;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->alpha_blending.alpha_sel = cfg->alpha_sel;
	hw_plane->alpha_blending.global_alpha = cfg->alpha;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->alpha_blending.dirty = true;

	// update up-scaling
#ifdef CONFIG_HOBOT_CHIP_J6X
	hw_plane->scale.enable = (uint8_t)cfg->up_scaling_enable;
	hw_plane->scale.src_width = cfg->crop_width;
	hw_plane->scale.src_height = cfg->crop_height;
	hw_plane->scale.dst_width = cfg->dst_width;
	hw_plane->scale.dst_height = cfg->dst_height;
#elif CONFIG_HOBOT_CHIP_J5
	// J5 do not support up-scaling in plane
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	hw_plane->scale.dirty = true;

	return 0;
}

static int32_t idu_vsync_disable(struct hobot_idu_vsync *vsync)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct idu_subnode *subnode = container_of(vsync, struct idu_subnode, vsync);

	if (vsync->enabled) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		ret = dc_hw_enable_interrupt((uint32_t)subnode->idu->port, false);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d]Failed to disable vsync interrupt\n", subnode->flow_id, subnode->idu->port);
		} else {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			WRITE_ONCE(vsync->enabled, 0);
		}
	}

	return ret;
}

static int32_t idu_vsync_enable(struct hobot_idu_vsync *vsync)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct idu_subnode *subnode = container_of(vsync, struct idu_subnode, vsync);

	if (0 == vsync->enabled) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		ret = dc_hw_enable_interrupt((uint32_t)subnode->idu->port, true);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d]Failed to enable vsync interrupt\n",
				 subnode->flow_id, subnode->idu->port);
		} else {
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			WRITE_ONCE(vsync->enabled, 1);
		}
	}

	return ret;
}

static int32_t idu_vsync_get(struct hobot_idu_vsync *vsync)
{
	uint64_t flags;
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct idu_subnode *subnode = container_of(vsync, struct idu_subnode, vsync);

	osal_spin_lock_irqsave(&subnode->vsync_lock, &flags);
	if (osal_atomic_inc_return(&vsync->refcount) == 1) {
		if (0 == vsync->enabled) {
			ret = idu_vsync_enable(vsync);
		}
	} else {
		if (0 == vsync->enabled) {
			IDU_VNODE_ERR("[S%d][P%d]Vsync refcount is not 0, but vsync is disables\n",
				 subnode->flow_id, subnode->idu->port);
			osal_atomic_dec(&vsync->refcount);
			ret = -EINVAL;
		}
	}
	osal_spin_unlock_irqrestore(&subnode->vsync_lock, &flags);

	return ret;
}

static int32_t idu_vsync_put(struct hobot_idu_vsync *vsync)
{
	uint64_t flags;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct idu_subnode *subnode = container_of(vsync, struct idu_subnode, vsync);

	osal_spin_lock_irqsave(&subnode->vsync_lock, &flags);
	osal_atomic_dec(&vsync->refcount);
	osal_spin_unlock_irqrestore(&subnode->vsync_lock, &flags);

	return 0;
}

void idu_vsync_init(struct hobot_idu_vsync *vsync)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	// coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	struct idu_subnode *subnode = container_of(vsync, struct idu_subnode, vsync);

	osal_atomic_set(&vsync->count, 0);
	osal_atomic_set(&vsync->refcount, 0);
	osal_waitqueue_init(&vsync->queue);
	osal_spin_init(&subnode->vsync_lock);

	return;
}

void idu_handle_vsync(struct hobot_idu_vsync *vsync)
{
	osal_atomic_add(1, &vsync->count);
	osal_wake_up(&vsync->queue);
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_wait_vsync(struct hobot_idu_vsync *vsync, uint64_t rel_count)
{
	int32_t ret, wait = 1;
	uint64_t seq, req_seq;
	uint32_t timeout_ms = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	struct idu_subnode *subnode = container_of(vsync, struct idu_subnode, vsync);
#ifdef __linux__
	struct hobot_idu_dev *idu = subnode->idu;
#endif

	if (0 == vsync->enabled) {
		IDU_VNODE_ERR("[S%d][P%d]Vsync is disabled.\n",
			 subnode->flow_id, subnode->idu->port);
		return -EINVAL;
	}

	ret = idu_vsync_get(vsync);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d]Failed to refer idu vsync\n",
			 subnode->flow_id, subnode->idu->port);
		return ret;
	}

	seq = (uint64_t)osal_atomic_read(&vsync->count);
	req_seq = seq + rel_count;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	IDU_VNODE_DBG("[S%d][P%d]request %lld->%lld",
				 subnode->flow_id, subnode->idu->port,
				 seq, req_seq);
	if (req_seq != seq) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#ifdef __linux__
		timeout_ms = idu->one_frame_time != 0U ? (idu->one_frame_time * 2U) : (uint32_t)IDU_VNODE_WAIT_FE_TIME;
#else
		timeout_ms = IDU_VNODE_WAIT_FE_TIME;
#endif
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		wait = (int32_t)osal_wait_event_timeout(vsync->queue, (uint64_t)osal_atomic_read(&vsync->count) >= req_seq, (uint32_t)timeout_ms);
	}
	switch (wait) {
		case 0:
			/* timeout */
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			IDU_VNODE_DBG("[S%d][P%d] wait vsync timeout\n",
				 subnode->flow_id, subnode->idu->port);
			ret = -EBUSY;
			break;
		case -ERESTARTSYS:
			/* interrupted by signal */
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			IDU_VNODE_DBG("[S%d][P%d] wait vsync interrupted by signal\n",
				 subnode->flow_id, subnode->idu->port);
			ret = -EINTR;
			break;
		default:
			ret = 0;
			break;
	}
	IDU_VNODE_DBG("[S%d][P%d]request done %lld->%d",
				 subnode->flow_id, subnode->idu->port,
				 seq, osal_atomic_read(&vsync->count));
	idu_vsync_put(vsync);

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_vpf_csi_tx_chn_streamon(struct vio_video_ctx *vctx, struct hobot_idu_dev *idu, struct vio_node *vnode)
{
	int32_t ret = 0;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	uint32_t dpi_yuv = 0;
#endif
	uint32_t csi_format = 0;

	if (NULL == idu->csi_priv->ops.init || NULL == idu->csi_priv->ops.start) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]No available tx ops.\n",
			vnode->flow_id, idu->port, vctx->id);
		return -EINVAL;
	}
#ifdef __linux__
#ifndef CONFIG_DISP_SPARKLER_DEBUG
	ret = mipi_csi_clock_configure(idu->csi_priv, idu->csi_priv->refclk, MIPI_CSI_TX_REFCLK_MHZ);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]MIPI CSI REFCLK init failed[%d].\n",
			vnode->flow_id, idu->port, vctx->id, ret);
		return ret;
	}
#endif
#endif
	if (idu->csi_priv->cfg.enable) {
		ret = idu->csi_priv->ops.init(idu->csi_priv->port,
					idu->csi_priv->regs, NULL,
					&idu->csi_priv->cfg);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]MIPI CSI TX init failed[%d].\n",
				vnode->flow_id, idu->port, vctx->id, ret);
			return ret;
		}

		if (idu->hw->display.enable) {
#if IS_ENABLED(CONFIG_HOBOT_IDE_WRAPPER)
			ret = mipi_csi_tx_pixel_format_to_ide_path_config(idu->csi_priv->cfg.datatype, &csi_format);
			if (0 != ret) {
				(void)idu->csi_priv->ops.deinit(idu->csi_priv->port, idu->csi_priv->regs);
				return ret;
			}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
			// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (idu->hw->display.bus_format == DPI_YUV) {
				dpi_yuv = 1;
			}
			ret = hb_ide_wrapper_path_cfg((uint32_t)idu->port, TX_IPI, (int8_t)csi_format, dpi_yuv);
			if (0 != ret) {
				vio_err("ide data path cfg failed.[%d]\n", ret);
				(void)idu->csi_priv->ops.deinit(idu->csi_priv->port, idu->csi_priv->regs);
				return ret;
			}
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
			ret = hb_ide_wrapper_idi_path_cfg((uint32_t)idu->port, idu->csi_priv->cfg.width,
				idu->csi_priv->cfg.height, 0);
			if (0 != ret) {
				vio_err("ide idi path cfg failed.[%d]\n", ret);
				(void)idu->csi_priv->ops.deinit(idu->csi_priv->port, idu->csi_priv->regs);
				return ret;
			}
#endif
#endif
		}

		ret = idu->csi_priv->ops.start(idu->csi_priv->port,
						idu->csi_priv->regs,
						&idu->csi_priv->cfg);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]MIPI CSI TX start failed[%d].\n",
					vnode->flow_id, idu->port, vctx->id, ret);
			(void)idu->csi_priv->ops.deinit(idu->csi_priv->port, idu->csi_priv->regs);

			return ret;
		}
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t idu_vpf_dsi_host_chn_streamon(struct vio_video_ctx *vctx, struct hobot_idu_dev *idu, struct vio_node *vnode)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	int32_t ret = 0;
	int32_t format;
	uint32_t dpi_yuv = 0;
	struct idu_subdev *subdev;
	struct idu_subnode *subnode;
	struct output_cfg_s *ochn_cfg;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	idu = subnode->idu;
	ochn_cfg = &subnode->idu_cfg.output_cfg;
#ifdef __linux__
#if !IS_ENABLED(CONFIG_DISP_SPARKLER_DEBUG) && IS_ENABLED(CONFIG_HOBOT_CHIP_J6X)
	ret = mipi_dsi_host_clock_configure(idu->dsi_priv, idu->dsi_priv->refclk, MIPI_DSI_HOST_REFCLK_MHZ);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]MIPI DSI REFCLK init failed[%d].\n",
				vnode->flow_id, idu->port, vctx->id, ret);
		return ret;
	}
#endif
#endif
	if (idu->dsi_priv->cfg.enable) {
		ret = idu->dsi_priv->ops.init(idu->dsi_priv->port,
					idu->dsi_priv->regs,
					&idu->dsi_priv->cfg);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]dsi host init failed[%d]\n",
					vnode->flow_id, idu->port, vctx->id, ret);
			return ret;
		}

		if (idu->hw->display.enable) {
			format = dsi_color_coding_to_ide_format(ochn_cfg->dsi_cfg.color_coding);
			if (format < 0) {
				(void)idu->dsi_priv->ops.deinit(idu->dsi_priv->port, idu->dsi_priv->regs);
				return -EINVAL;
			}
#if IS_ENABLED(CONFIG_HOBOT_IDE_WRAPPER)
			// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (idu->hw->display.bus_format == DPI_YUV) {
				dpi_yuv = 1;
			}
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			IDU_VNODE_DBG("[S%d][P%d][V%d]ide format set %d\n",
					vnode->flow_id, idu->port, vctx->id, format);
			ret = hb_ide_wrapper_path_cfg((uint32_t)idu->port, TX_DPI, (int8_t)format, dpi_yuv);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]ide data path cfg failed.[%d]\n",
						vnode->flow_id, idu->port, vctx->id, ret);
				(void)idu->dsi_priv->ops.deinit(idu->dsi_priv->port, idu->dsi_priv->regs);
				return ret;
			}
#endif
		}
		ret = idu->dsi_priv->ops.start(idu->dsi_priv->port,
					idu->dsi_priv->regs,
					&idu->dsi_priv->cfg);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]dsi host start failed[%d]\n",
					vnode->flow_id, idu->port, vctx->id, ret);
			(void)idu->dsi_priv->ops.deinit(idu->dsi_priv->port, idu->dsi_priv->regs);

			return ret;
		}
	}
#endif
	return 0;
}

/**
 * @NO{S12E01C11}
 * @ASIL{B}
 * @brief turn on frame stream Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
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
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
 //coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t idu_vpf_streamon(struct vio_video_ctx *vctx)
{
	int32_t		      ret = 0;
	struct vio_node	     *vnode;
	struct vio_subdev    *vdev;
	struct idu_subdev    *subdev;
	struct idu_subnode   *subnode;
	struct hobot_idu_dev *idu;
	struct output_cfg_s  *ochn_cfg;
	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	vctx->event = VIO_FRAME_NONE;
	vdev = vctx->vdev;
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	idu = subnode->idu;
	ochn_cfg = &subnode->idu_cfg.output_cfg;

	if (vctx->id == (uint32_t)IDU_OCH_MIPI_CSI_DEV + VNODE_ID_CAP) {
		ret = idu_vpf_csi_tx_chn_streamon(vctx, idu, vnode);
		if (ret)
			return ret;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if (vctx->id == (uint32_t)IDU_OCH_MIPI_DSI + VNODE_ID_CAP) {
		ret = idu_vpf_dsi_host_chn_streamon(vctx, idu, vnode);
		if (ret)
			return ret;

	} else if (vctx->id == (uint32_t)IDU_OCH_WRITEBACK + VNODE_ID_CAP) {
#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
		if (idu->hw->capture.base.enable) {
			idu_frame_work(vnode);
		}
#endif
#endif
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_VNODE_DBG("[S%d][P%d][V%d]\n", vnode->flow_id, idu->port, vctx->id);
	}

	if (vctx->id == VNODE_ID_SRC) {
		// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (0 == osal_test_bit((uint32_t)IDU_MIPI_VPG_MODE, &idu->subnode.mode)) {	//MIPI VPG output don't need to enable idu
			idu_vsync_enable(&idu->subnode.vsync);
			//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
			if (idu->hw->fusa_ops.monitor_start) {
				idu->hw->fusa_ops.monitor_start(idu->port, idu->flow_monitor, idu->montior_frame_cnt * idu->one_frame_time);
			}
			if (idu->hw->display.oneshot_en) {
				osal_set_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode);
			} else {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
				idu->hw->display.enable = true;
				ret = idu->hw->func->enable(idu->hw);
				if (0 != ret) {
					IDU_VNODE_ERR("[S%d][P%d][V%d]IDU start failed[%d].\n",
						  vnode->flow_id, idu->port, vctx->id, ret);
					return ret;
				}
				osal_set_bit((uint32_t)IDU_FLOW_MODE, &idu->subnode.mode);
			}
			if (osal_test_bit((uint32_t)IDU_FLOW_MODE, &idu->subnode.mode) ||
				osal_test_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode)) {
				if (idu->hw->fusa_ops.fusa_clear != NULL) {
					idu->hw->fusa_ops.fusa_clear(idu->hw->port);
				}
				if (idu->hw->fusa_ops.fusa_start != NULL) {
					idu->hw->fusa_ops.fusa_start(idu->hw->port);
				}
			}
		}
	}

	osal_set_bit((int32_t)VIO_NODE_START, &vnode->state);

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static void idu_vnode_streamoff_prepared(struct hobot_idu_dev *idu)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	if (osal_test_bit((uint32_t)IDU_FLOW_MODE, &idu->subnode.mode)) {
		if (idu->hw->fusa_ops.fusa_stop != NULL) {
			idu->hw->fusa_ops.fusa_stop(idu->hw->port);
		}
		idu_vsync_get(&idu->subnode.vsync);
		idu_wait_vsync(&idu->subnode.vsync, 1);
		idu_vsync_put(&idu->subnode.vsync);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		idu->hw->display.enable = 0U;
		idu->hw->func->enable(idu->hw);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		if (idu->hw->capture.base.enable) {
			idu->subnode.cap_end = 0;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			ret = osal_wait_event_timeout(idu->subnode.cap_done, idu->subnode.cap_end == 1U, IDU_VNODE_WAIT_FE_TIME);
			if (ret <= 0) {
				IDU_VNODE_WARN("[P%d]Close wait capture end timed out(ret = %d)\n", idu->port, ret);
			}
		} else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			ret = osal_wait_event_timeout(idu->subnode.done, idu->subnode.frame_end, IDU_VNODE_WAIT_FE_TIME);
			if (ret <= 0) {
				IDU_VNODE_WARN("[P%d]Close wait frame end timed out(ret = %d)\n", idu->port, ret);
			}
		}
		idu_vsync_disable(&idu->subnode.vsync);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		osal_clear_bit(IDU_FLOW_MODE, &idu->subnode.mode);
	} else if (osal_test_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode)) {
		if (idu->hw->fusa_ops.fusa_stop != NULL) {
			idu->hw->fusa_ops.fusa_stop(idu->hw->port);
		}
		if (idu->hw->capture.base.enable) {
			idu->subnode.cap_end = 0;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			ret = osal_wait_event_timeout(idu->subnode.cap_done, idu->subnode.cap_end == 1U, IDU_VNODE_ONESHOT_WAIT_FE_TIME);
			if (ret <= 0) {
				IDU_VNODE_WARN("[P%d]Close wait oneshot capture end timed out(ret = %d)\n", idu->port, ret);
			}
		} else {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			ret = osal_wait_event_timeout(idu->subnode.done, idu->subnode.frame_end, IDU_VNODE_ONESHOT_WAIT_FE_TIME);
			if (ret <= 0) {
				IDU_VNODE_WARN("[P%d]Close wait oneshot frame end timed out(ret = %d)\n", idu->port, ret);
			}
		}

		idu_vsync_disable(&idu->subnode.vsync);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		osal_clear_bit(IDU_ONESHOT_MODE, &idu->subnode.mode);
	} else {
		/* VPG mode needn't operate idu*/
	}
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
	if (idu->hw->fusa_ops.monitor_stop) {
		idu->hw->fusa_ops.monitor_stop(idu->port);
	}
}

/**
 * @NO{S12E01C11}
 * @ASIL{B}
 * @brief turn off frame stream Callback interface of vpf framework
 *
 * @param[in] vctx: vpf contex info
 * @param[out] None
 *
 * @retval "= 0": success
 * @retval "< 0": failure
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
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_vpf_streamoff(struct vio_video_ctx *vctx)
{
	int32_t ret = 0;
	struct vio_node	     *vnode;
	struct vio_subdev    *vdev;
	struct idu_subdev    *subdev;
	struct idu_subnode   *subnode;
	struct hobot_idu_dev *idu;

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	vdev = vctx->vdev;

	if (vdev->vnode == NULL) {
		IDU_VNODE_ERR("vdev->vnode is NULL\n");
		return -EINVAL;
	}
	vnode = vdev->vnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	idu = subnode->idu;

	if (osal_atomic_read(&vnode->start_cnt) == 0) {

		idu_vnode_streamoff_prepared(idu);

		if (BIT(MIPI_CSI_DEV_START) == idu->csi_priv->status) {
			osal_msleep(2);
			ret = idu->csi_priv->ops.stop(idu->csi_priv->port,
						idu->csi_priv->regs);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d] MIPI CSI TX stop failed[%d].\n",
					 vnode->flow_id, idu->port, vctx->id, ret);
				return ret;
			}
		}
		(void)idu->csi_priv->ops.deinit(idu->csi_priv->port, idu->csi_priv->regs);	//deinit just write register

#if IS_ENABLED(CONFIG_HOBOT_DRM_MIPI_DSI)
		if (BIT(MIPI_DSI_HOST_START) == idu->dsi_priv->status) {
			osal_msleep(2);
			ret = idu->dsi_priv->ops.stop(idu->dsi_priv->port,
						idu->dsi_priv->regs);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d] MIPI DSI stop failed[%d].\n",
					 vnode->flow_id, idu->port, vctx->id, ret);
				return ret;
			}
		}

		(void)idu->dsi_priv->ops.deinit(idu->dsi_priv->port, idu->dsi_priv->regs);	//deinit just write register
#endif


		ret = hb_ide_wrppaer_reset_dpi(idu->port);
		if (0 !=  ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to reset dpi (ret = %d).\n",
					 vnode->flow_id, idu->port, vctx->id, ret);
			return ret;
		}

	}

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief idu character device node open interface
 * @param[in] *vctx : vpf framework context
 * @param[in] rst_en : Decide whether to rest ip
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_open(struct vio_video_ctx *vctx, uint32_t rst_en)
{
	int32_t		      ret = 0;
	struct hobot_idu_dev *idu;

	if (vctx == NULL) {
		IDU_VNODE_ERR("vctx is NULL\n");
		return -EINVAL;
	}

	osal_waitqueue_init(&vctx->done_wq); //给poll用的, poll具体实现在VPF中
	vctx->state = BIT((int32_t)VIO_VIDEO_OPEN);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
#if defined (__linux__)
	ret = mutex_lock_interruptible(&idu->mlock);
	if (ret < 0) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]mutex error\n", idu->vnode.flow_id, idu->port, vctx->id);
		return ret;
	}
#elif defined(__QNX__)
	osal_mutex_lock(&idu->mlock);
#endif
	if (osal_atomic_inc_return(&idu->open_cnt) == 1) {
		idu->hw = dc_hw_register((uint32_t)idu->port, &idu->pdev->dev);
		if (IS_ERR_OR_NULL(idu->hw)) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]Register dc hw filed.[%d]",
				 idu->vnode.flow_id, idu->port, vctx->id,
				 PTR_ERR_OR_ZERO(idu->hw));
			idu->hw = NULL;
			osal_atomic_dec(&idu->open_cnt);
			osal_mutex_unlock(&idu->mlock);
			return -EBUSY;
		}

		idu->csi_priv = mipi_csi_dev_register((int32_t)idu->port, &idu->pdev->dev);
		if (IS_ERR_OR_NULL(idu->csi_priv)) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]Register mipi csi tx priv data filed.[%d]",
				 idu->vnode.flow_id, idu->port, vctx->id,
				 PTR_ERR_OR_ZERO(idu->csi_priv));
			idu->csi_priv = NULL;
			dc_hw_unregister(idu->hw);
			idu->hw = NULL;
			osal_atomic_dec(&idu->open_cnt);
			osal_mutex_unlock(&idu->mlock);
			return -EBUSY;
		}
#ifdef CONFIG_HOBOT_DRM_MIPI_DSI
		idu->dsi_priv = hb_mipi_dsi_host_register((int32_t)idu->port, &idu->pdev->dev);
		if (IS_ERR_OR_NULL(idu->dsi_priv)) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]Register mipi dsi host priv data filed.[%d]",
				idu->vnode.flow_id, idu->port, vctx->id,
				PTR_ERR_OR_ZERO(idu->dsi_priv));
			idu->dsi_priv = NULL;
			dc_hw_unregister(idu->hw);
			idu->hw = NULL;
			mipi_csi_dev_unregister(idu->csi_priv);
			idu->csi_priv = NULL;
			osal_atomic_dec(&idu->open_cnt);
			osal_mutex_unlock(&idu->mlock);
			return -EBUSY;
		}
#endif
		idu->subnode.mode = 0;
		osal_enable_irq((uint32_t)idu->irq);
		osal_sema_init(&idu->hw_resource, 1);
		osal_sema_init(&idu->done_resource, 0);
	}
	osal_mutex_unlock(&idu->mlock);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_VNODE_DBG("[S%d][P%d][V%d] open cnt %d\n", idu->vnode.flow_id,
		 idu->port, vctx->id,
		 osal_atomic_read(&idu->open_cnt));

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief idu character device node close interface
 * @param[in] *vctx : vpf framework context
 * @param[in] rst_en : Decide whether to rest ip
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_close(struct vio_video_ctx *vctx, uint32_t rst_en)
{
	int32_t		      ret = 0;
	struct hobot_idu_dev *idu;

	if (vctx == NULL) {
		IDU_VNODE_ERR("vctx is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
#if defined (__linux__)
	ret = mutex_lock_interruptible(&idu->mlock);
	if (ret < 0) {
		IDU_VNODE_ERR("[S%d][P%d][V%d] Close mutex error\n", idu->vnode.flow_id, idu->port, vctx->id);
		return ret;
	}
#elif defined(__QNX__)
	osal_mutex_lock(&idu->mlock);
#endif
	if (0 == osal_atomic_dec_return(&idu->open_cnt)) {
		if (vctx->vdev != NULL) {
			ret = idu_vpf_streamoff(vctx);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]OFF IDU stream error.[%d]",
					idu->vnode.flow_id, idu->port, vctx->id, ret);
			}
		}

		osal_disable_irq((uint32_t)idu->irq);
		osal_sema_destroy(&idu->hw_resource);
		osal_sema_destroy(&idu->done_resource);
		dc_hw_soft_reset_rd(idu->hw);
		dc_hw_disable_capture(idu->hw);

		dc_hw_unregister(idu->hw);
		idu->hw = NULL;
		mipi_csi_dev_unregister(idu->csi_priv);
		idu->csi_priv = NULL;
#ifdef CONFIG_HOBOT_DRM_MIPI_DSI
		hb_mipi_dsi_host_unregister(idu->dsi_priv);
		idu->dsi_priv = NULL;
#endif
	}
	osal_mutex_unlock(&idu->mlock);

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
void idu_channel_frame_handle(struct vio_subdev *vdev, struct vio_frame *frame)
{
	uint32_t layer, j;
	uint64_t flags;
	struct hobot_idu_dev *idu;
	struct idu_subnode *subnode;
	struct idu_subdev *subdev;
	struct vio_framemgr *framemgr;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	idu = subnode->idu;

	if (frame == NULL) {
		IDU_VNODE_ERR("[S%d][P%d]Invalid vio frame\n",
			 idu->vnode.flow_id, idu->port);
		return;
	}

	layer = vdev->id;

	if (idu->hw->plane[layer].chan_base.enable) {
		osal_set_bit(layer, &subnode->frame_state);
		osal_set_bit(layer, &idu->layer_state);
	} else {
		osal_clear_bit(layer, &idu->layer_state);
	}

	framemgr = &vdev->framemgr;
	if (vdev->prev != NULL && framemgr->queued_count[FS_PROCESS] != 0u
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		&& (0 == osal_test_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode))) {
		vio_frame_done(vdev);
	}
	vio_e_barrier_irqs(framemgr, flags);
	// coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (0 == osal_test_bit(layer, &subnode->frame_state)) {
		frame = peek_frame(framemgr, FS_REQUEST);
		trans_frame(framemgr, frame, FS_PROCESS);
		vio_x_barrier_irqr(framemgr, flags);
		vio_frame_done(vdev);
		IDU_VNODE_WARN("[S%d][P%d]layer%d is disable, can't qbuf\n",
			 idu->vnode.flow_id, idu->port, layer);
		return;
	}

	frame = peek_frame(framemgr, FS_REQUEST);
	if(frame == NULL) {
		IDU_VNODE_ERR("[S%d][P%d]no input frame\n", idu->vnode.flow_id, idu->port);
		vio_x_barrier_irqr(framemgr, flags);
		return;
	}
	trans_frame(framemgr, frame, FS_PROCESS);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_VNODE_DBG("[S%d][P%d][V%d]input frameid(%d), fd[0] = %d, fd[1] = %d  plane_cnt = %d\n",
		idu->vnode.flow_id, idu->port, layer,
                frame->frameinfo.frameid.frame_id,
                frame->frameinfo.ion_id[0][0],
                frame->frameinfo.ion_id[0][1],
		frame->frameinfo.num_planes);
	osal_clear_bit(layer, &subnode->frame_state);
	vio_fps_calculate(&vdev->fdebug, &vdev->vnode->frameid);
	(void)memcpy(&vdev->vnode->frameid, &frame->frameinfo.frameid, sizeof(struct frame_id_desc));

	if (idu->hw->fusa_ops.input_status_report != NULL) {
		idu->hw->fusa_ops.input_status_report(idu->port, layer, idu->layer_state);
	}

	vio_x_barrier_irqr(framemgr, flags);

	subnode->src_frames[layer] = frame;

	idu->hw->plane[layer].chan_addr.display_id = (uint32_t)idu->port;
	if (frame->frameinfo.num_planes == 0U) {
		frame->frameinfo.num_planes = 2;
	}
	for (j = 0; j < frame->frameinfo.num_planes; j++) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_VNODE_DBG("[S%d][P%d][V%d]:src pddr[%d] = %x\n",
			idu->vnode.flow_id, idu->port, layer,
			j, frame->vbuf.iommu_paddr[0][j]);
		idu->hw->plane[layer].chan_addr.yuv_address[j] = frame->vbuf.iommu_paddr[0][j];
	}
	if (0 != dc_hw_plane_set_rd_channel(idu->hw, (int32_t)layer)) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Set plane buffer addr failed\n",
			idu->vnode.flow_id, idu->port, layer);
	}

	if (osal_test_bit((uint32_t)IDU_ONESHOT_MODE, &idu->subnode.mode)) {
		idu->subnode.frame_end = 0;
		dc_hw_trigger_oneshot(idu->hw);
	}

	return;
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief The idu callback function is called by the frame work created by vpf
 * @param[in] *vnode
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void idu_frame_work(struct vio_node *vnode)
{
	struct idu_subnode   *subnode;
	struct hobot_idu_dev *idu;
	struct vio_framemgr *fmgr;
	struct vio_frame *frame;
	struct vio_subdev *capture_vdev;
	uint64_t flags;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	idu = container_of(vnode, struct hobot_idu_dev, vnode);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_VNODE_DBG("[S%d][P%d]frame work start\n",
	 	idu->vnode.flow_id, idu->port);

	if (0U == idu->hw->capture.base.enable) {
		IDU_VNODE_WARN("[S%d][P%d]Capture is disabled\n", idu->vnode.flow_id, idu->port);
		return;
	}


	subnode = &idu->subnode;
	capture_vdev = vnode->och_subdev[IDU_OCH_WRITEBACK];
	fmgr = capture_vdev->cur_fmgr;

	vio_e_barrier_irqs(fmgr, flags);
	frame = peek_frame(fmgr, FS_REQUEST);
	if (NULL != frame) {
		trans_frame(fmgr, frame, FS_PROCESS);

		idu->hw->capture.paddr[0] = frame->vbuf.iommu_paddr[0][0];
		idu->hw->capture.paddr[1] = frame->vbuf.iommu_paddr[0][1];
		idu->hw->capture.base.width = idu->hw->display.h_active;
		idu->hw->capture.base.height = idu->hw->display.v_active;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
		idu->hw->capture.base.dirty = true;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_VNODE_DBG("[S%d][P%d]buf paddr[0]: 0x%x\n", idu->vnode.flow_id, idu->port, idu->hw->capture.paddr[0]);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		IDU_VNODE_DBG("[S%d][P%d]buf paddr[1]: 0x%x\n", idu->vnode.flow_id, idu->port, idu->hw->capture.paddr[1]);
#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
		if (idu->hw->capture.base.enable) {
			dc_hw_setup_capture(idu->hw);
		} else {
			dc_hw_disable_capture(idu->hw);
		}
#endif
	}
	vio_x_barrier_irqr(fmgr, flags);
}
#endif
/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief idu public parameter setting interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int32_t idu_set_init_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t		      ret = 0;
	struct hobot_idu_dev *idu;
	struct idu_subnode   *subnode;
	struct idu_subdev    *subdev;
	struct vio_node	     *vnode;

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	vnode = subdev->vnode;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (vctx->id == (uint32_t)IDU_OCH_WRITEBACK + VNODE_ID_CAP) {
		vctx->vdev->leader = 1;
		vnode->leader = 1;
	}
#endif
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_set_channel_attr_ex(struct vio_video_ctx *vctx, struct channel_base_cfg_s *cfg)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	ret = idu_ichn_attr_param_check(vctx, cfg);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Check idu%d_ich%d parameter check failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, cfg->channel, ret);
		return -EFAULT;
	}

	// step1: set ichn attr to idu->dc_hw
	ret = idu_ichn_attr_param_update(vctx, cfg);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Update idu%d_ich%d parameter to plane failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, cfg->channel, ret);
		return -EFAULT;
	}

	// step2: write register
	ret = dc_hw_plane_commit(idu->hw, cfg->channel);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Commit idu%d_ich%d parameter failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, cfg->channel, ret);
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_set_layer_ctrl_ex(struct vio_video_ctx *vctx, struct layer_ctrl_s *layer_ctrl)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	if (layer_ctrl->layer_no >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_VNODE_ERR("idu%d channel invalid (%d > %d)\n", vctx->id, layer_ctrl->layer_no, IDU_CHANNEL_NUM);
		return -EINVAL;
	}

	if (idu == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d device is NULL!!\n", vctx->id, layer_ctrl->layer_no);
		return -EINVAL;
	}

	if (idu->hw == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d open fail!!\n", vctx->id, layer_ctrl->layer_no);
		return -EINVAL;
	}

	// step2: commit(write register)
	idu->hw->plane[layer_ctrl->layer_no].chan_base.enable = (uint8_t)layer_ctrl->enable;
	ret = dc_hw_plane_enable(idu->hw, layer_ctrl->layer_no, layer_ctrl->enable);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Commit idu%d_ich%d parameter failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, idu->port, layer_ctrl->layer_no, ret);
	}

	return ret;
}

static int32_t idu_set_layer_cfg_ex(struct vio_video_ctx *vctx, struct layer_ctrl_s *layer_ctrl)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	// step1: set ichn layer cfg top idu->dc_hw
	ret = idu_ichn_attr_layer_cfg_update(vctx, layer_ctrl);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Update idu%d_ich%d layer cfg to plane failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, idu->port, layer_ctrl->layer_no, ret);
		return -EFAULT;
	}

	// step2: commit(write register)
	ret = dc_hw_plane_commit(idu->hw, layer_ctrl->layer_no);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Commit idu%d_ich%d parameter failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, idu->port, layer_ctrl->layer_no, ret);
	}

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief a Interface for dynamic modification of public parameters
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_set_ichn_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t			  ret = 0;
	struct hobot_idu_dev	 *idu;
	struct idu_subdev	 *subdev;
	struct idu_subnode	 *subnode;
	uint32_t		  copy_ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	copy_ret = (uint32_t)copy_from_user((void *)&disp_attr_ex, (void __user *)arg,
				  sizeof(disp_attr_ex));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
			idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
		return -EFAULT;
	}

	switch (disp_attr_ex.type) {
		case DISP_DYNAMIC_CHANNEL:
			ret = idu_set_channel_attr_ex(vctx, &disp_attr_ex.channel_cfg);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to dynamic set channel base cfg.[%d]\n",
					idu->vnode.flow_id, idu->port, vctx->id, ret);
			}
			break;
		case DISP_DYNAMIC_LAYERCTRL:
			ret = idu_set_layer_ctrl_ex(vctx, &disp_attr_ex.layer_ctrl);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to dynamic set layer ctrl.[%d]\n",
					idu->vnode.flow_id, idu->port, vctx->id, ret);
			}
			break;
		case DISP_DYNAMIC_LAYERCFG:
			ret = idu_set_layer_cfg_ex(vctx, &disp_attr_ex.layer_ctrl);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to dynamic set layer cfg.[%d]\n",
					idu->vnode.flow_id, idu->port, vctx->id, ret);
			}
			break;
		default:
			ret = -EINVAL;
			IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid dynamic attr type %d\n",
				idu->vnode.flow_id, idu->port, vctx->id, disp_attr_ex.type);
			break;
	}

	return ret;
}



/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief idu input channel parameter setting interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_set_ichn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t			   ret = 0;
	uint32_t		   ichn_id;
	struct hobot_idu_dev	  *idu;
	struct idu_subdev	  *subdev;
	struct idu_subnode	  *subnode;
	struct channel_base_cfg_s *ichn_cfg;

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;

	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_OR_NULL((void __user *)arg)) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid arg.\n", idu->vnode.flow_id, idu->port, vctx->id);
		return -EINVAL;
	}

	if (vctx->id >= (uint32_t)IDU_ICH_MAX) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid ichn vctx->id.\n", idu->vnode.flow_id, idu->port, vctx->id);
		return -ERANGE;
	}

	ichn_id = vctx->id - VNODE_ID_SRC;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	ichn_cfg = &subnode->idu_cfg.channel_base_cfg[ichn_id];
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = (int32_t)copy_from_user((void *)ichn_cfg, (void __user *)arg,
			     sizeof(struct channel_base_cfg_s));
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Copy idu%d_ich%d parameter from user failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, ichn_id, ret);
		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	IDU_VNODE_DBG("[S%d][P%d][V%d]vctx->id=%d set channel %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			vctx->id, ichn_cfg->channel);
	ret = idu_ichn_attr_param_check(vctx, ichn_cfg);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Check idu%d_ich%d parameter check failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, ichn_id, ret);
		return -EFAULT;
	}

	// step1: set ichn attr to idu->dc_hw
	ret = idu_ichn_attr_param_update(vctx, ichn_cfg);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Update idu%d_ich%d parameter to plane failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, ichn_id, ret);
		return -EFAULT;
	}

	// step2: write register
	ret = dc_hw_plane_commit(idu->hw, ichn_id);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Commit idu%d_ich%d parameter failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id,
			idu->port, ichn_id, ret);
	}

	return ret;
}

static int32_t disp_check_timing_par(const struct disp_timing_s *timing)
{
	if ((timing->hbp > MAX_TIMING_PAR) || (timing->hfp > MAX_TIMING_PAR) ||
	    (timing->hs > MAX_TIMING_PAR) || (timing->vbp > MAX_TIMING_PAR) ||
	    (timing->vfp > MAX_TIMING_PAR) || (timing->vs > MAX_TIMING_PAR)) {
		IDU_VNODE_ERR("Invalid timing paraters!!\n");
		return -EINVAL;
	}

	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_output_cfg_ppcon_check(const struct output_cfg_s *cfg)
{
	if (cfg->ppcon1.contrast > MAX_CONTRAST_VAL) {
		IDU_VNODE_ERR("ppcon1 contrast value exceed 63, exit.\n");
		return -EINVAL;
	}
	if (cfg->ppcon2.theta_abs > MAX_THETA_ABS) {
		IDU_VNODE_ERR("theta abs exceed 255, exit.\n");
		return -EINVAL;
	}
	if (cfg->ppcon2.saturation > MAX_UINT8_VAL) {
		IDU_VNODE_ERR("saturation exceed 255, exit.\n");
		return -EINVAL;
	}
	if (cfg->ppcon2.off_contrast > MAX_UINT8_VAL) {
		IDU_VNODE_ERR("off contrast exceed 255, exit.\n");
		return -EINVAL;
	}
	if ((cfg->ppcon2.off_bright > MAX_BRIGHT_VAL) &&
	    (cfg->ppcon2.off_bright < MIN_BRIGHT_VAL)) {
		IDU_VNODE_ERR("off bright value error, exit.\n");
		return -EINVAL;
	}

	return 0;
}

static int32_t idu_ochn_attr_param_noctxcheck(struct output_cfg_s *cfg)
{
	int32_t ret = 0;

	ret = idu_output_cfg_ppcon_check(cfg);
	if (0 != ret) {
		return ret;
	}

	ret = disp_check_timing_par(&cfg->timing);
	if (0 != ret) {
		return ret;
	}

	return 0;
}

static int32_t idu_ochn_attr_param_check(struct vio_video_ctx *vctx,
					 struct output_cfg_s  *cfg)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (vctx->id - VNODE_ID_CAP != cfg->out_sel && vctx->id - VNODE_ID_CAP != (uint32_t)IDU_OCH_WRITEBACK) {
		IDU_VNODE_ERR("Invalid output channel select %d-%d.\n", vctx->id, cfg->out_sel);
		return -EINVAL;
	}
#endif
	return idu_ochn_attr_param_noctxcheck(cfg);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int idu_attr_update_gamma(
	struct output_cfg_s *cfg, struct dc_hw_display *display)
{
	int32_t i = 0;
	struct idu_gamma_cfg *gamma = &display->gamma;

	gamma->enable = (uint8_t)cfg->ppcon1.gamma_en;
	for (i = 0; i <= (int32_t)SEG_X13_X15; i++) {
		gamma->gamma_val[i][CH_R] = cfg->gamma_cfg.gamma_xr[i].value;
		gamma->gamma_val[i][CH_G] = cfg->gamma_cfg.gamma_xg[i].value;
		gamma->gamma_val[i][CH_B] = cfg->gamma_cfg.gamma_xb[i].value;
	}

	for (i = 0; i <= (int32_t)SEG_Y13_Y15 - (int32_t)SEG_Y1_Y4; i++) {
		gamma->gamma_val[i + (int32_t)SEG_Y1_Y4][CH_R] = cfg->gamma_cfg.gamma_yr[i].value;
		gamma->gamma_val[i + (int32_t)SEG_Y1_Y4][CH_G] = cfg->gamma_cfg.gamma_yg[i].value;
		gamma->gamma_val[i + (int32_t)SEG_Y1_Y4][CH_B] = cfg->gamma_cfg.gamma_yb[i].value;
	}
	gamma->gamma_y16 = cfg->gamma_cfg.gamma_y16rgb.value;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	gamma->dirty = true;

	return 0;
}

static int idu_attr_update_bg(
	struct output_cfg_s *cfg, struct dc_hw_display *display)
{
	struct idu_bg_cfg *bg_cfg = &display->bg;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	bg_cfg->mode = cfg->bgmode;
	bg_cfg->color = cfg->bgcolor;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	bg_cfg->dirty = true;

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int idu_attr_update_ppcon(
	struct output_cfg_s *cfg, struct dc_hw_display *display)
{
	struct idu_bchs_cfg   *bchs = &display->bchs;
	struct idu_dither_cfg *dither = &display->dither;

	dither->dither_flag = (uint8_t)cfg->ppcon1.dithering_flag;
	dither->enable = (uint8_t)cfg->ppcon1.dithering_en;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	dither->dirty = true;

	bchs->bright_en = (uint8_t)cfg->ppcon1.bright_en;
	bchs->off_bright = (int8_t)cfg->ppcon2.off_bright;
	bchs->contrast_en = (uint8_t)cfg->ppcon1.con_en;
	bchs->contrast_val = (uint8_t)cfg->ppcon1.contrast;
	bchs->off_contrast = (uint8_t)cfg->ppcon2.off_contrast;
	bchs->hue_en = (uint8_t)cfg->ppcon1.hue_en;
	bchs->theta_sign = (uint8_t)cfg->ppcon1.theta_sign;
	bchs->theta_abs = (uint8_t)cfg->ppcon2.theta_abs;
	bchs->saturation_en = (uint8_t)cfg->ppcon1.sat_en;
	bchs->saturation_val = (uint8_t)cfg->ppcon2.saturation;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	bchs->dirty = true;

	return 0;
}

static int idu_attr_update_output_dynamic(
	struct output_cfg_s *cfg, struct dc_hw_display *display)
{
	display->bt601_709_sel = cfg->bt601_709_sel;
	(void)idu_attr_update_bg(cfg, display);
	(void)idu_attr_update_ppcon(cfg, display);
	(void)idu_attr_update_gamma(cfg, display);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void idu_ochn_display_attr_update(struct output_cfg_s  *cfg,
					 struct dc_hw_display *display)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	display->enable = cfg->enable;
	display->oneshot_en = cfg->oneshot_en;
	display->bus_format = cfg->out_format;
	display->h_active = (uint16_t)cfg->width;
	display->h_total =
		(uint16_t)(cfg->timing.hbp + cfg->timing.hfp + cfg->timing.hs + cfg->width);
	display->h_sync_start = (uint16_t)(cfg->width + cfg->timing.hfp);
	display->h_sync_end = (uint16_t)(display->h_sync_start + cfg->timing.hs);

	display->v_active = (uint16_t)(cfg->height);
	display->v_total = (uint16_t)(cfg->timing.vbp + cfg->timing.vfp + cfg->timing.vs +
			   cfg->height);
	display->v_sync_start = (uint16_t)(cfg->height + cfg->timing.vfp);
	display->v_sync_end = (uint16_t)(display->v_sync_start + cfg->timing.vs);
	display->mode_clock = (int32_t)cfg->timing.pix_rate;

	(void)idu_attr_update_output_dynamic(cfg, display);
}

static int32_t idu_ochn_writeback_attr_update(void *cfg, struct dc_hw_capture_cfg *cap)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct writeback_channel_cfg_s *usr_cfg = (struct writeback_channel_cfg_s *)cfg;

	cap->base.enable = (uint8_t)usr_cfg->enable;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	cap->base.source = usr_cfg->point;
	cap->base.format = (uint32_t)hbmem_format_to_capture(usr_cfg->format);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	cap->base.dirty = true;

	return 0;
}

static int32_t mipi_csi_tx_pixel_format_to_datatype_bpp(uint32_t  fmt,
							uint32_t *datatype,
							uint32_t *bpp)
{
	int32_t ret = 0;

	switch (fmt) {
	case (int32_t)DT_YUV422_8:
		*datatype = (uint32_t)MIPI_CSI2_DT_YUV422_8;
		*bpp = 16;
		break;
	case (int32_t)DT_RGB888:
		*datatype = (uint32_t)MIPI_CSI2_DT_RGB888;
		*bpp = 24;
		break;
	case (int32_t)DT_RGB565:
		*datatype = (uint32_t)MIPI_CSI2_DT_RGB565;
		*bpp = 16;
		break;
	case (int32_t)DT_RAW_12:
		*datatype = (uint32_t)MIPI_CSI2_DT_RAW_12;
		*bpp = 12;
		break;
	default:
		vio_err("%s: unknown command\n", __func__);
		return -EINVAL;
	}

	return ret;
}

static int32_t mipi_csi_tx_pixel_format_to_ide_path_config(uint32_t  fmt,
							uint32_t *datatype)
{
	int32_t ret = 0;

	switch (fmt) {
	case MIPI_CSI2_DT_YUV422_8:
		*datatype = (uint32_t)RGB2YUV_OUT_DT_YUV422_8BIT;
		break;
	case MIPI_CSI2_DT_RGB888:
		*datatype = (uint32_t)RGB2YUV_OUT_DT_RGB888;
		break;
	case MIPI_CSI2_DT_RGB565:
		*datatype = (uint32_t)RGB2YUV_OUT_DT_RGB565_CONFIG1;
		break;
	default:
		vio_err("%s: unknown mipi datatype\n", __func__);
		return -EINVAL;
	}

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_ochn_csi_attr_update(void			   *cfg,
					struct mipi_csi_dev_priv_s *priv)
{
	int32_t			    ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct csi_dev_channel_cfg_s *usr_cfg = (struct csi_dev_channel_cfg_s *)cfg;
	struct mipi_csi_dev_cfg_t  *set_cfg = &priv->cfg;

	set_cfg->enable = usr_cfg->enable;
	set_cfg->lanes = usr_cfg->lanes;
	set_cfg->fps = usr_cfg->fps;
	ret = mipi_csi_tx_pixel_format_to_datatype_bpp(
		usr_cfg->datatype, &set_cfg->datatype, &set_cfg->bpp);
	if (0 != ret) {
		IDU_VNODE_ERR("[P%d]No match datatype.\n", priv->port);
		return ret;
	}
	set_cfg->mipiclk = usr_cfg->mipiclk;
	set_cfg->width = usr_cfg->width;
	set_cfg->height = usr_cfg->height;
	set_cfg->linelenth = usr_cfg->linelenth;
	set_cfg->framelenth = usr_cfg->framelenth;
	set_cfg->settle = usr_cfg->settle;
	set_cfg->vpg = usr_cfg->vpg;
	set_cfg->ipi_lines = usr_cfg->ipi_lines;
	set_cfg->channel_num = usr_cfg->channel_num;
	set_cfg->vpg_mode = usr_cfg->vpg_mode;
	set_cfg->vpg_hsyncpkt_en = usr_cfg->vpg_hsyncpkt_en;
	set_cfg->lpclk_mode = usr_cfg->lpclk_mode;
	set_cfg->idi_enable = 0;	//idi bypass function use mipidev driver, idu output default disable idi_enable

	return ret;
}
#if IS_ENABLED(CONFIG_HOBOT_DRM_MIPI_DSI)
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_ochn_dsi_attr_update(void			   *cfg,
					struct mipi_dsi_host_priv_s *priv)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct dsi_channel_cfg_s *usr_cfg = (struct dsi_channel_cfg_s *)cfg;
	struct mipi_dsi_host_cfg_t  *set_cfg = &priv->cfg;

	if (usr_cfg->enable == 0U) {
		IDU_VNODE_ERR("mipi dsi%d config is disable\n", priv->port);
		return -EBUSY;
	}
	set_cfg->enable = usr_cfg->enable;
	set_cfg->lanes = usr_cfg->lanes;
	set_cfg->mipiclk = usr_cfg->mipiclk;
	set_cfg->eotp_rx_en = usr_cfg->eotp_rx_en;
	set_cfg->eotp_tx_en = usr_cfg->eotp_tx_en;
	set_cfg->cntmode = usr_cfg->cntmode;
	set_cfg->color_coding = usr_cfg->color_coding;
	set_cfg->channel = usr_cfg->channel;
	set_cfg->cmd_channel = usr_cfg->cmd_channel;
	set_cfg->hsync_low = usr_cfg->hsync_low;
	set_cfg->vsync_low = usr_cfg->vsync_low;
	set_cfg->dataen_low = usr_cfg->dataen_low;
	set_cfg->width = usr_cfg->width;
	set_cfg->height = usr_cfg->height;
	set_cfg->hsa = usr_cfg->hsa;
	set_cfg->hbp = usr_cfg->hbp;
	set_cfg->hline = usr_cfg->hline;
	set_cfg->vsa = usr_cfg->vsa;
	set_cfg->vbp = usr_cfg->vbp;
	set_cfg->vfp = usr_cfg->vfp;
	set_cfg->video_mode = usr_cfg->video_mode;
	set_cfg->vpg = usr_cfg->vpg;

	return 0;
}
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t idu_set_ochn_attr_nocheck(struct vio_video_ctx *vctx, struct output_cfg_s *ochn_cfg, uint32_t is_dynamic)
{
	int32_t	ret = 0;
	struct hobot_idu_dev *idu;
	struct dc_hw         *hw;
	struct dc_hw_display *display;
	uint32_t             ochn_id;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	idu = (struct hobot_idu_dev *)vctx->device;
	hw = idu->hw;
	display = &hw->display;
	display->id = (uint32_t)idu->port;
	//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
	ochn_id = vctx->id - VNODE_ID_CAP;

	idu_ochn_display_attr_update(ochn_cfg, display);
	idu->one_frame_time = ((uint32_t)display->v_total * (uint32_t)display->h_total) / (uint32_t)display->mode_clock;
	idu->flow_monitor = ochn_cfg->montior_enable;
	idu->montior_frame_cnt = ochn_cfg->montior_frame_cnt;
	if (idu->montior_frame_cnt == 0U) {
		idu->montior_frame_cnt = DEFAULT_MON_FRAME_CNT;
	}

	ret = hw->func->display(hw);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]ochn display attribute setup failed.\n",
			idu->vnode.flow_id, idu->port, vctx->id);
		return ret;
	}

	if (ochn_cfg->out_sel == (uint32_t)IDU_OCH_MIPI_CSI_DEV) {
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
		camsys_set_tx_fun(idu->port, 0x8);
#else
		camsys_set_tx_fun(idu->port, 0x0);
#endif
		ret = idu_ochn_csi_attr_update(&ochn_cfg->csi_tx_cfg,
					       idu->csi_priv);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]mipi csi dev channel cfg update failed.[%d]\n",
				idu->vnode.flow_id, idu->port, vctx->id, ret);
			return ret;
		}

		if (idu->csi_priv->cfg.vpg) {
			osal_set_bit((uint32_t)IDU_MIPI_VPG_MODE, &idu->subnode.mode);
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if (ochn_cfg->out_sel == (uint32_t)IDU_OCH_MIPI_DSI) {
#if IS_ENABLED(CONFIG_HOBOT_DRM_MIPI_DSI)
		camsys_set_tx_fun(idu->port, 0x2);
		idu->dsi_priv->cfg.pixel_clock = (uint32_t)display->mode_clock;
		ret = idu_ochn_dsi_attr_update(&ochn_cfg->dsi_cfg, idu->dsi_priv);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]mipi dsi dev channel cfg update failed.[%d]\n",
				idu->vnode.flow_id, idu->port, vctx->id, ret);
			return ret;
		}

		if (idu->dsi_priv->cfg.vpg) {
			osal_set_bit((uint32_t)IDU_MIPI_VPG_MODE, &idu->subnode.mode);
		}
#endif
#endif
	} else {
		IDU_VNODE_ERR("[S%d][P%d][V%d]idu output select failed.[%d]\n",
			idu->vnode.flow_id, idu->port, vctx->id, ochn_cfg->out_sel);
		return -EINVAL;
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (ochn_id == (uint32_t)IDU_OCH_WRITEBACK || (is_dynamic == 1U)) {
		idu_ochn_writeback_attr_update(&ochn_cfg->wb_cfg, &idu->hw->capture);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		IDU_VNODE_DBG("[S%d][P%d][V%d]writeback channel cfg update.\n",
			idu->vnode.flow_id, idu->port, vctx->id);
	}
#endif

	return ret;
}

/**
 * @NO{S09E04C01}
 * @ASIL{B}
 * @brief idu output channel parameter setting interface
 * @param[in] *vctx : vpf framework context
 * @param[in] arg : input parameter
 * @param[out] None
 * @retval "= 0": success
 * @retval "< 0": failure
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_set_ochn_attr(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t		      ret = 0;
	struct hobot_idu_dev *idu;
	struct idu_subdev    *subdev;
	struct idu_subnode   *subnode;
	struct output_cfg_s  *ochn_cfg;

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	if (IS_ERR_OR_NULL((void __user *)arg)) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid arg.\n",
			 idu->vnode.flow_id, idu->port, vctx->id);
		return -EINVAL;
	}

	if (vctx->id < VNODE_ID_CAP || vctx->id > VNODE_ID_CAP + (uint32_t)IDU_OCH_MAX) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid ochn vctx->id %d.\n",
			 idu->vnode.flow_id, idu->port, vctx->id, vctx->id);
		return -ERANGE;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	ochn_cfg = &subnode->idu_cfg.output_cfg;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	ret = (int32_t)copy_from_user((void *)ochn_cfg, (void __user *)arg,
			     sizeof(struct output_cfg_s));
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]copy ochn attr from user failed.\n",
			idu->vnode.flow_id, idu->port, vctx->id);
		return -EFAULT;
	}

#ifdef __linux__
	if (g_debug_priv[idu->port]->config_log) {
		disp_output_cfg_log(idu, ochn_cfg);
	}
#endif

	ret = idu_ochn_attr_param_check(vctx, ochn_cfg);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]ochn cfg check failed.\n",
			idu->vnode.flow_id, idu->port, vctx->id);
		return ret;
	}
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01 SYSSW_V_4.14_01
	return idu_set_ochn_attr_nocheck(vctx, ochn_cfg, 0);
}

static int32_t copy_disp_dynamic_cfg_from_user(
	struct vio_video_ctx *vctx, unsigned long arg, struct disp_dynamic_cfg_s *cfg)
{
	int32_t ret = 0;
	uint32_t copy_ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = (uint32_t)copy_from_user((void *)cfg, (void __user *)arg, sizeof(*cfg));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
					  idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
		ret = -EFAULT;
	}

	return ret;
}

static int32_t idu_set_attr_output_ex(struct vio_video_ctx *vctx, struct output_cfg_s *cfg)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	ret = idu_ochn_attr_param_noctxcheck(cfg);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Check output parameter check failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return -EFAULT;
	}

	return idu_set_ochn_attr_nocheck(vctx, cfg, 1);
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_set_attr_output(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t	ret = 0;
	struct dc_hw         *hw;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;
	hw = idu->hw;

	ret = copy_disp_dynamic_cfg_from_user(vctx, arg, &disp_attr_ex);
	if (ret != 0) {
		return ret;
	}

	if (osal_test_bit((uint32_t)VIO_NODE_START, &vctx->vdev->vnode->state)) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to set dynamic output cfg due to state started\n",
					  idu->vnode.flow_id, idu->port, vctx->id);
		return -EFAULT;
	}
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01 SYSSW_V_4.14_01
	ret = idu_set_attr_output_ex(vctx, &disp_attr_ex.output_cfg);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to set dynamic output cfg.[%d]\n",
					  idu->vnode.flow_id, idu->port, vctx->id, ret);
	}

	return ret;
}

static int32_t idu_set_attr_timing_ex(struct vio_video_ctx *vctx, struct disp_timing_s *timing)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	ret = disp_check_timing_par(timing);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Check timing failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return -EFAULT;
	}

	// step1: set display timing attr to idu->dc_hw
	idu_ochn_display_timing_attr_update(timing, &idu->hw->display);

	// step2: write register
	ret = idu->hw->func->display(idu->hw);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Dynamic display attribute setup failed %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return ret;
	}

	return ret;
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_set_attr_timing(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t	ret = 0;
	struct dc_hw         *hw;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	hw = idu->hw;

	ret = copy_disp_dynamic_cfg_from_user(vctx, arg, &disp_attr_ex);
	if (ret != 0) {
		return ret;
	}
	if (osal_test_bit((uint32_t)VIO_NODE_START, &vctx->vdev->vnode->state)) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to set timing cfg due to state was started\n",
					idu->vnode.flow_id, idu->port, vctx->id);
		return -EFAULT;
	}
	ret = idu_set_attr_timing_ex(vctx, &disp_attr_ex.timing_cfg);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to dynamic set timing cfg.[%d]\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return ret;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_set_attr_gamma(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t	ret = 0;
	struct hobot_idu_dev *idu;
	struct dc_hw         *hw;
	struct dc_hw_display *display;
	struct output_cfg_s   output_cfg;
	uint32_t copy_ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	idu = (struct hobot_idu_dev *)vctx->device;
	hw = idu->hw;
	display = &hw->display;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = (uint32_t)copy_from_user((void *)&output_cfg, (void __user *)arg, sizeof(output_cfg));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
			idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
		return -EFAULT;
	}

	ret = idu_attr_update_gamma(&output_cfg, display);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to set dynamic gamma cfg.[%d]\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
	}

	ret = hw->func->display(hw);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]set attr gamma failed.\n",
			idu->vnode.flow_id, idu->port, vctx->id);
		return ret;
	}

	return ret;
}

int32_t idu_set_attr_output_dynamic(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t	ret = 0;
	struct hobot_idu_dev *idu;
	struct dc_hw         *hw;
	struct dc_hw_display *display;
	struct output_cfg_s   output_cfg;
	struct output_dynamic_cfg_s output_dynamic_cfg;
	uint32_t copy_ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	idu = (struct hobot_idu_dev *)vctx->device;
	hw = idu->hw;
	display = &hw->display;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = (uint32_t)copy_from_user((void *)&output_dynamic_cfg, (void __user *)arg, sizeof(output_dynamic_cfg));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
			idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
		return -EFAULT;
	}

	output_cfg.bgmode = output_dynamic_cfg.bgmode;
	output_cfg.bgcolor = output_dynamic_cfg.bgcolor;
	output_cfg.bt601_709_sel = output_dynamic_cfg.bt601_709_sel;
	output_cfg.ppcon1 = output_dynamic_cfg.ppcon1;
	output_cfg.ppcon2 = output_dynamic_cfg.ppcon2;
	output_cfg.gamma_cfg = output_dynamic_cfg.gamma_cfg;

	(void)idu_attr_update_output_dynamic(&output_cfg, display);

	ret = hw->func->display(hw);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]set attr output dynamic failed.\n",
			idu->vnode.flow_id, idu->port, vctx->id);
		return ret;
	}

	return 0;
}

__attribute__((unused)) static int32_t idu_set_output_attr_ex(struct vio_video_ctx *vctx, struct output_cfg_s *cfg)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	ret = idu_ochn_attr_param_noctxcheck(cfg);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Check output parameter check failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return -EFAULT;
	}

	return idu_set_ochn_attr_nocheck(vctx, cfg, 1);
}

__attribute__((unused)) static int32_t idu_set_timing_attr_ex(struct vio_video_ctx *vctx, struct disp_timing_s *timing)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	struct hobot_idu_dev *idu = (struct hobot_idu_dev *)vctx->device;

	ret = disp_check_timing_par(timing);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Check timing failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return -EFAULT;
	}

	// step1: set display timing attr to idu->dc_hw
	idu_ochn_display_timing_attr_update(timing, &idu->hw->display);

	// step2: write register
	ret = idu->hw->func->display(idu->hw);
	if (0 != ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Dynamic display attribute setup failed %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, ret);
		return ret;
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_set_upscale_attr_ex(struct vio_video_ctx *vctx, struct upscaling_cfg_s *upscale_cfg)
{
	int32_t ret = 0;

	struct hobot_idu_dev *idu;
	struct dc_hw_plane   *hw_plane;

	if (upscale_cfg->layer_no >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_VNODE_ERR("idu%d channel invalid (%d > %d)\n", vctx->id, upscale_cfg->layer_no, IDU_CHANNEL_NUM);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = vctx->device;
	if (idu == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d device is NULL!!\n", vctx->id, upscale_cfg->layer_no);
		return -EINVAL;
	}

	if (idu->hw == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d open fail!!\n", vctx->id, upscale_cfg->layer_no);
		return -EINVAL;
	}

	hw_plane = &idu->hw->plane[upscale_cfg->layer_no];

	// step1: set display upscale attr to idu->dc_hw
	idu_set_upscale_attr_ex_update(upscale_cfg, hw_plane);

	// step2: write register
	ret = dc_hw_plane_commit(idu->hw, upscale_cfg->layer_no);
	if (ret) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Commit idu%d_ich%d parameter failed, ret %d.\n",
			idu->vnode.flow_id, idu->port, vctx->id, idu->port, upscale_cfg->layer_no, ret);
	}

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t idu_get_upscale_attr_ex(struct vio_video_ctx *vctx, struct upscaling_cfg_s *upscale_cfg)
{
	int32_t ret = 0;

	struct hobot_idu_dev *idu;
	struct dc_hw_plane   *hw_plane;

	if (upscale_cfg->layer_no >= (uint32_t)IDU_CHANNEL_NUM) {
		IDU_VNODE_ERR("idu%d channel invalid (%d > %d)\n", vctx->id, upscale_cfg->layer_no, IDU_CHANNEL_NUM);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = vctx->device;
	if (idu == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d device is NULL!!\n", vctx->id, upscale_cfg->layer_no);
		return -EINVAL;
	}

	if (idu->hw == NULL) {
		IDU_VNODE_ERR("idu%d_ich%d open fail!!\n", vctx->id, upscale_cfg->layer_no);
		return -EINVAL;
	}

	hw_plane = &idu->hw->plane[upscale_cfg->layer_no];

	upscale_cfg->enable = hw_plane->scale.enable;
	upscale_cfg->src_width = hw_plane->scale.src_width;
	upscale_cfg->src_height = hw_plane->scale.src_height;
	upscale_cfg->tgt_width = hw_plane->scale.dst_width;
	upscale_cfg->tgt_height = hw_plane->scale.dst_height;

	return ret;
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t idu_set_ochn_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
		int32_t			  ret = 0;
		struct hobot_idu_dev	 *idu;
		struct idu_subdev	 *subdev;
		struct idu_subnode	 *subnode;
		uint32_t		  copy_ret;
		struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

		if (vctx == NULL || vctx->vdev == NULL) {
			IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
			return -EINVAL;
		}

		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
		idu = (struct hobot_idu_dev *)vctx->device;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
		subnode = subdev->subnode;
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
		copy_ret = (uint32_t)copy_from_user((void *)&disp_attr_ex, (void __user *)arg,
											sizeof(disp_attr_ex));
		if (copy_ret != 0u) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
							  idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
				return -EFAULT;
		}

		switch (disp_attr_ex.type) {
		default:
				ret = -EINVAL;
				IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid dynamic attr type %d\n",
							  idu->vnode.flow_id, idu->port, vctx->id, disp_attr_ex.type);
				break;
		}

		return ret;
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_set_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t ret = 0;

	struct hobot_idu_dev	 *idu;
	struct idu_subdev	 *subdev;
	struct idu_subnode	 *subnode;
	uint32_t		  copy_ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
	copy_ret = (uint32_t)copy_from_user((void *)&disp_attr_ex, (void __user *)arg,
										sizeof(disp_attr_ex));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
					  idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
		return -EFAULT;
	}

	switch (disp_attr_ex.type) {
	case DISP_DYNAMIC_UPSCALE:
		ret = idu_set_upscale_attr_ex(vctx, &disp_attr_ex.upscale_cfg);
		if (0 != ret) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to dynamic set upscale cfg.[%d]\n",
						  idu->vnode.flow_id, idu->port, vctx->id, ret);
		}
		break;
	default:
		ret = -EINVAL;
		IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid dynamic attr type %d\n",
					  idu->vnode.flow_id, idu->port, vctx->id, disp_attr_ex.type);
		break;
	}

	return ret;
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t idu_get_attr_ex(struct vio_video_ctx *vctx, unsigned long arg)
{
	int32_t			  ret = 0;
	struct hobot_idu_dev	 *idu;
	struct idu_subdev	 *subdev;
	struct idu_subnode	 *subnode;
	uint32_t		  copy_ret;
	struct disp_dynamic_cfg_s disp_attr_ex = { 0 };

	if (vctx == NULL || vctx->vdev == NULL) {
		IDU_VNODE_ERR("vctx or vctx->vdev is NULL\n");
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	idu = (struct hobot_idu_dev *)vctx->device;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vctx->vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
	copy_ret = (uint32_t)copy_from_user((void *)&disp_attr_ex, (void __user *)arg,
				  sizeof(disp_attr_ex));
	if (copy_ret != 0u) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to copy from user, ret = %d\n",
			idu->vnode.flow_id, idu->port, vctx->id, copy_ret);
		return -EFAULT;
	}

	switch (disp_attr_ex.type) {
		case DISP_DYNAMIC_UPSCALE:
			ret = idu_get_upscale_attr_ex(vctx, &disp_attr_ex.upscale_cfg);
			if (0 != ret) {
				IDU_VNODE_ERR("[S%d][P%d][V%d]Failed to dynamic get upscale cfg.[%d]\n",
					idu->vnode.flow_id, idu->port, vctx->id, ret);
			} else {
				//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				copy_ret = copy_to_user((void __user *)arg, (void *)&disp_attr_ex, sizeof(disp_attr_ex));
				if (copy_ret != 0u) {
					IDU_VNODE_ERR("%s: failed to copy to user, ret = %d\n", __func__, copy_ret);
					ret = -EFAULT;
				}
			}
			break;
		default:
			ret = -EINVAL;
			IDU_VNODE_ERR("[S%d][P%d][V%d]Invalid dynamic get attr type %d\n",
				idu->vnode.flow_id, idu->port, vctx->id, disp_attr_ex.type);
			break;
	}

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t idu_allow_bind(struct vio_subdev *vdev, struct vio_subdev *remote_vdev, enum vio_bind_type bind_type)
{
	int32_t	ret = 0;
	struct hobot_idu_dev	 *idu;
	struct idu_subdev	 *subdev;
	struct idu_subnode	 *subnode;
	struct channel_base_cfg_s *ichn_cfg;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	subdev = container_of(vdev, struct idu_subdev, vdev);
	subnode = subdev->subnode;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	idu = container_of(subnode, struct hobot_idu_dev, subnode);

	if (bind_type != CHN_BIND_M2M) {
		IDU_VNODE_ERR("[S%d][P%d][V%d]bind check invalid bind_type %d, only support M2M\n",
			vdev->vnode->flow_id, idu->port, vdev->id, bind_type);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (vdev->id < (uint32_t)IDU_ICH_MAX) {
		if (remote_vdev->vnode->id != VIN_MODULE &&
		remote_vdev->vnode->id != ISP_MODULE &&
		remote_vdev->vnode->id != PYM_MODULE &&
		remote_vdev->vnode->id != GDC_MODULE &&
		remote_vdev->vnode->id != STH_MODULE &&
		remote_vdev->vnode->id != CODEC_MODULE) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]bind check pre module failed, src_node=%d, dst_node=%d\n",
				vdev->vnode->flow_id, idu->port, vdev->id, remote_vdev->id, vdev->id);
			return -EFAULT;
		}

		ichn_cfg = &subnode->idu_cfg.channel_base_cfg[vdev->id];
		if (remote_vdev->chn_attr.width != ichn_cfg->width ||
			remote_vdev->chn_attr.height != ichn_cfg->height) {
			IDU_VNODE_ERR("[S%d][P%d][V%d]wrong resolution(%d * %d), expect(%d * %d)",
				vdev->vnode->flow_id, idu->port, vdev->id,
				remote_vdev->chn_attr.width, remote_vdev->chn_attr.height,
				ichn_cfg->width, ichn_cfg->height);
			return -EFAULT;
		}

		if (remote_vdev->chn_attr.format != (int32_t)ichn_cfg->format) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if(remote_vdev->chn_attr.format == MEM_PIX_FMT_RAW16 &&
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
				ichn_cfg->format == MEM_PIX_FMT_UYVY422) {
				IDU_VNODE_INFO("[S%d][P%d][V%d]input format(%d), override(%d)",
					vdev->vnode->flow_id, idu->port, vdev->id,
					remote_vdev->chn_attr.format, ichn_cfg->format);
			} else {
				IDU_VNODE_ERR("[S%d][P%d][V%d]wrong format(%d), expect(%d)",
				vdev->vnode->flow_id, idu->port, vdev->id,
				remote_vdev->chn_attr.format, ichn_cfg->format);
				return -EFAULT;
			}
		}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if (vdev->id == (uint32_t)IDU_OCH_WRITEBACK + VNODE_ID_CAP) {
		vdev->chn_attr.width = subnode->idu_cfg.output_cfg.width;
		vdev->chn_attr.height = subnode->idu_cfg.output_cfg.height;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		vdev->chn_attr.format = subnode->idu_cfg.output_cfg.wb_cfg.format;
#endif
	}

	return ret;
}
