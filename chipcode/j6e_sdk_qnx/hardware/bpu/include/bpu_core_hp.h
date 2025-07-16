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

struct bpu_core_hp {
    struct device *dev;
	void *iommu;
    void *base;
    osal_spinlock_t spin_lock;
	uint8_t index;
    uint32_t core_num;
    uint32_t use_count;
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
int32_t bpu_core_bind_hp(const struct device_node *np, struct bpu_core *core);
int32_t bpu_core_hp_init(void);
void bpu_core_hp_exit(void);
#elif __QNX__
struct bpu_core_hp *bpu_core_hp_init(void);
int32_t bpu_core_bind_hp(struct bpu_core_hp *core_hp, struct bpu_core *core);
#endif


int32_t bpu_core_hp_config_smmu_sid(struct bpu_core *core);
int32_t bpu_core_hp_enable(struct bpu_core *core);
int32_t bpu_core_hp_disable(struct bpu_core *core);

#endif
