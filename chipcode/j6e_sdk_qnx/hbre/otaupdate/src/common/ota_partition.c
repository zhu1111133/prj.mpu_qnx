/**
 * @file ota_partition.c
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef _WIN32
#ifndef __USE_FILE_OFFSET64
#define __USE_FILE_OFFSET64
#endif
#ifndef __USE_LARGEFILE64
#define __USE_LARGEFILE64
#endif
#ifndef _LARGEFILE64_SOURCE
#define _LARGEFILE64_SOURCE
#endif
#ifndef _FILE_OFFSET_BIT
#define _FILE_OFFSET_BIT 64
#endif
#endif
#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>

#include "ota_partition.h"
#include "ota_log.h"
#include "ota_utils.h"
#include "hobot_ota_hl.h"
#include "hb_zip.h"

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t g_mmc_buf[BUF_LEN_10M] = { 0 }; /**< emmc burn buffer */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t g_flash_buf[BUF_LEN_2M + BUF_LEN_2K] = { 0 }; /* flash burn buffer */
static int g_is_bd_secure = 0;
#define  FLASH_BUF_LEN_NO_SIG (BUF_LEN_2M)
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief copy data from buffer to file
 *
 * @param[in] dest_file: File information to write
 *
 * @param[in] buffer: Source data
 *
 * @param[in] buf_len: length of buffer
 *
 * @retval >=0: number of data written
 * @retval  <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int32_t ota_buf_to_file(ota_file_info_t *dest_file, const char *buffer,
			uint64_t buf_len)
{
	FILE   *fd_w = NULL;
	int32_t ret = 0;

	if ((dest_file == NULL) || (buffer == NULL)) {
		OTA_LOGERR("file info is null\n");
		return -1;
	}

	fd_w = fopen(dest_file->path, "wb");
	if (fd_w == NULL) {
		OTA_LOGERR("open file:%s failed\n", dest_file->path);
		return -1;
	}

	if (fseek(fd_w, (long)dest_file->offset, SEEK_SET) < 0 ||
	    fwrite(buffer, 1, buf_len, fd_w) == 0UL) {
		OTA_LOGERR("write %s file error\n", dest_file->path);
		ret = -(int32_t)OTAERR_IO; /* An error found. It used to return 1, when error occurs.*/
	}

	fclose(fd_w);
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Read file to buffer
 *
 * @param[in] ori_file: File information to read
 *
 * @param[out] buffer: Destination buffer
 *
 * @param[in] buf_len: length of buffer
 *
 * @retval >=0: number of data read
 * @retval  <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int32_t ota_file_to_buf(ota_file_info_t *ori_file, char *buffer,
			uint64_t buf_len)
{
	FILE   *fd_r = NULL;
	int32_t ret = 0;

	if ((ori_file == NULL) || (buffer == NULL)) {
		OTA_LOGERR("file info is null\n");
		return -1;
	}

	fd_r = fopen(ori_file->path, "rb");
	if (fd_r == NULL) {
		OTA_LOGERR("open file:%s failed\n", ori_file->path);
		return -1;
	}

	if (fseek(fd_r, (long)ori_file->offset, SEEK_SET) < 0 ||
	    fread(buffer, 1, buf_len, fd_r) != buf_len) {
		OTA_LOGERR("read %s file error\n", ori_file->path);
		ret = -(int32_t)OTAERR_IO;
	}

	fclose(fd_r);
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get whether the board is secure.
 *
 * @retval 0: Non-secure
 * @retval 1: Secure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 */
static int32_t is_bd_secure(void){
	OTA_LOGINFO("BD_SECURE:%d\n", g_is_bd_secure);
	return g_is_bd_secure;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int32_t hb_uncompress_file_to(const char *src, const char *file, ota_file_info_t *dest_file, void (*read_cb)(ssize_t valid_burned_len)) {
	unzFile uf = NULL;
	unz_file_info64 ci;
	// ZPOS64_T uncompressed_size;
	int32_t ret = 0;
	FILE *fp_out = NULL;
	int8_t overwrite;

	uint8_t *burn_buf = NULL;
	uint32_t buf_len = 0;

	const char *dest = dest_file->path;
	if (dest_file->medium == OTA_NOR) {
		burn_buf = g_flash_buf;
		buf_len = (uint32_t)sizeof(g_flash_buf);
		if (is_bd_secure() == 0) /* no secure force don't send signagure */
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			buf_len = (uint32_t)FLASH_BUF_LEN_NO_SIG;
	} else {
		burn_buf = g_mmc_buf;
		buf_len = (uint32_t)sizeof(g_mmc_buf);
	}

	uf = unzOpen64(src);
	if (uf == NULL) {
		OTA_LOGERR("Cannot open %s or %s.zip\n", src, src);
		return -1;
	}

	if ((ret = unzLocateFile(uf, file, 0)) != UNZ_OK) {
		OTA_LOGERR("Cannot find file in zip: %s\n", file);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	if ((ret = unzGetCurrentFileInfo64(uf, &ci, NULL, 0, NULL, 0, NULL, 0)) != 0) {
		OTA_LOGERR("error %d with zipfile in unzGetCurrentFileInfo\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	// uncompressed_size = ci.uncompressed_size;
	if ((ret = unzOpenCurrentFile(uf)) != 0) {
		OTA_LOGERR("error %d with zipfile in unzipOpenCurrentFile\n", ret);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	if (access(dest, F_OK) == 0) {
		overwrite = 1;
	} else {
		overwrite = 0;
	}
	if ((fp_out = fopen(dest, "wb")) == NULL) {
		OTA_LOGERR("failed to create dest file %s\n", dest);
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		unzCloseCurrentFile(uf);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	do {
		ret = unzReadCurrentFile(uf, burn_buf, buf_len);
		if (ret < 0) {
			OTA_LOGERR("error %d with zipfile in unzReadCurrentFile\n", ret);
			//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
			unzCloseCurrentFile(uf);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		if (ret > 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (fwrite(burn_buf, ret, 1, fp_out) != 1) {
				//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
				unzCloseCurrentFile(uf);
				OTA_LOGERR("error in writing extracted file %d\n", ret);
				ret = UNZ_ERRNO;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}
		}
		read_cb(ret);
	} while (ret > 0);
	if (fp_out != NULL) {
		fclose(fp_out);
		fp_out = NULL;
	}
	if (overwrite == 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		change_data_of_file(dest, ci.dosDate, ci.tmu_date);
		ret = chmod(dest, (ci.external_fa >> 16) & 0x1FFU);
		if (ret != 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
	}
	ret = 0;
err:
	if (fp_out != NULL) {
		fclose(fp_out);
		fp_out = NULL;
	}
	if (uf != NULL) {
		unzClose(uf);
		uf = NULL;
	}
	return ret;
}
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Copy data from ori_file to dest_file
 *
 * @param[in] ori_file: File information to read
 *
 * @param[in] ori_file: File information to write
 *
 * @retval =0: success
 * @retval <0: failed
 *
 * @data_read g_flash_buf: Buffer for flash medium
 * @data_read g_mmc_buf: Buffer for other mediums
 * @data_updated g_flash_buf: Buffer for flash medium
 * @data_updated g_mmc_buf: Buffer for other mediums
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t ota_file_to_file(ota_file_info_t *ori_file, ota_file_info_t *dest_file,
			 void (*read_cb)(int fd_w, int32_t len))
{
	ssize_t	 len = 0;
	int32_t	 ret = 0;
	uint8_t *burn_buf = NULL;
	uint32_t buf_len = 0;
	uint64_t r_total_bytes = 0;
	uint64_t r_bytes = 0;
	int		fd_w, fd_r;
	int		is_sec;

	if ((ori_file == NULL) || (dest_file == NULL)) {
		OTA_LOGERR("file info is null\b");
		return -1;
	}

	fd_r = open(ori_file->path, O_RDONLY);
	if (fd_r < 0) {
		OTA_LOGERR("open file: %s failed\n", ori_file->path);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err3;
	}

	fd_w = open(dest_file->path, O_WRONLY);
	if (fd_w < 0) {
		OTA_LOGERR("open file:%s failed\n", dest_file->path);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

	is_sec = is_bd_secure();
	if (dest_file->medium == OTA_NOR) {
		burn_buf = g_flash_buf;
		buf_len = (uint32_t)sizeof(g_flash_buf);
		if (is_sec == 0) /* no secure force don't send signagure */
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			buf_len = (uint32_t)FLASH_BUF_LEN_NO_SIG;
	} else {
		burn_buf = g_mmc_buf;
		buf_len = (uint32_t)sizeof(g_mmc_buf);
	}

	if (lseek(fd_r, (off_t)ori_file->offset, SEEK_SET) < 0 ||
	    lseek(fd_w, (off_t)dest_file->offset, SEEK_SET) < 0) {
		OTA_LOGERR("fseek failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}

	while (r_total_bytes < ori_file->size) {
		r_bytes = buf_len;
		if (r_total_bytes + r_bytes > ori_file->size) {
			r_bytes = ori_file->size - r_total_bytes;
		}

		memset(burn_buf, 0, buf_len);
		if ((len = read(fd_r, burn_buf, r_bytes)) == 0) {
			break;
		}
		if (len < 0) {
			OTA_LOGERR("read %s image error\n", ori_file->path);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}
		if (write(fd_w, burn_buf, (size_t)len) != len) {
			OTA_LOGERR("write %s image error\n", dest_file->path);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err1;
		}
		r_total_bytes += (uint64_t)len;
		if (dest_file->medium == OTA_NOR && is_sec == 1)
			(void)lseek(fd_w, -BUF_LEN_2K, SEEK_CUR);
		if (read_cb != NULL) {
			read_cb(fd_w, (int32_t)len);
		}
	}

err1:
	close(fd_w);
err2:
	close(fd_r);
err3:
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Send Flash command files
 *
 * @param[in] cmd: Command type to send
 *
 * @param[in] misc_data: misc data to write for misc write command
 *
 * @param[in] data_len: length of misc_data
 *
 * @param[in] offset: misc data offset in misc partition
 *
 * @retval =0: success
 * @retval <0: failed
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ota_write_flashcmd(const char *cmd, void *misc_data, uint32_t data_len,
			   uint32_t offset)
{
	FILE	       *fpread = NULL;
	void	       *cmd_buf = NULL;
	fimage_update_t cmd_raw;
	uint64_t	cmd_bufsize;
	char		cmd_path[ARRAY_256] = { 0 };
	int		fd_write;

	if (cmd == NULL) {
		return -(int32_t)OTAERR_NULLPOINTER;
	}

	snprintf(cmd_path, ARRAY_256, "%s/%s", FLASHCMD_PATH, cmd);

	if ((fpread = fopen(cmd_path, "r")) == NULL) {
		OTA_LOGERR("open flashcmd: %s failed\n", cmd_path);
		return -(int32_t)OTAERR_IO;
	}
	if (fread(&cmd_raw, sizeof(fimage_update_t), 1U, fpread) != 1UL) {
		OTA_LOGERR("read cmd failed\n");
		fclose(fpread);
		return -(int32_t)OTAERR_IO;
	}
	if (cmd_raw.magic != OTAFLASH_MAGIC) {
		OTA_LOGERR("Invalid flash cmd magic: %x\n", cmd_raw.magic);
		fclose(fpread);
		return -(int32_t)OTAERR_IO;
	}
	fclose(fpread);

	cmd_bufsize = sizeof(fimage_update_t);
	/* In misc write case, the buffer should includes the whole partition data */
	if ((strncmp(cmd, MISC_WRITE_CMD, sizeof(MISC_WRITE_CMD)) == 0) ||
			(strncmp(cmd, OTHERS_A2B_CMD, sizeof(OTHERS_A2B_CMD)) == 0) ||
			(strncmp(cmd, OTHERS_B2A_CMD, sizeof(OTHERS_B2A_CMD)) == 0)) {
		cmd_bufsize += cmd_raw.partinfo.misc.length;
	}

	if (data_len + offset > cmd_raw.partinfo.misc.length) {
		OTA_LOGERR("Misc data out of range\n");
		return -(int32_t)OTAERR_IO;
	}

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	if ((cmd_buf = malloc(cmd_bufsize)) == NULL) {
		OTA_LOGERR("malloc failed\n");
		return -(int32_t)OTAERR_MALLOC;
	}

	memcpy((void *__restrict)cmd_buf, (const void *__restrict)&cmd_raw, sizeof(fimage_update_t));

	if ((strncmp(cmd, MISC_WRITE_CMD, sizeof(MISC_WRITE_CMD)) == 0) ||
			(strncmp(cmd, OTHERS_A2B_CMD, sizeof(OTHERS_A2B_CMD)) == 0) ||
			(strncmp(cmd, OTHERS_B2A_CMD, sizeof(OTHERS_B2A_CMD)) == 0)) {
		/* cmd_buf is filled by zero because it is from malloc */
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		memcpy((cmd_buf + sizeof(fimage_update_t) + offset), misc_data,
		       data_len);
	}

	fd_write = open(FLASHCMD_NODE, O_WRONLY);
	if (fd_write < 0) {
		OTA_LOGERR("open flashcmd node: %s failed\n", FLASHCMD_NODE);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(cmd_buf);
		return -(int32_t)OTAERR_IO;
	}
	if (write(fd_write, cmd_buf, cmd_bufsize) < 0) {
		OTA_LOGERR("write cmd failed\n");
		close(fd_write);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(cmd_buf);
		return -(int32_t)OTAERR_IO;
	}
	close(fd_write);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(cmd_buf);
	return 0;
}

int32_t ota_set_bd_secure(int sec){
	if(sec == 0 || sec ==1)
		g_is_bd_secure = sec;
	else
		return -1;

	return 0;
}
