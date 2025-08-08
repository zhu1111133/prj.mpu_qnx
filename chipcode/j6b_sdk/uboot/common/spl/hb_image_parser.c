/*
 * Copyright (c) 2019-2020, Horizon AI Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#define DEBUG
#include <common.h>
#include <log.h>
#include <dm.h>
#include <spl.h>
#include <asm/io.h>

#include <hb_info.h>
#include <spl_hb.h>
#include <hb_image_parser.h>

__weak int hb_image_setup_custom_bl31(void)
{
	return 0;
}

static int32_t hb_image_get_fmt_version(hbot_img_t img_type, uintptr_t src_addr)
{
	hb_img_hdr_base *header = (hb_img_hdr_base *)src_addr;
	if (header == NULL)
		return -EIO;
	if (header->magic != hb_images_list[img_type].magic) {
		printf("error magic %x != %x \n", header->magic, hb_images_list[img_type].magic);
		return -ENOENT;
	}
	printf("fmt_ver %x\n",header->fmt_ver);

	return header->fmt_ver;
}

static int32_t hb_image_parse_v3(hbot_img_t img_type, uintptr_t src_addr, struct hb_img_load_info_t *info)
{
	hb_img_hdr_t_v3 *header = (hb_img_hdr_t_v3 *)src_addr;
	if (header == NULL)
		return -EIO;
	if (header->magic != hb_images_list[img_type].magic) {
		printf("error magic %x != %x \n", header->magic, hb_images_list[img_type].magic);
		return -ENOENT;
	}
	debug("src_addr %x\n", (uint32_t)src_addr);
	debug("load_addr %x len %x\n",header->image_load_addr, header->image_len);
	debug("magic %x\n",header->magic);
	memset(info->digest_i, 0, SHA_256_SIZE);
	info->image_load_addr = header->image_load_addr;
	info->image_len       = header->image_len;
	info->antirollback_version = header->antirollback_version;
	info->hashed_len =  sizeof(hb_img_hdr_t_v3) + header->image_len - RSA_SIGN_SIZE;
	info->hash_strat_addr = header->image_load_addr - sizeof(hb_img_hdr_t_v3) + RSA_SIGN_SIZE;
	info->fmt_ver = header->fmt_ver;
	info->spl_antirollback_version = header->spl_antirollback_version;
	info->sign_type = header->sign_type;

	return 0;
}

static int32_t hb_image_parse_v4(hbot_img_t img_type, uintptr_t src_addr, struct hb_img_load_info_t *info)
{
	hb_img_hdr_t_v4 *header = (hb_img_hdr_t_v4 *)src_addr;
	if (header == NULL)
		return -EIO;
	if (header->magic != hb_images_list[img_type].magic) {
		printf("error magic %x != %x \n", header->magic, hb_images_list[img_type].magic);
		return -ENOENT;
	}
	debug("src_addr %x\n", (uint32_t)src_addr);
	debug("load_addr %x len %x\n",header->image_load_addr, header->image_len);
	debug("magic %x\n",header->magic);
	memset(info->digest_i, 0, SHA_256_SIZE);
	info->image_load_addr = header->image_load_addr;
	info->image_len       = header->image_len;
	info->antirollback_version = header->antirollback_version;
	info->hashed_len =  sizeof(hb_img_hdr_t_v4) + header->image_len - RSA_SIGN_SIZE;
	info->hash_strat_addr = header->image_load_addr - sizeof(hb_img_hdr_t_v4) + RSA_SIGN_SIZE;
	info->fmt_ver = header->fmt_ver;
	info->spl_antirollback_version = header->spl_antirollback_version;
	info->sign_type = header->sign_type;

	return 0;
}

int32_t hb_image_parse(hbot_img_t img_type, uintptr_t src_addr, struct hb_img_load_info_t *info)
{
	int32_t fmt_ver;

	fmt_ver = hb_image_get_fmt_version(img_type, src_addr);
	if (fmt_ver == 4)
		return hb_image_parse_v4(img_type, src_addr, info);
	else
		return hb_image_parse_v3(img_type, src_addr, info);
}

