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
#ifdef OTA_ZST_TAR
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>

#include "zstd.h"
#endif

#include "ota_partition.h"
#include "ota_log.h"
#include "ota_utils.h"
#include "hobot_ota_hl.h"
#include "hb_zip.h"

#ifdef OTA_ZST_TAR
typedef struct {
    char name[100];
    char mode[8];
    char uid[8];
    char gid[8];
    char size[12];
    char mtime[12];
    char chksum[8];
    char typeflag;
    char linkname[100];
/* POSIX:   "ustar" NUL "00" */
/* GNU tar: "ustar  " NUL */
    char magic[6];
    char version[2];
    char uname[32];
    char gname[32];
    char devmajor[8];
    char devminor[8];
    char prefix[155];
    char padding[12];
} tar_header_t;

#define TAR_BLOCK_SIZE (512U)
#define CHUNK_SIZE (1024U * 1024U)       // 1MB
#define OUTPUT_BUF_SIZE (32U * 1024U * 1024U) // 32MB

#endif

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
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

	(void)fclose(fd_w);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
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

	(void)fclose(fd_r);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
#ifdef OTA_ZST_TAR
static int32_t hb_unzip_file_to(const char *src, const char *file, ota_file_info_t *dest_file, void (*read_cb)(ssize_t valid_burned_len)) {
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int32_t hb_uncompress_file_to(const char *src, const char *file, ota_file_info_t *dest_file, void (*read_cb)(ssize_t valid_burned_len)) {
#endif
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
	if ((fp_out = fopen64(dest, "wb")) == NULL) {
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
		read_cb(buf_len);
	} while (ret > 0);
	if (fp_out != NULL) {
		(void)fclose(fp_out);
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
		(void)fclose(fp_out);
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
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

	(void)snprintf(cmd_path, ARRAY_256, "%s/%s", FLASHCMD_PATH, cmd);

	if ((fpread = fopen64(cmd_path, "r")) == NULL) {
		OTA_LOGERR("open flashcmd: %s failed\n", cmd_path);
		return -(int32_t)OTAERR_IO;
	}
	if (fread(&cmd_raw, sizeof(fimage_update_t), 1U, fpread) != 1UL) {
		OTA_LOGERR("read cmd failed\n");
		(void)fclose(fpread);
		return -(int32_t)OTAERR_IO;
	}
	if (cmd_raw.magic != OTAFLASH_MAGIC) {
		OTA_LOGERR("Invalid flash cmd magic: %x\n", cmd_raw.magic);
		(void)fclose(fpread);
		return -(int32_t)OTAERR_IO;
	}
	(void)fclose(fpread);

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

	cmd_bufsize += 4U; /* for cmd expansion sign */
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	if ((cmd_buf = calloc(cmd_bufsize, 1)) == NULL) {
		OTA_LOGERR("malloc failed\n");
		return -(int32_t)OTAERR_MALLOC;
	}

	memcpy((void *__restrict)cmd_buf, (const void *__restrict)&cmd_raw, sizeof(fimage_update_t));

	if ((strncmp(cmd, MISC_WRITE_CMD, sizeof(MISC_WRITE_CMD)) == 0) ||
			(strncmp(cmd, OTHERS_A2B_CMD, sizeof(OTHERS_A2B_CMD)) == 0) ||
			(strncmp(cmd, OTHERS_B2A_CMD, sizeof(OTHERS_B2A_CMD)) == 0)) {
		/* cmd_buf is filled by zero because it is from calloc */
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

#ifdef OTA_ZST_TAR
static int validate_header(const tar_header_t *header) {
    if (strncmp(header->magic, "ustar", 5U) != 0) {
	OTA_LOGERR("wrong header\n");
	OTA_LOGERR("magic :%s version:%s\n", header->magic, header->version);
        return -1;
    }
    return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Find a file within a TAR archive.
 *
 * @param[in] tar_file: Pointer to the TAR file stream.
 *
 * @param[in] filename: The name of the file to search for in the TAR archive.
 *
 * @param[out] start_pos: Pointer to the variable where the start position of the file in the TAR archive will be stored.
 *
 * @param[out] file_size: Pointer to the variable where the size of the file in the TAR archive will be stored.
 *
 * @retval 0: File found in the TAR archive.
 * @retval <0: File not found or an error occurred.
 *
 * @data_read tar_file: Reads the content of the TAR file.
 * @data_updated start_pos, file_size: Updates the start position and size of the found file.
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int32_t find_file_in_tar(FILE *tar_file, const char *filename, long *start_pos, long *file_size) {
    tar_header_t header;
    uint64_t size = 0U;
    long pos = 0L;
    int32_t ret = -1;

    if ((tar_file == NULL) || (filename == NULL) || (start_pos == NULL) || (file_size == NULL)) {
        return ret;
    }

	errno = 0;
    pos = ftell(tar_file);
    if (pos == -1L) {
        return ret;
    }

    while (fread(&header, sizeof(header), 1U, tar_file) == 1U) {
        if (header.name[0] == '\0') {
            break;
        }

	if(validate_header(&header)) {
		break;
	}
	errno = 0;
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	size = strtoul(header.size, NULL, 8);
        if (strncmp(header.name, filename, sizeof(header.name)) == 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            *start_pos = pos + (long)TAR_BLOCK_SIZE; // 文件内容起始位置
            if (size > (uint64_t)LONG_MAX) {
                return -1; // 文件大小超出 long 类型的范围
            }
            *file_size = (long)size;
            ret = 0;
            break;
        }

        // 跳转到下一个文件头
        // size = strtoul(header.size, NULL, 8);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	pos += (long)TAR_BLOCK_SIZE + ((size + TAR_BLOCK_SIZE - 1U) / TAR_BLOCK_SIZE) * (long)TAR_BLOCK_SIZE;
        if (fseek(tar_file, pos, SEEK_SET) != 0) {
            break;
        }
    }

    return ret;
}


/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a compressed file from a TAR archive and uncompress it into a file.
 *
 * @param[in] tar_filename: The name of the TAR file to extract from.
 *
 * @param[in] compressed_name: The name of the compressed file inside the TAR archive.
 *
 * @param[in] output_filename: The output file where the extracted and uncompressed file will be saved.
 *
 * @retval 0: Success.
 * @retval <0: Failure in extraction or uncompression.
 *
 * @data_read tar_file: Reads the content of the TAR file and compressed data.
 * @data_updated output_filename: Writes the uncompressed file to the output location.
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int ota_untar_unzst_to_file(const char *tar_filename, const char *compressed_name, const char *output_filename, void (*read_cb)(ssize_t valid_burned_len)) {
	FILE *tar_file = NULL;
	FILE *dts_file = NULL;
	ZSTD_DStream *dstream = NULL;
	char *in_buf = NULL;
	char *out_buf = NULL;
	long data_start = 0;
	long data_size = 0;
	size_t init_res = 0;
	int result = -1;
	OTA_LOGINFO("output_filename :%s\n", output_filename);

	if (tar_filename == NULL || compressed_name == NULL || output_filename == NULL) {
		OTA_LOGERR("Error: Invalid input parameters.\n");
		return -1;
	}

	// Open the TAR file
	tar_file = fopen(tar_filename, "rb");
	if (tar_file == NULL) {
		perror("Failed to open TAR file");
		return -1;
	}

	// Find the target compressed file entry
	result = find_file_in_tar(tar_file, compressed_name, &data_start, &data_size);
	if (result != 0) {
		OTA_LOGERR("File not found: %s\n", compressed_name);
		(void)fclose(tar_file);
		return -1;
	}

	OTA_LOGINFO("File '%s' found in TAR file.\n", compressed_name);

	// Initialize ZSTD decompression stream
	dstream = ZSTD_createDStream();
	if (dstream == NULL) {
		OTA_LOGERR("Failed to create ZSTD stream\n");
		(void)fclose(tar_file);
		return -1;
	}

	init_res = ZSTD_initDStream(dstream);
	if (ZSTD_isError(init_res)) {
		OTA_LOGERR("ZSTD initialization failed: %s\n", ZSTD_getErrorName(init_res));
		ZSTD_freeDStream(dstream);
		(void)fclose(tar_file);
		return -1;
	}

	// Open the output file
	dts_file = fopen(output_filename, "wb");
	if (dts_file == NULL) {
		perror("Failed to create output file");
		ZSTD_freeDStream(dstream);
		(void)fclose(tar_file);
		return -1;
	}

	// Allocate buffers
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	in_buf = (char *)malloc(CHUNK_SIZE);
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	out_buf = (char *)malloc(OUTPUT_BUF_SIZE);

	if (in_buf == NULL || out_buf == NULL) {
		OTA_LOGERR("Memory allocation failed\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	// Seek to the start of the data
	if (fseek(tar_file, (long)data_start, SEEK_SET) != 0) {
		perror("Failed to seek to data start position");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	/* Decompression state tracking */
	{
		size_t total_read = 0U;
		ZSTD_inBuffer input = { in_buf, 0U, 0U };
		ZSTD_outBuffer output = { out_buf, OUTPUT_BUF_SIZE, 0U };

		/* Main decompression loop */
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		while (total_read < data_size) {
		/* Read input data */
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		const size_t remaining = data_size - total_read;
		const size_t to_read = (remaining > CHUNK_SIZE) ? 
					CHUNK_SIZE : remaining;
		const size_t read_size = fread(in_buf, 1U, to_read, tar_file);

		if (read_size != to_read) {
			(void)fprintf(stderr, "[ERROR] File read incomplete: %zu/%zu\n",
				read_size, to_read);
			result = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}

		total_read += read_size;
		input.size = read_size;
		input.pos = 0U;

		/* Decompress block */
		while (input.pos < input.size) {
			output.pos = 0U;

			const size_t ret = ZSTD_decompressStream(dstream, &output, &input);
			if (ZSTD_isError(ret)) {
				(void)fprintf(stderr, "[ERROR] Decompression failed: %s\n",
						ZSTD_getErrorName(ret));
				result = -2;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
				goto err;
			}

			/* Write decompressed data */
			if (output.pos > 0U) {
				const size_t written = fwrite(output.dst, 1U, output.pos, dts_file);
				if (written != output.pos) {
					perror("[ERROR] File write failed");
					result = -3;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
					goto err;
				}
				if (NULL != read_cb)
					read_cb((ssize_t)written);
			}
            }
        }
    }

err:
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(in_buf);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(out_buf);
	ZSTD_freeDStream(dstream);
	(void)fclose(tar_file);
	(void)fclose(dts_file);
	return result;
}


/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a file from a TAR archive to a specified location.
 *
 * @param[in] tar_file: Pointer to the TAR file stream.
 *
 * @param[in] start_pos: The start position of the file within the TAR archive.
 *
 * @param[in] file_size: The size of the file to extract from the TAR archive.
 *
 * @param[in] output_filename: The path where the extracted file will be saved.
 *
 * @retval 0: Success.
 * @retval <0: Failure in file extraction.
 *
 * @data_read tar_file: Reads the content of the TAR file.
 * @data_updated output_filename: Writes the extracted file to the specified path.
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int extract_file(FILE *tar_file, long start_pos, long file_size, const char *output_filename) {
	FILE *output_file = NULL;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	size_t bytes_remaining = file_size;
	size_t bytes_read = 0;
	size_t bytes_to_read = 0;

	// Open the output file
	output_file = fopen(output_filename, "wb");
	OTA_LOGINFO("output_filename %s\n", output_filename);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (output_file == NULL) {
		perror("Failed to open output file");
		return -1;  // Error: Failed to open output file
	}

	// Seek to the correct position in the TAR file
	if (fseek(tar_file, (long)start_pos, SEEK_SET) != 0) {
		perror("Failed to seek in TAR file");
		(void)fclose(output_file);
		return -2;  // Error: Failed to seek in TAR file
	}

	// Read and write data in chunks
	for (int i = 0; i < 100*1000; i++) { /* no file larger than 1000G*/
		bytes_to_read = (bytes_remaining < sizeof(g_mmc_buf)) ? bytes_remaining : sizeof(g_mmc_buf);

		bytes_read = fread(g_mmc_buf, 1UL, bytes_to_read, tar_file);
		if (bytes_read != bytes_to_read) {
			if (ferror(tar_file)) {
				perror("Error reading from TAR file");
				(void)fclose(output_file);
				return -3;  // Error: Error reading from TAR file
			}
		}

		if (fwrite(g_mmc_buf, 1UL, bytes_read, output_file) != bytes_read) {
			perror("Error writing to output file");
			(void)fclose(output_file);
			return -4;  // Error: Error writing to output file
		}

		bytes_remaining -= bytes_read;
		if(bytes_remaining == 0U) {
			break;
		}
	}

	// Close the output file
	(void)fclose(output_file);
	return 0;  // Success
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a specified file from a TAR archive to a target directory.
 *
 * @param[in] tar_filename: The name of the TAR archive file to extract from.
 *
 * @param[in] target_file: The name of the file to extract from the TAR archive.
 *
 * @param[in] output_dir: The target directory where the extracted file will be placed.
 *
 * @retval 0: Success.
 * @retval <0: Failure (e.g., file not found in TAR archive, unable to open TAR file, or failed to create target directory).
 *
 * @data_read tar_file: Reads the content of the TAR file.
 * @data_updated output_dir: The directory where the extracted file is written.
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int untar(const char *tar_filename, const char *target_file, const char *output_dir) {
	char output_path[256] = {0};  // Store the output path
	long start_pos = 0;
	long file_size = 0;
	FILE *tar_file = NULL;  // Initialize tar_file pointer
	int32_t result = 0;

	// Open the TAR file
	tar_file = fopen(tar_filename, "rb");
	if (tar_file == NULL) {
		OTA_LOGINFO("Failed to open TAR file %s\n", tar_filename);  // Log: Failed to open TAR file
		return -1;
	}

	// Create the target directory if it does not exist
	if (access(output_dir, F_OK) != 0) {
		if (mkdir(output_dir, 0755) != 0) {
			OTA_LOGINFO("Failed to create target directory\n");  // Log: Failed to create target directory
			(void)fclose(tar_file);
			return -1;
		}
	}

	// Find the target file's start position and size in the TAR file
	result = find_file_in_tar(tar_file, target_file, &start_pos, &file_size);
	(void)snprintf(output_path,sizeof(output_path), "%s/%s",output_dir, target_file);
	if (result == 0) {
		OTA_LOGINFO("File '%s' found in TAR file.\n", target_file);  // Log: File found
		//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
		result = extract_file(tar_file, start_pos, file_size, output_path);  // Extract the file
		if (result) {
			OTA_LOGERR("failed to extract file %s from %s\n", target_file, tar_filename);
		} else {
			OTA_LOGINFO("File extracted to '%s'.\n", output_path);  // Log: File extracted to target path
		}
	}
	else {
		OTA_LOGERR("File '%s' not found in TAR file.\n", target_file);  // Log: File  not found
	}

	// Close the TAR file
	(void)fclose(tar_file);
	return result;
}



/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Uncompress a specified file from either ZIP or TAR archive to target location.
 *
 * @param[in] src: Source archive file path containing the file to extract.
 * @param[in] file: Name of the file to extract from the archive.
 * @param[out] dest_file: Destination file information structure.
 * @param[in] read_cb: Callback function to report progress of the extraction.
 *
 * @retval 0: Success.
 * @retval -1: Unsupported archive format or extraction failure.
 *
 * @data_read src: Reads the content of the archive file.
 * @data_updated dest_file: The destination file path where extracted content is written.
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t hb_uncompress_file_to(const char *src, const char *file, ota_file_info_t *dest_file, void (*read_cb)(ssize_t valid_burned_len)) {
	if(NULL != strstr(src, "zip")) {
		return hb_unzip_file_to(src, file, dest_file, read_cb);
	}

	if(NULL != strstr(src, "tar")) {
		// TODO add size update
		return ota_untar_unzst_to_file(src, file, dest_file->path, read_cb);
	}


	return -1;
}
#endif /* OTA_ZST_TAR */
