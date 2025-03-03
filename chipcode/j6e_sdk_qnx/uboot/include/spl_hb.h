/**
 * @brief Other Requied file comments should be included
 *
 * @file spl_hb.h
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef SPL_HB_H
#define SPL_HB_H

#include <config.h>
#include <common.h>
#include <spl.h>
#include <hb_info.h>

#define BL31_CONF_PART_NAME "acore_cfg"
#define BL31_PART_NAME "bl31"
#define OPTEE_PART_NAME "optee"
#define UBOOT_PART_NAME "uboot"

#define BL31_CONF_MAGIC	0x47464341 // "ACFG"
#define BL31_MAGIC 		0x31334c42 // "BL31"
#define OPTEE_MAGIC		0x32334c42 // "BL32"
#define UBOOT_MAGIC		0x33334c42 // "BL33"

#define HB_IMAGES_LIST_NUM 4
/**
 * @struct bh_io_info
 * @brief Define the descriptor of common buffer.
 */
struct hb_io_info {
	hbot_img_t img_type; 	/**< img_type. */
	uintptr_t address; 		/**< source addr, like part addr. */
	void *buffer; 			/**< load image buffer, like dest addr. */
	char *name; 			/**< image name. */
	size_t size;			/**< image size. */
	bool write; 			/**< read 0 or write 1.*/
};

typedef struct {
	hbot_img_t img_type;
	char *name;
	/* max slot = (size - address) / sizeof(uint32_t) */
	uint16_t address; /* offset in hb_info_hdr */
	uint16_t size;
	uint16_t offset; /* offset in partition */
	void *exec_addr;
	unsigned int max_size;
	uint32_t magic;
} hb_image_type;

extern hb_image_type hb_images_list[HB_IMAGES_LIST_NUM];

int hb_load_image(hbot_img_t type, struct spl_boot_device *bootdev,
                struct blk_desc *block_dev, int slot);
#endif
