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

#include <signal.h>
#include <firmware.h>
#include <sysfs_api.h>
#include <remoteproc/remoteproc.h>
#include <mbox_os.h>
#if defined ENABLE_OSAL_PR_SLOG2
#include <osal_log_ctx.h>
#endif
#include "hobot_vdsp_qnx.h"
#include "hobot_remoteproc.h"

#define VDSP_SUPPORT_ID_MAX (1)
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIB
#define VDSP_HWSPINLOCK_ID (140)
#else
#define VDSP_HWSPINLOCK_ID (144)
#endif
#define VDSP_SYSFS_BUF_SIZE (4096)
// should equal to log shm size otherwise may be heap overflow while log show
#define VDSP_LOG_BUF_SIZE (8192)

struct hobot_rproc_drv_ctx {
	int32_t dsp_id;
	struct platform_device *pdev;
	struct sysfs sysfs_fw_parameters;
	struct sysfs sysfs_remoteproc1;
	struct sysfs sysfs_rproc_parameters;
};

// refs: hobot_remoteproc.c
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct hobot_rproc_vdsp_pdata {
	struct rproc *hbrproc;
	// ...
};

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
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t hobot_rpmsg_char_probe_wrap(struct platform_device *pdev);
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int hobot_mcu_remoteproc_probe_qnx(void);

extern char vdsp_bootargs[VDSP_BOOTARGS_SIZE];
extern bool g_heartbeat_enable;
extern uint32_t g_heartbeat_interval;
extern uint32_t g_heartbeat_lost_cnt_limit;
extern int rpmsg_connect_timeout_ms;

extern struct rproc_ops hobot_vdsp_rproc_ops;
extern struct platform_driver hobot_remoteproc_driver;

static struct hobot_rproc_drv_ctx rproc_drv_ctx[VDSP_SUPPORT_ID_MAX];

static struct hobot_rproc_vdsp_pdata *get_vdsp_pdata(int32_t dsp_id)
{
	for (uint32_t idx = 0; idx < ARRAY_SIZE(rproc_drv_ctx); idx++) {
		if (dsp_id == rproc_drv_ctx[idx].dsp_id) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			return (struct hobot_rproc_vdsp_pdata *)platform_get_drvdata(rproc_drv_ctx[idx].pdev);
		}
	}
	pr_err("invalid dsp_id:%d\n", dsp_id);
	return NULL;
}

static int32_t get_dsp_id_by_sysfs(struct sysfs *sys)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_rproc_drv_ctx *ctx = (struct hobot_rproc_drv_ctx *)sys->priv;
	return ctx->dsp_id;
}

static int32_t hobot_remoteproc_sysfs_state_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(get_dsp_id_by_sysfs(sys));
	if (pdata == NULL) {
		rproc_err("invalid pdata, vdsp id (%d)\n", get_dsp_id_by_sysfs(sys));
		return -EINVAL;
	}

	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%s\n",
			(pdata->hbrproc->state == (uint32_t)RPROC_OFFLINE) ? "offline" : "running");
}
/*coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02*/
static int32_t hobot_remoteproc_sysfs_state_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	int32_t ret = 0;
	int32_t dsp_id = get_dsp_id_by_sysfs(sys);

	if (0 == strncmp(buf, "start", 5)) {
		pr_info("vdsp%d boot begin\n", dsp_id);
		ret = hobot_remoteproc_boot_vdsp( dsp_id, -1/*VDSP_BOOT_MODE_SYNC*/, NULL);
		pr_info("vdsp%d boot end, ret:%d\n", dsp_id, ret);
	} else if (0 == strncmp(buf, "stop", 4)) {
		pr_info("vdsp%d shutdown begin\n", dsp_id);
		ret = hobot_remoteproc_shutdown_vdsp(dsp_id);
		pr_info("vdsp%d shutdown end, ret:%d\n", dsp_id, ret);
	} else {
		pr_err("unknow cmd:%s\n", buf);
	}

	return 0;
}

static int32_t hobot_remoteproc_sysfs_name_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "soc:remoteproc_vdsp%d\n", get_dsp_id_by_sysfs(sys));
}

static int32_t hobot_remoteproc_sysfs_log_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	pdata = get_vdsp_pdata(get_dsp_id_by_sysfs(sys));
	if (pdata == NULL) {
		rproc_err("invalid pdata, vdsp id (%d)\n", get_dsp_id_by_sysfs(sys));
		return -EINVAL;
	}
	return hobot_vdsp_rproc_ops.log(&pdata->hbrproc->dev, NULL, buf);
}

