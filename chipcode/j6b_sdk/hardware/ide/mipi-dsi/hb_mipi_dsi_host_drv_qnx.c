/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include "stdint.h"
#ifdef DEBUG_ONLY
uint32_t mipi_dsi_host_nocheck = 1;
#else
uint32_t mipi_dsi_host_nocheck = 0;
#endif
static uint32_t mipi_dsi_host_debug = 1;
static uint32_t mipi_dsi_host_hsi_debug = 1;
uint32_t mipi_dsi_host_notimeout = 0;
uint32_t mipi_dsi_host_vpgmode = 0;
uint32_t mipi_dsi_host_vid_send_cmd = 0; // 1: send cmds in video mode, 0: send cmds in command mode
uint32_t mipi_dsi_host_vid_lpcmd_en = 0;
uint32_t mipi_dsi_host_vid_chunks_num = 0;
uint32_t mipi_dsi_host_vid_null_size = 0;
