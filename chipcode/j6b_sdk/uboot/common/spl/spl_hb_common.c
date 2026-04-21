// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2020 Horizon.AI
 *
 * Auther: zhaohui.shi@horizon.ai
 *
 */
#define DEBUG
#include <common.h>
#include <log.h>
#include <spl.h>
#include <memalign.h>
#include <hb_info.h>
#include <mmc.h>
#include <spl_hb.h>
#include <part.h>
#include <hb_image_parser.h>
#include <hb_sec_boot.h>
#include <bootstage.h>
#include <asm/io.h>

#ifndef CONFIG_SPL_ENV_SUPPORT
char *env_get(const char *name)
{
	return NULL;
}
#endif

hb_image_type hb_images_list[HB_IMAGES_LIST_NUM] = {
    {
		.img_type = IMG_TYPE_BL31_CONF,
		.name = BL31_CONF_PART_NAME,
		.exec_addr = (void *)BL31_DTB_ADDR,
		.max_size = (1024 * 1024),
        .magic = BL31_CONF_MAGIC,
	},
	{
		.img_type = IMG_TYPE_BL31,
		.name = BL31_PART_NAME,
		.exec_addr = (void *)BL31_IMAGE_ADDR,
		.max_size = (2 * 1024 * 1024),
        .magic = BL31_MAGIC,
	},
    {
		.img_type = IMG_TYPE_OPTEE,
		.name = OPTEE_PART_NAME,
		.exec_addr = (void *)OPTEE_IMAGE_ADDR,
		.max_size = (2 * 1024 * 1024),
        .magic = OPTEE_MAGIC,
	},
	{
		.img_type = IMG_TYPE_UBOOT,
		.name = UBOOT_PART_NAME,
		.exec_addr = (void *)UBOOT_IMAGE_ADDR,
		.max_size = (2 * 1024 * 1024),
        .magic = UBOOT_MAGIC,

	}
};

static int hb_images_list_len = ARRAY_SIZE(hb_images_list);

static int hb_img_type2idx(hbot_img_t type)
{
	int i;

	for (i = 0; i < hb_images_list_len; i ++) {
		if (hb_images_list[i].img_type == type) {
			return i;
		}
	}

	return -EINVAL;
}

static char * slot_num_to_str(int slot)
{
    switch(slot) {
        case 0:
            return "a";
        case 1:
            return "b";
        default:
            return NULL;
    }
}

#ifdef CONFIG_HOBOT_INVALID_RUNTIME_SLOT_ON
static void hb_increase_acore_bootcount(void)
{
	/* increase aon acore boot count in secure flash boot */
	printf("increase aon acore boot count!!!\n");
	writel((readl(0x23200038)+1), 0x23200038);
}
#endif

extern int hb_blk_load_image(struct spl_image_info *spl_image,
		struct spl_boot_device *bootdev);

int hb_load_image(hbot_img_t type, struct spl_boot_device *bootdev,
                struct blk_desc *block_dev, int slot)
{
    int32_t ret = 0, index = 0;
    struct disk_partition part_info;
    struct hb_io_info io_info;
    struct spl_image_info spl_image;
    struct hb_img_load_info_t hb_img_info;
    char part_name[32] = "";
    void *img_reloc_addr;
    hb_img_hdr_t_v3 *header_v3;
    hb_img_hdr_t_v4 *header_v4;

    /* get image information by image type */
    index = hb_img_type2idx(type);
    if (index < 0 || index >= HB_IMAGES_LIST_NUM) {
        printf("error image type index = %d\n", index);
        return -EIO;
    }
    bootstage_mark_name(BOOTSTAGE_ID_ALLOC, hb_images_list[index].name);
    if(slot < 2) {
        snprintf(part_name, sizeof(part_name), "%s_%s", hb_images_list[index].name, slot_num_to_str(slot));
    } else if (slot == 2) {
        snprintf(part_name, sizeof(part_name), "%s", hb_images_list[index].name);
    }
    debug("%s load partition name %s \n", __func__, part_name);

    /* get part information by partition name */
    ret = part_get_info_by_name(block_dev, part_name, &part_info);
    if (ret < 0) {
        printf("get partition %s failed ret = %d\n", part_name, ret);
    }
    debug("%s partition start %p size %d\n", __func__, (void *)part_info.start, (int32_t)part_info.size);

    debug("part_info.blksz = %lx \n",part_info.blksz);
    /* load image to IMAGE_ADDR for parse image header */
    io_info.img_type = type;
    io_info.address = part_info.start * part_info.blksz;
    io_info.buffer = hb_images_list[index].exec_addr;
    io_info.name = part_name;
    io_info.size =  SZ_4K;  /* read 4K for image header alian to HB_HEAD_SIZE */
    io_info.write = 0;
    spl_image.arg = &io_info;
    ret = hb_blk_load_image(&spl_image, bootdev);
    if (ret) {
        printf("load image [%s] header failed\n", part_name);
        return ret;
    }
    ret = hb_image_parse(type, (uintptr_t)io_info.buffer, &hb_img_info);
    if (ret) {
        printf("image header error\n");
#ifdef CONFIG_HOBOT_INVALID_RUNTIME_SLOT_ON
        hb_increase_acore_bootcount();
#endif
        return ret;
    }

    /* load code to header execution address */
    io_info.address = part_info.start * part_info.blksz;
	if (hb_img_info.fmt_ver == 4) {
		io_info.size = ALIGN(hb_img_info.image_len + sizeof(hb_img_hdr_t_v4), part_info.blksz);
		io_info.buffer = hb_images_list[index].exec_addr - HB_HEAD_SIZE_V4;
	} else {
		io_info.size = ALIGN(hb_img_info.image_len + sizeof(hb_img_hdr_t_v3), part_info.blksz);
		io_info.buffer = hb_images_list[index].exec_addr - HB_HEAD_SIZE_V3;
	}
    ret = hb_blk_load_image(&spl_image, bootdev);
    if (ret) {
        printf("load image [%s] failed\n", part_name);
        return ret;
    }

	if (hb_img_info.fmt_ver == 4) {
		img_reloc_addr = hb_images_list[index].exec_addr - HB_HEAD_SIZE_V4;
		header_v4 = (hb_img_hdr_t_v4 *)img_reloc_addr;
		hb_img_info.p_sign_i = header_v4->signature_i;
	} else {
		img_reloc_addr = hb_images_list[index].exec_addr - HB_HEAD_SIZE_V3;
		header_v3 = (hb_img_hdr_t_v3 *)img_reloc_addr;
		hb_img_info.p_sign_i = header_v3->signature_i;
	}
    bootstage_mark_name(BOOTSTAGE_ID_ALLOC, "-> load");
    ret = hb_image_auth((uintptr_t)io_info.buffer, &hb_img_info);
    if (ret) {
        printf("image auth [%s] failed\n", part_name);
#ifdef CONFIG_HOBOT_INVALID_RUNTIME_SLOT_ON
        hb_increase_acore_bootcount();
#endif
        return ret;
    }
    bootstage_mark_name(BOOTSTAGE_ID_ALLOC, "-> check");
    return 0;
}
