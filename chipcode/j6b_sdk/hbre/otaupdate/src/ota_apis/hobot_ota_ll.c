/**
 * @file hobot_ota_ll.c
 *
 * @NO{S21E03C02}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <fcntl.h>
#ifdef __linux__
#include <linux/fs.h>
#endif
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <dirent.h>
#include <stdlib.h>
#include <unistd.h>

#include "ota_log.h"
#include "hobot_ota_ll.h"
#include "veeprom_flag.h"
#include "ota_boot_control.h"
#include "hb_zip.h"
#include "md5.h"

#ifdef SEC_UPDATE
#include "hb_hsm_update.h"
#endif // #ifdef SEC_UPDATE

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t	g_hsm_buffer[BUF_LEN_2M] = { 0 }; /**< HSM image buffer 2M*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint8_t	g_hsm_cert_buffer[BUF_LEN_1M] = { 0 }; /**< HSM RCA buffer 1M*/
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint32_t g_hsm_img_size = 0; /**< HSM image size */
#define bak_count  4U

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_back_slot_stat(uint8_t *value)
{
	FILE *fp = NULL;
	char buf[CMDLINE_LEN];
	char *c_option, *p;
	int i;
	int bootcount;
	size_t sz;

	if ((fp = fopen(CMDLINE, "r")) == NULL) {
		OTA_LOGERR("open back slot file: %s error\n",
			   CMDLINE);
		return -(int32_t)OTAERR_IO;
	}
	sz = fread(buf, sizeof(uint8_t), sizeof(buf), fp);
	if (sz == 0UL) {
		OTA_LOGERR("read back slot file failed\n");
		(void)fclose(fp);
		return -(int32_t)OTAERR_IO;
	}
	(void)fclose(fp);
	// coverity[cert_str32_c_violation:SUPPRESS]
	c_option = strstr(buf, BOOTCOUNT_OPTION);
	if (c_option == NULL) {
		OTA_LOGERR("cannot find c_option %s in cmdline", BOOTCOUNT_OPTION);
		return -(int32_t)OTAERR_IO;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = c_option + strlen(BOOTCOUNT_OPTION);

	for (i = 0; i < BOOT_MODE_FLAG_LEN; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if ((*(p + i) == ' ') || (*(p + i) == '\r') ||
		    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		    (*(p + i) == '\n') || (*(p + i) == '\0')) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			*(p + i) = '\0';
			break;
		}
	}
	//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
	bootcount = atoi(p);
	OTA_LOGINFO("bootcount %d\n", bootcount);
	if (bootcount > 4) {
		OTA_LOGINFO("booting from bak\n");
		*value = 1;
	} else {
		*value = 0;
		OTA_LOGINFO("booting from main\n");
	}

	return 0;
}

