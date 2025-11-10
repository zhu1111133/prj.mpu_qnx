// SPDX-License-Identifier: GPL-2.0+
/*
* Copyright (C) 2021 Horizon.AI
*
* Auther: xianfei.zhu@horizon.ai
*/

// #define DEBUG
#include <common.h>
#include <dm.h>
#include <env.h>
#include <env_internal.h>
#include <malloc.h>
#include <spi.h>
#include <spi_flash.h>
#include <search.h>
#include <errno.h>
#include <dm/device-internal.h>
#include <mtd.h>
#include <linux/mtd/mtd.h>
#include <u-boot/crc.h>
#if 0
#include <hb_info.h>
#include <spl_hb.h>


static ulong env_hyper_offset;
static ulong env_hyper_size;
#define CONFIG_ENV_OFFSET  env_hyper_offset //(0xB40000)
#define CONFIG_ENV_SECT_SIZE env_hyper_size
#endif
// CONFIG_ENV_SIZE 0x1000
#ifndef CONFIG_SPL_BUILD
#define CMD_SAVEENV
#define INITENV
#endif

DECLARE_GLOBAL_DATA_PTR;

static bool mtd_is_aligned_with_min_io_size(struct mtd_info *mtd, u64 size)
{
	return !do_div(size, mtd->writesize);
}


static bool mtd_is_aligned_with_block_size(struct mtd_info *mtd, u64 size)
{
	return !do_div(size, mtd->erasesize);
}

// 0 :success
static int mtd_erase_ops(struct mtd_info *mtd, loff_t off, size_t len)
{
	int ret;
	struct erase_info erase_op = {};

	erase_op.mtd = mtd;
	erase_op.addr = off;
	erase_op.len = len;
	erase_op.scrub = false;

	debug("offs: %llx, len: %lx, erasesize: %x, writesize: %d\n",
		off, len, mtd->erasesize, mtd->writesize);
	if (!mtd_is_aligned_with_block_size(mtd, off)) {
		printf("Offset not aligned with a writesize (0x%x)\n",
				   mtd->erasesize);
		return -EFAULT;
	}

	while (erase_op.len) {
			ret = mtd_erase(mtd, &erase_op);

			/* Abort if its not a bad block error */
			if (ret)
				break;

			/* Skip bad block and continue behind it */
			erase_op.len -= mtd->erasesize;
			erase_op.addr = erase_op.addr + mtd->erasesize;
	}
	if (ret)
		return ret;

	return 0;
}

/*
* brief: mtd read/write operation.
*/
//1. mtd_info 2. mtd device offset 3.data size 4. ram buf 5. read or write bool
static int mtd_read_write_ops(struct mtd_info *mtd, loff_t off, size_t len, void *buf,
		bool write)
{
	struct mtd_oob_ops io_op = {};
	int ret;

	io_op.mode = MTD_OPS_RAW;
	io_op.len = len;
	io_op.ooblen = 0;
	io_op.datbuf = buf;
	io_op.oobbuf = NULL;

	if (write) {
		debug("offs: %llx, len: %lx, erasesize: %x, writesize: %d\n",
			off, len, mtd->erasesize, mtd->writesize);
		if (!mtd_is_aligned_with_min_io_size(mtd, off)) {
			printf("Offset not aligned with a writesize (0x%x)\n",
				   mtd->writesize);
			return -EFAULT;
		}

		ret = mtd_write_oob(mtd, off, &io_op);
	} else {
		debug("memset %p len %lx set to 0\n", buf, len);
		memset(buf, 0, len);

		ret = mtd_read_oob(mtd, off, &io_op);
	}

	if (ret) {
		debug("Failure while %s at offset 0x%llx  with status %d\n",
			write ? "write" : "read", off, ret);
		return ret;
	}

	if (io_op.retlen != len) {
		debug("No enough data while %s at offset 0x%llx"
			" req: %lu, retlen: %lu\n",
			write ? "write" : "read", off, len, io_op.retlen);
		return -ENODATA;
	}

	return 0;
}

