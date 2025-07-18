// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (c) 2022 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <asm/armv8/mmu.h>
#include <linux/sizes.h>
#include <asm/sections.h>
#include <fdt_support.h>
#include <init.h>
#include <cpu_func.h>
#include <configs/hobot-j6p.h>

DECLARE_GLOBAL_DATA_PTR;

typedef enum mmap_region_type {
	MMAP_DEVICE_MMIO,
	MMAP_LOW_DDR_1,
	MMAP_LOW_DDR_2,
	MMAP_LOW_DDR_3,
	MMAP_LOW_DDR_4,
	MMAP_HIGH_DDR,
#if defined(CONFIG_HOBOT_J6E) || defined(CONFIG_HOBOT_J6P)
	MMAP_HIGH_PCIE,
#endif
	MMAP_MCU_SRAM,
	MMAP_L2SRAM,
	MMAP_END,
} mmap_region_t;

static struct mm_region j6p_mem_map[] = {
	[MMAP_DEVICE_MMIO] = {
		.virt = MMAP_DEVICE_BASE,
		.phys = MMAP_DEVICE_BASE,
		.size = SZ_2G,
		.attrs = PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE) |
			PTE_BLOCK_NON_SHARE | PTE_BLOCK_PXN |
			PTE_BLOCK_UXN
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
	},
	[MMAP_HIGH_DDR] = {
		.virt = MMAP_HIGH_DDR_BASE,
		.phys = MMAP_HIGH_DDR_BASE,
		.size = (SZ_1G * 62UL),
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
#if defined(CONFIG_HOBOT_J6E) || defined(CONFIG_HOBOT_J6P)
	[MMAP_HIGH_PCIE] = {
		.virt = MMAP_HIGH_PCIE_BASE,
		.phys = MMAP_HIGH_PCIE_BASE,
		.size = HIGH_PCIE_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE) |
			PTE_BLOCK_NON_SHARE | PTE_BLOCK_PXN |
			PTE_BLOCK_UXN
	},
#endif
	[MMAP_MCU_SRAM] = {
		.virt = MMAP_MCU_SRAM_BASE,
		.phys = MMAP_MCU_SRAM_BASE,
		.size = SZ_8M,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_L2SRAM] = {
		.virt = 0x05600000,
		.phys = 0x05600000,
		.size = SZ_2M,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
		PTE_BLOCK_INNER_SHARE
	}, {
		/* List terminator */
		0,
	}
};

struct mm_region *mem_map = j6p_mem_map;

void enable_caches(void)
{
	icache_enable();
	dcache_enable();
}
