// SPDX-License-Identifier: GPL-2.0+
/*
 * Copyright (C) 2023 Horizon Robotics Co,. Ltd
 *
 * Based on fb_nand.c
 */

#include <common.h>
#include <env.h>
#include <mtd.h>
#include <linux/err.h>
#include <linux/ctype.h>

#include <fb_mtd.h>
#include <fastboot.h>
#include <image-sparse.h>
#include <hb_info.h>
#include <android_bootloader_message.h>
#include <image.h>
#include <u-boot/crc.h>

struct fb_mtd_sparse {
	struct mtd_info		*mtd;
	struct part_info	*part;
};

static struct mtd_info *get_mtd_by_name(const char *name)
{
	struct mtd_info *mtd;

	mtd_probe_devices();

	mtd = get_mtd_device_nm(name);
	if (IS_ERR_OR_NULL(mtd))
		printf("MTD device %s not found, ret %ld\n", name,
		       PTR_ERR(mtd));

	return mtd;
}

static bool mtd_is_aligned_with_block_size(struct mtd_info *mtd, u64 size)
{
	return !do_div(size, mtd->erasesize);
}

static int32_t fb_mtd_read_raw_image(struct mtd_info *mtd, struct part_info *part, void *buffer, u32 offset,
			size_t length, size_t *readlen)
{
	u64 off, lim, remaining, lock_ofs;
    u32 bad_skip = 0;
	struct mtd_oob_ops io_op = {};
	int ret = 0;
	bool has_pages = mtd->type == MTD_NANDFLASH ||
			 mtd->type == MTD_MLCNANDFLASH;

	if (!buffer) {
		return -EIO;
	}

	off = lock_ofs = part->offset + offset + bad_skip;
	lim = part->offset + part->size;

	if (off >= lim) {
		printf("Limit reached 0x%llx\n", lim);
		return -EIO;
	}
	/* limit request with the available size */
	if (off + length >= lim)
		length = lim - off;

	if (!mtd_is_aligned_with_block_size(mtd, off)) {
		printf("Offset not aligned with a block (0x%x)\n",
		       mtd->erasesize);
		return -EIO;
	}

	io_op.mode = MTD_OPS_AUTO_OOB;
	io_op.len = length;
	if (has_pages && io_op.len > mtd->writesize)
		io_op.len = mtd->writesize;
	io_op.ooblen = 0;
	io_op.datbuf = buffer;
	io_op.oobbuf = NULL;

	/* Loop over to do the actual read/write */
	remaining = length;
	while (remaining) {
		if (off + remaining > lim) {
			printf("Limit reached 0x%llx while reading at offset 0x%llx\n",
			       lim, off);
			return -EIO;
		}

		/* Skip the block if it is bad */
		if (mtd_is_aligned_with_block_size(mtd, off) &&
		    mtd_block_isbad(mtd, off)) {
			off += mtd->erasesize;
			bad_skip += mtd->erasesize;
			continue;
		}

		ret = mtd_read_oob(mtd, off, &io_op);
		if (ret) {
			printf("Failure while reading at offset 0x%llx ret=%d\n", off, ret);
			return -EIO;
		}

        if (readlen)
            *readlen += io_op.retlen;
		off += io_op.retlen;
		remaining -= io_op.retlen;
		io_op.datbuf += io_op.retlen;
		io_op.len = remaining;
		if (has_pages && io_op.len > mtd->writesize)
			io_op.len = mtd->writesize;
	}

    return ret;
}

#if CONFIG_IS_ENABLED(FASTBOOT_CMD_OEM_CRC)
static inline u32 fb_crc32(const void *buf, u32 len)
{
	return crc32(0, (const uchar *)buf, len);
}

