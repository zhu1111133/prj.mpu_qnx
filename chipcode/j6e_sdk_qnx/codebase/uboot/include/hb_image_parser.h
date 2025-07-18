/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * Copyright (C) 2024 Horizon.ai, Inc.
 *
 * Author:
 * Shaobo Zhu <shaobo.zhu@horizon.ai>
 */

#ifndef __MACH_J6_IMAGE_PARSER_H__
#define __MACH_J6_IMAGE_PARSER_H__

#include <common.h>
#include <linux/sizes.h>

#include <hb_info.h>

#define HB_HEAD_SIZE_V3    (SZ_512 + SZ_64)
#define HB_HEAD_SIZE_V4		(SZ_4K)
#define RSA_SIGN_SIZE   512
#define SHA_256_SIZE    32
/*
 * Hobot image header layout
 */
typedef struct {
	uint8_t         signature_i[RSA_SIGN_SIZE];
	uint32_t        magic; /* HBOT */
	uint32_t        image_load_addr;
	uint32_t        image_len;
	uint32_t        antirollback_version;
	uint32_t        fmt_ver;
	uint32_t        spl_antirollback_version;
	uint32_t        sign_type;
} hb_img_hdr_base;

typedef struct {
	uint8_t         signature_i[RSA_SIGN_SIZE];
	uint32_t        magic; /* HBOT */
	uint32_t        image_load_addr;
	uint32_t        image_len;
	uint32_t        antirollback_version;
	uint32_t        fmt_ver;
	uint32_t        spl_antirollback_version;
	uint32_t        sign_type;
	uint8_t         reserve[HB_HEAD_SIZE_V3 - RSA_SIGN_SIZE - 28];
} hb_img_hdr_t_v3;

typedef struct {
	uint8_t         signature_i[RSA_SIGN_SIZE];
	uint32_t        magic; /* HBOT */
	uint32_t        image_load_addr;
	uint32_t        image_len;
	uint32_t        antirollback_version;
	uint32_t        fmt_ver;
	uint32_t        spl_antirollback_version;
	uint32_t        sign_type;
	uint8_t         bl31_sha256_d[SHA_256_SIZE];
	uint8_t         optee_sha256_d[SHA_256_SIZE];
	uint8_t         uboot_sha256_d[SHA_256_SIZE];
	uint8_t         reserve[HB_HEAD_SIZE_V4 - RSA_SIGN_SIZE - 28 - SHA_256_SIZE * 3];
} hb_img_hdr_t_v4;

/*
 * Hobot image parse result
 */
struct hb_img_load_info_t{
	uint8_t         *p_sign_i;
	uint8_t         digest_i[SHA_256_SIZE];
	uint32_t		hash_strat_addr;
	uint32_t        hashed_len;
	uint32_t        image_load_addr;
	uint32_t        image_len;
	uint32_t        antirollback_version;
	uint32_t        fmt_ver;
	uint32_t        spl_antirollback_version;
	uint32_t        sign_type;
};

#define HB_SEC_USE_DER_FMT(info) ((info)->fmt_ver >= 1)

int32_t hb_image_parse(hbot_img_t img_type, uintptr_t src_addr, struct hb_img_load_info_t *info);

#endif  /* __MACH_J6_IMAGE_PARSER_H__*/
