// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2022 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <command.h>
#include <dm.h>
#include <init.h>
#include <asm/system.h>
#include <console.h>
#include <search.h>
#include <part.h>
#include <memdump.h>
#include <hb_info.h>
#include "jffs2/load_kernel.h"
#include "fdt_support.h"
#include "mtd_node.h"

DECLARE_GLOBAL_DATA_PTR;
#define QEMU_CONSOLE_ARGS "console=ttyS0,115200n8"
#ifndef CONFIG_SPL_BUILD
int board_early_init_f(void)
{
	return 0;
}
#endif

int board_init(void)
{
	printf("EL Level:\tEL%d\n", current_el());

	return 0;
}

char *hb_bootargs_console(void)
{
	return QEMU_CONSOLE_ARGS;
}