static int32_t hobot_remoteproc_sysfs_firmware_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;
	pdata = get_vdsp_pdata(get_dsp_id_by_sysfs(sys));
	if (pdata == NULL) {
		rproc_err("invalid pdata, vdsp id (%d)\n", get_dsp_id_by_sysfs(sys));
		return -EINVAL;
	}
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%s\n", pdata->hbrproc->firmware);
}

static int32_t hobot_remoteproc_sysfs_firmware_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	hb_rproc_set_vdsp_fwname(get_dsp_id_by_sysfs(sys), buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_path_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	hb_get_fw_path(buf);

	return (int32_t)strlen(buf);
}

static int32_t hobot_remoteproc_sysfs_path_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	hb_rproc_set_vdsp_fwpath(get_dsp_id_by_sysfs(sys), buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_version_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	struct hobot_rproc_vdsp_pdata *pdata = NULL;

	pdata = get_vdsp_pdata(get_dsp_id_by_sysfs(sys));
	if (NULL != pdata && NULL != pdata->hbrproc) {
		struct rproc_version *ver = &pdata->hbrproc->version;
		(void)snprintf(buf, VDSP_SYSFS_BUF_SIZE, "version = %s\ncompile_time = %s\ngit_hash_id = %s\n",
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
		struct hobot_rproc_vdsp_pdata *pdata = get_vdsp_pdata(get_dsp_id_by_sysfs(sys));
		uint32_t second = ts[0];
		uint32_t nanosec = ts[1];
		uint32_t diff = ts[2];
		if (pdata == NULL) {
			rproc_err("invalid pdata, vdsp id (%d)\n", get_dsp_id_by_sysfs(sys));
			return 0;
		}
		rproc_dbg("vdsp timesync second:%d nanosec:%d diff:%d\n", second, nanosec, diff);
		hobot_vdsp_rproc_ops.timesync(&pdata->hbrproc->dev, second, nanosec, diff);
	} else {
		rproc_err("invalid timesync format, len(%d) is invalid and require_len(%ld)\n", len, (long)require_len);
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
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%c", g_heartbeat_enable ? 'Y' : 'N');
}

static int32_t hobot_remoteproc_sysfs_heartbeat_lost_cnt_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%d", g_heartbeat_lost_cnt_limit);
}

static int32_t hobot_remoteproc_sysfs_heartbeat_interval_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%d", g_heartbeat_interval);
}

static int32_t hobot_remoteproc_sysfs_bootargs_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	(void)snprintf(vdsp_bootargs, sizeof(vdsp_bootargs), "%s", buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_bootargs_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%s", vdsp_bootargs);
}

static int32_t hobot_remoteproc_sysfs_rpmsg_connect_timeout_ms_store(struct sysfs *sys, const char *name, char *buf, uint32_t len)
{
	//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
	rpmsg_connect_timeout_ms = atoi(buf);
	return 0;
}

static int32_t hobot_remoteproc_sysfs_rpmsg_connect_timeout_ms_show(struct sysfs *sys, const char* name, char* buf, uint32_t)
{
	return snprintf(buf, VDSP_SYSFS_BUF_SIZE, "%d", rpmsg_connect_timeout_ms);
}

static int hobot_remoteproc_qnx_sysfs_init(struct hobot_rproc_drv_ctx *drv_ctx,
	struct sysfs *_sysfs, const char *sysfs_dir, const struct sysfs_node *_sysfs_node)
{
	int32_t ret = 0;

	memset(_sysfs, 0, sizeof(*_sysfs));
	//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
	(void)snprintf(_sysfs->path, sizeof(_sysfs->path), sysfs_dir);
	_sysfs->nbytes = VDSP_LOG_BUF_SIZE;
	_sysfs->root = _sysfs_node;
	_sysfs->priv = drv_ctx;

	ret = os_sysfs_init(_sysfs);

	return 0;
}

static int hobot_remoteproc_qnx_sysfs_deinit(struct hobot_rproc_drv_ctx *drv_ctx, struct sysfs *_sysfs)
{
	return 0;
}

