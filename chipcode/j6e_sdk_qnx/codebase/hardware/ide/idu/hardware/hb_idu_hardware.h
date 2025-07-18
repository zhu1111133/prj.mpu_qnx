/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_HARDWARE_H
#define HB_IDU_HARDWARE_H

#include "hb_idu_common.h"

void idu_set_ioreg_addr(uint32_t idu_index, volatile void *p_base);

int32_t idu_hw_get_revison(uint32_t idu_index, uint32_t *rev_num);
int32_t idu_hw_config_bchs(uint32_t idu_index, struct idu_bchs_cfg *bchs);
int32_t idu_hw_config_dither(uint32_t idu_index, struct idu_dither_cfg *dither);
int32_t idu_hw_config_gamma(uint32_t idu_index, struct idu_gamma_cfg *gamma);
int32_t idu_hw_config_keycolor(uint32_t idu_index, uint32_t channel_id, struct idu_keycolor_cfg *keycolor);
int32_t idu_hw_config_alpha_blend(uint32_t idu_index, uint32_t channel_id, struct idu_alpha_blending_cfg *cfg);
int32_t idu_hw_config_position(uint32_t idu_index, uint32_t channel_id, struct idu_position_cfg *pos);
#ifdef CONFIG_HOBOT_CHIP_J6X
int32_t idu_hw_config_scaling(uint32_t idu_index, enum idu_input_channel channel_id, struct idu_scaling_cfg *scaling);
int32_t idu_hw_config_scaling_ex(uint32_t idu_index, uint32_t channel_id, struct idu_scaling_ex_cfg *scaling);
#elif CONFIG_HOBOT_CHIP_J5
int32_t idu_hw_config_scaling(uint32_t idu_index, struct idu_scaling_cfg *scaling);
int32_t idu_hw_config_scaling_ex(uint32_t idu_index, struct idu_scaling_ex_cfg *scaling);
#endif
int32_t idu_hw_config_roi(uint32_t idu_index, uint32_t channel_id, struct idu_roi_cfg *roi);
int32_t idu_hw_config_base(uint32_t idu_index, uint32_t channel_id, struct idu_channel_base_cfg *base);
int32_t idu_hw_reset_rd_config(uint32_t idu_index, uint32_t channel_id);
int32_t idu_hw_config_rd_address(uint32_t idu_index, enum idu_input_channel channel_id, uint32_t *address);
int32_t idu_hw_config_wr_address(uint32_t idu_index, uint32_t *address);
int32_t idu_hw_config_capture(uint32_t idu_index, struct idu_capture_base_cfg *capture);
int32_t idu_hw_config_background(uint32_t idu_index, struct idu_bg_cfg *bg);
int32_t idu_hw_config_output(uint32_t idu_index, struct idu_output_cfg *output);
int32_t idu_hw_update(uint32_t idu_index);
int32_t idu_hw_enable_refresh(uint32_t idu_index, uint32_t enable);
int32_t idu_hw_config_burst(uint32_t idu_index, uint32_t wr_len, uint32_t rd_len);
int32_t idu_hw_config_rd_maxosnum(uint32_t idu_index, enum idu_input_channel channel_id, uint32_t *maxosnum);
int32_t idu_hw_config_wr_maxosnum(uint32_t idu_index, uint32_t *maxosnum);
int32_t idu_hw_get_irq_status(uint32_t idu_index, uint32_t *irq_status);
int32_t idu_hw_clear_irq_status(uint32_t idu_index, uint32_t irq_status);
int32_t idu_hw_enable_irq(uint32_t idu_index, bool enable, uint32_t mask);
int32_t idu_hw_wr_rst(uint32_t idu_index);
int32_t idu_hw_rd_rst(uint32_t idu_index);
int32_t idu_hw_query_status0(uint32_t idu_index, uint32_t *status);
int32_t idu_hw_query_status1(uint32_t idu_index, uint32_t *status);
int32_t idu_hw_config_channel_enable(uint32_t idu_index, uint32_t channel_id, uint32_t enable);
int32_t idu_reset_addr_config(uint32_t idu_index);
int32_t idu_hw_get_writeback_crc(uint32_t idu_index, uint32_t *crc);
int32_t idu_hw_config_mirror_enable(uint32_t idu_index, uint32_t channel_id, uint32_t enable);
int32_t idu_hw_config_flip_enable(uint32_t idu_index, uint32_t channel_id, uint32_t enable);
#ifdef CONFIG_HOBOT_CHIP_J5
int32_t idu_hw_config_output_sel(uint32_t idu_index, uint32_t enable);
#endif
int32_t idu_dump_reg(uint32_t idu_index);
#endif//IDU_HARDWARE_H