#ifdef __linux__
/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief Synchronization of primary and backup partitions
 *
 * @retval 0: Synchronization success
 * @retval other: Synchronization fail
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ota_sync_back_part(const char *direction)
{
	int32_t		  ret = 0;
	char		  pri_part[ARRAY_128] = { 0 };
	char		  bak_part[ARRAY_128] = { 0 };
	OTA_LOGINFO("Start to sync bak partitions with direction %s\n", direction);


	ret = ota_write_flashcmd(direction, NULL, 0, 0);

	/* partition MD5 check */
	/* check HSM FW */
	(void)snprintf(pri_part, sizeof(pri_part), "%s/%s", BYNAME_PATH,
		 HSM_FW_PRI_PART);
	(void)snprintf(bak_part, sizeof(bak_part), "%s/%s", BYNAME_PATH,
		 HSM_FW_BAK_PART);
	ret = ota_check_two_partition_md5(pri_part, bak_part, 0x800);
	if (ret < 0) {
		OTA_LOGERR("%s and %s md5 check failed\n", pri_part, bak_part);
		return ret;
	}

	/* check HSM RCA */
	(void)snprintf(pri_part, sizeof(pri_part), "%s/%s", BYNAME_PATH,
		 HSM_RCA_PRI_PART);
	(void)snprintf(bak_part, sizeof(bak_part), "%s/%s", BYNAME_PATH,
		 HSM_RCA_BAK_PART);
	ret = ota_check_two_partition_md5(pri_part, bak_part, 0x800);
	if (ret < 0) {
		OTA_LOGERR("%s and %s md5 check failed\n", pri_part, bak_part);
		return ret;
	}

	/* check keyimage */
	(void)snprintf(pri_part, sizeof(pri_part), "%s/%s", BYNAME_PATH,
		 KEYIMAGE_PRI_PART);
	(void)snprintf(bak_part, sizeof(bak_part), "%s/%s", BYNAME_PATH,
		 KEYIMAGE_BAK_PART);
	ret = ota_check_two_partition_md5(pri_part, bak_part, 0x800);
	if (ret < 0) {
		OTA_LOGERR("%s and %s md5 check failed\n", pri_part, bak_part);
		return ret;
	}

	/* check SBL */
	(void)snprintf(pri_part, sizeof(pri_part), "%s/%s", BYNAME_PATH,
		 SBL_PRI_PART);
	(void)snprintf(bak_part, sizeof(bak_part), "%s/%s", BYNAME_PATH,
		 SBL_BAK_PART);
	ret = ota_check_two_partition_md5(pri_part, bak_part, 0x800);
	if (ret < 0) {
		OTA_LOGERR("%s and %s md5 check failed\n", pri_part, bak_part);
		return ret;
	}

	return ret;
}
#else
/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief Synchronization of primary and backup partitions
 *
 * @retval 0: Synchronization success
 * @retval other: Synchronization fail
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t ota_sync_back_part(const char *direction)
{
	int32_t		  ret;
	char		  pri_part[ARRAY_128] = { 0 };
	char		  bak_part[ARRAY_128] = { 0 };
	long		  len = 0;
	unsigned char part1_md5[16] = { 0 };
	unsigned char part2_md5[16] = { 0 };
	const char	    ota_bak_part[bak_count][18] = { HSMFW_PART_NAME, HSMRCA_PART_NAME, KEYIMAGE_PART_NAME, SBL_PART_NAME };
	const uint32_t bak_size[bak_count] = {512U * 1024U, 256U * 1024U, 256U * 1024U, 512U * 1024U};
	int32_t bak_main_not_equal = 0;
	/* get boot count, check MD5 first */
	uint8_t		  bakslot;

	/* partition MD5 check */
	for (int i = 0; i < (int)bak_count; i++) {
		(void)snprintf(pri_part, sizeof(pri_part), "%s/%s", BYNAME_PATH,
		 	ota_bak_part[i]);
		(void)snprintf(bak_part, sizeof(bak_part), "%s/%s%s", BYNAME_PATH,
		 	ota_bak_part[i], "_bak");
		len = (long)bak_size[i];
		if (MD5DevPart(pri_part,  0, len, part1_md5)) {
			OTA_LOGERR("md5 %s fail\n", pri_part);
			return -1;
		}
		if (MD5DevPart(bak_part, 0, len, part2_md5)) {
			OTA_LOGERR("md5 %s fail\n", bak_part);
			return -1;
		}
		OTA_LOGINFO("main_md5: "
			"%02x%02x%02x%02x%02x%02x%02x%02x"
			"%02x%02x%02x%02x%02x%02x%02x%02x\n",
			part1_md5[0], part1_md5[1], part1_md5[2], part1_md5[3], part1_md5[4],
			part1_md5[5], part1_md5[6], part1_md5[7], part1_md5[8], part1_md5[9],
			part1_md5[10], part1_md5[11], part1_md5[12], part1_md5[13],
			part1_md5[14], part1_md5[15]);

		OTA_LOGINFO("bak_md5: "
			"%02x%02x%02x%02x%02x%02x%02x%02x"
			"%02x%02x%02x%02x%02x%02x%02x%02x\n",
			part2_md5[0], part2_md5[1], part2_md5[2], part2_md5[3],
			part2_md5[4], part2_md5[5], part2_md5[6], part2_md5[7],
			part2_md5[8], part2_md5[9], part2_md5[10], part2_md5[11],
			part2_md5[12], part2_md5[13], part2_md5[14], part2_md5[15]);
		for (int j = 0; j < (int)sizeof(part1_md5); j++) {
			if (part1_md5[j] != part2_md5[j]) {
				bak_main_not_equal = 1;
			}
		}
	}
	if (0 == bak_main_not_equal) {
		OTA_LOGINFO("back partition is equal to main partition, no need to sync\n");
		return 0;
	}

	if (ota_back_slot_stat(&bakslot) < 0) {
		OTA_LOGERR("Get bak slot failed\n");
		return -(int32_t)OTAERR_IO;
	}
	if (bakslot == 0U) {
		OTA_LOGINFO("booting from main, sync %s\n", direction);
	} else {
		OTA_LOGINFO("booting from bak, sync %s\n", direction);
	}

	ret = ota_write_flashcmd(direction, NULL, 0, 0);
	if (ret < 0) {
		OTA_LOGERR("%s with direction %s failed\n", __FUNCTION__, direction);
		return ret;
	}

	/* partition MD5 check after sync */
	for (int i = 0; i < (int)bak_count; i++) {
		(void)snprintf(pri_part, sizeof(pri_part), "%s/%s", BYNAME_PATH,
		 	ota_bak_part[i]);
		(void)snprintf(bak_part, sizeof(bak_part), "%s/%s%s", BYNAME_PATH,
		 	ota_bak_part[i], "_bak");
		len = (long)bak_size[i];
		if (MD5DevPart(pri_part,  0, len, part1_md5)) {
			OTA_LOGERR("md5 %s fail\n", pri_part);
			return -1;
		}
		if (MD5DevPart(bak_part, 0, len, part2_md5)) {
			OTA_LOGERR("md5 %s fail\n", bak_part);
			return -1;
		}
		OTA_LOGINFO("main_md5: "
			"%02x%02x%02x%02x%02x%02x%02x%02x"
			"%02x%02x%02x%02x%02x%02x%02x%02x\n",
			part1_md5[0], part1_md5[1], part1_md5[2], part1_md5[3], part1_md5[4],
			part1_md5[5], part1_md5[6], part1_md5[7], part1_md5[8], part1_md5[9],
			part1_md5[10], part1_md5[11], part1_md5[12], part1_md5[13],
			part1_md5[14], part1_md5[15]);

		OTA_LOGINFO("bak_md5: "
			"%02x%02x%02x%02x%02x%02x%02x%02x"
			"%02x%02x%02x%02x%02x%02x%02x%02x\n",
			part2_md5[0], part2_md5[1], part2_md5[2], part2_md5[3],
			part2_md5[4], part2_md5[5], part2_md5[6], part2_md5[7],
			part2_md5[8], part2_md5[9], part2_md5[10], part2_md5[11],
			part2_md5[12], part2_md5[13], part2_md5[14], part2_md5[15]);
		for (int j = 0; j < (int)sizeof(part1_md5); j++) {
			if (part1_md5[j] != part2_md5[j]) {
				OTA_LOGERR("dev:%s md5 not equal dev:%s\n",
					pri_part, bak_part);
				return -1;
			}
		}
	}

	return 0;
}
#endif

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
 * @retval other: get version failed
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_antirollback_version(char *hsm_ver, char *host_ver, int32_t len)
{
	int32_t		   ret = 0;
	antirollback_ver_t ver = { 0 };

	if ((hsm_ver == NULL) || (host_ver == NULL)) {
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	ret = get_efuse_antirollback(&ver);
	if (ret < 0) {
		OTA_LOGERR("get antirollback information in efuse failed\n");
		return ret;
	}

	if ((len < (int32_t)sizeof(ver.hsm_ver) + 1) ||
	    (len < (int32_t)sizeof(ver.host_ver) + 1)) {
		return -(int32_t)OTAERR_SHORTBUF;
	}
	(void)snprintf(hsm_ver, (size_t)len, "%d", ver.hsm_ver);
	(void)snprintf(host_ver, (size_t)len, "%d", ver.hsm_ver);

	return 0;
}

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief update antirollback version
 *
 * @retval 0: success
 * @retval other: failure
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_update_version(void)
{
	int32_t		   ret = 0;
	antirollback_ver_t new_ver = { 0 };
	antirollback_ver_t old_ver = { 0 };

	ret = ota_get_anti_ver_veeprom(&new_ver);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	if ((new_ver.hsm_up_flag == (uint8_t)0) && (new_ver.host_up_flag == (uint8_t)0)) {
		OTA_LOGINFO("no update antirollback version\n");
		ret = 0;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	if ((ret = get_efuse_antirollback(&old_ver)) < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	if (!((new_ver.hsm_ver > old_ver.hsm_ver) && (uint8_t)0 != new_ver.hsm_up_flag)) {
		new_ver.hsm_up_flag = 0;
	}

	if (!((new_ver.host_ver > old_ver.host_ver) && (uint8_t)0 != new_ver.host_up_flag)) {
		new_ver.host_up_flag = 0;
	}

	if ((ret = set_efuse_antirollback(&new_ver)) != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	memset(&old_ver, 0, sizeof(old_ver));
	if ((ret = get_efuse_antirollback(&old_ver)) != 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	if ((old_ver.host_ver != new_ver.host_ver) ||
	    (old_ver.hsm_ver != new_ver.hsm_ver)) {
		OTA_LOGERR("antirollback version update verify failed\n");
		ret = -(int32_t)OTAERR_VERIFY;
	}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief uncompress HSM package
 *
 * @param[in] zip_path: HSM package path
 * @param[out] img: uncompress path of HSM package
 *
 * @retval =0: success
 * @retval other: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_sec_uncompress(const char *zip_path, const char *img)
{
	char *token, *file_name;
	char  path_tmp[ARRAY_512] = { 0 };
	char  system_package[ARRAY_128] = { 0 };
	(void)snprintf(path_tmp, sizeof(path_tmp), "%s", zip_path);
	char *path_ptr = path_tmp;

	if (zip_path[0] == '\0') {
		OTA_LOGERR("No update file selected\n");
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	while ((token = strsep(&path_ptr, ";")) != NULL) {
		if (strcmp(token, "") == 0) {
			continue;
		}
		if (token[0] != '/') {
			OTA_LOGERR("Please use absolute path: %s\n", token);
			return -(int32_t)OTAERR_NULLPOINTER;
		}
		if (access(token, F_OK) < 0) {
			OTA_LOGERR("cannot read file: %s\n", token);
			return -(int32_t)OTAERR_IO;
		}
		file_name = ota_get_file_name(token);
		// coverity[cert_exp34_c_violation:SUPPRESS]
		if (strstr(file_name, SYSTEM_FILE_HEAD) != NULL) {
			(void)snprintf(system_package, sizeof(system_package), "%s",
				 token);
			break;
		}
	}
	if (hb_uncompress_one(system_package, OTA_UNZIP_PATH_TMP, img) != 0) {
		OTA_LOGWARN("secure img [%s] is not found\n", img);
	}
	return 0;
}

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief Get nouce based on HSM image and cert
 *
 * @param[in] img_info: The image info
 *
 * @retval =0: success
 * @retval other: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ota_hsm_init(ota_sec_img_t *img_info)
{
	int32_t	    fd_img = 0;
	int32_t	    fd_cert = 0;
	int32_t	    ret = 0;
	struct stat img_stat = { 0 };
	struct stat cert_stat = { 0 };
	ssize_t count;

	if (access(img_info->cert_path, 0)) {
		OTA_LOGERR("invalid ota auth cert path!\n");
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	if (-1 == stat(img_info->img_path, &img_stat)) {
		OTA_LOGERR("Failed get image file:%s stat\n",
			   img_info->img_path);
		return -(int32_t)OTAERR_NO_EXISTS;
	}
	g_hsm_img_size = (uint32_t)img_stat.st_size;
	if (-1 == stat(img_info->cert_path, &cert_stat)) {
		OTA_LOGERR("Failed get ota auth cert file:%s stat\n",
			   img_info->cert_path);
		return -(int32_t)OTAERR_NO_EXISTS;
	}
	fd_img = open(img_info->img_path, O_RDONLY);
	if (fd_img < 0) {
		OTA_LOGERR("open img:%s failed\n", img_info->img_path);
		return -(int32_t)OTAERR_IO;
	}
	memset(g_hsm_buffer, 0, BUF_LEN_2M);
	count = read(fd_img, g_hsm_buffer, BUF_LEN_2M);
	if (count <= 0) {
		OTA_LOGERR("read %s image error\n", img_info->img_path);
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	fd_cert = open(img_info->cert_path, O_RDONLY);
	if (fd_cert < 0) {
		OTA_LOGERR("open cert:%s failed\n", img_info->cert_path);
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err1;
	}
	memset(g_hsm_cert_buffer, 0, BUF_LEN_1M);
	count = read(fd_cert, g_hsm_cert_buffer, BUF_LEN_1M);
	if (count <= 0) {
		OTA_LOGERR("read %s cert error\n", img_info->cert_path);
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err2;
	}

#ifdef SEC_UPDATE
	ret = hb_hsm_fw_init(img_info->sec_type, g_hsm_cert_buffer,
			     cert_stat.st_size, g_hsm_buffer,
			     g_hsm_img_size - BUF_LEN_2K, img_info->nouce);
#endif // #ifdef SEC_UPDATE

err2:
	close(fd_cert);
err1:
	close(fd_img);
	return ret;
}

/**
 * @NO{S21E03C02}
 * @ASIL{B}
 * @brief check update status
 *
 * @param[in] fun: The function for checking
 * @param[in] update_status: The expected value
 *
 * @retval =0: success
 * @retval other: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_check_up_status(check_status_fun fun, ota_update_flag_e update_status)
{
	int32_t ret = 0;
	ota_update_flag_e part_status = OTA_FLAG_NORMAL;

	if (fun(&part_status) < 0) {
		OTA_LOGERR("get ota update status failed\n");
		ret = -(int32_t)OTAERR_UPDATE_STATUS;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	if (OTA_FLAG_NORMAL != part_status && (part_status != update_status)) {
		ret = -(int32_t)OTAERR_UPDATE_STATUS;
	}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}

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
int32_t ota_flash_ab_sync(update_part_t	*update_part)
{
	int32_t		ret = 0;
	uint8_t		slot = 0;

	slot = (uint8_t)ota_get_cur_slot();
	if (slot == (uint8_t)0) {
		OTA_LOGINFO("Start to sync nor partitions from A to B\n")
		ret = ota_write_flashcmd(OTHERS_A2B_CMD, NULL, 0, 0);
	} else {
		OTA_LOGINFO("Start to sync nor partitions from B to A\n")
		ret = ota_write_flashcmd(OTHERS_B2A_CMD, NULL, 0, 0);
	}
	if (ret < 0) {
		OTA_LOGERR("flash AB sync failed\n");
	}

	return ret;
}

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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ota_mmc_ab_sync(update_part_t	*update_part)
{
	int32_t ret = 0;
	char	       *part_name = NULL;
	ota_medium_e	medium = 0;
	ota_part_type_e part_type = 0;
	ota_file_info_t ori_file = { 0 };
	ota_file_info_t dest_file = { 0 };

	for (uint32_t i = 0U; i < update_part->num; i++) {
		part_name = update_part->array[i];
		medium = update_part->medium[i];
		part_type = update_part->type[i];

		if (medium != OTA_EMMC) {
			continue;
		}
		OTA_LOGINFO("sync %s\n", part_name);

		if (part_type == AB) {
			ori_file.size = 0x7ffffffffffffff;
			ret = get_part_device_name(part_name, ori_file.path,
						   dest_file.path, part_type);
			if (ret < 0) {
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto exit;
			}
			dest_file.medium = medium;
			OTA_LOGINFO("ori path: [%s]\n", ori_file.path);
			OTA_LOGINFO("dest path: [%s]\n", dest_file.path);
			ret = ota_file_to_file(&ori_file, &dest_file, NULL);
			if (ret < 0) {
				OTA_LOGERR("image burn failed\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto exit;
			}
			ret = ota_check_two_partition_md5(ori_file.path,
							  dest_file.path, 0);
			if (ret < 0) {
				OTA_LOGERR("%s and %s md5 check failed\n",
					   ori_file.path, dest_file.path);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto exit;
			}
		}
	}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}
