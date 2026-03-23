// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2022 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <dm.h>
#include <init.h>
#include <asm/system.h>
#include <asm/io.h>
#include <exports.h>

DECLARE_GLOBAL_DATA_PTR;
extern uint64_t boot_start_addr;
extern bool is_interleave_dram_addr(ulong addr);
#define MCUSYS_SYSCNT_BASE_ADDR	0x231a0000

#ifndef CONFIG_SPL_BUILD
int board_early_init_f(void)
{
	return 0;
}
#endif

int board_init(void)
{
	printf("EL Level:\tEL%d\n", current_el());

	/* Enable MCU SYSCNT */
	writel(0x1, MCUSYS_SYSCNT_BASE_ADDR);

	return 0;
}

void hb_dram_init_banksize(void)
{
	if (is_interleave_dram_addr(boot_start_addr))
		gd->bd->bi_dram[0].start = CONFIG_SYS_INTERLEAVE_DDR_BASE;
}