static int fb_mtd_crc_image(struct mtd_info *mtd, struct part_info *part, void *buffer,
		size_t download_bytes, char *response)
{
	char rear_crc[10];
	const char *pri_crc;
	uint32_t calc_crc32;
	uint32_t crc_status;
	int err;

	crc_status = env_get_hex("fastboot.crc_status", EINVAL);
	/* skip check crc if crc status invalid */
	if ((crc_status == EINVAL) || (crc_status == 0))
		goto skip_check;

	/* get real crc */
	err = fb_mtd_read_raw_image(mtd, part, buffer, part->offset, download_bytes, NULL);
	if (err) {
		printf("[crc_check_err]: read image failed\n");
		goto crc_check_err;
	}
	calc_crc32 = fb_crc32((const unsigned char *)buffer,
			download_bytes);
	if (!calc_crc32) {
		printf("[crc_check_err]: empty image\n");
		goto crc_check_err;
	}
	snprintf(rear_crc, sizeof(rear_crc), "%x", calc_crc32);

	/* get primary crc */
	pri_crc = env_get("fastboot.crc32");
	if (!pri_crc) {
		printf("[crc_check_err]: get primary crc data failed\n");
		goto crc_check_err;
	}

	printf("pri_crc:%s\n",  pri_crc);
	printf("rear_crc:%s\n", rear_crc);

	if (strncasecmp(pri_crc, rear_crc, 8)) {
		printf("[crc_check_err]: crc check failed\n");
		goto crc_check_err;
	}

	/** crc check okay **/
	if (env_set_hex("fastboot.crc_status", 0))
		printf("WARNING: cannot reset the crc_status\n");

	return 0;

skip_check:
	printf("skip crc check for partition: %s\n", part->name);
	return 0;

crc_check_err:
	if (env_set_hex("fastboot.crc_status", 0))
		printf("WARNING: cannot reset the crc_status\n");
	return -1;
}
#endif

static int fb_mtd_lookup(char *devstr,
              const char *partname,
			  struct mtd_info **mtd,
			  struct part_info **part,
			  char *response)
{
	struct mtd_device *dev;
    struct mtd_info *mi;
    struct part_info *pi;
	int ret;
	u8 pnum;

	mi = get_mtd_device_nm(devstr);
	if (IS_ERR_OR_NULL(mi))
		return -ENODEV;
	put_mtd_device(mi);

	ret = mtdparts_init();
//	if (ret) {
//		pr_err("Cannot initialize MTD partitions\n");
//		fastboot_fail("cannot init mtdparts", response);
//		return ret;
//	}

	ret = find_dev_and_part(partname, &dev, &pnum, &pi);
	if (ret) {
		pr_err("cannot find partition: '%s'\n", partname);
		fastboot_fail("cannot find partition", response);
		return ret;
	}

	if (!mtd_is_aligned_with_block_size(mi, pi->offset)) {
		printf("Offset not aligned with a block (0x%x)\n",
		       mi->erasesize);
        fastboot_fail("Offset not aligned", response);
		return -EINVAL;
	}
	if (!mtd_is_aligned_with_block_size(mi, pi->size)) {
		printf("Size not aligned with a block (0x%x)\n",
		       mi->erasesize);
        fastboot_fail("Size not aligned", response);
		return -EINVAL;
	}

	*mtd = mi;
    *part = pi;

	return 0;
}
/*
static lbaint_t fb_mtd_sparse_write(struct sparse_storage *info,
		lbaint_t blk, lbaint_t blkcnt, const void *buffer)
{
    return 0;
}

static lbaint_t fb_mtd_sparse_reserve(struct sparse_storage *info,
		lbaint_t blk, lbaint_t blkcnt)
{
    return 0;
}
*/

/**
 * fastboot_mtd_get_part_info() - Lookup MTD partion by name
 *
 * @part_name: Named device to lookup
 * @part_info: Pointer to returned part_info pointer
 * @response: Pointer to fastboot response buffer
 */
