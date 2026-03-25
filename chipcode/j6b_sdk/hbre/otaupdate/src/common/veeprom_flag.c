/**
 * @file veeprom_flag.c
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>

#include "ota_log.h"
#include "ota_utils.h"
#include "veeprom_flag.h"
#include "veeprom.h"
#include "ota_partition.h"

#ifndef htole32
#define htole32(x) (x)
#endif

#define OTA_STATUS_MAGIC (0x4F544153U) /**< OTA status struct magic number */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
ota_update_owner_e g_ota_owner = (ota_update_owner_e)OTA_FLAG_NORMAL;

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Calculate the structure CRC and write the corresponding position of the structure
 *
 * @param[in] status: OTA status struct pointer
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
static int32_t crc32_calculate(ota_status_t *status)
{
	if (status == NULL)
		return -(int32_t)OTAERR_NULLPOINTER;
	status->crc32_le = htole32(CRC32((const uint8_t *)((char *)status),
					 (offsetof(ota_status_t, crc32_le))));

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Verify whether the OTA status structure is valid
 *
 * @param[in] status: OTA status struct pointer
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
static int32_t is_ota_status_valid(ota_status_t *status)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
	uint32_t crc32 = 0;
	if (status == NULL) {
		OTA_LOGERR("Invalid input parameter, null ptr\n");
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	if (status->magic != OTA_STATUS_MAGIC) {
		OTA_LOGWARN("magic number is wrong\n");
		return -(int32_t)OTAERR_IO;
	}
	crc32 = htole32(CRC32((const uint8_t *)((char *)status),
			      (offsetof(ota_status_t, crc32_le))));
	OTA_LOGINFO("veeprom crc, oricrc[%x], newcrc[%x], offset[%ld]\n",
		    status->crc32_le, crc32, offsetof(ota_status_t, crc32_le));
	if (status->crc32_le != crc32)
		return -(int32_t)OTAERR_IO;
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the ota status from veeprom partition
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t ota_read_from_veeprom(char *buffer, uint32_t buffer_len,
				     uint32_t offset)
{
	int32_t		ret;
	ota_file_info_t veeprom_info = { 0 };
	char		cur_dev_path[ARRAY_128];

	ret = get_part_device_name(VEEPROM_PARTITION_NAME, cur_dev_path,
				   veeprom_info.path, PERMANENT);
	if (ret < 0) {
		return ret;
	}

	veeprom_info.medium = OTA_EMMC;
	veeprom_info.offset = offset;

	ret = ota_file_to_buf(&veeprom_info, buffer, buffer_len);
	if (ret < 0) {
		OTA_LOGERR("veeprom flag  read failed, ret %d\n", ret);
		return ret;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief write OTA status struct to veeprom partition
 *
 * @param[in] status: OTA status struct pointer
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static int32_t ota_write_to_veeprom(const char *buffer, uint32_t buffer_len,
				    uint32_t offset)
{
	int32_t		ret;
	ota_file_info_t veeprom_info = { 0 };
	char		cur_dev_path[ARRAY_128];

	if ((ret = get_part_device_name(VEEPROM_PARTITION_NAME, cur_dev_path,
					veeprom_info.path, PERMANENT)) != 0) {
		return ret;
	}

	veeprom_info.medium = OTA_EMMC;
	veeprom_info.offset = offset;

	if ((ret = ota_buf_to_file(&veeprom_info, buffer, buffer_len)) < 0) {
		OTA_LOGERR("veeprom flag write failed, ret %d\n", ret);
		return ret;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the OTA status default value and write it to veeprom partition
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ota_init_status(ota_status_t *status)
{
	int32_t ret = 0;
	int32_t slot = -1;
	#ifdef __QNX__
	char sys_ver[ARRAY_128] = {0};
	#endif

	slot = ota_get_cur_slot();
	if (slot < 0) {
		OTA_LOGERR("Get current slot failed\n");
		return -1;
	}
	OTA_LOGINFO("cur slot %d\n", slot);
	#ifdef __QNX__
	ret = get_system_version(VERSION_FILE_PATH, sys_ver);
	if (ret < 0) {
		OTA_LOGERR("Get system version failed!\n");
		return -(int32_t)OTAERR_IO;
	}
	#endif

	status->magic = OTA_STATUS_MAGIC;
	status->up = OTA_FLAG_NORMAL;
	OTA_LOGINFO("ota_init_status, up_backup[%d]\n", status->up_backup);
	status->up_system = OTA_FLAG_NORMAL;
	status->up_middleware = OTA_FLAG_NORMAL;
	status->up_app = OTA_FLAG_NORMAL;
	status->up_param = OTA_FLAG_NORMAL;
	status->owner = NORMAL_BOOT;
	status->next_slot = (uint32_t)slot;
	#ifdef __QNX__
	status->current_slot = (uint32_t)slot;
	memset(status->current_sys_ver, 0, sizeof(status->current_sys_ver));
	memcpy(status->current_sys_ver, sys_ver, strlen(sys_ver));
	#endif
	memset(&status->update_part, 0, sizeof(status->update_part));

	ret = crc32_calculate(status);
	if (ret < 0) {
		OTA_LOGERR("ota status crc32 calculate failed\n");
		return ret;
	}

	ret = ota_write_to_veeprom((const char *)status, (uint32_t)sizeof(ota_status_t),
				   VEEPROM_OTA_STAT_OFFSET);
	if (ret < 0) {
		OTA_LOGERR("write ota status to veeprom failed\n");
		return ret;
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the value of OTA status through a flag
 *
 * @param[in] flag: OTA status flag
 * @param[in] value: pointer of value to set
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t set_veeprom_update_status(ota_veeprom_type_e flag,
					 uint32_t	   *value)
{
	int32_t	     ret = 0;
	ota_status_t status = { 0 };

	if (value == NULL) {
		OTA_LOGERR("ota status value is NULL\n");
		return -1;
	}
	ret = ota_read_from_veeprom((char *)&status, (uint32_t)sizeof(status),
				    VEEPROM_OTA_STAT_OFFSET);
	if (ret < 0) {
		return ret;
	}

	if ((ret = is_ota_status_valid(&status)) != 0) {
		OTA_LOGWARN("OTA status in veeprom is invalid, init\n");
		ret = ota_init_status(&status);
		if (ret < 0) {
			OTA_LOGERR("get ota status failed\n");
			return ret;
		}
	}

	switch (flag) {
	case OTA_VEEPROM_UPDATE_FLAG:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.up = (ota_update_flag_e)*value;
		break;
	case OTA_VEEPROM_SYS_UPDATE_FLAG:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.up_system = (ota_update_flag_e)*value;
		break;
	case OTA_VEEPROM_BAK_UPDATE_FLAG:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.up_backup = (ota_update_flag_e)*value;
		break;
	case OTA_VEEPROM_MIDDLEWARE_UPDATE_FLAG:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.up_middleware = (ota_update_flag_e)*value;
		break;
	case OTA_VEEPROM_APP_UPDATE_FLAG:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.up_app = (ota_update_flag_e)*value;
		break;
	case OTA_VEEPROM_PARAM_UPDATE_FLAG:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.up_param = (ota_update_flag_e)*value;
		break;
	case OTA_VEEPROM_OWNER:
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		status.owner = (ota_update_owner_e)*value;
		g_ota_owner = status.owner;
		break;
	case OTA_VEEPROM_EXPE_SLOT:
		status.next_slot = *value;
		break;
	case OTA_VEEPROM_PART_ARRAY:
		memcpy((void *restrict)&status.update_part, (const void* restrict)value, (size_t)sizeof(status.update_part));
		break;
	#ifdef __QNX__
	case OTA_VEEPROM_CURRENT_SLOT:
		status.current_slot = *value;
		break;
	case OTA_VEEPROM_SYS_VER:
		memset(status.current_sys_ver, 0, sizeof(status.current_sys_ver));
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
		// coverity[cert_str31_c_violation:SUPPRESS]
		memcpy(status.current_sys_ver, value, strlen((char *)value));
		break;
	#endif
	default:
		OTA_LOGERR("invalid veeprom flag\n");
		return -1;
	}
	ret = crc32_calculate(&status);
	if (ret < 0) {
		OTA_LOGERR("ota status crc32 calculate failed\n");
		return ret;
	}
	OTA_LOGINFO("veeprom: flag [%d], value [%d]\n", flag, *value);
	#ifdef __QNX__
	OTA_LOGINFO("slots write to veeprom current_slot %d next_slot %d\n", status.current_slot, status.next_slot);
	#endif
	ret = ota_write_to_veeprom((const char *)&status, (uint32_t)sizeof(ota_status_t),
				   VEEPROM_OTA_STAT_OFFSET);
	if (ret < 0) {
		OTA_LOGERR("write ota status to veeprom failed\n");
		return ret;
	}
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the value of OTA status through a flag
 *
 * @param[in] flag: OTA status flag
 * @param[out] value: pointer of value to get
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t get_veeprom_update_status(ota_veeprom_type_e flag,
					 uint32_t	   *value)
{
	int32_t	     ret = 0;
	ota_status_t status = { 0 };

	if (value == NULL) {
		OTA_LOGERR("ota status value is NULL\n");
		return -1;
	}
	ret = ota_read_from_veeprom((char *)&status, (uint32_t)sizeof(status),
				    VEEPROM_OTA_STAT_OFFSET);
	if (ret < 0) {
		return ret;
	}

	if ((ret = is_ota_status_valid(&status)) != 0) {
		OTA_LOGWARN("OTA status in veeprom is invalid, init\n");
		ret = ota_init_status(&status);
		if (ret < 0) {
			OTA_LOGERR("get ota status failed\n");
			return ret;
		}
	}

	switch (flag) {
	case OTA_VEEPROM_UPDATE_FLAG:
		*value = (uint32_t)status.up;
		break;
	case OTA_VEEPROM_SYS_UPDATE_FLAG:
		*value = (uint32_t)status.up_system;
		break;
	case OTA_VEEPROM_BAK_UPDATE_FLAG:
		*value = (uint32_t)status.up_backup;
		break;
	case OTA_VEEPROM_MIDDLEWARE_UPDATE_FLAG:
		*value = (uint32_t)status.up_middleware;
		break;
	case OTA_VEEPROM_APP_UPDATE_FLAG:
		*value = (uint32_t)status.up_app;
		break;
	case OTA_VEEPROM_PARAM_UPDATE_FLAG:
		*value = (uint32_t)status.up_param;
		break;
	case OTA_VEEPROM_OWNER:
		*value = (uint32_t)status.owner;
		break;
	case OTA_VEEPROM_EXPE_SLOT:
		*value = (uint32_t)status.next_slot;
		break;
	case OTA_VEEPROM_PART_ARRAY:
		memcpy((void *restrict)value, (const void *restrict)&status.update_part, sizeof(status.update_part));
		break;
	#ifdef __QNX__
	case OTA_VEEPROM_CURRENT_SLOT:
		*value = (uint32_t)status.current_slot;
		break;
	case OTA_VEEPROM_SYS_VER:
		//coverity[misra_c_2012_rule_21_15_violation:SUPPRESS] ## violation reason SYSSW_V_21.15_01
		// coverity[cert_str32_c_violation:SUPPRESS]
		memcpy(value, status.current_sys_ver, strlen(status.current_sys_ver));
		break;
	#endif
	default:
		OTA_LOGERR("invalid veeprom flag\n");
		return -1;
	}
	OTA_LOGINFO("update part num: [%d]\n", status.update_part.num);
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set other flags in the veeprom partition
 *
 * @param[in] flag: Flag name
 * @param[in] value: pointer of value to set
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
static int32_t set_veeprom_other_status(ota_veeprom_type_e flag,
					uint32_t	  *value)
{
	int32_t ret = 0;

	if (value == NULL) {
		OTA_LOGERR("veeprom flag value is NULL\n");
		return -1;
	}
	switch (flag) {
	// case OTA_VEEPROM_RECOVERY_STATUS:
	// 	ret = ota_write_to_veeprom((char *)value,
	// 				sizeof(struct recovery_info), VEEPROM_RECOVERY_STAT_OFFSET);
	// 	break;
	case OTA_VEEPROM_ANTI_VER:
		ret = ota_write_to_veeprom((char *)value,
					   (uint32_t)sizeof(antirollback_ver_t),
					//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
					   (uint32_t)VEEPROM_ANTI_VER_OFFSET);
		break;
	default:
		OTA_LOGERR("invalid veeprom flag\n");
		ret = -1;
		break;
	}
	if (ret < 0) {
		OTA_LOGERR("veeprom flag write failed, ret %d\n", ret);
	}
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get other flags in the veeprom partition
 *
 * @param[in] flag: Flag name
 * @param[in] value: pointer of value to set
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
static int32_t get_veeprom_other_status(ota_veeprom_type_e flag,
					uint32_t	  *value)
{
	int32_t ret = 0;

	if (value == NULL) {
		OTA_LOGERR("veeprom flag value is NULL\n");
		return -1;
	}
	switch (flag) {
	// case OTA_VEEPROM_RECOVERY_STATUS:
	// 	ret = ota_write_to_veeprom((char *)value,
	// 				sizeof(struct recovery_info), VEEPROM_RECOVERY_STAT_OFFSET);
	// 	break;
	case OTA_VEEPROM_ANTI_VER:
		ret = ota_read_from_veeprom((char *)value,
					    (uint32_t)sizeof(antirollback_ver_t),
					    VEEPROM_ANTI_VER_OFFSET);
		break;
	default:
		OTA_LOGERR("invalid veeprom flag\n");
		ret = -1;
		break;
	}
	if (ret < 0) {
		OTA_LOGERR("veeprom flag read failed, ret %d\n", ret);
	}
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set all flags in the veeprom partition
 *
 * @param[in] flag: Flag name
 * @param[in] value: pointer of value to set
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_veeprom_flag(ota_veeprom_type_e flag, uint32_t *value)
{
	if (flag < OTA_VEEPROM_SPLIT) {
		return set_veeprom_update_status(flag, value);
	} else {
		return set_veeprom_other_status(flag, value);
	}
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get all flags in the veeprom partition
 *
 * @param[in] flag: Flag name
 * @param[in] value: pointer of value to set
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_veeprom_flag(ota_veeprom_type_e flag, uint32_t *value)
{
	if (flag < OTA_VEEPROM_SPLIT) {
		return get_veeprom_update_status(flag, value);
	} else {
		return get_veeprom_other_status(flag, value);
	}
}

int32_t ota_set_up_status(ota_update_flag_e status)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_UPDATE_FLAG,
				    (uint32_t *)&status);
}

int32_t ota_get_up_status(ota_update_flag_e *status)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_UPDATE_FLAG, status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_system_up_status(ota_update_flag_e status)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_SYS_UPDATE_FLAG,
				    (uint32_t *)&status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_system_up_status(ota_update_flag_e *status)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_SYS_UPDATE_FLAG, status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_backup_up_status(ota_update_flag_e *status)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_BAK_UPDATE_FLAG, status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_backup_up_status(ota_update_flag_e status)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_BAK_UPDATE_FLAG,
				    (uint32_t *)&status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_middleware_up_status(ota_update_flag_e status)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_MIDDLEWARE_UPDATE_FLAG,
				    (uint32_t *)&status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_middleware_up_status(ota_update_flag_e *status)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_MIDDLEWARE_UPDATE_FLAG, status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_app_up_status(ota_update_flag_e status)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_APP_UPDATE_FLAG,
				    (uint32_t *)&status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_app_up_status(ota_update_flag_e *status)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_APP_UPDATE_FLAG, status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_param_up_status(ota_update_flag_e status)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_PARAM_UPDATE_FLAG,
				    (uint32_t *)&status);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_param_up_status(ota_update_flag_e *status)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_PARAM_UPDATE_FLAG, status);
}

int32_t ota_set_owner(ota_update_owner_e owner)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_OWNER, (uint32_t *)&owner);
}

int32_t ota_get_owner(ota_update_owner_e *owner)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_OWNER, owner);
}

int32_t ota_set_next_slot(uint32_t slot)
{
	OTA_LOGINFO("next slot veeprom %d\n", slot);
	return ota_set_veeprom_flag(OTA_VEEPROM_EXPE_SLOT, (uint32_t *)&slot);
}

int32_t ota_get_next_slot(uint32_t *slot)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_EXPE_SLOT, slot);
}

int32_t ota_set_part_array(update_part_t *update_part)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_PART_ARRAY,
				    (uint32_t *)update_part);
}

