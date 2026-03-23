/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HB_MIPI_CSI_DEVICE_DEBUG_H
#define HB_MIPI_CSI_DEVICE_DEBUG_H
#ifdef __linux__
#include <linux/types.h>
#endif
#include "hb_mipi_csi_device.h"
extern struct mipi_csi_dev_debug_pri_t *g_csi_debug[MAX_MIPI_TX];

struct dentry *mipi_csi_dev_create_debugfs(struct mipi_csi_dev_debug_pri_t *debug, uint8_t id);
void mipi_csi_dev_save_curr_irq(uint8_t id, enum mipi_csi_dev_irq_type_e type, uint32_t irq);
#endif //HB_MIPI_CSI_DEVICE_DEBUG_H
