/**
 * @file hobot_ota_hl.c
 *
 * @NO{S21E03C02}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <stdint.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/types.h>
#include <dirent.h>
#include <pthread.h>
#include <sys/stat.h>
#ifdef __linux__
#include <linux/fs.h>
#endif
#include <sys/ioctl.h>
#include <errno.h>
#include <signal.h>
#include <sys/wait.h>

#include "ota_log.h"
#include "hobot_ota_hl.h"
#include "hobot_ota_ll.h"
#include "ota_utils.h"
#include "veeprom_flag.h"
#include "ota_update.h"
#include "ota_boot_control.h"
#include "hb_zip.h"

#ifdef SEC_UPDATE
#include "hb_hsm_update.h"
#endif // #ifdef SEC_UPDATE

static bool g_is_ota_init = false; /** < whether ota lib is initialized */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
static ota_upgrade_info g_upgrade_info = {
	0
}; /**< upgrade information struct var*/

static pthread_t thread_pipe;
/**
 * @NO{S21E03C02U}
 * @ASIL{B}
 * @brief Receive OTA upgrade information through the pipeline
 *
 * @data_updated g_upgrade_info: update upgrade information
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *pipe_communicate(void *args)
{
	ota_upgrade_info pipe_info = { 0 };
	int32_t		 pipe_file = open(PIPE_FILE, O_RDONLY);
	int32_t		 count = 0;

	if (pipe_file == -1) {
		OTA_LOGERR("open pipe file failed\n");
		return NULL;
	}
	OTA_LOGINFO("\n");
	while (1) {
		ssize_t bytes =
			read(pipe_file, &pipe_info, sizeof(ota_upgrade_info));
		if (bytes == 0) {
			if (count++ == 200)
				break;
			sleep(1);
		} else {
			count = 0;
			memcpy(&g_upgrade_info, &pipe_info, sizeof(pipe_info));
			memset(&pipe_info, 0, sizeof(pipe_info));
			if ((g_upgrade_info.result == UPGRADE_SUCCESS) ||
			    (g_upgrade_info.result == UPGRADE_FAILED)) {
				break;
			}
		}
	}
	close(pipe_file);
	return NULL;
}

/**
 * @NO{S21E03C02U}
 * @ASIL{B}
 * @brief OTA process exit processing function
 *
 * @param[in] signo: signal type
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void do_sig_child(int signo)
{
	int   status;
	pid_t pid;

	if ((pid = waitpid(0, &status, WNOHANG)) > 0) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
			OTA_LOGERR("ota process %d exit with %d\n", pid,
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				   WEXITSTATUS(status));
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		}
		if (WIFSIGNALED(status)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			OTA_LOGERR("ota process %d killed by the %dth signal\n",
				   pid, WTERMSIG(status));
		}

		if (0 != unlink(PIPE_FILE) || 0 != put_file_lock(OTA_LOCK_FILE)) {
			OTA_LOGERR("release pipe file or lock failed\n");
		}
	}
	pthread_cancel(thread_pipe);

	pthread_join(thread_pipe, NULL);
	if (g_upgrade_info.result == UPGRADE_NOT_START ||
	    g_upgrade_info.result == UPGRADE_IN_PROGRESS) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((WIFEXITED(status) && WEXITSTATUS(status) == 0)) {
			g_upgrade_info.result = UPGRADE_SUCCESS;
		} else {
			g_upgrade_info.result = UPGRADE_FAILED;
		}
	}
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief OTA upgrade library initialization
 *
 * @retval 0: OTA upgrade library init successfully
 * @retval -OTAERR_REPEAT: repeat init
 *
 * @data_read None
 * @data_updated g_upgrade_info.result: Set OTA upgrade result to Not Started
 * @data_updated g_is_ota_init: Set true
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t otaInitLib(void)
{
	if (g_is_ota_init == true) {
		return -(int32_t)OTAERR_REPEAT;
	} else {
		g_is_ota_init = true;
	}
	g_upgrade_info.result = UPGRADE_NOT_START;
	(void)snprintf(g_upgrade_info.part_name, sizeof(g_upgrade_info.part_name), "idle_state");

	return 0;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief OTA upgrade library Deinitialization
 *
 * @retval 0: OTA upgrade library deinit successfully
 * @retval -OTAERR_NOTINIT: The library has not been initialized
 *
 * @data_read None
 * @data_updated g_upgrade_info.result: Set OTA upgrade result to Not Started
 * @data_updated g_is_ota_init: Set false
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t otaDeinitLib(void)
{
	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	} else {
		g_is_ota_init = false;
		g_upgrade_info.result = UPGRADE_NOT_START;
	}

	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief get ota upgrade library version
 *
 * @param[out] version: version string pointer
 * @param[in] len: length of version
 *
 * @retval 0: success
 * @retval -OTAERR_NULLPOINTER: null pointer
 * @retval -OTAERR_SHORTBUF: buffer too short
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
int32_t otaGetLibVersion(char *version, int32_t len)
{
	int32_t ret = 0;
#ifdef OTA_LIB_VERSION
	if (version == NULL) {
		ret = -(int32_t)OTAERR_NULLPOINTER;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	if (len < (int32_t)sizeof(OTA_LIB_VERSION)) {
		ret = -(int32_t)OTAERR_SHORTBUF;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto exit;
	}
	memset(version, 0, (size_t)len);
	(void)snprintf(version, (size_t)len, "%s", OTA_LIB_VERSION);
	ret = (int32_t)OTA_SUCCESS;
#else
	ret = -OTAERR_PLAT_UNSUPPORT;
#endif // OTA_LIB_VERSION
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
exit:
	return ret;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief get system version
 *
 * @param[out] version: version string pointer
 * @param[in] len: length of version
 *
 * @retval 0: success
 * @retval -OTAERR_NULLPOINTER: null pointer
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_SHORTBUF: buffer too short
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
int32_t otaGetSysVersion(char *version, int32_t len)
{
	int32_t ret = 0;
	char	sys_ver[ARRAY_128] = { 0 };

	if (version == NULL) {
		return -(int32_t)OTAERR_NULLPOINTER;
	}

	ret = get_system_version(VERSION_FILE_PATH, sys_ver);
	if (ret < 0) {
		OTA_LOGERR("get system version failed!\n");
		return -(int32_t)OTAERR_IO;
	}
	if (len < (int32_t)strlen(sys_ver) + 1) {
		return -(int32_t)OTAERR_SHORTBUF;
	}

	memset(version, 0, (size_t)len);
	(void)snprintf(version, (size_t)len, "%s", sys_ver);
	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief get ota upgrade result
 *
 * @retval OTA_UPGRADE_NOT_START: upgrade success
 * @retval OTA_UPGRADE_IN_PROGRESS: upgrade in progress
 * @retval OTA_UPGRADE_SUCCESS: upgrade not start
 * @retval OTA_UPGRADE_FAILED: upgrade failed
 * @retval -OTAERR_NOTINIT: not initialized
 *
 * @data_read g_upgrade_info.result: upgrade result
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t otaGetResult(void)
{
	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}

	return (int32_t)g_upgrade_info.result;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief get ota upgrade progress
 *
 * @retval "0-100": upgrade progress percentage
 * @retval -OTAERR_NOTINIT: not initialized
 *
 * @data_read g_upgrade_info.progress: current upgrade progress
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t otaGetProgress(void)
{
	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}

	return (int32_t)g_upgrade_info.progress;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief get partition name in ota upgrade process
 *
 * @param[out] image_name: partition name string pointer
 * @param[in] len: the length of partition name
 *
 * @retval 0: get partition name success
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_NULLPOINTER: null pointer
 * @retval -OTAERR_SHORTBUF: buffer too short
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
int32_t otaGetUpdatingImageName(char *image_name, int32_t len)
{
	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}

	if (image_name == NULL) {
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	if (len < (int32_t)strlen(g_upgrade_info.part_name) + 1) {
		return -(int32_t)OTAERR_SHORTBUF;
	}
	memset(image_name, 0, (size_t)len);
	(void)snprintf(image_name, (size_t)len, "%s", g_upgrade_info.part_name);
	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief get the partition currently in AB
 *
 * @param[out] partition: buffer to store result
 *                        0: A slot, 1: B slot
 *
 * @retval 0: success
 * @retval -OTAERR_NULLPOINTER: null pointer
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
int32_t otaGetPartition(uint8_t *partition)
{
	int32_t ret = -1;

	if (partition == NULL) {
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	ret = ota_get_cur_slot();
	if (ret == 0) {
		OTA_LOGINFO("current slot is:A\n");
		*partition = (uint8_t)ret;
	} else if (ret == 1) {
		OTA_LOGINFO("current slot is:B\n");
		*partition = (uint8_t)ret;
	} else {
		OTA_LOGERR("get current slot error.\n");
		ret = -(int32_t)OTAERR_IO;
		return ret;
	}

	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Set AB slot of next boot
 *
 * @param[in] partition: next boot slot
 *                       0: A partition, 1: B partition
 *
 * @retval 0: success
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_RANGE: the value of partition is out of range
 * @retval -OTAERR_STAGE: This operation is not supported in current stage(failed or in_progress)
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
int32_t otaSetPartition(uint8_t partition)
{
	int32_t	 ret = 0;
	int32_t	 result = (int32_t)g_upgrade_info.result;
	uint32_t veeprom_slot;
	int32_t misc_slot;

	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}
	if (partition != (uint8_t)0 && partition != (uint8_t)1) {
		OTA_LOGERR("set partition para:%d error!\n", partition);
		return -(int32_t)OTAERR_RANGE;
	}
	ret = ota_get_next_slot(&veeprom_slot);
	if (ret < 0) {
		return -(int32_t)OTAERR_IO;
	}

	misc_slot = ota_get_next_expected_slot();
	if (misc_slot < 0) {
		OTA_LOGERR("get current slot failed\n");
		return -(int32_t)OTAERR_IO;
	}

	if ((result != (int32_t)UPGRADE_SUCCESS) && (result != (int32_t)UPGRADE_NOT_START)) {
		return -(int32_t)OTAERR_STAGE;
	}
	if (misc_slot != (int32_t)partition) {
		ret = ota_set_next_expected_slot((int32_t)partition);
		if (ret < 0) {
			OTA_LOGERR("set next boot slot failed\n");
			return -(int32_t)OTAERR_IO;
		}
	}
	if (veeprom_slot != partition) {
		ret = ota_set_next_slot(partition);
		if (ret < 0) {
			OTA_LOGERR("set ota expected slot failed\n");
			return -(int32_t)OTAERR_IO;
		}
	}
	return 0;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief start ota upgrade process
 *
 * @param[in] zip_path: Path of ota packages which is divided by semicolons
 * @param[in] owner: who launched this upgrade
 *
 * @retval 0: start ota upgrade success
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_NULLPOINTER: null pointer
 * @retval -OTAERR_REPEAT: repeat start
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_THREAD_CREATE: thread or process create failed
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t otaRequestStart(const char *zip_path, ota_update_owner_e owner)
{
	pid_t	  pid;
	int32_t   ret = (int32_t)OTA_SUCCESS;

	if (g_is_ota_init != true) {
		OTA_LOGERR("OTA library not init\n");
		return -(int32_t)OTAERR_NOTINIT;
	}

	if (zip_path == NULL) {
		OTA_LOGERR("zip_path is null\n");
		return -(int32_t)OTAERR_NULLPOINTER;
	}

	if (owner >= OTA_N_OWNER) {
		OTA_LOGERR("unknown owner\n");
		return -(int32_t)OTAERR_RANGE;
	}

	if (get_file_lock(OTA_LOCK_FILE) != 0) {
		return -(int32_t)OTAERR_REPEAT;
	}

	if (ota_set_owner(owner) != 0) {
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}

	if (access(PIPE_FILE, F_OK) != -1) {
		(void)remove(PIPE_FILE);
	}
	if (mkfifo(PIPE_FILE, 0644) == -1) {
		OTA_LOGERR("pipe file create failed\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}

	memset(&g_upgrade_info, 0, sizeof(g_upgrade_info));

	char  process_path[ARRAY_128] = { 0 };
	char *cmd[] = { PROCESS_NAME, "-z", NULL, "-p", PIPE_FILE, NULL, NULL };
	char *env[] = { NULL, NULL, NULL };
	char  env_ld[512] = { 0 };
	char  env_path[512] = { 0 };

	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_02
	cmd[2] = (char *)zip_path;
	if ((zip_path == NULL) || (strlen(zip_path) == 0U)) {
		OTA_LOGERR("OTA package %s is invalid\n", zip_path);
		return -1;
	}
	if (makedir(PROCESS_PATH) != 0) {
		OTA_LOGERR("make ota process path: %s failed\n", PROCESS_PATH);
		return -1;
	}

	/* Get ota_process from the first zip package */
	ret = get_ota_process(zip_path, process_path, ARRAY_128);
	#ifdef OTA_ZST_TAR
	if (ret)
	//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto ret_pipe;
	#endif
	OTA_LOGINFO("ota_process extracted\n");

	/* /ota/process/process -z "zip_path" -p /tmp/ota_pipe */
	/*temp code*/
	// coverity[cert_env33_c_violation:SUPPRESS]
	// coverity[cert_err33_c_violation:SUPPRESS]
	const char *ld_env = getenv("LD_LIBRARY_PATH");
	//OTA_LOGINFO("LD:%s\n", ld_env);
	(void)snprintf(env_ld, sizeof(env_ld), "LD_LIBRARY_PATH=%s", ld_env);
	// coverity[cert_env33_c_violation:SUPPRESS]
	// coverity[cert_err33_c_violation:SUPPRESS]
	const char *path_env = getenv("PATH");
	if (path_env != NULL) {
		(void)snprintf(env_path, sizeof(env_path), "PATH=%s", path_env);
	    } else {
		(void)snprintf(env_path, sizeof(env_path), "PATH=");
	    }
	env[0] = env_ld;
	env[1] = env_path;
	#ifdef __QNX__
	env[2] = "QH_LOG_CONFIG_CTX=all:slog2=info";
	#endif

	//printf("path:%s, cmd:%s, env:%s\n", process_path, cmd[1], env[0]);
	#ifdef OTA_ZST_TAR
	ret = chmod(process_path, 0755);
	if (ret != 0) {
		perror("chmod ota_process failed");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto ret_pipe;
	}
	#endif

	if (pthread_create(&thread_pipe, NULL, pipe_communicate, NULL) != 0) {
		OTA_LOGERR("creat upgrade thread fail\n");
		ret = -(int32_t)OTAERR_THREAD_CREATE;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_pipe;
	}

	pid = fork();

	if (pid == 0) {
		usleep(100 * 1000);
		ret = execve(process_path, cmd, env);
		//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
		exit(-1);
	} else if (pid > 0) {
		struct sigaction act;
		memset(&act, 0, sizeof(act));
		act.sa_handler = do_sig_child;
		act.sa_flags = SA_NOCLDSTOP;
		sigaction(SIGCHLD, &act, NULL);
	} else {
		OTA_LOGERR("fork child process failed\n");
		return -(int32_t)OTAERR_THREAD_CREATE;
	}
	return (int32_t)OTA_SUCCESS;
