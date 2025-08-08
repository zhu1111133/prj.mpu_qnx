/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDE_DRV_H
#define HB_IDE_DRV_H

#ifdef __linux__
#include <linux/idr.h>
#include <linux/types.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/version.h>

#include <drm/drm_device.h>
#include <drm/drm_gem.h>
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 5, 0)
#include <drm/drm.h>
#endif
#endif

#include "hb_idu_plane.h"

#define PIPELINE_NUM 2

struct component_match {
	size_t alloc;
	size_t num;
	struct component_match_array *compare;
};

/*
 *
 * @dma_dev: device for DMA API.
 *  - use drm device (only contiguous buffer support)
 * @pitch_alignment: buffer pitch alignment required by sub-devices.
 *
 */
struct hb_drm_private {
	struct device *dma_dev;
	struct idr object_idr;
	uint32_t chipset;
	uint32_t pitch_alignment;
	uint32_t addr_alignment;
	struct device *idu_dev[PIPELINE_NUM];
	struct device *csi_tx_dev[PIPELINE_NUM];
	struct device *dsi_host_dev[PIPELINE_NUM];
};

int32_t hb_drm_update_alignment(struct drm_device *drm_dev,
			     uint32_t pitch_align, uint32_t addr_align);

static inline struct device *to_dma_dev(struct drm_device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct hb_drm_private *priv = dev->dev_private;

	return priv->dma_dev;
}

#endif // HB_IDE_DRV_H
