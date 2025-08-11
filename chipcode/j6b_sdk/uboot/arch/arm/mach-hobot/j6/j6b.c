// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <asm/armv8/mmu.h>
#include <linux/sizes.h>
#include <asm/sections.h>
#include <fdt_support.h>
#include <init.h>
#include <cpu_func.h>

DECLARE_GLOBAL_DATA_PTR;

typedef enum mmap_region_type {
	MMAP_DEVICE_MMIO,
	MMAP_LOW_DDR_0,
	MMAP_LOW_DDR_1,
	MMAP_LOW_DDR_2,
	MMAP_LOW_DDR_3,
	MMAP_LOW_DDR_4,
	MMAP_LOW_DDR_5,
	MMAP_END,
} mmap_region_t;

#define MMAP_DEVICE_BASE	0x10000000UL
#define MMAP_DEVICE_SIZE	0x40000000UL

/* SOC ASID 0x61100000UL is align to ASIB 0xC2200000UL, asid_addr *2 = asib_addr */
/* FPGA ASID 0x61100000UL is align to ASIB 0xA1100000UL, asid_addr + 0x40000000 = asib_addr */
#define MMAP_LOW_DDR_BASE0	0x61100000UL
#define MMAP_LOW_DDR_SIZE0	0x00200000UL

#define MMAP_LOW_DDR_BASE1	0x86000000UL
#define MMAP_LOW_DDR_SIZE1	0x1A100000UL

#define MMAP_LOW_DDR_BASE2	0xA0200000UL
#define MMAP_LOW_DDR_SIZE2	0x1E00000UL

#define MMAP_LOW_DDR_BASE3	0xA5E00000UL
#define MMAP_LOW_DDR_SIZE3	0x4000000UL

#define MMAP_LOW_DDR_BASE4	0xAA000000UL
#define MMAP_LOW_DDR_SIZE4	0x56000000UL

#define MMAP_SPL_LOW_DDR_BASE1	0x86000000UL
#define MMAP_SPL_LOW_DDR_SIZE1	0x3B100000UL

#define MMAP_SPL_LOW_DDR_BASE2	0xC1300000UL
#define MMAP_SPL_LOW_DDR_SIZE2	0x3ED00000UL

#ifndef CONFIG_SPL_BUILD
static struct mm_region j6b_mem_map[] = {
	[MMAP_DEVICE_MMIO] = {
		.virt = MMAP_DEVICE_BASE,
		.phys = MMAP_DEVICE_BASE,
		.size = MMAP_DEVICE_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE) |
			PTE_BLOCK_NON_SHARE | PTE_BLOCK_PXN |
			PTE_BLOCK_UXN
	},
	[MMAP_LOW_DDR_0] = {
		.virt = MMAP_LOW_DDR_BASE0,
		.phys = MMAP_LOW_DDR_BASE0,
		.size = MMAP_LOW_DDR_SIZE0,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_LOW_DDR_1] = {
		.virt = MMAP_LOW_DDR_BASE1,
		.phys = MMAP_LOW_DDR_BASE1,
		.size = MMAP_LOW_DDR_SIZE1,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_LOW_DDR_2] = {
		.virt = MMAP_LOW_DDR_BASE2,
		.phys = MMAP_LOW_DDR_BASE2,
		.size = MMAP_LOW_DDR_SIZE2,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_LOW_DDR_3] = {
		.virt = MMAP_LOW_DDR_BASE3,
		.phys = MMAP_LOW_DDR_BASE3,
		.size = MMAP_LOW_DDR_SIZE3,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_LOW_DDR_4] = {
		.virt = MMAP_LOW_DDR_BASE4,
		.phys = MMAP_LOW_DDR_BASE4,
		.size = MMAP_LOW_DDR_SIZE4,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},{
		/* List terminator */
		0,
	}
};
#else
static struct mm_region j6b_mem_map[] = {
	[MMAP_DEVICE_MMIO] = {
		.virt = MMAP_DEVICE_BASE,
		.phys = MMAP_DEVICE_BASE,
		.size = MMAP_DEVICE_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE) |
			PTE_BLOCK_NON_SHARE | PTE_BLOCK_PXN |
			PTE_BLOCK_UXN
	},
	[MMAP_LOW_DDR_0] = {
		.virt = MMAP_LOW_DDR_BASE0,
		.phys = MMAP_LOW_DDR_BASE0,
		.size = MMAP_LOW_DDR_SIZE0,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_LOW_DDR_1] = {
		.virt = MMAP_SPL_LOW_DDR_BASE1,
		.phys = MMAP_SPL_LOW_DDR_BASE1,
		.size = MMAP_SPL_LOW_DDR_SIZE1,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_LOW_DDR_2] = {
		.virt = MMAP_SPL_LOW_DDR_BASE2,
		.phys = MMAP_SPL_LOW_DDR_BASE2,
		.size = MMAP_SPL_LOW_DDR_SIZE2,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},{
		/* List terminator */
		0,
	}
};
#endif

struct mm_region *mem_map = j6b_mem_map;

void enable_caches(void)
{
	icache_enable();
	dcache_enable();
}
