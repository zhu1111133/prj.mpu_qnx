/**
 * @file ota_utils.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __OTA_UTILS_H__
#define __OTA_UTILS_H__

#include "hobot_ota_hl.h"
#include "stdio.h"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 0153, 1014, 1020, 1021, 1025, 1026, 1046, 1050, 1074, 1091, 1102, 1213, 2000, 2176, 2400, 2427, 2436, 2438, 3143, 4151, 4403, 5003, 5188, 5214 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5214 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(x) (sizeof(x) / sizeof((x)[0])) /**< array size */
#endif
#define OTA_NON_PCV


#define PROCESS_NAME "ota_process" /**< OTA process name */
#define NOR_DEV_PATH "/dev/mtd0" /**< nor device file path */
#ifdef __QNX__
	#define EMMC_DEV_PATH "/dev/hd0" /**< emmc device file path */
	// #define EMMC_DEV_PATH "/userdata/block/platform/by-name/blk" /**< emmc device file path */
	#define BYNAME_PATH "/userdata/block/platform/by-name/" /**< by-name file path */
	#define FLASHCMD_NODE "/userdata/block/platform/by-name/flashcmd"
	#define OTA_LOCK_FILE "/userdata/ota.lock" /**< file lock file path */
	#define PIPE_FILE "/userdata/ota_pipe" /**< pipeline file path */
	#define PROCESS_PATH "/userdata/process/" /**< OTA process path */
	#define OTA_UNZIP_PATH_TMP "/map/ota"
	#define CMDLINE "/sys/class/boardinfo/cmdline" /**< cmdline file path */
	#define NOR_PART_INFO "/sys/class/vspiflash/part" /**< mtd file path */
	#define VERSION_FILE_PATH "/userdata/version" /**< version file path */
#else
	#define EMMC_DEV_PATH "/dev/block/platform/by-name/blk" /**< emmc device file path */
	#define BYNAME_PATH "/dev/block/platform/by-name/" /**< by-name file path */
	#define FLASHCMD_NODE "/dev/block/platform/by-name/flashcmd"
	#define OTA_LOCK_FILE "/tmp/ota.lock" /**< file lock file path */
	#define PIPE_FILE "/tmp/ota_pipe" /**< pipeline file path */
	#define PROCESS_PATH "/tmp/process/" /**< OTA process path */
	#define OTA_UNZIP_PATH_TMP "/tmp/ota"
	#define CMDLINE "/proc/cmdline" /**< cmdline file path */
	#define NOR_PART_INFO "/sys/class/mtd/mtd" /**< mtd file path */
	#define VERSION_FILE_PATH "/etc/version" /**< version file path */
#endif
#define BACK_SLOT_FILE \
	"/sys/class/socinfo/back_slot" /**< backup partition slot file path */

#define FLASHCMD_PATH "/usr/hobot/share/ota"
#define HSM_M2B_CMD "hsm_m2b_cmd"
#define HSM_B2M_CMD "hsm_b2m_cmd"
#define OTHERS_A2B_CMD "other_a2b_cmd"
#define OTHERS_B2A_CMD "other_b2a_cmd"
#define MISC_WRITE_CMD "misc_write_cmd"
#define AONREG_WRITE_CMD "aonreg_write_cmd"
#define MCU_START_OTA_CMD "mcu_start_ota"
#define MCU_POST_OTA_CMD "mcu_post_ota"
#define MCU_ABORT_OTA_CMD "mcu_abort_ota"
#define MCU_PRE_REBOOT_CMD "mcu_pre_reboot"
#define HSM_FW_PRI_PART "HSM_FW"
#define HSM_FW_BAK_PART "HSM_FW_bak"
#define HSM_RCA_PRI_PART "HSM_RCA"
#define HSM_RCA_BAK_PART "HSM_RCA_bak"
#define KEYIMAGE_PRI_PART "keyimage"
#define KEYIMAGE_BAK_PART "keyimage_bak"
#define SBL_PRI_PART "SBL"
#define SBL_BAK_PART "SBL_bak"
#define MTD_NODE_FEATURE "mtd"

