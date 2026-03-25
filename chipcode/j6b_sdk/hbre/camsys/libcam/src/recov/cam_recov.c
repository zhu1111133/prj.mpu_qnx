//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file cam_recov.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_recov"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <pthread.h>
#include <semaphore.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include <sys/epoll.h>
#include <poll.h>
#include <stdbool.h>
#include <fcntl.h>

#if 0
#include "../inc/vin_log.h"
#include "../inc/cam_common.h"
#include "../inc/cam_recov.h"
#include "./report/report.h"
#else
#include "hb_camera_error.h"
#include "legacy/camera_legacy.h"
#include "cam_runtime.h"
#include "cam_recov.h"

#include "diag/report/report.h"
#endif

static cam_recov_mgr_t *g_cam_recov_mgr;

static int32_t recov_link_up(int32_t port, struct timespec *queue_tv);
static int32_t recov_link_down(int32_t port, struct timespec *queue_tv);

static int32_t recov_get_work_by_port(int32_t port)
{
#if 0
	board_info_t *g_bcfg = get_board_cfg();
	int32_t get = -1;

	if (g_bcfg && (port < g_bcfg->port_number) &&
		((g_bcfg->port_mask == 0) || (g_bcfg->port_mask & (0x1 << port)) != 0)) {
		get = g_bcfg->sensor_info[port].bus_num;
	}
	return get;
#else
	sensor_info_t *sen_if = NULL;
	int32_t ret, good = 0;

	ret = camera_run_cam_get(port, &good, NULL, &sen_if, NULL);
	if ((ret == 0) && (good != 0) && (sen_if != NULL))
		return (int32_t)sen_if->bus_num;
	else
		return -HBN_STATUS_CAM_NOT_BINDED;
#endif
}

static int32_t recov_time_cost_ms(struct timespec *start, struct timespec *end)
{
	int time_ms = -1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	time_ms = (int64_t)(((end->tv_sec * (int64_t)CAMERA_TIME_CAL_UNIT_S2MS) + (end->tv_nsec / (int64_t)CAMERA_TIME_CAL_UNIT_MS2NS)) -
				((start->tv_sec * (int64_t)CAMERA_TIME_CAL_UNIT_S2MS) + (start->tv_nsec / (int64_t)CAMERA_TIME_CAL_UNIT_MS2NS)));

	return time_ms;
}

static void recov_put(recov_node_info_t *node, recov_list_t *list)
{
	node->next = NULL;

	pthread_mutex_lock(&list->lock);
	if (list->tail == NULL) {
		list->head = node;
		list->tail = node;
	} else {
		list->tail->next = node;
		list->tail = node;
	}
	list->count++;
	pthread_mutex_unlock(&list->lock);
}

static recov_node_info_t* recov_get(recov_list_t *list)
{
	recov_node_info_t *get = NULL;

	pthread_mutex_lock(&list->lock);
	if (list->head != NULL) {
		get = list->head;
		list->head = get->next;
		if (list->head == NULL)
			list->tail = NULL;
		list->count--;
	}
	pthread_mutex_unlock(&list->lock);

	return get;
}

static void recov_idle_set(recov_node_info_t *node, recov_node_pool_t *pool)
{
	pool->port_idle_mask |= ((uint32_t)0x1u << node->port);
}

static void recov_idle_clr(recov_node_info_t *node, recov_node_pool_t *pool)
{
	pool->port_idle_mask &= ~((uint32_t)0x1u << node->port);
}

static int32_t recov_idle_is(uint32_t port, recov_node_pool_t *pool)
{
	return ((pool->port_idle_mask & ((uint32_t)0x1u << port)) != 0u ) ? 1 : 0;
}

