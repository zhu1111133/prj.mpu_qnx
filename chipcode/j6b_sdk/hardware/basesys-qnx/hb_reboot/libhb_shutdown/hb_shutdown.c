/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
/**
 * @file: hb_shutdown.c
 * @
 * @NO{S15E06C01}
 * @ASIL{B}
 */

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <errno.h>
#include <stdlib.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <sys/shutdown.h>
#include <sys/procfs.h>
#include <dirent.h>
#include <sys/mount.h>

#include <osal.h>
#include <hb_reboot_mode.h>
#include <hb_shutdown.h>
#include "psci.h"
#include "./hb_shutdown_int.h"

 /**
 * @def SHUTDOWN_PRE_SCRIPT
 * @brief pre shutdown script path
 * @NO{S15E06C01}
 */
#define SHUTDOWN_PRE_SCRIPT "/etc/init.d/pre_shutdown.sh"
 /**
 * @def SHUTDOWN_POST_SCRIPT
 * @brief post shutdown script path
 * @NO{S15E06C01}
 */
#define SHUTDOWN_POST_SCRIPT "/etc/init.d/post_shutdown.sh"
 /**
 * @def SECURE_SHUTDOWN_PRE_SCRIPT
 * @brief secure pre shutdown script path
 * @NO{S15E06C01}
 */
/* #define SECURE_SHUTDOWN_PRE_SCRIPT "/etc/init.d/secure_pre_shutdown.sh" */

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define REBOOT_ACTION_SCRIPT "/userdata/reboot-action.sh"
#endif

int32_t hb_reboot_mode_probe(struct platform_device *pdev);
int32_t hb_reboot_reason_probe(struct platform_device *pdev);

struct pid_info_st {
	pid_t pid;
	char name[PROC_NAME_MAX];
	bool not_kill;
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct ham_service_name ham_service_name_list[HAM_PID_MAX];

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const char *white_list[] = {
	"sshd",
	"ksh",
	"bin/sh",
	"login",
	"hbinitrc",
	"devc-pty",
	"io-sock",
	"pipe",
	"devb-ufs",
	"devc-ser8250-dw",
	"hb_st_server",
	"tee-supplicant-emu-rpmb",
	"tee-supplicant"
};

void board_shutdown(int type);

static void bubble_sort_reverse(struct pid_info_st *pid_list, int n) {
	int i, j, temp;

	for (i = 0; i < n-1; i++) {
		for (j = 0; j < n-i-1; j++) {
			if (pid_list[j].pid < pid_list[j+1].pid) {
				temp = pid_list[j].pid;
				pid_list[j].pid = pid_list[j+1].pid;
				pid_list[j+1].pid = temp;
			}
		}
	}
}

static int get_proc_name(int pid, char *proc_name)
{
	char path[256];
	char buf[PROC_NAME_MAX];
	size_t len = 0;
	FILE *f = NULL;
	//coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
	snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);

	f = fopen(path, "r");
	if (f == NULL) {
		return -EINVAL;
	}

	len = fread(buf, 1, sizeof(buf) - 1U, f);
	//coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
	fclose(f);

	if (len == 0U || buf[0] == '\0') {
		return -EINVAL;
	}

	buf[len] = '\0';
	//coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
	snprintf(proc_name, PROC_NAME_MAX, "%s", buf);

	return 0;
}

static uint64_t hb_get_proc_num(void)
{
	DIR *dir = NULL;
	struct dirent *entry = NULL;
	uint64_t entries = 0;

	dir = opendir("/proc");

	/* Find number of entries. */
	while ((entry = readdir(dir)) != NULL) {
		entries++;
	}

	closedir(dir);

	return entries;
}

static int hb_get_proc_list(struct pid_info_st *pid_info_list, uint64_t max)
{
	DIR *dir = NULL;
	struct dirent *entry = NULL;
	uint64_t entries = 0;
	pid_t pid = 0;
	int fd = 0;
	int i = 0;

	dir = opendir("/proc");

	while ((entry = readdir(dir)) != NULL) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if (isdigit(entry->d_name[0]) == 0) {
			continue;
		}

		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
		pid = atoi(entry->d_name);
		if (pid == 0)
			continue;

		pid_info_list[entries].pid = pid;

		close(fd);

		entries++;

		if (entries >= max) {
			osal_pr_err("process too many!num:%ld, max:%ld\n", entries, max);
			break;
		}
	}

	closedir(dir);

	/* reverse sort */
	bubble_sort_reverse(pid_info_list, (int)entries);

	for (i = 0; i < (int)max; i++) {
		pid = pid_info_list[i].pid;
		if (pid == 0)  {
			continue;
		}

		if (get_proc_name(pid, pid_info_list[i].name) != 0) {
			// osal_pr_err("get pid %d name error\n", pid);
			continue;
		}
	}

	return 0;
}

