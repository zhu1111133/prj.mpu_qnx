//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/*
 * hbre/camsys/libvpf/src/vpf/idu/hbn_idu_cfg.c
 *
 * Copyright (C) 2020 horizon
 *
 *
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>
#include <dlfcn.h>

#include <sys/stat.h>
#include <unistd.h>
#include "hbn_idu_cfg_api.h"
#include "vpf_log.h"
#include "vpf_cfg_parse.h"
#include "adapter/adapter_base.h"
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IDU_GET_JSON_STRING(n, f) \
	((tmp_node = cJSON_GetObjectItem(n, #f)) == NULL) ? 0 : tmp_node->valuestring
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define STRCPY_JSON_STRING(node, field, out_buf) \
		do { \
				cJSON *___tmp = cJSON_GetObjectItem((node), #field); \
				if (___tmp == NULL || !cJSON_IsString(___tmp) || ___tmp->valuestring == NULL) { \
						(out_buf)[0] = '\0'; \
				} else { \
						const char *___src = ___tmp->valuestring; \
						size_t ___len = strlen(___src); \
						size_t ___n = sizeof(out_buf) - 1u; \
						if (___len > ___n) ___len = ___n; \
						(void)memcpy((out_buf), ___src, ___len); \
						(out_buf)[___len] = '\0'; \
				} \
		} while(0)

#define MAX_BOARD_CFG_FILE_LENGTH 512
#define IDU_BLANKING_RATIO 	(1.15)
#define IDU_BLANKING_SYNC_RATIO (0.02)
#define IDU_HBLANKING_RATIO 	(1.25)
#define IDU_VBLANKING_RATIO 	(0.8)
#define IDU_BLANKING_H_RATIO 	(0.02)

osal_static  char g_idu_json_dir[MAX_DISP_NUM][JSON_DIR_SIZE] = { 0 };//global json directory

int32_t idu_vnode_parser_borad_configfile(char *cfg_file, disp_cfg_t *disp_cfg);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t disp_channel_cfg_log(channel_base_cfg_t *channel)
{
	if (channel->channel >= (uint32_t)IDU_ICHN_NUM) {
		vpf_err("Invalid channel id\n");
		return -HB_DISP_FAILED;
	}

	vpf_log("channel%d config:\n", channel->channel);
	vpf_log("\t enable: %d\n", channel->enable);
	vpf_log("\t pri: %d\n", channel->pri);
	vpf_log("\t width: %d\n", channel->width);
	vpf_log("\t height: %d\n", channel->height);
	vpf_log("\t xposition: %d\n", channel->xposition);
	vpf_log("\t yposition: %d\n", channel->yposition);
	vpf_log("\t format: %d\n", channel->format);
	vpf_log("\t alpha: %d\n", channel->alpha);
#ifdef CONFIG_HOBOT_CHIP_J6X
	vpf_log("\t keycolor_low: %d\n", channel->keycolor_low);
	vpf_log("\t keycolor_hig: %d\n", channel->keycolor_hig);
#endif
#ifdef CONFIG_HOBOT_CHIP_J5
	vpf_log("\t keycolor_hig: %d\n", channel->keycolor);
#endif
	vpf_log("\t alpha_sel: %d\n", channel->alpha_sel);
	vpf_log("\t ov_en: %d\n", channel->ov_en);
	vpf_log("\t ov_mode: %d\n", channel->ov_mode);
	vpf_log("\t alpha_en: %d\n", channel->alpha_en);
	vpf_log("\t global_alpha: %d\n", channel->global_alpha);
	vpf_log("\t crop_x: %d\n", channel->crop_x);
	vpf_log("\t crop_y: %d\n", channel->crop_y);
	vpf_log("\t crop_width: %d\n", channel->crop_width);
	vpf_log("\t crop_height: %d\n", channel->crop_height);
	vpf_log("\t rotation: %d\n", channel->rotation);
	vpf_log("\t big_endian: %d\n", channel->argb_endian_sel);
#ifdef CONFIG_HOBOT_CHIP_J6X
	vpf_log("\t up_scaling_enable: %d\n", channel->up_scaling_enable);
	vpf_log("\t dst_width: %d\n", channel->dst_width);
	vpf_log("\t dst_height: %d\n", channel->dst_height);
#endif
	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void disp_output_cfg_log(struct output_cfg_s *cfg)
{
	vpf_log("output config:\n");
	vpf_log("\t bgcolor: %d\n", cfg->bgcolor);
	vpf_log("\t out_sel: %d\n", cfg->out_sel);
	vpf_log("\t width: %d\n", cfg->width);
	vpf_log("\t height: %d\n", cfg->height);

	vpf_log("\t ppcon1 config\n");
	vpf_log("\t\t dithering_flag: %d\n", cfg->ppcon1.dithering_flag);
	vpf_log("\t\t dithering_en: %d\n", cfg->ppcon1.dithering_en);
	vpf_log("\t\t gamma_en: %d\n", cfg->ppcon1.gamma_en);
	vpf_log("\t\t hue_en: %d\n", cfg->ppcon1.hue_en);
	vpf_log("\t\t sat_en: %d\n", cfg->ppcon1.sat_en);
	vpf_log("\t\t con_en: %d\n", cfg->ppcon1.con_en);
	vpf_log("\t\t bright_en: %d\n", cfg->ppcon1.bright_en);
	vpf_log("\t\t theta_sign: %d\n", cfg->ppcon1.theta_sign);
	vpf_log("\t\t contrast: %d\n", cfg->ppcon1.contrast);

	vpf_log("\t ppcon2 config\n");
	vpf_log("\t\t theta_abs: %d\n", cfg->ppcon2.theta_abs);
	vpf_log("\t\t saturation: %d\n", cfg->ppcon2.saturation);
	vpf_log("\t\t off_contrast: %d\n", cfg->ppcon2.off_contrast);
	vpf_log("\t\t off_bright: %d\n", cfg->ppcon2.off_bright);
	// vpf_log("\t\t gamma_value: %0.5f\n", cfg->ppcon2.gamma_value);

	vpf_log("\t display timing config\n");
	vpf_log("\t\t hbp: %d\n", cfg->timing.hbp);
	vpf_log("\t\t hfp: %d\n", cfg->timing.hfp);
	vpf_log("\t\t hs: %d\n", cfg->timing.hs);
	vpf_log("\t\t vbp: %d\n", cfg->timing.vbp);
	vpf_log("\t\t vfp: %d\n", cfg->timing.vfp);
	vpf_log("\t\t vs: %d\n", cfg->timing.vs);
	vpf_log("\t\t vfp_cnt: %d\n", cfg->timing.vfp_cnt);
	vpf_log("\t\t pixel rate: %d\n", cfg->timing.pix_rate);

	if ((uint32_t)OCHN_MIPI_CSI_DEV == cfg->out_sel) {
		vpf_log("\t MIPI CSI DEV config\n");
		vpf_log("\t\t lanes: %d\n", cfg->csi_tx_cfg.lanes);
		vpf_log("\t\t fps: %d\n", cfg->csi_tx_cfg.fps);
		vpf_log("\t\t datatype: %x\n", cfg->csi_tx_cfg.datatype);
		vpf_log("\t\t bpp: %d\n", cfg->csi_tx_cfg.bpp);
		vpf_log("\t\t mipiclk: %d\n", cfg->csi_tx_cfg.mipiclk);
		vpf_log("\t\t width: %d\n", cfg->csi_tx_cfg.width);
		vpf_log("\t\t height: %d\n", cfg->csi_tx_cfg.height);
		vpf_log("\t\t linelenth: %d\n", cfg->csi_tx_cfg.linelenth);
		vpf_log("\t\t framelenth: %d\n", cfg->csi_tx_cfg.framelenth);
		vpf_log("\t\t settle: %d\n", cfg->csi_tx_cfg.settle);
		vpf_log("\t\t vpg: %d\n", cfg->csi_tx_cfg.vpg);
		vpf_log("\t\t ipi_lines: %d\n", cfg->csi_tx_cfg.ipi_lines);
		vpf_log("\t\t channel_num: %d\n", cfg->csi_tx_cfg.channel_num);
		vpf_log("\t\t lpclk_mode: %d\n", cfg->csi_tx_cfg.lpclk_mode);
		vpf_log("\t\t vpg_mode: %d\n", cfg->csi_tx_cfg.vpg_mode);
		vpf_log("\t\t vpg_hsyncpkt_en: %d\n", cfg->csi_tx_cfg.vpg_hsyncpkt_en);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	} else if ((uint32_t)OCHN_MIPI_DSI == cfg->out_sel) {
		vpf_log("\t MIPI DSI HOST config\n");
		vpf_log("\t\t enable: %d\n", cfg->dsi_cfg.enable);
		vpf_log("\t\t lanes: %d\n", cfg->dsi_cfg.lanes);
		vpf_log("\t\t mipiclk: %d\n", cfg->dsi_cfg.mipiclk);
		vpf_log("\t\t eotp_rx_en: %d\n", cfg->dsi_cfg.eotp_rx_en);
		vpf_log("\t\t eotp_tx_en: %d\n", cfg->dsi_cfg.eotp_tx_en);
		vpf_log("\t\t cntmode: %d\n", cfg->dsi_cfg.cntmode);
		vpf_log("\t\t color_coding: %d\n", cfg->dsi_cfg.color_coding);
		vpf_log("\t\t channel: %d\n", cfg->dsi_cfg.channel);
		vpf_log("\t\t cmd_channel: %d\n", cfg->dsi_cfg.cmd_channel);
		vpf_log("\t\t hsync_low: %d\n", cfg->dsi_cfg.hsync_low);
		vpf_log("\t\t vsync_low: %d\n", cfg->dsi_cfg.vsync_low);
		vpf_log("\t\t dataen_low: %d\n", cfg->dsi_cfg.dataen_low);
		vpf_log("\t\t width: %d\n", cfg->dsi_cfg.width);
		vpf_log("\t\t heigth: %d\n", cfg->dsi_cfg.height);
		vpf_log("\t\t hsa: %d\n", cfg->dsi_cfg.hsa);
		vpf_log("\t\t hbp: %d\n", cfg->dsi_cfg.hbp);
		vpf_log("\t\t hline: %d\n", cfg->dsi_cfg.hline);
		vpf_log("\t\t vsa: %d\n", cfg->dsi_cfg.vsa);
		vpf_log("\t\t vbp: %d\n", cfg->dsi_cfg.vbp);
		vpf_log("\t\t vfp: %d\n", cfg->dsi_cfg.vfp);
		vpf_log("\t\t video_mode: %d\n", cfg->dsi_cfg.video_mode);
		vpf_log("\t\t vpg: %d\n", cfg->dsi_cfg.vpg);
	} else {
		vpf_err("Unknow config\n");
#endif
	}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	vpf_log("\t Writeback config\n");
	vpf_log("\t\t enable: %d\n", cfg->wb_cfg.enable);
	vpf_log("\t\t format: %d\n", cfg->wb_cfg.format);
	vpf_log("\t\t point: %x\n", cfg->wb_cfg.point);
#endif
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void disp_board_cfg_log(struct board_info_s *cfg)
{
	vpf_log("board config\n");
	vpf_log("\t board type: %d\n", cfg->type);
	vpf_log("\t port num: %d\n", cfg->port_num);

	vpf_log("\t serial name: %s\n", cfg->serial_info.serial_name);
	vpf_log("\t serial addr: 0x%x\n", cfg->serial_info.serial_addr);
	vpf_log("\t bus num: %d\n", cfg->serial_info.bus_num);
	vpf_log("\t work mode: %d\n", cfg->serial_info.work_mode);
}

/**
 * @ASIL{B}
 * @brief Read json file
 *
 * @param [in] path json file path
 * @param [out] buff json file buffer
 *
 * @retval json file buffer size
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//uint32_t disp_get_cfg_file(const char *path, char **buff)
//{
//	FILE	   *file;
//	struct stat statbuf;
//	size_t	    ret = 0;

//	file = fopen(path, "r");
//	if (NULL == file) {
//		vpf_err("file %s open failed\n", TAG, __func__, path);
//		return 0;
//	}
//	if (stat(path, &statbuf) != HB_DISP_SUCCESS) {
//		vpf_err("error get file information\n", TAG, __func__);
//		fclose(file);
//		return 0;
//	}
//	if (0 == statbuf.st_size) {
//		vpf_err("read file size error\n", TAG, __func__);
//		fclose(file);
//		return 0;
//	}
//	*buff = (char *)malloc((size_t)(statbuf.st_size + 1)); /* PRQA S 2707 */
//	if (NULL == *buff) {
//		vpf_err("file buff malloc failed\n", TAG, __func__);
//		fclose(file);
//		return 0;
//	}
//	memset((void *)*buff, (int)0, (size_t)(statbuf.st_size + 1));
//	ret = fread(*buff, (size_t)statbuf.st_size, (size_t)1, file);
//	if (ret != 1) {
//		vpf_err("read json failed\n", TAG, __func__);
//	}
//	fclose(file);
//	return (uint32_t)statbuf.st_size;
//}

static int32_t idu_get_json_value_check(const cJSON *node, const char *json_string)
{
	cJSON *p_node;
	int32_t ret = -HB_DISP_FAILED;

	if ((node == NULL) || (json_string == NULL)) {
		vpf_log("node or string is null\n");
		return -HB_DISP_FAILED;
	}
	p_node = cJSON_GetObjectItem(node, json_string);
	if (p_node == NULL) {
		/*! <explain> node has empty json value*/
		vpf_warn("%s has empty json value\n", json_string);
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (p_node->type == cJSON_String) {
		if ((p_node->valuestring == NULL) || (p_node->valuestring[0] != '0')) {
			vpf_warn("json %s value not valid error\n", json_string);
			return -HB_DISP_FAILED;
		}
		errno = 0;
		ret = (int32_t)strtol(p_node->valuestring, NULL, 0);
		if (errno != 0) {
			vpf_warn("strtol fail, errno: %d\n", errno);
		}
	} else {
		ret = p_node->valueint;
	}
	return ret;
}

static uint32_t idu_get_json_value_default(const cJSON *node, const char *json_string, uint32_t def)
{
	int32_t ret = 0;

	ret = idu_get_json_value_check(node, json_string);
	if (ret < 0) {
		vpf_dbg("%s use default %d\n", json_string, def);
		ret = (int32_t)def;
	}

	return (uint32_t)ret;
}

osal_static  void idu_store_cfg_directory(uint32_t id, const char *json_file)
{
	size_t length;
	char *last_slash;

	if (id >= MAX_DISP_NUM) {
		vpf_err("invalid display id %d\n", id);
		return ;
	}

	memset(g_idu_json_dir[id], 0, JSON_DIR_SIZE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	last_slash = strrchr(json_file, '/');
	if (last_slash != NULL) {
		length = strlen(json_file) - strlen(last_slash) + (size_t)1u;
		if (length < (size_t)((uint64_t)JSON_DIR_SIZE - 1u)) {
			memcpy(g_idu_json_dir[id], json_file, length);
			g_idu_json_dir[id][length] = '\0';
			vpf_dbg("cfg dir %s\n", g_idu_json_dir[id]);
		} else {
			vpf_warn("json file name strings are too long > %d\n", JSON_DIR_SIZE);
		}
	}
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse channel config file
 *
 * @param [in] root json file root node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void parser_configfile_channel_cfg(const void *root, disp_cfg_t *disp_cfg)
{
	cJSON *channel_node;
	uint32_t i;
	char node[30] = { 0 };
	channel_base_cfg_t *channel_cfg;
#ifdef CONFIG_HOBOT_CHIP_J6X
	cJSON *scale_node;
#endif
	for (i = 0u; i < (uint32_t)IDU_ICHN_NUM; i++) {
		channel_cfg = &disp_cfg->channel_base_cfg[i];
		(void)snprintf(node, sizeof(node), "channel%d_config", i);
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
		channel_node = cJSON_GetObjectItem((const cJSON *)root, node);
		if (NULL != channel_node) {
			channel_cfg->enable = (uint32_t)vpf_get_json_value(channel_node, "ch_en");
			channel_cfg->channel = i;
			channel_cfg->pri = (uint32_t)idu_get_json_value_default(channel_node, "pri", i);
			channel_cfg->width = (uint32_t)vpf_get_json_value(channel_node, "src_width");
			channel_cfg->height = (uint32_t)vpf_get_json_value(channel_node, "src_height");
			channel_cfg->format = (uint32_t)vpf_get_json_value(channel_node, "format");
			channel_cfg->xposition = (uint32_t)vpf_get_json_value(channel_node, "xpos");
			channel_cfg->yposition = (uint32_t)vpf_get_json_value(channel_node, "ypos");
			channel_cfg->alpha_sel = (uint32_t)vpf_get_json_value(channel_node, "alpha_sel");
			channel_cfg->ov_mode = (uint32_t)vpf_get_json_value(channel_node, "overmode");
			channel_cfg->alpha_en = (uint32_t)vpf_get_json_value(channel_node, "alpha_en");
			channel_cfg->alpha = (uint32_t)vpf_get_json_value(channel_node, "alpha");
#ifdef CONFIG_HOBOT_CHIP_J5
			channel_cfg->keycolor = (uint32_t)vpf_get_json_value(channel_node, "keycolor");
#endif
			channel_cfg->crop_x = (uint32_t)vpf_get_json_value(channel_node, "crop_x");
			channel_cfg->crop_y = (uint32_t)vpf_get_json_value(channel_node, "crop_y");

			channel_cfg->crop_width = (uint32_t)idu_get_json_value_default(channel_node, "crop_width", channel_cfg->width);
			channel_cfg->crop_height = (uint32_t)idu_get_json_value_default(channel_node, "crop_height", channel_cfg->height);
#ifdef CONFIG_HOBOT_CHIP_J6X
			channel_cfg->keycolor_hig = (uint32_t)vpf_get_json_value(channel_node, "keycolor_high");
			channel_cfg->keycolor_low = (uint32_t)vpf_get_json_value(channel_node, "keycolor_low");
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
			if (i == (uint32_t)IDU_ICHN3 || i == (uint32_t)IDU_ICHN4) {
				channel_cfg->rgb565_convert_sel = (uint32_t)vpf_get_json_value(channel_node, "rgb565_to_rgb888");
				channel_cfg->argb_endian_sel = (uint32_t)vpf_get_json_value(channel_node, "big_endian");
			} else {
#endif
				channel_cfg->rotation = (uint32_t)vpf_get_json_value(channel_node, "rotation");
#ifdef CONFIG_HOBOT_CHIP_J6X
				scale_node = cJSON_GetObjectItem((const cJSON *)channel_node, "upscale_config");
				channel_cfg->up_scaling_enable = (uint32_t)vpf_get_json_value(scale_node, "up_scaling_enable");
				channel_cfg->dst_width = (uint32_t)idu_get_json_value_default(scale_node, "dst_width", channel_cfg->crop_width);
				channel_cfg->dst_height = (uint32_t)idu_get_json_value_default(scale_node, "dst_height", channel_cfg->crop_height);
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
			}
#endif
		} else {
			channel_cfg->channel = i;
			channel_cfg->pri = i;
			vpf_dbg("layer %d use default setting\n", i);
		}
	}
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_04
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t idu_cal_timing_param(uint32_t width, uint32_t height, uint32_t fps, uint32_t *pixclk,
		uint32_t *hbp, uint32_t *hfp, uint32_t *hs,
		uint32_t *vbp, uint32_t *vfp, uint32_t *vs)
{
	double_t total_ratio, target_pclk, base_pclk;
	uint32_t htotal, vtotal, hblank, vblank, h_remain, v_remain, pclk;
	int32_t retry_cal = 0;

	if (fps == 0U || width == 0U || height == 0U) {
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	base_pclk = (double)(fps * width * height);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (*pixclk == MAX_PLUS_IDU_PCLK / 1000U) {	//fix timing for evm plus 450M dpiclk
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_pclk = MAX_PLUS_IDU_PCLK;
	} else if (*pixclk == 0U) {	//auto cal timing, default use base clk
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
		target_pclk = MAX_IDU_PCLK;
	} else {	// do nothing for already set pixclk
		return 0;
	}
#else
	if (base_pclk < (double_t)MIM_IDU_PCLK) {
		target_pclk = (double_t)MIM_IDU_PCLK * IDU_BLANKING_RATIO;
	} else if (base_pclk > (double_t)MAX_IDU_PCLK) {
		return -HB_DISP_FAILED;
	} else {
		target_pclk = (double_t)base_pclk * IDU_BLANKING_RATIO;
	}
#endif

	total_ratio = sqrt(target_pclk / base_pclk);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	pclk = (uint32_t)round((double)(fps * width * height) * total_ratio * total_ratio);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	htotal = (uint32_t)round(width * total_ratio * IDU_HBLANKING_RATIO);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	vtotal = (uint32_t)round(height * total_ratio * IDU_VBLANKING_RATIO);

	if (htotal < width + 10U) {
		htotal = width + 10U;
		retry_cal = 1;
	}

	if (vtotal < height + 10U) {
		vtotal = height + 10U;
		retry_cal = 1;
	}

	if (retry_cal == 1) {
		pclk = htotal * vtotal * fps;
	}

	hblank = htotal - width;
	vblank = vtotal - height;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	*hs = (uint32_t)round(hblank * IDU_BLANKING_SYNC_RATIO);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	*vs = (uint32_t)round(vblank * IDU_BLANKING_SYNC_RATIO);

	if (*hs < 4U)
		*hs = 4U;
	if (*vs < 4U)
		*vs = 4U;

	h_remain = hblank - *hs;
	v_remain = vblank - *vs;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	*hfp = h_remain * IDU_BLANKING_H_RATIO;
	*hbp = h_remain - *hfp;
	if (*hbp + *hs > 4095U) {	// hbp+hs > 4095, fix hbp value for maximum value limit
		*hbp = 4095U - *hs;
		*hfp = h_remain - *hbp;
	}
	*vfp = v_remain / 2U;
	*vbp = v_remain - *vfp;
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
	if (pclk < (uint32_t)MIM_IDU_PCLK || pclk > (uint32_t)MAX_IDU_PCLK) {
		return -HB_DISP_FAILED;
	}
#endif
	if (*hfp == 0U || *hbp == 0U || *vfp == 0U || *vbp == 0U) {
		return -HB_DISP_FAILED;
	}
	*pixclk = pclk / 1000U;
	vpf_log("pclk = %dKhz hfp = %d hbp = %d hs = %d vfp = %d vbp = %d vs = %d\n", *pixclk, *hfp, *hbp, *hs, *vfp, *vbp, *vs);

	return 0;
}
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void parse_ouput_cfg_csi(const cJSON *ochn_node, disp_cfg_t *disp_cfg)
{
	struct csi_dev_channel_cfg_s *csi_cfg = &disp_cfg->output_cfg.csi_tx_cfg;
	csi_cfg->enable = (uint16_t)vpf_get_json_value(ochn_node, "enable");
	csi_cfg->lanes = (uint16_t)idu_get_json_value_default(ochn_node, "lanes", 4);
	if (csi_cfg->fps == 0U) {
		csi_cfg->fps = (uint16_t)vpf_get_json_value(ochn_node, "fps");
	}
	csi_cfg->datatype = (uint32_t)vpf_get_json_value(ochn_node, "datatype");
	csi_cfg->mipiclk = (uint16_t)vpf_get_json_value(ochn_node, "mipiclk");
	csi_cfg->width = (uint16_t)idu_get_json_value_default(ochn_node, "width", disp_cfg->output_cfg.width);
	csi_cfg->height = (uint16_t)idu_get_json_value_default(ochn_node, "height", disp_cfg->output_cfg.height);
	csi_cfg->linelenth = (uint16_t)vpf_get_json_value(ochn_node, "linelenth");
	csi_cfg->framelenth = (uint16_t)vpf_get_json_value(ochn_node, "framelenth");
	csi_cfg->ipi_lines = (uint16_t)vpf_get_json_value(ochn_node, "ipi_lines");
	csi_cfg->settle = (uint16_t)vpf_get_json_value(ochn_node, "settle");
	csi_cfg->vpg = (uint16_t)vpf_get_json_value(ochn_node, "vpg");
	csi_cfg->channel_num = (uint16_t)idu_get_json_value_default(ochn_node, "channel_num", 1);
	csi_cfg->lpclk_mode = (uint8_t)idu_get_json_value_default(ochn_node, "lpclk_mode", 1);
	csi_cfg->vpg_mode = (uint8_t)vpf_get_json_value(ochn_node, "vpg_mode");
	csi_cfg->vpg_hsyncpkt_en = (uint8_t)vpf_get_json_value(ochn_node, "vpg_hsyncpkt_en");
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_04
static int32_t idu_htoi(char s[])
{
	int32_t i;
	int32_t n = 0;

	if (s[0] == '0' && (s[1] =='x' || s[1] =='X')) {
		i = 2;
	} else {
		i = 0;
	}
	for (; (s[i] >= '0' && s[i] <= '9') || (s[i] >= 'a' && s[i] <= 'z') || (s[i] >='A' && s[i] <= 'Z'); ++i) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_0.0
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		if (tolower((unsigned char)s[i]) > (int32_t)'9') {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_0.0
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			n = 16 * n + ((int32_t)((int32_t)10 + tolower((unsigned char)s[i])) - (int32_t)'a');
		} else {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_0.0
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
			n = 16 * n + (tolower((unsigned char)s[i]) - (int32_t)'0');
		}
	}

	return n;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t board_get_pin_ctrl(cJSON *pin_node, struct pin_ctrl_info_s *pin_ctrl_info)
{
	int32_t array_size = 0, array_index;
	cJSON *arrayitem = NULL;

	if (pin_node == NULL) {
		vpf_err("pin_node is null\n");
		return -HB_DISP_FAILED;
	}

	if (pin_ctrl_info == NULL) {
		vpf_err("pin_ctrl_info is null\n");
		return -HB_DISP_FAILED;
	}

	array_size = cJSON_GetArraySize(pin_node);
	array_size = array_size < PIN_CTRL_MAX_NUM ? array_size : PIN_CTRL_MAX_NUM;
	pin_ctrl_info->pin_ctrl_num = array_size;
	for(array_index = 0; array_index < array_size; array_index++) {
		arrayitem = cJSON_GetArrayItem(pin_node, array_index);
		if(NULL != arrayitem) {
			pin_ctrl_info->pin_ctrl[array_index].gpio_pin = vpf_get_json_value(arrayitem, "gpio_pin");
			pin_ctrl_info->pin_ctrl[array_index].gpio_level = vpf_get_json_value(arrayitem, "gpio_level");
			pin_ctrl_info->pin_ctrl[array_index].power_delay = vpf_get_json_value(arrayitem, "power_delay");
		}
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t parse_output_serial_cfg(const cJSON *board_node, disp_cfg_t *disp_cfg)
{
	cJSON *node = NULL, *bus_node = NULL, *pin_node = NULL, *arrayitem = NULL, *des_node = NULL;
	char port[16] = {0};
	char deserial[20] = {0};
	char board_addr[10] = {0};
	uint32_t i;
	board_info_t *board_info = &disp_cfg->board_info;

	board_info->port_num = (uint32_t)vpf_get_json_value(board_node, "port_number");
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
	board_info->interface_type = (enum interface_type_e)vpf_get_json_value(board_node, "interface_type");
	node = cJSON_GetObjectItem(board_node, "bus_num");
	if (node == NULL) {
		vpf_warn("can't get bus_num config for board!\n");
		return -HB_DISP_FAILED;
	}
	bus_node = cJSON_GetArrayItem(node, board_info->dsi_id);
	if (bus_node == NULL) {
		bus_node = cJSON_GetArrayItem(node, 0);
		if (bus_node == NULL) {
			vpf_warn("can't get bus_node config for board!\n");
			return -HB_DISP_FAILED;
		}
	}
	board_info->bus_num = (uint32_t)bus_node->valueint;

	for (i = 0; i < board_info->port_num; i++) {
		(void)snprintf(port, sizeof(port), "port_%d", i);
		node = cJSON_GetObjectItem(board_node, port);
		if (node == NULL) {
			vpf_warn("can't get port config for dsi!\n");
			return -HB_DISP_FAILED;
		}

		board_info->port_info[i].width = vpf_get_json_value(node, "width");
		board_info->port_info[i].height = vpf_get_json_value(node, "height");
		board_info->port_info[i].fps = vpf_get_json_value(node, "fps");
		STRCPY_JSON_STRING(node, format, board_info->port_info[i].format);
		board_info->port_info[i].deserial_id = vpf_get_json_value(node, "deserial_id");;
	}

	if (board_info->type == SERDES) {
		node = cJSON_GetObjectItem(board_node, "serial");
		if (node == NULL) {
			vpf_warn("can't get serial config for dsi!\n");
			return -HB_DISP_FAILED;
		}
		board_info->serial_info.work_mode = vpf_get_json_value(node, "work_mode");
		STRCPY_JSON_STRING(node, serial_name, board_info->serial_info.serial_name);
		STRCPY_JSON_STRING(node, serial_addr, board_addr);
		board_info->serial_info.serial_addr = idu_htoi(board_addr);
		board_info->serial_info.bus_num = (int32_t)board_info->bus_num;
		for (i = 0; i < board_info->port_num; i++) {
			(void)snprintf(deserial, sizeof(deserial), "deserial_%d", i);
			des_node = cJSON_GetObjectItem(board_node, deserial);
			if (des_node != NULL) {
				STRCPY_JSON_STRING(des_node, deserial_name, board_info->deserial_info[i].deserial_name);
				STRCPY_JSON_STRING(des_node, deserial_addr, board_addr);
				board_info->deserial_info[i].deserial_addr = idu_htoi(board_addr);
				board_info->deserial_info[i].bus_num = (int32_t)board_info->bus_num;
			} else {
				board_info->deserial_info[i].deserial_addr = 0xFF;
			}
		}
		pin_node = cJSON_GetObjectItem(node, "pin_ctrl");
		if (pin_node != NULL) {
			for (i = 0; i < (uint32_t)PIN_CTRL_PURP_MAX; i++) {
				arrayitem = cJSON_GetArrayItem(pin_node, (int32_t)i);
				if (NULL != arrayitem) {
					board_get_pin_ctrl(arrayitem, &board_info->serial_info.pin_ctrl_info[i]);
				}
			}
		}
	} else if (board_info->type == DSI2HDMI) {
		node = cJSON_GetObjectItem(board_node, "dsi2hdmi");
		if (node == NULL) {
			vpf_warn("can't get board config for dsi!\n");
			return -HB_DISP_FAILED;
		}
		STRCPY_JSON_STRING(node, dsi2hdmi_name, board_info->dsi2hdmi_info.dsi2hdmi_name);
		STRCPY_JSON_STRING(node, dsi2hdmi_addr, board_addr);
		board_info->dsi2hdmi_info.dsi2hdmi_addr = idu_htoi(board_addr);
		pin_node = cJSON_GetObjectItem(node, "pin_ctrl");
		if (pin_node != NULL) {
			for (i = 0; i < (uint32_t)PIN_CTRL_PURP_MAX; i++) {
				arrayitem = cJSON_GetArrayItem(pin_node, (int32_t)i);
				if (NULL != arrayitem) {
					board_get_pin_ctrl(arrayitem, &board_info->dsi2hdmi_info.pin_ctrl_info[i]);
				}
			}
		}
	} else {
		vpf_err("Uknow board type\n");
	}

	vpf_dbg("parse serdes board config success\n");

	return 0;
}

static int32_t parse_output_board_cfg(cJSON *board_node, disp_cfg_t *disp_cfg)
{
	int32_t ret = 0;
	void *txser_fd = NULL;
	// static int32_t (*fn)(uint32_t port) = NULL;

	disp_cfg->board_info.dsi_id = (int32_t)disp_cfg->disp_id;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (disp_cfg->board_info.type == TXSER) {
		txser_fd = dlopen("libtxser_adapter.so", RTLD_LAZY);
		if (txser_fd == NULL) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("dlopen %s  error %s\n", "libtxser_adapter.so", dlerror());
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			return -HB_DISP_FAILED;
		}

		disp_cfg->board_info.txser_info.txser_fd = txser_fd;
		// dlsym txser json init

		ret = hbn_disp_txser_parse_cfg(disp_cfg, board_node);

	} else if (disp_cfg->board_info.type == SERDES) {
		ret = parse_output_serial_cfg(board_node, disp_cfg);
	} else if (disp_cfg->board_info.type == DSI2HDMI) {

	}

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void board_info_binding(struct board_info_s *board, struct dsi_channel_cfg_s *dsi_cfg)
{
	int32_t i = 0;

	for (i = 0; i < (int32_t)board->port_num; i++) {
		struct port_info_s *pi = &board->port_info[i];
		if (pi->deserial_id >= 0) {
			pi->deserial_info = &board->deserial_info[pi->deserial_id];
			board->deserial_info[pi->deserial_id].port_info = pi;
		}
		pi->serial_info = &board->serial_info;
		board->serial_info.port_info[i] = pi;
		pi->panel_info = &board->panel_info;
		board->panel_info.port_info = pi;
		pi->dsi2hdmi_info = &board->dsi2hdmi_info;
		board->dsi2hdmi_info.port_info = pi;

		pi->dsi_cfg.lanes = dsi_cfg->lanes;
		pi->dsi_cfg.mipiclk = dsi_cfg->mipiclk;
		pi->dsi_cfg.eotp_rx_en = dsi_cfg->eotp_rx_en;
		pi->dsi_cfg.eotp_tx_en = dsi_cfg->eotp_tx_en;
		pi->dsi_cfg.cntmode = dsi_cfg->cntmode;
		pi->dsi_cfg.channel = dsi_cfg->channel;
		pi->dsi_cfg.color_coding = dsi_cfg->color_coding;
		pi->dsi_cfg.video_mode = dsi_cfg->video_mode;
		pi->dsi_cfg.width = dsi_cfg->width;
		pi->dsi_cfg.height = dsi_cfg->height;
	}

	return;
}

static void parse_output_cfg_capture(const cJSON *node, disp_cfg_t *disp_cfg)
{
	struct writeback_channel_cfg_s *cfg = &disp_cfg->output_cfg.wb_cfg;
	cfg->enable = (uint16_t)vpf_get_json_value(node, "enable");
	cfg->point = (uint16_t)vpf_get_json_value(node, "src_sel");
	cfg->format = (uint16_t)vpf_get_json_value(node, "format");
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void parse_ouput_cfg_dsi(const cJSON *ochn_node, disp_cfg_t *disp_cfg)
{
	struct dsi_channel_cfg_s *dsi_cfg = (struct dsi_channel_cfg_s *)&disp_cfg->output_cfg.dsi_cfg;

	dsi_cfg->enable = (uint16_t)vpf_get_json_value(ochn_node, "enable");
	dsi_cfg->lanes = (uint16_t)vpf_get_json_value(ochn_node, "lanes");
	dsi_cfg->mipiclk = (uint16_t)vpf_get_json_value(ochn_node, "mipiclk");
	dsi_cfg->eotp_rx_en = (uint16_t)vpf_get_json_value(ochn_node, "eotp_rx_en");
	dsi_cfg->eotp_tx_en = (uint16_t)vpf_get_json_value(ochn_node, "eotp_tx_en");
	dsi_cfg->cntmode = (uint16_t)vpf_get_json_value(ochn_node, "cntmode");
	dsi_cfg->color_coding = (uint16_t)vpf_get_json_value(ochn_node, "color_coding");
	dsi_cfg->channel = (uint16_t)vpf_get_json_value(ochn_node, "channel");
	dsi_cfg->cmd_channel = (uint16_t)vpf_get_json_value(ochn_node, "cmd_channel");
	dsi_cfg->hsync_low = (uint8_t)vpf_get_json_value(ochn_node, "hsync_low");
	dsi_cfg->vsync_low = (uint8_t)vpf_get_json_value(ochn_node, "vsync_low");
	dsi_cfg->dataen_low = (uint8_t)vpf_get_json_value(ochn_node, "dataen_low");
	dsi_cfg->width = (uint16_t)vpf_get_json_value(ochn_node, "width");
	dsi_cfg->height = (uint16_t)vpf_get_json_value(ochn_node, "height");
	dsi_cfg->hsa = (uint16_t)vpf_get_json_value(ochn_node, "hsa");
	dsi_cfg->hbp = (uint16_t)vpf_get_json_value(ochn_node, "hbp");
	dsi_cfg->hline = (uint16_t)vpf_get_json_value(ochn_node, "hline");
	dsi_cfg->vsa = (uint16_t)vpf_get_json_value(ochn_node, "vsa");
	dsi_cfg->vbp = (uint16_t)vpf_get_json_value(ochn_node, "vbp");
	dsi_cfg->vfp = (uint16_t)vpf_get_json_value(ochn_node, "vfp");
	dsi_cfg->video_mode = (uint16_t)vpf_get_json_value(ochn_node, "video_mode");
	dsi_cfg->vpg = (uint16_t)vpf_get_json_value(ochn_node, "vpg");
}
#endif
/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json file output config
 *
 * @param [in] root json file outputcfg node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t parse_output_cfg_output(const cJSON *outputcfg, disp_cfg_t *disp_cfg)
{
	cJSON *ochn_node = NULL;
	cJSON *wb_node = NULL;
	cJSON *board_node = NULL;
	char board_file[MAX_BOARD_CFG_FILE_LENGTH] = "";
	char board_json_path[JSON_DIR_SIZE] = { 0 };
	char *board_json_name;
	output_cfg_t *output_cfg = &disp_cfg->output_cfg;
	int32_t written;
	int32_t ret = 0;

	if (disp_cfg->disp_id >= MAX_DISP_NUM) {
		vpf_err("invalid display id %d\n", disp_cfg->disp_id);
		return -HB_DISP_FAILED;
	}

	output_cfg->enable = (uint16_t)vpf_get_json_value(outputcfg, "enable");
	output_cfg->out_sel = (uint16_t)vpf_get_json_value(outputcfg, "output_mode");
	output_cfg->width = (uint16_t)vpf_get_json_value(outputcfg, "panel_width");
	output_cfg->height = (uint16_t)vpf_get_json_value(outputcfg, "panel_height");
	output_cfg->bgcolor = (uint16_t)vpf_get_json_value(outputcfg, "bg_color");
	output_cfg->bgmode = (uint16_t)vpf_get_json_value(outputcfg, "bg_mode");
	output_cfg->out_format = (uint16_t)vpf_get_json_value(outputcfg, "out_format");
	output_cfg->oneshot_en = (uint16_t)vpf_get_json_value(outputcfg, "one_shot");
	output_cfg->montior_enable = (uint16_t)vpf_get_json_value(outputcfg, "monitor_enable");
	if (output_cfg->montior_enable != 0U) {
		output_cfg->montior_frame_cnt = (uint16_t)vpf_get_json_value(outputcfg, "monitor_frame_cnt");
	}
	output_cfg->csi_tx_cfg.fps = (uint16_t)vpf_get_json_value(outputcfg, "fps");

	switch (output_cfg->out_sel) {
	case (uint16_t)OCHN_MIPI_CSI_DEV:
		ochn_node = cJSON_GetObjectItem((const cJSON *)outputcfg, "csi_tx_channel");
		if (ochn_node == NULL) {
			vpf_warn("can't get csi config from json file!\n");
			return -HB_DISP_FAILED;
		}
		parse_ouput_cfg_csi(ochn_node, disp_cfg);
		break;
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	case (uint16_t)OCHN_MIPI_DSI:
		ochn_node = cJSON_GetObjectItem((const cJSON *)outputcfg, "dsi_host_channel");
		if (ochn_node == NULL) {
			vpf_warn("can't get dsi host config from json file!\n");
			return -HB_DISP_FAILED;
		}
		parse_ouput_cfg_dsi(ochn_node, disp_cfg);
		break;
#endif
	default:
		vpf_err("Unkown config\n");
		break;
	}

	wb_node = cJSON_GetObjectItem((const cJSON *)outputcfg, "writeback");
	if (wb_node == NULL) {
		vpf_warn("can't get writeback config\n");
	} else {
		parse_output_cfg_capture(wb_node, disp_cfg);
	}

	board_node = cJSON_GetObjectItem((const cJSON *)outputcfg, "board");
	if (board_node == NULL) {
		vpf_warn("can't get board config for board!\n");
	} else {
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5_01
		disp_cfg->board_info.type = (board_type_e)vpf_get_json_value(board_node, "board_type");
		if (disp_cfg->board_info.type != NONE_BOARD) {
			STRCPY_JSON_STRING(board_node, config, board_file);
			if (board_file[0] != '/') {
				written = snprintf(board_json_path, sizeof(board_json_path),
																	"%s%s",
																	g_idu_json_dir[disp_cfg->disp_id],
																	board_file);
				if (written < 0 || (size_t)written >= sizeof(board_json_path)) {
					vpf_err("board JSON path too long (dir: %s, file: %s)\n",
							g_idu_json_dir[disp_cfg->disp_id], board_file);
					return -HB_DISP_FAILED;
				}
				board_json_name = board_json_path;
			} else {
				board_json_name = board_file;
			}
			vpf_log("parse board %d config: %s\n", disp_cfg->board_info.type, board_json_name);
			ret = idu_vnode_parser_borad_configfile(board_json_name, disp_cfg);
			if (ret) {
				vpf_warn("failed to parse %s!\n", board_json_name);
				return ret;
			}
			board_info_binding(&disp_cfg->board_info, &disp_cfg->output_cfg.dsi_cfg);
		}
	}

	return HB_DISP_SUCCESS;
}

static float64_t idu_getJsonNodeValue_double(const cJSON *const object, const char *const string)
{
	cJSON *node;

	node = cJSON_GetObjectItem(object, string);
	if (NULL != node) {
		return node->valuedouble;
	}
	vpf_warn("cant get '%s' from json file, set 0 as default!\n", string);
	return (float64_t)0;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json file output effect config
 *
 * @param [in] root json file outputcfg node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void parse_output_cfg_effect(const cJSON *outputcfg, disp_cfg_t *disp_cfg)
{
	output_cfg_t *output_cfg = &disp_cfg->output_cfg;
	output_cfg->ppcon1.dithering_flag = (uint32_t)vpf_get_json_value(outputcfg, "dithering_flag");
	output_cfg->ppcon1.dithering_en = (uint32_t)vpf_get_json_value(outputcfg, "dithering_en");
	output_cfg->ppcon1.gamma_en = (uint32_t)vpf_get_json_value(outputcfg, "gamma_en");
	output_cfg->ppcon1.hue_en = (uint32_t)vpf_get_json_value(outputcfg, "hue_en");
	output_cfg->ppcon1.sat_en = (uint32_t)vpf_get_json_value(outputcfg, "sat_en");
	output_cfg->ppcon1.con_en = (uint32_t)vpf_get_json_value(outputcfg, "contrast_en");
	output_cfg->ppcon1.bright_en = (uint32_t)vpf_get_json_value(outputcfg, "bright_en");
	output_cfg->ppcon1.theta_sign = (uint32_t)vpf_get_json_value(outputcfg, "theta_sign");
	output_cfg->ppcon1.contrast = (uint32_t)vpf_get_json_value(outputcfg, "contrast_val");
	output_cfg->ppcon2.theta_abs = (uint32_t)vpf_get_json_value(outputcfg, "theta_abs");
	output_cfg->ppcon2.saturation = (uint32_t)vpf_get_json_value(outputcfg, "sat_val");
	output_cfg->ppcon2.off_contrast = (uint32_t)vpf_get_json_value(outputcfg, "off_contrast");
	output_cfg->ppcon2.off_bright = (uint32_t)vpf_get_json_value(outputcfg, "bright_val");
	output_cfg->ppcon2.gamma_value = (float32_t)idu_getJsonNodeValue_double(outputcfg, "gamma_val");
	output_cfg->bt601_709_sel = (uint32_t)vpf_get_json_value(outputcfg, "bt601_709_sel");
	//gamma_value = output_cfg->ppcon2.gamma_value;
	hb_disp_cal_gamma_regval(output_cfg->ppcon2.gamma_value, &output_cfg->gamma_cfg);
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json file scale config
 *
 * @param [in] root json file upscale_config node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//static void parser_configfile_scale_cfg(const void *root, disp_cfg_t *disp_cfg)
//{
//	cJSON		*scale_node;
//	upscaling_cfg_t *scale_cfg = &disp_cfg->scale_cfg;

//	scale_node = cJSON_GetObjectItem((const cJSON *)root, "upscale_config");
//	if (scale_node == NULL) {
//		vpf_warn("can't get scale config from json file!\n", TAG,
//			__func__);
//		return;
//	}
//	scale_cfg->enable = vpf_get_json_value(scale_node, "scale_en");
//	scale_cfg->src_width = vpf_get_json_value(scale_node, "src_size_width");
//	scale_cfg->src_height = vpf_get_json_value(scale_node, "src_size_height");
//	scale_cfg->tgt_width = vpf_get_json_value(scale_node, "tgt_size_width");
//	scale_cfg->tgt_height = vpf_get_json_value(scale_node, "tgt_size_height");
//	scale_cfg->step_x =
//		cal_step_up(disp_handle[disp_id]->scale_cfg.src_width,
//			    disp_handle[disp_id]->scale_cfg.tgt_width);
//	scale_cfg->step_y =
//		cal_step_up(disp_handle[disp_id]->scale_cfg.src_height,
//			    disp_handle[disp_id]->scale_cfg.tgt_height);
//	scale_cfg->pos_x = 0;
//	scale_cfg->pos_y = 0;
//}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json file timing config
 *
 * @param [in] root json file upscale_config node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static void parse_configfile_timing_cfg(const void *root, disp_timing_t *timing_cfg)
{
	cJSON *timing_node;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	timing_node = cJSON_GetObjectItem((const cJSON *)root, "timing_config");
	if (timing_node != NULL) {
		timing_cfg->hbp = (uint32_t)vpf_get_json_value(timing_node, "hbp");
		timing_cfg->hfp = (uint32_t)vpf_get_json_value(timing_node, "hfp");
		timing_cfg->hs = (uint32_t)vpf_get_json_value(timing_node, "hs");
		timing_cfg->vbp = (uint32_t)vpf_get_json_value(timing_node, "vbp");
		timing_cfg->vfp = (uint32_t)vpf_get_json_value(timing_node, "vfp");
		timing_cfg->vs = (uint32_t)vpf_get_json_value(timing_node, "vs");
		timing_cfg->vfp_cnt = (uint32_t)vpf_get_json_value(timing_node, "vfp_cnt");
		timing_cfg->pix_rate = (uint32_t)vpf_get_json_value(timing_node, "pixel_rate");
	}
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json file output config
 *
 * @param [in] root json file outputconfig node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
static int32_t parser_configfile_output_cfg(const void *root, disp_cfg_t *disp_cfg)
{
	cJSON *output_node = NULL;
	int32_t ret;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	output_node = cJSON_GetObjectItem((const cJSON *)root, "outputconfig");
	if (output_node == NULL) {
		vpf_err("fail get output config from json file!\n");
		return -HB_DISP_FAILED;
	}
	parse_output_cfg_effect(output_node, disp_cfg);

	ret = parse_output_cfg_output(output_node, disp_cfg);
	if (ret) {
		vpf_err("fail to parse output config file\n");
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json config file
 *
 * @param [in] disp_cfg cJSON struct pointer
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t paser_disp_configfile(const cJSON *disp_node, disp_cfg_t *disp_cfg)
{
	int32_t ret = 0;

	parser_configfile_channel_cfg(disp_node, disp_cfg);

	if (parser_configfile_output_cfg(disp_node, disp_cfg) != HB_DISP_SUCCESS) {
		vpf_err("parse output cfg fail!\n");
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}

	//parser_configfile_scale_cfg(disp_node, disp_cfg);
	parse_configfile_timing_cfg(disp_node, &disp_cfg->output_cfg.timing);
	if (disp_cfg->output_cfg.timing.pix_rate == 0U ||
		disp_cfg->output_cfg.timing.hbp == 0U ||
		disp_cfg->output_cfg.timing.hfp == 0U ||
		disp_cfg->output_cfg.timing.hs == 0U ||
		disp_cfg->output_cfg.timing.vbp == 0U ||
		disp_cfg->output_cfg.timing.vfp == 0U ||
		disp_cfg->output_cfg.timing.vs == 0U) {
		ret = idu_cal_timing_param(disp_cfg->output_cfg.width,
					disp_cfg->output_cfg.height,
					disp_cfg->output_cfg.csi_tx_cfg.fps,
					&disp_cfg->output_cfg.timing.pix_rate,
					&disp_cfg->output_cfg.timing.hbp,
					&disp_cfg->output_cfg.timing.hfp,
					&disp_cfg->output_cfg.timing.hs,
					&disp_cfg->output_cfg.timing.vbp,
					&disp_cfg->output_cfg.timing.vfp,
					&disp_cfg->output_cfg.timing.vs);
		if (ret) {
			vpf_err("Calculation %dx%d@%d timing param failed\n", disp_cfg->output_cfg.width,
						disp_cfg->output_cfg.height,
						disp_cfg->output_cfg.csi_tx_cfg.fps);
			return ret;
		}
	}

	if (disp_cfg->output_cfg.out_sel == 0U) {
		if (disp_cfg->output_cfg.csi_tx_cfg.ipi_lines == 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			disp_cfg->output_cfg.csi_tx_cfg.ipi_lines = disp_cfg->output_cfg.timing.vbp +
				disp_cfg->output_cfg.timing.vfp +
				disp_cfg->output_cfg.timing.vs +
				disp_cfg->output_cfg.height;
		}
	}

	return 0;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json config file for display vnode instance
 *
 * @param [in] root json file device node
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
__attribute__((unused)) static int32_t disp_node_parser_config(const cJSON *root, disp_cfg_t *disp_cfg)
{
	cJSON *id_node = NULL;
	if (root == NULL || disp_cfg == NULL) {
		vpf_err("invalid input pointer, parse config file fail!\n");
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	id_node = cJSON_GetObjectItem(root, "idu0");
	if (NULL != id_node) {
		disp_cfg->disp_id = 0;
	} else {
		id_node = cJSON_GetObjectItem(root, "idu1");
		if (NULL != id_node) {
			disp_cfg->disp_id = 1;
		} else {
			vpf_err("Invalid idu config node\n");
			return -HB_DISP_PARSER_CFG_FILE_FAIL;
		}
	}

	if (paser_disp_configfile(id_node, disp_cfg) != HB_DISP_SUCCESS) {
		vpf_err("error paser node\n");
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}

	return 0;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t idu_vnode_parser_configfile(char *cfg_file, disp_cfg_t *disp_cfg)
{
	int32_t ret;
	char *cfgbuf = NULL;
	struct stat statbuf;
	cJSON *root;
	FILE *f_file = NULL;

	f_file = fopen(cfg_file, "r");
	if (NULL == f_file) {
		vpf_err("%s file open filed.\n", cfg_file);
		return -HB_DISP_OPEN_CFG_FILE_FAIL;
	}

	(void)stat(cfg_file, &statbuf);
	if (0 == statbuf.st_size) {
		vpf_err("cfgfile size is zero.\n");
		(void)fclose(f_file);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	cfgbuf = (char *)malloc((size_t)statbuf.st_size + 1u);
	if (NULL == cfgbuf) {
		vpf_err("Filed to malloc cfgbuf.\n");
		(void)fclose(f_file);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}

	memset(cfgbuf, 0, (size_t)statbuf.st_size + 1u);
	ret = (int32_t)fread(cfgbuf, (size_t)statbuf.st_size, 1, f_file);
	if (ret < 1) {
		vpf_err("fread json failed."); /*PRQA S 1036,4423,1035*/
		(void)fclose(f_file);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)cfgbuf); /*PRQA S 5118*/
		return -HBN_STATUS_VIN_JSON_PARSE_FAIL;
	}

	vpf_dbg("cfgbuf read size: %d\n", ret);

	root = cJSON_Parse((const char *)cfgbuf);
	if (NULL == root) {
		vpf_err("Parse config file root filed.\n");
		(void)fclose(f_file);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(cfgbuf);
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}

	idu_store_cfg_directory(disp_cfg->disp_id, cfg_file);

	ret = disp_parser_configfile_id(root, disp_cfg->disp_id, disp_cfg);
	if (0 != ret) {
		vpf_err("Parse config to disp_cfg filed.\n");
	}
	(void)fclose(f_file);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(cfgbuf);
	cJSON_Delete(root);

	return ret;
}

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t idu_vnode_parser_borad_configfile(char *cfg_file, disp_cfg_t *disp_cfg)
{
	int32_t ret;
	char *buf = NULL;
	struct stat statbuf;
	cJSON *root;
	FILE *f_file = NULL;

	f_file = fopen(cfg_file, "r");
	if (NULL == f_file) {
		vpf_err("%s file open filed.\n", cfg_file);
		return -HB_DISP_OPEN_CFG_FILE_FAIL;
	}

	(void)stat(cfg_file, &statbuf);
	if (0 == statbuf.st_size) {
		vpf_err("cfgfile size is zero.\n");
		(void)fclose(f_file);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	buf = (char *)malloc((size_t)(statbuf.st_size) + 1u);
	if (NULL == buf) {
		vpf_err("Filed to malloc cfgbuf.\n");
		(void)fclose(f_file);
		return -HB_DISP_OPEN_DEVICE_FAIL;
	}

	memset((void *)buf, 0, (size_t)(statbuf.st_size) + 1u);
	ret = (int32_t)fread(buf, (size_t)statbuf.st_size, 1, f_file);
	if (ret < 1) {
		vpf_err("fread json failed."); /*PRQA S 1036,4423,1035*/
		(void)fclose(f_file);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free((void *)buf); /*PRQA S 5118*/
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}

	vpf_dbg("cfgbuf size: %ld read size: %d\n", statbuf.st_size, ret);

	root = cJSON_Parse((const char *)buf);
	if (NULL == root) {
		vpf_err("Parse config file root filed.\n");
		(void)fclose(f_file);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(buf);
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}

	ret = parse_output_board_cfg(root, disp_cfg);
	if (0 != ret) {
		vpf_err("Parse config to disp_cfg filed.\n");
	}
	(void)fclose(f_file);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(buf);
	cJSON_Delete(root);

	return ret;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json config file for display device instance
 *
 * @param [in] root json file device node
 * @param [in] disp_id display device id
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t disp_parser_configfile_id_init(cJSON *root, uint32_t disp_id, disp_cfg_t *disp_cfg)
{
	cJSON *disp_node = NULL;
	cJSON *id_node = NULL;
	char node[10];

	if (root == NULL || disp_cfg == NULL) {
		vpf_err("invalid input pointer, parse config file fail!\n");
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (disp_id >= MAX_DISP_NUM) {
		vpf_err("open fail, invalid display id\n");
		return -HB_DISP_INVALID_DISP_ID;
	}

	(void)snprintf(node, sizeof(node), "disp%d", disp_id);
	disp_node = cJSON_GetObjectItem((const cJSON *)root, node);
	if (disp_node != NULL) {
		id_node = cJSON_GetObjectItem(disp_node, "display_id");
		if (NULL != id_node) {
			disp_cfg->disp_id = (uint32_t)vpf_get_json_value(disp_node, "display_id");
			if (disp_cfg->disp_id != disp_id) {
				vpf_err("open fail, invalid display id\n");
				return -HB_DISP_INVALID_DISP_ID;
			}
		} else {
			disp_cfg->disp_id = disp_id;
		}

		if (paser_disp_configfile(disp_node, disp_cfg) != HB_DISP_SUCCESS) {
			vpf_err("error paser %s config!!\n", node);
			return -HB_DISP_PARSER_CFG_FILE_FAIL;
		}
	} else {
		vpf_err("can't find %s config!!\n", node);
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}

	vpf_log("disp_parser_configfile end success!\n");
	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse json config file for display device instance
 *
 * @param [in] root json file device node
 * @param [in] disp_id display device id
 * @param [out] disp_cfg pointor to disp_cfg_t
 *
 * @retval "= 0" success
 * @retval <0 failed
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t disp_parser_configfile_id(cJSON *root, uint32_t disp_id, disp_cfg_t *disp_cfg)
{
	cJSON *disp_node;
	char node[10];

	if (root == NULL || disp_cfg == NULL) {
		vpf_err("invalid input pointer, parse config file fail!\n");
		return -HB_DISP_INPUT_POINTER_NULL;
	}

	if (disp_id >= MAX_DISP_NUM) {
		vpf_err("open fail, invalid display id\n");
		return -HB_DISP_INVALID_DISP_ID;
	}
	disp_cfg->disp_id = disp_id;
	(void)snprintf(node, sizeof(node), "idu%d", disp_id);
	disp_node = cJSON_GetObjectItem(root, node);
	if (disp_node != NULL) {
		if (paser_disp_configfile(disp_node, disp_cfg) != HB_DISP_SUCCESS) {
			vpf_err("error paser %s config!!\n", node);
			return -HB_DISP_PARSER_CFG_FILE_FAIL;
		}
	} else {
		if (paser_disp_configfile(root, disp_cfg) != HB_DISP_SUCCESS) {
			vpf_err("error paser %s config!!\n", node);
			return -HB_DISP_PARSER_CFG_FILE_FAIL;
		}
	}

	vpf_log("disp_parser_configfile end success!\n");
	return HB_DISP_SUCCESS;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief parse idu node config
 * @param[in] const void *root: point to cJSON instance
 * @param[in] disp_cfg_t *idu_cfg: point to idu config
 * @param[out] uint32_t *disp_node_id:idu context id
 * @retval "< 0": failure
 * @retval "= 0": success
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t idu_node_parser_config(const void *root, disp_cfg_t *idu_cfg)
{
	int32_t ret = 0;
	uint32_t node_id = 0;
	cJSON *cfg_file_node;
	char idu_json_path[JSON_DIR_SIZE] = { 0 };
	char *idu_json_name;
	if ((NULL == root) || (NULL == idu_cfg)) {
		vpf_err("root %p, cfg %p.\n", root, idu_cfg);
		return -HB_DISP_FAILED;
	}
	memset(idu_cfg, 0, sizeof(disp_cfg_t));
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	node_id = (uint32_t)vpf_get_json_value((const cJSON *)root, "idu_node_id");
	if (node_id != 0U) {
		vpf_err("Invalid idu vnode id[%d]\n", node_id);
		return -HB_DISP_INVALID_DISP_ID;
	}
	idu_cfg->ctx_id = node_id;
	vpf_log("idu node id %d\n", node_id);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	idu_cfg->disp_id = (uint32_t)vpf_get_json_value((const cJSON *)root, "hw_id");
	if (idu_cfg->disp_id >= MAX_DISP_NUM) {
		vpf_err("Invalid idu hw id[%d]\n", idu_cfg->disp_id);
		return -HB_DISP_INVALID_DISP_ID;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.04
	cfg_file_node = cJSON_GetObjectItem((const cJSON *)root, "cfg_file");
	if (cfg_file_node == NULL) {
		vpf_err("Invalied idu config file\n");
		return -HB_DISP_PARSER_CFG_FILE_FAIL;
	}
	idu_json_name = vpf_combine_json_name(idu_json_path, cfg_file_node->valuestring);
	vpf_log("idu%d config file %s\n", idu_cfg->disp_id, idu_json_name);

	ret = idu_vnode_parser_configfile(idu_json_name, idu_cfg);
	return ret;
}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Calculate upscale step-up parameter
 *
 * @param [in] src source
 * @param [in] tgt target
 *
 * @retval step-up parameter
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//static uint32_t cal_step_up(uint32_t src, uint32_t tgt)
//{
//	float32_t src_size, tgt_size;
//	float32_t step_up;

//	src_size = (float32_t)src;
//	tgt_size = (float32_t)tgt;
//	step_up = (float32_t)SCALE_STEP_SCALE * (src_size - (float32_t)1) /
//		  (tgt_size - (float32_t)1);
//	return (uint32_t)step_up;
//}

/**
 * @NO{S12E02C04U}
 * @ASIL{B}
 * @brief Calculate gamma register value
 *
 * @param [in] gamma_val gamma value
 * @param [in] disp_id display device id
 *
 * @retval NA
 *
 * @callgraph
 * @callergraph
 * @data_read NULL
 * @data_updated NULL
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_disp_cal_gamma_regval(float32_t gamma_val, gamma_cfg_t *gamma_cfg)
{
	#define GAMMA_SEG (17u)
	uint32_t gamma_X[GAMMA_SEG] =
		{0, 16, 32, 48, 64, 80, 96, 112, 128, 144,
			160, 176, 192, 208, 224, 240, 255};
	uint32_t gamma_Y[GAMMA_SEG] = {0};
	float32_t gamma_fY[GAMMA_SEG] = {0.0f};
	uint32_t i0;

	for (i0 = 0u; i0 < GAMMA_SEG; i0++) {
		gamma_fY[i0] = (float32_t)255 * (float32_t)pow((float64_t)gamma_X[i0] /
				(float64_t)255, (float64_t)gamma_val);
		gamma_Y[i0] = (gamma_fY[i0] <= 255.0) ? (uint32_t)(gamma_fY[i0]) : (255u);
	}
	gamma_cfg->gamma_xb[0].value =
		gamma_X[4] << 24u | gamma_X[3] << 16u | gamma_X[2] << 8u | gamma_X[1];
	gamma_cfg->gamma_xg[0].value =
		gamma_cfg->gamma_xb[0].value;
	gamma_cfg->gamma_xr[0].value =
		gamma_cfg->gamma_xb[0].value;

	gamma_cfg->gamma_xb[1].value =
		gamma_X[8] << 24 | gamma_X[7] << 16 | gamma_X[6] << 8 | gamma_X[5];
	gamma_cfg->gamma_xg[1].value =
		gamma_cfg->gamma_xb[1].value;
	gamma_cfg->gamma_xr[1].value =
		gamma_cfg->gamma_xb[1].value;

	gamma_cfg->gamma_xb[2].value =
		gamma_X[12] << 24 | gamma_X[11] << 16 | gamma_X[10] << 8 | gamma_X[9];
	gamma_cfg->gamma_xg[2].value =
		gamma_cfg->gamma_xb[2].value;
	gamma_cfg->gamma_xr[2].value =
		gamma_cfg->gamma_xb[2].value;

	gamma_cfg->gamma_xb[3].value =
		gamma_X[15] << 16 | gamma_X[14] << 8 | gamma_X[13];
	gamma_cfg->gamma_xg[3].value =
		gamma_cfg->gamma_xb[3].value;
	gamma_cfg->gamma_xr[3].value =
		gamma_cfg->gamma_xb[3].value;

	gamma_cfg->gamma_yb[0].value =
		gamma_Y[3] << 24 | gamma_Y[2] << 16 | gamma_Y[1] << 8 | gamma_Y[0];
	gamma_cfg->gamma_yg[0].value =
		gamma_cfg->gamma_yb[0].value;
	gamma_cfg->gamma_yr[0].value =
		gamma_cfg->gamma_yb[0].value;

	gamma_cfg->gamma_yb[1].value =
		gamma_Y[7] << 24 | gamma_Y[6] << 16 | gamma_Y[5] << 8 | gamma_Y[4];
	gamma_cfg->gamma_yg[1].value =
		gamma_cfg->gamma_yb[1].value;
	gamma_cfg->gamma_yr[1].value =
		gamma_cfg->gamma_yb[1].value;

	gamma_cfg->gamma_yb[2].value =
		gamma_Y[11] << 24 | gamma_Y[10] << 16 | gamma_Y[9] << 8 | gamma_Y[8];
	gamma_cfg->gamma_yg[2].value =
		gamma_cfg->gamma_yb[2].value;
	gamma_cfg->gamma_yr[2].value =
		gamma_cfg->gamma_yb[2].value;

	gamma_cfg->gamma_yb[3].value =
		gamma_Y[15] << 24 | gamma_Y[14] << 16 | gamma_Y[13] << 8 | gamma_Y[12];
	gamma_cfg->gamma_yg[3].value =
		gamma_cfg->gamma_yb[3].value;
	gamma_cfg->gamma_yr[3].value =
		gamma_cfg->gamma_yb[3].value;

	gamma_cfg->gamma_y16rgb.value =
		gamma_Y[16] << 16 | gamma_Y[16] << 8 | gamma_Y[16];

	return 0;
}

int32_t hbn_disp_board_init(board_info_t *board_info)
{
	int32_t i, j;
	int32_t ret = 0;

	for (i = 0; i < (int32_t)board_info->port_num; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Init serdes port%d %d begin\n", i, board_info->interface_type);
		ret = adapter_ctrl(WORK_STATE_INIT, board_info->interface_type, &board_info->port_info[i]);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("Init adapter failed(ret = %d)\n", ret);
			for (j = 0; j < i; j++) {
				ret = adapter_ctrl(WORK_STATE_DEINIT, board_info->interface_type, &board_info->port_info[j]);
				if (ret) {
					//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
					vpf_err("Deinit adapter failed(ret = %d)\n", ret);
				}
			}
			return -HB_DISP_FAILED;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Init serdes port%d end\n", i);
	}

	return ret;
}

int32_t hbn_disp_board_start(board_info_t *board_info)
{
	int32_t i;
	int32_t ret = 0;

	for (i = 0; i < (int32_t)board_info->port_num; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Start serdes port%d begin\n", i);
		ret = adapter_ctrl(WORK_STATE_START, board_info->interface_type, &board_info->port_info[i]);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("Start adapter failed(ret = %d)\n", ret);
			return -HB_DISP_FAILED;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Start serdes port%d end\n", i);
	}

	return ret;
}

int32_t hbn_disp_board_stop(board_info_t *board_info)
{
	int32_t i;
	int32_t ret = 0;

	for (i = 0; i < (int32_t)board_info->port_num; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Stop serdes port%d begin\n", i);
		ret = adapter_ctrl(WORK_STATE_STOP, board_info->interface_type, &board_info->port_info[i]);
		if (ret) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("Stop adapter failed(ret = %d)\n", ret);
			return -HB_DISP_FAILED;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Stop serdes port%d end\n", i);
	}

	return ret;
}

int32_t hbn_disp_board_deinit(board_info_t *board_info)
{
	int32_t i;
	int32_t ret = 0;

	for (i = 0; i < (int32_t)board_info->port_num; i++) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Deinit serdes port%d begin\n", i);
		ret = adapter_ctrl(WORK_STATE_DEINIT, board_info->interface_type, &board_info->port_info[i]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("Deinit serdes port%d end\n", i);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hbn_disp_txser_parse_cfg(disp_cfg_t *disp_cfg, const cJSON *board_node)
{
	int32_t ret = 0;
	int32_t (*parse_cfg)(uint32_t port, const cJSON *board_node) = NULL;

	if (disp_cfg->board_info.txser_info.txser_fd == NULL) {
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	parse_cfg = dlsym(disp_cfg->board_info.txser_info.txser_fd, "hbn_txser_adapter_cfg_init");
	if (parse_cfg == NULL) {
		vpf_err("get txser cfg interface failed\n");
		return -HB_DISP_FAILED;
	}

	ret = parse_cfg(disp_cfg->disp_id, board_node);
	if (ret) {
		vpf_err("parse txser config failed\n");
		return ret;
	}

	return 0;
}

int32_t hbn_disp_txser_init(disp_cfg_t *disp_cfg)
{
	int32_t ret = 0;
	int32_t (*init)(uint32_t port) = NULL;

	if (disp_cfg->board_info.txser_info.txser_fd == NULL) {
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	init = dlsym(disp_cfg->board_info.txser_info.txser_fd, "hbn_txser_adapter_init");
	if (init == NULL) {
		vpf_err("get txser init interface failed\n");
		return -HB_DISP_FAILED;
	}

	ret = init(disp_cfg->disp_id);
	if (ret) {
		vpf_err("init txser failed\n");
		return ret;
	}

	return 0;
}

int32_t hbn_disp_txser_deinit(disp_cfg_t *disp_cfg)
{
	int32_t ret = 0;
	int32_t (*deinit)(uint32_t port) = NULL;

	if (disp_cfg->board_info.txser_info.txser_fd == NULL) {
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_1_violation:SUPPRESS], ## violation reason SYSSW_V_11.1_01
	deinit = dlsym(disp_cfg->board_info.txser_info.txser_fd, "hbn_txser_adapter_deinit");
	if (deinit == NULL) {
		vpf_err("get txser deinit interface failed\n");
		return -HB_DISP_FAILED;
	}

	ret = deinit(disp_cfg->disp_id);
	if (ret) {
		vpf_err("init txser failed\n");
		return ret;
	}

	dlclose(disp_cfg->board_info.txser_info.txser_fd);

	return 0;
}