static int32_t cam_recov_do(recov_node_info_t *rnode, int32_t retry)
{
	int32_t ret;

	if (rnode == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;

	if (rnode->recov_enable == 0u) {
		vin_err("port %d recov disabled\n", rnode->port);
		return -HBN_STATUS_CAM_NOT_SUPPORT;
	}

	if (rnode->link_status != (uint32_t)CAM_RECOV_LINK_UP) {
		vin_err("port %d link status %d error\n", rnode->port, rnode->link_status);
		return -HBN_STATUS_CAM_NOT_PERM;
	}

	pthread_mutex_lock(&rnode->lock);
	if (rnode->recov_status == 1u) {
		vin_err("port %d has recov done\n", rnode->port);
		pthread_mutex_unlock(&rnode->lock);
		return RET_OK;
	}
	// recov do.
	vin_info("port %d recov ...\n", rnode->port);
	ret = hb_vin_reset((int32_t)rnode->port);
	if (ret == 0) {
		clock_gettime(CLOCK_MONOTONIC_RAW, &rnode->recov_tv);
		rnode->recov_status = 1u;
		vin_info("port %d recov %dms done\n", rnode->port,
			recov_time_cost_ms(&rnode->up_tv, &rnode->recov_tv));
	} else {
		rnode->recov_count++;
		if ((retry >= 0) && (rnode->recov_count > (uint32_t)retry)) {
			vin_err("port %d recov failed\n", rnode->port);
		} else {
			vin_warn("port %d recov retry %d\n",
				rnode->port, rnode->recov_count);
			ret = (int32_t)rnode->recov_count;
		}
	}
	pthread_mutex_unlock(&rnode->lock);

	return ret;
}

static bool cam_recov_queue_is_full(queue_manage_work_t *work)
{
	return (((work->add_idx + 1) % CAM_DIAG_STATUS_NUM) == (work->used_idx));
}

static bool cam_recov_queue_is_empty(queue_manage_work_t *work)
{
	return ((work->add_idx) == (work->used_idx));
}

static void *cam_queue_manage_thread(void *queue_manage_work)
{
	int32_t link_status = 0;
	int32_t port = 0;
	struct timespec queue_tv;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	queue_manage_work_t *work = (queue_manage_work_t *)queue_manage_work;
	cam_recov_mgr_t *mgr = work->mgr;
	int32_t ret;
	char tname[32];
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	int32_t workbit = (int32_t)((uint32_t)0x1u << (uint32_t)work->work_id);

	vin_info("enter queue manage work%d: 0x%x\n", work->work_id, work->port_mask);
	work->thread_running = 1;
	(void)snprintf(tname, sizeof(tname), "recov_q:bus%d", work->work_id);
	camera_prctl_setname(tname);

	while (((uint32_t)mgr->queue_manage_run & (uint32_t)workbit) != 0u) {
		sem_wait(&work->queue_sem);
		pthread_mutex_lock(&work->lock);
		while (!cam_recov_queue_is_empty(work)) {
			//Determines whether the queue is empty
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			link_status = work->list[work->used_idx].link_status;
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			port = work->list[work->used_idx].port;
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			queue_tv = work->list[work->used_idx].enqeue_tv;
			work->used_idx = (work->used_idx + 1) % CAM_DIAG_STATUS_NUM;
			pthread_mutex_unlock(&work->lock);

			if (link_status == 0) {
				ret = recov_link_up((int32_t)port, &queue_tv);
			}else{
				ret = recov_link_down((int32_t)port, &queue_tv);
			}
			if (ret < 0) {
				vin_err("port %d notify link %s failed  ret %d\n", port, (link_status != 0) ? "down" : "up", ret);
			}
			pthread_mutex_lock(&work->lock);
		}
		pthread_mutex_unlock(&work->lock);
	}

	vin_info("leave queue manage work%d: 0x%x\n", work->work_id, work->port_mask);
	pthread_exit(NULL);
}

static void *cam_recov_thread(void *recov_work)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	recov_work_t *work = (recov_work_t *)recov_work;
	cam_recov_mgr_t *mgr = work->mgr;
	recov_list_t *list = &work->list;
	recov_node_info_t *rnode = NULL;
	int32_t ret;
	char tname[32];
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	int32_t workbit = (int32_t)((uint32_t)0x1u << (uint32_t)work->work_id);

	vin_info("enter work%d: 0x%x\n", work->work_id, work->port_mask);
	work->thread_running = 1;
	snprintf(tname, sizeof(tname), "recov:bus%d", work->work_id);
	camera_prctl_setname(tname);
	while (((uint32_t)mgr->recov_run & (uint32_t)workbit) != 0u) {
		sem_wait(&work->recov_sem);

		rnode = recov_get(list);
		vin_dbg("work%d sem up %d\n", work->work_id, (rnode != NULL) ? rnode->port : (uint32_t)-1);
		while (rnode != NULL) {
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
			if (((uint32_t)work->port_mask & (uint32_t)(0x1u << rnode->port)) == 0u) {
				vin_warn("cam recov port %d not match work%d, drop\n",
					rnode->port, work->work_id);
				/* set as idle */
				recov_idle_set(rnode, &mgr->pool);
			} else {
				ret = cam_recov_do(rnode, mgr->recov_retry);
				if (ret > 0) {
					/* put back if need retry */
					recov_put(rnode, list);
#if CAM_RECOV_RETRY_INTER_EN
					/* sleep if retry to many */
					if ((ret % CAM_RECOV_RETRY_INTER_CNT) == 0)
						usleep(CAM_RECOV_RETRY_INTER_SLEEP_MS * 1000);
#endif
				} else {
					/* set as idle */
					recov_idle_set(rnode, &mgr->pool);
				}
			}
			rnode = recov_get(list);
		}
	}
	vin_info("leave work%d: 0x%x\n", work->work_id, work->port_mask);
	pthread_exit(NULL);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera recovery function setup for camera
 *
 * @param[in] cam: camera handle struct
 *
 * @return 0:Success, <0:Failure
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t cam_recov_init(void)
{
	recov_node_pool_t *rpool;
	recov_node_info_t *rnode;
	queue_manage_work_t *queue_manage_work;
	recov_work_t *work;
	int32_t i, workid, ret;
	int32_t bit, init_mask = 0, work_mask = 0, queue_work_mask = 0;
	camera_global_config_t *gcfg = camera_g_cfg();

	if (gcfg->recov_enable == 0u) {
		vin_info("cam recov not enable, ignore\n");
		return RET_OK;
	}

	if (camera_run_cam_get_good_mask() == 0U)
		return RET_OK;
	g_cam_recov_mgr = camera_g_recov();
	pthread_mutex_lock(&g_cam_recov_mgr->lock);
	g_cam_recov_mgr->recov_enable = gcfg->recov_enable;
	g_cam_recov_mgr->recov_timeout = (gcfg->recov_timeout == 0) ?
		CAM_RECOV_DEFAULT_TIMEOUT_MS : gcfg->recov_timeout;
	g_cam_recov_mgr->recov_retry = (gcfg->recov_retry == 0) ?
		CAM_RECOV_DEFAULT_RETRY_COUNT : gcfg->recov_retry;
	if (g_cam_recov_mgr->recov_inited == 0) {
		vin_info("recov init: %d ms %d retry\n",
			g_cam_recov_mgr->recov_timeout, g_cam_recov_mgr->recov_retry);

		memset(&g_cam_recov_mgr->pool, 0, sizeof(g_cam_recov_mgr->pool));
		memset(g_cam_recov_mgr->work, 0, sizeof(g_cam_recov_mgr->work));
		memset(g_cam_recov_mgr->queue_work, 0, sizeof(g_cam_recov_mgr->queue_work));
	}
	rpool = &g_cam_recov_mgr->pool;
	/* init valid node of pool */
	for (i = 0; i < (int32_t)CAM_MAX_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)(0x1u << (uint32_t)i);
		if (((uint32_t)g_cam_recov_mgr->recov_inited & (uint32_t)bit) != 0u)
			continue;
		workid = recov_get_work_by_port(i);
		if (workid >= 0) {
			/* init node of valid port */
			rnode = &rpool->nodes[i];
			rnode->port = (uint32_t)i;
			pthread_mutex_init(&rnode->lock, NULL);
			/* init as idle */
			recov_idle_set(rnode, &g_cam_recov_mgr->pool);
			/* mask work of node */
			queue_manage_work =  &g_cam_recov_mgr->queue_work[workid];
			work = &g_cam_recov_mgr->work[workid];
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			queue_manage_work->port_mask |= bit;
			work->port_mask |= bit;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			init_mask |= bit;
		}
	}
	/* ready to run work */
	/* init work masked by port */
	for (i = 0; i < (int32_t)CAM_IIC_BUS_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)(0x1u << (uint32_t)i);
		queue_manage_work = &g_cam_recov_mgr->queue_work[i];
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		if ((queue_manage_work->thread_id == 0U) && (queue_manage_work->port_mask != 0)) {
			queue_manage_work->work_id = i;
			queue_manage_work->mgr = g_cam_recov_mgr;
			queue_manage_work->add_idx = 0;
			queue_manage_work->used_idx = 0;
			sem_init(&queue_manage_work->queue_sem, 0, 0);
			pthread_mutex_init(&queue_manage_work->lock, NULL);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			g_cam_recov_mgr->queue_manage_run |= bit;
			ret = pthread_create(&queue_manage_work->thread_id, NULL, cam_queue_manage_thread, queue_manage_work);
			if (ret < 0) {
				vin_err("queue_manage_work %d thread creat error %d\n", queue_manage_work->work_id, ret);
				pthread_mutex_destroy(&queue_manage_work->lock);
				sem_destroy(&queue_manage_work->queue_sem);
				queue_manage_work->port_mask = 0;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto init_err_pre;
			}
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			queue_work_mask |= bit;
		}
		work = &g_cam_recov_mgr->work[i];
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		if ((work->thread_id == 0U) && (work->port_mask != 0)) {
			work->work_id = i;
			work->mgr = g_cam_recov_mgr;
			sem_init(&work->recov_sem, 0, 0);
			pthread_mutex_init(&work->list.lock, NULL);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			g_cam_recov_mgr->recov_run |= bit;
			ret = pthread_create(&work->thread_id, NULL, cam_recov_thread, work);
			if (ret < 0) {
				vin_err("work%d thread creat error %d\n", work->work_id, ret);
				pthread_mutex_destroy(&work->list.lock);
				sem_destroy(&work->recov_sem);
				work->port_mask = 0;
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto init_err;
			}
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			work_mask |= bit;
		}
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
	g_cam_recov_mgr->recov_inited |= init_mask;
	vin_dbg("recov init 0x%x queue manage work 0x%x work 0x%x done\n",
		g_cam_recov_mgr->recov_inited, g_cam_recov_mgr->queue_manage_run, g_cam_recov_mgr->recov_run);
	pthread_mutex_unlock(&g_cam_recov_mgr->lock);

	return RET_OK;

init_err:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
	g_cam_recov_mgr->recov_run &= ~work_mask;
	for (i = 0; i < (int32_t)CAM_IIC_BUS_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)(0x1u << (uint32_t)i);
		if (((uint32_t)work_mask & (uint32_t)bit) == 0u)
			continue;
		work = &g_cam_recov_mgr->work[i];
		if ((work->port_mask != 0) && (work->thread_running != 0)) {
			sem_post(&work->recov_sem);
			pthread_join(work->thread_id, NULL);
			work->thread_running = 0;
		}
		pthread_mutex_destroy(&work->list.lock);
		sem_destroy(&work->recov_sem);
		work->port_mask = 0;
	}
