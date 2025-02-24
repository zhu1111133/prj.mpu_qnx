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

DECLARE_GLOBAL_DATA_PTR;

typedef enum mmap_region_type {
	MMAP_DEVICE_MMIO,
	MMAP_LOW_DDR_1,
	MMAP_LOW_DDR_2,
	MMAP_LOW_DDR_3,
	MMAP_LOW_DDR_4,
	MMAP_HIGH_DDR,
	MMAP_HIGH_DDR_1,
	MMAP_HIGH_DDR_2,
#if defined(CONFIG_HOBOT_J6E) || defined(CONFIG_HOBOT_J6P)
	MMAP_HIGH_PCIE,
#endif
	MMAP_MCU_SRAM,
	MMAP_VDSPRAM_REGION,
	MMAP_END,
} mmap_region_t;

#define MMAP_MCU_SRAM_BASE	0xC800000UL
#define MMAP_DEVICE_BASE	0x20000000UL
/**
 * Low ddr mmap
 * from 0x80000000 to 0x100000000, 2G in total.
 *
 * +------------------------+  0x100000000
 * |                        |
 * |       mamp             |
 * |                        |
 * +------------------------+  0xAA000000
 * |       optee ipc        |
 * +------------------------+  0xA9E00000
 * |       mmap             |
 * +------------------------+  0xA5E00000
 * |       optee core & ta  |
 * +------------------------+  0xA2000000
 * |       mmap             |
 * +------------------------+  0xA0200000
 * |       bl31 runtime     |
 * +------------------------+  0xA0100000
 * |       mmap             |
 * +------------------------+  0x80000000
 *
 */
#define MMAP_LOW_DDR_BASE1	0x80000000UL
#define MMAP_LOW_DDR_SIZE1	0x20100000UL
#define MMAP_LOW_DDR_BASE2	0xA0200000UL
#define MMAP_LOW_DDR_SIZE2	0x1E00000UL
#define MMAP_LOW_DDR_BASE3	0xA5E00000UL
#define MMAP_LOW_DDR_SIZE3	0x4000000UL
#define MMAP_LOW_DDR_BASE4	0xAA000000UL
#define MMAP_LOW_DDR_SIZE4	0x56000000UL
#define MMAP_HIGH_DDR_BASE	0x400000000UL
#define MMAP_HIGH_DDR_BASE_1	0x800000000UL
#define MMAP_HIGH_DDR_BASE_2	0xc80000000UL
#define DDR_SIZE1		(0xfffff000)
#define DDR_SIZE2		(0x7ffff000)
#ifdef CONFIG_HOBOT_J6E
#define MMAP_HIGH_PCIE_BASE	0x8000000000UL
#define HIGH_PCIE_SIZE		0x8000000000
#elif CONFIG_HOBOT_J6P
#define MMAP_HIGH_PCIE_BASE	0xc000000000UL
#define HIGH_PCIE_SIZE		0x4000000000
#endif

static struct mm_region j6e_mem_map[] = {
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
		.size = DDR_SIZE1,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_HIGH_DDR_1] = {
		.virt = MMAP_HIGH_DDR_BASE_1,
		.phys = MMAP_HIGH_DDR_BASE_1,
		.size = DDR_SIZE1,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	[MMAP_HIGH_DDR_2] = {
		.virt = MMAP_HIGH_DDR_BASE_2,
		.phys = MMAP_HIGH_DDR_BASE_2,
		.size = DDR_SIZE2,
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
	[MMAP_VDSPRAM_REGION] = {
		.virt = 0x08000000,
		.phys = 0x08000000,
		.size = SZ_512K + SZ_64K,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
		PTE_BLOCK_INNER_SHARE
	}, {
		/* List terminator */
		0,
	}
};

struct mm_region *mem_map = j6e_mem_map;

void enable_caches(void)
{
	icache_enable();
	dcache_enable();
}
