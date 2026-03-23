// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2020 Horizon.ai all rights reserved.
 *
 * Author: Zhaohui Shi <zhaohui.shi@horizon.ai>
 */

#define DEBUG
#include <config.h>
#include <common.h>
#include <dm.h>
#include <spl.h>
#include <linux/compiler.h>
#include <errno.h>
#include <asm/u-boot.h>
#include <mmc.h>
#include <blk.h>
#include <image.h>
#include <hexdump.h>
#include <asm/io.h>
#include <log.h>
#include <scsi.h>
#include "hb_info.h"
#include "spl_hb.h"
#include <bootstage.h>

static int get_mmc_blk_desc(struct blk_desc **block_dev,
			struct spl_boot_device *bootdev)
{
#if CONFIG_IS_ENABLED(DM_MMC)
	int ret;
	struct udevice *dev;
	struct mmc *mmc;
	int seq;
	ret = mmc_initialize(gd->bd);
	if (ret) {
		printf("spl: mmc init error: %d\n", ret);
		return ret;
	}
	seq = hb_boot_dev_get();
	if (seq < 0) {
		printf("Invalid boot_dev, seq: %d\n", seq);
		return seq;
	}

	ret = uclass_get_device_by_seq(UCLASS_MMC, seq, &dev);
	if (ret)
		return -ENODEV;

	mmc = mmc_get_mmc_dev(dev);

	ret = mmc_init(mmc);
	if (ret) {
		printf("spl: mmc init failed: %d\n", ret);
		return ret;
	}

	*block_dev = mmc_get_blk_desc(mmc);
	return 0;
#else
	return -ENODEV;
#endif
}
static int get_ufs_blk_desc(struct blk_desc **block_dev,
			struct spl_boot_device *bootdev)
{
	int err = 0;

#if !defined(CONFIG_DM_SCSI) && !defined(CONFIG_AHCI)
	err = init_sata(CONFIG_SPL_SATA_BOOT_DEVICE);
#endif
	if (err) {
#ifdef CONFIG_SPL_LIBCOMMON_SUPPORT
		printf("spl: sata init failed: err - %d\n", err);
#endif
		return err;
	} else {
		/* try to recognize storage devices immediately */
		scsi_scan(false);
		*block_dev = blk_get_devnum_by_type(IF_TYPE_SCSI, 0);
	}
	return 0;
}

static int hb_blk_load_image_raw_sector(struct blk_desc *block_dev,
					struct spl_image_info *spl_image,
					unsigned long address, unsigned long size,
					void *buffer, bool write)
{
	unsigned long count;
	unsigned long sector;
	lbaint_t blkcnt;

	if (block_dev == NULL || spl_image == NULL || buffer == NULL)
		return -EIO;
	if (address % block_dev->blksz != 0)
		return -EINVAL;

	sector = address / block_dev->blksz;
	blkcnt = ALIGN(size, block_dev->blksz) >> block_dev->log2blksz;
	if (write) {
		flush_dcache_range((unsigned long)buffer,
				(unsigned long)buffer + size);
		count = blk_dwrite(block_dev, sector, blkcnt, buffer);
	} else
		count = blk_dread(block_dev, sector, blkcnt, buffer);

	debug("%s:%d %s sector: %08lx, blkcnt: %ld ret: %ld\n",
		__func__, __LINE__, write ? "write" : "read",
		sector, blkcnt, count);

	if (blkcnt == count) {
		spl_image->size = count * block_dev->blksz;
		return 0;
	}

	return -EFAULT;
}

