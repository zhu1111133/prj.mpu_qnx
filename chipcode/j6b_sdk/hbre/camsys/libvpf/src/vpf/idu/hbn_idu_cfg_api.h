//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/*
 * hbn_idu_cfg_interface.h
 *
 * Copyright (C) 2020 horizon
 *
 *
 */

#ifndef __HBN_IDU_CFG_INTERFACE_H__
#define __HBN_IDU_CFG_INTERFACE_H__

#include "hbn_idu_cfg.h"

int32_t disp_parser_configfile_id_init(cJSON *root, uint32_t disp_id, disp_cfg_t *disp_cfg);
int32_t disp_parser_configfile_id(cJSON *root, uint32_t disp_id, disp_cfg_t *disp_cfg);
int32_t idu_vnode_parser_configfile(char *cfg_file, disp_cfg_t *disp_cfg);
int32_t idu_node_parser_config(const void *root, disp_cfg_t *idu_cfg);
int32_t disp_channel_cfg_log(channel_base_cfg_t *channel);
void disp_output_cfg_log(struct output_cfg_s *cfg);
int32_t hb_disp_cal_gamma_regval(float32_t gamma_val, gamma_cfg_t *gamma_cfg);
void board_info_binding(struct board_info_s *board, struct dsi_channel_cfg_s *dsi_cfg);
int32_t hbn_disp_board_init(board_info_t *board_info);
int32_t hbn_disp_board_start(board_info_t *board_info);
int32_t hbn_disp_board_stop(board_info_t *board_info);
int32_t hbn_disp_board_deinit(board_info_t *board_info);
int32_t hbn_disp_txser_parse_cfg(disp_cfg_t *disp_cfg, const cJSON *board_node);
int32_t hbn_disp_txser_init(disp_cfg_t *disp_cfg);
int32_t hbn_disp_txser_deinit(disp_cfg_t *disp_cfg);
int32_t idu_cal_timing_param(uint32_t width, uint32_t height, uint32_t fps, uint32_t *pixclk,
		uint32_t *hbp, uint32_t *hfp, uint32_t *hs,
		uint32_t *vbp, uint32_t *vfp, uint32_t *vs);

#endif //__HBN_IDU_CFG_INTERFACE_H__