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

#include "vio_config.h"

struct regmap;
#define CAM_SYS_REG	0u
#define CPE0_TOP_REG 1u
#define CPE1_TOP_REG 2u
#define CPEL_TOP_REG 3u
#define HW_REG_NUM 4u

void cpe_set_mission_mask(struct regmap *map, u32 cfg);
u32 cpe_get_mission_mask(struct regmap *map);
void cpe_set_mission_set(struct regmap *map, u32 cfg);
u32 cpe_get_mission_status(struct regmap *map, u8 clear);
void cpe_set_rx_diag_mask(struct regmap *map, u32 mask);
u32 cpe_get_rx_diag_mask(struct regmap *map);
void cpe_set_passwd(struct regmap *map, u32 cfg);
void cpel_set_mission_mask(struct regmap *map, u32 cfg);
u32 cpel_get_mission_mask(struct regmap *map);
void cpel_set_mission_set(struct regmap *map, u32 cfg);
u32 cpel_get_mission_status(struct regmap *map, u8 clear);
void cpel_set_rx_diag_mask(struct regmap *map, u32 mask);
u32 cpel_get_rx_diag_mask(struct regmap *map);
void cpel_set_passwd(struct regmap *map, u32 cfg);
void tx0_set_fun_sel(struct regmap *map, u32 cfg);
void tx1_set_fun_sel(struct regmap *map, u32 cfg);
void cpe_set_wt_ctrl(struct regmap *map, u32 cfg);
void cpe_set_wt_thres(struct regmap *map, u32 cfg);
void cpe_set_wt_rst(struct regmap *map, u32 cfg);
void cam_subsys_hw_dump(struct regmap *map);
void cpe_top_hw_dump(struct regmap *map);
void cpe_lite_hw_dump(struct regmap *map);
#endif //__HOBOT_IPE_HW_API__