int fastboot_mtd_get_part_info(const char *part_name, struct mtd_info **mtd_part_info, char *response)
{
	struct mtd_info *mtd = NULL;

	mtd = get_mtd_by_name(part_name);
	if (IS_ERR_OR_NULL(mtd)) {
		printf("Failed to get mtd partition info: %s\n", part_name);
		fastboot_fail("invalid MTD device", response);
		return -ENODEV;
	}
	*mtd_part_info = mtd;

	return 1;
}

/**
 * fastboot_mtd_flash_write() - Write image to MTD for fastboot
 *
 * @cmd: Named device to write image to
 * @download_buffer: Pointer to image data
 * @download_bytes: Size of image data
 * @response: Pointer to fastboot response buffer
 */
/*
void fastboot_mtd_flash_write_1(const char *cmd, void *download_buffer, u32 download_bytes, char *response)
{
	struct part_info *part;
	struct mtd_info *mtd = NULL;
    char *devstr;
	int ret;

	devstr = env_get("fastboot.mtd_dev");
    if (!devstr) {
		pr_err("fastboot.mtd_dev not found\n");
        fastboot_fail("no such device", response);
		return;
	}

	ret = fb_mtd_lookup(devstr, cmd, &mtd, &part, response);
	if (ret) {
		pr_err("invalid MTD device\n");
		fastboot_fail("invalid MTD device", response);
		return;
	}

	if (is_sparse_image(download_buffer)) {
		struct fb_mtd_sparse sparse_priv;
		struct sparse_storage sparse;

		sparse_priv.mtd = mtd;
		sparse_priv.part = part;

		sparse.blksz = mtd->writesize;
		sparse.start = part->offset / sparse.blksz;
		sparse.size = part->size / sparse.blksz;
		sparse.write = fb_mtd_sparse_write;
		sparse.reserve = fb_mtd_sparse_reserve;
		sparse.mssg = fastboot_fail;

		printf("Flashing sparse image at offset " LBAFU "\n",
		       sparse.start);

		sparse.priv = &sparse_priv;
		ret = write_sparse_image(&sparse, cmd, download_buffer,
					 response);
		if (!ret)
			fastboot_okay(NULL, response);
	} else {
		printf("Flashing raw image at offset 0x%llx\n",
		       part->offset);

		ret = _fb_mtd_write(mtd, part, download_buffer, part->offset, download_bytes, NULL);

		printf("........ wrote %u bytes to '%s'\n",
		       download_bytes, part->name);
#if CONFIG_IS_ENABLED(FASTBOOT_CMD_OEM_CRC)
		ret = fb_mtd_crc_image(mtd, part, download_buffer, download_bytes, response);
		if (ret) {
			printf("Flash write: crc check failed\n");
			fastboot_fail("CRC check failed", response);
			return;
		}
#endif
	}

	if (ret) {
		fastboot_fail("error writing the image", response);
		return;
	}

	fastboot_okay(NULL, response);
}
*/

void fastboot_mtd_flash_write(const char *cmd, void *download_buffer, u32 download_bytes, char *response)
{
	struct mtd_info *mtd = NULL;
	char write_cmd[128];
	u32 part_offset, write_count;
	int ret;
	u32 hb_mtd_wsize = 0x200000U;
	s32 remaining_bytes;

	mtd = get_mtd_by_name(cmd);
	if (IS_ERR_OR_NULL(mtd)) {
		printf("Failed to get mtd partition info: %s\n", cmd);
		fastboot_fail("invalid MTD device", response);
		return;
	}

	remaining_bytes = download_bytes;

	for (part_offset = 0; remaining_bytes > 0; part_offset += hb_mtd_wsize) {
		if (remaining_bytes <= hb_mtd_wsize)
			write_count = remaining_bytes;
		else
			write_count = hb_mtd_wsize;
		snprintf(write_cmd, sizeof(write_cmd), "mtd write %s %p %#x %#x", cmd, download_buffer + part_offset, part_offset, write_count);
		printf("fastboot run command: [%s]\n", write_cmd);
		ret = run_command(write_cmd, 0);
		if (ret) {
			fastboot_fail("error writing the image", response);
			return;
		}
		remaining_bytes -= hb_mtd_wsize;
	}

	fastboot_okay(NULL, response);
}

