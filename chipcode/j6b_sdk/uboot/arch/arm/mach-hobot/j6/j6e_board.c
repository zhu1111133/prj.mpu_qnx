// SPDX-License-Identifier: GPL-2.0+
/*
 * Common board-specific code
 *
 * Copyright (c) 2023 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <init.h>
#include <fdt_support.h>
#include <asm/sections.h>
#include <linux/sizes.h>
#include <exports.h>
#include <env.h>
#include <lmb.h>
#include <hb_info.h>

DECLARE_GLOBAL_DATA_PTR;
extern uint64_t boot_start_addr;
uint64_t hb_board_get_usable_ram_top(void)
{
	return CONFIG_SYS_J6E_LOW_DDR_BASE + SZ_2G - 1;
}

bool inline is_high_dram_addr(ulong addr)
{
	int high = (addr >> 32) & 0xF0;
	if (high)
		return true;
	else
		return false;
}

void *hb_get_fdt_addr(void)
{
	void *fdt_addr = NULL;

	if (is_high_dram_addr(boot_start_addr))
		fdt_addr = (void*)CONFIG_SYS_J6E_HIGH_DDR_BASE;
	else
		fdt_addr = (void*)CONFIG_SYS_J6E_LOW_DDR_BASE;

	return fdt_addr;
}

