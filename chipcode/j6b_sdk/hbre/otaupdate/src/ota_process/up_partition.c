/**
 * @file up_partition.c
 *
 * @NO{S21E03C03U}
 *
 * @ASIL{QM}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <sys/wait.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#ifdef __linux__
#include <linux/fs.h>
#endif
#include <dirent.h>

#include "md5.h"
#include "ota_utils.h"
#include "hb_zip.h"
#include "ota_log.h"
#include "ota_update.h"
#include "up_partition.h"
#include "hpatch.h"
#include "veeprom_flag.h"

#define PROGRESS_START_WRITE	(15U)
#define PROGRESS_END_WRITE 		(85U)
extern int32_t	 g_pipe_fd; /**< global pipe fd*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint64_t g_len_written;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static ota_upgrade_info g_upgrade_info = { "None", UPGRADE_NOT_START, 0U};

#ifdef __QNX__
static int32_t copy_part(char *part1, char *part2);
#endif


void set_imgname(const char *imgname) {
	(void)snprintf(g_upgrade_info.part_name, sizeof(g_upgrade_info.part_name),
		 "%s", imgname);
	write(g_pipe_fd, &g_upgrade_info, sizeof(g_upgrade_info));
}

void set_progress(uint32_t progress) {
	uint32_t last_progress = g_upgrade_info.progress;

	if (last_progress != progress) {
		g_upgrade_info.progress = progress;
		write(g_pipe_fd, &g_upgrade_info, sizeof(g_upgrade_info));
	}
}

void set_result(ota_update_result_e result) {
	g_upgrade_info.result = result;
	write(g_pipe_fd, &g_upgrade_info, sizeof(g_upgrade_info));
}

/**
 * @NO{S21E03C03U}
 * @ASIL{QM}
 * @brief Set the backup partition information
 *
 * @param[in] back_array: Array pointer to the primary partition name
 * @param[in] back_part_num: The number of primary partition
 * @param[in] back_slot_num: The number of backup partition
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
// static int32_t set_bak_part_status(char *back_array, uint8_t back_part_num,
// 				   uint8_t back_slot_num)
// {
// 	return set_bak_name_array((uint32_t *)back_array) ||
// 	       set_back_type_part_num(back_part_num) ||
// 	       set_bakslot_num(back_slot_num);
// }

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get the md5 from string
 *
 * @param[in] md5_str: String that save the md5 value
 * @param[out] md5_val: the pointer of md5 value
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
static int32_t get_md5_from_string(const char *md5_str, unsigned char *md5_val)
{
	uint32_t hex_val;
	int32_t	 i;
	char	 str_val[3] = { 0 };

	if ((md5_str == NULL) || (md5_val == NULL)) {
		OTA_LOGERR("NULL input in %s\n", __func__);
		return -1;
	}
	// convert hex string to hex value array
	for (i = 0; i < MD5_LEN; i += 2) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
		(void)sscanf(memcpy(str_val, md5_str + i, 2), "%x", &hex_val);
		md5_val[i / 2] = (unsigned char)hex_val;
	}
	return 0;
}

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
			   uint64_t img_size)
{
	int32_t		ret = 0;
	ota_file_info_t ori_file = { 0 };
	ota_file_info_t dest_file = { 0 };
	char	       cmd[ARRAY_512] = { 0 };

	(void)snprintf(ori_file.path, ARRAY_128, "%s", dev_path);
	ori_file.offset = dev_offset;
	ori_file.size = img_size;

	(void)sprintf(cmd, "mkdir -p %s && touch %s/%s.img", backup_dir, backup_dir, part);
	(void)ota_system_exe(cmd);
	(void)snprintf(dest_file.path, ARRAY_128, "%s/%s.img", backup_dir, part);
	dest_file.medium = OTA_NOR;

	ret = ota_file_to_file(&ori_file, &dest_file, NULL);
	if (ret < 0) {
		OTA_LOGERR("image dump failed\n");
		return ret;
	}
	return ret;
}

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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t verify_image_checksum_with_part(const char *md5_expect,
					uint64_t    image_size,
					const char *part_dev_name,
					uint64_t    offset)
{
	unsigned char md5_dev[MD5_LEN / 2] = { 0 },
					md5_file[MD5_LEN / 2] = { 0 };

	// Get md5sum from image folder
	int32_t ret = get_md5_from_string(md5_expect, md5_file);
	if (ret != 0) {
		return -1;
	}
	// Calc partition md5sum
	ret = MD5DevPart(part_dev_name, (long)offset, (long)image_size, md5_dev);
	if (ret != 0) {
		OTA_LOGERR("Failed get md5sum of dev\n");
		return ret;
	}
	//OTA_LOGINFO("part name:%s, offset:0x%lx, size:0x%lx, exc md5:%s\n", part_dev_name, offset, image_size, md5_expect);
	OTA_LOGINFO("md5_dev: "
		    "%02x%02x%02x%02x%02x%02x%02x%02x"
		    "%02x%02x%02x%02x%02x%02x%02x%02x\n",
		    md5_dev[0], md5_dev[1], md5_dev[2], md5_dev[3], md5_dev[4],
		    md5_dev[5], md5_dev[6], md5_dev[7], md5_dev[8], md5_dev[9],
		    md5_dev[10], md5_dev[11], md5_dev[12], md5_dev[13],
		    md5_dev[14], md5_dev[15]);

	OTA_LOGINFO("md5_file: "
		    "%02x%02x%02x%02x%02x%02x%02x%02x"
		    "%02x%02x%02x%02x%02x%02x%02x%02x\n",
		    md5_file[0], md5_file[1], md5_file[2], md5_file[3],
		    md5_file[4], md5_file[5], md5_file[6], md5_file[7],
		    md5_file[8], md5_file[9], md5_file[10], md5_file[11],
		    md5_file[12], md5_file[13], md5_file[14], md5_file[15]);
	OTA_LOGINFO("\n");
	// Compare md5sum
	if (memcmp(md5_dev, md5_file, MD5_LEN / 2) != 0) {
		OTA_LOGERR("MD5 check fail!\n");
		return -1;
	}
	OTA_LOGINFO("\n");
	return 0;
}

static void progress_update(ssize_t valid_burned_len) {
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	uint32_t progress;
	#ifdef OTA_ZST_TAR
	static uint32_t cached_progress = 0;
	#endif
	g_len_written += (uint64_t)valid_burned_len;
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	progress = (uint32_t)PROGRESS_START_WRITE + (uint32_t)(
		   ((float)g_len_written / (float)get_total_size()) *
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		   (float)(PROGRESS_END_WRITE - PROGRESS_START_WRITE));
	progress =  progress > PROGRESS_END_WRITE ? PROGRESS_END_WRITE : progress;
	#ifdef OTA_ZST_TAR
	cached_progress = progress > cached_progress ? progress : cached_progress;
	set_progress(cached_progress);
	#else
	set_progress(progress);
	#endif
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static void nor_progress_update(int fd, int32_t len) {
	progress_update((ssize_t)len);
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Update partitions in full image format
 *
 * @param[in] partition_info: Partition information structure pointer
 * @param[in] backup_dir: The path where the HSM backup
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t ota_update_image(partition_info_t *partition_info, int32_t nor_sign,
				const char *backup_dir, const char *unzip_dir, const char *ota_pack_path)
{
	int32_t		ret = 0;
	uint64_t	offset = 0;
	char		cur_dev_path[ARRAY_256] = { 0 };
	ota_file_info_t ori_file = { 0 };
	ota_file_info_t dest_file = { 0 };
	long img_size;
	#ifdef OTA_ZST_TAR
	char img_name[ARRAY_64];
	#endif

	if (get_part_device_name(partition_info->part_name, cur_dev_path,
				 dest_file.path, partition_info->type)) {
		OTA_LOGERR(
			"error: get partition:%s current device path and oppsite device path failed!\n",
			partition_info->part_name);
		return -1;
	}

	(void)snprintf(ori_file.path, sizeof(ori_file.path), "%s/%s", unzip_dir,
		 partition_info->part_file);

	if (0 == strcmp(partition_info->part_name, HSMFW_PART_NAME) ||
	    0 == strcmp(partition_info->part_name, HSMRCA_PART_NAME)) {
		//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
		if (hb_uncompress_one(ota_pack_path, unzip_dir, partition_info->part_file)) {
			OTA_LOGERR("uncompress %s to %s failed\n", partition_info->part_file, unzip_dir);
			return -1;
		}
		#ifdef OTA_ZST_TAR
		remove_zst_suffix(partition_info->part_file, img_name, ARRAY_64);
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		(void)snprintf(ori_file.path, sizeof(ori_file.path), "%s/%s", unzip_dir,
		 img_name);
		#endif
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if ((img_size = get_file_size(ori_file.path)) <= 0) {
			OTA_LOGWARN("can not found part:%s image file!\n", ori_file.path);
			return -1;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		if (0 != ota_dump_partition(partition_info->part_name, backup_dir,
				      	     dest_file.path, 0, img_size)) {
			OTA_LOGERR("Partition [%s] backup failed\n", partition_info->part_name);
			return -1;
		}
		if(remove(ori_file.path) != 0){
			OTA_LOGERR("Remove %s failed\n", ori_file.path);
		}
	}

	OTA_LOGINFO("start update image:%s\n", partition_info->part_file);
	dest_file.medium = partition_info->medium;
	set_imgname(partition_info->part_file);
	if(partition_info->medium == OTA_NOR){
		if(0 != hb_uncompress_one(ota_pack_path, unzip_dir,
		 partition_info->part_file)){
			OTA_LOGERR("Uncompress %s failed\n", ori_file.path);
			return -1;
		}
		#ifdef OTA_ZST_TAR
		//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
		remove_zst_suffix(partition_info->part_file, img_name, ARRAY_64);
		(void)snprintf(ori_file.path, sizeof(ori_file.path), "%s/%s", unzip_dir,
		 img_name);
		#endif
		if ((img_size = get_file_size(ori_file.path)) <= 0) {
			img_size = 0;
			OTA_LOGWARN("can not found part:%s image file!\n", ori_file.path);
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ori_file.size = img_size;
		OTA_LOGINFO("image size: %lu\n", ori_file.size);
		ret = ota_file_to_file(&ori_file, &dest_file, nor_progress_update);
		if(remove(ori_file.path) != 0)
			OTA_LOGERR("Remove %s failed\n", ori_file.path);
	}
	else {
		ori_file.size = partition_info->md5_scope[0];
		OTA_LOGINFO("image size: %lu\n", ori_file.size);
		ret = hb_uncompress_file_to(ota_pack_path, partition_info->part_file,
					    &dest_file, progress_update);
	}
	if (ret < 0) {
		OTA_LOGERR("burn image file:%s to device:%s failed!\n",
			   ori_file.path, dest_file.path);
		return ret;
	}
	#ifndef OTA_SKIP_MAIN_BACK
	if (partition_info->type != BAK && strcmp(partition_info->part_name, "keyimage") != 0
		&& strcmp(partition_info->part_name, "keyimage_ohp") != 0
	    && 0 != verify_image_checksum_with_part(partition_info->md5[0],
					    partition_info->md5_scope[0],
					    dest_file.path, offset)) {
	#else
	/* check md5, skip those re-encrypted partitions */
	if(partition_info->medium != OTA_NOR
	    && 0 != verify_image_checksum_with_part(partition_info->md5[0],
					    partition_info->md5_scope[0],
					    dest_file.path, offset)) {
	#endif /* OTA_SKIP_MAIN_BACK */
		OTA_LOGERR("partition:%s after burn :%s check md5 fail\n",
			   partition_info->part_name, dest_file.path);
		return -1;
	}

	OTA_LOGINFO("ota update system partition:%s successful!\n",
		    partition_info->part_name);
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Update partitions in image differential format
 *
 * @param[in] partition_info: Partition information structure pointer
 * @param[in] unzip_dir: where the OTA packages uncompressed
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ota_update_image_inc(partition_info_t *partition_info,
				    const char	     *unzip_dir, const char *ota_pack_path)
{
	char img_file_path[MAX_FILE_PTAH_LEN * 2] = { 0 };
	char cur_dev_path[MAX_FILE_PTAH_LEN] = { 0 };
	char opp_dev_path[MAX_FILE_PTAH_LEN] = { 0 };
	long img_size;
	char	     img_path[ARRAY_128];

	(void)snprintf(img_path, sizeof(img_path), "%s/%s", unzip_dir, partition_info->part_file);
	OTA_LOGINFO("uncompress %s\n", img_path);
	if(0 != hb_uncompress_one(ota_pack_path, unzip_dir,
		partition_info->part_file)){
		OTA_LOGERR("Uncompress %s failed\n", partition_info->part_file);
		return -1;
	}
	set_imgname(partition_info->part_name);
	if (get_part_device_name(partition_info->part_name, cur_dev_path,
				 opp_dev_path, partition_info->type)) {
		OTA_LOGERR(
			"error: get partition:%s current device path and oppsite device path failed!\n",
			partition_info->part_name);
		return -1;
	}
	OTA_LOGINFO("%s  %s\n", unzip_dir, partition_info->part_file);
	if ((verify_image_checksum_with_part(partition_info->md5[0],
					     partition_info->md5_scope[0],
					     cur_dev_path, 0))) {
		return -1;
	}

	OTA_LOGINFO("\n");
#ifdef OTA_ZST_TAR
	remove_zst_suffix(img_path, img_file_path, ARRAY_128);
#else
	(void)snprintf(img_file_path, sizeof(img_file_path), "%s/%s", unzip_dir,
		 partition_info->part_file);
#endif
	if (ota_check_file(img_file_path, IMAGE_TYPE_FILE) != 0) {
		OTA_LOGERR("error: image file:%s not exit!\n", img_file_path);
		return -1;
	}
	OTA_LOGINFO("\n");
	if (hpatchz(cur_dev_path, img_file_path, opp_dev_path, 32*1024*1024)) {
		OTA_LOGERR("patch upgrade part %s img failed\n", cur_dev_path);
		return -1;
	}
	OTA_LOGINFO("\n");
	#ifdef OTA_ZST_TAR
		img_size = (long)partition_info->md5_scope[0];
		OTA_LOGINFO("img size: %ld\n", img_size);
	#else
		img_size = get_file_size(img_file_path);
	#endif
	progress_update(img_size);
	if (verify_image_checksum_with_part(partition_info->md5[1],
					    partition_info->md5_scope[1],
					    opp_dev_path, 0)) {
		return -1;
	}
	OTA_LOGINFO("ota incremental update:%s successful!\n", img_file_path);
	(void)remove(img_path);
	OTA_LOGINFO("removed %s\n", img_path);
	return 0;
}

