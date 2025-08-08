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


int32_t hb_ide_wrapper_idi_frame_id_set(uint32_t id, uint32_t vc, uint32_t set);
int32_t hb_ide_wrapper_idi_frame_id_en(uint32_t id, uint32_t vc, uint32_t en);
int32_t hb_ide_wrapper_idi_frame_id_init(uint32_t id, uint32_t vc, uint16_t init_cnt);
int32_t hb_ide_wrapper_idi_vc_mask(uint32_t id, uint32_t vc, bool mask);
int32_t hb_ide_wrapper_dpi_colormode_set(uint32_t id, bool colorm);
int32_t hb_ide_wrapper_dpi_shutdown(uint32_t id, bool shutdn);
int32_t hb_ide_wrapper_dpi_update_cfg(uint32_t id, bool update);
int32_t hb_ide_wrapper_dsi_tear_request(uint32_t id, bool active);
int32_t hb_ide_wrapper_dsi_edpite_get(uint32_t id, uint32_t *te_indication);
int32_t hb_ide_wrapper_path_cfg(uint32_t id, enum ide_tx_intf_e intf, int8_t data_type);
#ifdef __linux__
int32_t hb_ide_wrppaer_reset_dpi(uint32_t id);
int32_t hb_ide_wrppaer_reset_idi(uint32_t id);
void hb_ide_wrapper_reset_lock(void);
void hb_ide_wrapper_reset_unlock(void);
#endif
#ifdef __QNX__
int32_t ide_wrapper_probe_os(struct platform_device *pdev);
void hb_ide_wrapper_reset_lock(void);
void hb_ide_wrapper_reset_unlock(void);
int32_t ide_wrapper_remove(struct platform_device *pdev);
#endif
#endif