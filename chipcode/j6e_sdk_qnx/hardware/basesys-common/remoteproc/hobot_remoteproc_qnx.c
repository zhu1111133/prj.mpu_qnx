/**
 * @file hobot_remoteproc_qnx.c
 *
 * @NO{S05E01C01}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2024 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <stdint.h>
#include <signal.h>
#include <osal.h>
#include <sysfs_api.h>
#include <firmware.h>
#include "hobot_vdsp_qnx.h"
#include <hobot_remoteproc.c>
#include <mbox_os.h>
#if defined ENABLE_OSAL_PR_SLOG2
#include <osal_log_ctx.h>
#endif

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int core_initcall_virtio_init(void);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int postcore_initcall_rpmsg_init(void);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int postcore_initcall_rpmsg_ns_init(void);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int subsys_initcall_remoteproc_init(void);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int subsys_initcall_rpmsg_init(void);

typedef void (*sighandler_t)(int);

static int32_t g_dsp_id = 0;

static int32_t hobot_remoteproc_sysfs_state_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(g_dsp_id);

	return snprintf(buf, 4096, "%s\n",
			(pdata->hbrproc->state == (uint32_t)RPROC_OFFLINE) ? "offline" : "running");
}
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static int32_t hobot_remoteproc_sysfs_state_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	int32_t ret = 0;

	if (0 == strncmp(buf, "start", 5)) {
		pr_info("vdsp%d boot begin\n", g_dsp_id);
		ret = hobot_remoteproc_boot_vdsp( g_dsp_id, VDSP_BOOT_MODE_SYNC, NULL);
		pr_info("vdsp%d boot end, ret:%d\n", g_dsp_id, ret);
	} else if (0 == strncmp(buf, "stop", 4)) {
		pr_info("vdsp%d shutdown begin\n", g_dsp_id);
		ret = hobot_remoteproc_shutdown_vdsp(g_dsp_id);
		pr_info("vdsp%d shutdown end, ret:%d\n", g_dsp_id, ret);
	} else {
		pr_err("unknow cmd:%s\n", buf);
	}

	return 0;
}

static int32_t hobot_remoteproc_sysfs_log_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	pdata = get_vdsp_pdata(g_dsp_id);
	return hobot_log_show(&pdata->hbrproc->dev, NULL, buf);
}

static int32_t hobot_remoteproc_sysfs_firmware_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	pdata = get_vdsp_pdata(g_dsp_id);
	return snprintf(buf, 4096, "%s\n", pdata->hbrproc->firmware);
}

static int32_t hobot_remoteproc_sysfs_firmware_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	hb_rproc_set_vdsp_fwname(g_dsp_id, buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_path_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(g_dsp_id);
	hb_get_fw_path(buf);

	return (int32_t)strlen(buf);
}

static int32_t hobot_remoteproc_sysfs_path_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	hb_rproc_set_vdsp_fwpath(g_dsp_id, buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_version_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(g_dsp_id);
	if (NULL != pdata && NULL != pdata->hbrproc) {
		struct rproc_version *ver = &pdata->hbrproc->version;
		snprintf(buf, 4096, "version = %s\ncompile_time = %s\ngit_hash_id = %s\n",
			 ver->version, ver->compile_time, ver->git_hash_id);
	}

	return (int32_t)strlen(buf);
}

static int32_t hobot_remoteproc_sysfs_timesync_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	uint32_t *ts = (uint32_t*)buf;
	// 3 to match ts format
	size_t require_len = 3u * sizeof(*ts);

	if (len == require_len) {
		struct hobot_rproc_vdsp_pdata *pdata = get_vdsp_pdata(g_dsp_id);
		uint32_t second = ts[0];
		uint32_t nanosec = ts[1];
		uint32_t diff = ts[2];
		rproc_dbg("vdsp timesync second:%d nanosec:%d diff:%d\n", second, nanosec, diff);
		hobot_timesync(&pdata->hbrproc->dev, second, nanosec, diff);
	} else {
		rproc_err("invalid timesync format, len(%d) is invalid and require_len(%d)\n", len, require_len);
	}

	return 0;
}

static int32_t hobot_remoteproc_sysfs_heartbeat_enable_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	g_heartbeat_enable = (buf[0] == 'Y') ? true : false;
	return 0;
}

static int32_t hobot_remoteproc_sysfs_heartbeat_enable_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, 4096, "%c", g_heartbeat_enable ? 'Y' : 'N');
}

static int32_t hobot_remoteproc_sysfs_heartbeat_lost_cnt_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, 4096, "%d", g_heartbeat_lost_cnt_limit);
}

static int32_t hobot_remoteproc_sysfs_heartbeat_interval_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, 4096, "%d", g_heartbeat_interval);
}

static int32_t hobot_remoteproc_sysfs_bootargs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	(void)snprintf(vdsp_bootargs, sizeof(vdsp_bootargs), "%s", buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_bootargs_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, 4096, "%s", vdsp_bootargs);
}

static int hobot_remoteproc_init_qnx_sysfs(
	struct sysfs *_sysfs, const char *sysfs_dir, const struct sysfs_node *_sysfs_node)
{
	int32_t ret = 0;

	memset(_sysfs, 0, sizeof(*_sysfs));
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	(void)snprintf(_sysfs->path, sizeof(_sysfs->path), sysfs_dir);
	// should equal to log shm size otherwise may be heap overflow while log show
	_sysfs->nbytes = 8192;
	_sysfs->exit = 0;
	_sysfs->root = _sysfs_node;
	_sysfs->priv = NULL;

	ret = os_sysfs_init(_sysfs);

	return 0;
}
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int hobot_remoteproc_init_qnx_sysfs_all()
{
	// "/sys/class/remoteproc/remoteproc1/*"
	SYSFS_DIR_START(remoteproc1)
	// "/sys/class/remoteproc/remoteproc1/state"
	SYSFS_DIR_ADD_FILE(state, hobot_remoteproc_sysfs_state_show, hobot_remoteproc_sysfs_state_store),
	// "/sys/class/remoteproc/remoteproc1/log"
	SYSFS_DIR_ADD_FILE(log, hobot_remoteproc_sysfs_log_show, NULL),
	// "/sys/class/remoteproc/remoteproc1/firmware"
	SYSFS_DIR_ADD_FILE(firmware, hobot_remoteproc_sysfs_firmware_show, hobot_remoteproc_sysfs_firmware_store),
	// "/sys/class/remoteproc/remoteproc1/version"
	SYSFS_DIR_ADD_FILE(version, hobot_remoteproc_sysfs_version_show, NULL),
	// "/sys/class/remoteproc/remoteproc1/timesync"
	SYSFS_DIR_ADD_FILE(timesync, NULL, hobot_remoteproc_sysfs_timesync_store),
	SYSFS_DIR_END();

	// "/sys/module/firmware_class/parameters/*"
	SYSFS_DIR_START(fw_parameters)
	// "/sys/module/firmware_class/parameters/path"
	SYSFS_DIR_ADD_FILE(path, hobot_remoteproc_sysfs_path_show, hobot_remoteproc_sysfs_path_store),
	SYSFS_DIR_END();

	// "/sys/module/hobot_remoteproc/parameters/*"
	SYSFS_DIR_START(rproc_parameters)
	// "/sys/module/hobot_remoteproc/parameters/heartbeat_enable"
	SYSFS_DIR_ADD_FILE(heartbeat_enable, hobot_remoteproc_sysfs_heartbeat_enable_show, hobot_remoteproc_sysfs_heartbeat_enable_store),
	// "/sys/module/hobot_remoteproc/parameters/heartbeat_lost_cnt_limit"
	SYSFS_DIR_ADD_FILE(heartbeat_lost_cnt_limit, hobot_remoteproc_sysfs_heartbeat_lost_cnt_show, NULL),
	// "/sys/module/hobot_remoteproc/parameters/heartbeat_interval"
	SYSFS_DIR_ADD_FILE(heartbeat_interval, hobot_remoteproc_sysfs_heartbeat_interval_show, NULL),
	// "/sys/module/hobot_remoteproc/parameters/bootargs"
	SYSFS_DIR_ADD_FILE(bootargs, hobot_remoteproc_sysfs_bootargs_show, hobot_remoteproc_sysfs_bootargs_store),
	SYSFS_DIR_END();

	static struct sysfs sysfs_fw_parameters;
	static struct sysfs sysfs_remoteproc1;
	static struct sysfs sysfs_rproc_parameters;

	hobot_remoteproc_init_qnx_sysfs(
		&sysfs_remoteproc1, "/sys/class/remoteproc/remoteproc1", SYSFS_DIR_USE(remoteproc1));
	hobot_remoteproc_init_qnx_sysfs(
		&sysfs_fw_parameters, "/sys/module/firmware_class/parameters", SYSFS_DIR_USE(fw_parameters));
	hobot_remoteproc_init_qnx_sysfs(
		&sysfs_rproc_parameters, "/sys/module/hobot_remoteproc/parameters", SYSFS_DIR_USE(rproc_parameters));

	return 0;
}

static int hwspinlock_probe(struct platform_device *pdev)
{
	uint32_t lock_id = 144;

	hb_hwspinlock_init();
	hb_hwspinlock_reset(lock_id);

	return 0;
}

static
int hobot_remoteproc_resmgr_main()
{
	int ret = 0;
	struct platform_device *pdev = NULL;

	qnx_drv_register_device("mailbox1", NULL, hb_pl320_probe);

	ret = core_initcall_virtio_init();

	ret = postcore_initcall_rpmsg_init();

	ret = postcore_initcall_rpmsg_ns_init();

	ret = subsys_initcall_remoteproc_init();

	ret = subsys_initcall_rpmsg_init();

	pdev = qnx_drv_register_device(NULL, "hobot,rpmsg-char", hobot_rpmsg_char_probe_wrap);

	pdev = qnx_drv_register_device(NULL, "hobot,remoteproc-vdsp0", hobot_remoteproc_probe_wrap);

	(void)qnx_drv_register_device("hwspinlock0", NULL, hwspinlock_probe);

	ret = hobot_remoteproc_init_qnx_sysfs_all();
	if (ret !=0) {
		rproc_err("init sysfs failed with ret:%d\n", ret);
	}

	return ret;
}

static void signal_handler(int32_t sig)
{
	rproc_dbg("rproc get signal %d\n", sig);

	for (int32_t dsp_id = 0; dsp_id <= g_dsp_id; dsp_id++) {
		uint32_t status = (uint32_t)RPROC_OFFLINE;
		struct hobot_rproc_vdsp_pdata* pdata = get_vdsp_pdata(dsp_id);

		mutex_lock(&pdata->mutex_boot);

		(void)hobot_remoteproc_get_vdsp_status(dsp_id, &status);
		if ((uint32_t)RPROC_RUNNING == status) {
			(void)hobot_remoteproc_shutdown_vdsp_nolock(dsp_id);
		}

		mutex_unlock(&pdata->mutex_boot);
	}

	//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
	exit(0);
}

static int32_t signal_init()
{
	static const struct {
		int signal;
		sighandler_t handler;
	} tbl[] = {
		{SIGHUP, signal_handler},
		{SIGINT, signal_handler},
		{SIGTERM, signal_handler},
		{SIGQUIT, signal_handler},
		{SIGILL, signal_handler},
		{SIGABRT, signal_handler},
		{SIGFPE, signal_handler},
		{SIGKILL, signal_handler},
		{SIGPIPE, signal_handler},
	};
	for (uint32_t i = 0; i < sizeof(tbl)/sizeof(tbl[0]); i++) {
		errno = 0;
		//coverity[misra_c_2012_directive_4_7_violation], ## violation reason SYSSW_V_4.7_01
		(void)signal(tbl[i].signal, tbl[i].handler);
	}

	return 0;
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_02
int main(int argc, char **argv)
{
	int32_t ret;

	(void)signal_init();

	(void)hobot_remoteproc_resmgr_main();
	(void)hobot_mcu_remoteproc_probe_qnx();
	ret = vdsp_resmgr_main();

	return ret;
}
