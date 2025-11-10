/**
 * @file bpu_iova.h
 *
 * @NO{S04E02C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __BPU_IOVA_H__
#define __BPU_IOVA_H__

#include "osal.h"
#include "utils/mempool.h"

#define BPU_MAX_IOVA_MAPS   (0x4U)

struct bpu;
struct bpu_core;

struct bpu_iova {
	osal_list_head_t list;
	uint64_t phy_addr;
	size_t map_size;
	uint64_t map_addr;
	int32_t ref_cnt;
};

struct bpu_iova_map {
	osal_list_head_t list;
	struct bpu_iova *_iova;
	size_t size;
};

struct bpu_iova_domain {
	uint64_t start;
	size_t size;
	osal_mutex_t lock;
	mem_pool_t *mp;
	osal_list_head_t iova_list;
	osal_list_head_t iova_maps[BPU_MAX_IOVA_MAPS];
};

int32_t bpu_iova_domain_create(struct bpu *bpu_dev, uint64_t iova_start, size_t size);
void bpu_iova_domain_destory(struct bpu *bpu_dev);
int32_t bpu_shared_iova_map_phys(struct bpu_core *core, uint64_t raw_addr,
		size_t size, uint64_t *map_addr, int32_t prot);
void bpu_shared_iova_unmap_phys(struct bpu_core *core, uint64_t iova, size_t size);

#endif
