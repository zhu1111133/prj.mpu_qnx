/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2020 Horizon.ai, Inc.
 *
 * Author:
 * Shaobo Zhu <shaobo.zhu@horizon.ai>
 */

#ifndef __MACH_SEC_BOOT_H__
#define __MACH_SEC_BOOT_H__

#include <common.h>
#include <hb_image_parser.h>

#define AVB_COMPILATION
int hb_image_auth(uintptr_t img_addr, struct hb_img_load_info_t *info);


#ifdef CONFIG_HB_SEC_ENHANCE
int hb_protect_code_region_by_fw(uint32_t fw_base, uint64_t base, uint64_t size, uint32_t *index, uint32_t set);
int hb_spl_early_prepare_boot(void);
int hb_spl_board_prep_uboot(void);
int hb_board_prep_os(void);
int hb_uboot_early_prepare_boot(void);
#endif

#endif  /* __MACH_SEC_BOOT_H__*/
