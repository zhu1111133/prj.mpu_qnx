// SPDX-License-Identifier: GPL-2.0+
/*
 * Hobot memory map header
 *
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
 */

#ifndef HOBOT_MMAP_H
#define HOBOT_MMAP_H

#include <linux/types.h>
#include <asm/armv8/mmu.h>
#include <mach/hb_regmap.h>

#define HOBOT_MAX_MMAP_REGIONS 16

#define DDR_BANK_P (((struct sci_boot_flags *)(ulong)(BOOTFLAG_BASE))->ddr_bank)

extern struct mm_region hb_secure_region[];
extern uint32_t hb_secure_region_num;
extern struct mm_region hb_extern_region[];
extern uint32_t hb_extern_region_num;

void build_mem_map(void);

#endif /* HOBOT_MMAP_H */
