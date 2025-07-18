/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Horizon Robotics Sigiriya SPL DFU
 *
 * Copyright 2023 Horizon Robotics, Inc.
 *
 */
#include <env.h>
#include <spl.h>
#include <linux/compiler.h>
#include <watchdog.h>
#include <console.h>
#include <g_dnl.h>
#include <usb.h>
#include <dfu.h>
#include <config.h>
#include <hb_info.h>
#include <spl_hb.h>
#include <linux/delay.h>
#include <hb_image_parser.h>
#include <hb_sec_boot.h>


int hb_dfu_load_image(struct spl_image_info *spl_image, struct spl_boot_device *bootdev)
{
    int ret;
    uint32_t i;
    struct dfu_entity *dfu;

    struct hb_img_load_info_t hb_img_info;
    char dfu_num[8];
    char dfu_buf[128];
    void *img_reloc_addr;
    hb_img_hdr_t_v3 *header_v3;
    hb_img_hdr_t_v4 *header_v4;

    printf("%s\n", __func__);

    (void)hb_get_boot_device();
    ret = dfu_alt_init(4, &dfu);
    if (ret != 0) {
        pr_err("dfu alt init failed\n");
        return ret;
    }
    for(i = 0; i < HB_IMAGES_LIST_NUM; i++) {
        snprintf(dfu_num, sizeof(dfu_num), "%d", i);
        snprintf(dfu_buf, sizeof(dfu_buf), "%s ram 0x%lx 0x%x",
                hb_images_list[i].name,
                (uintptr_t)hb_images_list[i].exec_addr, hb_images_list[i].max_size);
        debug("dfu_num %s, dfu_buf %s\n", dfu_num, dfu_buf);
        dfu_alt_add(dfu, "ram", dfu_num, dfu_buf);
    }

    g_dnl_set_serialnumber("J6M EVM V1.0");
    g_dnl_set_product("J6E SPL DFU");

    printf("Run SPL DFU, Ctrl+C to exit ...\n");
    run_usb_dnl_gadget(0, "usb_dnl_dfu");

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
    return 0;
}

SPL_LOAD_IMAGE_METHOD("DFU", 0, BOOT_DEVICE_DFU, hb_dfu_load_image);
