/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

#ifndef HOBOT_IPE_HW_API
#define HOBOT_IPE_HW_API

#if defined(__linux)
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#elif defined(__QNX__)
#include "regmap.h"
#endif
#include "vio_config.h"

void cpe_set_mission_mask(struct regmap *map, u32 cfg);
void cpe_set_mission_set(struct regmap *map, u32 cfg);
u32 cpe_get_mission_status(struct regmap *map, u8 clear);
void cpe_set_rx_diag_mask(struct regmap *map, u32 mask);
void cpe_set_passwd(struct regmap *map, u32 cfg);
void cpel_set_mission1_mask(struct regmap *map, u32 cfg);
void cpel_set_mission1_set(struct regmap *map, u32 cfg);
u32 cpel_get_mission1_status(struct regmap *map, u8 clear);
void cpel_set_rx0_diag_mask(struct regmap *map, u32 mask);

void cpel_set_mission2_mask(struct regmap *map, u32 cfg);
void cpel_set_mission2_set(struct regmap *map, u32 cfg);
u32 cpel_get_mission2_status(struct regmap *map, u8 clear);
void cpel_set_rx1_diag_mask(struct regmap *map, u32 mask);
void cpel_set_passwd(struct regmap *map, u32 cfg);
void tx0_set_fun_sel(struct regmap *map, u32 cfg);
void tx1_set_fun_sel(struct regmap *map, u32 cfg);
void cpe_set_wt_ctrl(struct regmap *map, u32 cfg);
void cpe_set_wt_thres(struct regmap *map, u32 cfg);
void cpe_set_wt_rst(struct regmap *map, u32 cfg);
void cam_cmm_set_passwd(struct regmap *map, u32 cfg);
void cam_cmm_set_mission2_mask(struct regmap *map, u32 cfg);
u32 cam_cmm_get_mission2_mask(struct regmap *map);
void cam_cmm_set_mission2_set(struct regmap *map, u32 cfg);
u32 cam_cmm_get_mission2_status(struct regmap *map, u8 clear);
#ifdef __QNX__
u32 cpe_get_mission_mask(struct regmap *map);
u32 cpel_get_mission1_mask(struct regmap *map);
u32 cpe_get_rx_diag_mask(struct regmap *map);
u32 cpel_get_rx0_diag_mask(struct regmap *map);
#endif
#endif //__HOBOT_IPE_HW_API__
