/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Hobot SPL MODEM Support
 *
 * Copyright 2023 Horizon Robotics, Inc.
 *
 */
#include <common.h>
#include <spl.h>
#include <image.h>
#include <asm/io.h>
#include <cpu_func.h>
#include <stdio.h>
#include <xyzModem.h>
#include <spl_hb.h>
#include <hb_image_parser.h>
#include <hb_sec_boot.h>
#include <asm/cache.h>

DECLARE_GLOBAL_DATA_PTR;

static int getcxmodem(void) {
	if (tstc())
		return (getchar());
	return -1;
}

#define BUF_SIZE 1024
static int spl_xmodem_load_image_one(const char *image_name, ulong addr)
{
    int size = 0;
    int err;
    int res;
    int ret;
    connection_info_t info;
    char buf[BUF_SIZE];
#ifdef CONFIG_HOBOT_J6B
    ulong raw_addr = addr;
#endif

    printf("loading %s images to 0x%08lx\n", image_name, addr);

    memset(&info, 0, sizeof(info));
    info.mode = xyzModem_xmodem;
    ret = xyzModem_stream_open(&info, &err);
    if (ret) {
        printf("spl: xmodem err - %s\n", xyzModem_error(err));
        return ret;
    }

    while ((res = xyzModem_stream_read(buf, BUF_SIZE, &err)) > 0) {
        memcpy((void *)addr, buf, res);
        size += res;
        addr += res;
    }

    xyzModem_stream_close(&err);
    xyzModem_stream_terminate(false, &getcxmodem);

    printf("Loaded %d bytes\n", size);
    if (size <= 0)
		return -1;

#ifdef CONFIG_HOBOT_J6B
	if (dcache_status())
		flush_cache(raw_addr, ALIGN(size, ARCH_DMA_MINALIGN));
#endif

    return 0;
}

static int hb_modem_load_image(struct spl_image_info *spl_image, struct spl_boot_device *bootdev)
{
	int i;
	int ret = 0;
	int console_record = gd->flags & GD_FLG_RECORD;
	struct hb_img_load_info_t hb_img_info;
    void *img_reloc_addr;
    hb_img_hdr_t_v3 *header_v3;
    hb_img_hdr_t_v4 *header_v4;

	(void)hb_get_boot_device();
	icache_enable();
	if (console_record)
		gd->flags &= ~GD_FLG_RECORD;
    for(i = 0; i < HB_IMAGES_LIST_NUM; i++) {
		ret = spl_xmodem_load_image_one(hb_images_list[i].name, (uintptr_t)hb_images_list[i].exec_addr);
		if (ret)
			break;
    }
	if (console_record)
		gd->flags |= GD_FLG_RECORD;
	icache_disable();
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

SPL_LOAD_IMAGE_METHOD("UART", 0, BOOT_DEVICE_UART, hb_modem_load_image);
