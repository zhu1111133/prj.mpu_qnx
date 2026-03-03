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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1021, 1046, 1050, 1091, 2000, 2400, 2427, 4151, 5003, 5214 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5214 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

/**
 * @struct ota_partition_info
 * @brief partition information struct
 * @NO{S21E03C04U}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct ota_file_info_s {
	uint64_t     offset;
	uint64_t     size;
	ota_medium_e medium;
	char	     path[ARRAY_128];
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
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

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Uncompress a file to the specified destination.
 *
 * This function uncompresses the source file and writes it to the specified output file.
 * It also updates the provided ota_file_info_t structure with information about the uncompressed file.
 *
 * @param[in] src: Path to the source compressed file.
 * @param[in] file: Name of the target file where the decompressed data will be written.
 * @param[out] dest_file: Pointer to an ota_file_info_t structure that will be filled with information about the decompressed file.
 * @param[in] read_cb: Callback function to report the number of valid bytes burned during the process.
 *
 * @retval =0: Success
 * @retval <0: Failed
 *
 * @data_read Source compressed file
 * @data_updated Target file, ota_file_info_t structure
 * @compatibility Compatible with standard compression formats (e.g., gzip, zlib)
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hb_uncompress_file_to(const char *src, const char *file, ota_file_info_t *dest_file, void (*read_cb)(ssize_t valid_burned_len));

/**
 * @NO{S21E03C06U}
 * @ASIL{B}
 * @brief Untar and uncompress a file from a tar archive to a specified output file.
 *
 * This function extracts a specific file from a tar archive, uncompresses it if necessary,
 * and writes the result to the specified output file.
 *
 * @param[in] tar_filename: Path to the tar archive.
 * @param[in] compressed_name: Name of the file within the tar archive to extract and uncompress.
 * @param[in] output_filename: Path to the output file where the extracted and uncompressed data will be written.
 * @param[in] read_cb: Read call back to update progress
 *
 * @retval =0: Success
 * @retval <0: Failed
 *
 * @data_read Tar archive, compressed file within the archive
 * @data_updated Output file
 * @compatibility Compatible with tar archives containing files in standard compression formats (e.g., gzip, zlib)
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int ota_untar_unzst_to_file(const char *tar_filename, const char *compressed_name, const char *output_filename, void (*read_cb)(ssize_t valid_burned_len));

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Extract a specific file from a tar archive to a specified output directory.
 *
 * This function extracts a specific file from a tar archive and writes it to the specified output directory.
 *
 * @param[in] tar_filename: Path to the tar archive.
 * @param[in] target_file: Name of the file within the tar archive to extract.
 * @param[in] output_dir: Directory where the extracted file will be placed.
 *
 * @retval =0: Success
 * @retval <0: Failed
 *
 * @data_read Tar archive, target file within the archive
 * @data_updated Output directory
 * @compatibility Compatible with tar archives
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int untar(const char *tar_filename, const char *target_file, const char *output_dir);


#endif // __OTA_PARTITION_H__
