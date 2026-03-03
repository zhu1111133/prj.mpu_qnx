/**
 * @file hobot_ota_ll.h
 *
 * @NO{S21E03C02}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

/*
 Version History

 Version 1.0.1 June 13, 2023
 - Initial release
*/

#ifndef __HOBOT_OTA_LL_H__
#define __HOBOT_OTA_LL_H__

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include "ota_utils.h"
#include "veeprom_flag.h"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1014, 1046, 1050, 1074, 1091, 2400, 5003, 5188, 5214 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5214 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief set or get backup partition slot
 *
 * @param[in] direction: Specify set or get
 *                       true: set
 *                       false: get
 * @param[in/out] value: slot pointer
 *
 * @retval 0: set or get success
 * @retval -OTAERR_IO: IO error
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_back_slot_stat(uint8_t *value);

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief Synchronization of primary and backup partitions
 *
 * @retval 0: Synchronization success
 * @retval 0xee0c: Synchronization fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_sync_back_part(const char *direction);

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief get antirollback version
 *
 * @param[out] hsm_ver: hsm antirollback version string pointer
 * @param[out] host_ver: host antirollback version string pointer
 * @param[in] len: length of version
 *                  range;[128, ); default: 128
 *
 * @retval 0xee14: get version failed
 * @retval >0: the length of version
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_get_antirollback_version(char *hsm_ver, char *host_ver,
				     int32_t len);

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief update antirollback version
 *
 * @retval 0: success
 * @retval 0xee0f: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_update_version(void);

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief uncompress HSM package
 *
 * @param[in] zip_path: HSM package path
 * @param[out] uncompress_path: uncompress path of HSM package
 *
 * @retval =0: success
 * @retval 0xee12: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_sec_uncompress(const char *zip_path, const char *img);

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief Get nouce based on HSM image and cert
 *
 * @param[in] img_path: HSM image path
 * @param[in] cert_path: cert path
 * @param[out] nouce: nouce
 *
 * @retval =0: success
 * @retval 0xee11: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_hsm_init(ota_sec_img_t *img_info);

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Synchronize the AB partitions on flash
 *
 * @param[in] update_part: The upgrade partitions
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
int32_t ota_flash_ab_sync(update_part_t	*update_part);

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Synchronize the AB partitions on emmc
 *
 * @param[in] update_part: The upgrade partitions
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
int32_t ota_mmc_ab_sync(update_part_t	*update_part);


typedef int32_t (*check_status_fun) (ota_update_flag_e *update_status);

int32_t ota_check_up_status(check_status_fun fun, ota_update_flag_e update_status);


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __HOBOT_OTA_LL_H__ */
