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
#include <linux/kernel.h>
#include <mach/hobot_mmap.h>

DECLARE_GLOBAL_DATA_PTR;

#define MMAP_DEVICE_BASE	0x10000000UL
#define MMAP_DEVICE_SIZE	0x30000000UL
/**
 * Low ddr mmap
 * from 0x89000000 to 0x100000000, 0x77000000 in total.
 *
 * +------------------------+  0x100000000
 * |                        |
 * |                        |
 * |                        |
 * +       mmap             +
 * |                        |
 * +                        +
 * |                        |
 * +------------------------+  0xA2008000
 * |       optee log        |
 * +------------------------+  0xA2000000
 * |       mmap             |
 * +------------------------+  0xA0280000
 * |       bl31 runtime     |
 * +------------------------+  0xA0100000
 * |       mmap             |
 * +------------------------+  0x89000000
 *
 */

#ifdef CONFIG_SPL_BUILD
struct mm_region hb_secure_region[0];
uint32_t hb_secure_region_num = ARRAY_SIZE(hb_secure_region);

struct mm_region hb_extern_region[] = {
	/* ASIL-D DDR bootinfo */
	[0] = {
		.virt = 0x43E00000UL,
		.phys = 0x43E00000UL,
		.size = 0x00181000UL,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	/* OP-TEE runtime */
	[1] = {
		.virt = OPTEE_IMAGE_ADDR - SZ_4K,
		.phys = OPTEE_IMAGE_ADDR - SZ_4K,
		.size = 0x00200000UL + SZ_4K,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	/* ASIL-D DDR Acore cfg image */
	[2] = {
		.virt = ((BL31_DTB_ADDR) / 2),
		.phys = ((BL31_DTB_ADDR) / 2),
		.size = MAIN_IMG_MAX_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	/* ASIL-D DDR BL31 image */
	[3] = {
		.virt = ((BL31_IMAGE_ADDR) / 2),
		.phys = ((BL31_IMAGE_ADDR) / 2),
		.size = MAIN_IMG_MAX_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	/* ASIL-D DDR U-Boot image */
	[4] = {
		.virt = ((UBOOT_IMAGE_ADDR) / 2),
		.phys = ((UBOOT_IMAGE_ADDR) / 2),
		.size = MAIN_IMG_MAX_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	/* Register region */
	[5] = {
		.virt = MMAP_DEVICE_BASE,
		.phys = MMAP_DEVICE_BASE,
		.size = MMAP_DEVICE_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE) |
			PTE_BLOCK_NON_SHARE | PTE_BLOCK_PXN |
			PTE_BLOCK_UXN
	},
};
uint32_t hb_extern_region_num = ARRAY_SIZE(hb_extern_region);
#else
struct mm_region hb_secure_region[] = {
	/* BL31 runtime */
	[0] = {
		.virt = 0xA0100000UL,
		.phys = 0xA0100000UL,
		.size = 0x00180000UL,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	/* OP-TEE log */
	[1] = {
		.virt = 0xA2000000UL,
		.phys = 0xA2000000UL,
		.size = 0x00008000UL,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
	/* ASIL-D DDR */
	[2] = {
		.virt = 0x40000000UL,
		.phys = 0x40000000UL,
		.size = 0x04800000UL,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL) |
			PTE_BLOCK_INNER_SHARE
	},
};

uint32_t hb_secure_region_num = ARRAY_SIZE(hb_secure_region);

struct mm_region hb_extern_region[] = {
	/* Register region */
	[0] = {
		.virt = MMAP_DEVICE_BASE,
		.phys = MMAP_DEVICE_BASE,
		.size = MMAP_DEVICE_SIZE,
		.attrs = PTE_BLOCK_MEMTYPE(MT_DEVICE_NGNRNE) |
			PTE_BLOCK_NON_SHARE | PTE_BLOCK_PXN |
			PTE_BLOCK_UXN
	},
	/* IPC between Acore and MCU, for fastboot */
	[1] = {
		.virt = 0x40600000UL,
		.phys = 0x40600000UL,
		.size = 0x01000000UL,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
	[2] = {
		.virt = 0x44300000UL,
		.phys = 0x44300000UL,
		.size = 0x00500000UL,
		.attrs = PTE_BLOCK_MEMTYPE(MT_NORMAL_NC) |
			PTE_BLOCK_INNER_SHARE
	},
};
uint32_t hb_extern_region_num = ARRAY_SIZE(hb_extern_region);
#endif

void enable_caches(void)
{
	icache_enable();
	dcache_enable();
}
