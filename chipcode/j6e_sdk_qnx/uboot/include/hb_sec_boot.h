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

#endif  /* __MACH_SEC_BOOT_H__*/
