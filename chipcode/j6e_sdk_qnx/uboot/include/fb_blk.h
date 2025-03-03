
/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2023 Horizon Robotics Co,. ltd.
 */

#ifndef _FB_BLK_H_
#define _FB_BLK_H_

#include <blk.h>
#include <part.h>

int fastboot_blk_get_part_info(const char *part_name, struct blk_desc **dev_desc,
			       struct disk_partition *part_info, char *response);
void fastboot_blk_flash_write(const char *cmd, void *download_buffer, u32 download_bytes, char *response);
void fastboot_blk_erase(const char *cmd, char *response);
ulong fastboot_blk_fetch(const char *partition, void *download_buffer, ulong read_size, char *response);
#endif
