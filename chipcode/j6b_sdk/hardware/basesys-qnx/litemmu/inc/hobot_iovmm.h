/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifndef HOBOT_IOVMM_H
#define HOBOT_IOVMM_H

#include <linux/dma-direction.h>
#include <linux/iommu.h>

#if 0
int32_t hobot_iovmm_activate(struct device *dev);
void hobot_iovmm_deactivate(struct device *dev);
#endif
struct iommu_domain *hobot_iovmm_get_domain_from_dev(struct device *dev);
dma_addr_t hobot_iovmm_map_sg(struct device *dev, struct scatterlist *sg,
			size_t size, enum dma_data_direction direction, int32_t prot);
int32_t hobot_iovmm_unmap_sg(struct device *dev, dma_addr_t iova, size_t size);
dma_addr_t hobot_iovmm_map_page(struct device *dev,
		phys_addr_t pyhs_addr, size_t size, enum dma_data_direction direction,
		int32_t iommu_prot);
int32_t hobot_iovmm_unmap_page(struct device *dev, dma_addr_t iova, size_t size);
int32_t hobot_iovmm_reset_mapping(struct device *dev);
int32_t hobot_iovmm_save_mapping(struct device *dev);
int32_t hobot_iovmm_restore_mapping(struct device *dev);
int32_t hobot_iovmm_pm_suspend_sync(struct device *dev);
int32_t hobot_iovmm_create_debugfs(void);
#endif /*HOBOT_IOVMM_H*/