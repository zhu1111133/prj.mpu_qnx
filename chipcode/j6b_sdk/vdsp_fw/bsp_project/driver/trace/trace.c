/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2025-2025, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 *************************************************************************/
#include <string.h>
#include <xtensa/xtutil.h>
#include <xtensa/xos.h>
#include <sys/time.h>
#include "hb_vdsp_common.h"
#include "hb_vdsp_log.h"
#include "platform.h"
#include "hb_time_sync.h"
#include "trace.h"
#include "hb_trace_interface.h"

#define TIME_S_TOUS (1000000llu)
#define TIME_US_TONS (1000llu)
#define TRACE_VER ("1.0.0")

static trace_cxt_t g_trace_cxt = {
	.trace_enable = 0u,
	.elem_num = 0u,
	.mngr = NULL,
	.elem = NULL,
};

static uint32_t hb_trace_is_enabled(void)
{
	return g_trace_cxt.trace_enable;
}

void hb_trace_enable(uint32_t addr, uint32_t size)
{
	int32_t ret = 0;

	if (0u == hb_trace_is_enabled()) {
		//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
		ret = xthal_mpu_set_region_attribute((void*)addr, size, XTHAL_AR_RWXrwx, XTHAL_MEM_NON_CACHEABLE, XTHAL_CAFLAG_EXACT);
		if (ret < 0) {
			DSP_ERR("%s()[%d] trace enable failed, xthal_mpu_set_region_attribute ret = %d\n",__func__, __LINE__, ret);
			return;
		}
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		g_trace_cxt.mngr = (frame_manager_t *)addr;
		//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
		g_trace_cxt.elem = (frame_elem_t *)(addr + sizeof(frame_manager_t));
		g_trace_cxt.elem_num = (size - sizeof(frame_manager_t)) / sizeof(frame_elem_t);
		(void)xos_mutex_create(&g_trace_cxt.w_idx_lock, 0, 0);
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)snprintf((char *)g_trace_cxt.mngr->version, sizeof(g_trace_cxt.mngr->version), "%s", TRACE_VER);
		g_trace_cxt.trace_enable = 1u;
		DSP_INFO("trace enable success\n");
	} else {
		DSP_WARN("trace has been enabled\n");
	}
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void hb_trace_event_point(dsp_trace_t *trace, trace_type_t t_type, const char *info)
{
	frame_manager_t *mngr = g_trace_cxt.mngr;
	frame_elem_t *elem  = NULL;
	uint32_t time_s = 0u, time_us = 0u;

	if (0u == hb_trace_is_enabled() || NULL == trace || NULL == mngr || NULL == g_trace_cxt.elem) {
		return;
	}

	(void)xos_mutex_lock(&g_trace_cxt.w_idx_lock);
	if (mngr->w_index >= g_trace_cxt.elem_num) {
		mngr->w_index = 0u;
	}

	elem = &g_trace_cxt.elem[mngr->w_index];
	switch (t_type) {
	case TYPE_START:
		elem->frame_name = 'B';
		break;
	case TYPE_MID:
		elem->frame_name = 'I';
		break;
	case TYPE_END:
		elem->frame_name = 'E';
		break;
	default:
		(void)xos_mutex_unlock(&g_trace_cxt.w_idx_lock);
		return;
	}

	(void)hb_get_timestamp_us(&time_s, &time_us, (uint32_t)TIMESTAMP_REMOTE_BOOTTIME);
	elem->timestamp = ((uint64_t)time_s * TIME_S_TOUS + (uint64_t)time_us) * TIME_US_TONS;
	elem->u_id = trace->u_id;
	elem->model_id = trace->model_id;
	elem->graph_id = trace->graph_id;
	elem->p_id = trace->p_id;
	elem->prio = trace->prio;
	elem->type = trace->type;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	elem->core_id = (uint8_t)xthal_get_prid();
	elem->frame_id = mngr->w_num;
	if (NULL == info) {
		elem->custom[0] = '\0';
	} else {
		//coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
		(void)strncpy((char *)elem->custom, info, sizeof(elem->custom));
		elem->custom[sizeof(elem->custom) - 1u] = '\0';
	}
	mngr->w_index = (mngr->w_index + 1u) % g_trace_cxt.elem_num;
	mngr->w_num++;
	(void)xos_mutex_unlock(&g_trace_cxt.w_idx_lock);
}
