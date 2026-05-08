/**
 * @file ota_update.c
 *
 * @NO{S21E03C03U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <getopt.h>
#include <stdbool.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include <sys/ioctl.h>
#include <errno.h>
#include <regex.h>

#ifdef __linux__
#include <linux/fs.h>
#include <cjson/cJSON.h>
#include <boardinfo.h>
#else
#include <sys/dcmd_blk.h>
#include <cJSON.h>
#define BLKPBSZGET (0x127b)
#endif

#include "ota_log.h"
#include "hobot_ota_hl.h"
#include "hobot_ota_ll.h"
#include "ota_utils.h"
#include "ota_update.h"
#include "up_partition.h"
#include "ota_boot_control.h"
#include "veeprom_flag.h"
#include "hb_zip.h"
#include "ota_recovery_update.h"
#include "md5.h"

#ifndef htole16
#define htole16(x) (x)
#endif

#define IGNORE_PKG_VER_LOW_ERROR
#define IGNORE_PKG_VER_FORMAT_ERROR

#define AVB_ANTIROLLBACK_OFFSET \
	0x70 /**< antirollback version offset in avb image*/
#define AVB_MAGIC_LEN 4 /**< AVB image magic length */
#define AVB_MAGIC "AVB0" /**< AVB image magic */

/**
 * @struct flash_header
 * @brief flash image header
 * @NO{S21E03C03U}
 */
typedef struct flash_header {
	uint8_t	 tag; /**< 0: header tag */
	uint8_t	 reserved_1; /**< 1: reserved */
	uint16_t ver; /**< 2: antirollback version */
	uint8_t	 reserved_2[42]; /**< 4: other section */
	uint16_t crc16_le; /**< 46: crc16 */
} flash_header;

#define SIZE_2K 2048
#define PART_TYPE_NOAB 0
#define PART_TYPE_A    1
#define PART_TYPE_B    2

struct absync_misc_data {
	uint32_t valid_status;
	uint32_t imagenum;
	uint32_t offsetA[16];
	uint32_t offsetB[16];
	uint32_t length[16];
};

static update_info_t g_update_info = { 0 };
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char	    *g_ota_medium[] = { "nor", "emmc" };
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char	    *g_ota_part_type[] = { "GOLDEN", "AB", "BAK", "PERMANENT" };
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static char	    *g_ota_upgrade_methed[] = { "image", "image_diff", "file",
						"file_diff", "clone" };
static char		g_ota_dir[MAX_LEN_128]="/ota";
static char		g_ota_unzip_dir[MAX_LEN_128-11]="/ota/unzip_dir"; /* reduce compiling warning */
#ifdef __QNX__
#define FLASH_AB_PARTS (2 * 3)
static char     g_ota_flash_ab_part_name[FLASH_AB_PARTS][NAME_MAX] = {0};
#endif

static struct absync_misc_data g_ota_nor_sync_data = { 0 };


/* Define partitions which could be updated separately */
enum package_separate_e {
	PKG_SEPARATE_MIDDLEWARE = 0,
	PKG_SEPARATE_APP,
	PKG_SEPARATE_PARAM,
	PKG_SEPARATE_FULL,
	PKG_SEPARATE_SYSTEM,
	#ifdef __QNX__
	PKG_SEPARATE_CLONE,
	#endif
	PKG_SEPARATE_NUM
};

#define PKGNAME_KEYWORD_MAX 2u

struct ota_packages_separate {
	const char match_keyword[PKGNAME_KEYWORD_MAX][32]; /* ZIP keyword */
	uint64_t   total_size;
	char	   zip_path[ARRAY_256]; /* ZIP name */
	int32_t	   (*pkg_handler)(const char *zip_path); /* update handler */
};

int32_t do_param_part(const char *zip_path);
int32_t do_system_img(const char *zip_path);
int32_t do_app_img(const char *zip_path);
#ifdef __QNX__
int32_t do_clone_img(const char *zip_path);
#endif

static struct ota_packages_separate g_ota_pkgs[PKG_SEPARATE_NUM] = {
	[PKG_SEPARATE_FULL] = {
		.match_keyword = {"all_in_one_full"},
		.pkg_handler = do_system_img,
	},
	[PKG_SEPARATE_SYSTEM] = {
		.match_keyword = {"all_in_one"},
		.pkg_handler = do_system_img,
	},
	[PKG_SEPARATE_APP] = {
		.match_keyword = {"app", "APP"},
		.pkg_handler = do_app_img,
	},
	[PKG_SEPARATE_MIDDLEWARE] = {
		.match_keyword = {"middleware"},
		.pkg_handler = do_app_img,
	},
	[PKG_SEPARATE_PARAM] = {
		.match_keyword = {"param"},
		.pkg_handler = do_param_part,
	},
	#ifdef __QNX__
	[PKG_SEPARATE_CLONE] = {
		.match_keyword = {"clone"},
		.pkg_handler = do_clone_img,
	},
	#endif
};
#ifdef __QNX__
struct gpt_line {
	char		name[NAME_MAX];
	uint64_t start;
	uint64_t end;
	uint64_t type;
};

struct nor_line {
	char	dev[MAX_FILE_PTAH_LEN];
    uint64_t size;
	uint64_t offset;
	char	name[NAME_MAX];
};
#endif

static uint64_t g_total_size = 0;
static update_part_t	g_update_part = { 0 };

static uint8_t __i;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static uint32_t g_ota_update_full_pkg = 0;
/**
 * @def foreach_separate
 * Traverse all individually upgraded partitions
 */
