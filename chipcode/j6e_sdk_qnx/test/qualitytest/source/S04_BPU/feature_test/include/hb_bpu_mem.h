/**
 * @file hb_bpu_mem.h
 * 
 * @NO{S04E01C02I}
 * 
 * @ASIL{B}
 * 
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef HB_BPU_MEM_H
#define HB_BPU_MEM_H

#ifdef __cplusplus
extern "C" {
#endif
#include <stdint.h>

#define bpu_addr_t uint64_t
#define BPU_NON_CACHEABLE (0)
#define BPU_CACHEABLE (1)
#define BPU_CONHERENCE (2)
#define BPU_CORE0 (0x10000)
#define BPU_CORE1 (0x20000)
#define BPU_CORE2 (0x40000)
#define ARM_TO_CNN (0)
#define CNN_TO_ARM (1)
#define CPU_TO_BPU (0)
#define BPU_TO_CPU (1)
#define BPU_MEM_INVALIDATE (1)
#define BPU_MEM_CLEAN (2)

bpu_addr_t hb_bpu_mem_register(void *phy_addr, uint32_t size);
void hb_bpu_mem_unregister(bpu_addr_t addr);

bpu_addr_t hb_bpu_mem_alloc(uint32_t size, uint32_t flag);
bpu_addr_t hb_bpu_cpumem_alloc(uint32_t size, uint32_t flag);
bpu_addr_t hb_bpu_mem_alloc_with_label(uint32_t size,
		uint32_t flag, const char* label);
bpu_addr_t hb_bpu_cpumem_alloc_with_label(uint32_t size,
		uint32_t flag, const char* label);

void hb_bpu_mem_free(bpu_addr_t addr);
void hb_bpu_cpumem_free(bpu_addr_t addr);

int32_t hb_bpu_memcpy(bpu_addr_t dst_addr, bpu_addr_t src_addr,
		uint32_t size, uint32_t direction);

void hb_bpu_mem_cache_flush(bpu_addr_t addr, uint32_t size,
		uint32_t flag);
int32_t hb_bpu_mem_is_cacheable(bpu_addr_t addr);
uint64_t hb_bpu_mem_phyaddr(bpu_addr_t addr);

#ifdef __cplusplus
}
#endif

#endif