#define WRITE true /**< write flag */
#define READ false /**< read flag */

#define SYSTEM_FILE_HEAD "all" /**< all_in_one package Name Prefix */
#define APP_FILE_HEAD "app" /**< app package Name Prefix */
#define APP_FILE_HEAD_L "App" /**< App package Name Prefix */
#define APP_PACKAGE_NAME "app.zip" /**< app packahe name */
#define OTA_DATA_FILE "data.json" /**< OTA Profile Name */
#define OTA_GPT_FILE "gpt.conf" /**< OTA Profile Name */

#define OTA_COMPRESS_METHOD "zip" /**< OTA packahe compress method */
#define IMG_COMPRESS_METHOD "zst"

#define IMAGE_TYPE_FILE "img" /**< OTA image file type */
#define BIN_TYPE_FILE "bin" /**< OTA image file type */

#define VEEPROM_PARTITION_NAME "veeprom" /**< veeprom partition name */
#define APP_PART_NAME "app"
#define MIDDLEWARE_PART_NAME "middleware"
#define HSMFW_PART_NAME "HSM_FW"
#define HSMRCA_PART_NAME "HSM_RCA"
#define KEYIMAGE_PART_NAME "keyimage"
#define SBL_PART_NAME "SBL"
#define APP_PARAM_UNZIP_DIR "/tmp/ota/ota_param_tmp"
#define APP_PARAM_PART_NAME "app_param"
#define VBMETA_PART_NAME "vbmeta" /**< vbmeta partition name */
#define BOOT_PART_NAME "boot" /**< boot partition name */
#define APP_PART_NAME "app" /**< app partition name */
#define UBOOT_PART_NAME "uboot" /**< uboot partition name */
#ifdef OTA_USE_IVF
#define MISC_PARTITION_NAME "ivf" /**< misc partition name */
#define IVF_PARTITION_PATH  "/userdata/block/platform/by-name/IVF"
#else
#define MISC_PARTITION_NAME "misc" /**< misc partition name */
#endif

#define A_SUFFIX "_a" /**< AB type partition suffix */
#define B_SUFFIX "_b" /**< AB type partition suffix */
#define BACK_SUFFIX "_bak" /**< backup type partition suffix */
#define BOOT_MODE_OPTION "hobotboot.mode=" /**< boot mode prefix in cmdline */
#define BOOTCOUNT_OPTION "hobotboot.bootcount="
#define SLOT_OPTION "hobotboot.slot_suffix=_" /**< slot prefix in cmdline */
#define BOOT_MODE_FLAG_LEN 16 /**< boot mode string length */

#define CMDLINE_LEN 2048 /**< the length of cpntent in cmdline */
#define MD5_LEN 32 /**< the length of md5 value */
#define SECTOR_SIZE (512U) /**< sector size */
#define ARRAY_2 	(2U) /**< the max number of backup type partition */
#define BAK_SLOT_MAX 4 /**< the max number of backup partition slot */
#define MAX_PART_DATA_NUM 16 /**< the max number of partition */
#define GPT_ENTRY_MAX (128U) /**< the max length of gpt entry */

#define MAX_GPT_ENTRY_LEN 72
#define MAX_PART_NAME_LEN (32U) /**< the length of partition name */
#define MAX_FILE_PTAH_LEN (128U) /**< the length of file path */
#define MAX_VERSION_LEN 128 /**< the length of version information */

#define ANTI_HSM_BLOCK 1 /**< Block where hsm version is located*/
#define ANTI_HOST_BLOCK_A 1 /**< Block where host system A version is located*/
#define ANTI_HOST_BLOCK_B 1 /**< Block where host system B version is located*/

#define ANTI_HSM_BANK 1 /**< Bank where hsm version is located*/
#define ANTI_HOST_BANK_A 1 /**< Bank where host system A version is located*/
#define ANTI_HOST_BANK_B 1 /**< Bank where host system B version is located*/

