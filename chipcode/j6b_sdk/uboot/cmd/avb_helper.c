/*
 * avb_helper.c --- avb utils
 *
 * Copyright (C) 2021, Schspa, all rights reserved.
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
#define DEBUG
#include <command.h>
#include <cli.h>
#include <avb_verify.h>
#include <env.h>
#include <linux/string.h>
#include <dm/ofnode.h>
#include <regmap.h>
#include <mach/hb_regmap.h>
#include <hb_info.h>
#include <linux/arm-smccc.h>

extern struct AvbOps *avb_ops;

const char *golden_partition_list[] = {
	"system",
	"app",
};

static struct {
	char *bootinf_name;
	char *root_name;
} bootinf_root[] = {
	{.bootinf_name = "mmc", .root_name= "/dev/mmcblk0p"},
	{.bootinf_name = "virtio", .root_name= "/dev/vda"},
	{.bootinf_name = "scsi", .root_name= "/dev/sda"},
};

static int is_part_exists(struct AvbOps *avb_ops, const char *partition)
{
	uint64_t part_size;
	int ret;

	ret = avb_ops->get_size_of_partition(avb_ops, partition, &part_size);
	if (ret) {
		return 0;
	}

	return 1;
}

static int32_t hb_check_secure(void)
{
// #ifdef __QNX__
	// if (env_get_yesno("qtd_enable") != 1) {
		// printf("QTD Disable\n");
		// return 0;
	// }
// #endif
// 
// #ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	// uint32_t secboot_label, strap_pin;
// #endif
	// if (env_get_yesno("force_secboot") == 1)
		// return 1;
// #ifdef RELEASE_CODE_AFTER_BL31_REGMAP
	// else {
		// regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		// 	HOBOT_SCI_SECBOOT_LABEL, &secboot_label);
		// regmap_read(hobot_sci_regmap(SCI_BOOT_FLAGS),
		// 	HOBOT_SCI_STRIP_PIN, &strap_pin);
		// return (((strap_pin & 0x18) != 0x10) || secboot_label);
		// return hb_check_secure_flags();
	// }
// #else
	// else
		// return 0;
// #endif
	return 1;
}

#ifdef CONFIG_HOBOT_INVALID_RUNTIME_SLOT_ON
static int32_t hb_ano_cnt_add(void)
{
	// int ret;
	unsigned long aon_cnt;
	struct arm_smccc_res res;

	if (hb_get_boot_mode() != BOOT_MODE_FLASH) {
		printf("boot mode is not flash\n");
		return 0;
	}

	arm_smccc_smc(0x82000009, 0, 0x23200038, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read ano acore bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}
	aon_cnt = res.a1;

	debug("read aon cnt = %ld\n", aon_cnt);

	arm_smccc_smc(0x82000009, 1, 0x23200038, aon_cnt + 1, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read ano acore bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}

	arm_smccc_smc(0x82000009, 0, 0x23200038, 0, 0, 0, 0, 0, &res);
	if (res.a0 != 0) {
		printf("read ano acore bootcnt failed, ret = %ld\n", res.a0);
		return -1;
	}
	aon_cnt = res.a1;

	debug("read aon cnt = %ld\n", aon_cnt);

#if 0
	ret = regmap_read(hobot_sci_regmap(SCI_ANO_BOOTCNT), 0, &aon_cnt);
	if (ret) {
		printf("read ano acore bootcnt failed, ret = %d\n", ret);
		return -1;
	}

	debug("read aon cnt = %d\n", aon_cnt);

	ret = regmap_write(hobot_sci_regmap(SCI_ANO_BOOTCNT), 0, aon_cnt + 1);
	if (ret) {
		printf("write ano acore bootcnt %d failed, ret =%d \n", aon_cnt + 1, ret);
		return -1;
	}

	

	ret = regmap_read(hobot_sci_regmap(SCI_ANO_BOOTCNT), 0, &aon_cnt);
	if (ret) {
		printf("read ano acore bootcnt failed, ret = %d\n", ret);
		return -1;
	}

	debug("read aon cnt = %d\n", aon_cnt);
#endif
	return 0;
}
#endif

static int get_virtio_part(char *bootintf, uint8_t bootintf_len ,char *slot, char *part_num_env)
{
	char buffer[128];
	int32_t ret = 0;
	snprintf(buffer, sizeof(buffer), "virtio scan");
	ret = run_command(buffer, 0);
	if (ret) {
		printf("execute %s failed\n", buffer);
		return -1;
	}
	snprintf(buffer, sizeof(buffer), "part number virtio 0 system%s %s", slot, part_num_env);
	ret = run_command(buffer, 0);
	if (ret) {
		printf("execute %s failed\n", buffer);
		return -1;
	}
	snprintf(bootintf, bootintf_len, "virtio");
	return 0;
}

static int get_system_part(char *bootintf, char *bootdev, char *slot, char *system_name, char *system_part, int32_t sys_part_name_len, int32_t is_secure)
{
	char buffer[128];
	char *part_num_env = "part_num_temp";
	int32_t ret = 0;
	int32_t part_num = 0;
	int32_t i = 0;
	char bootinitf_tmp[10] = {0};
	struct blk_desc *dev_desc = NULL;
	struct disk_partition info = {0};

	snprintf(bootinitf_tmp, sizeof(bootinitf_tmp),"%s",bootintf);
	snprintf(buffer, sizeof(buffer), "part number %s %s %s%s %s", bootintf, bootdev, system_name, slot, part_num_env);

	ret = run_command(buffer, 0);
	if (ret) {
		printf("execute %s failed\n", buffer);
		ret = get_virtio_part(bootinitf_tmp, sizeof(bootinitf_tmp), slot, part_num_env);
		if (ret) {
			printf("get virtio part failed\n");
			return -1;
		}
	}
	part_num = dectoul(env_get(part_num_env), NULL);

	if (!strncmp("scsi", bootinitf_tmp, strlen(bootinitf_tmp))) {
		snprintf(buffer, sizeof(buffer), "%s:%s", bootdev, env_get(part_num_env));
		ret = blk_get_device_part_str(bootinitf_tmp, buffer, &dev_desc, &info, 0);
		if (ret < 0) {
			printf("get part info failed\n");
			return -1;
		}
		if (is_secure == 0)
			snprintf(system_part, sys_part_name_len, "%s%s", "/dev/disk/by-partuuid/", info.uuid);
		else
			snprintf(system_part, sys_part_name_len, "%s%s", "PARTUUID=", info.uuid);
		return 0;
	}

	for (i = 0; i < ARRAY_SIZE(bootinf_root); i++) {
		if (!strncmp(bootinf_root[i].bootinf_name, bootinitf_tmp, strlen(bootinitf_tmp))) {
			snprintf(system_part, sys_part_name_len, "%s%d",
				bootinf_root[i].root_name, part_num);
			return 0;
        }
	}
	printf("find bootinf failed\n");
	return -1;
}

static int32_t hb_non_secure_boot(char *bootintf, char *bootdev, char *slot_suffix)
{
	char bootargs[2048] = {0};
	int32_t ret = 0;
	char buffer[128] = {0};
	char *cmdline = NULL;
	char system_part[64] = {0};
	/* recovery boot */
	if (slot_suffix[0] == '_' && slot_suffix[1] == 'c') {
		env_set("slot_suffix", "");
		if (!strcmp(bootintf, "mmc"))
			snprintf(buffer, sizeof(buffer), MMC_RECOVERY_BOOT);
		else
			snprintf(buffer, sizeof(buffer), SCSI_RECOVERY_BOOT);
		ret = run_command(buffer, 0);
		if (ret) {
			printf("run recovery boot failed\n");
			return ret;
		}
	} else {
		cmdline = env_get("bootargs");
		get_system_part(bootintf, bootdev, slot_suffix, "system", system_part, sizeof(system_part), 0);
		snprintf(bootargs, sizeof(bootargs), "%s root=%s rw rootfstype=ext4 rootwait", cmdline, system_part);
		env_set("bootargs", bootargs);
	}
	return 0;
}