ret_pipe:
	if (unlink(PIPE_FILE) != 0) {
		OTA_LOGERR("release pipe file failed\n");
	}
ret_lock:
	if (put_file_lock(OTA_LOCK_FILE) != 0) {
		OTA_LOGERR("release flock failed\n");
	}
	return ret;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Get owner of this upgrade
 *
 * @param[out] owner: Result of the owner
 *
 * @retval 0: success
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_NULLPOINTER: null pointer
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t otaGetOwnerFlag(ota_update_owner_e *owner)
{
	int32_t ret = 0;
	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}

	if (owner == NULL) {
		OTA_LOGERR("owner is null\n");
		return -(int32_t)OTAERR_NULLPOINTER;
	}
	ret = ota_get_owner(owner);
	if (ret < 0) {
		return -(int32_t)OTAERR_IO;
	}

	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Check result of the upgrade
 *
 * @retval 0: success
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_STAGE: OTA has not been launched
 * @retval -OTAERR_IMAGE_WRITE: image write failed
 * @retval -OTAERR_BOOT_FAILED: new version boot failed
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_03
int32_t otaCheckUpdate(void)
{
	int32_t		  ret = 0;
	ota_update_flag_e update_status = 0;
	ota_boot_mode_e	  boot_mode = 0;
	uint32_t	  veeprom_slot = 0;
	#ifndef OTA_SKIP_MAIN_BACK
	uint8_t		  bakslot;
	#endif

	if ((ret = ota_get_next_slot(&veeprom_slot))) {
		return -(int32_t)OTAERR_IO;
	}

	#ifndef OTA_SKIP_MAIN_BACK
	if (ota_back_slot_stat(&bakslot) < 0) {
		OTA_LOGERR("Get bak slot failed\n");
		return -(int32_t)OTAERR_IO;
	}
	#endif

	if (ota_get_up_status(&update_status) != 0 ||
	    update_status < OTA_FLAG_NORMAL || update_status > OTA_FLAG_VERIFIED) {
		OTA_LOGERR("get ota update status failed\n");
		return -(int32_t)OTAERR_IO;
	}
	OTA_LOGINFO("update_status %d\n", update_status);

	if (update_status == OTA_FLAG_VERIFIED) {
		OTA_LOGERR("This upgrade task has been verified before\n");
		return 0;
	}

	if (update_status == OTA_FLAG_NORMAL) {
		ota_set_veeprom_flag_default();
		return -(int32_t)OTAERR_STAGE;
	}

	if (update_status == OTA_FLAG_BURN) {
		OTA_LOGERR("OTA image burn failed\n");
		return -(int32_t)OTAERR_IMAGE_WRITE;
	}

	/* update_status is VERIFY */
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	boot_mode = (ota_boot_mode_e)get_boot_mode();
	if (boot_mode == RECOVERY_MODE) {
		OTA_LOGERR("OTA update failed, in recovery\n");
		return -(int32_t)OTAERR_BOOT_FAILED;
	}

	#ifndef OTA_SKIP_MAIN_BACK
	if (bakslot != (uint8_t)0) {
		OTA_LOGERR("OTA bak slot boot failed\n");
		return -(int32_t)OTAERR_BOOT_FAILED;
	}
	#endif

	if (ota_get_cur_slot() != (int32_t)veeprom_slot) {
		OTA_LOGERR("OTA ab slot verify failed\n");
		OTA_LOGERR("cur slot from cmdline %d, veeprom slot %d\n", ota_get_cur_slot(), veeprom_slot)
		return -(int32_t)OTAERR_BOOT_FAILED;
	}

	OTA_LOGINFO("OTA update status check success\n");
	return 0;
}

