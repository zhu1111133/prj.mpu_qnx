/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef HOBOT_SMMU_MEM_H
#define HOBOT_SMMU_MEM_H

int32_t hobot_smmu_mem_mgr_init(int32_t flags);
void hobot_smmu_mem_mgr_deinit(int32_t flags);
void* hobot_smmu_mem_alloc(size_t size, dma_addr_t *phys_addr, int32_t flags);
void hobot_smmu_mem_free(void *vaddr, size_t size, int32_t flags);
dma_addr_t hobot_smmu_va_to_pa(void *va, int32_t flags);
void* hobot_smmu_pa_to_va(dma_addr_t pa, int32_t flags);

#endif /* HOBOT_SMMU_MEM_H */