#define foreach_separate(_e)                                       \
	for (__i = 0, (_e) = &g_ota_pkgs[__i]; __i < PKG_SEPARATE_NUM; \
	     __i++, (_e) = &g_ota_pkgs[__i])

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get the partition in upgrading
 *
 * @retval other: OTA upgrade information structure pointer
 * @retval NULL: failure
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
update_part_t *get_update_part(void)
{
	return &g_update_part;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get total size of upgrade images
 *
 * @retval The size
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
uint64_t get_total_size(void)
{
	return g_total_size;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Verify if the app_param package is legal
 *
 * @retval 0: legal
 * @retval other: illegal
 *
 * @data_read None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t ota_verify_param_package(const char *unzip_dir)
{
	char script[ARRAY_128] = { 0 };
	char param_dir[ARRAY_128] = { 0 };

	#ifdef __QNX__
	if (strlen("/param_update.sh") + strlen(unzip_dir)  >= ARRAY_128) {
		OTA_LOGERR("part name trunctated")
		return -1;
	}
	#endif
	(void)snprintf(script, ARRAY_128, "%s/param_update.sh", unzip_dir);
	(void)snprintf(param_dir, ARRAY_128, "%s/app_param", unzip_dir);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	return (int32_t)((0 != access(script, (int32_t)R_OK | (int32_t)X_OK))
			 && (0 != access(param_dir, (int32_t)F_OK)));
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
update_info_t *ota_get_config_info()
{
	if (g_update_info.parse_flag == 0) {
		OTA_LOGERR("json config not been parsed!\n");
		return NULL;
	}
	return &g_update_info;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_check_mount_point(const char *path)
{
	char  path_tmp[MAX_FILE_PTAH_LEN] = { 0 };
	char  mount_point[MAX_FILE_PTAH_LEN] = { 0 };
	char  cmd[ARRAY_512] = { 0 };
	char *p = NULL;
	char *str = NULL;

	if (path == NULL) {
		OTA_LOGERR("ota check mount point para is NULL!\n");
		return -1;
	}
	if (strlen(path) > MAX_FILE_PTAH_LEN - 1U) {
		OTA_LOGERR("ota mount point para is too len!\n");
		return -1;
	}
	// coverity[cert_arr38_c_violation:SUPPRESS]
	strncpy(path_tmp, path, MAX_FILE_PTAH_LEN);
	p = path_tmp;
	strsep(&p, "/");
	str = strsep(&p, "/");
	(void)snprintf(mount_point, sizeof(mount_point), "/%s", str);
	(void)snprintf(cmd, sizeof(cmd), "df -P -k %s | grep %s", mount_point,
		 mount_point);
	if (ota_system_exe(cmd) < 0) {
		return -1;
	}
	OTA_LOGINFO("ota path:%s mount point is:%s!\n", path, mount_point);
	return 0;
}

#ifdef __QNX__
/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get on line from the file descripter
 *
 * @param[in] file: the partition path
 * @param[in] buffer: the partition path
 * @param[in] size: the partition path
 *
 * @retval !NULL: success
 * @retval NULL: failure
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
char* read_line(FILE *file, char *buffer, size_t size) {
    if ((file == NULL) || (buffer == NULL) || (size == 0UL)) {
        return NULL;
    }

    if (fgets(buffer, (int)size, file) != NULL) {
        return buffer;
    } else {
        return NULL;
    }
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Parse gpt file line
 *
 * @param[in] input: Input line
 * @param[in/out] name: Partition name
 * @param[in/out] start: Start size
 * @param[in/out] end: End size
 * @param[in/out] type: OTA_EMMC/OTA_NOR
 *
 * @retval !NULL: success
 * @retval NULL: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int parse_gpt_file_line(const char *input, char *name, uint64_t *start, uint64_t *end,uint64_t *type) {
    int matched = sscanf(input, "%255[^:]:%lu:%lu:%lu", name, start, end, type);

    if (matched != 4) {
		OTA_LOGERR("wrong gpt line formate\n")
        return -1;
    }

    return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Parse Nor gpt conf line
 *
 * @param[in] input: Input line
 * @param[in/out] line: line
 *
 * @retval !NULL: success
 * @retval NULL: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int parse_nor_line(const char *input, struct nor_line* line) {
    int matched = sscanf(input, "%[^:]: %lx %lx \"%[^\"]\"",
						line->dev, &line->size, &line->offset, line->name);

    if (matched != 4) {
		OTA_LOGERR("wrong nor line format %s\n", input);
        return -1;
    }
    return 0;
}
#endif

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
 * @data_read g_ota_pkgs: ota packages structure
 * @data_updated g_ota_pkgs: ota packages structure
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_package_path(const char *zip_path)
{
	char			     *token, *file_name;
	char			      path_tmp[512] = { 0 };
	uint8_t			      i;
	struct ota_packages_separate *img;
	(void)snprintf(path_tmp, sizeof(path_tmp), "%s", zip_path);
	char *path_ptr = path_tmp;
	bool  matched;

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

		OTA_LOGINFO("image info: %s\n", file_name);

		matched = false;
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		foreach_separate(img)
		{
			for (i = 0; i < PKGNAME_KEYWORD_MAX && NULL != img &&
				    img->match_keyword[i][0] != '\0';
			     i++) {
				OTA_LOGINFO("image path: %s\n", token);
				OTA_LOGINFO("match_keyword: %s\n",
					    img->match_keyword[i]);
				// coverity[cert_exp34_c_violation:SUPPRESS]
				if (strstr(file_name, img->match_keyword[i]) !=
				    NULL) {
					if (img->zip_path[0] != '\0') {
						OTA_LOGERR("This upgrade task has two %s package\n",
							   img->match_keyword[0]);
						return -1;
					}

					if ((int)__i == (int)PKG_SEPARATE_FULL) {
						g_ota_update_full_pkg = 1;
					} else {
						if (g_ota_update_full_pkg != 0U) {
							OTA_LOGERR("this upgrade task only support single full pkg,and cannot attach other pkg\n");
							return -1;
						}
					}

					(void)snprintf(img->zip_path, ARRAY_256, "%s",
						 token);
					matched = true;
					OTA_LOGINFO("matched keyword %s\n", img->match_keyword[i]);
					break;
				}
			}
			if (matched)
				break;
		}
		if (!matched) {
			OTA_LOGERR("file:%s not supported\n", file_name);
			return -1;
		}
	}
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief get int data in JSON
 *
 * @param[in] json_root: Json object pointer
 * @param[in] item_name: Json keyword
 *
 * @retval other: int date
 * @retval 0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int ota_json_int_item_parse(const cJSON *json_root,
				   const char  *item_name,
				   int *result)
{
	cJSON *item = NULL;
	item = cJSON_GetObjectItem(json_root, item_name);
	if (result == NULL) {
		return -1;
	}
	if (item == NULL) {
		OTA_LOGERR("Cannot find %s\n", item_name);
		return -1;
	}
	if (!(cJSON_IsBool(item) || cJSON_IsNumber(item))) {
		return -1;
	}
	*result = item->valueint;
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief get string data in JSON
 *
 * @param[in] json_root: Json object pointer
 * @param[in] item_name: Json keyword
 * @param[out] out_str: string date pointer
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
static int32_t ota_json_str_item_parse(const cJSON *json_root,
				       const char *item_name, char *out_str)
{
	cJSON  *item = NULL;
	int32_t item_len;
	item = cJSON_GetObjectItem(json_root, item_name);
	if (!cJSON_IsString(item)) {
		OTA_LOGERR("Parse %s failed\n", item_name);
		return -1;
	}
	if (item != NULL && item->valuestring != NULL && out_str != NULL) {
		item_len = (int32_t)strlen(item->valuestring);
		if (item_len > MAX_VERSION_LEN - 1) {
			OTA_LOGERR("Error: item->valuestring %s is illegal !\n",
				   item->valuestring);
			return -1;
		}
		strncpy(out_str, item->valuestring, MAX_VERSION_LEN);
		return 0;
	} else {
		OTA_LOGERR("can not get item:%s return default value:1\n",
			   item_name);
		return -1;
	}
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief get the index of a string in a string array
 *
 * @param[in] str_array: The array
 * @param[in] arr_len: Length of the array
 * @param[out] str: The string to find
 *
 * @retval >=0: The index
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
static int32_t get_str_index(char **str_array, int arr_len, char *str)
{
	int32_t i = 0;

	for (i = 0; i < arr_len; i++) {
		if (strcmp(str_array[i], str) == 0)
			return i;
	}
	OTA_LOGERR("invalid ota info %s\n", str);
	return -1;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Convert the string in ota to index
 *
 * @param[in] str: The string to convert
 *		       OTA_INFO_MEDIUM: medium that the partition in
 *		       OTA_INFO_METHOD: upgrade strategy
 *		       OTA_INFO_TYPE: partition backup scheme
 * @param[in] info: The type to convert
 *
 * @retval >=0: The index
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
static int32_t ota_info_str2int(char *str, enum info_type info)
{
	int32_t ret = 0;
	int32_t len = 0;
	switch (info) {
	case OTA_INFO_MEDIUM:
		len = (int32_t)(sizeof(g_ota_medium) / sizeof(g_ota_medium[0]));
		ret = get_str_index(g_ota_medium, len, str);
		break;
	case OTA_INFO_METHOD:
		len = (int32_t)(sizeof(g_ota_upgrade_methed) /
		      sizeof(g_ota_upgrade_methed[0]));
		ret = get_str_index(g_ota_upgrade_methed, len, str);
		break;
	case OTA_INFO_TYPE:
		len = (int32_t)(sizeof(g_ota_part_type) / sizeof(g_ota_part_type[0]));
		ret = get_str_index(g_ota_part_type, len, str);
		break;
	default:
		OTA_LOGERR("invalid ota info type\n");
		return -1;
	}
	return ret;
}

static void handle_space(char *s) {
	while (*s != '\0') {
		if (*s == ' ') {
			*s = '_';
		}
		s++;
	}
}

#if 0
static int32_t handle_boardtype_libboardinfo(const char *t, char *dst, uint32_t len) {
	int32_t ret;
	ret = hb_get_boardinfo((char *)t, dst, len);
	if (ret < 0) {
		return -1;
	}
	handle_space(dst);
	return 0;
}
#endif

#define BOARDINFO_SYS_LOCATION "/sys/class/boardinfo"

static int32_t handle_boardtype_sys(const char *t, char *dst, uint32_t len) {
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int fd;
	char path[ARRAY_64];
	int32_t ret;
	char *p;

	(void)snprintf(path, sizeof(path),
		 BOARDINFO_SYS_LOCATION"/""%s", t);
	OTA_LOGDEBUG("open %s\n", path);
	fd = open(path, O_RDONLY);
	if (fd < 0) {
		OTA_LOGERR("Cannot open boardinfo %s\n", path);
		return -1;
	}
	ret = (int32_t)read(fd, dst, (size_t)len - 1UL);
	if (ret < 0) {
		OTA_LOGERR("Cannot read from %s. %s\n", path, strerror(errno));
		close(fd);
		return -1;
	}
	dst[ret] = '\0';
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	p = dst + ret - 1;
	while ((p > dst) && (*p == '\r' || *p == '\n' || *p == ' ')) {
		*p = '\0';
		p++;
	}
	handle_space(dst);
	OTA_LOGDEBUG("read from %s: %s\n", path, dst);
	close(fd);
	return 0;
}

#define handle_boardtype handle_boardtype_sys

/* fullfill keyimage%s_signed.img */
static int32_t formate_keyimage_imgname(const char *formate_src, char *dst, int32_t buflen) {
	int ret = 0;

	#ifdef __linux__
	// coverity[cert_env33_c_violation:SUPPRESS]
	ret = system("/usr/hobot/bin/provision_tool --get-lifecycle | grep OHP > /dev/null 2>&1");
	#else
	// coverity[cert_env33_c_violation:SUPPRESS]
	ret = system("/sbin/provision_tool --get-lifecycle | grep OHP > /dev/null 2>&1");
	#endif
	int use_ohp = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (WIFEXITED(ret)) {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		int status = WEXITSTATUS(ret);
		if (status == 0) {
			OTA_LOGINFO("provision_tool | grep OHP return 0。\n");
			use_ohp = 1;
		} else {
			OTA_LOGINFO("provision_tool grep OHP not match, status %d\n", status);
		}
	} else {
			OTA_LOGINFO("provision_tool exec failed\n");
	}

	const char ohp_str[]="_ohp";
	if (use_ohp != 0 ) {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = snprintf(dst, buflen, formate_src, ohp_str);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = snprintf(dst, buflen, formate_src, "");
	}
#ifdef KEYMGT_V2
	OTA_LOGINFO("new keyimage or sbl name: %s\n", dst);
#else
	OTA_LOGINFO("new keyimage name: %s\n", dst);
#endif

	return ret < 0 ? ret : 0;
}

#ifdef KEYMGT_V2
static int32_t formate_hsm_rca_imgname(const char *formate_src, char *dst, int32_t buflen) {
	int ret = 0;

	#ifdef __linux__
	// coverity[cert_env33_c_violation:SUPPRESS]
	ret = system("/usr/hobot/bin/provision_tool --get-lifecycle | grep ATE > /dev/null 2>&1");
	#else
	// coverity[cert_env33_c_violation:SUPPRESS]
	ret = system("/sbin/provision_tool --get-lifecycle | grep ATE > /dev/null 2>&1");
	#endif
	int use_ate = 0;

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	if (WIFEXITED(ret)) {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		int status = WEXITSTATUS(ret);
		if (status == 0) {
			OTA_LOGINFO("provision_tool | grep ATE return 0。\n");
			use_ate = 1;
		} else {
			OTA_LOGINFO("provision_tool grep ATE not match, status %d\n", status);
		}
	} else {
			OTA_LOGINFO("provision_tool exec failed\n");
	}

	const char ate_str[]="_L0";
    if (use_ate != 0 ) {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = snprintf(dst, buflen, formate_src, ate_str);
	} else {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		ret = snprintf(dst, buflen, formate_src, "");
	}
	OTA_LOGINFO("new hsmfw or rca name: %s\n", dst);

	return ret < 0 ? ret : 0;
}
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static int32_t format_imgname(const char *src, char *dst, int32_t buflen) {
	int32_t status = 0;	/* 0---normal 1---var */
	int32_t var_nest = 0;
	int32_t pdst = 0;
	size_t len;
	int32_t ret;
	char src_copy[ARRAY_64], *p;
	char var[ARRAY_32];
	int32_t var_index = 0;
	char var_val[ARRAY_32];
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	// coverity[cert_arr38_c_violation:SUPPRESS]
	strncpy(src_copy, src, ARRAY_64);
	p = src_copy;

	if (NULL != strstr(src, "keyimage")){
		/* process keyimage*/
		ret = formate_keyimage_imgname(src, dst, buflen);
		OTA_LOGINFO("formate_keyimage_imgname: %s\n",dst);
		return ret;
	}
#ifdef KEYMGT_V2
	if(g_update_info.nor_sign != 0){
		if (NULL != strstr(src, "SBL")){
			/* process sbl*/
			ret = formate_keyimage_imgname(src, dst, buflen);
			OTA_LOGINFO("formate_sbl_imgname: %s\n",dst);
			return ret;
		}

		if (NULL != strstr(src, "HSM_FW")){
			/* process hsmfw*/
			ret = formate_hsm_rca_imgname(src, dst, buflen);
			OTA_LOGINFO("formate_hsmrca_imgname: %s\n",dst);
			return ret;
		}

		if (NULL != strstr(src, "HSM_RCA")){
			/* process hsmrca*/
			ret = formate_hsm_rca_imgname(src, dst, buflen);
			OTA_LOGINFO("formate_hsmrca_imgname: %s\n",dst);
			return ret;
		}

		#ifdef OTA_MCU_SPL_OHP
		if (NULL != strstr(src, "spl")){
			/* process  spl */
			ret = formate_keyimage_imgname(src, dst, buflen);
			OTA_LOGINFO("formate_imgname: %s\n",dst);
			return ret;
		}

		if (NULL != strstr(src, "MCU")){
			/* process MCU */
			ret = formate_keyimage_imgname(src, src_copy, buflen);
			OTA_LOGINFO("formate_imgname: %s\n",dst);
		}
		#endif
	}
#endif

	while(*p) {
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
		//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		if (status == 0) {
			if (*p == '$') {	/* Vars start */
				status = 1;
			//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			} else {		/* Normal charaters */
				if (pdst + 1 > buflen) {
					OTA_LOGERR("Buffer too short\n");
					return -1;
				}
				dst[pdst++] = *p;
			}
		} else if (status == 1) {
			if (*p == '{') {
				var_nest++;
				if (var_nest > 1) {
					OTA_LOGERR("Unsupport nested vars\n");
					return -1;
				}
			} else if (!((*p >= 'a' && *p <= 'z') ||
				     (*p >= 'A' && *p <= 'Z') ||
			      	     (*p >= '0' && *p <= '9') ||
			      	     (*p == '_'))) {
					if (var_nest == 1 && *p != '}') {
						OTA_LOGERR("Invalid character %c in vars\n", *p);
						return -1;
					}
					// coverity[cert_str31_c_violation:SUPPRESS]
					var[var_index] = '\0';
					if ((ret = handle_boardtype(var, var_val, (uint32_t)sizeof(var_val))) < 0) {
						OTA_LOGERR("Parse var %s failed, ret: %d\n", var, ret);
						return -1;
					}
					len = strlen(var_val);
					if ((size_t)pdst + len > (size_t)buflen) {
						OTA_LOGERR("Buffer too short\n");
						return -1;
					}
					//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
					memcpy(dst + pdst, var_val, len);
					dst += len;
					var_index = 0;
					status = 0;
					if (*p == '}') {
						var_nest--;
					} else {
						if (pdst + 1 > buflen) {
							OTA_LOGERR("Buffer too short\n");
							return -1;
						}
						dst[pdst++] = *p;
					}
				} else {
					// coverity[cert_str31_c_violation:SUPPRESS]
					var[var_index++] = *p;
				}
		}
		p++;
	}
	dst[pdst] = '\0';
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t parse_md5_config(cJSON  *part_item, uint32_t partition_index, const char *name) {
	cJSON  *md5_item = NULL;
	cJSON  *md5_node = NULL;
	cJSON  *child = NULL;
	cJSON  *json_tmp = NULL;
	uint64_t item_len;
	bool found;
	int i;
	char name_old[ARRAY_128], name_new[ARRAY_128];
	md5_item =
		cJSON_GetObjectItem(part_item, "md5sum");
	(void)sprintf(name_old, "old_%s", name);
	(void)sprintf(name_new, "new_%s", name);
	if (cJSON_IsArray(md5_item)) { /* Compatible for old version */
		for (i = 0; i < cJSON_GetArraySize(md5_item); i++) {
			md5_node = cJSON_GetArrayItem(md5_item, i);
			if (md5_node != NULL) {
				item_len =
					strlen(md5_node->valuestring);
				if (item_len > (uint64_t)MD5_LEN) {
					OTA_LOGERR(
						"Error: md5_node->valuestring %s is illegal !\n",
						md5_node->valuestring);
					return -1;
				}
				strncpy(g_update_info.partition_info[partition_index]
						.md5[i],
					md5_node->valuestring, MD5_LEN);
			} else {
				OTA_LOGERR("get md5 node failed\n");
			}
		}

	} else if (cJSON_IsObject(md5_item)) {
		found = false;
		i = 0;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cJSON_ArrayForEach(child, md5_item) {
			if (strncmp(name, child->string, ARRAY_64) == 0 ||
			    strncmp(name_old, child->string, ARRAY_64) == 0 ||
			    strncmp(name_new, child->string, ARRAY_64) == 0) {
				// coverity[cert_arr38_c_violation:SUPPRESS]
				strncpy(g_update_info.partition_info[partition_index].md5[i],
					cJSON_GetStringValue(cJSON_GetObjectItem(md5_item, child->string)),
					sizeof(g_update_info.partition_info[i].md5[i]));
				i++;
				found = true;
			}
		}
		if (found == false) {
			OTA_LOGERR("Cannot found %s md5\n", name);
			return -1;
		}
	} else {
		return -1;
	}

	md5_item =
		cJSON_GetObjectItem(part_item, "md5_scope");
	if (cJSON_IsArray(md5_item)) { /* Compatible for old version */
		for (i = 0;
		     i < cJSON_GetArraySize(md5_item);
		     i++) {
			md5_node = cJSON_GetArrayItem(
				md5_item, i);
			if (md5_node != NULL) {
				g_update_info.partition_info[partition_index]
					.md5_scope[i] =
					(uint64_t)md5_node->valuedouble;
			}
		}
	} else if (cJSON_IsObject(md5_item)) {
		found = false;
		i = 0;
		//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
		cJSON_ArrayForEach(child, md5_item) {
			if (strncmp(name, child->string, ARRAY_64) == 0 ||
			    strncmp(name_old, child->string, ARRAY_64) == 0 ||
			    strncmp(name_new, child->string, ARRAY_64) == 0) {
				json_tmp = cJSON_GetObjectItem(md5_item, child->string);
				if (NULL != json_tmp) {
					// coverity[cert_exp34_c_violation:SUPPRESS]
					g_update_info.partition_info[partition_index].md5_scope[i++] =
						(uint64_t)json_tmp->valuedouble;
					found = true;
				}
			}
		}
		if (found == false) {
			OTA_LOGERR("Cannot found %s md5scope\n", name);
			return -1;
		}
	} else {
		return -1;
	}
	return 0;
}


/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Parse the partition info from json configuration file
 *
 * @param[in] partition_info_item: the partition_info node in the json file
 * @param[in] array item: the update_partition node in the json file
 *
 * @retval =0: The index
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated g_update_info: the global update info
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t ota_get_part_info(cJSON *partition_info_item, cJSON *array_item)
{
	cJSON  *item = NULL;
	cJSON  *partition_item = NULL;
	cJSON  *imgname_item = NULL;
	int32_t size = 0, i = 0;
	size_t item_len;
	char	ota_info_str[MAX_VERSION_LEN] = { 0 };
	char	imgnameraw[ARRAY_64];

	size = cJSON_GetArraySize(array_item);
	OTA_LOGINFO("PART NUMBER:%d\n", size);
	g_update_info.update_size = size;
	for (i = 0; i < size; i++) {
		item = cJSON_GetArrayItem(array_item, i);
		if (item != NULL && cJSON_IsString(item)) {
			item_len = strlen(item->valuestring);
			if (item_len > MAX_PART_NAME_LEN - 1U) {
				OTA_LOGERR(
					"Error: item->valuestring %s is illegal !\n",
					item->valuestring);
				return -1;
			}
			// coverity[cert_arr38_c_violation:SUPPRESS]
			strncpy(g_update_info.update_partition[i],
				item->valuestring, MAX_PART_NAME_LEN);
			// coverity[cert_arr38_c_violation:SUPPRESS]
			strncpy(g_update_info.partition_info[i].part_name,
				item->valuestring, MAX_PART_NAME_LEN);
			partition_item = cJSON_GetObjectItem(
				partition_info_item, item->valuestring);
			if (ota_json_str_item_parse(partition_item, "medium",
						    ota_info_str) != 0) {
				return -1;
			}
			g_update_info.partition_info[i].medium =
				//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
				(ota_medium_e)ota_info_str2int(ota_info_str, OTA_INFO_MEDIUM);
			if (g_update_info.partition_info[i].medium >= OTA_MEDIUM_NUM) {
				OTA_LOGERR("Unknown medium config\n");
				return -1;
			}

			if (ota_json_str_item_parse(partition_item, "part_type",
						    ota_info_str) != 0) {
				return -1;
			}
			g_update_info.partition_info[i].type =
				//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
				(ota_part_type_e)ota_info_str2int(ota_info_str, OTA_INFO_TYPE);
			if (g_update_info.partition_info[i].type >= OTA_PART_TYPE_NUM) {
				OTA_LOGERR("Unknown part_type config\n");
				return -1;
			}

			if (ota_json_str_item_parse(partition_item,
						    "upgrade_method",
						    ota_info_str) != 0) {
				return -1;
			}
			g_update_info.partition_info[i].method =
				//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
				(upgrade_method)ota_info_str2int(ota_info_str, OTA_INFO_METHOD);
			if (g_update_info.partition_info[i].method >= UPGRADE_METHOD_NUM) {
				OTA_LOGERR("Unknown upgrade_method config\n");
				return -1;
			}

			if (NULL != cJSON_GetObjectItem(partition_item, "have_anti_ver") &&
			    ota_json_int_item_parse(
				partition_item,
			    	"have_anti_ver",
			    	(int *)&(g_update_info.partition_info[i].have_anti_ver)) < 0) {
				// coverity[cert_str32_c_violation:SUPPRESS]
				OTA_LOGWARN("partition %s has no \"have_anti_ver\" config, use default\n",
					    g_update_info.update_partition[i]);
			}

			imgname_item =
				cJSON_GetObjectItem(partition_item, "imgname");
			if (imgname_item == NULL) {
				OTA_LOGERR(
					"parse json update partition fail!\n");
				return -1;
			}
			item_len = strlen(imgname_item->valuestring);
			if (item_len > MAX_FILE_PTAH_LEN - 1U) {
				OTA_LOGERR(
					"Error: imgname_item->valuestring %s is illegal !\n",
					imgname_item->valuestring);
				return -1;
			}
			// coverity[cert_str32_c_violation:SUPPRESS]
			// coverity[cert_arr38_c_violation:SUPPRESS]
			strncpy(imgnameraw,
				imgname_item->valuestring, ARRAY_64);
			// coverity[cert_str32_c_violation:SUPPRESS]
			if (format_imgname(imgnameraw, g_update_info.partition_info[i].part_file,
				       (int32_t)sizeof(g_update_info.partition_info[i].part_file)) != 0) {
				OTA_LOGERR("Invalid imgname %s\n", imgnameraw);
				return -1;
			}
			if (parse_md5_config(partition_item, (uint32_t)i, g_update_info.partition_info[i].part_file)) {
				OTA_LOGERR("Parse md5 config failed\n");
				return -1;
			}

			//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
			if (g_update_info.partition_info[i].method ==
			     IMAGE_DIFF_UP) {
				g_update_info.diff_flag = 1;
				//ota_json_str_item_parse(json_root, "old_sys_version", g_update_info.old_sys_ver);
			}
			#ifdef __QNX__
			else if (g_update_info.partition_info[i].method == CLONE_IMGAE) {
				g_update_info.diff_flag = 2;
			}
			#endif
			OTA_LOGINFO(
				"image name:%s, md5:%s, type:%d medium:%d,method:%d, md5 size:0x%lx 0x%lx\n",
				g_update_info.partition_info[i].part_file,
				g_update_info.partition_info[i].md5[0],
				g_update_info.partition_info[i].type,
				g_update_info.partition_info[i].medium,
				g_update_info.partition_info[i].method,
				g_update_info.partition_info[i].md5_scope[0],
				g_update_info.partition_info[i].md5_scope[1]);
				#ifdef OTA_ZST_TAR
				g_total_size += g_update_info.partition_info[i].md5_scope[0];
				#endif
		} else {
			OTA_LOGERR("parse json update partition fail!\n");
			return -1;
		}
	}
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Parsing the json data buffer and update upgrade information structure
 *
 * @param[in] filebuf: the json data buffer pointer
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_updated g_update_info: OTA upgrade information structure pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int ota_parse_json(const char *filebuf)
{
	cJSON  *json_root = NULL;
	cJSON  *array_item = NULL;
	cJSON  *partition_info_item = NULL;
	int32_t ret = 0;

	json_root = cJSON_Parse(filebuf);
	if (NULL == json_root) {
		OTA_LOGERR("parse json fail\n");
		return -1;
	}
	memset(&g_update_info, 0, sizeof(g_update_info));
	if (NULL != cJSON_GetObjectItem(json_root, "antirollbackUpdate_host") &&
	    ota_json_int_item_parse(json_root, "antirollbackUpdate_host",
				    &g_update_info.host_up_flag) < 0) {
		OTA_LOGERR("Parse config %s failed\n", "antirollbackUpdate_host");
		return -1;
	}
	if (NULL != cJSON_GetObjectItem(json_root, "antirollbackUpdate_hsm") &&
	    ota_json_int_item_parse(json_root, "antirollbackUpdate_hsm",
				    &g_update_info.hsm_up_flag) < 0) {
		OTA_LOGERR("Parse config %s failed\n", "antirollbackUpdate_hsm");
		return -1;
	}
	g_update_info.diff_flag = 0;
	if (NULL != cJSON_GetObjectItem(json_root, "sys_version") &&
	    ota_json_str_item_parse(json_root, "sys_version",
				    g_update_info.sys_ver) < 0) {
		OTA_LOGERR("Parse config %s failed\n", "sys_version");
		return -1;
	}
	if (NULL != cJSON_GetObjectItem(json_root, "old_sys_version") &&
	    ota_json_str_item_parse(json_root, "old_sys_version",
				    g_update_info.old_sys_ver) < 0) {
		OTA_LOGERR("Parse config %s failed\n", "old_sys_version");
		return -1;
	}
	if (NULL != cJSON_GetObjectItem(json_root, "backup_dir") &&
	   ota_json_str_item_parse(json_root, "backup_dir",
				g_update_info.backup_dir) < 0) {
		OTA_LOGERR("Parse config %s failed\n", "backup_dir");
		return -1;
	}
	if (NULL != cJSON_GetObjectItem(json_root, "ab_sync")) {
		if (ota_json_int_item_parse(json_root, "ab_sync",
					    &g_update_info.ab_sync) < 0) {
			OTA_LOGERR("Parse config %s failed\n", "ab_sync");
			return -1;
		}
	} else {
		g_update_info.ab_sync = (int)0;
	}

	if (NULL != cJSON_GetObjectItem(json_root, "nor_sign") &&
	    0 != ota_json_int_item_parse(json_root, "nor_sign",
				    &g_update_info.nor_sign)) {
		OTA_LOGERR("Parse config %s failed\n", "nor_sign");
		return -1;
	}

	/* set bd_secure */
	ret = ota_set_bd_secure(g_update_info.nor_sign);
	if (ret < 0){
		OTA_LOGERR("unable to set bd_secure\n");
		return -1;
	}

	#ifdef OTA_NON_PCV
	if (NULL != cJSON_GetObjectItem(json_root, "non_pcv")) {
		if (ota_json_int_item_parse(json_root, "non_pcv",
					    &g_update_info.non_pcv) < 0) {
			OTA_LOGERR("Parse config %s failed\n", "non_pcv");
			return -1;
		}
	} else {
		g_update_info.non_pcv = (int)0;
	}
	#endif

	array_item = cJSON_GetObjectItem(json_root, "update_partition");
	partition_info_item = cJSON_GetObjectItem(json_root, "partition_info");
	if ((array_item != NULL) && (partition_info_item != NULL)) {
		ret = ota_get_part_info(partition_info_item, array_item);
		if (ret) {
			OTA_LOGERR(
				"get partition information from json failed\n");
		}
	} else {
		OTA_LOGERR("get partition info item or array item failed\n");
		ret = -1;
	}
	cJSON_Delete(json_root);
	return ret;
}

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
 * @data_updated g_update_info: created here
 * @data_updated g_update_info.parse_flag: update json parsing flag
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_parse_config_file(char *json_file)
{
	char   *filename = json_file, *filebuf = NULL;
	FILE   *fp = NULL;
	long	file_size = 0;
	int32_t ret;
	if (filename == NULL) {
		OTA_LOGERR("json file is null!\n");
		return -1;
	}
	if (g_update_info.parse_flag != 0) {
		memset(&g_update_info, 0, sizeof(g_update_info));
		OTA_LOGINFO("Reset update information\n");
	}
	file_size = get_file_size(filename);
	if (file_size <= 0) {
		OTA_LOGERR("json file size is zero!\n");
		return -1;
	}
	fp = fopen(filename, "r");
	if (fp == NULL) {
		OTA_LOGERR("open %s fail!\n", filename);
		return -1;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_02
	filebuf = (char *)malloc((size_t)file_size + 1U);
	if (NULL == filebuf) {
		OTA_LOGERR("malloc buff fail!\n");
		(void)fclose(fp);
		return -1;
	}
	memset(filebuf, 0, (size_t)file_size);
	ret = (int32_t)fread(filebuf, (size_t)file_size, 1, fp);
	if (ret < 1) { /* ret from fread, short item means fread not successful */
		OTA_LOGERR("read %s failed\n", filename);
		(void)fclose(fp);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(filebuf);
		return -1;
	}
	(void)fclose(fp);
	if (ota_parse_json(filebuf)) {
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
		free(filebuf);
		OTA_LOGERR("parse json:%s fail!\n", filename);
		return -1;
	}
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_02
	free(filebuf);
	g_update_info.parse_flag = 1;
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Compare mtd device information
 *
 * @param[in] info_on_file: Mtd device Properties of partition in the partition table
 * @param[in] order: Serial number of the mtd device
 * @param[in] info_on_nor: Device Properties to Compare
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
#ifdef __linux__
static int32_t nor_gpt_info_cmp(char *info_on_file, uint8_t order,
				char *info_on_nor)
{
	FILE  *gpt_on_nor = NULL;
	char   nor_gpt_info[MAX_PART_NAME_LEN] = { 0 };
	char  *p = nor_gpt_info;
	char   nor_part_path[MAX_FILE_PTAH_LEN] = { 0 };
	size_t count;

	(void)snprintf(nor_part_path, MAX_FILE_PTAH_LEN, "%s%d/%s", NOR_PART_INFO,
		 order, info_on_nor);
	gpt_on_nor = fopen(nor_part_path, "r");
	if (NULL == gpt_on_nor) {
		OTA_LOGERR("nor:%s not found!\n", nor_part_path);
		return -1;
	}
	count = fread(nor_gpt_info, sizeof(char), MAX_PART_NAME_LEN, gpt_on_nor);
	if (count == 0U) {
		OTA_LOGERR("nor:%s read failed!\n", nor_part_path);
		(void)fclose(gpt_on_nor);
		return -1;
	}
	(void)fclose(gpt_on_nor);
	while(*p) {
		if (*p == ' ' || *p == '\n') {
			*p = '\0';
			break;
		}
		p++;
	}
	if (info_on_file != NULL && (strcmp(info_on_file, nor_gpt_info) != 0)) {
		OTA_LOGERR("nor:%s and %s compare failed!\n", info_on_file,
			   nor_gpt_info);
		return -1;
	}
	return 0;
}
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t nor_gpt_info_cmp(struct gpt_line* gpt_line, uint8_t order)
{
	FILE  *gpt_on_nor = NULL;
	char   nor_gpt_info[512] = { 0 };
	char*	char_ret = NULL;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct nor_line nor_line;
	int		ret = -1;
	uint64_t	size;
	const unsigned nor_over_offset = 0x800U;
	OTA_LOGINFO("name %s order: %u\n", gpt_line->name, order);


	gpt_on_nor = fopen(NOR_PART_INFO, "r");
	if (NULL == gpt_on_nor) {
		OTA_LOGERR("nor:%s not found!\n", NOR_PART_INFO);
		ret = -ENOENT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err;
	}
	for (uint8_t i = 0; i < GPT_ENTRY_MAX; i++) {
		char_ret = read_line(gpt_on_nor, nor_gpt_info, sizeof(nor_gpt_info));
		if (char_ret == NULL) {
			OTA_LOGERR("read dev's %s'th nor conf failed\n", gpt_line->name);
			ret = -ENOENT;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto err;
		}
		if (0U == i)
			continue;
		ret = parse_nor_line(nor_gpt_info, &nor_line);
		if (ret < 0) {
			OTA_LOGERR("parse nor line %s failed!\n", nor_gpt_info);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto err;
		}
		if (0 == strncmp(gpt_line->name, nor_line.name, 10))
			break;
	}

	// compare
	ret = -1;
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_15.7_01
	if (g_update_info.diff_flag == 2U) {
		ret = 0;
	} else if (gpt_line->start == nor_line.offset) {
		size = gpt_line->end - gpt_line->start + 1UL;
		if (size == nor_line.size - nor_over_offset) {
				ret = 0;
		}
	}
	if (ret == -1) {
		OTA_LOGINFO("gpt_line name %s, start %ld, end %ld, nor_line name %s, size %ld, offset %ld\n",
				gpt_line->name, gpt_line->start, gpt_line->end,
				nor_line.name, nor_line.size, nor_line.offset);
	}

err:
	if(gpt_on_nor != NULL)
		(void)fclose(gpt_on_nor);
	return ret;
}
#endif

static int32_t part_nor_check_is_abpart(char *part_name)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	int len = strlen(part_name);

        if(len < 2) {
                return 0;
        }

        if(part_name[len-2] == '_' && (part_name[len-1] == 'a' || part_name[len-1] == 'b')) {
                if(part_name[len-1] == 'a') {
                return PART_TYPE_A; /* suffix a part */
                } else {
                return PART_TYPE_B; /* suffix b part */
                }
        } else {
                return 0;
        }
}

static int32_t part_nor_check_update_inpkg(char *part_name)
{
	int32_t i;
	int32_t len;
	int32_t update_in_pkg=0;
	char part_no_suffix[ARRAY_32];

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	len = strlen(part_name);
	if(len < 2)
		return -1;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	strncpy(part_no_suffix, part_name, ARRAY_32-2);
	part_no_suffix[len-2] = '\0';

	for (i=0; i < g_update_info.update_size; i++) {
		if (strncmp(part_no_suffix, g_update_info.update_partition[i], sizeof(part_no_suffix)) == 0) {
			update_in_pkg = 1;
			break;
		}
	}

	return update_in_pkg;
}

#ifdef __linux__
/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief NOR partition table comparison
 *
 * @param[in] tokens: An array of pointers representing the name, size, and offset of the partition in the partition table file
 * @param[in] order: Serial number of the mtd device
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
static int32_t nor_gpt_cmp(char *tokens[], uint8_t order)
{
	char	*nor_name = "name";
	char	*nor_size = "size";
	char	*nor_offset = "offset";
	uint64_t l_offset = 0;
	uint64_t l_size = 0;
	char	 offset[MAX_PART_NAME_LEN] = { 0 };
	char	 size[MAX_PART_NAME_LEN] = { 0 };
	int32_t is_abpart;
	int32_t ret;

    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	l_offset = strtoul(tokens[1], NULL, 10);
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	l_size = (strtoul(tokens[2], NULL, 10) -
		  strtoul(tokens[1], NULL, 10) + 1U);
	(void)snprintf(offset, MAX_PART_NAME_LEN, "%ld", l_offset);
	(void)snprintf(size, MAX_PART_NAME_LEN, "%ld", l_size + 0x800U);

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	ret = (int32_t)(
                        (0 != nor_gpt_info_cmp(tokens[0], order, nor_name)) ||
	       		(0 != nor_gpt_info_cmp(offset, order, nor_offset)) ||
	       		(0 != nor_gpt_info_cmp(size, order, nor_size))
			);

	if (ret != 0)
		return ret;

	is_abpart = part_nor_check_is_abpart(tokens[0]);
	if (is_abpart == PART_TYPE_A || is_abpart == PART_TYPE_B) {
		if (part_nor_check_update_inpkg(tokens[0]) != 1) {
			if (is_abpart == PART_TYPE_A) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				g_ota_nor_sync_data.offsetA[g_ota_nor_sync_data.imagenum] = atoi(offset);
			} else {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				g_ota_nor_sync_data.offsetB[g_ota_nor_sync_data.imagenum] = atoi(offset);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				g_ota_nor_sync_data.length[g_ota_nor_sync_data.imagenum] = atoi(size) - SIZE_2K; /* align to the signature data */
				g_ota_nor_sync_data.imagenum++;
			}
		}
	}

	return ret;
}
#else
static int32_t nor_gpt_cmp(struct gpt_line *line, uint8_t order)
{
	uint64_t l_offset = 0;
	uint64_t l_size = 0;
	char	 offset[MAX_PART_NAME_LEN] = { 0 };
	char	 size[MAX_PART_NAME_LEN] = { 0 };
	int32_t is_abpart;
	int32_t ret;

    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	l_offset = line->start;
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
	//coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
	//coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	l_size = line->end - line->start + 1UL;
	(void)snprintf(offset, MAX_PART_NAME_LEN, "%ld", l_offset);
	(void)snprintf(size, MAX_PART_NAME_LEN, "%ld", l_size + 0x800U);

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	ret = nor_gpt_info_cmp(line, order);

	if (ret != 0)
		return ret;

	is_abpart = part_nor_check_is_abpart(line->name);
	if (is_abpart == PART_TYPE_A || is_abpart == PART_TYPE_B) {
		if (part_nor_check_update_inpkg(line->name) != 1) {
			if (is_abpart == PART_TYPE_A) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				g_ota_nor_sync_data.offsetA[g_ota_nor_sync_data.imagenum] = atoi(offset);
			} else {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				g_ota_nor_sync_data.offsetB[g_ota_nor_sync_data.imagenum] = atoi(offset);
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                //coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
				g_ota_nor_sync_data.length[g_ota_nor_sync_data.imagenum] = atoi(size) - SIZE_2K; /* align to the signature data */
				g_ota_nor_sync_data.imagenum++;
			}
		}
	}

	return ret;
}
#endif

static int32_t get_lba_size(const char *path) {
	#ifdef __linux__
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	int32_t fd;
	int32_t blockSize;

	if ((fd = open(path, O_RDONLY)) < (int)0)
	{
		OTA_LOGERR("Failed to open %s\n%s\n", path, strerror(errno));
		return -1;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (ioctl(fd, BLKPBSZGET, &blockSize) < (int)0) {
		OTA_LOGERR("%s\n", strerror(errno));
		close(fd);
		return -1;
	}
	close(fd);
	return blockSize;
	#endif
	#ifdef __QNX__
	struct statvfs vfs;
	if (statvfs(path, &vfs) == -1) {
		perror("statvfs failed");
		return -1;
	}
	OTA_LOGINFO("block size: %ld", vfs.f_bsize);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	return vfs.f_bsize;  // Returns block size in bytes UFS 4096 verify ok
	/* UFS 4096, emmc is 512 */
	#endif
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief EMMC partition table comparison
 *
 * @param[in] gpt_entries: Partition entry information in mbr
 * @param[in] tokens: An array of pointers representing the name, size, and offset of the partition in the partition table file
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
#ifdef __linux__
static int32_t emmc_gpt_cmp(struct gpt_entry *gpt_entries, char *tokens[])
{
	char name_translated[MAX_GPT_ENTRY_LEN] = { 0 };
	int32_t lba_size;

	if ((lba_size = get_lba_size(EMMC_DEV_PATH)) <= 0) {
		OTA_LOGERR("Get LBA size failed\n");
		return -1;
	}
	convert_partname(gpt_entries->part_name, name_translated);
	if (strcmp(name_translated, "userdata") == 0) {
		return 1;
	}
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	if (0 != strcmp(name_translated, tokens[0]) ||
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
        //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	    (long)(gpt_entries->start_lba * (uint64_t)lba_size) != strtol(tokens[1], NULL, 10) ||
	    (gpt_entries->end_lba + 1U) * (uint64_t)lba_size - 1U != (uint64_t)strtol(tokens[2], NULL, 10)) {
		OTA_LOGERR("GPT mismatch found at: file:%s vs on_disk:%s\n",
			   tokens[0], name_translated);
		return -1;
	}
	return 0;
}
#else
static int32_t emmc_gpt_cmp(struct gpt_entry *gpt_entries, struct gpt_line *line)
{
	char name_translated[MAX_GPT_ENTRY_LEN] = { 0 };
	int32_t lba_size;

	if ((lba_size = get_lba_size(EMMC_DEV_PATH)) <= 0) {
		OTA_LOGERR("Get LBA size failed\n");
		return -1;
	}
	convert_partname(gpt_entries->part_name, name_translated);
	if (strcmp(name_translated, "userdata") == 0) {
		return 1;
	}
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
	if (0 != strcmp(name_translated, line->name) ||
        //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
        //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	    (gpt_entries->start_lba * (uint64_t)lba_size) != line->start ||
	    (gpt_entries->end_lba + 1U) * (uint64_t)lba_size - 1U != line->end) {
		OTA_LOGERR("GPT mismatch found at: file:%s vs on_disk:%s\n",
			   line->name, name_translated);
		return -1;
	}
	return 0;
}
#endif

#ifdef __linux__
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
int32_t verify_gpt_config(const char *unzip_dir)
{
	size_t		 len = 0;
	ssize_t 	ret, read_len;
	uint8_t		 token_iter = 0, emmc_ord = 0, nor_ord = 1;
	char		*line_ptr, *line_ptr_tmp, *token, *end_ptr;
	char		*tokens[4] = { 0 };
	char		 line[512] = { 0 };
	FILE		*gpt_on_file = NULL;
	FILE            *gpt_on_emmc = NULL;
	struct gpt_entry gpt_entries[GPT_ENTRY_MAX] = { 0 };
	char		 gpt_path[MAX_FILE_PTAH_LEN] = { 0 };
	int32_t		 lba_size = 0;
	int32_t		 emmc_last = 0;

	memset(&g_ota_nor_sync_data, 0, sizeof(g_ota_nor_sync_data));

	if ((lba_size = get_lba_size(EMMC_DEV_PATH)) <= 0) {
		OTA_LOGERR("Cannot get LBA size\n");
		return -1;
	}

	(void)snprintf(gpt_path, sizeof(gpt_path), "%s/%s", unzip_dir, OTA_GPT_FILE);

	gpt_on_emmc = fopen(EMMC_DEV_PATH, "r");
	if (NULL == gpt_on_emmc) {
		OTA_LOGERR("mmc:%s not found!\n", EMMC_DEV_PATH);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_03
		goto _return;
	}

	gpt_on_file = fopen(gpt_path, "r");
	if (NULL == gpt_on_file) {
		OTA_LOGERR("%s not found!\n", gpt_path);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto close_gpt_emmc;
	}
	/* Read gpt from mmc */
	/* first lba is mbr, second is gpt header, total 2 * lba bytes */
	(void)fseek(gpt_on_emmc, 2 * (long)lba_size, SEEK_SET);
	ret = (ssize_t)fread(&gpt_entries, sizeof(struct gpt_entry), GPT_ENTRY_MAX,
		    gpt_on_emmc);
	if (ret != (ssize_t)GPT_ENTRY_MAX) {
		OTA_LOGERR("read short: %u\n", (unsigned int)ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto close_gpt_file;
	}

	line_ptr = line;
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
        //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
        //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		if ((int)strtol(tokens[3], &end_ptr, 10) == (int)OTA_EMMC) {
			if (emmc_last > 0) {
				continue;
			}
			emmc_last = emmc_gpt_cmp(&gpt_entries[emmc_ord], tokens);
			if (emmc_last < 0) {
				OTA_LOGERR("emmc partition verify failed\n");
				ret = -1;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto close_gpt_file;
			}
			emmc_ord++;
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
        //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
        //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
		//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
		} else if ((int)strtol(tokens[3], &end_ptr, 10) == (int)OTA_NOR ) {
			if (nor_gpt_cmp(tokens, nor_ord) != 0) {
				OTA_LOGERR("nor partition verify failed\n");
				ret = -1;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto close_gpt_file;
			}
			nor_ord++;
		} else {
			OTA_LOGERR("gpt_conf medium error: %s\n", line_ptr_tmp);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto close_gpt_file;
		}
	}

	OTA_LOGINFO("verify gpt config success!\n");
	ret = 0;

close_gpt_file:
	(void)fclose(gpt_on_file);
close_gpt_emmc:
	(void)fclose(gpt_on_emmc);
_return:
	return (int32_t)ret;
}
#else
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t verify_gpt_config(const char *unzip_dir)
{
	ssize_t		ret;
	uint8_t		emmc_ord = 0, nor_ord = 1;
	char		line[512] = { 0 };
	FILE		*gpt_on_file = NULL;
	FILE		*gpt_on_emmc = NULL;
	struct gpt_entry gpt_entries[GPT_ENTRY_MAX] = { 0 };
	char		 gpt_path[MAX_FILE_PTAH_LEN] = { 0 };
	int32_t		 lba_size = 0;
	int32_t		 emmc_last = 0, i = 0, is_abpart;
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	struct gpt_line gpt_line;

	memset(&g_ota_nor_sync_data, 0, sizeof(g_ota_nor_sync_data));

	if ((lba_size = get_lba_size(EMMC_DEV_PATH)) <= 0) {
		OTA_LOGERR("Cannot get LBA size\n");
		return -1;
	}

	(void)snprintf(gpt_path, sizeof(gpt_path), "%s/%s", unzip_dir, OTA_GPT_FILE);

	gpt_on_emmc = fopen(EMMC_DEV_PATH, "r");
	if (NULL == gpt_on_emmc) {
		OTA_LOGERR("mmc:%s not found!\n", EMMC_DEV_PATH);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_03
		goto _return;
	}

	gpt_on_file = fopen(gpt_path, "r");
	if (NULL == gpt_on_file) {
		OTA_LOGERR("%s not found!\n", gpt_path);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto close_gpt_emmc;
	}
	/* Read gpt from mmc */
	/* first lba is mbr, second is gpt header, total 2 * lba bytes */
	(void)fseek(gpt_on_emmc, 2 * (long)lba_size, SEEK_SET);
	ret = (ssize_t)fread(&gpt_entries, sizeof(struct gpt_entry), GPT_ENTRY_MAX,
		    gpt_on_emmc);
	if (ret != (ssize_t)GPT_ENTRY_MAX) {
		OTA_LOGERR("read short: %u\n", (unsigned int)ret);
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto close_gpt_file;
	}

	/* start compare line by line */
	while (NULL !=read_line(gpt_on_file, line, sizeof(line))) {
		ret = parse_gpt_file_line(line, gpt_line.name, &gpt_line.start,
								 &gpt_line.end, &gpt_line.type);
		if (ret < 0)
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto close_gpt_file;
		if (gpt_line.type == (uint64_t)OTA_EMMC) {
			if (emmc_last > 0) {
				continue;
			}
			emmc_last = emmc_gpt_cmp(&gpt_entries[emmc_ord], &gpt_line);
			if (emmc_last < 0) {
				OTA_LOGERR("emmc partition verify failed\n");
				ret = -1;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto close_gpt_file;
			}
			emmc_ord++;
		}  else if (gpt_line.type == (uint64_t)OTA_NOR ) {
			if (nor_gpt_cmp(&gpt_line, nor_ord) != 0) {
				OTA_LOGERR("nor partition verify failed\n");
				ret = -1;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
				goto close_gpt_file;
			}
			is_abpart = part_nor_check_is_abpart(gpt_line.name);
			if (is_abpart == PART_TYPE_A || is_abpart == PART_TYPE_B) {
				if (part_nor_check_update_inpkg(gpt_line.name) != 1) {
					(void)snprintf(g_ota_flash_ab_part_name[i++],
						sizeof(g_ota_flash_ab_part_name[0]), "%s",gpt_line.name);
					OTA_LOGINFO("GPT_CONF has nor ab part: %s\r\n", g_ota_flash_ab_part_name[i-1]);
				}
			}
			nor_ord++;
		} else {
			OTA_LOGERR("gpt_conf medium error: %s\n", line);
			ret = -1;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto close_gpt_file;
		}
	}

	OTA_LOGINFO("verify gpt config success!\n");
	ret = 0;

close_gpt_file:
	(void)fclose(gpt_on_file);
close_gpt_emmc:
	(void)fclose(gpt_on_emmc);
_return:
	return (int32_t)ret;
}

#endif

#ifdef __QNX__

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Compare the md5 values of two partitions with len
 *
 * @param[in] path1: Device path pointer for partition 1
 * @param[in] path2: Device path pointer for partition 2
 * @param[in] len: len that has to verify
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
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t ota_verify_md5_part(const char *path1,
				    const char *path2,
				    size_t len) {
	unsigned char	part1_md5[ARRAY_128] = { 0 };
	unsigned char	part2_md5[ARRAY_128] = { 0 };
	OTA_LOGINFO("verify md5 between %s and %s with len %ld\n", path1, path2, len);
	if (MD5DevPart(path1,  0, (long)len, part1_md5)) {
		OTA_LOGERR("md5 %s fail\n", path1);
		return -1;
	}
	if (MD5DevPart(path2, 0, (long)len, part2_md5)) {
		OTA_LOGERR("md5 %s fail\n", path2);
		return -1;
	}
	for (int i = 0; i < (int)sizeof(part1_md5); i++) {
		if (part1_md5[i] != part2_md5[i]) {
			OTA_LOGERR("dev:%s md5 not equal dev:%s\n",
				   path1, path1);
			return -1;
		}
	}
	return 0;
}
#endif

static int32_t ota_nor_ab_sync(void)
{
	int32_t ret = 0;
	int32_t slot = 0;

	if (g_update_info.ab_sync == 0) {
		slot = ota_get_update_slot();
		OTA_LOGINFO("Start to copy flash\n");
		g_ota_nor_sync_data.valid_status = 0xdeadbeef; /* mark the sync data valid */
		if (slot == 1) {
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = ota_write_flashcmd(OTHERS_A2B_CMD, (void *)&g_ota_nor_sync_data, sizeof(g_ota_nor_sync_data), 0);
		} else if (slot == 0) {
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			ret = ota_write_flashcmd(OTHERS_B2A_CMD, (void *)&g_ota_nor_sync_data, sizeof(g_ota_nor_sync_data), 0);
		} else {
			OTA_LOGERR("Get update slot failed\n");
		}
		if (ret < 0) {
			OTA_LOGERR("AB sync failed\n");
			return -1;
		}
	}

	return ret;
}

#ifdef __QNX__
static int32_t ota_nor_ab_clone(void)
{
	int32_t 	ret = 0, slot = 0;
	char		a_part[PATH_MAX] = { 0 };
	char		b_part[PATH_MAX] = { 0 };
	size_t		len = 0;

	slot = ota_get_cur_slot();
	g_ota_nor_sync_data.valid_status = 0xdeadbeef; /* mark the sync data valid */
	if (slot == 0) {
		ret = ota_write_flashcmd(OTHERS_A2B_CMD, (void *)&g_ota_nor_sync_data, (uint32_t)sizeof(g_ota_nor_sync_data), 0);
	} else if (slot == 1) {
		ret = ota_write_flashcmd(OTHERS_B2A_CMD, (void *)&g_ota_nor_sync_data, (uint32_t)sizeof(g_ota_nor_sync_data), 0);
	} else {
		OTA_LOGERR("Get update slot failed\n");
	}
	if (ret < 0) {
		OTA_LOGERR("AB sync failed\n");
		return -1;
	}

	//Check MD5
	OTA_LOGINFO("verify md5 of cloned nor ab parts\n");
	for(int i = 0; i <  FLASH_AB_PARTS / 2; ++i) {
		if (g_ota_flash_ab_part_name[2*i][0] != '\0') {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wformat-truncation"
			(void)snprintf(a_part, sizeof(a_part), "%s/%s", BYNAME_PATH,
				g_ota_flash_ab_part_name[2*i]);
#pragma GCC diagnostic pop
			(void)snprintf(b_part, sizeof(b_part), "%s/%s", BYNAME_PATH,
				g_ota_flash_ab_part_name[2*i + 1]);
			len  = g_ota_nor_sync_data.length[i];
			ret = ota_verify_md5_part(a_part, b_part, len);
			if (ret < 0) {
				OTA_LOGERR("%s and %s md5 check failed\n", a_part, b_part);
				return -1;
			} else {
				OTA_LOGINFO("%s and %s md5 check success\n", a_part, b_part);
			}
		}
	}

	return ret;
}
#endif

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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_verify_system_image(const char *unzip_dir)
{
	int32_t		  i;
	bool		  has_vbmeta_flag = false, has_boot_flag = false;
	update_info_t	 *update_info = &g_update_info;
	partition_info_t *part_info = NULL;
	char		 *part_name = NULL;
	char		  img_path[ARRAY_128 + ARRAY_32] = { 0 };

	if (update_info->parse_flag == 0) {
		OTA_LOGERR("data.json not parsed\n");
		return -1;
	}
	for (i = 0; i < update_info->update_size; i++) {
		part_name = update_info->update_partition[i];
		part_info = &(update_info->partition_info[i]);

		if (strcmp(part_name, part_info->part_name) != 0) {
			OTA_LOGERR(
				"part name %s and part info %s is not matched\n",
				part_name, part_info->part_name);
			return -1;
		}

		/*image size verify*/
		memset(img_path, 0, (size_t)sizeof(img_path));
		(void)snprintf(img_path, sizeof(img_path), "%s/%s", unzip_dir,
			 part_info->part_file);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03


		if (0 == strcmp(part_name, VBMETA_PART_NAME)) {
			has_vbmeta_flag = true;
		}
		if (0 == strcmp(part_name, BOOT_PART_NAME)) {
			has_boot_flag = true;
		}
	}
	if (has_vbmeta_flag != has_boot_flag) {
		OTA_LOGERR("partition boot and vbmeta not match!\n");
		return -1;
	}
	OTA_LOGINFO("verify system image success!\n");
	return 0;
}

// int32_t ota_verify_secure_image(void)
// {
// 	int32_t	       i;
// 	uint32_t img_size = 0;
// 	update_info_t *update_info = &g_update_info;
// 	partition_info_t *part_info = NULL;
// 	char             *part_name = NULL;

// 	if (update_info->parse_flag == 0) {
// 		OTA_LOGERR("no parse json file!\n");
// 		return -1;
// 	}
// 	for (i = 0; i < update_info->update_size; i++) {
// 		part_name = &update_info->update_partition[i];
// 		part_info = &update_info->partition_info[i];

// 		if (strcmp(part_name, HSMFW_PART_NAME) && strcmp(part_name, HSMRCA_PART_NAME)) {
// 			OTA_LOGERR("part name %s error\n", part_name);
// 			return -1;
// 		}

// 		if (strcmp(part_name, part_info->part_name) != 0) {
// 			OTA_LOGERR("part name %s and part info %s is not matched\n", part_name, part_info->part_name);
// 			return -1;
// 		}

// 		/*image size verify*/
// 		if ((img_size = get_file_size(part_info->part_file)) <= 0) {
// 			OTA_LOGWARN("can not found part:%s image file!\n",
// 				    part_info->part_file);
// 		}
// 		part_info->img_size = img_size;
// 	}

// 	OTA_LOGINFO("verify secure image success!\n");
// 	return 0;
// }

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Check app package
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t ota_verify_app_image(void)
{
	int32_t		  i;
	long	  img_size = 0;
	update_info_t	 *update_info = &g_update_info;
	partition_info_t *part_info = NULL;
	char		 *part_name = NULL;

	if (update_info->parse_flag == 0) {
		OTA_LOGERR("no parse json file!\n");
		return -1;
	}
	for (i = 0; i < update_info->update_size; i++) {
		part_name = update_info->update_partition[i];
		part_info = &(update_info->partition_info[i]);

		if (0 != strcmp(part_name, APP_PART_NAME) &&
		    0 != strcmp(part_name, MIDDLEWARE_PART_NAME)) {
			OTA_LOGERR("part name %s error\n", part_name);
			return -1;
		}

		if (strcmp(part_name, part_info->part_name) != 0) {
			OTA_LOGERR(
				"part name %s and part info %s is not matched\n",
				part_name, part_info->part_name);
			return -1;
		}

		/*image size verify*/
		if ((img_size = get_file_size(part_info->part_file)) <= 0) {
			OTA_LOGWARN("can not found part:%s image file!\n",
				    part_info->part_file);
		}
		part_info->img_size = (uint64_t)img_size;
	}

	OTA_LOGINFO("verify app or middleware image success!\n");
	return 0;
}


#ifdef OTA_REGEX_VERSION
/**
 * @NO{S21E03C03U}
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
static int32_t parse_version_info(const char* version_str, char *verbuf) {
	int ret = -1;
	// regex：str + space + str + space + yyyymmdd-hhmmss + space + anything (reserved for further additions)
    const char* pattern = "^[^ ]+ [^ ]+ ([0-9]{8}-[0-9]{6})( .*)?$";
	regex_t regex;
	regmatch_t matches[2];  // matches[0]: whole match, matches[1]: captured group

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (version_str == NULL || verbuf == NULL) {
		OTA_LOGERR("NULL pointer or zero buffer size\n");
		return -1;
	}

	OTA_LOGINFO("pkg version_str: %s\n", version_str);
	OTA_LOGINFO("pkg version len: %zu\n", strlen(version_str));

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

		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if ((size_t)extracted_len >= MAX_VERSION_LEN) {
			OTA_LOGINFO("Buffer too small to hold extracted date. Need %d bytes, but buffer size is %d\n",
				extracted_len, MAX_VERSION_LEN);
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

#else

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Parse system version information
 *
 * @param[in] in_version: Version information string pointer
 * @param[out] out_version: Version number string pointer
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
static int32_t parse_version_info(const char *in_version, char *out_version)
{
	/*zhiwei01.li@sysgbj6 debug 20230309-120026*/
	char *strtmp = NULL;
	char *token = NULL;
	strtmp = strstr(in_version, "20");
	if (strtmp == NULL) {
		OTA_LOGERR("version:%s is format error!\n", in_version);
#ifdef IGNORE_PKG_VER_FORMAT_ERROR
        OTA_LOGINFO("Ignore package version format error!\n");
        return 0;
#else
        return -1;
#endif
	}

	token = strsep(&strtmp, " ");
	if (token == NULL) {
		OTA_LOGERR("version:%s is NULL error!\n", in_version);
		return -1;
	}
	if (token[strlen(token) - 1U] == '\n' ||
	    token[strlen(token) - 1U] == '\r') {
		token[strlen(token) - 1U] = '\0';
	}
	(void)snprintf(out_version, MAX_VERSION_LEN, "%s", token);

	return (int32_t)strlen(token);
}
#endif

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Compare OTA configuration files and system version numbers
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t verify_sys_version()
{
	char	       sys_version[MAX_VERSION_LEN] = { 0 };
	char	       pkg_version[MAX_VERSION_LEN] = { 0 };
	char	       old_pkg_version[MAX_VERSION_LEN] = { 0 };
	int32_t	       ret;
	update_info_t *update_info = &g_update_info;

	if (update_info->parse_flag == 0) {
		OTA_LOGINFO("no parse json file!\n");
		return -1;
	}

	if (strcmp(g_update_info.sys_ver, "") == 0) {
		OTA_LOGINFO("No sys_version config, skip check version\n");
		return 0;
	}
	ret = get_system_version(VERSION_FILE_PATH, sys_version);
	if (ret < 0){
		OTA_LOGERR("get system version failed!, ret is %d\n", ret);
		return ret;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	ret = parse_version_info(update_info->sys_ver, pkg_version);
	if (ret < 0) {
		OTA_LOGERR("parse pkg version failed!, ret is %d\n", ret);
		return ret;
	}
	if (strcmp(sys_version, pkg_version) > 0) {
		OTA_LOGERR(
			"package version:%s is lower than system version:%s!\n",
			pkg_version, sys_version);
#ifdef IGNORE_PKG_VER_LOW_ERROR
        OTA_LOGINFO("Ignore package version lower error!\n");
        return 0;
#else
		return -1;
#endif
	}
	OTA_LOGINFO("package version: %s system version: %s!\n", pkg_version,
		    sys_version);

	if (update_info->diff_flag == (uint8_t)0) {
		return 0;
	}
	ret = parse_version_info(update_info->old_sys_ver, old_pkg_version);
	if (ret < 0) {
		OTA_LOGERR("get old package version failed!\n");
		return -1;
	}
	if (strcmp(sys_version, old_pkg_version)) {
		OTA_LOGERR(
			"system version not equals to old package version!\n");
		return -1;
	}
	OTA_LOGINFO("verify sys version success!\n");
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get antirollback version from flash image
 *
 * @param[in] img_file_path: The image path
 * @param[out] ver: antirollback version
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
static int32_t read_flash_img_anti_ver(const char *img_file_path, uint64_t *ver)
{
	flash_header header = { 0 };
	uint16_t     _crc16_le = 0;
	unsigned long	fd_ret = 0;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	FILE	    *fd = NULL;

	fd = fopen(img_file_path, "r");
	if (NULL == fd) {
		OTA_LOGERR("open file %s failed!\n", img_file_path);
		return -1;
	}
	fd_ret = fread(&header, sizeof(header), 1, fd);
	if (fd_ret == 0UL) {
		OTA_LOGERR("get flash image antirollback version error!\n");
		(void)fclose(fd);
		return -1;
	}
	(void)fclose(fd);
	_crc16_le = htole16(CRC16((const uint8_t *)&header,
				  offsetof(struct flash_header, crc16_le)));
	if (_crc16_le != header.crc16_le) {
		OTA_LOGWARN("%s don't have antirollback version\n",
			    img_file_path);
		return 1;
	}
	*ver = header.ver;
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get antirollback version from avb image
 *
 * @param[in] img_file_path: The image path
 * @param[out] ver: antirollback version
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
static int32_t read_avb_img_anti_ver(const char *img_file_path, uint64_t *ver)
{
	int32_t ret = 0;
	unsigned long fd_ret;
	uint8_t avb_magic[AVB_MAGIC_LEN] = { 0 };
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
	FILE   *fd = NULL;

	fd = fopen(img_file_path, "r");
	if (NULL == fd) {
		OTA_LOGERR("open file %s failed!\n", img_file_path);
		return -1;
	}
	fd_ret = fread(&avb_magic, sizeof(avb_magic), 1, fd);
	if (fd_ret == 0UL) {
		OTA_LOGERR("get avb image magic error!\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	// coverity[cert_str32_c_violation:SUPPRESS]
	if (strcmp((const char *)avb_magic, AVB_MAGIC)) {
		OTA_LOGWARN("%s is not avb image!\n", img_file_path);
		ret = 1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	(void)fseek(fd, AVB_ANTIROLLBACK_OFFSET, SEEK_SET);
	fd_ret = fread(&ver, sizeof(uint64_t), 1, fd);
	if (fd_ret == 0UL) {
		OTA_LOGERR("get avb image antirollback version error!\n");
		ret = -1;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err;
	}
	ret = 0;

err:
	(void)fclose(fd);
	return ret;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Read the antirollback version in the image header and verify versions of the same class
 *
 * @param[in] image_name: image name string pointer
 * @param[in] medium: The medium in which the partition located
 * @param[out] value: version number
 * @param[in] unzip_dir: The path where the image was uncompressed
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
static int32_t read_image_anti_ver(const char *image_name, ota_medium_e medium,
				   uint32_t *value, const char *unzip_dir)
{
	int32_t	       i = 0;
	int32_t	       ret = 0;
	uint64_t       tmp_ver = 0;
	char	       img_file_path[MAX_FILE_PTAH_LEN] = { 0 };
	update_info_t *update_info = &g_update_info;

	#ifdef OTA_ZST_TAR
	char img_name_stripped[ARRAY_64];
	remove_zst_suffix(image_name, img_name_stripped, ARRAY_64);
	//coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
	(void)snprintf(img_file_path, sizeof(img_file_path), "%s/%s", unzip_dir,
		img_name_stripped);
	#else
	(void)snprintf(img_file_path, sizeof(img_file_path), "%s/%s", unzip_dir,
		image_name);
	#endif

	switch (update_info->partition_info[i].medium) {
	case OTA_NOR:
		ret = read_flash_img_anti_ver(img_file_path, &tmp_ver);
		break;
	case OTA_EMMC:
		ret = read_avb_img_anti_ver(img_file_path, &tmp_ver);
		break;
	default:
		ret = -1;
		break;
	}
	//coverity[misra_c_2012_rule_15_7_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	if (ret == -1) {
		return ret;
	} else {
		if (ret == 1) {
			return 0;
		}
	}

	if ((*value == 0U) || (*value == (uint32_t)tmp_ver)) {
		*value = (uint32_t)tmp_ver;
	} else {
		OTA_LOGERR(
			"image %s antirollback versions %ld:%d is inconsistent\n",
			img_file_path, tmp_ver, *value);
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get the antirollback version number in all image header
 *
 * @param[out] ver:hsm and host antirollback version
 * @param[in] unzip_dir: The path where the image was uncompressed
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read g_update_info: OTA upgrade information structure pointer
 * @data_updated g_update_info: OTA upgrade information structure pointer
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t get_image_antirollback(antirollback_ver_t *ver,
				      const char	 *unzip_dir)
{
	int32_t	       i, ret;
	char	      *part_name = NULL;
	update_info_t *update_info = &g_update_info;

	if (update_info->parse_flag == 0) {
		OTA_LOGINFO("no parse json file!\n");
		return -1;
	}
	for (i = 0; i < update_info->update_size; i++) {
		if (update_info->partition_info[i].have_anti_ver == 0U) {
			continue;
		}
		part_name = update_info->update_partition[i];
		if (NULL != strstr(part_name, HSMFW_PART_NAME) ||
		    NULL != strstr(part_name, HSMRCA_PART_NAME)) {
			ret = read_image_anti_ver(
				update_info->partition_info[i].part_file,
				update_info->partition_info[i].medium,
				&ver->hsm_ver, unzip_dir);
		} else {
			ret = read_image_anti_ver(
				update_info->partition_info[i].part_file,
				update_info->partition_info[i].medium,
				&ver->host_ver, unzip_dir);
		}
		if (ret < 0) {
			return ret;
		}
	}
	return 0;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t verify_antirollback_version(const char *unzip_dir)
{
	int32_t ret = 0;

	antirollback_ver_t efuse_ver = { 0 };
	antirollback_ver_t image_ver = { 0 };
	update_info_t	  *update_info = &g_update_info;

	if (update_info->parse_flag == 0) {
		OTA_LOGINFO("no parse json file!\n");
		return -1;
	}

	if (0 != get_image_antirollback(&image_ver, unzip_dir) ||
	    0 != get_efuse_antirollback(&efuse_ver)) {
		return -1;
	}

	if ((image_ver.hsm_ver < efuse_ver.hsm_ver) ||
	    (image_ver.host_ver < efuse_ver.host_ver)) {
		OTA_LOGERR("antirollback version check failed!\n");
		return -1;
	}

	image_ver.host_up_flag = (uint8_t)update_info->host_up_flag;
	image_ver.hsm_up_flag = (uint8_t)update_info->hsm_up_flag;

	ret = ota_set_anti_ver_veeprom(&image_ver);
	if (ret < 0) {
		OTA_LOGERR("set antirollback version in veeprom failed\n");
		return ret;
	}
	OTA_LOGINFO("antirollback version check success!\n");
	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t update_ota_partition_path(){
	const char unzip_suffix[]="/unzip";
	get_ota_mount_path(g_ota_dir);
	printf("g_ota_dir %s", g_ota_dir);
	g_ota_unzip_dir[0]='\n';
	// coverity[cert_str31_c_violation:SUPPRESS]
	strcpy(g_ota_unzip_dir, g_ota_dir);
	if (strlen(g_ota_dir) + strlen(unzip_suffix) >= (uint64_t)MAX_LEN_128) {
		perror("%s error\n");
		return -1;
	} else {
		strcat(g_ota_unzip_dir, unzip_suffix);
		printf("g_ota_unzip_dir:%s\n", g_ota_unzip_dir);
	}
	return 0;
}

static int prepare_antirollback_ver(const update_info_t* update_info, const char *const zip_path){
	char filename[ARRAY_64];
	(void)snprintf(filename,  ARRAY_64,  "%s.img", VBMETA_PART_NAME);
	for (int i = 0; i < update_info->update_size; i++){
		if (0 == strcmp(update_info->partition_info[i].part_name, VBMETA_PART_NAME)) {
			#ifdef OTA_ZST_TAR
			return hb_uncompress_one(zip_path, g_ota_unzip_dir, update_info->partition_info[i].part_file);
			#else
			return hb_uncompress_one(zip_path, g_ota_unzip_dir, filename);
			#endif
		}
	}

	return 0;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_03
int32_t ota_update_system_normal(const char *zip_path)
{
	int32_t	 update_slot = -1;
	char	 config_file[ARRAY_128] = { 0 };

	char ota_mount_path[MAX_LEN_128] = "/ota";

	if (makedir(g_ota_unzip_dir)) {
		OTA_LOGERR("make ota unzip file dir error!\n");
		return -1;
	}
	get_ota_mount_path(ota_mount_path);

	if (ota_check_mount_point(g_ota_dir)) {
		OTA_LOGERR("ota set system ab mode failed!\n");
		return -1;
	}
	if (hb_uncompress_one(zip_path, g_ota_unzip_dir, OTA_DATA_FILE))
		return -1;
	if (hb_uncompress_one(zip_path, g_ota_unzip_dir, OTA_GPT_FILE))
		return -1;

	(void)snprintf(config_file, sizeof(config_file), "%s/%s", g_ota_unzip_dir,
		 OTA_DATA_FILE);
	if (ota_parse_config_file(config_file)) {
		OTA_LOGERR("error:ota parse config file failed!\n");
		return -1;
	}
	OTA_LOGDEBUG("update diff_flag %d", g_update_info.diff_flag);
	if (ota_verify_system_image(g_ota_unzip_dir)) {
		return -1;
	}
	if (verify_gpt_config(g_ota_unzip_dir)) {
		return -1;
	}
	if (verify_sys_version()) {
		return -1;
	}

	prepare_antirollback_ver(&g_update_info, zip_path);
	if (verify_antirollback_version(g_ota_unzip_dir)) {
		return -1;
	}

	if (ota_set_up_status(OTA_FLAG_BURN)) {
		OTA_LOGERR("set update flag %d failed\n", OTA_FLAG_BURN);
		return -1;
	}

	update_slot = ota_get_update_slot();
	OTA_LOGINFO("curslot from cmdline %d\n", update_slot);
	if (update_slot < 0)
		return -1;
	if (ota_set_slot_unbootable(update_slot)) {
		return -1;
	}

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	if (ota_update_partitions(zip_path, g_ota_unzip_dir, (bool)g_update_info.ab_sync) != 0) {
		OTA_LOGERR("ota update system software failed!\n");
		return -1;
	}

	if (ota_set_up_status(OTA_FLAG_VERIFY)) {
		OTA_LOGERR("set update flag %d failed\n", OTA_FLAG_VERIFY);
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade app parameter in OTA
 *
 * @param[in] zip_path: zip package path string pointer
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ota_update_param_normal(const char *zip_path)
{
	int32_t	 update_slot = -1;
	uint64_t img_size = 0;

	if (ota_check_mount_point(g_ota_dir)) {
		OTA_LOGERR("ota set system ab mode failed!\n");
		return -1;
	}

	if (unzip_ota_file(zip_path, g_ota_unzip_dir, &img_size)) {
		return -1;
	}

	if (ota_verify_param_package(g_ota_unzip_dir)) {
		return -1;
	}

	update_slot = ota_get_update_slot();
	if (update_slot < 0) {
		OTA_LOGERR("Get current slot failed\n");
		return -1;
	}
	if (ota_set_slot_unbootable(update_slot)) {
		return -1;
	}

	if (ota_set_up_status(OTA_FLAG_BURN)) {
		OTA_LOGERR("set update flag %d failed\n", OTA_FLAG_BURN);
		return -1;
	}

	if (ota_set_param_up_status(OTA_FLAG_BURN)) {
		OTA_LOGERR("set param update flag %d failed\n", OTA_FLAG_BURN);
		return -1;
	}

	if (ota_update_param_part(g_ota_unzip_dir) != 0) {
		OTA_LOGERR("ota param software failed!\n");
		return -1;
	}

	if (ota_set_param_up_status(OTA_FLAG_VERIFY)) {
		OTA_LOGERR("set param update flag %d failed\n",
			   OTA_FLAG_VERIFY);
		return -1;
	}

	if (ota_set_up_status(OTA_FLAG_VERIFY)) {
		OTA_LOGERR("set update flag %d failed\n", OTA_FLAG_VERIFY);
		return -1;
	}

	return 0;
}

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t ota_update_clone_normal(const char *zip_path)
{
	uint64_t img_size = 0;
	char	 config_file[ARRAY_128] = { 0 };
	char ota_mount_path[MAX_LEN_128] = "/ota";

	if (makedir(g_ota_unzip_dir)) {
		OTA_LOGERR("make ota unzip file dir error!\n");
		return -1;
	}
	get_ota_mount_path(ota_mount_path);

	if (ota_check_mount_point(g_ota_dir)) {
		OTA_LOGERR("ota set system ab mode failed!\n");
		return -1;
	}
	if (hb_uncompress_one(zip_path, g_ota_unzip_dir, OTA_DATA_FILE))
		return -1;
	if (hb_uncompress_one(zip_path, g_ota_unzip_dir, OTA_GPT_FILE))
		return -1;

	(void)snprintf(config_file, sizeof(config_file), "%s/%s", g_ota_unzip_dir,
		 OTA_DATA_FILE);
	if (ota_parse_config_file(config_file)) {
		OTA_LOGERR("error:ota parse config file failed!\n");
		return -1;
	}

	if (g_update_info.diff_flag == 1U){
		if (unzip_ota_file(zip_path, g_ota_unzip_dir, &img_size)) {
			return -1;
		}
	}
	if (ota_verify_system_image(g_ota_unzip_dir)) {
		return -1;
	}
	/* verify gpt config and get the nor ab to clone */
	if (verify_gpt_config(g_ota_unzip_dir)) {
		return -1;
	}

	// Clone bak part on mtd
	// set_imgname("bak on mtd");
	// OTA_LOGINFO("Begin to clone back part on mtd\n");
	// if (otaCloneBackPart(HSM_B2M_CMD) < 0) {
	// 	OTA_LOGERR("BAK part on mtd sync failed\n");
	// 	return -1;
	// }
	set_progress(30u);

	// Clone AB part on mtd
	set_imgname("AB on mtd");
	OTA_LOGINFO("Begin to clone AB part on mtd\n");
	if(ota_nor_ab_clone() < 0 ) {
		OTA_LOGERR("AB part on mtd sync failed\n");
		return -1;
	}
	set_progress(50u);

	// Clone AB part on emmc
	set_imgname("AB on blk");
	OTA_LOGINFO("Begin to clone AB back part on blk\n");
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	if (ota_update_partitions(zip_path, g_ota_unzip_dir, (bool)g_update_info.ab_sync) != 0) {
		OTA_LOGERR("AB part on blk sync failed!\n");
		return -1;
	}
	set_progress(90u);

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
int32_t do_clone_img(const char *zip_path)
{
	ota_boot_mode_e boot_mode = 0;
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	boot_mode = (ota_boot_mode_e)get_boot_mode();
	if (boot_mode == NORMAL_MODE) {
		return ota_update_clone_normal(zip_path);
	} else if (boot_mode == RECOVERY_MODE) {
		OTA_LOGERR("clone is not supported in recovery mode\n")
		return -1;
	} else {
		OTA_LOGERR("Wrong boot mode [%d]\n", boot_mode);
		return -1;
	}
}
#endif

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade app
 *
 * @param[in] zip_path: zip package path string pointer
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
int32_t do_app_img(const char *zip_path)
{
	ota_boot_mode_e boot_mode = 0;

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	boot_mode = (ota_boot_mode_e)get_boot_mode();
	if (boot_mode == NORMAL_MODE) {
		return ota_update_system_normal(zip_path);
	} else if (boot_mode == RECOVERY_MODE) {
		OTA_LOGERR("app or middleware forced upgrading is not supported\n")
		return -1;
	} else {
		OTA_LOGERR("Wrong boot mode [%d]\n", boot_mode);
		return -1;
	}
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade system software
 *
 * @param[in] zip_path: zip package path string pointer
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
int32_t do_system_img(const char *zip_path)
{
	ota_boot_mode_e boot_mode = 0;
	int32_t ret;

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	boot_mode = (ota_boot_mode_e)get_boot_mode();
	if (boot_mode == NORMAL_MODE) {
		ret = ota_update_system_normal(zip_path);
	} else if (boot_mode == RECOVERY_MODE) {
		ret = ota_update_system_recovery(zip_path);
	} else {
		OTA_LOGERR("Wrong boot mode [%d]\n", boot_mode);
		ret = -1;
	}
	return ret;
}
/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Upgrade app parameter
 *
 * @param[in] zip_path: zip package path string pointer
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
int32_t do_param_part(const char *zip_path)
{
	ota_boot_mode_e boot_mode = 0;

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	boot_mode = (ota_boot_mode_e)get_boot_mode();
	if (boot_mode == NORMAL_MODE) {
		ota_update_param_normal(zip_path);
	} else if (boot_mode == RECOVERY_MODE) {
		OTA_LOGERR("app param forced upgrading is not supported\n")
		return -1;
	} else {
		OTA_LOGERR("Wrong boot mode [%d]\n", boot_mode);
		return -1;
	}
	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Check if all of the pkg files are legal
 *
 * @retval =0: legal
 * @retval -OTAERR_NO_EXISTS: The file is not exist
 * @retval -OTAERR_FIlE_TYPE: File type illegal
 *
 * @data_read g_ota_pkgs: The upgrade packages
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int32_t ota_check_package(void)
{
	struct ota_packages_separate *pkg;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	foreach_separate(pkg)
	{
		if (pkg->zip_path[0] == '\0') {
			continue;
		}
		OTA_LOGINFO("zip_path: %s\n", pkg->zip_path)
		if (access(pkg->zip_path, F_OK) < 0) {
			OTA_LOGERR("cannot read file: %s\n", pkg->zip_path);
			return -(int32_t)OTAERR_NO_EXISTS;
		}
		#ifndef OTA_ZST_TAR
		if (ota_check_file(pkg->zip_path, OTA_COMPRESS_METHOD) != 0){
		#else
		if (ota_check_file(pkg->zip_path, OTA_COMPRESS_METHOD) != 0
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			&& ota_check_file(pkg->zip_path, "tar")) {
		#endif
				OTA_LOGERR("unsupported file suffix %s\n", pkg->zip_path);
			return -(int32_t)OTAERR_FILE_TYPE;
		}
	}

	return 0;
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief Get the size of all packages
 *
 * @retval =0: success
 * @retval -OTAERR_IMG_SIZE: failed
 *
 * @data_updated g_ota_pkgs: The upgrade packages
 * @data_updated g_total_size: Total size of all packages
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
static int64_t ota_get_img_size()
{
#ifndef OTA_ZST_TAR
	int64_t			      ret = 0;
	uint64_t		      pkg_size = 0;
	struct ota_packages_separate *pkg;

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	foreach_separate(pkg)
	{
		if (pkg->zip_path[0] == '\0') {
			continue;
		}
		pkg_size = 0;
		if ((ret = hb_get_zip_size(pkg->zip_path, &pkg_size)) < 0) {
			OTA_LOGERR("get image [%s] size failed\n",
				   pkg->zip_path);
			return -(int32_t)OTAERR_IMG_SIZE;
		}
		pkg->total_size = pkg_size;
		g_total_size += pkg_size;
		OTA_LOGDEBUG("g_total_size: %lu,\n", g_total_size);
	}
#endif
	return 0;
}

static int32_t clear_ota_unzip_dir(void) {
	char cmd[MAX_LEN_128] = "rm -rf ";
	if(strlen(cmd) + strlen(g_ota_unzip_dir) >= (uint64_t)MAX_LEN_128) {
		perror("ota_unzip_path too long\n");
		return -1;
	} else{
		strcat(cmd, g_ota_unzip_dir);
	}
	return ota_system_exe(cmd);
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t ota_start_upgrade(void)
{
	int32_t			      ret = 0;
	struct ota_packages_separate *pkg;
	#ifdef __QNX__
	int32_t	has_clone = 0; /* has clone.zip */
	#endif

	#ifndef OTA_SKIP_MAIN_BACK
	ota_update_flag_e m2b_sync_status;
	if (ota_get_backup_up_status(&m2b_sync_status)) {
		OTA_LOGERR("get backup up status failed, using default OTA_FLAG_NORMAL\n");
		m2b_sync_status = OTA_FLAG_NORMAL;
	}
	OTA_LOGINFO("m2b_status %d\n", m2b_sync_status);
	if (OTA_FLAG_BURN == m2b_sync_status) {
		OTA_LOGINFO("Last main to bak not completed, Start to sync from main to back\n");
		ret = ota_sync_back_part(HSM_M2B_CMD);
		if (ret < 0) {
			OTA_LOGERR("sync from main to bak failed, ret is %d\n", ret);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			return ret;
		}
		if (ota_set_backup_up_status(OTA_FLAG_NORMAL)){
			OTA_LOGERR("set backup up status OTA_FLAG_NORMAL failed\n");
			return -(int32_t)OTAERR_IO;
		}
		if (0 == ota_get_backup_up_status(&m2b_sync_status)) {
			OTA_LOGINFO("m2b_status %d\n", m2b_sync_status);
		}else {
			OTA_LOGERR("get backup up status failed, using default OTA_FLAG_NORMAL\n");
			m2b_sync_status = OTA_FLAG_NORMAL;
		}
	}
	#endif

	ret = ota_check_package();
	if (ret < 0) {
		return ret;
	}

	ret = (int32_t)ota_get_img_size();
	if (ret < 0) {
		return ret;
	}

	if (clear_ota_unzip_dir() < 0) {
		OTA_LOGERR("Clear unzip dir failed\n");
		return -1;
	}

	if (ota_check_cur_slot_bootable() < 0) {
		OTA_LOGERR("Current slot was marked unbootable, please reset the system\n");
		ota_set_veeprom_flag_default();
		return -1;
	}

	memset(&g_update_part, 0, sizeof(g_update_part));

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	foreach_separate(pkg)
	{
		if (pkg->zip_path[0] != '\0' && NULL != pkg->pkg_handler) {
			#ifdef __QNX__
			if(pkg->pkg_handler == do_clone_img) {
				OTA_LOGINFO("handle clone zip");
				has_clone = 1;
			}
			#endif
			if (pkg->pkg_handler(pkg->zip_path))
				return -1;
		}
	}

	#ifdef __QNX__
	if (has_clone) {
		OTA_LOGINFO("Using OTA CLONE, SKIPPING nor_ab_sync, SKIPPING copy_unupgraded_ab_parts\r\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_03
		goto exit;
	}
	#endif

	#ifdef OTA_NON_PCV
	if (0 != g_update_info.non_pcv) {
		OTA_LOGINFO("Using OTA NON PERCEIVING, SKIPPING nor_ab_sync, SKIPPING copy_unupgraded_ab_parts\r\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_03
		goto exit;
	}
	#endif

	if(ota_nor_ab_sync() != 0) {
		//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
		return -1;
	}

	if (g_update_info.ab_sync == 0 && copy_unupgraded_ab_parts() < 0) {
		OTA_LOGERR("copy unupgraded ab partitions failed\n");
		return -1;
	}
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
#if !defined(__linux__) || defined(OTA_NON_PCV)
exit:
#endif
	OTA_LOGINFO("exiting %s\r\n", __FUNCTION__);
	return 0;
}