#ifdef __QNX__
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_05
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t otaCloneBackPart(const char *direction)
{
	return ota_sync_back_part(direction);
}
#endif

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Synchronize the current partition to the opposite partition
 *        and clear veeprom flags
 *
 * @retval 0: success
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_NOTINIT: not initialized
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t otaPartitionSync(void)
{
	int32_t		ret = 0;
	uint8_t		flash_ab_update = 0;
	update_part_t	update_part = { 0 };
	#ifndef OTA_SKIP_MAIN_BACK
	ota_update_flag_e m2b_status;
	#endif

	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}

	if (get_file_lock(OTA_LOCK_FILE) != 0) {
		return -(int32_t)OTAERR_REPEAT;
	}

	ret = ota_get_part_array(&update_part);
	if (ret < 0) {
		OTA_LOGERR("Failed to get updated partition\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}
	OTA_LOGINFO("sync part num %d\n", update_part.num);
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	for (uint32_t i = 0U; i < update_part.num; i++) {
		if ((update_part.type[i] == AB) &&
		    (update_part.medium[i] == OTA_NOR)) {
			flash_ab_update = 1;
		}
	}

	#ifndef OTA_SKIP_MAIN_BACK
	if (0 == ota_get_backup_up_status(&m2b_status)) {
		OTA_LOGINFO("m2b_status %d\n", m2b_status);
	}

	OTA_LOGINFO("Start to sync bak partitions from main to back\n");
	if (ota_set_backup_up_status(OTA_FLAG_BURN)){
		OTA_LOGERR("set backup status OTA_FLAG_BURN failed\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}
	if (0 == ota_get_backup_up_status(&m2b_status)) {
		OTA_LOGINFO("m2b_status %d\n", m2b_status);
	}
	ret = ota_sync_back_part(HSM_M2B_CMD);
	if (ret < 0) {
		OTA_LOGERR("sync from main to bak failed\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}
	if (0 == ota_get_backup_up_status(&m2b_status)) {
		OTA_LOGINFO("m2b_status %d\n", m2b_status);
	}
	if(ota_set_backup_up_status(OTA_FLAG_NORMAL)){
		OTA_LOGERR("set backup status  OTA_FLAG_NORMAL failed\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}
	if (0 == ota_get_backup_up_status(&m2b_status)) {
		OTA_LOGINFO("m2b_status %d\n", m2b_status);
	}
	#endif /* OTA_SKIP_MAIN_BACK */
	if (flash_ab_update == (uint8_t)1) {
		ret = ota_flash_ab_sync(&update_part);
		if (ret < 0) {
			OTA_LOGERR("flash AB part sync failed\n");
			ret = -(int32_t)OTAERR_IO;
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
			goto ret_lock;
		}
	}
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	ret = ota_mmc_ab_sync(&update_part);
	if (ret < 0) {
		OTA_LOGERR("mmc AB part sync failed\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}

	ret = ota_update_version();
	if (ret < 0) {
		OTA_LOGERR("antirollback version update failed\n");
		ret = -(int32_t)OTAERR_IO;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto ret_lock;
	}

ret_lock:
	if (put_file_lock(OTA_LOCK_FILE) != 0) {
		OTA_LOGERR("release flock failed\n");
	}
	return ret;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief mark system boot success to misc partition
 *
 * @retval 0: success
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_IO: IO error
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t otaMarkOTASuccessful(void)
{
	int32_t slot = 0;
	ota_update_flag_e update_status;

	if (g_is_ota_init == false) {
		return -(int32_t)OTAERR_NOTINIT;
	}

	if (ota_write_flashcmd(AONREG_WRITE_CMD, NULL, 0, 0) < 0) {
		OTA_LOGERR("Write AONREG clear command failed\n");
		return -(int32_t)OTAERR_IO;
	}

	slot = ota_get_cur_slot();

	if (slot < 0 || slot > 2) {
		return -(int32_t)OTAERR_IO;
	}
	if (ota_mark_slot_boot_successful(slot) != 0) {
		OTA_LOGERR("mark system boot success failed\n");
		return -(int32_t)OTAERR_IO;
	}

	if (ota_get_up_status(&update_status)) {
		OTA_LOGERR("Get update status failed\n");
		return -(int32_t)OTAERR_IO;
	}

	if (OTA_FLAG_VERIFY == update_status) {
		if (ota_set_up_status(OTA_FLAG_VERIFIED) != 0) {
			OTA_LOGERR("Set up status to verified failed\n");
			return -(int32_t)OTAERR_IO;
		}
	}

	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Initialize the secure img and generate a random number from hsm
 *
 * @retval 0: success
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_NULLPOINTER: null pointer
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t otaInitSecImg(const char *zip_path, ota_sec_info_t *sec_info)
{
	return -(int32_t)OTAERR_PLAT_UNSUPPORT;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Authenticate the hsm upgrade
 *
 * @retval 0: success
 * @retval -OTAERR_NOTINIT: not initialized
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_NULLPOINTER: null pointer
 *
 * @data_read g_is_ota_init: check whether OTA lib is initialized
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t otaVerifySecImg(ota_sec_info_t *sec_info)
{
	return -(int32_t)OTAERR_PLAT_UNSUPPORT;
}

/**
 * @NO{S21E03C02I}
 * @ASIL{B}
 * @brief Abort current upgrading and clear flags in veeprom
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void otaClearFlags(void) {
	ota_update_flag_e update_status = 0;
	#ifndef OTA_SKIP_MAIN_BACK
	ota_update_flag_e m2b_status = 0;
	#endif

	if (ota_get_up_status(&update_status) != 0 ||
	    (int32_t)update_status < 0 ||  (int32_t)update_status >  (int32_t)OTA_FLAG_VERIFIED) {
		OTA_LOGERR("get ota update status failed\n");
	}
	#ifndef OTA_SKIP_MAIN_BACK
	if (ota_get_backup_up_status(&m2b_status) != 0 ) {
		OTA_LOGERR("get ota m2b_status failed, using OTA_FLAG_NORMAL\n");
		m2b_status = OTA_FLAG_NORMAL;
	}
	else {
		OTA_LOGINFO("m2b_status %d\n", m2b_status);
	}
	#endif
	if (get_file_lock(OTA_LOCK_FILE) != 0) {
		OTA_LOGERR("OTA_LOCK_FILE flock failed\n");
		return;
	}
	/* This upgrade task is failed */
	if (update_status != OTA_FLAG_VERIFIED) {
	#ifndef OTA_SKIP_MAIN_BACK
		if (m2b_status == OTA_FLAG_NORMAL) {
			OTA_LOGINFO("Start to sync bak partitions from back to main\n")
			if (ota_sync_back_part(HSM_B2M_CMD) < 0) {
				OTA_LOGERR("BAK part sync failed\n");
			}
		}
		else {
			OTA_LOGWARN("main to bak sync in progress, will not do back to main\n");
		}
	#endif
	}
	ota_set_veeprom_flag_default();
	if (put_file_lock(OTA_LOCK_FILE) != 0) {
		OTA_LOGERR("release flock failed\n");
	}
}

/**
 * @NO{S21E03C03U}
 * @ASIL{B}
 * @brief tell mcu msg and get response.
 *
 * @param[in] msg: enum hl_ota_msg to tell mcu
 *
 * @retval =0: success
 * @retval <0: failure
 * @retval -1: no such cmd
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
int otaNotifyMCU(hl_ota_msg msg){
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	return notify_mcu((msg2mcu)msg);
}

#ifdef __QNX__
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set System version when ota success.
 * Support custom with patch, don't merge to base version
 *
 * @retval =0: success
 * @retval -OTAERR_IO: IO error
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7.01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int otaSetSysVersion(){
	int32_t		ret = 0;
	int32_t		current_slot = 0;
	char		current_sys_ver[ARRAY_128] = {0};

	current_slot = ota_get_cur_slot();
	if (current_slot < 0) {
		OTA_LOGERR("OTA get current slot failed\n");
		return -(int32_t)OTAERR_IO;
	}
	ret = get_system_version(VERSION_FILE_PATH, current_sys_ver);
	if (ret < 0) {
		OTA_LOGERR("OTA get current system version failed!\n");
		return -(int32_t)OTAERR_IO;
	}

	if (ota_set_current_slot((uint32_t)current_slot) != 0) {
		OTA_LOGERR("Set current slot to %d failed\n", current_slot);
		return -(int32_t)OTAERR_IO;
	}

	if (ota_set_current_sys_version(current_sys_ver) != 0) {
		OTA_LOGERR("Set current system version to %s failed\n", current_sys_ver);
		return -(int32_t)OTAERR_IO;
	}

	return (int32_t)OTA_SUCCESS;
}

/**
 * @NO{S21E03C05U}
 * @ASIL{B}
 * @brief Check System version with last OTA result, to confirm if system slot is changed.
 * Support custom with patch, don't merge to base version
 *
 * @retval =0: success
 * @retval -OTAERR_IO: IO error
 * @retval -OTAERR_BOOT_FAILED: Boot without expect slot
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int otaCheckSysVersion(){
	int32_t		ret = 0;
	int32_t		current_slot = 0;
	uint32_t	veeprom_slot = 0;
	char		current_sys_ver[ARRAY_128] = {0};
	char		veeprom_sys_ver[ARRAY_128] = {0};

	current_slot = ota_get_cur_slot();
	if (current_slot < 0) {
		OTA_LOGERR("OTA get current slot failed\n");
		return -(int32_t)OTAERR_IO;
	}
	ret = ota_get_current_slot(&veeprom_slot);
	if (ret < 0) {
		OTA_LOGERR("OTA get veeprom slot failed\n");
		return -(int32_t)OTAERR_IO;
	}
	ret = get_system_version(VERSION_FILE_PATH, current_sys_ver);
	if (ret < 0) {
		OTA_LOGERR("OTA get current system version failed!\n");
		return -(int32_t)OTAERR_IO;
	}
	ret = ota_get_current_sys_version(veeprom_sys_ver);
	if (ret < 0) {
		OTA_LOGERR("OTA get veeprom system version failed!\n");
		return -(int32_t)OTAERR_IO;
	}

	if (current_slot != (int32_t)veeprom_slot) {
		OTA_LOGERR("OTA compare current slot with veeprom failed, "
				   "current slot: %d expect slot: %d\n",
				   current_slot, veeprom_slot);
		return -(int32_t)OTAERR_BOOT_FAILED;
	}
	ret = strcmp(current_sys_ver, veeprom_sys_ver);
	if (ret != 0) {
		OTA_LOGERR("OTA compare current version with veeprom failed, "
			"current version: %s expect version:%s!\n",
			current_sys_ver, veeprom_sys_ver);
		return -(int32_t)OTAERR_BOOT_FAILED;
	}

	return (int32_t)OTA_SUCCESS;
}
#endif
