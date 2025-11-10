/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDE_WRAPPER_DRV_H
#define HB_IDE_WRAPPER_DRV_H

#ifdef __linux__
#include <linux/device.h>
#include <linux/platform_device.h>
#endif

#include "hardware/hb_ide_wrapper_hardware.h"

struct ide_wrapper_dev {
	struct platform_device *pdev;
	struct device *dev;
	void __iomem *iomem;
	struct reset_control *dpi0_rst;
	struct reset_control *dpi1_rst;
	struct reset_control *idi0_rst;
	struct reset_control *idi1_rst;
	struct clk *tx0_apb;
	struct clk *tx1_apb;
	osal_spinlock_t slock;
	osal_raw_spinlock_t reset_lock;
};

int32_t hb_ide_wrapper_idi_frame_id_set(uint32_t id, uint32_t vc, uint32_t set);
int32_t hb_ide_wrapper_idi_frame_id_en(uint32_t id, uint32_t vc, uint32_t en);
int32_t hb_ide_wrapper_idi_frame_id_init(uint32_t id, uint32_t vc, uint16_t init_cnt);
int32_t hb_ide_wrapper_idi_vc_mask(uint32_t id, uint32_t vc, bool mask);
int32_t hb_ide_wrapper_dpi_colormode_set(uint32_t id, bool colorm);
int32_t hb_ide_wrapper_dpi_shutdown(uint32_t id, bool shutdn);
int32_t hb_ide_wrapper_dpi_update_cfg(uint32_t id, bool update);
int32_t hb_ide_wrapper_dsi_tear_request(uint32_t id, bool active);
int32_t hb_ide_wrapper_dsi_edpite_get(uint32_t id, uint32_t *te_indication);
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
int32_t hb_ide_wrapper_path_cfg(uint32_t id, enum ide_tx_intf_e intf, int8_t data_type, uint32_t src_yuv);
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
int32_t hb_ide_wrapper_idi_path_cfg(uint32_t id, uint32_t width, uint32_t height, uint8_t vc_idx);
#endif
int32_t ide_wrapper_reset_init(struct ide_wrapper_dev *ide);
void hb_ide_wrapper_path_default_set(void);
int32_t hb_ide_wrppaer_reset_dpi(uint32_t id);
int32_t hb_ide_wrppaer_reset_idi(uint32_t id);
void hb_ide_wrapper_reset_lock(void);
void hb_ide_wrapper_reset_unlock(void);

extern struct ide_wrapper_dev *ide_wrapper;

#endif