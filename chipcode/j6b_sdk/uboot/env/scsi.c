// SPDX-License-Identifier: GPL-2.0+
/*
 * (C) Copyright 2010-2016 Freescale Semiconductor, Inc.
 */

/* #define DEBUG */

#include <common.h>

#include <command.h>
#include <env.h>
#include <env_internal.h>
#include <linux/stddef.h>
#include <errno.h>
#include <memalign.h>
#include <scsi.h>
#include <search.h>
#include <blk.h>

#if defined(CONFIG_ENV_OFFSET_REDUND)
#error ENV REDUND not supported
#endif

#if !defined(CONFIG_ENV_OFFSET) || !defined(CONFIG_ENV_SIZE)
#error CONFIG_ENV_OFFSET or CONFIG_ENV_SIZE not defined
#endif

__weak int scsi_get_env_dev(void)
{
	return CONFIG_SYS_SCSI_ENV_DEV;
}

#ifdef CONFIG_CMD_SAVEENV
static inline int write_env(struct blk_desc *scsi, unsigned long size,
			    unsigned long offset, void *buffer)
{
	uint blk_start, blk_cnt, n;

	blk_start = ALIGN(offset, scsi->blksz) / scsi->blksz;
	blk_cnt   = ALIGN(size, scsi->blksz) / scsi->blksz;

	n = blk_dwrite(scsi, blk_start, blk_cnt, buffer);

	return (n == blk_cnt) ? 0 : -1;
}

static int env_scsi_save(void)
{
	ALLOC_CACHE_ALIGN_BUFFER(env_t, env_new, 1);
	struct blk_desc *scsi = NULL;
	int env_scsi, ret;

	if (scsi_scan(false))
		return 1;

	env_scsi = scsi_get_env_dev();

	scsi = blk_get_devnum_by_type(IF_TYPE_SCSI, env_scsi);
	if (scsi == NULL) {
		printf("Unknown SCSI(%d) device for environment!\n",
		       env_scsi);
		return 1;
	}

	ret = env_export(env_new);
	if (ret)
		return 1;

	printf("Writing to SCSI(%d)...", env_scsi);
	if (write_env(scsi, CONFIG_ENV_SIZE, CONFIG_ENV_OFFSET, (u_char *)env_new)) {
		puts("failed\n");
		return 1;
	}

	puts("done\n");
	return 0;
}
#endif /* CONFIG_CMD_SAVEENV */

#ifdef CONFIG_CMD_ERASEENV
static inline int erase_env(struct blk_desc *scsi, unsigned long size,
			    unsigned long offset)
{
	uint blk_start, blk_cnt, n;

	blk_start = ALIGN(offset, scsi->blksz) / scsi->blksz;
	blk_cnt   = ALIGN(size, scsi->blksz) / scsi->blksz;

	n = blk_derase(scsi, blk_start, blk_cnt);
	printf("%d blocks erased: %s\n", n, (n == blk_cnt) ? "OK" : "ERROR");

	return (n == blk_cnt) ? 0 : -1;
}

static int env_scsi_erase(void)
{
	struct blk_desc *scsi = NULL;
	int env_scsi;

	if (scsi_scan(false))
		return 1;

	env_scsi = scsi_get_env_dev();

	scsi = blk_get_devnum_by_type(IF_TYPE_SCSI, env_scsi);
	if (scsi == NULL) {
		printf("Unknown SCSI(%d) device for environment!\n",
		       env_scsi);
		return 1;
	}

	if (erase_env(scsi, CONFIG_ENV_SIZE, CONFIG_ENV_OFFSET)) {
		puts("failed\n");
		return 1;
	}

	puts("done\n");
	return 0;
}
#endif /* CONFIG_CMD_ERASEENV */

static inline int read_env(struct blk_desc *scsi, unsigned long size,
			   unsigned long offset, void *buffer)
{
	uint blk_start, blk_cnt, n;

	blk_start = ALIGN(offset, scsi->blksz) / scsi->blksz;
	blk_cnt   = ALIGN(size, scsi->blksz) / scsi->blksz;

	n = blk_dread(scsi, blk_start, blk_cnt, buffer);

	return (n == blk_cnt) ? 0 : -1;
}

static int env_scsi_load(void)
{
	ALLOC_CACHE_ALIGN_BUFFER(char, buf, CONFIG_ENV_SIZE);
	struct blk_desc *scsi = NULL;
	int env_scsi;

	if (scsi_scan(false)) {
		env_set_default(NULL, 0);
		return -EIO;
	}

	env_scsi = scsi_get_env_dev();

	scsi = blk_get_devnum_by_type(IF_TYPE_SCSI, env_scsi);
	if (scsi == NULL) {
		printf("Unknown SCSI(%d) device for environment!\n", env_scsi);
		env_set_default(NULL, 0);
		return -EIO;
	}

	if (read_env(scsi, CONFIG_ENV_SIZE, CONFIG_ENV_OFFSET, buf)) {
		env_set_default(NULL, 0);
		return -EIO;
	}

	return env_import(buf, 1, H_EXTERNAL);
}

U_BOOT_ENV_LOCATION(scsi) = {
	.location	= ENVL_SCSI,
	ENV_NAME("SCSI")
	.load		= env_scsi_load,
#ifndef CONFIG_SPL_BUILD
	.save		= env_save_ptr(env_scsi_save),
	.erase		= ENV_ERASE_PTR(env_scsi_erase),
#endif
};