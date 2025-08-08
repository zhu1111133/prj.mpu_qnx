// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright 2020 NXP
 */

#include <command.h>
#include <common.h>
#include <env.h>
#include <errno.h>
#include <image.h>
#include <malloc.h>
#include <mmc.h>
#include <tee.h>
#include <tee/optee_ta_avb.h>
#include "../arch/arm/mach-hobot/j6/include/hobot_efuse.h"


int do_autosense_read(struct cmd_tbl *cmdtp, int flag, int argc,
		       char * const argv[])
{
	const char *operation;
	char temp[9] = {0};
	u32 ret, val, bank;
	char *endp;

	if (argc != 2)
		return CMD_RET_USAGE;
	operation = argv[0];
	bank = dectoul(argv[1], &endp);
	if (*endp && *endp != '\n')
		return CMD_RET_USAGE;

	if (strcmp(operation, "read") == 0) {
		ret = hb_autosense_read(bank, &val);
		if(ret)
			return CMD_RET_FAILURE;
		snprintf(temp, sizeof(temp), "%.8x", val);
		printf("autosense bank%d = %s \n",bank,temp);
		return CMD_RET_SUCCESS;
	}

	return CMD_RET_FAILURE;
}

static struct cmd_tbl cmd_autosense_test[] = {
	U_BOOT_CMD_MKENT(read_pvalue, 3, 0, do_autosense_read, "", ""),
};

static int do_cmd_autosense(struct cmd_tbl *cmdtp, int flag, int argc,
			 char * const argv[])
{
	struct cmd_tbl *cp;

	cp = find_cmd_tbl(argv[1], cmd_autosense_test, ARRAY_SIZE(cmd_autosense_test));

	argc--;
	argv++;

	if (!cp || argc > cp->maxargs)
		return CMD_RET_USAGE;

	if (flag == CMD_FLAG_REPEAT)
		return CMD_RET_FAILURE;

	return cp->cmd(cmdtp, flag, argc, argv);
}

U_BOOT_CMD (
	autosense, 3, 0, do_cmd_autosense,
	"autosense read <bank>",
	"read <bank> - read autosense bank value \n"
	);