static int32_t hb_avb_verify_boot(char *bootintf, char *bootdev, char *slot_suffix)
{
	char buffer[128] = {0};
	int32_t ret = 0;
	char *new_ret = NULL;
	char partition[20] = {0};
	uint64_t part_size = 0;
	bool out_is_unlocked = 0;
	char *cmdline = NULL;
	char *cmdline_raw = NULL;
	char system_part[64] = {0};
	bool recovery_mode=false;

	if (slot_suffix[0] == '_' && slot_suffix[1] == 'c')
		recovery_mode=true;

	if (recovery_mode) {
		cmdline_raw = env_get("bootargs");
		env_set("slot_suffix", ""); //clear _c slot_suffix
		slot_suffix="\0";
		if (!strcmp(bootintf, "mmc")) {
			snprintf(buffer, sizeof(buffer), "mmc dev 0 1");
			ret = run_command(buffer, 0);
			if (ret) {
				printf("run mmc dev 0 1 failed\n");
				return ret;
			}
		} else {
			*bootdev = '1';
		}
	}

	snprintf(buffer, sizeof(buffer), "avb init %s %s", bootintf, bootdev);
	ret = run_command(buffer, 0);
	if (ret) {
		printf("run avb init failed\n");
		goto error;
	}

	ret = avb_ops->read_is_device_unlocked(avb_ops, &out_is_unlocked);
	if (ret != AVB_IO_RESULT_OK) {
		printf("get device status failed\n");
		goto error;
	}
	snprintf(partition, sizeof(partition), "boot%s", slot_suffix);
	debug("boot partition: %s\n", partition);
	ret = avb_ops->get_size_of_partition(avb_ops, partition, &part_size);
	if (ret == AVB_IO_RESULT_ERROR_NO_SUCH_PARTITION) {
		/* shouldn't going to here. */
		printf("Can't find boot partition\n");
		goto error;
	}

	if (recovery_mode) {
		debug("now is recovery mode\n");
		/* recovery mode, single partition,*/
		snprintf(buffer, sizeof(buffer), "avb verify");
		ret = run_command(buffer, 0);
		if (ret && (!out_is_unlocked)) {
			printf("avb verify failed with status %d\n", ret);
			goto error;
		}
		cmdline = env_get("bootargs");
		/* Verify pass, verify the specified kernel_cmdlines from boot & system */
		if (!strstr(cmdline, "bootverify")) {
			printf("No valid boot part tags from vbmeta\n");
			goto error;
		}
		env_set("bootargs", cmdline_raw);
		if (!strcmp(bootintf, "mmc"))
			snprintf(buffer, sizeof(buffer), MMC_RECOVERY_BOOT);
		else
			snprintf(buffer, sizeof(buffer), SCSI_RECOVERY_BOOT);
		ret = run_command(buffer, 0);
		if (ret) {
			printf("run recovery boot failed\n");
			return ret;
		}
	} else {
		snprintf(buffer, sizeof(buffer), "avb verify %s", slot_suffix);
		ret = run_command(buffer, 0);
		if (ret && (!out_is_unlocked)) {
			printf("avb verify failed with status %d\n", ret);

			goto error;
		}

#ifdef __QNX__
		if (env_get_yesno("qtd_enable") == 1) {
			printf("QTD Enable\n");
			return 0;
		}
#endif

		cmdline = env_get("bootargs");
		/* Verify pass, verify the specified kernel_cmdlines from boot & system */
		if (!ret) {
			if (!strstr(cmdline, "bootverify") || !strstr(cmdline, "dm-mod.create")) {
				printf("No valid boot part tags from vbmeta\n");
				goto error;
			}
		}
		if ((is_part_exists(avb_ops, "system")) && (is_part_exists(avb_ops, "system_a"))) {
			printf("Can have ab & golden system in the same time\n");
			goto error;
		}

		if (ret && out_is_unlocked) {
			cmdline = append_cmd_line(cmdline, "root=$(SYSTEM_PART) rw rootfstype=ext4 rootwait");
		}

		/* if byname ,this is not needed*/
		get_system_part(bootintf, bootdev, slot_suffix, "system", system_part, sizeof(system_part), 1);
		new_ret = avb_replace(cmdline, "$(SYSTEM_PART)", system_part);
		if (new_ret == NULL) {
			printf("replace syetem failed\n");
			goto error;
		}
#if CONFIG_IS_ENABLED(HOBOT_J6E)
		get_system_part(bootintf, bootdev, slot_suffix, "system_verity", system_part, sizeof(system_part), 1);
		cmdline = avb_replace(new_ret, "$(SYSTEM_VERITY_PART)", system_part);
		if (cmdline == NULL) {
			printf("replace system_verity failed\n");
			goto error;
		}
		env_set("bootargs", cmdline);
#else
		env_set("bootargs", new_ret);
#endif
	}
	goto exit;

error:
	if (!out_is_unlocked) {
#ifdef CONFIG_HOBOT_INVALID_RUNTIME_SLOT_ON
		ret = hb_ano_cnt_add();
		if (ret) {
			printf("acore bootcnt add failed\n");
		}
#endif
		do_reset(NULL, 0, 0, NULL);
	}

exit:
	if (new_ret != NULL)
		avb_free(new_ret);
#if CONFIG_IS_ENABLED(HOBOT_J6E)
	if (cmdline != NULL)
		avb_free(cmdline);
#endif
	return 0;
}



static int do_hb_avb_verify_boot(struct cmd_tbl *cmdtp, int flag,
			int argc, char * const argv[])
{
	char *slot_suffix = "";
	char *bootdev = NULL;
	char *bootintf = NULL;

	if (argc != 4) {
		return CMD_RET_USAGE;
	}
	bootintf = argv[1];
	bootdev = argv[2];
	slot_suffix = argv[3];
	debug("bootinterface: %s, bootdev:%s, slot_suffix = %s\n", bootintf, bootdev, slot_suffix);

	if (hb_check_secure()) {
		debug("start to verify boot\n");
		hb_avb_verify_boot(bootintf, bootdev, slot_suffix);

	} else {
		debug("skip verify boot partition\n");
		hb_non_secure_boot(bootintf, bootdev, slot_suffix);
	}
    return 0;
}

U_BOOT_CMD(hb_avb_helper, 4, 0, do_hb_avb_verify_boot,
	"Do verify according partition type", "hb_avb_helper <slotsuffix>");
