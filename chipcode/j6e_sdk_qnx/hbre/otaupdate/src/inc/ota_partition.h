/**
 * @file ota_partition.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef __OTA_PARTITION_H__
#define __OTA_PARTITION_H__

#include <stdint.h>
#include "ota_utils.h"
#include "unzip.h"

/**
 * @struct ota_partition_info
 * @brief partition information struct
 * @NO{S21E03C04U}
 */
typedef struct ota_file_info_s {
	uint64_t     offset;
	uint64_t     size;
	ota_medium_e medium;
	char	     path[ARRAY_128];
} ota_file_info_t;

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
int32_t ota_buf_to_file(ota_file_info_t *dest_file, const char *buffer,
			uint64_t buf_len);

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
int32_t ota_file_to_buf(ota_file_info_t *ori_file, char *buffer,
			uint64_t buf_len);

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
int32_t ota_file_to_file(ota_file_info_t *ori_file, ota_file_info_t *dest_file,
			 void (*read_cb)(int fd_w, int32_t len));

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
int32_t ota_write_flashcmd(const char *cmd, void *misc_data, uint32_t data_len, uint32_t offset);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set board successful
 *
 * @param[in] sec: 0: non-secure, 1: secure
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
int32_t ota_set_bd_secure(int sec);

int32_t hb_uncompress_file_to(const char *src, const char *file, ota_file_info_t *dest_file, void (*read_cb)(ssize_t valid_burned_len));

#endif // __OTA_PARTITION_H__