static void hb_proc_kill_list(struct pid_info_st *pid_info_list, int entry_max)
{
	int i = 0;
	pid_t pid = 0;

	for (i = 0; i < entry_max; i++) {
		pid = pid_info_list[i].pid;
		if (pid == 0 || pid_info_list[i].not_kill) {
			continue;
		}

		kill(pid, SIGTERM);
	}

	osal_msleep(500);

	for (i = 0; i < entry_max; i++) {
		pid = pid_info_list[i].pid;
		if (pid == 0 || pid_info_list[i].not_kill) {
			continue;
		}

		kill(pid, SIGKILL);
	}

	osal_msleep(500);
}

static int hb_get_app_list(struct pid_info_st *pid_info_list, uint64_t entry_max)
{
	int i = 0, j = 0;
	pid_t pid = 0;
	pid_t my_pid = getpid();
	// pid_t ham_pid_list[HAM_PID_MAX];

	hb_get_proc_list(pid_info_list, entry_max);

	// memset(ham_pid_list, 0, HAM_PID_MAX * sizeof(pid_t));
	// ham_get_proc_list(ham_pid_list, HAM_PID_MAX);

	for (i = 0; i < (int)entry_max; i++) {
		pid = pid_info_list[i].pid;
		if (pid < 10 || pid == my_pid) {
			pid_info_list[i].not_kill = true;
			continue;
		}

		if (pid_info_list[i].name[0] == '\0')
			continue;

		for (j = 0; j < (int)(sizeof(white_list)/sizeof(white_list[0])); j++) {
			if (strstr(pid_info_list[i].name, white_list[j]) != NULL) {
				pid_info_list[i].not_kill = true;
				break;
			}
		}

		if (pid_info_list[i].not_kill)
			continue;

		for (j = 0; j < (int)HAM_PID_MAX; j++) {
			if (ham_service_name_list[j].name[0] == '\0')
				continue;

			if (strstr(pid_info_list[i].name, ham_service_name_list[j].name) != NULL) {
				pid_info_list[i].not_kill = true;
				break;
			}
		}
	}

	return 0;
}

static int hb_stop_app_all(void)
{
	uint64_t entry_max = 0;
	struct pid_info_st *pid_info_list = NULL;

	entry_max = hb_get_proc_num();

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pid_info_list = malloc(sizeof(struct pid_info_st) * entry_max);
	if (pid_info_list == NULL) {
		return -ENOMEM;
	}

	//coverity[misra_c_2012_rule_21_18_violation:SUPPRESS], ## violation reason SYSSW_V_21.18_01
	memset(pid_info_list, 0, (sizeof(struct pid_info_st) * entry_max));

	hb_get_app_list(pid_info_list, entry_max);

	hb_proc_kill_list(pid_info_list, (int)entry_max);

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(pid_info_list);

	return 0;
}

static void hb_print_app_list(void)
{
	uint64_t entry_max = 0;
	struct pid_info_st *pid_info_list = NULL;
	uint64_t i = 0;
	pid_t pid = 0;

	entry_max = hb_get_proc_num();

	//coverity[misra_c_2012_directive_4_12_violation], ## violation reason SYSSW_V_4.12_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	pid_info_list = malloc(sizeof(struct pid_info_st) * entry_max);
	if (pid_info_list == NULL) {
		return;
	}

	//coverity[misra_c_2012_rule_21_18_violation:SUPPRESS], ## violation reason SYSSW_V_21.18_01
	memset(pid_info_list, 0, (sizeof(struct pid_info_st) * entry_max));

	hb_get_app_list(pid_info_list, entry_max);

	osal_pr_info("Still alive app:\n");
	for (i = 0; i < entry_max; i++) {
		pid = pid_info_list[i].pid;
		if (pid == 0 || pid_info_list[i].not_kill) {
			continue;
		}

		if (pid_info_list[i].name[0] == '\0') {
			continue;
		}

		osal_pr_info("pid:%15d, %s\n", pid_info_list[i].pid, pid_info_list[i].name);
	}

	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free(pid_info_list);
}
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static int32_t hb_main_shutdown_check(uint32_t shut_mode)
{
	int32_t ret;
	uint32_t mode = 0U;

	ret = shutdown_mode_get(&mode);
	if (ret != 0) {
		osal_pr_err("shutdown_mode_get failed with %d\n", ret);
	}
	osal_pr_info("shutdown_mode_get: %d %d\n", shut_mode, mode);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (SHUTDOWN_MODE_OS_OFF != shut_mode &&
		SHUTDOWN_MODE_OS_OFF != mode) {
		return 0;
	}

	return 1;
}