/**
 * fastboot_mtd_erase() - Erase MTD for fastboot
 *
 * @cmd: Named device to erase
 * @response: Pointer to fastboot response buffer
 */
void fastboot_mtd_erase(const char *cmd, char *response)
{
	int ret;
	struct mtd_info *mtd = NULL;
	u64 len;
	bool scrub;
	struct erase_info erase_op = {};

	/* erase misc partition */
	if (!strcmp(cmd, "misc")) {
		char write_cmd[128];
		u32 misc_size = 0;
		char *update_misc;
		mtd = get_mtd_by_name("misc");
		if (IS_ERR_OR_NULL(mtd)) {
			printf("invalid MTD patition misc\n");
			fastboot_fail("invalid MTD patition misc", response);
			return;
		}
		misc_size = mtd->size - 1;
		update_misc = malloc(misc_size);
		if (IS_ERR_OR_NULL(update_misc)) {
			printf("failed to alloc misc partition space\n");
			fastboot_fail("failed erasing misc from device", response);
			return;
		}
		memset(update_misc, 0xff, misc_size);
		snprintf(write_cmd, sizeof(write_cmd), "mtd write misc %p 0x0 %#x", update_misc, misc_size);
		printf("fastboot run command: [%s]\n", write_cmd);
		ret = run_command(write_cmd, 0);
		if (ret) {
			fastboot_fail("failed erasing misc from device", response);
			free(update_misc);
			return;
		}
		free(update_misc);
		fastboot_okay(NULL, response);
		return;
	}

	/* erase others partition */
	mtd = get_mtd_by_name(cmd);
	if (IS_ERR_OR_NULL(mtd)) {
		printf("Failed to get mtd partition info: %s\n", cmd);
		fastboot_fail("invalid MTD device", response);
		return;
	}

	len = mtd->size;
	printf("Erasing MTD 0x%08llx ... 0x%08llx (%d eraseblock(s))\n",
			mtd->offset, mtd->offset + len - 1, mtd_div_by_eb(len, mtd));

	scrub = false;
	erase_op.mtd = mtd;
	erase_op.addr = 0;
	erase_op.len = mtd->erasesize;
	erase_op.scrub = scrub;

	while (len) {
		ret = mtd_erase(mtd, &erase_op);
		if (ret) {
			/* Abort if its not a bad block error */
			if (ret != -EIO)
				break;
			printf("Skipping bad block at 0x%08llx\n",
			       erase_op.addr);
		}

		len -= mtd->erasesize;
		erase_op.addr += mtd->erasesize;
	}
	if (ret && ret != -EIO)
		fastboot_fail("Erase MTD failed", response);
	else
		fastboot_okay(NULL, response);
}


ulong fastboot_mtd_fetch(const char *partition, void *download_buffer, ulong read_size, char *response)
{
	struct part_info *part;
	struct mtd_info *mtd = NULL;
    char *devstr;
	ulong read_len = 0;
	int ret;

	devstr = env_get("fastboot.mtd_dev");
    if (!devstr) {
		pr_err("fastboot.mtd_dev not found\n");
        fastboot_fail("no such device", response);
		return read_len;
	}

	ret = fb_mtd_lookup(devstr, partition, &mtd, &part, response);
	if (ret) {
		pr_err("invalid MTD device\n");
		fastboot_fail("invalid MTD device", response);
		return read_len;
	}

	ret = fb_mtd_read_raw_image(mtd, part, download_buffer, part->offset, read_size, &read_len);
	if (ret || (read_len != read_size)) {
		printf("mtd read image failed\n");
		fastboot_fail("failed to read mtd image", response);
		return read_len;
	}
	return read_len;
}
