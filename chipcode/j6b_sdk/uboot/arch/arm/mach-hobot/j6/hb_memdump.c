// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2022 Horizon Robotics Co., Ltd
 */
#define DEBUG
#include <common.h>
#include <command.h>
#include <dm.h>
#include <asm/system.h>
#include <console.h>
#include <search.h>
#include <part.h>
#include <memdump.h>
#include "fdt_support.h"
#include "mtd_node.h"
#include <avb_verify.h>
#include <hobot/hb_reboot_reason_ctrl.h>
#include <hb_info.h>

#ifdef CONFIG_CMD_MEMDUMP
void memdump_mmc1(void)
{
	struct blk_desc *dev_desc;
	struct disk_partition part_info;
	int ret;

	ret = part_get_info_by_dev_and_name_or_num("mmc", "1#ramdump",
						&dev_desc, &part_info, true);
	if (ret) {
		printf("Skip memdump setup!!\n");
		goto error;
	}

	ret = run_command("memdump init mmc 1 ramdump", 0);
	if (ret) {
		printf("memdump failed\n");
		goto error;
	}

	ret = run_command("memdump dumpall", 0);
	if (ret) {
		printf("memdump failed\n");
		goto error;
	}
error:
	return;
}
#ifdef ENABLE_USERDATA_MEMDUMP
void memdump_userdata(void)
{
	int ret;

	if (!ramdump_path_exist())
		goto error;

	ret = run_command("memdump userdata", 0);
	if (ret) {
		printf("memdump failed\n");
		goto error;
	}
error:
	return;
}
#endif

static int has_minidump_enabled(void)
{
	char *bootargs = env_get("bootargs");

	if (!bootargs)
		return 0;

	if (strstr(bootargs, "minidump_enable=1"))
		return 1;

	return 0;
}

extern struct AvbOps *avb_ops;
extern void acore_boot_monitor_wdt_reset(void);
void eval_memdump(void)
{
	int ret;
	bool is_unlocked = false;

	uint32_t reason;
	uint64_t timestamp;
	uint8_t reason_name[16];

	char *env;

	if (env_get_yesno("enable_ramdump") != 1) {
		goto error;
	}

	ret = hb_reboot_reason_get(&reason, &timestamp, reason_name);
	if (ret) {
		printf("## Error: get reboot reason failed with %d\n", ret);
		goto error;
	}

	debug("get timestamp:%lld reason:0x%x name:%s\n",
		timestamp, reason, reason_name);

	if ((reason != HB_REBOOT_REASON_KPANIC))
		goto error;

	if (hb_check_secure_flags()) {
		if (!avb_ops) {
			ret = run_command("avb init ${bootintf} ${bootdev}", 0);
			if (ret != 0 || NULL == avb_ops) {
				printf("Avb init failed!\n");
				goto error;
			}
		}

		ret = avb_ops->read_is_device_unlocked(avb_ops, &is_unlocked);
		if (ret != AVB_IO_RESULT_OK) {
			printf("Avb read unlock invole failed\n");
			goto error;
		}

		if (!is_unlocked) {
			printf("Device is locked,skip ramdump\n");
			goto error;
		}
	}

	acore_boot_monitor_wdt_reset();

	if (has_minidump_enabled()) {
		ret = run_command("memdump mini", 0);
		if (ret != 0) {
			printf("memdump mini failed!\n");
			goto error;
		}
		clear_minidump_meta();
	}

	env = env_get("ramdump_in");
	if (env) {
		if(!strcmp(env, "map"))
			memdump_userdata();
		else if (!strcmp(env, "mmc"))
			memdump_mmc1();
	}

error:
	return;
}

#else
void eval_memdump(void) {}
#endif