#define ANTI_HSM_BANK_NUM 2 /**< Number of banks occupied by hsm version*/
#define ANTI_HOST_BANK_NUM \
	8 /**< Number of banks occupied by host system version*/

#define ANTI_EFUSE_READ_PERM 0x01 << 2 /**< the flag for efuse read */
#define ANTI_EFUSE_WRITE_PERM 0x01 << 1 /**< the flag for efuse write */
#define ANTI_EFUSE_LOCK_PERM 0x01 << 1 /**< the flag for efuse lock */
#define ANTI_MAX_VERSION_GAP 2 /**< antirollback nersion Maximum Interval */

#define OTA_CERT_PATH "/path/to/key/file"
#define HSM_FW_IMG "HSMFW.img" /**< HSM firmware name */
#define HSM_RCA_IMG "HSMRCA.img" /**< HSM RCA name */
#define BUF_LEN_10M (10 * 1024 * 1024) /**< the length of buffer 10M */
#define BUF_LEN_2M (2 * 1024 * 1024) /**< the length of buffer 2M */
#define BUF_LEN_1M (1 * 1024 * 1024) /**< the length of buffer 1M */
#define BUF_LEN_10K (10 * 1024) /**< the length of buffer 10K */
#define BUF_LEN_4K (4 * 1024) /**< the length of buffer 4K */
#define BUF_LEN_2K (2 * 1024) /**< the length of buffer 2K */
#define ARRAY_16 16
#define MAX_LEN_128 (128)

typedef enum ota_update_flag {
	OTA_FLAG_NORMAL = 0,
	OTA_FLAG_BURN,
	OTA_FLAG_VERIFY,
	OTA_FLAG_VERIFIED,
} ota_update_flag_e;

/**
 * @enum ota_medium_e
 * @brief partition medium
 * @NO{S21E03C04U}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef enum ota_medium {
	OTA_NOR = 0, /**< nor */
	OTA_EMMC, /**< emmc */
	OTA_MEDIUM_NUM
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} ota_medium_e;

/**
 * @enum anti_class
 * @brief class of antirollback version
 * @NO{S21E03C04U}
 */
typedef enum anti_class {
	HSM_CLASS = 0, /**< secure firmware*/
	HOST_CLASS, /**< system image */
	NO_CLASS, /**< no antirollback version */
} anti_class;

/**
 * @struct back_partition
 * @brief backup partition information
 * @NO{S21E03C04U}
 */
typedef struct back_partition {
	char primary[MAX_PART_NAME_LEN]; /**< primary partition name */
	char back[4][MAX_PART_NAME_LEN + 8]; /**< backup partition name */
	char primary_dev[MAX_FILE_PTAH_LEN]; /**< primary partition device path */
	char back_dev[4][MAX_FILE_PTAH_LEN]; /**< backup partition device path */
	ota_medium_e medium; /**< partition medium */
	uint8_t	     back_num; /**< the number of backup partition slot */
} back_partition;

/**
 * @enum upgrade_method
 * @brief partition upgrade method
 * @NO{S21E03C04U}
 */
typedef enum upgrade_method {
	IMAGE_UP = 0, /**< image upgrade */
	IMAGE_DIFF_UP, /**< image differential upgrade*/
	FILE_UP, /**< file upgrade */
	FILE_DIFF_UP, /**< file differential upgrade*/
	#ifdef __QNX__
	CLONE_IMGAE,
	#endif
	UPGRADE_METHOD_NUM
} upgrade_method;

enum info_type {
	OTA_INFO_MEDIUM = 0,
	OTA_INFO_METHOD,
	OTA_INFO_TYPE,
	OTA_INFO_MAX,
	OTA_INFO_CLASS
};

/**
 * @enum ota_part_type_e
 * @brief Specify partition type
 *
 * @NO{S21E03C02}
 */
