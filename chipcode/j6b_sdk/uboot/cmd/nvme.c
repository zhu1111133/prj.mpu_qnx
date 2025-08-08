// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2017 NXP Semiconductors
 * Copyright (C) 2017 Bin Meng <bmeng.cn@gmail.com>
 */

#include <common.h>
#include <blk.h>
#include <command.h>
#include <dm.h>
#include <nvme.h>
#include  <fs.h>

static int nvme_curr_dev;

static int do_nvme(struct cmd_tbl *cmdtp, int flag, int argc,
		   char *const argv[])
{
	int ret;

	if (argc == 2) {
		if (strncmp(argv[1], "scan", 4) == 0) {
			ret = nvme_scan_namespace();
			if (ret)
				return CMD_RET_FAILURE;

			return ret;
		}
		if (strncmp(argv[1], "deta", 4) == 0) {
			struct udevice *udev;

			ret = blk_get_device(IF_TYPE_NVME, nvme_curr_dev,
					     &udev);
			if (ret < 0)
				return CMD_RET_FAILURE;

			nvme_print_info(udev);

			return ret;
		}
	}

	return blk_common_cmd(argc, argv, IF_TYPE_NVME, &nvme_curr_dev);
}

U_BOOT_CMD(
	nvme, 8, 1, do_nvme,
	"NVM Express sub-system",
	"scan - scan NVMe devices\n"
	"nvme detail - show details of current NVMe device\n"
	"nvme info - show all available NVMe devices\n"
	"nvme device [dev] - show or set current NVMe device\n"
	"nvme part [dev] - print partition table of one or all NVMe devices\n"
	"nvme read addr blk# cnt - read `cnt' blocks starting at block\n"
	"     `blk#' to memory address `addr'\n"
	"nvme write addr blk# cnt - write `cnt' blocks starting at block\n"
	"     `blk#' from memory address `addr'"
);

static int load_data(char *dev_part_str, char *file_env, char *addr_env)
{
	loff_t len_read;
	ulong addr;
	char *file, *file_addr;

	if (fs_set_blk_dev("nvme", dev_part_str, FS_TYPE_EXT)) {
		return 1;
	}

	file = env_get(file_env);
	file_addr = env_get(addr_env);
	if (NULL == file || NULL == file_addr) {
		printf("%s %s is not set \n", file_env, addr_env);
		return 1;
	}

	addr = simple_strtoul(file_addr, NULL, 16);
	if (fs_read(file, addr, 0, 0, &len_read)) {
		printf("read file %s failed \n", file);
		return 1;
	}
	return 0;
}

static int do_nvme_boot(struct cmd_tbl *cmdtp, int flag, int argc,
		   char *const argv[])
{
	if (argc < 2) {
		printf("nvme_boot dev:part");
	}
	///< boot dtb
	if (load_data(argv[1], "img_dtb", "fdt_addr_r")) {
		return 1;
	}
	///< boot kernel
	if (load_data(argv[1], "img_kernel", "kernel_addr_r")) {
		return 1;
	}
	///< boot ramdisk
	if (load_data(argv[1], "img_ramfs", "ramdisk_addr_r")) {
		return 1;
	}

	return 0;
}

U_BOOT_CMD(
	nvme_boot, 2, 1, do_nvme_boot,
	"NVM Express load",
	"dev:part - nvme device and part to boot from\n"
);

