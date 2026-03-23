/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_GEM_H
#define HB_IDU_GEM_H

#include <linux/dma-buf.h>
#include <drm/drm_gem.h>
#include "hb_ide_drv.h"
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 5, 0)
#include <drm/drm_prime.h>
#endif

/*
 *
 * @base: drm gem object.
 * @size: size requested from user
 * @cookie: cookie returned by dma_alloc_attrs
 *  - not kernel virtual address with DMA_ATTR_NO_KERNEL_MAPPING
 * @dma_addr: bus address(accessed by dma) to allocated memory region.
 *  - this address could be physical address without IOMMU and
 *  device address with IOMMU.
 * @dma_attrs: attribute for DMA API
 * @get_pages: flag for manually applying for non-contiguous memory.
 * @pages: Array of backing pages.
 * @sgt: Imported sg_table.
 *
 */
struct hb_gem_object {
	struct drm_gem_object base;
	size_t size;
	void *cookie;
	dma_addr_t dma_addr;
	u64 iova;
	unsigned long dma_attrs;
	bool get_pages;
	struct page **pages;
	struct sg_table *sgt;
};

static inline struct hb_gem_object *to_hb_gem_object(struct drm_gem_object *obj)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(obj, struct hb_gem_object, base);
}

int32_t hb_gem_prime_mmap(struct drm_gem_object *obj, struct vm_area_struct *vma);
int32_t hb_gem_dumb_create(struct drm_file *file_priv, struct drm_device *drm,
				struct drm_mode_create_dumb *args);
int32_t hb_gem_mmap(struct file *filp, struct vm_area_struct *vma);
struct drm_gem_object *hb_gem_prime_import(struct drm_device *dev,
					struct dma_buf *dma_buf);
struct drm_gem_object *
hb_gem_prime_import_sg_table(struct drm_device *dev,
				struct dma_buf_attachment *attach,
				struct sg_table *sgt);

#endif /* HB_IDU_GEM_H */
