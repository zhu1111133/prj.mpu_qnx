/**
 * @file ota_recovery_update.c
 *
 * @NO{S21E03C01U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
// #ifdef TEST_RECOVERY
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <fcntl.h>

#include "ota_update.h"
#include "unistd.h"
#include "up_partition.h"
#include "hobot_ota_hl.h"
#include "ota_utils.h"
#include "ota_log.h"
#include "ota_recovery_update.h"
#include "veeprom_flag.h"
#include "ota_partition.h"
#include "ota_boot_control.h"

extern ota_update_owner_e g_ota_owner; /** < ota owner of this upgrade */
static ota_status_t	  g_ota_status = { 0 }; /** < update status in veeprom */

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Get the partition offset from gpt file
 *
 * @param[in] part_name: the name of partition in system
 * @param[out] offset: The starting position of the partition on the media
 * @param[out] end: The end position of the partition on the media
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t get_offset_from_file(const char *part_name, uint64_t *offset,
				    uint64_t *end)
{
	size_t	len = 0;
	ssize_t read_len;
	uint8_t token_iter = 0;
	char   *line_ptr = NULL;
	char   *line_ptr_tmp = NULL;
	char   *token = NULL;
	char   *tokens[4] = { 0 };
	char	gpt_path[MAX_FILE_PTAH_LEN] = { 0 };
	(void)snprintf(gpt_path, sizeof(gpt_path), "%s/gpt.conf", OTA_UNZIP_PATH_TMP);

	if ((NULL == part_name) || (NULL == offset)) {
		OTA_LOGERR("input is null\n");
		return -1;
	}
	FILE *gpt_on_file = fopen(gpt_path, "r");
	if (NULL == gpt_on_file) {
		OTA_LOGERR("%s not found!\n", gpt_path);
		return -1;
	}
	/* start compare line by line */
	while ((read_len = getline(&line_ptr, &len, gpt_on_file)) != -1) {
		token_iter = 0;
		line_ptr_tmp = line_ptr;
		if (line_ptr_tmp[strlen(line_ptr_tmp) - 1U] == '\n')
			line_ptr_tmp[strlen(line_ptr_tmp) - 1U] = '\0';
		for (token = strsep(&line_ptr_tmp, ":"); token != NULL;
		     token = strsep(&line_ptr_tmp, ":")) {
			if (strlen(token) != 0U) {
				if (token[strlen(token) - 1U] == 's')
					token[strlen(token) - 1U] = '\0';
				tokens[token_iter] = token;
				token_iter++;
			}
		}
		if (strcmp(part_name, tokens[0]) != 0) {
			continue;
		}
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		*offset = (uint64_t)(atoi(tokens[1]) * (int)SECTOR_SIZE);
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		*end = (uint64_t)(atoi(tokens[2]) * (int)SECTOR_SIZE);
	}
	if (line_ptr != NULL) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(line_ptr);
		line_ptr = NULL;
	}
	if (gpt_on_file != NULL)
		(void)fclose(gpt_on_file);

	return 0;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Image burning and md5 verification in recovery mode
 *
 * @param[in] partition_info: struct: partition information
 * @param[in] dev_offset: the offset of partition in device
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
static int32_t ota_force_up_verify(partition_info_t *partition_info,
				   uint64_t	     dev_offset)
{
	int32_t		ret = 0;
	ota_file_info_t ori_file = { 0 };
	ota_file_info_t dest_file = { 0 };

	OTA_LOGINFO("start update image:%s\n", partition_info->part_file);
	(void)snprintf(ori_file.path, sizeof(ori_file.path), "%s/%s",
		 OTA_UNZIP_PATH_TMP, partition_info->part_file);
	if ((ota_check_file(ori_file.path, IMAGE_TYPE_FILE) != 0) &&
	    (ota_check_file(ori_file.path, BIN_TYPE_FILE) != 0)) {
		OTA_LOGERR("error: image file:%s not exit!\n", ori_file.path);
		return -1;
	}

	if (partition_info->medium == OTA_NOR) {
		(void)snprintf(dest_file.path, sizeof(dest_file.path), "%s",
			 NOR_DEV_PATH);
	} else if (partition_info->medium == OTA_EMMC) {
		(void)snprintf(dest_file.path, sizeof(dest_file.path), "%s",
			 EMMC_DEV_PATH);
	} else {
		OTA_LOGERR("medium [%d] is not supported\n",
			   partition_info->medium);
		return -1;
	}

	dest_file.medium = partition_info->medium;
	dest_file.offset = dev_offset;
	ori_file.size = partition_info->img_size;

	ret = ota_file_to_file(&ori_file, &dest_file, NULL);
	if (ret < 0) {
		OTA_LOGERR("burn image file:%s to device:%s failed!\n",
			   ori_file.path, dest_file.path);
		return ret;
	}

	if ((ret = verify_image_checksum_with_part(
		     partition_info->md5[0], partition_info->img_size,
		     dest_file.path, dev_offset)) < 0) {
		OTA_LOGERR("partition:%s after burn nor:%ld check md5 fail\n",
			   partition_info->part_name, dev_offset);
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Upgrading AB partitions in recovery mode
 *
 * @param[in] partition_info: struct: partition information
 * @param[in] backup_dir: the path where hsm image backup to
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
static int32_t ota_update_image_force(partition_info_t *partition_info,
				      const char       *backup_dir)
{
	int32_t	 ret = 0;
	uint64_t dev_offset = 0, dev_end = 0;
	char	 part_name[ARRAY_32 + sizeof(A_SUFFIX)] = { 0 };

	if (partition_info->type == AB) {
		(void)snprintf(part_name, sizeof(part_name), "%s%s",
			 partition_info->part_name, A_SUFFIX);
	} else {
		(void)snprintf(part_name, sizeof(part_name), "%s",
			 partition_info->part_name);
	}

	if (get_offset_from_file(part_name, &dev_offset, &dev_end) != 0) {
		OTA_LOGERR("get %s offset failed from gpt_conf\n", part_name);
		return -1;
	}

	if (NULL != strstr(part_name, HSMFW_PART_NAME) ||
	    NULL != strstr(part_name, HSMRCA_PART_NAME)) {
		if ((ret = ota_dump_partition(part_name, backup_dir,
					      NOR_DEV_PATH, dev_offset,
					      dev_end - dev_offset)) < 0) {
			OTA_LOGERR("Partition [%s] backup failed\n", part_name)
			return -1;
		}
		g_ota_status.up_backup = OTA_FLAG_BURN;
	}

	if (ota_force_up_verify(partition_info, dev_offset) < 0) {
		OTA_LOGERR("update %s failed\n", part_name);
		return -1;
	}
	OTA_LOGINFO("burn to partition [%s]\n", part_name);

	return 0;
}

/**
 * @gpt_header
 * @brief GPT header
 * @NO{S21E03C01U}
 */
typedef struct _gpt_header {
	uint64_t signature;
	uint32_t revision;
	uint32_t header_size;
	uint32_t header_crc32;
	uint32_t reserved1;
	uint64_t my_lba;
	uint64_t alternate_lba;
	uint64_t first_usable_lba;
	uint64_t last_usable_lba;
	uint8_t disk_guid[16];
	uint64_t partition_entry_lba;
	uint32_t num_partition_entries;
	uint32_t sizeof_partition_entry;
	uint32_t partition_entry_array_crc32;
} __attribute__((packed)) gpt_header;

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Upgrading GPT in recovery mode
 *
 * @param[in] gpt_main: partition info of gpt main
 * @param[in] gpt_backup: partition info of gpt backup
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
static int32_t ota_update_gpt_force(partition_info_t *gpt_main, partition_info_t *gpt_backup) {
	int32_t ret;
	ota_file_info_t ori_file = { 0 };
	ota_file_info_t dest_file = { 0 };
	gpt_header header;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
	uint32_t crc32;
	uint64_t alternate_lba;
	/* Step 1. Upgrade gpt main */
	ori_file.offset = dest_file.offset = 0;
	ori_file.size = dest_file.size = gpt_main->img_size;
	ori_file.medium = dest_file.medium = OTA_EMMC;
	(void)strncpy(ori_file.path, gpt_main->part_file, ARRAY_64);
	//coverity[misra_c_2012_rule_21_18_violation:SUPPRESS], ## violation reason SYSSW_V_21.18_01
	(void)strncpy(dest_file.path, EMMC_DEV_PATH, ARRAY_64);

	// coverity[cert_str32_c_violation:SUPPRESS]
	ret = ota_file_to_file(&ori_file, &dest_file, NULL);
	if (ret < 0) {
		OTA_LOGERR("GPT main write failed\n");
		return -1;
	}
	/* Step 2. Get the offset of GPT backup */
	ret = ota_file_to_buf(&dest_file, (char *)&header, sizeof(header));
	if (ret < 0) {
		OTA_LOGERR("Cannot get gpt main header from %s\n", EMMC_DEV_PATH);
		return -1;
	}
	crc32 = CRC32((uint8_t *)&header, sizeof(header) - sizeof(uint32_t));
	if (crc32 != header.partition_entry_array_crc32) {
		OTA_LOGERR("Verify gpt header crc failed\n");
		return -1;
	}
	alternate_lba = header.alternate_lba;
	/* Step 3. Write the backup gpt */
	ori_file.size = dest_file.size = gpt_backup->img_size;
	dest_file.offset = alternate_lba * 512u;
	ret = ota_file_to_file(&ori_file, &dest_file, NULL);
	if (ret < 0) {
		OTA_LOGERR("GPT backup write failed\n");
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief update system software in recovery mode
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated g_ota_status: ota global status
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ota_update_partition_force(void)
{
	int32_t		  ret = 0, i;
	update_info_t	 *update_info = NULL;
	partition_info_t *part_info = NULL;
	partition_info_t *gpt_main_info = NULL, *gpt_backup_info= NULL;
	char		 *part_name = NULL;

	if ((update_info = ota_get_config_info()) == NULL) {
		OTA_LOGERR("get config info error!");
		return -1;
	}

	memset(&g_ota_status, 0, sizeof(g_ota_status));
	g_ota_status.up = OTA_FLAG_BURN;
	g_ota_status.up_system = OTA_FLAG_BURN;
	g_ota_status.owner = g_ota_owner;

	/* Upgrade gpt */
	for (i = 0; i < update_info->update_size; i++) {
		part_name = update_info->update_partition[i];
		part_info = &(update_info->partition_info[i]);
		if (strncmp(part_name, "gpt_main", strlen("gpt_main")) == 0) {
			gpt_main_info = part_info;
		}
		if (strncmp(part_name, "gpt_backup", strlen("gpt_backup")) == 0) {
			gpt_backup_info = part_info;
		}
	}

	if (gpt_main_info != NULL && gpt_backup_info != NULL) {
		if (ota_update_gpt_force(gpt_main_info, gpt_backup_info) < 0) {
			OTA_LOGERR("Failed to update GPT\n");
			return -1;
		}
	}

	for (i = 0; i < update_info->update_size; i++) {
		part_name = update_info->update_partition[i];
		part_info = &(update_info->partition_info[i]);

		if (strncmp(part_name, "gpt_main", strlen("gpt_main")) == 0 ||
		    strncmp(part_name, "gpt_backup", strlen("gpt_main")) == 0) {
			continue;
		}

		if (part_info->method != IMAGE_UP) {
			OTA_LOGERR(
				"only support image upgrade method in disk upgrade\n");
			return -1;
		}

		(void)snprintf(g_ota_status.update_part.array[i], ARRAY_32, "%s",
			 part_name);
		g_ota_status.update_part.medium[i] = part_info->medium;
		g_ota_status.update_part.type[i] = part_info->type;

		ret = ota_update_image_force(part_info,
					     update_info->backup_dir);
		if (ret < 0) {
			OTA_LOGERR("partition %s upgrade failed\n",
				   part_info->part_name);
			return ret;
		}
	}
	g_ota_status.update_part.num = (uint32_t)update_info->update_size;

	OTA_LOGINFO("ota update system partition successful [force]!\n");
	return 0;
}

/**
 * @NO{S21E03C01U}
 * @ASIL{B}
 * @brief Set veeprom in recovery
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated g_ota_status: ota global status
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ota_set_veeprom_force(void)
{
	int32_t		ret = 0;
	uint64_t	dev_offset = 0, dev_end = 0;
	ota_file_info_t veeprom_info = { 0 };

	if (get_offset_from_file(VEEPROM_PARTITION_NAME, &dev_offset,
				 &dev_end) != 0) {
		OTA_LOGERR("get veeprom offset failed from gpt_conf\n");
		return -1;
	}
	g_ota_status.up = OTA_FLAG_VERIFY;
	g_ota_status.up_system = OTA_FLAG_VERIFY;
	g_ota_status.next_slot = 0;

	veeprom_info.medium = OTA_EMMC;
	veeprom_info.offset = dev_offset;

	(void)snprintf(veeprom_info.path, sizeof(EMMC_DEV_PATH), "%s", EMMC_DEV_PATH);

	ret = ota_write_to_veeprom_force(&g_ota_status, &veeprom_info);
	if (ret < 0) {
		OTA_LOGERR("veeprom flag write failed, ret %d\n", ret);
		return ret;
	}

	return 0;
}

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
int32_t ota_update_system_recovery(const char *zip_path)
{
	uint64_t img_size = 0;
	char	 config_file[MAX_FILE_PTAH_LEN] = { 0 };

	if (unzip_ota_file(zip_path, OTA_UNZIP_PATH_TMP, &img_size)) {
		return -1;
	}
	(void)snprintf(config_file, sizeof(config_file), "%s/%s", OTA_UNZIP_PATH_TMP,
		 OTA_DATA_FILE);
	if (ota_parse_config_file(config_file)) {
		OTA_LOGERR("error:ota parse config file failed!\n");
		return -1;
	}
	if (ota_verify_system_image(OTA_UNZIP_PATH_TMP)) {
		return -1;
	}
	if (verify_antirollback_version(OTA_UNZIP_PATH_TMP)) {
		return -1;
	}

	if (ota_set_slot_unbootable(0)) {
		return -1;
	}

	if (ota_update_partition_force() != 0) {
		OTA_LOGERR("recovery force upgrade failed\n");
		return -1;
	}

	if (ota_set_veeprom_force() != 0) {
		OTA_LOGERR("veeprom flag set failed\n");
		return -1;
	}

	return 0;
}