//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_02
static int hobot_remoteproc_qnx_sysfs_items_init(struct hobot_rproc_drv_ctx *drv_ctx)
{
	// "/sys/class/remoteproc/remoteproc1/*"
	SYSFS_DIR_START(remoteproc1)
	// "/sys/class/remoteproc/remoteproc1/state"
	SYSFS_DIR_ADD_FILE(state, hobot_remoteproc_sysfs_state_show, hobot_remoteproc_sysfs_state_store),
	// "/sys/class/remoteproc/remoteproc1/name"
	SYSFS_DIR_ADD_FILE(name, hobot_remoteproc_sysfs_name_show, NULL),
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
	// "/sys/module/hobot_remoteproc/parameters/rpmsg_connect_timeout_ms"
	SYSFS_DIR_ADD_FILE(rpmsg_connect_timeout_ms, hobot_remoteproc_sysfs_rpmsg_connect_timeout_ms_show, hobot_remoteproc_sysfs_rpmsg_connect_timeout_ms_store),
	SYSFS_DIR_END();

	(void)hobot_remoteproc_qnx_sysfs_init(drv_ctx,
		&drv_ctx->sysfs_remoteproc1, "/sys/class/remoteproc/remoteproc1", SYSFS_DIR_USE(remoteproc1));
	(void)hobot_remoteproc_qnx_sysfs_init(drv_ctx,
		&drv_ctx->sysfs_fw_parameters, "/sys/module/firmware_class/parameters", SYSFS_DIR_USE(fw_parameters));
	(void)hobot_remoteproc_qnx_sysfs_init(drv_ctx,
		&drv_ctx->sysfs_rproc_parameters, "/sys/module/hobot_remoteproc/parameters", SYSFS_DIR_USE(rproc_parameters));

	return 0;
}

static int hobot_remoteproc_qnx_sysfs_items_deinit(struct hobot_rproc_drv_ctx *drv_ctx)
{
	(void)hobot_remoteproc_qnx_sysfs_deinit(drv_ctx, &drv_ctx->sysfs_remoteproc1);
	(void)hobot_remoteproc_qnx_sysfs_deinit(drv_ctx, &drv_ctx->sysfs_fw_parameters);
	(void)hobot_remoteproc_qnx_sysfs_deinit(drv_ctx, &drv_ctx->sysfs_rproc_parameters);

	return 0;
}

static int hwspinlock_probe(struct platform_device *pdev)
{
	hb_hwspinlock_init();
	hb_hwspinlock_reset(VDSP_HWSPINLOCK_ID);

	return 0;
}

static int32_t hobot_remoteproc_probe_wrap(struct platform_device *pdev)
{
	pdev->dev.driver = &hobot_remoteproc_driver.driver;
	return hobot_remoteproc_driver.probe(pdev);
}

static int hobot_remoteproc_resmgr_start()
{
	int ret = 0;

	(void)core_initcall_virtio_init();
	(void)postcore_initcall_rpmsg_init();
	(void)postcore_initcall_rpmsg_ns_init();
	(void)subsys_initcall_remoteproc_init();
	(void)subsys_initcall_rpmsg_init();
	(void)qnx_drv_register_device("mailbox1", NULL, hb_pl320_probe);
	(void)qnx_drv_register_device("hwspinlock0", NULL, hwspinlock_probe);
	(void)qnx_drv_register_device(NULL, "hobot,rpmsg-char", hobot_rpmsg_char_probe_wrap);

	for (int32_t dsp_id = 0; dsp_id < VDSP_SUPPORT_ID_MAX; dsp_id++) {
		rproc_drv_ctx[dsp_id].dsp_id = dsp_id;
		if (0 == dsp_id) {
			rproc_drv_ctx[dsp_id].pdev
				= qnx_drv_register_device(NULL, "hobot,remoteproc-vdsp0", hobot_remoteproc_probe_wrap);
		} else {
			rproc_err("vdsp%d not be supported\n", dsp_id);
			return 1;
		}
		ret = hobot_remoteproc_qnx_sysfs_items_init(&rproc_drv_ctx[dsp_id]);
		if (ret !=0) {
			rproc_err("vdsp%d init sysfs failed with ret:%d\n", dsp_id, ret);
			break;
		}
	}

	return ret;
}

static int hobot_remoteproc_resmgr_stop()
{
	for (int32_t dsp_id = 0; dsp_id < VDSP_SUPPORT_ID_MAX; dsp_id++) {
		(void)hobot_remoteproc_qnx_sysfs_items_deinit(&rproc_drv_ctx[dsp_id]);
	}
	return 0;
}

static void signal_handler(int32_t sig)
{
	rproc_dbg("rproc get signal %d\n", sig);

	for (int32_t dsp_id = 0; dsp_id < VDSP_SUPPORT_ID_MAX; dsp_id++) {
		uint32_t status = (uint32_t)RPROC_OFFLINE;

		(void)hobot_remoteproc_get_vdsp_status(dsp_id, &status);
		if ((uint32_t)RPROC_RUNNING == status) {
			(void)hobot_remoteproc_shutdown_vdsp(dsp_id);
		}
	}

	//coverity[misra_c_2012_rule_21_8_violation:SUPPRESS], ## violation reason SYSSW_V_21.8_01
	exit(0);
}

static int32_t signal_init()
{
	typedef void (*sighandler_t)(int);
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

	(void)hobot_remoteproc_resmgr_start();

	(void)hobot_mcu_remoteproc_probe_qnx();

	ret = vdsp_resmgr_main();

	(void)hobot_remoteproc_resmgr_stop();

	return ret;
}
