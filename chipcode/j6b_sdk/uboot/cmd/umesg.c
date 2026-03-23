// SPDX-License-Identifier: GPL-2.0+
/*
 * Common board-specific code
 *
 * qiang.wang@horizon.auto
 * Copyright (c) 2025 Horizon Robotics Co., Ltd
 */

#include <common.h>
#include <command.h>
#include <vsprintf.h>
#include <asm/global_data.h>

DECLARE_GLOBAL_DATA_PTR;

int do_show_umesg(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	void *log_start = gd->console_out.start;
	uint64_t log_size = (uint64_t)CONFIG_CONSOLE_RECORD_OUT_SIZE;
	char buf[64] = { 0 };
	uint64_t buf_len = sizeof(buf) - 4U;
	uint64_t offset = 0;

	/* disable record when dump uboot log start */
	gd->flags &= ~GD_FLG_RECORD;

	printf("********************* Uboot Log Replay Start********************\n");
	for (offset = 0; offset < log_size; offset += buf_len) {
		if (offset + buf_len > log_size) {
			buf_len = log_size - offset;
		}
		memcpy(buf, log_start + offset, buf_len);
		buf[buf_len] = '\0';
        printf("%s", buf);
    }
	printf("********************* Uboot Log Replay End**********************\n");

	/* enable record when dump uboot log finish */
	gd->flags |= GD_FLG_RECORD;

	return 0;
}

U_BOOT_CMD(
	umesg,	1,	1,	do_show_umesg,
	"Uboot log Replay CMD",
	""
);
