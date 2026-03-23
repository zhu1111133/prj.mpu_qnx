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

#ifndef HOBOT_CAMSYS_OPS_H
#define HOBOT_CAMSYS_OPS_H

#define DEFAULT_WT_CTRL 0xE40Fu
#define DEFAULT_WT_THRES 0x78787878u
#define INVALID_ALIAS_ID 0xffu
#define CAM_CMM_PASSWD 0x95F2D303u

void camsys_set_fusa_passwd(u32 hw_id, u32 cfg);
void camsys_set_ipi_mission_mask(u32 hw_id, u32 cfg);
void camsys_set_ipi_mission_set(u32 hw_id, u32 cfg);
u32 camsys_get_ipi_mission_status(u32 hw_id, u8 clear);
void camsys_set_rx_diag_mask(u32 hw_id, u32 mask);
void camsys_set_tx_fun(u32 tx_index, u32 cfg);
void camsys_set_wt_ctrl(u32 hw_id, u32 cfg);
void camsys_set_wt_thres(u32 hw_id, u32 cfg);
void camsys_set_wt_reset(u32 hw_id, u32 cfg);
u32 camsys_get_alias_id(u32 hw_id);
u32 camsys_get_hw_id(u32 alias_id);
void camsys_set_cmm_txpll_mission2_mask(u32 tx_index, uint32_t enable);
void camsys_set_cmm_txpll_mission2_set(u32 tx_index);
u32 camsys_get_cmm_txpll_mission2_stats(u8 clear);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
void camsys_mutex_lock(void);
void camsys_mutex_unlock(void);
#endif

#ifdef __QNX__
u32 camsys_get_ipi_mission_mask(u32 hw_id);
u32 camsys_get_rx_diag_mask(u32 hw_id);
#endif
#endif
