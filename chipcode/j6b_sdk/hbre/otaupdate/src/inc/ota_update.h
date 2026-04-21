/**
 * @file ota_update.h
 *
 * @NO{S21E03C03U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __OTA_UPDATE_H__
#define __OTA_UPDATE_H__

#include <stdint.h>
#include "ota_utils.h"
#include "veeprom_flag.h"

/**
 * @enum package_type
 * @brief OTA package type(Presence of all_in_one and app)
 * @NO{S21E03C03U}
 */
typedef enum package_type {
	PACKAGE_ONLY_SYSTEM = 0, /**< only all_in_one package */
	PACKAGE_ONLY_APP, /**< only app package */
	PACKAGE_SYSTEM_WITH_APP, /**< all_in_one with app */
	PACKAGE_SYSTEM_EXTERN_APP, /**< all_in_one and app */
	PACKAGE_SYSTEM_APP_CONFLICT_ERR, /**< all_in_one with app and app */
	PACKAGE_TYPE_ERR, /**< Unable to correctly resolve package name */
} package_type;

uint64_t get_total_size(void);

update_part_t *get_update_part(void);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Parse and classify the packages passed in
 *
 * @param[in] zip_path: the path to process
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_g_ota_pkgs: ota packages structure
 * @data_updated g_ota_pkgs: ota packages structure
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_get_package_path(const char *zip_path);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief
 *
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_read sample_data_read1: desc for sample_data_read1
 * @data_updated g_ota_path: where ota itself is mounted
 * @data_updated g_ota_unzip_dir: ota unzipped path
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t update_ota_partition_path();

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief parse json file, get json date buffer
 *
 * @param[in] json_file: json file path string pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated g_update_info.parse_flag: update json parsing flag
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_parse_config_file(char *json_file);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief check whether the partition is successfully mounted
 *
 * @param[in] path: the partition path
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
int32_t ota_check_mount_point(const char *path);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Check OTA configuration files, image files, and partition matching
 *
 * @param[in] unzip_path: OTA package unzip path
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_update_info: OTA upgrade information structure pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_verify_system_image(const char *unzip_dir);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade system software in OTA
 *
 * @param[in] system_path: zip package path string pointer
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
int32_t ota_update_system_normal(const char *system_path);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get OTA upgrade information structure pointer
 *
 * @retval other: OTA upgrade information structure pointer
 * @retval NULL: failure
 *
 * @data_read g_update_info: OTA upgrade information structure pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
update_info_t *ota_get_config_info();

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Compare partition table files with partition information in current system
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
int32_t verify_gpt_config(const char *unzip_dir);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief verify antirollback version in image header and efuse, set version update information in veeprom
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @param[in] unzip_dir: The path where the image was uncompressed
 *
 * @data_read g_update_info: OTA upgrade information structure pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t verify_antirollback_version(const char *unzip_dir);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Check OTA configuration files, image files, and partition matching
 *
 * @param[in] unzip_path: OTA package unzip path
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_update_info: OTA upgrade information structure pointer
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// int32_t verify_image_legal(const char *unzip_path);

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade all packages
 *
 * @retval =0: success
 * @retval other: failed
 *
 * @data_read g_ota_pkgs: The upgrade packages
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_start_upgrade(void);



#endif // __OTA_UPDATE_H__
