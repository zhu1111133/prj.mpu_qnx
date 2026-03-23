/**
 * @file up_partition.h
 *
 * @NO{S21E03C03U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef __OTA_UP_PARTITIONB_H__
#define __OTA_UP_PARTITIONB_H__
#include <stdint.h>
#include <stdbool.h>
#include "ota_utils.h"

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Verify whether the partition was successfully burned
 *
 * @param[in] md5_expect: Md5 in OTA configuration file
 * @param[in] image_size: the size of image
 * @param[in] part_dev_name: device path of partition
 * @param[in] offset: offset of images in partitions
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t verify_image_checksum_with_part(const char *md5_expect,
					uint64_t    image_size,
					const char *part_dev_name,
					uint64_t    offset);


void set_imgname(const char *imgname);
void set_progress(uint32_t progress);
void set_result(ota_update_result_e result);

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief dump partitions as image to dir path
 *
 * @param[in] part: partition name string pointer
 * @param[in] backup_dir: The path where the result is stored
 * @param[in] dev_path: The path of the partition device
 * @param[in] dev_offset: offset in the device
 * @param[in] img_size: Size of the image
 *
 * @retval =0: success
 * @retval other: failure
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_dump_partition(const char *part, const char *backup_dir,
			   const char *dev_path, uint64_t dev_offset,
			   uint64_t img_size);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Traverse OTA configuration information and update all partitions that need to be upgraded
 *
 * @param[in] ota_pack_path: the OTA pack path
 * @param[in] unzip_dir: where the OTA packages uncompressed
 * @param[in] ab_sync: where ab_sync
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_update_partitions(const char *ota_pack_path ,const char *unzip_dir, bool ab_sync);


/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade app parameter
 *
 * @param[in] unzip_dir: where the OTA packages uncompressed
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_update_param_part(const char *unzip_dir);

int32_t copy_unupgraded_ab_parts(void);

#endif //__OTA_UP_PARTITIONB_H__