int32_t ota_get_part_array(update_part_t *update_part)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_PART_ARRAY,
				    (uint32_t *)update_part);
}

#ifdef __QNX__
int32_t ota_set_current_slot(uint32_t slot)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_CURRENT_SLOT, (uint32_t *)&slot);
}

int32_t ota_get_current_slot(uint32_t *slot)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_CURRENT_SLOT, slot);
}

int32_t ota_set_current_sys_version(char *sys_ver)
{
	return ota_set_veeprom_flag(OTA_VEEPROM_SYS_VER, (uint32_t *)sys_ver);
}

int32_t ota_get_current_sys_version(char *sys_ver)
{
	return ota_get_veeprom_flag(OTA_VEEPROM_SYS_VER, (uint32_t *)sys_ver);
}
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
int32_t ota_get_anti_ver_veeprom(antirollback_ver_t *ver)
{
	int32_t ret;

	if ((ret = ota_get_veeprom_flag(OTA_VEEPROM_ANTI_VER,
					(uint32_t *)ver)) != 0) {
		OTA_LOGERR("get antirollback version from veeprom failed\n");
		return ret;
	}

	if (ver->crc32_le !=
	    htole32(CRC32((const uint8_t *)ver,
			  offsetof(antirollback_ver_t, crc32_le)))) {
		OTA_LOGERR("antirollback version CRC verify failed\n");
		memset(ver, 0, sizeof(antirollback_ver_t));
		return -1;
	}
	return 0;
}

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
int32_t ota_set_anti_ver_veeprom(antirollback_ver_t *ver)
{
	int32_t ret = 0;

	if (ver == NULL) {
		return -1;
	}
	ver->crc32_le = htole32(CRC32((const uint8_t *)ver,
				      offsetof(antirollback_ver_t, crc32_le)));
	if ((ret = ota_set_veeprom_flag(OTA_VEEPROM_ANTI_VER,
					(uint32_t *)ver)) != 0) {
		OTA_LOGERR("set antirollback version to veeprom failed\n");
		return ret;
	}
	return ret;
}

