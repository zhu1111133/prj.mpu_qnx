/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Hobot SPL CAN Serial Boot Support
 *
 * Copyright 2025 Horizon Robotics, Inc.
 *
 */
#include <common.h>
#include <spl.h>
#include <image.h>
#include <asm/io.h>
#include <cpu_func.h>
#include <stdio.h>
#include <spl_hb.h>
#include <hb_image_parser.h>
#include <hb_sec_boot.h>

static void hb_relocate_img(void)
{
	printf("%s\n", __func__);
	/* from asild to transist */
	memcpy((void *)MAIN_IMG_TRANSIST_ADDR, (const void *)((BL31_DTB_ADDR) / 2), MAIN_IMG_MAX_SIZE);
	/* from transist to target */
	memcpy((void *)BL31_DTB_ADDR, (const void *)MAIN_IMG_TRANSIST_ADDR, MAIN_IMG_MAX_SIZE);

	/* from asild to transist */
	memcpy((void *)MAIN_IMG_TRANSIST_ADDR, (const void *)((BL31_IMAGE_ADDR) / 2), MAIN_IMG_MAX_SIZE);
	/* from transist to target */
	memcpy((void *)BL31_IMAGE_ADDR, (const void *)MAIN_IMG_TRANSIST_ADDR, MAIN_IMG_MAX_SIZE);

	/* from asild to transist */
	memcpy((void *)MAIN_IMG_TRANSIST_ADDR, (const void *)((UBOOT_IMAGE_ADDR) / 2), MAIN_IMG_MAX_SIZE);
	/* from transist to target */
	memcpy((void *)UBOOT_IMAGE_ADDR, (const void *)MAIN_IMG_TRANSIST_ADDR, MAIN_IMG_MAX_SIZE);
}

static int hb_can_load_image(struct spl_image_info *spl_image, struct spl_boot_device *bootdev)
{
	int i;
	int ret = 0;
	struct hb_img_load_info_t hb_img_info;
	void *img_reloc_addr;
	hb_img_hdr_t_v3 *header_v3;
	hb_img_hdr_t_v4 *header_v4;

	(void)hb_get_boot_device();
	hb_relocate_img();

	if (hb_check_secure_flags()) {
		for(i = 0; i < HB_IMAGES_LIST_NUM; i++) {
			ret = hb_image_parse(hb_images_list[i].img_type, (uintptr_t)hb_images_list[i].exec_addr, &hb_img_info);
			if (ret) {
				printf("image header error\n");
				return ret;
			}
			if (hb_img_info.fmt_ver == 4) {
				img_reloc_addr = hb_images_list[i].exec_addr - HB_HEAD_SIZE_V4;
				memcpy(img_reloc_addr, hb_images_list[i].exec_addr, hb_img_info.image_len + HB_HEAD_SIZE_V4);
				header_v4 = (hb_img_hdr_t_v4 *)img_reloc_addr;
				hb_img_info.p_sign_i = header_v4->signature_i;
			} else {
				img_reloc_addr = hb_images_list[i].exec_addr - HB_HEAD_SIZE_V3;
				memcpy(img_reloc_addr, hb_images_list[i].exec_addr, hb_img_info.image_len + HB_HEAD_SIZE_V3);
				header_v3 = (hb_img_hdr_t_v3 *)img_reloc_addr;
				hb_img_info.p_sign_i = header_v3->signature_i;
			}
			ret = hb_image_auth((uintptr_t)img_reloc_addr, &hb_img_info);
			if (ret) {
				printf("image auth failed\n");
				return ret;
			}
		}
	}

	return ret;
}

SPL_LOAD_IMAGE_METHOD("CAN", 0, BOOT_DEVICE_HB_CAN, hb_can_load_image);