#ifdef CMD_SAVEENV
static int env_mtd_save(void)
{
	u32	saved_size = 0, saved_offset = 0, sector = 0;
	char	*saved_buffer = NULL;
	int	ret = 1;
	env_t	env_new;
	bool write = true;
	struct mtd_info *mtd = NULL;

	mtd = get_mtd_device(NULL, 0);
	if (IS_ERR_OR_NULL(mtd)) {
		pr_err("MTD device not found, ret %ld\n", PTR_ERR(mtd));
		ret = -ENODEV;
		return ret;
	}
	put_mtd_device(mtd);

	/* Is the sector larger than the env (i.e. embedded) */
	if (CONFIG_ENV_SECT_SIZE > CONFIG_ENV_SIZE) {
		saved_size = CONFIG_ENV_SECT_SIZE - CONFIG_ENV_SIZE;
		saved_offset = CONFIG_ENV_OFFSET + CONFIG_ENV_SIZE;
		saved_buffer = malloc(saved_size);
		if (!saved_buffer)
			goto done;

		write = false;
		ret = mtd_read_write_ops(mtd, saved_offset, saved_size,
				saved_buffer, write);
		if (ret) {
			env_set("mtd_op_raw read() failed", 0);
			goto done;
		}
	}

	ret = env_export(&env_new);
	if (ret)
		goto done;

	sector = DIV_ROUND_UP(CONFIG_ENV_SIZE, CONFIG_ENV_SECT_SIZE);
	puts("Erasing hyper flash...");
	ret = mtd_erase_ops(mtd, CONFIG_ENV_OFFSET, sector * CONFIG_ENV_SECT_SIZE);
	if (ret)
		goto done;

	puts("Writing to hyper flash...");
	write = true;
	ret = mtd_read_write_ops(mtd, CONFIG_ENV_OFFSET, CONFIG_ENV_SIZE,
			&env_new, write);
	if (ret) {
		env_set("mtd_op_raw read() failed", 0);
		goto done;
	}

	if (CONFIG_ENV_SECT_SIZE > CONFIG_ENV_SIZE) {
		ret = mtd_read_write_ops(mtd, saved_offset, saved_size,
				saved_buffer, write);
		if (ret)
			goto done;
	}

	ret = 0;
	puts("done\n");

 done:
	if (saved_buffer)
		free(saved_buffer);

	return ret;
}
#endif /* CMD_SAVEENV */

static int env_mtd_load(void)
{
	int ret = 0;
	char *buf = NULL;
	static struct mtd_info *mtd = NULL;
	bool write = false;
	struct hb_info_hdr* boot_info = NULL;
#if 0
	uint32_t binfoslot;

	binfoslot = board_get_binfo_slot();

	if (binfoslot == 0) {
		binfoslot = BINFO_SLOT_MAX - 1;
	} else {
		binfoslot--;
	}

	uint32_t binfoaddr = get_binfo_address(hb_boot_mode_get(),
					binfoslot);

	printf("BInfo %d at %08x\n", binfoslot, binfoaddr);

	buf = (char *)memalign(ARCH_DMA_MINALIGN, CONFIG_ENV_SIZE);
	if (!buf) {
		set_default_env("malloc()CONFIG_ENV_SIZE failed", 0);
		return -EIO;
	}

	boot_info = (struct hb_info_hdr*)memalign(ARCH_DMA_MINALIGN, \
					sizeof(struct hb_info_hdr));
	if (!boot_info) {
		set_default_env("malloc()boot_info failed", 0);
		goto Eboot_info;
	}

	//step1. setup & get mtd device.
	mtd = get_mtd_device(NULL, 0);
	if (IS_ERR_OR_NULL(mtd)) {
		pr_err("MTD device not found, ret %ld\n", PTR_ERR(mtd));
		ret = -ENODEV;
		goto out;
	}
	put_mtd_device(mtd);
	debug("MTD device get success, mtd = %p\n", mtd);

	//add read ubootenv offset & size from binfo to setup CONFIG_ENV_OFFSET & CONFIG_ENV_SIZE
	ret = mtd_read_write_ops(mtd, binfoaddr, sizeof(struct hb_info_hdr),
			boot_info, write);
	if (ret) {
		set_default_env("spi_flash_read() failed", 0);
		goto out;
	}
	env_hyper_offset = boot_info->ubootenv_addr;
	env_hyper_size = boot_info->ubootenv_size;
#endif
	//step2. read ubootenv.bin from mtd device to CONFIG_ENV_OFFSET.
	write = false;
	ret = mtd_read_write_ops(mtd, CONFIG_ENV_OFFSET, CONFIG_ENV_SIZE,
			buf, write);
	if (ret) {
		env_set("mtd_op_raw read() failed", 0);
		goto out;
	}

	//step3. import env ,over.
	ret = env_import(buf, 1, H_EXTERNAL);
	if (!ret)
		gd->env_valid = ENV_VALID;

out:
	free(boot_info);
#if 0
Eboot_info:
#endif
	free(buf);

	return ret;
}

#if defined(INITENV) && defined(CONFIG_ENV_ADDR)
static int env_mtd_init(void)
{
	env_t *env_ptr = (env_t *)(CONFIG_ENV_ADDR);

	if (crc32(0, env_ptr->data, ENV_SIZE) == env_ptr->crc) {
		gd->env_addr	= (ulong)&(env_ptr->data);
		gd->env_valid	= 1;
	} else {
		gd->env_addr = (ulong)&default_environment[0];
		gd->env_valid = 1;
	}

	return 0;
}

#endif

U_BOOT_ENV_LOCATION(mtd) = {
	.location	= ENVL_MTD,
	ENV_NAME("MTD DEVICE")
	.load		= env_mtd_load,
#ifdef CMD_SAVEENV
	.save		= env_save_ptr(env_mtd_save),
#endif
#if defined(INITENV) && defined(CONFIG_ENV_ADDR)
	.init		= env_mtd_init,
#endif
};
