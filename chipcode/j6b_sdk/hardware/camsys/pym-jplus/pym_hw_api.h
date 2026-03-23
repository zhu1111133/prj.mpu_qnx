/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_PYM_JPLUS_HW_API
#define HOBOT_PYM_JPLUS_HW_API

#ifdef HOBOT_MCU_CAMSYS
#include "camsys_common.h"
#endif
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define SHADOW_MAX_NUM		6u
#define SHADOW_MAX_NUM_HW1	6u
#define SHADOW_MAX_NUM_HW4	5u
#else
#define SHADOW_MAX_NUM		8u
#endif

#define LITE_PYM_SHADOW_NUM 1u

struct roi_rect {
    u32 roi_x;
    u32 roi_y;
    u32 roi_width;
    u32 roi_height;
};

void pym_set_linebuf_watermark(void __iomem *base_addr, u8 water_mark);
void pym_set_online_src(void __iomem *base_reg, u8 cfg);
void pym_set_online_en(void __iomem *base_addr, u32 en);
void pym_set_data_fmt(void __iomem *base_addr, u8 fmt);
void pym_select_input_path(void __iomem *base_addr, u8 mode);
void pym_set_dma_reset(void __iomem *base_addr);
void pym_set_force_drop(void __iomem *base_addr);
void pym_get_intr_status(void __iomem *base_addr, u32 * status);
void pym_set_intr_mask(void __iomem *base_addr, u32 intr_mask);
void pym_get_pre_intr_status(void __iomem *base_reg, u32 *status);
void pym_set_pre_intr_mask(void __iomem *base_reg, u32 intr_mask);
void pym_set_rdma_start(void __iomem *base_addr);
void pym_set_common_rdy(void __iomem *base_addr, u8 enable);
void pym_set_shd_rdy(void __iomem *base_addr, u8 shadow_index, u8 enable);
void pym_set_clk_gate(void __iomem *base_addr, u32 enable);
void pym_set_shd_select(void __iomem *base_addr, u8 cfg);
void pym_set_timeout_grp(void __iomem *base_addr, u32 timeout);
void pym_set_roi_err_clr(void __iomem *base_addr);
void pym_set_burst_len(void __iomem *base_reg, u8 burst_len);

void pym_shd_set_disp_param(void __iomem *base_addr, u8 shadow_index,
		u32 cfg);
void pym_shd_set_src_resolution(void __iomem *base_addr, u8 shadow_index,
		u32 src_in_width, u32 src_in_height);
void pym_shd_set_hblank(void __iomem *base_addr, u8 shadow_index,
		u32 suffix_hb_val, u32 prefix_hb_val);
void pym_shd_set_vblank(void __iomem *base_addr, u8 shadow_index,
		u32 suffix_vb_val, u32 prefix_vb_val);
void pym_shd_src_input_stride(void __iomem *base_addr, u8 shadow_index,
		u32 y_stride, u32 uv_stride);
void pym_shd_ds_enable_uv_bypass(void __iomem *base_addr, u8 shadow_index,
		u8 cfg);
void pym_shd_ds_enable_layer(void __iomem *base_addr, u8 shadow_index,
		u8 enable);
void pym_shd_ds_basic_select(void __iomem *base_addr, u8 shadow_index,
		u32 port_num, u8 layer_index, u8 basic_sel);
void pym_shd_ds_config_roi(void __iomem *base_addr, u8 shadow_index,
		u32 port_num, const struct roi_rect *rect);
void pym_shd_ds_config_stride(void __iomem *base_addr, u8 shadow_index,
		u32 port_num, u32 y_stride, u32 uv_stride);
void pym_shd_ds_set_step(void __iomem *base_addr, u8 shadow_index,
		u32 port_num, u32 step_w, u32 step_h);
void pym_shd_ds_set_phase(void __iomem *base_addr, u8 shadow_index,
		u32 port_num, u32 phase_w, u32 phase_h);
void pym_shd_set_watermark(void __iomem *base_addr, u8 shadow_index,
		u32 index, u32 value);
u32 pym_get_status(const void __iomem *base_addr, u8 index);
void pym_hw_dump(const void __iomem *base_reg);

void pym_shd_set_rdma_addr(void __iomem *base_reg, u8 shadow_index,
		u32 y_addr, u32 uv_addr);
void pym_shd_set_ds_wdma_addr(void __iomem *base_reg, u8 shadow_index,
		u32 port_num, u32 y_addr, u32 uv_addr);

void pym_set_crc_y_value(void __iomem *base_reg, u32 value);
void pym_set_crc_uv_value(void __iomem *base_reg, u32 value);
void pym_set_shd_mode(void __iomem *base_reg, u8 cfg);
u32 pym_get_shd_tag(void __iomem *base_reg);
void pym_shd_set_bl_max_en(void __iomem *base_reg, u8 shadow_index, u8 en);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
void pym_shd_set_indata_type(void __iomem *base_reg, u8 shadow_index, u32 type);
void pym_shd_set_outdata_type(void __iomem *base_reg, u8 shadow_index, u32 type);
#endif
#ifdef CONFIG_HOBOT_PYM_QEMU
u32 pym_get_qemu_frame_id(void __iomem *base_reg);
u32 pym_get_qemu_timestamp_h(void __iomem *base_reg);
u32 pym_get_qemu_timestamp_l(void __iomem *base_reg);
#endif
#endif/*HOBOT_PYM_JPLUS_HW_API*/