#ifdef __QNX__
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_03
static int32_t ota_update_image_clone(partition_info_t *partition_info)
{
	int32_t cur_slot;
	char part1[ARRAY_256], part2[ARRAY_256];

	cur_slot = ota_get_cur_slot();
	if (cur_slot == 0) {
		OTA_LOGINFO("Current slot is A\n");
	} else {
		if (cur_slot == 1) {
			OTA_LOGINFO("Current slot is B\n");
		}
	}
	if (cur_slot < 0) {
		OTA_LOGERR("Get slot failed\n");
	}

	OTA_LOGINFO("%s is cloned to the opposite slot\n", partition_info->part_name);
	if (cur_slot == 1) {
		(void)snprintf(part1, sizeof(part1), "%s%s%s", BYNAME_PATH, partition_info->part_name, "_b");
		(void)snprintf(part2, sizeof(part2), "%s%s%s", BYNAME_PATH, partition_info->part_name, "_a");
	} else {
		(void)snprintf(part1, sizeof(part1), "%s%s%s", BYNAME_PATH, partition_info->part_name, "_a");
		(void)snprintf(part2, sizeof(part2), "%s%s%s", BYNAME_PATH, partition_info->part_name, "_b");
	}
	if (copy_part(part1, part2) < 0) {
		OTA_LOGERR("Failed to clone %s to the opposite\n", partition_info->part_name);
		return -1;
	}
	OTA_LOGINFO("Start to check md5 of %s and %s\n", part1, part2);
	if (ota_check_two_partition_md5(part1, part2, 0) != 0) {
		OTA_LOGERR("Copy %s to oppsite failed\n", partition_info->part_name);
		return -1;
	}

	return 0;
}
#endif /* ndef __linux__*/

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Traverse OTA configuration information and update all partitions that need to be upgraded
 *
 * @param[in] ota_pack_path: path of the ota package
 * @param[in] unzip_dir: where the OTA packages uncompressed
 * @param[in] ab_sync: wheater ab sync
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
int32_t ota_update_partitions(const char *ota_pack_path ,const char *unzip_dir, bool ab_sync)
{
	int32_t		  ret = 0, i;
	char		 *part_name = NULL;
	update_info_t	 *update_info = NULL;
	partition_info_t *part_info = NULL;
	update_part_t	 *update_part = NULL;
	char img_path[ARRAY_512];

	if ((update_info = ota_get_config_info()) == NULL) {
		OTA_LOGERR("get config info error!");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	if ((update_part = get_update_part()) == NULL) {
		OTA_LOGERR("get update part error!");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	OTA_LOGINFO("PART NUM:%d\n", update_info->update_size);
	for (i = 0; i < update_info->update_size; i++) {
		part_name = update_info->update_partition[i];
		part_info = &(update_info->partition_info[i]);

		if (strncmp(part_name, "gpt_main", strlen("gpt_main")) == 0 ||
		    strncmp(part_name, "gpt_backup", strlen("gpt_main")) == 0) {
			continue;
		}

		switch (part_info->method) {
		case IMAGE_UP:
			(void)snprintf(img_path, sizeof(img_path), "%s/%s", unzip_dir, part_info->part_file);
			ret = ota_update_image(
				part_info, update_info->nor_sign, update_info->backup_dir, unzip_dir, ota_pack_path);
			break;
		case IMAGE_DIFF_UP:
			ret = ota_update_image_inc(part_info, unzip_dir, ota_pack_path);
			break;
		#ifdef __QNX__
		case CLONE_IMGAE:
			if (part_info->type == BAK)
				continue;
			else if ((part_info->type == AB) && (part_info->medium == OTA_EMMC)) {
				ret = ota_update_image_clone(part_info);
			} else {
				OTA_LOGERR("Partition %s part_type is wrong\n", part_name);
			}
			break;
		#endif
		default:
			OTA_LOGERR(
				"only support image and image diff upgrade method\n");
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err;
		}
		update_part->medium[update_part->num] = part_info->medium;
		update_part->type[update_part->num] = part_info->type;
		(void)snprintf(update_part->array[update_part->num],
			 sizeof(update_part->array[update_part->num]), "%s",
			 part_name);
		update_part->num++;
	}

	if (ab_sync && (ret = ota_set_part_array(update_part)) != 0) {
		OTA_LOGERR("set update part array in veeprom failed\n")
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	OTA_LOGINFO("ota update system partition successful!\n");
err:
	return ret;
}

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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ota_update_param_part(const char *unzip_dir)
{
	int32_t	       ret = 0;
	update_part_t *update_part = NULL;
	char	       cur_dev_path[ARRAY_256] = { 0 };
	char	       opp_dev_path[ARRAY_256] = { 0 };
	char	       cmd[ARRAY_512] = { 0 };

	if (get_part_device_name(APP_PARAM_PART_NAME, cur_dev_path,
				 opp_dev_path, AB)) {
		OTA_LOGERR(
			"error: get partition:%s current device path and oppsite device path failed!\n",
			APP_PARAM_PART_NAME);
		return -1;
	}
	if ((update_part = get_update_part()) == NULL) {
		OTA_LOGERR("get update part error!");
		return -1;
	}
	OTA_LOGINFO("CUR DEV:%s, opp dev:%s,type:AB\n", cur_dev_path,
		    opp_dev_path);

	(void)snprintf(cmd, sizeof(cmd), "mkdir -p %s", APP_PARAM_UNZIP_DIR);
	ret = ota_system_exe(cmd);
	if (ret < 0) {
		OTA_LOGERR("error: execute '%s' failed\n", cmd);
		return ret;
	}

	(void)snprintf(cmd, sizeof(cmd), "mount -t ext4 %s %s", opp_dev_path,
		 APP_PARAM_UNZIP_DIR);
	ret = ota_system_exe(cmd);
	if (ret < 0) {
		OTA_LOGERR("error: execute '%s' failed\n", cmd);
		return ret;
	}

	/* param_update.sh app_param mnt */
	(void)snprintf(cmd, sizeof(cmd),
		 "sh %s/param_update.sh %s/app_param %s > /dev/console 2>&1",
		 unzip_dir, unzip_dir, APP_PARAM_UNZIP_DIR);
	ret = ota_system_exe(cmd);
	if (ret < 0) {
		OTA_LOGERR("error: execute '%s' failed\n", cmd);
		return ret;
	}

	(void)snprintf(cmd, sizeof(cmd), "umount %s", APP_PARAM_UNZIP_DIR);
	ret = ota_system_exe(cmd);
	if (ret < 0) {
		OTA_LOGERR("error: execute '%s' failed\n", cmd);
		return ret;
	}

	update_part->medium[update_part->num] = OTA_EMMC;
	update_part->type[update_part->num] = AB;
	(void)snprintf(update_part->array[update_part->num],
		 sizeof(update_part->array[update_part->num]), "%s",
		 APP_PARAM_PART_NAME);
	update_part->num++;
	ret = ota_set_part_array(update_part);
	if (ret < 0) {
		OTA_LOGERR("set update part array in veeprom failed\n")
		return ret;
	}
	return 0;
}

static int32_t copy_part(char *part1, char *part2) {
	ota_file_info_t src, dst;

	src.offset = dst.offset = 0;
	src.size = dst.size = UINT64_MAX;
	src.medium = dst.medium = OTA_EMMC;
	(void)snprintf(src.path, sizeof(src.path), "%s", part1);
	(void)snprintf(dst.path, sizeof(dst.path), "%s", part2);
	if (ota_file_to_file(&src, &dst, NULL) < 0) {
		return -1;
	}
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t copy_unupgraded_ab_parts(void) {
	char abparts[GPT_ENTRY_MAX][MAX_FILE_PTAH_LEN];
	update_part_t *update_part = NULL;
	int i;
	uint32_t j;
	char part1[ARRAY_256], part2[ARRAY_256];
	int32_t update_slot;

	memset(abparts, 0, sizeof(abparts));
	if (get_all_ab_partitions(abparts) < 0) {
		OTA_LOGERR("get ab partitions failed\n");
		return -1;
	}

	if ((update_part = get_update_part()) == NULL) {
		OTA_LOGERR("get update part error!");
		return -1;
	}

	update_slot = ota_get_update_slot();
	if (update_slot != 0 && update_slot != 1) {
		OTA_LOGERR("Get update slot failed\n");
		return -1;
	}

	for (i = 0; i < (int)GPT_ENTRY_MAX; i++) {
		if (strncmp(abparts[i], "", 1) == 0) {
			continue;
		}
		for (j = 0; j < update_part->num; j++) {
			if (update_part->type[j] != AB ||
			    update_part->medium[j] == OTA_NOR) {
				continue;
			}
			if (strncmp(abparts[i], update_part->array[j], MAX_FILE_PTAH_LEN) == 0) {
				break;
			}
		}
		if (j == update_part->num) { /* Need copy */
			OTA_LOGINFO("Copy %s to the opposite slot\n", abparts[i]);
			#ifdef __QNX__
			if (strlen(BYNAME_PATH) + strlen(abparts[i]) + strlen("_b") >= sizeof(part1)) {
				OTA_LOGERR("part name trunctated")
				return -1;
			}
			if (strlen(BYNAME_PATH) + strlen(abparts[i]) + strlen("_a") >= sizeof(part2)) {
				OTA_LOGERR("part name trunctated")
				return -1;
			}
			#endif
			if (update_slot == 0) {
				(void)snprintf(part1, sizeof(part1), "%s%s%s", BYNAME_PATH, abparts[i], "_b");
				(void)snprintf(part2, sizeof(part2), "%s%s%s", BYNAME_PATH, abparts[i], "_a");
			} else {
				(void)snprintf(part1, sizeof(part1), "%s%s%s", BYNAME_PATH, abparts[i], "_a");
				(void)snprintf(part2, sizeof(part2), "%s%s%s", BYNAME_PATH, abparts[i], "_b");
			}
			if (copy_part(part1, part2) < 0) {
				OTA_LOGERR("Failed to copy %s to the opposite\n", abparts[i]);
				return -1;
			}
			OTA_LOGINFO("Start to check md5 of %s and %s\n", part1, part2);
			if (ota_check_two_partition_md5(part1, part2, 0) != 0) {
				OTA_LOGERR("Copy %s to oppsite failed\n", abparts[i]);
				return -1;
			}
		}
	}
	return 0;
}
