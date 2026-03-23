/**
 * @file bpu_core_hp.h
 * 
 * @NO{S04E02C02U}
 * 
 * @ASIL{B}
 * 
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_CORE_HP_H__
#define __BPU_CORE_HP_H__
#include "bpu_core.h"

#define L2_DMA_SYS_NUM				(0x4U)
#define BPU_L2DMA_CHANNEL_NUM		(0x2U)

struct bpu_core_hp {
	struct device *dev;
#ifdef __QNX__
	void *iommu;
#endif
	void *base;
	osal_spinlock_t spin_lock;
	uint8_t index;
	uint32_t core_num;
	uint32_t use_count;
	uint32_t arch_magic;
	uint32_t bc_id;
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	struct iommu_domain *l2dma_iommu_domain[L2_DMA_SYS_NUM][BPU_L2DMA_CHANNEL_NUM];
#endif
};

static inline void bpu_core_hp_writel(struct bpu_core_hp *core_hp, uint32_t val, uint32_t offset)
{
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS] ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	void *reg = (void *)(core_hp->base + offset);

	writel(val, reg);
}

static inline uint32_t bpu_core_hp_readl(struct bpu_core_hp *core_hp, uint32_t offset)
{
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS] ## violation reason SYSSW_V_18.4_01
	return readl(core_hp->base + offset);
}
#ifdef __linux__
int32_t bpu_core_hp_init(void);
void bpu_core_hp_exit(void);
int32_t bpu_core_bind_hp(const struct device_node *np, struct bpu_core *core);

#else
struct bpu_core_hp *bpu_core_hp_init(void);
int32_t bpu_core_bind_hp(struct bpu_core_hp *core_hp, struct bpu_core *core);
#endif
int32_t bpu_core_hp_config_smmu_sid(struct bpu_core *core);
int32_t bpu_core_hp_enable(struct bpu_core *core);
int32_t bpu_core_hp_disable(struct bpu_core *core);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
int32_t bpu_core_hp_iommu_map_fd(struct bpu_core *core,
	struct ion_dma_buf_data *dma, int32_t fd, int32_t iommu_prot);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
void bpu_core_hp_iommu_unmap_fd(struct bpu_core *core, struct ion_dma_buf_data *dma);
uint64_t bpu_core_fw_heartbeat_timestamp(struct bpu_core *core);
#endif
