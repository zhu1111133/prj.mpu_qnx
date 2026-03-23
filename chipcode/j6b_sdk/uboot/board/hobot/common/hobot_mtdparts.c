// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2022 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <dm.h>
#include <mtd.h>
#include <linux/string.h>

#ifdef CONFIG_MTD_HOBOT_VSPIFLASH
extern int initr_vspiflash(void);
#endif

void board_mtdparts_default(const char **mtdids, const char **mtdparts)
{
#ifdef CONFIG_MTD_HOBOT_VSPIFLASH
	initr_vspiflash();
#endif
	*mtdids = NULL;
	*mtdparts = NULL;
}
