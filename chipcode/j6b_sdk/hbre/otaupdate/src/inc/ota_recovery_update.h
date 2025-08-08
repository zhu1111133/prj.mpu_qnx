/**
 * @file ota_recovery_update.h
 *
 * @NO{S21E03C01U}
 *
 * @ASIL{QM}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __OTA_SERVICE_OTA_RECOVERY_UPDATE_H__
#define __OTA_SERVICE_OTA_RECOVERY_UPDATE_H__

#include <stdint.h>

#define REOCVERY_MAX_PACKAGE_PATH_LEN \
	64 /**< Maximum length of ota packet path, 64 bytes*/

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade system software in OTA for recovery mode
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
int32_t ota_update_system_recovery(const char *zip_path);

#endif //__OTA_SERVICE_OTA_RECOVERY_UPDATE_H__
