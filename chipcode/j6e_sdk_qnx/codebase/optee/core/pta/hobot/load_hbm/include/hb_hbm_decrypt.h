/*
 * Copyright (c) 2019-2020, Horizon AI Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _HB_HBM_DECRYPT__
#define _HB_HBM_DECRYPT__

#include <stdint.h>
#include <tee_api_types.h>
#include "hb_hbm_parser.h"

#define TEE_SHA256_HASH_SIZE	(32u)
#define TEE_RSA2048_SIG_SIZE	(256)
#define AES128_KEYLEN			(16)
#define AES128_IVLEN			(16)
#define AES128_CBC_ALAIGN		(16)

#define RSA2048_KEYLEN			(256)
#define RSA2048_KEYBITS			(2048)

TEE_Result efuse_bank_read(uint32_t chip, uint32_t bank_num, uint32_t *value);
TEE_Result hb_verify_bpu_sign(struct bpu_load_info *auth_info);
TEE_Result hb_verify_bpu_hbm(struct bpu_load_info *auth_info);
TEE_Result hb_decrypt_bpu_img(struct bpu_load_info *auth_info);

#endif /*_HB_HBM_FIREWALL__*/




