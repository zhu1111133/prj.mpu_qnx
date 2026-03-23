/***************************************************************************
 *					  COPYRIGHT NOTICE
 *			 Copyright 2024 Horizon Robotics, Inc.
 *					 All rights reserved.
 ***************************************************************************/
#include <string.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include <sys/time.h>
#include "hb_vdsp_common.h"
#include "hb_vdsp_log.h"
#include "hb_rpmsg_interface.h"
#include "heartbeat.h"
#include "platform.h"

#define HEARTBEAT_INTERVAL_DEFAULT (100) // unit: ms

struct heartbeat_cxt_t {
	int8_t heartbeat_enable;
	int8_t heartbeat_inject;
	rpmsg_handle *rpmsg_hndl;
	uint32_t heartbeat_cnt;
	uint32_t heartbeat_interval; // unit: ms
	XosSem runningSem;
};

static struct heartbeat_cxt_t g_heartbeat_cxt = {
	.heartbeat_cnt = 0,
	.heartbeat_enable = 0,
	.heartbeat_interval = HEARTBEAT_INTERVAL_DEFAULT,
};

static int32_t hb_heartbeat_func(void *arg, int32_t unused);

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct thread_cxt_s g_heartbeat_th_cxt = {
	.th_name = "Heart_thread",
	.stack_track = true,
	.th_func = hb_heartbeat_func,
	.prio = 8,
};

static void hb_heartbeat_set(int8_t en)
{
	g_heartbeat_cxt.heartbeat_enable = en;
}

int8_t hb_heartbeat_is_enabled(void)
{
	return g_heartbeat_cxt.heartbeat_enable;
}

uint32_t hb_heartbeat_interval_get()
{
	return g_heartbeat_cxt.heartbeat_interval;
}

void hb_heartbeat_interval_set(uint32_t interval_ms)
{
	DSP_INFO("heartbeat interval_set:%d\n", interval_ms);
	g_heartbeat_cxt.heartbeat_interval = interval_ms;
}

void hb_heartbeat_inject_set(int8_t val)
{
	g_heartbeat_cxt.heartbeat_inject = val;
}

static int32_t hb_heartbeat_func(void *arg, int32_t unused)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct heartbeat_cxt_t *cxt = (struct heartbeat_cxt_t*)arg;
	const char *rpmsg_server_name = "dcore%d_acore_heart";

	ret = hb_rpmsg_start_server(rpmsg_server_name, RPMSG_F_BLOCK | RPMSG_F_QUEUE_RECV, NULL, NULL, 0,
		&cxt->rpmsg_hndl);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_start_server(%s) fail\n", rpmsg_server_name);
		return -1;
	}

	DSP_INFO("heartbeat thread started\n");
	xos_sem_put(&cxt->runningSem);

	while ((hb_is_thread_stop() != 1) && (hb_heartbeat_is_enabled() != 0)) {
		xos_thread_sleep_msec(cxt->heartbeat_interval);
		cxt->heartbeat_cnt++;
		DSP_DBG("hb_rpmsg_send heart cnt=%d\n", cxt->heartbeat_cnt);
		if (0 != cxt->heartbeat_inject) {
			continue;
		}
		ret = hb_rpmsg_send(cxt->rpmsg_hndl, (char*)&cxt->heartbeat_cnt, sizeof(cxt->heartbeat_cnt));
		if (ret < 0) {
			DSP_ERR("heartbeat rpmsg_send fail with ret:%d, heartbeat loop will break\n", ret);
			break;
		}
	}

	ret = hb_rpmsg_stop_server(cxt->rpmsg_hndl);
	if (ret != 0) {
		DSP_ERR("hb_rpmsg_stop_server(%s) fail\n", rpmsg_server_name);
		return -1;
	}
	DSP_INFO("heartbeat thread exit\n");

	return ret;
}

static void heartbeat_wait_thread_running()
{
	xos_sem_get(&g_heartbeat_cxt.runningSem);
}

void hb_heartbeat_enable(void)
{
	int32_t ret;

	if (0 != hb_heartbeat_is_enabled()) {
		DSP_WARN("heartbeat thread is running\n");
		return;
	}

	xos_sem_create(&g_heartbeat_cxt.runningSem, 0, 0);
	hb_heartbeat_set(1);

	if (g_heartbeat_th_cxt.stack_track) {
		hb_enable_stack_track(g_heartbeat_th_cxt.stack, sizeof(g_heartbeat_th_cxt.stack));
	}

	ret = xos_thread_create(&g_heartbeat_th_cxt.th, XOS_NULL,
		g_heartbeat_th_cxt.th_func, &g_heartbeat_cxt, g_heartbeat_th_cxt.th_name,
		g_heartbeat_th_cxt.stack, sizeof(g_heartbeat_th_cxt.stack),
		g_heartbeat_th_cxt.prio, XOS_NULL, 0);
	if (XOS_OK != ret) {
		DSP_ERR("heartbeat thread create failed ret:%d\n", ret);
		hb_heartbeat_set(0);
	} else {
		heartbeat_wait_thread_running();
	}
}

void hb_heartbeat_disable(void)
{
	int32_t ret;
	int32_t th_ec = XOS_OK;

	if (0 == hb_heartbeat_is_enabled()) {
		DSP_WARN("heartbeat thread is not running\n");
		return;
	}

	hb_heartbeat_set(0);

	ret = xos_thread_join(&g_heartbeat_th_cxt.th, &th_ec);
	if (ret != XOS_OK) {
		DSP_WARN("heartbeat thread join failed ret:%d and ec:%d\n", ret, th_ec);
	}

	xos_thread_delete(&g_heartbeat_th_cxt.th);
	if (ret != XOS_OK) {
		DSP_WARN("heartbeat thread delete failed ret:%d\n", ret);
	}

	xos_sem_delete(&g_heartbeat_cxt.runningSem);
}