init_err_pre:
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
	g_cam_recov_mgr->queue_manage_run &= ~queue_work_mask;
	for (i = 0; i < (int32_t)CAM_IIC_BUS_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)(0x1u << (uint32_t)i);
		if (((uint32_t)queue_work_mask & (uint32_t)bit) == 0u)
			continue;
		queue_manage_work = &g_cam_recov_mgr->queue_work[i];
		if ((queue_manage_work->port_mask != 0) && (queue_manage_work->thread_running != 0)) {
			sem_post(&queue_manage_work->queue_sem);
			pthread_join(queue_manage_work->thread_id, NULL);
			queue_manage_work->thread_running = 0;
		}
		pthread_mutex_destroy(&queue_manage_work->lock);
		sem_destroy(&queue_manage_work->queue_sem);
		queue_manage_work->port_mask = 0;
	}

	for (i = 0; i < (int32_t)CAM_MAX_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)(0x1u << (uint32_t)i);
		if (((uint32_t)init_mask & (uint32_t)bit) == 0u)
			continue;
		/* deinit node of valid port */
		rnode = &rpool->nodes[i];
		pthread_mutex_destroy(&rnode->lock);
		/* clear idle */
		recov_idle_clr(rnode, &g_cam_recov_mgr->pool);
	}
	pthread_mutex_unlock(&g_cam_recov_mgr->lock);
	return -HBN_STATUS_CAM_NOT_INITIALIZED;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera recovery function setup for camera
 *
 * @param[in] cam: camera handle struct
 *
 * @return 0:Success, <0:Failure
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
int32_t cam_recov_deinit(void)
{
	recov_node_info_t *rnode;
	queue_manage_work_t *queue_manage_work;
	recov_work_t *work;
	int32_t i, workid;
	int32_t bit, port_valid = 0, work_valid = 0;
	int32_t port_deinit, work_deinit, queue_work_deinit;
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;

	if (mgr== NULL) {
		return RET_OK;
	}

	pthread_mutex_lock(&mgr->lock);
	for (i = 0; i < (int32_t)CAM_MAX_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)(0x1u << (uint32_t)i);
		workid = recov_get_work_by_port(i);
		if (workid >= 0) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			port_valid |= bit;
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
			work_valid |= ((uint32_t)0x1u << (uint32_t)workid);
		}
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	port_deinit = mgr->recov_inited & (~port_valid);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	queue_work_deinit =  mgr->queue_manage_run & (~work_valid);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	mgr->queue_manage_run &= ~queue_work_deinit;
	for (i = 0; i < (int32_t)CAM_IIC_BUS_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)((uint32_t)0x1u << (uint32_t)i);
		queue_manage_work = &mgr->queue_work[i];
		if (((uint32_t)queue_work_deinit & (uint32_t)bit) == 0u) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			queue_manage_work->port_mask &= ~port_deinit;
			continue;
		}
		if ((queue_manage_work->port_mask != 0) && (queue_manage_work->thread_running != 0)) {
			sem_post(&queue_manage_work->queue_sem);
			pthread_join(queue_manage_work->thread_id, NULL);
			queue_manage_work->thread_running = 0;
		}
		pthread_mutex_destroy(&queue_manage_work->lock);
		sem_destroy(&queue_manage_work->queue_sem);
		queue_manage_work->port_mask = 0;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	work_deinit = mgr->recov_run & (~work_valid);
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	mgr->recov_run &= ~work_deinit;
	for (i = 0; i < (int32_t)CAM_IIC_BUS_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)((uint32_t)0x1u << (uint32_t)i);
		work = &mgr->work[i];
		if (((uint32_t)work_deinit & (uint32_t)bit) == 0u) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			work->port_mask &= ~port_deinit;
			continue;
		}
		if ((work->port_mask != 0) && (work->thread_running != 0)) {
			sem_post(&work->recov_sem);
			pthread_join(work->thread_id, NULL);
			work->thread_running = 0;
		}
		pthread_mutex_destroy(&work->list.lock);
		sem_destroy(&work->recov_sem);
		work->port_mask = 0;
	}

	for (i = 0; i < (int32_t)CAM_MAX_NUM; i++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		bit = (int32_t)((uint32_t)0x1u << (uint32_t)i);
		if (((uint32_t)port_deinit & (uint32_t)bit) == 0u)
			continue;
		/* deinit node of valid port */
		rnode = &mgr->pool.nodes[i];
		pthread_mutex_destroy(&rnode->lock);
		/* clear idle */
		recov_idle_clr(rnode, &mgr->pool);
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	mgr->recov_inited &= ~port_deinit;

	vin_dbg("recov deinit 0x%x work 0x%x done\n",
		mgr->recov_inited, mgr->recov_run);
	if (mgr->recov_inited == 0)
		g_cam_recov_mgr = NULL;
	pthread_mutex_unlock(&mgr->lock);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief enable camera recovery function for camera
 *
 * @param[in] cam: camera handle struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t cam_recov_enable(int32_t port)
{
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;
	recov_node_info_t *rnode;
	struct timespec zero_tv = {0};

	if ((mgr == NULL) || (mgr->recov_inited == 0) || (mgr->recov_run == 0))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	if (recov_get_work_by_port(port) < 0)
		return -HBN_STATUS_CAM_NOT_PERM;

	vin_info("port %d recov enable\n", port);
	rnode = &mgr->pool.nodes[port];
	pthread_mutex_lock(&rnode->lock);
	clock_gettime(CLOCK_MONOTONIC_RAW, &rnode->enable_tv);
	if (recov_time_cost_ms(&zero_tv, &rnode->up_tv) == 0) {
		/* init link up time if enable first time */
		rnode->up_tv = rnode->enable_tv;
		rnode->link_status = CAM_RECOV_LINK_DEFAULT;
	}
	rnode->recov_enable = 1;
	pthread_mutex_unlock(&rnode->lock);

	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief disable camera recovery function for camera
 *
 * @param[in] cam: camera handle struct
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t cam_recov_disable(int32_t port)
{
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;
	recov_node_info_t *rnode;

	if ((mgr == NULL) || (mgr->recov_inited == 0) || (mgr->recov_run == 0))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	if (recov_get_work_by_port(port) < 0)
		return -HBN_STATUS_CAM_NOT_PERM;

	vin_info("port %d recov disable\n", port);
	rnode = &mgr->pool.nodes[port];
	pthread_mutex_lock(&rnode->lock);
	rnode->recov_enable = 0;
	pthread_mutex_unlock(&rnode->lock);

	return RET_OK;
}

int32_t cam_recov_status(int32_t port, uint32_t *link_status, uint32_t *recoving)
{
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;
	recov_node_info_t *rnode;
	struct timespec cur_tv;
	uint32_t inwork;

	if ((mgr == NULL) || (mgr->recov_inited == 0) || (mgr->recov_run == 0))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	if (recov_get_work_by_port(port) < 0)
		return -HBN_STATUS_CAM_NOT_PERM;

	rnode = &mgr->pool.nodes[port];
	if (link_status != NULL) {
		*link_status = (rnode->link_status == (uint32_t)CAM_RECOV_LINK_DOWN) ? 0U : 1U;
	}
	if (recoving == NULL)
		return RET_OK;

	if (rnode->recov_enable == 0u) {
		inwork = 0U;
	} else if (0 == recov_idle_is((uint32_t)port, &mgr->pool)) {
		inwork = 1U;
	} else {
		inwork = 0U;
		if (rnode->link_status == (uint32_t)CAM_RECOV_LINK_DOWN) {
			clock_gettime(CLOCK_MONOTONIC_RAW, &cur_tv);
			if ((mgr->recov_timeout < 0) ||
				(recov_time_cost_ms(&rnode->down_tv, &cur_tv) <= mgr->recov_timeout)) {
				inwork = 1U;
			}
		}
	}
	*recoving = inwork;

	return RET_OK;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t recov_link_up(int32_t port, struct timespec *queue_tv)
{
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;
	recov_node_pool_t *pool;
	recov_node_info_t *rnode;
	recov_work_t *work;
	struct timespec up_tv;
	int32_t workid, timeup;

	if ((mgr == NULL) || (mgr->recov_inited == 0) || (mgr->recov_run == 0))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	workid = recov_get_work_by_port(port);
	if (workid < 0)
		return -HBN_STATUS_CAM_NOT_PERM;

	pool = &mgr->pool;
	rnode = &pool->nodes[port];
	work = &mgr->work[workid];
	up_tv = *queue_tv;
	pthread_mutex_lock(&rnode->lock);
	if (rnode->recov_enable == 0u || (recov_time_cost_ms(&rnode->enable_tv, &up_tv) < CAM_RECOV_ENABLE_IGNORE_MS)) {
		pthread_mutex_unlock(&rnode->lock);
		return RET_OK;
	}

	if ((rnode->recov_status == 1u) && (rnode->link_status == (uint32_t)CAM_RECOV_LINK_DOWN_IGNORE)) {
		/* ignore link up after link down of recov operation */
		vin_info("port %d link %dms up update\n", port,
			recov_time_cost_ms(&rnode->recov_tv, &up_tv));
		rnode->link_status = CAM_RECOV_LINK_UP_IGNORE;
		/* but updata up time */
		memcpy(&rnode->up_tv, &up_tv, sizeof(up_tv));
		pthread_mutex_unlock(&rnode->lock);
		return RET_OK;
	}

	timeup = recov_time_cost_ms(&rnode->down_tv, &up_tv);
	if ((mgr->recov_timeout > 0) && (timeup > mgr->recov_timeout)) {
		rnode->link_status = CAM_RECOV_LINK_UP_TIMEOUT;
		memcpy(&rnode->up_tv, &up_tv, sizeof(up_tv));
		vin_info("port %d link %dms up timeout\n", port, timeup);
		pthread_mutex_unlock(&rnode->lock);
		return -HBN_STATUS_CAM_TIMEOUT;
	}

	if (0 != recov_idle_is((uint32_t)port, pool)) {
		rnode->link_status = CAM_RECOV_LINK_UP;
		rnode->recov_status = 0;
		rnode->recov_count = 0;
		memcpy(&rnode->up_tv, &up_tv, sizeof(up_tv));
		pthread_mutex_unlock(&rnode->lock);
		vin_info("port %d link %dms up\n", port,
			recov_time_cost_ms(&rnode->down_tv, &rnode->up_tv));

		recov_put(rnode, &work->list);
		/* clr idle as recov */
		recov_idle_clr(rnode, pool);
		sem_post(&work->recov_sem);
	} else {
		memcpy(&rnode->up_tv, &up_tv, sizeof(up_tv));
		vin_info("port %d link %dms up again\n", port,
			recov_time_cost_ms(&rnode->down_tv, &rnode->up_tv));
		pthread_mutex_unlock(&rnode->lock);
	}
	return RET_OK;
}

static int32_t recov_link_down(int32_t port, struct timespec *queue_tv)
{
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;
	recov_node_info_t *rnode;
	recov_node_pool_t *pool;
	struct timespec down_tv;
	int32_t workid, timedown;

	if ((mgr == NULL) || (mgr->recov_inited == 0) || (mgr->recov_run == 0))
		return -HBN_STATUS_CAM_INVALID_PARAMETER;

	workid = recov_get_work_by_port(port);
	if (workid < 0)
		return -HBN_STATUS_CAM_NOT_PERM;

	pool = &mgr->pool;
	rnode = &mgr->pool.nodes[port];
	down_tv = *queue_tv;
	pthread_mutex_lock(&rnode->lock);
	if (rnode->recov_enable == 0u || (recov_time_cost_ms(&rnode->enable_tv, &down_tv) < CAM_RECOV_ENABLE_IGNORE_MS)) {
		pthread_mutex_unlock(&rnode->lock);
		return RET_OK;
	}

	if ((rnode->recov_status == 1u)) {
		timedown = recov_time_cost_ms(&rnode->recov_tv, &down_tv);
		if (timedown < 0) {
			/* ignore link down when recoving operation */
			vin_info("port %d link %dms down ignore\n", port, timedown);
			rnode->link_status = CAM_RECOV_LINK_DOWN_IGNORE;
			pthread_mutex_unlock(&rnode->lock);
			return RET_OK;
		}
	}
	memcpy(&rnode->down_tv, &down_tv, sizeof(down_tv));
	if (0 != recov_idle_is((uint32_t)port, pool)) {
		vin_info("port %d link %dms down\n", port,
		recov_time_cost_ms(&rnode->up_tv, &rnode->down_tv));
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		(void)camera_run_state_clear(rnode->port);
		rnode->link_status = CAM_RECOV_LINK_DOWN;
	} else {
		/* ignore link down when wait recov operation */
		vin_info("port %d link %dms down in recov queue ignore\n", port,
					recov_time_cost_ms(&rnode->up_tv, &rnode->down_tv));
	}
	pthread_mutex_unlock(&rnode->lock);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera link status notify to recovery manager
 *
 * @param[in] port_mask: port index valid mask
 * @param[in] link_status: 0-link down, 1-link up
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
void cam_recov_link_notify(uint32_t port_mask, int32_t link_status)
{
	uint32_t mask = port_mask;
	int32_t i = 0;
	cam_recov_mgr_t *mgr = g_cam_recov_mgr;
	queue_manage_work_t *work;
	int32_t workid;
	struct timespec enqeue_tv;

	if ((mgr == NULL) || (mgr->recov_inited == 0) || (mgr->recov_run == 0)) {
		return;
	}
	clock_gettime(CLOCK_MONOTONIC_RAW, &enqeue_tv);
	while (mask != 0U) {
		if ((mask & ((uint32_t)0x1u << (uint32_t)i)) != 0U) {
			workid = recov_get_work_by_port(i);
			if (workid < 0) {
				vin_info("recov port %d get workid %d not binded. \n", i, workid);
				return;
			}

			work = &mgr->queue_work[workid];
			pthread_mutex_lock(&work->lock);
			if (cam_recov_queue_is_full(work)) {
				vin_err("queue is full, port %d push diag status fail.\n", i);
				pthread_mutex_unlock(&work->lock);
				break;
			}
			work->list[work->add_idx].enqeue_tv = enqeue_tv;
			work->list[work->add_idx].port = i;
			work->list[work->add_idx].link_status = link_status;
			work->add_idx = (work->add_idx + 1) % CAM_DIAG_STATUS_NUM;
			pthread_mutex_unlock(&work->lock);
			sem_post(&work->queue_sem);
			mask &= ~((uint32_t)0x1 << (uint32_t)i);
		}
		i++;
	}
}