int32_t ota_set_veeprom_flag_default(void)
{
	ota_status_t	   status = { 0 };
	antirollback_ver_t ver = { 0 };
	#ifndef OTA_SKIP_MAIN_BACK
	/* FOR m2b check */
	ota_update_flag_e  m2b_status = OTA_FLAG_NORMAL;

	if (ota_get_backup_up_status(&m2b_status)) {
		OTA_LOGWARN("using default m2b_status OTA_FLAG_NORMAL\n");
		m2b_status = OTA_FLAG_NORMAL;
	}
	status.up_backup = m2b_status;
	#endif

	if (ota_init_status(&status) != 0) {
		OTA_LOGERR("set ota status default failed\n");
		return -1;
	}

	if (ota_set_anti_ver_veeprom(&ver) != 0) {
		OTA_LOGERR("set antirollback version default failed\n");
		return -1;
	}

	OTA_LOGINFO("veeprom flag set default\n");

	return 0;
}

int32_t ota_write_to_veeprom_force(ota_status_t	   *status,
				   ota_file_info_t *veeprom_info)
{
	int32_t ret = 0;

	status->magic = OTA_STATUS_MAGIC;
	status->owner = OTA_TOOL;
	veeprom_info->offset += (uint64_t)VEEPROM_OTA_STAT_OFFSET;

	ret = crc32_calculate(status);
	if (ret < 0) {
		OTA_LOGERR("ota status crc32 calculate failed\n");
		return ret;
	}
	ret = ota_buf_to_file(veeprom_info, (char *)status,
			      sizeof(ota_status_t));
	if (ret < 0) {
		OTA_LOGERR("veeprom flag write failed, ret %d\n", ret);
		return ret;
	}

	return 0;
}
