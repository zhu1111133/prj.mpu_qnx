/**
 * @file ota_utils.c
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include <sys/file.h>
#include <sys/statvfs.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#ifdef __linux__
#include <linux/fs.h>
#endif
#include <ctype.h>
#include <regex.h>

#include "ota_utils.h"
#include "ota_log.h"
#include "veeprom_flag.h"
#include "ota_boot_control.h"
#include "md5.h"
#include "hb_zip.h"

#ifdef ANTIROLLBACK // ANTIROLLBACK
#include "hb_efuse.h"
#include "efuse_write_key.h"
#endif // ANTIROLLBACK

#define CRC_CCITT (0x1021U) /**< CRC16 CCITT */
#define OTA_RUNTIME_CONFIG "/etc/runtime_config"
#define IGNORE_SYS_VER_FORMAT_ERROR

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static uint32_t hb_efuse_hsm_anti_update(void)
{
	OTA_LOGINFO("update hsm antirollback version\n")
	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static uint32_t hb_efuse_hsm_anti_read(uint32_t *anti_num)
{
	OTA_LOGINFO("read hsm antirollback version\n")
	return 0;
}

static int32_t g_lockfd = -1; /**< File lock file descriptor */

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Run shell commands
 *
 * @param[in] cmd: Shell command string pointer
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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int32_t ota_system_exe(const char *cmd)
{
	/*执行系统命令，*/
	pid_t status;
	if (cmd == NULL) {
		OTA_LOGERR("system cmd is NULL!\n");
		return -1;
	}
	// coverity[cert_env33_c_violation:SUPPRESS]
	status = system(cmd);
	if (status == -1) {
		OTA_LOGERR("execute cmd:%s failed!\n", cmd);
		return -1;
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (WIFEXITED(status)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			if (0 == WEXITSTATUS(status)) {
				OTA_LOGDEBUG("execute cmd:%s success!\n",
					     cmd);
				return 0;
			}
		}
	}
	OTA_LOGERR("execute cmd:%s failed!\n", cmd);
	return -1;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Calculate the CRC16 verify value
 *        CRC-CCITT 0x1021
 *
 * @param[in] buf: Calculated data buffer
 * @param[in] size: size of buffer
 *
 * @retval >0: CRC verify value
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
uint16_t CRC16(const uint8_t *buf, size_t size)
{
	uint32_t crc = 0xffff;
	while (size-- != (size_t)0) {
		for (uint8_t i = 0x80; i != (uint8_t)0; i /= (uint8_t)2) {
			crc *= 2U;
			if ((crc & 0x10000U) !=
			    0U) //上一位CRC乘 2后，若首位是1，则除以 0x11021
				crc ^= 0x11021U;

			if ((*buf & i) !=
			    (uint8_t)0) //如果本位是1，那么CRC = 上一位的CRC + 本位/CRC_CCITT
				crc ^= CRC_CCITT;
		}
		buf++;
	}
	uint16_t retCrc = (uint16_t)(crc & 0xffffU);
	return retCrc;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Calculate the CRC32 verify value
 *
 * @param[in] buf: Calculated data buffer
 * @param[in] size: size of buffer
 *
 * @retval >0: CRC verify value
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
uint32_t CRC32(const uint8_t *buf, size_t size)
{
	static uint32_t crc_table[256] = { 0 };
	uint32_t	ret = (uint32_t)-1; /* FIX change here */
	size_t		i;

	// Compute the CRC-32 table only once.
	if ((uint32_t)0 == crc_table[1]) {
		for (i = 0; i < 256U; ++i) {
			uint32_t crc = (uint32_t)i;
			for (uint32_t j = 0; j < 8U; ++j) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				uint32_t mask = -(crc & 1U);
				crc = (crc >> 1) ^ (0xEDB88320 & mask);
			}
			crc_table[i] = crc;
		}
	}
	for (i = 0; i < size; ++i) {
		ret = (ret >> 8) ^ crc_table[(ret ^ buf[i]) & 0xFFU];
	}

	return ~ret;
}

/**
 * @NO{S21E03C04}
 * @ASIL{B}
 * @brief Get the file lock
 *
 * @retval 0: get file lock successfully
 * @retval -1: get file lock failed
 *
 * @data_read g_lockfd: File lock file descriptor
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t get_file_lock(char *lock_file)
{
	int32_t lockfd;
	#ifdef __QNX__
	struct flock lock;
	lock.l_type = F_WRLCK;
	lock.l_whence = SEEK_SET;
	lock.l_start = 0;
	lock.l_len = 0;
	#endif

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	lockfd = open(lock_file, O_WRONLY | O_CREAT, 0766);
	if (lockfd == -1) {
		OTA_LOGERR("open file %s failed.\n", lock_file);
		return -1;
	}
	#ifdef __linux__
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (flock(lockfd, LOCK_EX | LOCK_NB) == 0) {
	#else
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (fcntl(lockfd, F_SETLK, &lock) == 0) {
	#endif
		OTA_LOGINFO("lock file %s successfully.\n", lock_file);
		g_lockfd = lockfd;
		return 0;
	} else {
		OTA_LOGERR("file %s is already locked.\n", lock_file);
		OTA_LOGERR("ota doesn't support multiple processes.\n");
		close(lockfd);
		return -1;
	}
}

/**
 * @NO{S21E03C04}
 * @ASIL{B}
 * @brief Release the file lock
 *
 * @retval 0: release file lock successfully
 * @retval -1: release file lock failed
 *
 * @data_read g_lockfd: File lock file descriptor
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t put_file_lock(char *lock_file)
{
	int ret = 0;
	#ifdef __QNX__
	struct flock lock;
	lock.l_type = F_UNLCK;
	lock.l_whence = SEEK_SET;
	lock.l_start = 0;
	lock.l_len = 0;
	#endif /* __linux__ */
	if (g_lockfd == -1)
		return -1;
	#ifdef __QNX__
	if (fcntl(g_lockfd, F_SETLKW, &lock) == 0) {
	#else
	if (flock(g_lockfd, LOCK_UN) == 0) {
	#endif
		OTA_LOGINFO("unlock file %s successfully\n", lock_file);
		ret = 0;
	} else {
		OTA_LOGERR("unlock file %s failed\n", lock_file);
		ret = -1;
	}
	close(g_lockfd);
	g_lockfd = -1;
	return ret;
}

#ifdef OTA_REGEX_VERSION
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the system version
 *
 * @param[in] version_str: system version file path string pointer
 * @param[out] verbuf: Buffer to store contents of parsed system version
 *
 * @retval >=0: length of result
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
static int32_t extract_date(const char* version_str, char *verbuf, size_t verbuf_size) {
	int ret = -1;
	// regex：str + space + str + space + yyyymmdd-hhmmss + space + anything (reserved for further additions)
    const char* pattern = "^[^ ]+ [^ ]+ ([0-9]{8}-[0-9]{6})( .*)?$";
	regex_t regex;
	regmatch_t matches[2];  // matches[0]: whole match, matches[1]: captured group

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (version_str == NULL || verbuf == NULL || verbuf_size == 0) {
		OTA_LOGERR("NULL pointer or zero buffer size\n");
		return -1;
	}

	OTA_LOGINFO("version_str: %s\n", version_str);
	OTA_LOGINFO("version len: %zu\n", strlen(version_str));

	// Compile the regular expression
	if (regcomp(&regex, pattern, REG_EXTENDED) != 0) {
		OTA_LOGINFO("Could not compile regex\n");
		return -1;
	}

	// Execute the regular expression to find a match
	if (regexec(&regex, version_str, 2, matches, 0) == 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int start = matches[1].rm_so;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		int end = matches[1].rm_eo;
		int extracted_len = end - start;

		if ((size_t)extracted_len >= verbuf_size) {
			OTA_LOGINFO("Buffer too small to hold extracted date. Need %d bytes, but buffer size is %zu\n",
				extracted_len, verbuf_size);
			ret = -3;  // Buffer too small
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
			strncpy(verbuf, version_str + start, extracted_len);
			verbuf[extracted_len] = '\0';  // Null-terminate
			ret = extracted_len;
			OTA_LOGINFO("Extracted version date: %s\n", verbuf);
		}
	} else {
		OTA_LOGINFO("No match found. Expected format: <field1> <field2> yyyymmdd-hhmmss <field3> <field4> ... (e.g., a b 20240315-102345 c d ...)\n");
		ret = -2;  // No match
	}

	regfree(&regex);
	return ret;
}
#endif

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the system version
 *
 * @param[in] ver_path: system version file path string pointer
 * @param[out] verbuf: Buffer to store contents of system version file
 *
 * @retval >=0: length of result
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_03
int32_t get_system_version(const char *ver_path, char *verbuf)
{
	int32_t ver_len = 0;
	char	ver_tmp[MAX_VERSION_LEN] = { 0 };
	FILE   *fpread;
	long	size_len = 0;
	#ifdef OTA_REGEX_VERSION
	char 	ver_extracted[MAX_VERSION_LEN] = { 0 };
	#else
	char   *strtmp = NULL;
	char   *token;
	#endif

	if (ver_path == NULL) {
		OTA_LOGERR("version path is NULL!\n");
		return -1;
	}
	if ((fpread = fopen(ver_path, "rb")) == NULL) {
		OTA_LOGERR("open ver_path:%s error!\n", ver_path);
		return -1;
	}
	(void)fseek(fpread, 0, SEEK_END);
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
	size_len = ftell(fpread);
	//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	(void)fseek(fpread, 0, SEEK_SET);
	if (size_len < 0 || size_len > MAX_VERSION_LEN|| fread(ver_tmp, sizeof(char), (size_t)size_len, fpread) != (uint64_t)size_len) {
		OTA_LOGERR("read %s version error!\n", ver_path);
		ver_len = -2;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}

	#ifdef OTA_REGEX_VERSION
	if (ver_tmp[strlen(ver_tmp) - 1UL] == '\n' ||
	    ver_tmp[strlen(ver_tmp) - 1UL] == '\r') {
		ver_tmp[strlen(ver_tmp) - 1UL] = '\0';
	}
	ver_len = extract_date(ver_tmp, ver_extracted, MAX_VERSION_LEN);
	(void)snprintf(verbuf, MAX_VERSION_LEN, "%s", ver_extracted);
	#else
	strtmp = strstr(ver_tmp, "20");
	if (strtmp == NULL) {
		OTA_LOGERR("version:%s is format error!\n", ver_tmp);
#ifdef IGNORE_SYS_VER_FORMAT_ERROR
		OTA_LOGINFO("Ignore system version format error!\n");
		return 0;
#else
		//coverity[misra_c_2012_rule_22_1_violation:SUPPRESS], ## violation reason SYSSW_V_22.1_01
		ver_len = -2;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
#endif
	}

	token = strsep(&strtmp, " ");
	if (token == NULL) {
		OTA_LOGERR("version:%s is NULL error!\n", ver_tmp);
		return -1;
	}
	if (token[strlen(token) - 1UL] == '\n' ||
	    token[strlen(token) - 1UL] == '\r') {
		token[strlen(token) - 1UL] = '\0';
	}
	ver_len = (int32_t)strlen(token);
	(void)snprintf(verbuf, MAX_VERSION_LEN, "%s", token);
	#endif

err_close:
	(void)fclose(fpread);
	return ver_len;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Uncompress the upgrade program called ota_process from zip_path
 *
 * @param[in] zip_path: ota package path
 * @param[out] process_path: a buffer to store the path after decompression of ota_process
 * @param[in] len: length of process_path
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
int32_t get_ota_process(const char *zip_path, char *process_path, uint32_t len)
{
	char *token;
	char  path_tmp[512] = { 0 };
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
			return -(int32_t)OTAERR_NO_EXISTS;
		}
		if (hb_uncompress_one(token, PROCESS_PATH, PROCESS_NAME) != 0) {
			OTA_LOGERR("get system upgrade process [%s] failed\n",
				   PROCESS_NAME);
			return -(int32_t)OTAERR_UNZIP;
		}
		(void)snprintf(process_path, len, "%s/%s", PROCESS_PATH,
			 PROCESS_NAME);
		return 0;
	}
	return -(int32_t)OTAERR_NULLPOINTER;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the partition device path, If it is a backup type and permanent partition, the device path is returned in "cur_dev_path"
 *
 * @param[in] part_name: partition name string pointer
 * @param[out] cur_dev_path: The path of the partition device currently running on the system
 * @param[out] opp_dev_path: The path of the partition device relative to the current system operation
 * @param[in] ota_part_type_e:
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
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t get_part_device_name(const char *part_name, char *cur_dev_path,
			     char *opp_dev_path, ota_part_type_e type)
{
	int32_t update_slot = -1;

	if ((NULL == cur_dev_path) || (NULL == part_name) || (NULL == opp_dev_path)) {
		OTA_LOGERR("dev path or part name is empty\n");
		return -1;
	}
	if (type == AB) {
		update_slot = ota_get_update_slot();
		if (update_slot == 0) {
			(void)snprintf(cur_dev_path, MAX_FILE_PTAH_LEN, "%s%s%s",
				 BYNAME_PATH, part_name, B_SUFFIX);
			(void)snprintf(opp_dev_path, MAX_FILE_PTAH_LEN, "%s%s%s",
				 BYNAME_PATH, part_name, A_SUFFIX);
		} else if (update_slot == 1) {
			(void)snprintf(cur_dev_path, MAX_FILE_PTAH_LEN, "%s%s%s",
				 BYNAME_PATH, part_name, A_SUFFIX);
			(void)snprintf(opp_dev_path, MAX_FILE_PTAH_LEN, "%s%s%s",
				 BYNAME_PATH, part_name, B_SUFFIX);
		} else {
			OTA_LOGERR("get update slot error\n");
			return -1;
		}
	} else {
		(void)snprintf(opp_dev_path, MAX_FILE_PTAH_LEN, "%s%s", BYNAME_PATH,
			 part_name);
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether the file exists and is formatted correctly
 *
 * @param[in] package_path: package path string pointer
 * @param[in] suffix: file format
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
int32_t ota_check_file(const char *package_path, const char *suffix)
{
	if ((NULL == package_path) || (NULL == suffix)) {
		return -1;
	}
	if (0 != access(package_path, F_OK)) {
		OTA_LOGERR("ota upgrde file:%s not exist!\n", package_path);
		return -1;
	}
	if (0 == is_xxx_file(package_path, suffix)) {
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the free space
 *
 * @param[in] path: The path to the device file for the partition
 *
 * @retval other: free space of partition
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
int64_t get_free_space(char *path)
{
	struct statvfs cur;
	if (NULL == path) {
		OTA_LOGERR("path is NULL!\n");
		return -1;
	}
	if (statvfs(path, &cur)) {
		OTA_LOGERR("Stat from %s failed!\n", path);
	}
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	return (int64_t)(cur.f_bsize * cur.f_bavail);
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the file size
 *
 * @param[in] file_path: file path string pointer
 *
 * @retval other: file size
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
long get_file_size(const char *file_path)
{
	struct stat file_stat;

	if (file_path == NULL) {
		OTA_LOGERR("file ptr is empty\n");
		return -1;
	}
	if (stat(file_path, &file_stat) < 0) {
		return -1;
	}
	return file_stat.st_size;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get current system slot from cmdline
 *
 * @retval =0: A partition
 * @retval =1: B partition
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
int32_t ota_get_cur_slot(void)
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t fd;
	char   *c_option, *p;
	char	cmdline[1024] = { 0 };
	int32_t ret = 0;
	ssize_t count;

	fd = open(CMDLINE, O_RDONLY);
	if (fd >= 0) {
		count = read(fd, cmdline, sizeof(cmdline) - 1U);
		if (count <= 0)
			cmdline[0] = '\0';
		close(fd);
	} else {
		OTA_LOGERR("open %s error.\n", CMDLINE);
		return -1;
	}
	c_option = strstr(cmdline, SLOT_OPTION);
	if (c_option != NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		p = c_option + sizeof(SLOT_OPTION) - 1U;
		if (*p == 'a') {
			ret = 0;
		} else if (*p == 'b') {
			ret = 1;
		} else if (*p == 'c') {
			ret = 2;
		} else {
			OTA_LOGERR("get current slot error.\n");
			ret = -1;
		}
	} else {
		OTA_LOGERR("error:slot conf not in cmdline.\n");
		ret = -1;
	}
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check current system slot if bootable
 *
 * @retval =0: bootable
 * @retval <0: unbootable
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_check_cur_slot_bootable(void)
{
	int32_t cur_slot, mark_cur;

	cur_slot = ota_get_cur_slot();
	if (cur_slot < 0) {
		return -1;
	}
	mark_cur = ota_get_slot_boot_success_state(cur_slot);
	if (mark_cur == 1) {
		OTA_LOGINFO("cur_slot:%d is bootable\n", cur_slot);
		return 0;
	} else {
		OTA_LOGINFO("cur_slot:%d is unbootable\n", cur_slot);
		return -1;
	}
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get which slot should to be upgraded
 *
 * @retval =0: A partition
 * @retval =1: B partition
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
int32_t ota_get_update_slot(void)
{
	int32_t cur_slot, other_slot, mark_cur, mark_other;
	int32_t update_slot = -1;
	cur_slot = ota_get_cur_slot();
	if (cur_slot < 0) {
		return -1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	other_slot = (cur_slot ^ 0x1);
	mark_cur = ota_get_slot_boot_success_state(cur_slot);
	mark_other = ota_get_slot_boot_success_state(other_slot);
	if (mark_cur < 0 || mark_other < 0) {
		return -1;
	}
	if (mark_cur == 0 && mark_other == 1) {
		update_slot = cur_slot;
	} else {
		update_slot = other_slot;
	}
	OTA_LOGINFO("this update slot is:%d!\n", update_slot);
	return update_slot;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check file format
 *
 * @param[in] file: file path
 * @param[in] cmp_name: file format
 *
 * @retval =1: yes
 * @retval =0: no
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
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
int32_t is_xxx_file(const char *file, const char *cmp_name)
{
	int32_t ret = 0;
	char   *p = NULL;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	char   *buffer = NULL;
	char	tmp[MAX_FILE_PTAH_LEN] = { 0 };
	int32_t i = 0;

	if (file == NULL) {
		OTA_LOGERR("file name is invalid\n");
		return -1;
	}
	if (strlen(file) > MAX_FILE_PTAH_LEN - 1U) {
		OTA_LOGERR("file name is too len\n");
		return -1;
	}
	buffer = strdup(file);
	p = buffer;
	while (1) {
		strsep(&buffer, "/");
		if (buffer == NULL)
			break;
		strncpy(tmp, buffer, MAX_FILE_PTAH_LEN - 1U);
		i++;
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(p);
	if (i != 0) {
		buffer = strdup(tmp);
	} else {
		buffer = strdup(file);
	}
	p = buffer;
	memset(tmp, 0, sizeof(tmp));
	while (1) {
		strsep(&buffer, ".");
		if (buffer == NULL)
			break;
		strncpy(tmp, buffer, MAX_FILE_PTAH_LEN - 1U);
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(p);
	if (strcmp(tmp, cmp_name))
		ret = 0;
	else
		ret = 1;
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Compare the md5 values of two partitions
 *
 * @param[in] partition1_path: Device path pointer for partition 1
 * @param[in] partition2_path: Device path pointer for partition 2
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
int32_t ota_check_two_partition_md5(const char *partition1_path,
				    const char *partition2_path,
				    int32_t garbage)
{
	unsigned char part1_md5[16] = { 0 };
	unsigned char part2_md5[16] = { 0 };
	if (partition1_path == NULL || partition2_path == NULL) {
		OTA_LOGERR("check two partition md5sum parament error!\n");
		return -1;
	}
	if (MD5Dev(partition1_path, part1_md5, garbage)) {
		OTA_LOGERR("md5 %s fail\n", partition1_path);
		return -1;
	}
	if (MD5Dev(partition2_path, part2_md5, garbage)) {
		OTA_LOGERR("md5 %s fail\n", partition2_path);
		return -1;
	}
	OTA_LOGINFO("part1_md5: "
		"%02x%02x%02x%02x%02x%02x%02x%02x"
		"%02x%02x%02x%02x%02x%02x%02x%02x\n",
		part1_md5[0], part1_md5[1], part1_md5[2], part1_md5[3], part1_md5[4],
		part1_md5[5], part1_md5[6], part1_md5[7], part1_md5[8], part1_md5[9],
		part1_md5[10], part1_md5[11], part1_md5[12], part1_md5[13],
		part1_md5[14], part1_md5[15]);

	OTA_LOGINFO("part2_md5: "
		"%02x%02x%02x%02x%02x%02x%02x%02x"
		"%02x%02x%02x%02x%02x%02x%02x%02x\n",
		part2_md5[0], part2_md5[1], part2_md5[2], part2_md5[3],
		part2_md5[4], part2_md5[5], part2_md5[6], part2_md5[7],
		part2_md5[8], part2_md5[9], part2_md5[10], part2_md5[11],
		part2_md5[12], part2_md5[13], part2_md5[14], part2_md5[15]);
	for (int i = 0; i < (int)sizeof(part1_md5); i++) {
		if (part1_md5[i] != part2_md5[i]) {
			OTA_LOGERR("dev:%s md5 not equal dev:%s\n",
				   partition1_path, partition2_path);
			return -1;
		}
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the antirollback version in efuse
 *
 * @param[out] ver: hsm and host antirollback version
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
int32_t get_efuse_antirollback(antirollback_ver_t *ver)
{
#ifdef ANTIROLLBACK // ANTIROLLBACK
	if (hb_efuse_host_anti_read(&ver->host_ver) != 0U) {
		OTA_LOGERR("Host antirollback version read failed\n")
		return -(int32_t)OTAERR_IO;
	}
#endif // ANTIROLLBACK
	if (hb_efuse_hsm_anti_read(&ver->hsm_ver) != 0U) {
		OTA_LOGERR("HSM antirollback version read failed\n")
		return -(int32_t)OTAERR_IO;
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the antirollback version in efuse
 *
 * @param[out] ver: hsm and host antirollback version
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
int32_t set_efuse_antirollback(antirollback_ver_t *ver)
{
	/* write HSM antirollback version */
	if (ver->hsm_up_flag == 1U) {
		if (hb_efuse_hsm_anti_update() != 0U) {
			OTA_LOGERR("HSM antirollback version write failed\n")
			return -(int32_t)OTAERR_IO;
		}
	}

	/* write Host antirollback version */
#ifdef ANTIROLLBACK // ANTIROLLBACK
	if (ver->host_up_flag == 1)
		if (hb_efuse_host_anti_write(ver->host_ver, Efuse_Nouce,
					     sizeof(Efuse_Nouce), Efuse_Iv,
					     sizeof(Efuse_Iv), Efuse_Gmac,
					     sizeof(Efuse_Gmac)) < 0) {
			OTA_LOGERR("Host antirollback version write failed\n")
			return -(int32_t)OTAERR_IO;
		}
#endif // ANTIROLLBACK
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the boot mode from cmdline
 *
 * @retval "enum boot_mode::NORMAL": normal mode
 * @retval "enum boot_mode::RECOVERY": recovery mode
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
int32_t get_boot_mode()
{
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t fd, i;
	int32_t ret = -1;
	char   *c_option = NULL;
	char   *p = NULL;
	char	cmdline[CMDLINE_LEN] = { 0 };
	ssize_t count;

	fd = open(CMDLINE, O_RDONLY);
	if (fd < 0) {
		OTA_LOGERR("open %s error.\n", CMDLINE);
		ret = fd;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}

	count = read(fd, cmdline, sizeof(cmdline) - 1U);
	if (count <= 0) {
		cmdline[0] = '\0';
	}

	close(fd);
	c_option = strstr(cmdline, BOOT_MODE_OPTION);
	if (c_option != NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		p = c_option + sizeof(BOOT_MODE_OPTION) - 1;
		for (i = 0; i < BOOT_MODE_FLAG_LEN; i++) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			if ((*(p + i) == ' ') || (*(p + i) == '\r') ||
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			    (*(p + i) == '\n')) {
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
				*(p + i) = '\0';
			}
		}
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (strcmp(p, "recovery") == 0) {
			OTA_LOGINFO("recovery mode\n");
			ret = (int32_t)RECOVERY_MODE;
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		} else if (strcmp(p, "normal") == 0) {
			OTA_LOGINFO("normal mode\n");
			ret = (int32_t)NORMAL_MODE;
		}
	}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}

static int32_t get_config_values(const char *file_path, char *const ota_dir) {
    OTA_LOGDEBUG("runtime_config file path: %s\n", file_path);
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    FILE *file = fopen(file_path, "r");
    if (NULL == file) {
        OTA_LOGINFO("warning runtime_config not opend\n");
        return -1;
    }

    char line[MAX_LEN_128];
    while (NULL != fgets(line, (int)sizeof(line), file)) {
        if (strncmp(line, "OTA_DEPLOY_DIR=", 15) == 0) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            (void)sscanf(line + 15, "%s", ota_dir);
			OTA_LOGDEBUG("using ota partition %s\n", ota_dir);
			break;
        }
    }

    (void)fclose(file);
    return 0;
}

int32_t get_ota_mount_path(char *const ota_dir){
    int32_t res;

    res = get_config_values(OTA_RUNTIME_CONFIG, ota_dir);
    if (res) {
        OTA_LOGINFO("warning %s not function properly\n", __FUNCTION__);
        return -1;
    }
	OTA_LOGDEBUG("ota_dir %s\n", ota_dir);

    return 0;
}


/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief check the free space in the OTA partition and decompress the OTA package
 *
 * @param[in] zip_path: OTA package path
 * @param[in] unzip_dir: package unzip path
 * @param[out] img_size: Image size in OTA package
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
int32_t unzip_ota_file(const char *zip_path, const char *unzip_dir,
		       uint64_t *img_size)
{
	int64_t ota_file_size, ota_need_size, ota_free_size; /* in KB */
	char ota_file_path[MAX_LEN_128] = "/ota";

	if (makedir(unzip_dir)) {
		OTA_LOGERR("make ota unzip file dir error!\n");
		return -1;
	}
	get_ota_mount_path(ota_file_path);

	ota_file_size = hb_get_zip_size(zip_path, img_size);
	ota_need_size = ota_file_size / 1024 + 1024; // redundancy 1M
	ota_free_size = get_free_space(ota_file_path) / 1024;
	if (ota_free_size < 0) {
		OTA_LOGERR("get ota file dir free space error!\n");
		return -1;
	}
	OTA_LOGINFO("ota file dir free space:%ld, unzip need space:%ld!\n",
		    ota_free_size, ota_need_size);
	if (ota_free_size <= ota_need_size) {
		OTA_LOGERR(
			"ota file dir free space:%ld is not enough for file unzip need space:%ld! (in KB)\n",
			ota_free_size, ota_need_size);
		return -1;
	}
	if (hb_uncompress(zip_path, unzip_dir) < 0) {
		OTA_LOGERR("uncompress %s failed!\n", zip_path);
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the filename from file path
 *
 * @param[in] unzip_dir: File path
 *
 * @retval NULL: Failed
 * @retval other: the filename
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
char *ota_get_file_name(char *file_path)
{
	char	  *ret = file_path;
	const char ch = '/';

	ret = strrchr(file_path, (int)ch);
	if (ret != NULL) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		ret = ret + 1;
	}
	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Hexadecimal data to string
 *
 * @param[in] str:Hexadecimal data pointer
 * @param[out] result: string date pointer
 *
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void convert_partname(uint16_t *str, char *result)
{
	unsigned label_count = 0;
	/* Naively convert UTF16-LE to 7 bits. */
	while (label_count < 36U) {
		uint8_t c = (uint8_t)str[label_count] & (uint8_t)0xff;
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (c && !isprint(c))
			c = (uint8_t)'!';
		result[label_count] = (char)c;
		label_count++;
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t emmc_gpt_entry_read(struct gpt_entry *gpt_entries) {
	FILE		*gpt_on_emmc = NULL;
	gpt_on_emmc = fopen(EMMC_DEV_PATH, "r");
	if (NULL == gpt_on_emmc) {
		OTA_LOGERR("mmc:%s not found!\n", EMMC_DEV_PATH);
		return -1;
	}
	/* Read gpt from mmc */
	/* first lba is mbr, second is gpt header, total 1024 bytes */
	(void)fseek(gpt_on_emmc, 1024, SEEK_SET);
	if (fread(gpt_entries, sizeof(struct gpt_entry), GPT_ENTRY_MAX,
		  gpt_on_emmc) != GPT_ENTRY_MAX) {
		OTA_LOGERR("read short\n");
		(void)fclose(gpt_on_emmc);
		return -1;
	}
	(void)fclose(gpt_on_emmc);
	return 0;
}

int32_t get_all_ab_partitions(char abparts[][MAX_FILE_PTAH_LEN]) {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t i, j, local_index = 0;
	char name_translated[MAX_FILE_PTAH_LEN];
	unsigned long len;
	struct gpt_entry gpt_entries[GPT_ENTRY_MAX];
	if (emmc_gpt_entry_read(gpt_entries) < 0) {
		OTA_LOGERR("reading mmc GPT failed\n");
		return -1;
	}
	for(i = 0; i < (int32_t)GPT_ENTRY_MAX; i++) {
		convert_partname(gpt_entries[i].part_name, name_translated);
		len = strlen(name_translated);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if ( len >= 2U && (strncmp(name_translated + len - 2, "_a", 2) == 0 ||
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		    strncmp(name_translated + len - 2, "_b", 2) == 0)) {
			name_translated[len - 2U] = '\0';
			for(j = 0; j < local_index; j++) {
				if (strcmp(name_translated, abparts[j]) == 0)
					break;
			}
			if (j == local_index) {
				strcpy(abparts[local_index++], name_translated);
			}
		}
	}
	return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char msg2mcu_cmds[][ARRAY_32]={
	MCU_START_OTA_CMD,
	MCU_POST_OTA_CMD,
	MCU_ABORT_OTA_CMD,
	MCU_PRE_REBOOT_CMD,
};

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief tell mcu msg and get response.
 *
 * @param[in] msg: enum msg2mcu to tell mcu
 *
 * @retval =0: success
 * @retval <0: failure
 * @retval -1: no such cmd
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int notify_mcu(msg2mcu msg){
	FILE	       *fpread = NULL;
	void	       *cmd_buf = NULL;
	fimage_update_t cmd_raw;
	uint64_t	cmd_bufsize;
	char		cmd_path[ARRAY_256] = { 0 };
	int			fd_write;
	ssize_t 	write_res = 0;

	if(msg < MCU_START_OTA || msg >= MCU_CMD_CNT){
		return -10;
	}

	(void)snprintf(cmd_path, ARRAY_256, "%s/%s", FLASHCMD_PATH, msg2mcu_cmds[(int)msg]);

	if ((fpread = fopen(cmd_path, "r")) == NULL) {
		OTA_LOGERR("open flashcmd: %s failed\n", cmd_path);
		return -(int32_t)OTAERR_PLAT_UNSUPPORT;
	}
	if (fread(&cmd_raw, sizeof(fimage_update_t), 1U, fpread) != 1UL) {
		OTA_LOGERR("read cmd failed\n");
		(void)fclose(fpread);
		return -(int32_t)OTAERR_IO;
	}
	if (cmd_raw.magic != OTAFLASH_MAGIC) {
		OTA_LOGERR("Invalid flash cmd magic: %x\n", cmd_raw.magic);
		(void)fclose(fpread);
		return -(int32_t)OTAERR_IO;
	}
	(void)fclose(fpread);

	cmd_bufsize = sizeof(fimage_update_t);

	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	if ((cmd_buf = malloc(cmd_bufsize)) == NULL) {
		OTA_LOGERR("malloc failed\n");
		return -(int32_t)OTAERR_MALLOC;
	}

	memcpy((void *__restrict)cmd_buf, (const void *__restrict)&cmd_raw, sizeof(fimage_update_t));

	fd_write = open(FLASHCMD_NODE, O_WRONLY);
	if (fd_write < 0) {
		OTA_LOGERR("open flashcmd node: %s failed\n", FLASHCMD_NODE);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(cmd_buf);
		return -(int32_t)OTAERR_IO;
	}

	write_res = write(fd_write, cmd_buf, cmd_bufsize);
	if (write_res < 0) {
		OTA_LOGERR("write cmd %s failed, res is %ld\n", msg2mcu_cmds[(int)msg], write_res);
		close(fd_write);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(cmd_buf);
		return (int)write_res;
	}
	close(fd_write);
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(cmd_buf);
	return 0;
}

#ifdef OTA_ZST_TAR
int remove_zst_suffix(const char *str, char *out_str, size_t max_len) {
	if (str == NULL || out_str == NULL || max_len == 0U) {
		OTA_LOGERR("Invalid input parameters\n");
		return -1;
	}

	size_t len = strlen(str);
	if (len >= max_len) {
		OTA_LOGERR("Input string too long for output buffer\n");
		return -1;
	}

	strncpy(out_str, str, max_len);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	out_str[max_len - 1] = '\0';  // Ensure null-termination

	// Check if string ends with ".zst" and remove it
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (len >= 4 && strcmp(str + len - 4, ".zst") == 0) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		out_str[len - 4] = '\0';
	}

	return 0;
}
#endif
