// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2023 Horizon Robotics Co,. Ltd
 *
 */

#include <config.h>
#include <common.h>
#include <env.h>
#include <fastboot.h>
#include <log.h>
#include <fb_generic.h>
#include <fb_blk.h>
#include <fb_mtd.h>
#include <fb_ram.h>
#include <command.h>

static int fastboot_generic_get_mtd_part_info(const char *part_name, struct mtd_info **mtd_part_info, char *response)
{
	int32_t r = 0;

	r = fastboot_mtd_get_part_info(part_name, mtd_part_info, response);

	return r;
}

static int fastboot_generic_get_blk_part_info(const char *part_name, struct blk_desc **dev_desc,
		struct disk_partition *part_info, char *response)
{
	int32_t r = 0;

	r = fastboot_blk_get_part_info(part_name, dev_desc, part_info, response);

	return r;
}

int fastboot_generic_get_part_info(const char *part_name, size_t *size, char *response)
{
	int res;
	struct mtd_info *mtd;
	struct blk_desc *dev_desc;
	struct disk_partition part_info;

	if (!part_name || !strcmp(part_name, "")) {
		fastboot_fail("partition not given", response);
		return -ENOENT;
	}

	if ((strcmp(env_get("fastboot.interface"), "blk"))==0) {
		res = fastboot_generic_get_blk_part_info(part_name, &dev_desc, &part_info, response);
		if (res >= 0 && size)
			*size = part_info.size * part_info.blksz;
	}
	else if ((strcmp(env_get("fastboot.interface"), "mtd"))==0){
		res = fastboot_generic_get_mtd_part_info(part_name, &mtd, response);
		if (res >= 0 && size)
			*size = mtd->size;
	}
	else {
		/* for ram, we just return 1? */
		*size = 1;
		res = 1;
	}

	return res;
}

/**
  * @NO{S02E02C14}
  * @ASIL{B}
  * @brief Write image to block device for fastboot
  *
  * @param[in] cmd: Named partition to write image to
  * @param[in] download_buffer: Pointer to image data
  * @param[in] download_bytes: Size of image data
  * @param[out] response: Pointer to fastboot response buffer
  *
  *
  * @data_read None
  * @data_read None
  * @data_updated None
  * @data_updated None
  * @compatibility None
  *
  * @callgraph
  * @design
  */
void fastboot_generic_flash_write(const char *cmd, void *download_buffer,
			      u32 download_bytes, char *response)
{
	if ((strcmp(env_get("fastboot.interface"), "mtd")) == 0)
		fastboot_mtd_flash_write(cmd, download_buffer, download_bytes, response);
	else if((strcmp(env_get("fastboot.interface"), "blk")) == 0)
		fastboot_blk_flash_write(cmd, download_buffer, download_bytes, response);
	else
	 	fastboot_ram_flash_write(cmd, download_buffer, download_bytes, response);
}

 /**
  * @NO{S02E02C14}
  * @ASIL{B}
  * @brief Erase block device for fastboot
  *
  * @param[in] cmd: Named partition to erase
  * @param[out] response: Pointer to fastboot response buffer
  *
  *
  * @data_read None
  * @data_read None
  * @data_updated None
  * @data_updated None
  * @compatibility None
  *
  * @callgraph
  * @design
  */
void fastboot_generic_erase(const char *cmd, char *response)
{
	if ((strcmp(env_get("fastboot.interface"), "mtd"))==0)
		fastboot_mtd_erase(cmd, response);
	else if ((strcmp(env_get("fastboot.interface"), "blk"))==0)
		fastboot_blk_erase(cmd, response);
	else
		fastboot_ram_erase(cmd, response);
}

static int32_t check_raw_crc(const char *raw_crc)
{
	int32_t i;

	for (i = 0; i < strlen(raw_crc); i++) {
		if ((raw_crc[i] >= '0' && raw_crc [i] <= '9') || \
				(raw_crc[i] >= 'a' && raw_crc [i] <= 'f') || \
				(raw_crc[i] >= 'A' && raw_crc [i] <= 'F'))
			continue;
		else
			return -EINVAL;
	}

	return 0;
}

/**
  * @NO{S02E02C15}
  * @ASIL{B}
  * @brief Update OEM crc data
  *
  * @param[in] cmd: store the crc-32 data
  * @param[out] response: Pointer to fastboot response buffer
  *
  *
  * @data_read None
  * @data_read None
  * @data_updated None
  * @data_updated None
  * @compatibility None
  *
  * @callgraph
  * @design
  */
void fastboot_generic_oem_crc(const char *cmd, char *response)
{
	char raw_crc[10];

	printf("%s: updating CRC\n", __func__);
	snprintf(raw_crc, sizeof(raw_crc), "%s", cmd);
	if (check_raw_crc(raw_crc)) {
		fastboot_fail("Received invalid oem crc data", response);
		return;
	}

	if (env_set("fastboot.crc32", raw_crc)) {
		fastboot_fail("Cannot setup crc data", response);
		return;
	}
	if (env_set_hex("fastboot.crc_status", 1)) {
		fastboot_fail("Update crc status failed", response);
		return;
	}
	printf("........ success\n");
	fastboot_okay(NULL, response);
}

static int32_t check_oem_interface(char *oem_interface)
{
   const char interface_mtd[] = "mtd";
   const char interface_block[] = "blk";
   const char interface_ram[] = "ram";
   if (strncmp(oem_interface, interface_mtd, sizeof(interface_mtd)) \
   		&& strncmp(oem_interface, interface_block, sizeof(interface_block)) \
		&& strncmp(oem_interface, interface_ram, sizeof(interface_ram)))
       return -EINVAL;

   return 0;
}

void fastboot_generic_oem_set_interface(const char *cmd, char *response)
{
   char interface[8];

	snprintf(interface, sizeof(interface), "%s", cmd);
	if (check_oem_interface(interface)) {
		fastboot_fail("Received invalid interface cmd", response);
		return;
	}
	if (env_set("fastboot.interface", interface)) {
		fastboot_fail("Cannot setup fastboot interface", response);
		return;
	}

	printf("........ success\n");
	fastboot_okay(NULL, response);
}

void fastboot_generic_oem_run_command(const char *cmd, char *response)
{
	int32_t ret = 0;
	char runcmd[128];

	snprintf(runcmd, sizeof(runcmd), "%s", cmd);
	printf("fastboot_generic_oem_run_command: run command [%s]\n", runcmd);

	ret = run_command(runcmd, 0);
	if (ret) {
		fastboot_fail("error run command\n", response);
		return;
	}

	printf("........ success\n");
	fastboot_okay(NULL, response);
}

ulong fastboot_generic_fetch(const char *partition, void *download_buffer, ulong read_size, char *response)
{
	if ((strcmp(env_get("fastboot.interface"), "mtd"))==0)
		return fastboot_mtd_fetch(partition, download_buffer, read_size, response);
	else
		return fastboot_blk_fetch(partition, download_buffer, read_size, response);
}
