//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file gpio.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_diag_gpio"
#define CAM_DIAG_DBG	(0x19U)

#include "hb_camsys_osal.h"
#include "legacy/camera_legacy.h"
#include "diag/mon/gpio.h"

static int32_t time_cost_us(struct timespec *start, struct timespec *end)
{
	int32_t time_us = -1;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	time_us = (int32_t)((end->tv_sec * 1000000 + end->tv_nsec / 1000) -
		(start->tv_sec * 1000000 + start->tv_nsec / 1000));
	return time_us;
}

static void diag_gpio_close(cam_diag_mon_s *mon_gpio)
{
	struct list_node *node, *node_next;
	diag_node_info_t *dnode;
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		if (dnode->diag_info.t.gpio.gpio_fd > 0) {
			mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index,
					dnode->diag_info.t.gpio.gpio_fd);
		}
		dnode->diag_info.t.gpio.gpio_fd = -1;
		if (node_next == NULL) {
			break;
		}
	}
	return;
}

static int32_t diag_gpio_open(cam_diag_mon_s *mon_gpio)
{
	struct list_node *node, *node_next;
	diag_node_info_t *dnode;
	int32_t mon_fd;
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	pthread_mutex_lock(&dlist_nodes->list_lock);
	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		if (dnode->diag_info.t.gpio.gpio_fd > 0)
			continue;
		dnode->diag_info.t.gpio.gpio_fd = -1;
		mon_fd = mon_open_gpio_file((int32_t)dnode->diag_info.t.gpio.gpio_index,
				(int32_t)dnode->diag_info.t.gpio.gpio_type);
		if (mon_fd < 0) {
			vin_err("diag_id 0x%x failed\n", dnode->diag_id);
			diag_gpio_close(mon_gpio);
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			return -HBN_STATUS_CAM_GPIO_OP_ERROR;
		}
		dnode->diag_info.t.gpio.gpio_fd = mon_fd;
		if (node_next == NULL) {
			break;
		}
	}
	pthread_mutex_unlock(&dlist_nodes->list_lock);
	return RET_OK;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void *gpio_polling_thread(void *gpio_head)
{
	int32_t fault = 0;
	int32_t sleep_us;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	struct cam_diag_mon *mon_gpio = (struct cam_diag_mon *)gpio_head;
	struct list_node *node, *node_next;
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	diag_node_info_t *dnode;
	struct timespec begin, end, enter;
	uint32_t init, start;
	int32_t ret;
	int32_t clear_flag = 0;

	vin_info("gpio polling thread starting!\n");
	mon_gpio->thread_running = 1;

	while (mon_gpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		if (diag_list_empty(&dlist_nodes->dlist)) {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			if (mon_gpio->mgr->diag_run == DIAG_JUDGE_CAM_INIT_DONE) {
				vin_info("gpio list is empty\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto gpio_exit;
			}
		} else {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			break;
		}
		usleep(10*1000);
	}

	camera_prctl_setname(MON_GPIO_TH);

	clock_gettime(CLOCK_MONOTONIC_RAW, &enter);
	mon_pre_read_gpio_sublist(mon_gpio);
	while (mon_gpio->mgr->diag_run) {
		mon_gpio->mon_run = 1;
		ret = diag_gpio_open(mon_gpio);
		if (ret < 0) {
			vin_err("diag_gpio_open failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto gpio_exit;
		}
		cam_diag_get_snr_status(&init, &start);
		clock_gettime(CLOCK_MONOTONIC_RAW, &begin);
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *)node;
			// already be in report list
			if (dnode->node_report_next != NULL) {
				continue;
			}
			dnode->diag_info.t.gpio.gpio_value = mon_gpio_soft_filter(0, dnode);
			vin_dbg("gpio %d status is %d\n",
					dnode->diag_info.t.gpio.gpio_index,
					dnode->diag_info.t.gpio.gpio_value);
			fault = mon_node_fault_judging(dnode);
			if (((dnode->diag_flag & DIAG_MON_DELAY) != 0u) &&
				(uint32_t)time_cost_us(&enter, &begin) > MON_WAIT_TIME_US) {
				mon_pre_read_dnode(dnode);
				dnode->diag_flag &= (~DIAG_MON_DELAY);
				vin_dbg("diag_id 0x%x mon_delay_ready\n", dnode->diag_id);
			}
			// DIAG_MON_DELAY node need wait for stream stability
			if ((dnode->diag_flag & DIAG_MON_DELAY) == 0u) {
				if ((uint32_t)fault != dnode->diag_status) {
					if ((fault == 0) && (DIAG_DEVTYPE(dnode->diag_id) != (uint32_t)CAM_TXS) &&
						(DIAG_SUBTYPE(dnode->diag_id) == (uint32_t)DES_UNLOCK)) {
						vin_dbg("there is ok but status changed, so clear all sub node status\n");
						clear_flag = 1;
					} else {
						clear_flag = 0;
					}
					mon_report_status_changed(
						&mon_gpio->mgr->cam_diag_report,
						dnode, fault);
					mon_handle_diag_sub_list(
						&mon_gpio->mgr->cam_diag_report,
						dnode->diag_sub_list,
						init, start, clear_flag);
				}
				// clear fault
				if (fault != 0 && dnode->fault_clear != NULL) {
					dnode->fault_clear(dnode);
				}
			}
			if (node_next == NULL) {
				break;
			}
		}
		pthread_mutex_unlock(&dlist_nodes->list_lock);
		clock_gettime(CLOCK_MONOTONIC_RAW, &end);
		sleep_us = mon_gpio->mgr->diag_polling_ms*1000 - time_cost_us(&begin, &end);
		vin_dbg("time_cost_us %d, sleep %d us\n",
			time_cost_us(&begin, &end), sleep_us);
		if (sleep_us > 0) {
			usleep((uint32_t)sleep_us);
		}
	}
gpio_exit:
	mon_gpio->mon_run = 0;
	vin_info("gpio polling exit\n");
	pthread_exit(NULL);
}


void diag_gpio_create(cam_diag_mon_s *gpio)
{
	diag_init_list_head(&gpio->dlist_nodes.dlist);
	pthread_mutex_init(&gpio->dlist_nodes.list_lock, NULL);
}

void diag_gpio_destroy(cam_diag_mon_s *gpio)
{
	pthread_mutex_destroy(&gpio->dlist_nodes.list_lock);
}

int32_t diag_gpio_init(cam_diag_mon_s *gpio)
{
	int32_t ret;

	gpio->mon_type = (int32_t)CAM_DIAG_GPIO;

	ret = pthread_create(&gpio->thread_id, NULL,
			gpio_polling_thread, gpio);
	if (ret != 0) {
		vin_err("pthread_create mon_gpio failed\n");
		return ret;
	}
	ret = pthread_create(&gpio->sub_thid, NULL,
			mon_sub_list_thread, gpio);
	if (ret != 0) {
		vin_err("pthread_create mon_gpio failed\n");
		return ret;
	}
	return RET_OK;
}

void diag_gpio_deinit(cam_diag_mon_s *gpio)
{
	if (gpio->thread_running) {
		pthread_join(gpio->thread_id, NULL);
		gpio->thread_running = 0;
	}
	if (gpio->sub_thread_running) {
		pthread_join(gpio->sub_thid, NULL);
		gpio->sub_thread_running = 0;
	}
}