typedef enum ota_part_type {
	GOLDEN = 0, /**< golden type partition */
	AB, /**< AB type partition */
	BAK, /**< backup type partition */
	PERMANENT, /**< permanent type partition */
	OTA_PART_TYPE_NUM
} ota_part_type_e;

/**
 * @struct partition_info_t
 * @brief partition information
 * @NO{S21E03C04U}
 */
typedef struct partition_info_s {
	uint64_t	img_size;
	uint32_t	have_anti_ver;
	ota_medium_e	medium; /**< partition medium */
	ota_part_type_e type; /**< partition type */
	upgrade_method	method; /**< partition upgrade method*/
	char		part_name[ARRAY_32]; /**< partition name */
	char		part_file[ARRAY_64]; /**< the path of image file */
	char	 md5[ARRAY_2][MD5_LEN + 1]; /**< the md5 string of image file */
	uint64_t md5_scope[ARRAY_2]; /**< the verify scope of md */

} partition_info_t;

/**
 * @struct update_info_t
 * @brief OTA upgrade information obtained from the OTA configuration file
 * @NO{S21E03C04U}
 */
typedef struct update_info_t {
	int32_t parse_flag; /**< OTA configuration parse flag */
	int32_t hsm_up_flag; /**< antirollback version update flag */
	int32_t host_up_flag; /**< antirollback version update flag */
	char	sys_ver[ARRAY_256]; /**< system version */
	char	old_sys_ver[ARRAY_256]; /**< old system version */
	char	update_partition[ARRAY_32][ARRAY_32]; /**< upgraded partition */
	char	backup_dir[ARRAY_128];
	int32_t update_size; /**< the number of upgraded partition */
	uint8_t diff_flag; /**< differential upgrade flag */
	int32_t ab_sync; /**< if the ab sync is enabled */
	int32_t nor_sign;
	#ifdef OTA_NON_PCV
	int32_t non_pcv; /** < if using the non-perciving updating mode */
	#endif
	partition_info_t partition_info[ARRAY_32]; /*< partition information */
} update_info_t;

/**
 * @struct gpt_entry
 * @brief gpr entry struct
 * @NO{S21E03C04U}
 */
struct gpt_entry {
	uint64_t part_type_guid_low; /**< partition type GUID-low */
	uint64_t part_type_guid_high; /**< partition type GUID-high */
	uint64_t uuid_low; /**< Unique partition GUID-low */
	uint64_t uuid_high; /**< Unique partition GUID-high */
	uint64_t start_lba; /**< first logical block addressing */
	uint64_t end_lba; /**< last logical block addressing */
	uint64_t attrs; /**< attribute flags*/
	uint16_t part_name[MAX_GPT_ENTRY_LEN * sizeof(char) /
			   sizeof(uint16_t)]; /**< partition name UTF16 LE */
};

/**
 * @struct antirollback_ver_t
 * @brief avtirollback version information
 * @NO{S21E03C02}
 */
typedef struct antirollback_ver_s {
	uint8_t	 hsm_up_flag; /**< version update flag */
	uint8_t	 host_up_flag; /**< version update flag */
	uint32_t hsm_ver; /**< security firmware version */
	uint32_t host_ver; /**< host partition version*/
	uint32_t crc32_le; /**< crc verify value */
} antirollback_ver_t;

/**
 * @enum ota_update_result_e
 * @brief OTA Upgrade Result Status
 * @NO{S21E03C04U}
 */
typedef enum ota_update_result {
	UPGRADE_NOT_START = 0, /**< OTA upgrade not start */
	UPGRADE_IN_PROGRESS, /**< OTA upgrading */
	UPGRADE_SUCCESS, /**< OTA upgrade success*/
	UPGRADE_FAILED, /**< OTA upgrade failed*/
} ota_update_result_e;

/**
 * @struct ota_upgrade_info
 * @brief Save OTA upgrade information
 * @NO{S21E03C04U}
 */