static int32_t hb_notify_system(void)
{
	int32_t ret;

	osal_pr_info("main reboot/shutdown process...\n");

	ret = hb_shutdown_notify_system();
	if (ret != 0) {
		osal_pr_err("hb_shutdown_notify_system failed with %d\n", ret);
	} else {
		osal_pr_info("hb_shutdown_notify_system success\n");
	}

	return ret;
}
#endif

static void hb_stop_process_all(uint32_t shut_mode)
{
	int32_t ret = 0;

	osal_pr_info("Stop app process...\n");

	ret = ham_get_service_list(ham_service_name_list, HAM_PID_MAX);
	if (ret != 0) {
		return;
	}

	hb_stop_app_all();

	/* again for */
	hb_stop_app_all();

	hb_print_app_list();

	// osal_pr_info("Stop ham process...\n");
	// ham_stop_all_proc();
	// osal_pr_info("done\n");
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void hb_umount_all(void)
{
	int flags = (int)((uint32_t)_MOUNT_REMOUNT | (uint32_t)_MOUNT_READONLY);

	osal_pr_info("sync...\n");
	sync();

	osal_pr_info("umount filesystems...");

	mount(NULL, "/app_param", 	flags, "qnx6", NULL, 0);
	mount(NULL, "/app", 	  	flags, "qnx6", NULL, 0);
	mount(NULL, "/middleware",	flags, "qnx6", NULL, 0);
	mount(NULL, "/backhaul",  	flags, "qnx6", NULL, 0);
	mount(NULL, "/userdata",  	flags, "qnx6", NULL, 0);
	mount(NULL, "/ota", 	  	flags, "qnx6", NULL, 0);
	mount(NULL, "/map", 	  	flags, "qnx6", NULL, 0);
	mount(NULL, "/log", 	  	flags, "qnx6", NULL, 0);
	mount(NULL, "/usr/hobot/",	flags, "qnx6", NULL, 0);

	osal_pr_info("done.\n");
}

static int32_t board_shutdown_thread(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_03
	int type = *(int*)data;

	/* sleep 25s and shutdown */
	osal_msleep(25000);

	osal_pr_warn("Shutdown by backup thread...\n");
	board_shutdown(type);

	return 0;
}

static void shutdown_thread_init(int type)
{
	osal_thread_attr_t attr = {0};
	int ret = 0;
	static osal_thread_t shut_thread = {0};
	static int type_s = 0;

	type_s = type;

	attr.priority = OSAL_THREAD_PRI_HIGHEST;
	//coverity[cert_err33_c_violation:SUPPRESS], ## violation reason SYSSW_V_CERTC_err33_01
        snprintf(attr.name, sizeof(attr.name), "shut_backup");

	ret = osal_thread_init(&shut_thread, &attr, board_shutdown_thread, (void*)&type_s);
	if (ret) {
		osal_pr_err("Invalid to create monitor thread\n");
		return;
	}

	ret = osal_thread_start(&shut_thread);
	if (ret < 0) {
		osal_pr_err("board_shutdown_thread thread start failed\n");
		return;
	}
}

static int32_t shutdown_write_file(const char *path, char *cmd)
{
	int fd = 0;
	ssize_t bytes_written = 0;

	if (path == NULL || cmd == NULL) {
		osal_pr_err("%s: path or cmd invalid\n", __func__);
		return -EINVAL;
	}

	if (access(path, F_OK) != 0) {
		osal_pr_info("%s: %s not exist, skip\n", __func__, path);
		return -EEXIST;
	}

	fd = open(path, O_WRONLY);
	if (fd == -1) {
		osal_pr_err("%s:open %s error: %s\n", __func__, path, strerror(errno));
		return -EACCES;
	}

	bytes_written = write(fd, cmd, strlen(cmd));
	if (bytes_written == -1) {
		osal_pr_err("%s:write %s error: %s\n", __func__, path, strerror(errno));
		close(fd);
		return -EACCES;
	}

	close(fd);
	return 0;
}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
static void shutdown_run_usr_script(void)
{
	int32_t ret = 0;

	if (access(REBOOT_ACTION_SCRIPT, F_OK) != 0)
		return;
	//coverity[cert_env33_c_violation:SUPPRESS]
	ret = system("timeout 20 "REBOOT_ACTION_SCRIPT);
	if (ret == -1) {
		osal_pr_err("%s could not be run\n", REBOOT_ACTION_SCRIPT);
	}
}
#endif

static int32_t shutdown_run_pre_script(void)
{
	int rc = 0;

	shutdown_write_file("/dev/service_ctl", "close");
	shutdown_write_file("/sys/kernel/debug/AM_heart/AM_heart_shutdown", "1");

	if (access(SHUTDOWN_PRE_SCRIPT, F_OK) != 0) {
		osal_pr_info("%s: %s not exist, skip\n", __func__, SHUTDOWN_PRE_SCRIPT);
	} else {
		//coverity[cert_env33_c_violation:SUPPRESS]
		rc = system("timeout 20 "SHUTDOWN_PRE_SCRIPT);
		if (rc == -1) {
			osal_pr_err("%s could not be run\n", SHUTDOWN_PRE_SCRIPT);
			return -EFAULT;
		}
	}

	return 0;
}

#if 0
static int32_t secure_shutdown_run_pre_script(void)
{
	int rc = 0;

	if (access(SECURE_SHUTDOWN_PRE_SCRIPT, F_OK) != 0) {
		osal_pr_info("%s: %s not exist, skip\n", __func__, SECURE_SHUTDOWN_PRE_SCRIPT);
	} else {
		//coverity[cert_env33_c_violation:SUPPRESS]
		rc = system("timeout 20 "SECURE_SHUTDOWN_PRE_SCRIPT);
		if (rc == -1) {
			osal_pr_err("%s could not be run\n", SECURE_SHUTDOWN_PRE_SCRIPT);
			return -EFAULT;
		}
	}

	return 0;
}
#endif

/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief Board pre shutdown function
 *
 * @param[in] type: the shutdown type.
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02 */
int board_pre_shutdown(int32_t type, uint32_t shut_mode)
{
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	int32_t is_mainoff, ret;

	shutdown_run_usr_script();
#endif

	/* Start a shutdown thread for timeout. */
	shutdown_thread_init(type);

	shutdown_run_pre_script();
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	is_mainoff = hb_main_shutdown_check(shut_mode);
	if (is_mainoff != 0) {
		ret = hb_notify_system();
		if (ret != 0) {
			osal_pr_err("hb_notify_system failed, shutdown directly\n");
		} else {
			osal_pr_info("hb_notify_system success, wait for system shutdown\n");
		}
	}
#endif

	hb_stop_process_all(shut_mode);

	/* secure_shutdown_run_pre_script(); */

	hb_umount_all();

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIB)
	if (is_mainoff != 0 && ret == 0) {
		psci_system_suspend();
		osal_pr_err("system suspend failed, shutdown directly\n");
	}
#endif
	/* Direct shutdown for coredump and hang in QNX shutdown.a */
	board_shutdown(type);

	return EXIT_SUCCESS;
}

