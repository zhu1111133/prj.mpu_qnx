/*
 * Copyright (c) 2019-2020, Horizon AI Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <common.h>
#include <dm.h>
#include <spl.h>
#include <asm/io.h>
#include <hexdump.h>

#include <hb_info.h>
#include <hb_image_parser.h>
#include <hb_sec_boot.h>
#include <hash.h>
#include <../../lib/libavb/libavb.h>
#include <../../lib/libavb/avb_sha.h>
#include <../../lib/libavb/avb_rsa.h>
#include <bootstage.h>
#include <spl_hb.h>
#include <u-boot/sha256.h>
/* avb public key -- selected per-project at build time.
 * KMS OFF: all projects share kms_off_spl.h (SPL stage key; differs from U-Boot stage).
 * KMS ON:  per-project key in avb_keys/<project>/avb_root_pub_kms.h.
 *          build.sh derives the project from RB_CUSTOMER_NAME (e.g. ppj_fvg4)
 *          and passes -DKMS_PROJECT_<PROJECT> via KCFLAGS.
 *          (No CONFIG_ prefix -- avoids U-Boot Kconfig enforcement.)
 */
#ifdef PART_BUILD_WITH_KMS_KEYS
#  if defined(KMS_PROJECT_PPJ_FVG4)
#    include <avb_keys/ppj_fvg4/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_GHAC)
#    include <avb_keys/cpj_ghac/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_MSIL)
#    include <avb_keys/cpj_msil/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_NISSAN)
#    include <avb_keys/cpj_nissan/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_ISUZU)
#    include <avb_keys/cpj_isuzu/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_JETOUR)
#    include <avb_keys/cpj_jetour/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_CHERY)
#    include <avb_keys/cpj_chery/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_GWM)
#    include <avb_keys/cpj_gwm/avb_root_pub_kms.h>
#  elif defined(KMS_PROJECT_CPJ_BYD)
#    include <avb_keys/cpj_byd/avb_root_pub_kms.h>
#  else
#    error "KMS ON: No AVB public key configured. Set RB_CUSTOMER_NAME (e.g. ppj_fvg4) and ensure build.sh passes -DKMS_PROJECT_<PROJECT>."

#  endif
#else
#  include <avb_keys/kms_off_spl.h>
#endif /* PART_BUILD_WITH_KMS_KEYS */


static uint8_t bl31_sha256_post[SHA256_SUM_LEN] = {0};
static uint8_t optee_sha256_post[SHA256_SUM_LEN] = {0};
static uint8_t uboot_sha256_post[SHA256_SUM_LEN] = {0};

/*****************************************************************************
 Secure Boot Verify Flow
 *****************************************************************************/
/*
    +---------------------------+-----
    +        	sign	        + 256B
    +---------------------------+ ----
    +        Header Info        +
    +---------------------------+ ---- 4K
    +                           +
    +           Image           +
    +                           +
    +---------------------------+ ----
*/

static int hb_auth_post_hash(uintptr_t img_addr, struct hb_img_load_info_t *info)
{
	hb_img_hdr_base *header = (hb_img_hdr_base *)img_addr;
	sha256_context hash256_text;
	u8 hash_256_output[SHA256_SUM_LEN];
	uint8_t* computed_hash;

	if (header == NULL)
		return -1;

	sha256_starts(&hash256_text);
	sha256_update(&hash256_text, (uint8_t *)((uintptr_t)info->hash_strat_addr - RSA_SIGN_SIZE), info->hashed_len + RSA_SIGN_SIZE);
	sha256_finish(&hash256_text, hash_256_output);
	computed_hash = hash_256_output;

	if (header->magic == BL31_MAGIC)
		return memcmp(computed_hash, bl31_sha256_post, SHA256_SUM_LEN);
	if (header->magic == OPTEE_MAGIC)
		return memcmp(computed_hash, optee_sha256_post, SHA256_SUM_LEN);
	if (header->magic == UBOOT_MAGIC)
		return memcmp(computed_hash, uboot_sha256_post, SHA256_SUM_LEN);

	return -1;
}

static int scomp_auth_hb_img(uintptr_t img_addr, struct hb_img_load_info_t *info)
{
	// AvbSHA256Ctx sha256_ctx;
	sha256_context hash256_text;
	u8 hash_256_output[SHA256_SUM_LEN];
  	uint8_t* computed_hash;
	int verification_result;
	const AvbAlgorithmData *algo_padding;

	/* AVB_ALGORITHM_TYPE_SHA256_RSA4096 */
	algo_padding = avb_get_algorithm_data(AVB_ALGORITHM_TYPE_SHA256_RSA4096);

	// avb_sha256_init(&sha256_ctx);
	// avb_sha256_update(
	// 	&sha256_ctx, (uint8_t *)(uintptr_t)info->hash_strat_addr, info->hashed_len);
	// computed_hash = avb_sha256_final(&sha256_ctx);

	sha256_starts(&hash256_text);
	sha256_update(&hash256_text, (uint8_t *)(uintptr_t)info->hash_strat_addr, info->hashed_len);
	sha256_finish(&hash256_text, hash_256_output);
	computed_hash = hash_256_output;

	debug("hash_strat_addr %p hashed_len %d\n",
		(uint8_t *)(uintptr_t)info->hash_strat_addr, info->hashed_len);
	debug("avb_root_pub %p\n", avb_root_pub);
	debug("info->p_sign_i %p\n", info->p_sign_i);
	debug("computed_hash %p\n", computed_hash);
	debug("algo_padding->padding %p\n", algo_padding->padding);

	verification_result = avb_rsa_verify(avb_root_pub, sizeof(avb_root_pub),
										info->p_sign_i, RSA_SIGN_SIZE,
										computed_hash, algo_padding->hash_len,
										algo_padding->padding, algo_padding->padding_len);
	if (verification_result == 0) {
		printf("rsa verify failed\n");
		return -EIO;
	}
	printf("rsa verify succesd\n");
	return 0;
}

static void hb_update_post_hash(uintptr_t img_addr)
{
	hb_img_hdr_t_v4 *header = (hb_img_hdr_t_v4 *)img_addr;
	if (header == NULL)
		return;
	if (header->magic == BL31_CONF_MAGIC && header->fmt_ver == 4) {
		printf("update hb post hash\n");
		memcpy(bl31_sha256_post, header->bl31_sha256_d, SHA256_SUM_LEN);
		memcpy(optee_sha256_post, header->optee_sha256_d, SHA256_SUM_LEN);
		memcpy(uboot_sha256_post, header->uboot_sha256_d, SHA256_SUM_LEN);
	}
	return;
}

int hb_image_auth(uintptr_t img_addr, struct hb_img_load_info_t *info)
{
	int err = 0;

	if (hb_check_secure_flags()) {
		if (info->antirollback_version < hb_antirollbackversion_get()) {
			printf("Image version check failed, %d < %d\n",
				info->antirollback_version, hb_antirollbackversion_get());
			return -EIO;
		}

		if (hb_auth_post_hash(img_addr, info) == 0) {
			printf("hb_auth_post succeed\n");
			return 0;
		}

		err = scomp_auth_hb_img(img_addr, info);
		if (err != 0) {
			return err;
		}
		hb_update_post_hash(img_addr);
	}

	return err;
}

