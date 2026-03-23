/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HOBOT_IOVMM_H
#define HOBOT_IOVMM_H

#include "arm-smmu-v3.h"
/**
 * @struct hobot_vm_region
 * @brief Define the descriptor of hobot mapping region
 * @NO{S17E08C01I}
 */
struct hobot_vm_region {
	struct list_head list;	/**< the mapping region list.*/
	dma_addr_t start;		/**< the io virtual address.*/
	phys_addr_t phys;		/**< the physical address.*/
	size_t size;			/**< the mapping size.*/
	size_t dummy_size;		/**< the dummy size.*/
};

/**
 * @struct hobot_iovmm
 * @brief Define the descriptor of hobot iovmm
 * @NO{S17E08C01I}
 */
struct hobot_iovmm {
	struct iommu_domain *domain;	/**< iommu domain.*/
	struct device *dev;				/**< the master device structure.*/
	const char *domain_name;		/**< the domain name.*/
	struct list_head vm_list;		/**< the vm mapping region list.*/
	osal_spinlock_t vmlist_lock;			/**< the vm mapping region list spinlock.*/
	uint32_t num_map;				/**< mapping number.*/
	uint32_t num_unmap;				/**< unmapping number.*/
	struct dentry * vmm_dbg_fs;		/**< the debug fs entry.*/
#ifdef __QNX__
	struct arm_smmu_master *master;
#endif
};


dma_addr_t add_iovm_region(struct hobot_iovmm *vmm, dma_addr_t start, phys_addr_t phys, size_t size);
void remove_iovm_region(const struct hobot_iovmm *vmm, dma_addr_t in_iova, size_t size);
struct hobot_vm_region *find_iovm_region(const struct hobot_iovmm *vmm, dma_addr_t in_iova, size_t size);
int32_t hobot_iommu_debug_show(struct seq_file *s, void *unused);

int32_t hobot_iommu_create_vmm(struct arm_smmu_master *master, struct iommu_domain *domain);
int32_t hobot_iommu_destroy_vmm(struct arm_smmu_master *master);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
struct iommu_domain *hobot_iovmm_get_domain_from_dev(struct device *dev);
int32_t hobot_iovmm_create_debugfs(void);

#endif /*HOBOT_IOVMM_H*/
