/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HOBOT_SMMU_V3_H
#define HOBOT_SMMU_V3_H

#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>
#include <linux/pm_runtime.h>

#include "kernel_smmu/arm-smmu-v3.h"
#include "kernel_smmu/dma-iommu.h"
#include "hobot_iovmm.h"


int32_t hobot_iommu_create_vmm(struct device *dev, struct iommu_domain *domain);
int32_t hobot_iommu_destroy_vmm(struct device *dev);
void hobot_smmu_get_resv_regions(struct device *dev, struct list_head *head);
int32_t arm_smmu_parse_device_cfg(const struct device *dev, const struct arm_smmu_master *master,
			unsigned char __iomem *membase, uint32_t reg_base, const char *iommu_cfg);
int32_t arm_smmu_sid_select_cfg(const struct device *dev, unsigned char __iomem *membase);
int32_t hobot_smmu_indirect_reserved_mapping(struct device *dev);

int32_t hobot_iommu_save_mapping(const struct iommu_domain *domain);
int32_t hobot_iommu_restore_mapping(const struct iommu_domain *domain);
int32_t hobot_iommu_runtime_suspend(struct device *dev);
int32_t hobot_iommu_runtime_resume(struct device *dev);
int32_t hobot_iommu_suspend(struct device *dev);
int32_t hobot_iommu_resume(struct device *dev);

int32_t hobot_smmu_set_sid(struct device *dev, struct arm_smmu_master *master);
int32_t hobot_smmu_set_ssid(struct device *dev, struct arm_smmu_master *master);
int32_t hobot_smmu_pm_clk_init(struct platform_device *pdev, struct arm_smmu_device *smmu, bool rpm_enable);
int32_t hobot_smmu_pm_clk_deinit(struct arm_smmu_device *smmu, bool rpm_enable);

int32_t hobot_iommu_debug_show(struct seq_file *s, void *unused);
int32_t hobot_smmu_devname_print_by_sid(struct arm_smmu_device *smmu, uint32_t dev_sid);
int32_t hobot_smmu_bypass_sid_get(struct arm_smmu_device *smmu);
int32_t hobot_smmu_dma_mask_set(struct device *dev);

#endif