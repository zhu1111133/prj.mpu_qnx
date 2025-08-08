/*
 * Copyright (c) 2019-2020, Horizon AI Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _HB_HBM_FIREWALL__
#define _HB_HBM_FIREWALL__

#include <stdint.h>
#include <string.h>

typedef enum mem_map_type {
	MEM_MAP_TYPE_SEC_DEVICE,
	MEM_MAP_TYPE_SEC_DRAM,
	MEM_MAP_TYPE_NS_DRAM,
} mem_map_type_t;

uint32_t set_normal_firewall(uint64_t region_addr, uint64_t region_end);
void set_bpu_protect(uint64_t inst_size);
void bpu_model_protect_enable(void);
void bpu_model_protect_lock(void);
void set_bpu_model_start_addr(uint64_t addr);
void set_bpu_model_end_addr(uint64_t addr);
void set_ddr_rw_default_addr(uint64_t addr);
void bpu_model_protect_disable(void);

#endif /*_HB_HBM_FIREWALL__*/