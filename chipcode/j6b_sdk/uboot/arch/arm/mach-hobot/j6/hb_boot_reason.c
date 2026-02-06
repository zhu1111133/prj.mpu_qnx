// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2022 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <command.h>
#include <dm.h>
#include <init.h>
#include <asm/system.h>
#include <search.h>
#include <part.h>
#include <hb_info.h>
#include "jffs2/load_kernel.h"
#include "fdt_support.h"
#include "mtd_node.h"
#include <hobot/hb_reboot_reason_ctrl.h>
#include <last_log.h>

static bool in_panic = false;

#if CONFIG_UBOOT_OTA_VERIFY
void board_skip_success_setup(void)
{
	skip_success_setup = true;

	return;
}
#endif
void board_reset(void)
{
	if (in_panic) {
		hb_reboot_reason_set(HB_REBOOT_REASON_PANIC);
	} else {
		hb_reboot_reason_set(HB_REBOOT_REASON_NORMAL);
	}

#if defined(CONFIG_HOBOT_CONSOLE_RECORD)
	plat_console_record_flush();
#endif

	return;
}

void board_panic(void)
{
	in_panic = true;
}