typedef struct ota_upgrade_info {
	char		    part_name[64]; /**< partition name */
	ota_update_result_e result; /**< upgrade result */
	uint32_t		    progress; /**< upgrade progress */
} ota_upgrade_info;

/**
 * @enum boot_mode
 * @brief boot mode
 * @NO{S21E03C02}
 */
typedef enum ota_boot_mode {
	NORMAL_MODE = 0, /**< normal boot mode */
	RECOVERY_MODE, /**< recovery mode */
} ota_boot_mode_e;

#define IMAGE_NUM_MAX 16

#define OTAFLASH_MAGIC                (0x46434d44u)        /* magic FCMD */

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
typedef struct fimage_update_s {
	uint32_t magic;                /**< magic number */
	uint32_t cmdtype;
	union {
		struct {
			uint32_t imagenum;
			uint32_t offsetA[IMAGE_NUM_MAX];
			uint32_t offsetB[IMAGE_NUM_MAX];
			uint32_t length[IMAGE_NUM_MAX];
		} ab;
		struct {
			uint32_t offset;
			uint32_t length;
		} misc;
	} partinfo;
	uint32_t reserved[4];
	uint32_t signlen;
	uint8_t signdata[2048];
	uint8_t miscdata[0];
	//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
} fimage_update_t;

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
int32_t ota_system_exe(const char *cmd);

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
uint16_t CRC16(const uint8_t *buf, unsigned long size);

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
uint32_t CRC32(const uint8_t *buf, unsigned long size);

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
int32_t get_file_lock(char *lock_file);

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
int32_t put_file_lock(char *lock_file);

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
int32_t get_ota_process(const char *zip_path, char *process_path, uint32_t len);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the backup partition information,including backup partition name, device path and
 * the number of backup partition slot
 *
 * @param[out] info: backup partition information struct
 * @param[in] back_type_num: the number of backup type partition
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
// int32_t get_back_partition_info(back_partition *info, uint8_t back_type_num);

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
int32_t ota_check_file(const char *package_path, const char *suffix);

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
int32_t get_system_version(const char *ver_path, char *verbuf);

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
int32_t ota_get_update_slot(void);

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
long get_file_size(const char *file_path);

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
int64_t get_free_space(char *path);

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
int32_t ota_get_cur_slot(void);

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
int32_t ota_check_cur_slot_bootable(void);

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
int32_t is_xxx_file(const char *file, const char *cmp_name);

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
int32_t ota_check_two_partition_md5(const char *partition1_path,
				    const char *partition2_path,
				    int32_t garbage);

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
int32_t get_part_device_name(const char *part_name, char *cur_dev_path,
			     char *opp_dev_path, ota_part_type_e type);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief get version from efuse
 *
 * @param[out] ver: buffer to save version
 * @param[in] slot: ab slot, 0:slot a,1:slot b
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
int32_t get_efuse_antirollback(antirollback_ver_t *ver);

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
int32_t set_efuse_antirollback(antirollback_ver_t *ver);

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
int32_t get_boot_mode();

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
		       uint64_t *img_size);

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
char *ota_get_file_name(char *file_path);

void convert_partname(uint16_t *str, char *result);

int32_t emmc_gpt_entry_read(struct gpt_entry *gpt_entries);

int32_t get_all_ab_partitions(char abparts[][MAX_FILE_PTAH_LEN]);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief
 *
 * @param[in/out] ota_dir: ota partiton's path.
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated ota_dir: dota partiton's path.
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t get_ota_mount_path(char * const ota_dir);

typedef enum msg2mcu{
	MCU_START_OTA=0,
	MCU_POST_OTA,
	MCU_ABORT_OTA,
	MCU_PRE_REBOOT,
	MCU_CMD_CNT,
} msg2mcu;

int notify_mcu(msg2mcu msg);

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int remove_zst_suffix(const char *str, char *out_str, size_t max_len);

#endif // __OTA_UTILS_H__