#ifdef CONFIG_HOBOT_J6B
int hb_blk_load_image(struct spl_image_info *spl_image, struct spl_boot_device *bootdev)
{
	static struct blk_desc *block_dev = NULL;
	struct hb_io_info *io_info;
	int ret = 0;
	io_info = spl_image->arg;
	int slot = 0;
	uint32_t hb_if_type = IF_TYPE_UNKNOWN;
	uint32_t trycnt = 1;

	/* called from uboot common code, it's booting os */
	if (NULL == block_dev) {
		switch (hb_get_boot_device()) {
			case PIN_KERNEL_IN_UFS:
				printf("load img from ufs\n");
				hb_if_type = IF_TYPE_SCSI;
				ret = get_ufs_blk_desc(&block_dev, bootdev);
				break;
			case PIN_KERNEL_IN_EMMC:
				hb_if_type = IF_TYPE_MMC;
				printf("load img from emmc\n");
				ret = get_mmc_blk_desc(&block_dev, bootdev);
				break;
			default:
				hb_if_type = IF_TYPE_UNKNOWN;
				printf("load img from unknown\n");
				return -EIO;
				break;
		}
		if (ret || block_dev == NULL) {
			printf("get block desc [%d] failed ret = %d\n", block_dev->if_type, ret);
			return ret;
		}

	}
	bootstage_mark_name(BOOTSTAGE_ID_ALLOC, "blk_dev_init");

	if (!io_info) {
		slot = hb_get_slot();
		if(slot == 2) {
			printf("now is recovery");
			if (hb_if_type == IF_TYPE_MMC)
				blk_select_hwpart_devnum(hb_if_type, block_dev->devnum, 1);
			else if (hb_if_type == IF_TYPE_SCSI)
				block_dev = blk_get_devnum_by_type(IF_TYPE_SCSI, 1);
//				block_dev->devnum = 1;
			else return -EIO;
		}

		if (block_dev == NULL)
			return -EIO;

		debug("block_dev num %d \n", block_dev->devnum);
err_load_acore_cfg:
		hb_check_load_retry(trycnt);
		debug("hb_load_image bl31_CONF\n");
		ret = hb_load_image(IMG_TYPE_BL31_CONF, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type bl31 failed ");
			trycnt++;
			goto err_load_acore_cfg;
		}
		trycnt = 1;
err_load_bl31:
		hb_check_load_retry(trycnt);
		debug("hb_load_image bl31\n");
		ret = hb_load_image(IMG_TYPE_BL31, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type bl31 failed ");
			trycnt++;
			goto err_load_bl31;
		}
		trycnt = 1;
err_load_optee:
		hb_check_load_retry(trycnt);
		debug("hb_load_image optee\n");
		ret = hb_load_image(IMG_TYPE_OPTEE, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type optee failed ");
			trycnt++;
			goto err_load_optee;
		}
		trycnt = 1;
err_load_uboot:
		hb_check_load_retry(trycnt);
		debug("hb_load_image uboot\n");
		ret = hb_load_image(IMG_TYPE_UBOOT, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type uboot failed ");
			trycnt++;
			goto err_load_uboot;
		}
		HB_CHECK_ISR_REGISTER();
		return ret;
	}

	ret = hb_blk_load_image_raw_sector(
		block_dev, spl_image, io_info->address, io_info->size,
		io_info->buffer, io_info->write);
	if (ret) {
		printf("load image raw failed ret = %d\n", ret);
	}
	return ret;
}
#else
int hb_blk_load_image(struct spl_image_info *spl_image,
		struct spl_boot_device *bootdev)
{
	static struct blk_desc *block_dev = NULL;
	struct hb_io_info *io_info;
	int ret = 0;
	io_info = spl_image->arg;
	int slot = 0;
	uint32_t hb_if_type = IF_TYPE_UNKNOWN;
	/* called from uboot common code, it's booting os */
#if CONFIG_IS_ENABLED(VIRTIO_BLK)
    if (NULL == block_dev) {
		block_dev = blk_get_devnum_by_type(IF_TYPE_VIRTIO, 0);
        }
#endif
	if (NULL == block_dev) {
		switch (hb_get_boot_device()) {
			case PIN_KERNEL_IN_SD:
			case PIN_KERNEL_IN_UFS:
				printf("load img from ufs\n");
				hb_if_type = IF_TYPE_SCSI;
				ret = get_ufs_blk_desc(&block_dev, bootdev);
				break;
			case PIN_KERNEL_IN_EMMC:
				hb_if_type = IF_TYPE_MMC;
				printf("load img from emmc\n");
				ret = get_mmc_blk_desc(&block_dev, bootdev);
				break;
			case PIN_KERNEL_IN_NVME:
				printf("load img form nvme\n");
				break;
			default:
				hb_if_type = IF_TYPE_UNKNOWN;
				printf("load img from unknown\n");
				return -EIO;
				break;
		}
		if (ret || block_dev == NULL) {
			printf("get block desc [%d] failed ret = %d\n", block_dev->if_type, ret);
			return ret;
		}

	}
	bootstage_mark_name(BOOTSTAGE_ID_ALLOC, "blk_dev_init");

	if (!io_info) {
		slot = hb_get_slot();
		if(slot == 2) {
			printf("now is recovery");
			if (hb_if_type == IF_TYPE_MMC)
				blk_select_hwpart_devnum(hb_if_type, block_dev->devnum, 1);
			else if (hb_if_type == IF_TYPE_SCSI)
				block_dev = blk_get_devnum_by_type(IF_TYPE_SCSI, 1);
//				block_dev->devnum = 1;
			else return -EIO;
		}
		debug("block_dev num %d \n", block_dev->devnum);
#if CONFIG_IS_ENABLED(HB_LOAD_ATF)
		debug("hb_load_image bl31_CONF\n");
		ret = hb_load_image(IMG_TYPE_BL31_CONF, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type bl31 failed ");
			return ret;
		}
		debug("hb_load_image bl31\n");
		ret = hb_load_image(IMG_TYPE_BL31, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type bl31 failed ");
			return ret;
		}
		debug("hb_load_image optee\n");
		ret = hb_load_image(IMG_TYPE_OPTEE, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type optee failed ");
			return ret;
		}
#endif
		debug("hb_load_image uboot\n");
		ret = hb_load_image(IMG_TYPE_UBOOT, bootdev, block_dev, slot);
		if (ret) {
			printf("load image type uboot failed ");
			return ret;
		}

		HB_CHECK_ISR_REGISTER();
		return ret;
	}

	ret = hb_blk_load_image_raw_sector(
		block_dev, spl_image, io_info->address, io_info->size,
		io_info->buffer, io_info->write);
	if (ret) {
		printf("load image raw failed ret = %d\n", ret);
	}
	return ret;
}
#endif

SPL_LOAD_IMAGE_METHOD("HB_BLK", 0, BOOT_DEVICE_HB_BLK, hb_blk_load_image);
SPL_LOAD_IMAGE_METHOD("HB_BLK1", 0, BOOT_DEVICE_HB_BLK1, hb_blk_load_image);
