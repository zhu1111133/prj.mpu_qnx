/*
 * btype.c --- Hobot Board Type Command
 *
 * Copyright (C) 2023, Schspa, all rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */
#include <common.h>
#include <log.h>
#include <command.h>
#include <stdio.h>
#include <dm.h>
#include <linux/ctype.h>
#include <linux/types.h>
#include <linux/string.h>
#include <mapmem.h>
#include <asm/io.h>
#include <dm/lists.h>
#include <dm/device-internal.h>
#include <dm/of_access.h>
#include <android_bootloader_message.h>
#include <android_ab.h>
#include <hb_info.h>
#include <hobot/hb_reboot_mode_ctrl.h>
#include <mach/hb_regmap.h>
#include <regmap.h>

DECLARE_GLOBAL_DATA_PTR;

static int do_reboot(struct cmd_tbl *cmdtp, int flag, int argc,
		char *const argv[])
{
	char mode_name[20];
	int32_t ret;
	if (argc == 2) {
		hb_reboot_mode_set(argv[1]);
	}

	ret = hb_reboot_mode_get(mode_name);
	if (ret) {
		pr_err("## Error: get reboot mode failed with %d\n", ret);
		return CMD_RET_FAILURE;
	}
	printf("get reboot mode:%s\n", mode_name);

	if (argc == 2) {
		do_reset(NULL, 0, 0, NULL);
	}

	return CMD_RET_SUCCESS;
}


static int do_ab_select(struct cmd_tbl *cmdtp, int flag, int argc, char *const argv[])
{
	char slot[20];
	int slot_idx = 0;

	slot_idx = hb_get_boot_slot();

	if (slot_idx < 0) {
		printf("AB select failed, error %d.\n", slot_idx);
		return CMD_RET_FAILURE;
	}

	slot[0] = BOOT_SLOT_NAME(slot_idx);
	slot[1] = '\0';
	if (argc >= 2)
		env_set(argv[1], slot);

	printf("ANDROID: Booting slot: %s\n", slot);

	return CMD_RET_SUCCESS;
}


static int do_btypeinfo(struct cmd_tbl *cmdtp, int flag, int argc,
			char *const argv[])
{
	char socid[64] = "";
	int32_t ret = 0;
	uint32_t ddr_size, ddr_type, ddr_vender;
	ret = hb_get_socid(socid);
	if(ret < 0) {
		printf("get_socuid error\n");
		return CMD_RET_FAILURE;
	}
	hb_get_ddr_board_info(&ddr_size, &ddr_type, &ddr_vender);
	printf("bootdevice_name: %s\n", env_get("kernel_in_dev"));
	printf("soc_uid: %s\n", socid);
	printf("ddr_size: %x\n", ddr_size);
	printf("ddr_type: %d\n", ddr_type);
	printf("ddr_vender: %d\n", ddr_vender);
	printf("chip_id: %d\n", hb_get_chipid());
	printf("adc_boardid: 0x%X\n", hb_get_adc_code());
	printf("soc_name: %s\n", hb_get_soc_name());
	printf("hw_name %s\n", hb_get_hw_name());
	printf("version: %s\n", hb_get_version());
	printf("pcie_mode: %s\n", hb_get_pcie_mode());

	return CMD_RET_SUCCESS;
}

static struct cmd_tbl cmd_btype[] = {
#if 0
	U_BOOT_CMD_MKENT(info, 1, 1, do_btypeinfo, "", ""),
	U_BOOT_CMD_MKENT(set, 2, 1, do_btypeset, "", ""),
	U_BOOT_CMD_MKENT(enablemmc, 2, 1, do_btype_enablemmc, "", ""),
	U_BOOT_CMD_MKENT(panic, 1, 0, do_panic, "", ""),
#endif
	U_BOOT_CMD_MKENT(reboot, 2, 0, do_reboot, "", ""),
	U_BOOT_CMD_MKENT(info, 1, 1, do_btypeinfo, "", ""),
	U_BOOT_CMD_MKENT(ab_select, 3, 0, do_ab_select, "", ""),
};

static int do_btype(struct cmd_tbl * cmdtp, int flag, int argc, char *const argv[])
{
	struct cmd_tbl *cp;

	cp = find_cmd_tbl(argv[1], cmd_btype, ARRAY_SIZE(cmd_btype));

	/* Drop the base command */
	argc--;
	argv++;

	if (cp == NULL || argc > cp->maxargs)
		return CMD_RET_USAGE;

	return cp->cmd(cmdtp, flag, argc, argv);
}

U_BOOT_CMD(
	btype, 4, 0, do_btype,
	"board type utility commands",
	"btype \n"
	" Example usage:\n"
	" btype info - show board type infomation\n"
	" btype set <board_type> - set board type to <board_type>\n"
	" btype enablemmc - enable emmc devices\n"
	" btype panic - user triggered panic for test\n"
	" btype reboot <action> - reboot to specified mode "
	"recovery, normal etc.\n"
	" btype ab_select <slot_var_name> - get ab slot to boot\n"
	);
