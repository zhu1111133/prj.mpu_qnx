// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2023 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <asm/system.h>
#include <console.h>
#include <hb_info.h>
#include <exports.h>

DECLARE_GLOBAL_DATA_PTR;
extern uint64_t boot_start_addr;
extern bool is_interleave_dram_addr(ulong addr);
void hb_dram_init_banksize(void)
{
	if (is_interleave_dram_addr(boot_start_addr))
		gd->bd->bi_dram[0].start = CONFIG_SYS_INTERLEAVE_DDR_BASE;
}