void hb_shutdown_system(int type, uint32_t shut_mode)
{
	board_pre_shutdown(type, shut_mode);
}

#if 0
/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief Board post shutdown function
 *
 * @param[in] type: the shutdown type.
 *
 * @retval 0: Success
 * @retval <0: Error code on failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int board_post_shutdown(int type)
{
	int rc = 0;

	rc = system(SHUTDOWN_POST_SCRIPT);
	if (rc == -1) {
		osal_pr_err("%s could not be run\n", SHUTDOWN_POST_SCRIPT);
		return -EFAULT;
	}

	return EXIT_SUCCESS;
}
#endif

/**
 * @NO{S15E06C01U}
 * @ASIL{B}
 * @brief Board shutdown function
 *
 * @param[in] type: the shutdown type.
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
/* coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02 */
void board_shutdown(int type)
{
	osal_pr_info("board shutdown...\n");

	if (type == SHUTDOWN_REBOOT) {
		psci_sys_reset((uint32_t)REBOOT_COLD);
	} else if (type == SHUTDOWN_SYSTEM) {
		psci_sys_poweroff();
	} else {
		osal_pr_err("wrong type of shutdown reason %d:\n", type);
	}
}

/* coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02 */
int32_t hb_shutdown_init(void)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "j6x,syscon-reboot-mode", hb_reboot_mode_probe);
	if (pdev == NULL) {
		osal_pr_err("j6x,syscon-reboot-mode probe error!\n");
		return -EFAULT;
	}

	pdev = qnx_drv_register_device(NULL, "j6x,syscon-reboot-reason", hb_reboot_reason_probe);
	if (pdev == NULL) {
		osal_pr_err("j6x,syscon-reboot-reason probe error!\n");
		return -EFAULT;
	}

	return 0;
}
