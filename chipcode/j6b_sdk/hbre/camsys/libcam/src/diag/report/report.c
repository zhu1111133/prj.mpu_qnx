//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file report.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_diag_report"
#define CAM_DIAG_DBG	(0x5U)

#if 0
#include "utility/cim/hb_utils.h"
#include "inc/vin_log.h"
#include "inc/hb_vin_common.h"
#include "inc/cam_common.h"
#include "utility/camera_diag/inc/camera_diag_utility.h"
#include "utility/hb_i2c.h"
#include "utility/hb_cam_gpio.h"
#include "diag/report/report.h"
#include "libdiag_rpt/diaglib.h"
#else
#include "legacy/camera_legacy.h"
#include "cam_diag.h"
#include "diag/report/report.h"
#include "diag/report/report_send.h"
#endif
#ifdef CAM_RECOV
#include "cam_recov.h"
#endif

void report_enqueue(struct cam_report *report, diag_node_info_t *node)
{
	diag_node_info_t *rear;
	pthread_mutex_lock(&report->dlist_nodes.lock);
	rear = report->dlist_nodes.tail;
	if (rear == NULL) {
		node->node_report_next = node;
		report->dlist_nodes.tail = node;
	} else {
		node->node_report_next = rear->node_report_next;
		rear->node_report_next = node;
		report->dlist_nodes.tail = node;
	}
	pthread_mutex_unlock(&report->dlist_nodes.lock);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static diag_node_info_t *report_dequeue(struct cam_report *report)
{
	diag_node_info_t *ret;
	diag_node_info_t *rear;
	pthread_mutex_lock(&report->dlist_nodes.lock);
	rear = report->dlist_nodes.tail;
	if (rear == NULL) {
		ret = NULL;
	} else if (rear->node_report_next == rear) {
		rear->node_report_next = NULL;
		ret = rear;
		report->dlist_nodes.tail = NULL;
	} else {
		ret = rear->node_report_next;
		if (rear->node_report_next != NULL) {
			rear->node_report_next = rear->node_report_next->node_report_next;
			ret->node_report_next = NULL;
		}
	}
	pthread_mutex_unlock(&report->dlist_nodes.lock);
	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t cam_diag_mapping(uint32_t diag_id, cam_diag_map_s *map_info, void *spec_mapping)
{
	uint16_t base_id = 0;

	if (spec_mapping != NULL) {
		vin_info("use spec mapping function\n");
		return RET_OK;
	}

	/* modify those mapping code if need */
	/* user-defined mapping start */
	/* here is default camera diag mapping: diag_id -> module_id / event_id */
	if (DIAG_DEVTYPE(diag_id) == (uint32_t)CAM_DES) {
		base_id = CAM_DIAG_SERDES_BASE;
	} else if (DIAG_DEVTYPE(diag_id) == (uint32_t)CAM_SNR) {
		base_id = CAM_DIAG_SENSOR_BASE;
	} else if (DIAG_DEVTYPE(diag_id) == (uint32_t)CAM_POC) {
		base_id = CAM_DIAG_POC_BASE;
	} else if (DIAG_DEVTYPE(diag_id) == (uint32_t)CAM_SER) {
		base_id = CAM_DIAG_SER_BASE;
	} else if (DIAG_DEVTYPE(diag_id) == (uint32_t)CAM_TXS) {
		base_id = CAM_DIAG_TXS_BASE;
	} else {
		vin_err("invalid devtype %d, diag_id 0x%x\n",
			DIAG_DEVTYPE(diag_id), diag_id);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	map_info->module_id = base_id + DIAG_SUBTYPE(diag_id);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	map_info->event_id = DIAG_DEVINDEX(diag_id);
	/* user-defined mapping end */

	vin_info("mapping: diag_id 0x%x -> module_id 0x%04x, event_id 0x%04x\n",
		diag_id, map_info->module_id, map_info->event_id);
	return RET_OK;
}

static void camera_diag(uint16_t module_id, uint16_t event_id, int32_t status)
{
	uint8_t event_sta;
	uint8_t payload[MAX_PAYLOAD_SIZE] = { 0 };

	event_sta = (status == (int32_t)CAM_DIAG_NORMAL) ? (uint8_t)EventStaFixed: (uint8_t)EventStaFail;
	payload[0] = (uint8_t)((module_id >> 0) & 0xFFU);
	payload[1] = (uint8_t)((module_id >> 8) & 0xFFU);
	payload[2] = (uint8_t)((event_id >> 0) & 0xFFU);
	payload[3] = (uint8_t)((event_id >> 8) & 0xFFU);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	if(hb_diag_send_event_payload(module_id, event_id, event_sta, payload) < 0) {
		vin_err("camera send 0x%04x:0x%04x %d error\n", module_id, event_id, event_sta); /* PRQA S ALL */
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		vin_dbg("> module_id: 0x%04x, event_id: 0x%04x, status: %d(%d) send done\n",
			module_id, event_id, !!status, event_sta);
	}
	return;
}

static void diag_event_cb(diag_node_info_t *dnode, uint16_t module_id, uint16_t event_id, uint8_t status)
{
	uint32_t port_mask = dnode->port_mask;
	int32_t port_index;

	for (port_index = 0; port_index < (int32_t)CAM_MAX_NUM; port_index++) {
		if ((port_mask & ((uint32_t)1u << (uint32_t)port_index)) != 0u) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
			hb_cam_send_diag_event(port_index, module_id, event_id, status);
		}
	}
	vin_dbg("> module_id: 0x%04x, event_id: 0x%04x, status: %d call 0x%x done\n",
		module_id, event_id, status, port_mask);
	return;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void *report_thread(void *cam_report)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	struct cam_report *report = (struct cam_report *)cam_report;
	diag_node_info_t *dnode = NULL;
	uint32_t diag_id, status;
	uint16_t module_id, event_id;
	int32_t ret;
	uint32_t diag_report = camera_env_get_ulong(CAMENV_DIAG_REPORT, 0U);
	int32_t diag_send, diag_call;
	cam_diag_map_s map_info = {0};

	vin_info("enter %s... diag_report 0x%x run %d\n", __func__, diag_report, report->mgr->diag_run);
	diag_send = ((diag_report & BIT(0)) != 0U) ? 1 : 0;
	diag_call = ((diag_report & BIT(1)) == 0U) ? 1 : 0;
	report->thread_running = 1;
	camera_prctl_setname(CAM_DIAG_REPORT_TH);
	while (report->mgr->diag_run) {
		sem_wait(&report->report_sem);
		dnode = report_dequeue(report);
		if (dnode == NULL) {
			vin_dbg("wait sem but no dnode, mabye exit prepost\n");
			continue;
		}
		diag_id = dnode->diag_id;
		status = dnode->stype_head->diag_status;
		if (((dnode->diag_flag & DIAG_LINK_LOCK) != 0U) && (DIAG_DEVTYPE(dnode->diag_id) != (uint32_t)CAM_TXS)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			cam_diag_set_port_mask(dnode->port_mask, !status);
		}

		ret = cam_diag_mapping(diag_id, &map_info, report->mgr->event_mapping);
		if (ret == 0) {
			module_id = map_info.module_id;
			event_id = map_info.event_id;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			vin_info("> module_id: 0x%04x, event_id: 0x%04x, status: %d%s%s\n",
				module_id, event_id, !!status,
				(diag_send != 0) ? " send" : "", (diag_call != 0) ? " call" : "");
			if (diag_send != 0) {
				camera_diag(module_id, event_id, (int32_t)status);
			}
			if (diag_call != 0) {
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
				diag_event_cb(dnode, module_id, event_id, !!status);
			}
		}
#ifdef CAM_RECOV
		if (((dnode->diag_flag & DIAG_LINK_LOCK) != 0U) && (DIAG_DEVTYPE(diag_id) != (uint32_t)CAM_TXS)) {
			cam_recov_link_notify(dnode->port_mask & DIAG_SNR_PORT_MASK, (int32_t)status);
		}
#endif
		vin_dbg("camera_diag diag_id %x done\n", diag_id);
	}
	vin_info("leave %s\n", __func__);
	pthread_exit(NULL);
}

void diag_report_create(cam_report_s *report)
{
	pthread_mutex_init(&report->dlist_nodes.lock, NULL);
	sem_init(&report->report_sem, 0, 0);
	report->thread_id = 0;
}

int32_t diag_report_init(cam_report_s *report)
{
	int32_t ret;
	ret = pthread_create(&report->thread_id, NULL, report_thread, report);
	if (ret < 0) {
		vin_err("pthread_create failed\n");
	}
	return ret;
}

int32_t diag_report_deinit(cam_report_s *report)
{
	if (report->thread_running) {
		sem_post(&report->report_sem);
		pthread_join(report->thread_id, NULL);
		report->thread_running = 0;
	}
	vin_info("diag_report_deinit done\n");
	return RET_OK;
}

int32_t diag_report_destroy(cam_report_s *report)
{
	sem_destroy(&report->report_sem);
	pthread_mutex_destroy(&report->dlist_nodes.lock);

	vin_info("diag_report_destory done\n");
	return RET_OK;
}
