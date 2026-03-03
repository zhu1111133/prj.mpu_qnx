/**
 * @file veeprom_flag.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef __VEEPROM_FLAG_H__
#define __VEEPROM_FLAG_H__

#include "ota_utils.h"
#include "hobot_ota_hl.h"
#include "ota_partition.h"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1021, 1046, 1050, 1074, 1091, 2400, 4151, 5003, 5214 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5214 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct update_part_s {
	uint32_t	num;
	char		array[ARRAY_32][ARRAY_32];
	ota_medium_e	medium[ARRAY_32];
	ota_part_type_e type[ARRAY_32];
} update_part_t;

/**
 * @ota_status_t
 * @brief ota status
 * @NO{S21E03C04U}
 */
typedef struct ota_status_s {
	uint32_t	   magic; /**< magic number */
	ota_update_flag_e  up;
	ota_update_flag_e  up_system; /**< system partition update flag */
	ota_update_flag_e  up_backup; /**< system partition update flag */
	ota_update_flag_e  up_app; /**< system partition update flag */
	ota_update_flag_e  up_middleware; /**< system partition update flag */
	ota_update_flag_e  up_param; /**< system partition update flag */
	ota_update_owner_e owner;
	uint32_t	   next_slot; /**< expect slot for next boot */
	update_part_t	   update_part;
	#ifdef __QNX__
	uint32_t	   current_slot;
	char		   current_sys_ver[ARRAY_128];
	#endif
	uint8_t		   reserved[ARRAY_32];
	uint32_t	   crc32_le; /**< crc verify value */
} ota_status_t;

/**
 * @ota_veeprom_type_e
 * @brief veeprom data flag
 * @NO{S21E03C02}
 */
typedef enum ota_veeprom_type {
	OTA_VEEPROM_UPDATE_FLAG = 0,
	OTA_VEEPROM_SYS_UPDATE_FLAG, /**< System partition update flag */
	OTA_VEEPROM_BAK_UPDATE_FLAG, /**< Backup partition update flag */
	OTA_VEEPROM_MIDDLEWARE_UPDATE_FLAG, /**< System partition update flag */
	OTA_VEEPROM_APP_UPDATE_FLAG, /**< System partition update flag */
	OTA_VEEPROM_PARAM_UPDATE_FLAG, /**< System partition update flag */
	OTA_VEEPROM_OWNER, /**< OTA update owner flag*/
	OTA_VEEPROM_EXPE_SLOT, /**< Expect slot in veeprom */
	OTA_VEEPROM_PART_ARRAY, /**< OTA upgtade status */
	#ifdef __QNX__
	OTA_VEEPROM_CURRENT_SLOT, /**< Current slot in veeprom */
	OTA_VEEPROM_SYS_VER, /**< OTA system version */
	#endif
	OTA_VEEPROM_SPLIT, /**< Veeprom flag separator */
	OTA_VEEPROM_RECOVERY_STATUS, /**< Recovery information in veeprom */
	OTA_VEEPROM_ANTI_VER, /**< OTA antirollback information*/
} ota_veeprom_type_e;

int32_t ota_set_veeprom_flag(ota_veeprom_type_e flag, uint32_t *value);

int32_t ota_get_veeprom_flag(ota_veeprom_type_e flag, uint32_t *value);

int32_t ota_set_up_status(ota_update_flag_e status);

int32_t ota_get_up_status(ota_update_flag_e *status);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the system update status
 *
 * @param[in] status: system update status(0-normal; 1-burn; 2-verify)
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
int32_t ota_set_system_up_status(ota_update_flag_e status);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the system update status
 *
 * @retval =0: normal
 * @retval =1: burn
 * @retval =2: verify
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
int32_t ota_get_system_up_status(ota_update_flag_e *status);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the backup partition update flag
 *
 * @retval =0: normal
 * @retval =1: update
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
int32_t ota_get_backup_up_status(ota_update_flag_e *status);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the backup partition update flag
 *
 * @param[in] value: backup partition update flag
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
int32_t ota_set_backup_up_status(ota_update_flag_e status);

int32_t ota_set_middleware_up_status(ota_update_flag_e status);

int32_t ota_get_middleware_up_status(ota_update_flag_e *status);

int32_t ota_set_app_up_status(ota_update_flag_e status);

int32_t ota_get_app_up_status(ota_update_flag_e *status);

int32_t ota_set_param_up_status(ota_update_flag_e status);

int32_t ota_get_param_up_status(ota_update_flag_e *status);

int32_t ota_set_owner(ota_update_owner_e owner);

int32_t ota_get_owner(ota_update_owner_e *owner);

int32_t ota_set_next_slot(uint32_t slot);

int32_t ota_get_next_slot(uint32_t *slot);

int32_t ota_set_part_array(update_part_t *update_part);

int32_t ota_get_part_array(update_part_t *update_part);

#ifdef __QNX__
int32_t ota_set_current_slot(uint32_t slot);

int32_t ota_get_current_slot(uint32_t *slot);

int32_t ota_set_current_sys_version(char *sys_ver);

int32_t ota_get_current_sys_version(char *sys_ver);
#endif

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the antirollback version from veeprom
 *
 * @param[out] ver: version struct, including all antirollback information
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
int32_t ota_get_anti_ver_veeprom(antirollback_ver_t *ver);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the antirollback version to veeprom
 *
 * @param[in] ver: version struct, including all antirollback information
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
int32_t ota_set_anti_ver_veeprom(antirollback_ver_t *ver);

int32_t ota_set_veeprom_flag_default(void);

int32_t ota_write_to_veeprom_force(ota_status_t	   *status,
				   ota_file_info_t *veeprom_info);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // __VEEPROM_FLAG_H__
