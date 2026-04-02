//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file gpioe.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_diag_gpioe"
#define CAM_DIAG_DBG	(0x29U)

#include <stdint.h>
#include <sys/epoll.h>
#include <poll.h>
#include <string.h>
#include <signal.h>
#include <errno.h>

#include "legacy/camera_legacy.h"
#include "diag/mon/gpio.h"

static int32_t time_cost_us(struct timespec *start, struct timespec *end)
{
	int32_t time_us = -1;
	time_us = (int32_t)((end->tv_sec * 1000000 + end->tv_nsec / 1000) -
		(start->tv_sec * 1000000 + start->tv_nsec / 1000));
	return time_us;
}

static int32_t egpio_deinit(struct cam_diag_mon *mon_egpio);

#ifdef __linux__
static int32_t egpio_init(struct cam_diag_mon *mon_egpio, struct epoll_event ev)
{
	int32_t gpio_fd;
	struct list_node *node, *node_next;
	diag_node_info_t *dnode;
	int32_t ret;
	struct diag_mon_list *dlist_nodes = &mon_egpio->dlist_nodes;

	pthread_mutex_lock(&dlist_nodes->list_lock);
	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		if (dnode->diag_info.t.gpio.gpio_fd > 0)
			continue;
		dnode->diag_info.t.gpio.gpio_fd = -1;
		gpio_fd = mon_open_gpio_file((int32_t)dnode->diag_info.t.gpio.gpio_index,
				(int32_t)dnode->diag_info.t.gpio.gpio_type);
		if (gpio_fd < 0) {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			vin_err("open gpio fail\n");
			return -1;
		}
		bzero(&ev, sizeof(struct epoll_event));
		ev.events = (uint32_t)EPOLLPRI;
		ev.data.ptr = node;
		ret = epoll_ctl(mon_egpio->diag_fd, EPOLL_CTL_ADD, gpio_fd, &ev);
		if (ret < 0) {
			vin_err("epoll_ctl() failed\n");
			egpio_deinit(mon_egpio);
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			close(gpio_fd);
			return -1;
		}
		// epoll add sucessfully, assign gpio_fd
		dnode->diag_info.t.gpio.gpio_fd = gpio_fd;
		if (node_next == NULL) {
			break;
		}
	}
	pthread_mutex_unlock(&dlist_nodes->list_lock);

	return RET_OK;
}
#endif

#ifdef __QNX__
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void gpio_irq_callback(void *data)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	struct  gpio_diag_info *gpio = (struct gpio_diag_info *)data;
	(void)pthread_mutex_lock(gpio->irq_lock);
	*gpio->irq_state = 1;
	(void)pthread_cond_signal(gpio->irq_cond);
	(void)pthread_mutex_unlock(gpio->irq_lock);
}
static int32_t gpio_irq_wait_interrupt_timeout(struct cam_diag_mon *mon_egpio, int32_t timeout_ms)
{

	struct timespec tm_abs;
	int32_t ret;
	(void)pthread_mutex_lock(&mon_egpio->gpio_lock);
	if (mon_egpio->gpio_irq) {
		mon_egpio->gpio_irq = 0;
		(void)pthread_mutex_unlock(&mon_egpio->gpio_lock);
		return 0;
	}
	clock_gettime(CLOCK_MONOTONIC, &(tm_abs));
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	(tm_abs).tv_sec += (int64_t)((timeout_ms) / 1000);
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
	(tm_abs).tv_nsec += (int64_t)((timeout_ms) % 1000) * 1000000;
	if ((tm_abs).tv_nsec > 1000000000) {
		(tm_abs).tv_nsec -= 1000000000;
		(tm_abs).tv_sec++;
	}
	ret = pthread_cond_timedwait(&mon_egpio->gpio_cond, &mon_egpio->gpio_lock, &tm_abs);
	if (ret == ETIMEDOUT) {
		if (mon_egpio->gpio_irq == 1u) {
			mon_egpio->gpio_irq = 0u;
			ret = 1;
		} else {
			ret = 0;
		}
	} else if (ret == EOK){
		if (mon_egpio->gpio_irq == 1u) {
			mon_egpio->gpio_irq = 0u;
			ret = 1;
		} else {
			ret = -ERESTART;
		}
	} else {
		ret = -ret;
	}
	(void)pthread_mutex_unlock(&mon_egpio->gpio_lock);
	return ret;
}

static int32_t mon_open_gpio_file_handle(diag_node_info_t *dnode, struct cam_diag_mon *mon_egpio)
{
	dnode->diag_info.t.gpio.gpio_fd = -1;
	dnode->diag_info.t.gpio.irq_lock = &mon_egpio->gpio_lock;
	dnode->diag_info.t.gpio.irq_cond = &mon_egpio->gpio_cond;
	dnode->diag_info.t.gpio.irq_state = &mon_egpio->gpio_irq;
	return mon_open_gpio_file((int32_t)dnode->diag_info.t.gpio.gpio_index,
			(int32_t)dnode->diag_info.t.gpio.gpio_type);
}

static int32_t egpio_init(struct cam_diag_mon *mon_egpio, struct epoll_event ev)
{
	int32_t gpio_fd;
	struct list_node *node, *node_next;
	diag_node_info_t *dnode;
	int32_t ret;
	pthread_condattr_t attr;
	struct diag_mon_list *dlist_nodes = &mon_egpio->dlist_nodes;

	(void)pthread_mutex_init(&mon_egpio->gpio_lock, NULL);
	(void)pthread_condattr_init(&attr);
	(void)pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
	(void)pthread_cond_init(&mon_egpio->gpio_cond, &attr);
	mon_egpio->gpio_irq = 0;
	pthread_mutex_lock(&dlist_nodes->list_lock);
	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		if (dnode->diag_info.t.gpio.gpio_fd > 0)
			continue;

		gpio_fd = mon_open_gpio_file_handle(dnode, mon_egpio);
		if (gpio_fd < 0) {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			vin_err("open gpio fail\n");
			return -1;
		}

        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_05
		ret = gpio_irq_register(dnode->diag_info.t.gpio.gpio_index, IRQF_TRIGGER_BOTHEDGE,
				gpio_irq_callback, (void *)&dnode->diag_info.t.gpio);
		if (ret < 0) {
			vin_err("pthread_create failed\n");
			egpio_deinit(mon_egpio);
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			return ret;
		}
		vin_dbg("gpio %d register irq index %d\n", dnode->diag_info.t.gpio.gpio_index, ret);
		dnode->diag_info.t.gpio.irq_index = (uint8_t)ret;
		dnode->diag_info.t.gpio.gpio_fd = gpio_fd;
		if (node_next == NULL) {
			break;
		}
	}

	pthread_mutex_unlock(&dlist_nodes->list_lock);

	return RET_OK;
}
#endif

static int32_t egpio_deinit(struct cam_diag_mon *mon_egpio)
{
	int32_t gpio_fd;
	struct list_node *node, *node_next;
	diag_node_info_t *dnode;
	struct diag_mon_list *dlist_nodes = &mon_egpio->dlist_nodes;

	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
		if (gpio_fd > 0) {
#if defined __QNX__
			vin_dbg("gpio %d irq %d unregister\n", dnode->diag_info.t.gpio.gpio_index,
							dnode->diag_info.t.gpio.irq_index);
			gpio_irq_unregister(dnode->diag_info.t.gpio.gpio_index,
					dnode->diag_info.t.gpio.irq_index);
			/*In mutil process,QNX don't know when to unexport gpio, todo...*/
#elif defined __linux__
			mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index,
					dnode->diag_info.t.gpio.gpio_fd);
#endif
		}
		dnode->diag_info.t.gpio.gpio_fd = -1;
		if (node_next == NULL) {
			break;
		}
	}
#if defined __linux__
	if (mon_egpio->diag_fd > 0) {
		close(mon_egpio->diag_fd);
		mon_egpio->diag_fd = -1;
	}
#elif defined __QNX__
	(void)pthread_mutex_destroy(&mon_egpio->gpio_lock);
	(void)pthread_cond_destroy(&mon_egpio->gpio_cond);
#endif
	vin_info("done\n");
	return RET_OK;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4.01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7.01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
void gpio_value_record(struct diag_mon_list *dlist_nodes, diag_node_info_t **dnode_arry, uint64_t *gpio_val)
{
	struct list_node *node, *node_next;
	diag_node_info_t *dnode_s;
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3.01
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
	uint32_t index = 0;
	int32_t gpio_data_record = 0;
#ifdef  __linux__
	char buffer[2] = {0};
#endif
	int32_t ret = 0;

	pthread_mutex_lock(&dlist_nodes->list_lock);
	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		if (index >= MON_GPIO_MAX) {
			vin_err("gpio index over MON_GPIO_MAX:%d fail\n", MON_GPIO_MAX);
			break;
		}
		dnode_s = (diag_node_info_t *)node;
		if (dnode_s->diag_info.t.gpio.gpio_fd > 0) {
#if defined __linux__
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			ret = lseek(dnode_s->diag_info.t.gpio.gpio_fd, 0, SEEK_SET);
			if (ret < 0) {
				vin_warn("lseek gpio%d %d ret %d %d\n", dnode_s->diag_info.t.gpio.gpio_index,
														dnode_s->diag_info.t.gpio.gpio_fd, ret, errno);
			} else {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
				ret = read(dnode_s->diag_info.t.gpio.gpio_fd, buffer, sizeof(buffer));
				if (ret < 0) {
					vin_warn("read gpio%d %d ret %d %d\n", dnode_s->diag_info.t.gpio.gpio_index,
														dnode_s->diag_info.t.gpio.gpio_fd, ret, errno);
				} else {
					//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
					gpio_data_record = atoi(buffer);
					vin_dbg("gpio_fd %d: gpio_index %d gpio_value %d \n", dnode_s->diag_info.t.gpio.gpio_fd,
																dnode_s->diag_info.t.gpio.gpio_index, gpio_data_record);
					if (gpio_data_record) {
						//coverity[BAD_SHIFT : SUPPRESS]
						(*gpio_val) = (*gpio_val) | (1UL << index);
					} else {
						//coverity[BAD_SHIFT : SUPPRESS]
						(*gpio_val) = (*gpio_val) & ~(1UL << index);
					}
				}
			}
#elif defined __QNX__
			ret = vin_gpio_get_value(dnode_s->diag_info.t.gpio.gpio_index, (uint32_t *)&gpio_data_record);
			if (ret < 0) {
				vin_warn("read gpio%d %d ret %d %d\n", dnode_s->diag_info.t.gpio.gpio_index,
													dnode_s->diag_info.t.gpio.gpio_fd, ret, errno);
			} else {
				if (gpio_data_record) {
					(*gpio_val) = (*gpio_val) | (1UL << index);
				} else {
					(*gpio_val) = (*gpio_val) & ~(1UL << index);
				}
			}
#endif
		} else {
			//coverity[BAD_SHIFT : SUPPRESS]
			(*gpio_val) = (*gpio_val) & ~(1UL << index);
		}

		dnode_arry[index] = dnode_s;
		index++;
		if (node_next == NULL) {
			break;
		}
	}
	pthread_mutex_unlock(&dlist_nodes->list_lock);
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void *gpioe_epoll_thread(void *egpio_head)
{
	int32_t fault = 0;
	uint32_t init, start;

	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3.01
	int32_t index, ret;
	int32_t nfds = 0;
	diag_node_info_t *dnode;
	struct timespec begin, enter;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	struct cam_diag_mon *mon_egpio = (struct cam_diag_mon *)egpio_head;
	struct diag_mon_list *dlist_nodes = &mon_egpio->dlist_nodes;
#ifdef __linux__
	int32_t node_num;
	struct epoll_event ev_arry[MON_GPIO_MAX];
	int32_t epfd_m;
#endif
	struct epoll_event ev;
	int32_t clear_flag = 0;
	//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9.01
	diag_node_info_t * dnode_arry[MON_GPIO_MAX] = { NULL, };
	uint64_t gpio_value_old = 0;
	uint64_t gpio_value_new = 0;
	uint64_t gpio_change_mask = 0;
	struct list_node *node, *node_next;
	bool first_loop = true;

	mon_egpio->diag_fd = -1;
#ifdef __linux__
	epfd_m = epoll_create(1);
	if (epfd_m < 0) {
		vin_err("create epoll failed \n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto gpioe_exit;
	}
	mon_egpio->diag_fd = epfd_m;
#endif

	vin_info("gpioe polling thread starting!\n");
	mon_egpio->thread_running = 1;

	while (mon_egpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		if (diag_list_empty(&dlist_nodes->dlist)) {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			if (mon_egpio->mgr->diag_run == DIAG_JUDGE_CAM_INIT_DONE) {
				vin_info("gpio list is empty\n");
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto gpioe_exit;
			}
		} else {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			break;
		}
		usleep(10*1000);
	}
	camera_prctl_setname(MON_EGPIO_TH);
	clock_gettime(CLOCK_MONOTONIC_RAW, &enter);
	mon_pre_read_gpio_sublist(mon_egpio);
	while (mon_egpio->mgr->diag_run) {
		mon_egpio->mon_run = 1;
		ret = egpio_init(mon_egpio, ev);
		if (ret < 0) {
			vin_err("egpio_init failed\n");
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto gpioe_exit;
		}
		if (first_loop) {
			gpio_value_record(dlist_nodes, dnode_arry, &gpio_value_old);
			first_loop = false;
		}
#if defined __linux__
		node_num = (int32_t)mon_egpio->dlist_nodes.count;
		nfds = epoll_wait(mon_egpio->diag_fd, ev_arry,
					node_num, GPIO_EPOLL_TIMEOUT);
#elif defined __QNX__
		nfds = (int32_t)gpio_irq_wait_interrupt_timeout(mon_egpio, GPIO_EPOLL_TIMEOUT);
#endif
		cam_diag_get_snr_status(&init, &start);
		clock_gettime(CLOCK_MONOTONIC_RAW, &begin);
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *)node;
			if (((dnode->diag_flag & DIAG_MON_DELAY) != 0u) &&
					(uint32_t)time_cost_us(&enter, &begin) > MON_WAIT_TIME_US) {
					mon_pre_read_dnode(dnode);
					dnode->diag_flag &= (~DIAG_MON_DELAY);
					vin_dbg("diag_id 0x%x mon_delay_ready\n", dnode->diag_id);
			}
			if (node_next == NULL) {
				break;
			}
		}
		pthread_mutex_unlock(&dlist_nodes->list_lock);
		if (nfds < 0) {
#if defined __linux__
			vin_err("epoll_wait faild\n");
#elif defined __QNX__
			vin_warn("gpio wait irq ret %d\n", nfds);
#endif
			continue;
		}

		gpio_value_record(dlist_nodes, dnode_arry, &gpio_value_new);
		gpio_change_mask = gpio_value_old ^ gpio_value_new;
		vin_dbg("gpio_value_new 0x%llx gpio_value_old 0x%llx gpio_change_mask 0x%llx \n",
										gpio_value_new, gpio_value_old, gpio_change_mask);

		if ((gpio_change_mask == 0U) && (nfds == 0)) {
			vin_dbg("epoll gpioe time out\n");
				continue;
		}
		gpio_value_old = gpio_value_new;
		pthread_mutex_lock(&dlist_nodes->list_lock);

		for (index = 0; (uint32_t)index < MON_GPIO_MAX; index++) {
			//coverity[BAD_SHIFT : SUPPRESS]
			if ((gpio_change_mask & (1UL << (uint32_t)index)) == 0U) {
				continue;
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
			dnode = (diag_node_info_t *)dnode_arry[index];
			if (dnode == NULL || dnode->node_report_next != NULL) {
				continue;
			}
			if (((dnode->diag_id == 0U) && (dnode->diag_info.t.gpio.gpio_index == 0U))
				|| (dnode->diag_info.t.gpio.gpio_fd <= 0))
				continue;
			dnode->diag_info.t.gpio.gpio_value =
					mon_gpio_soft_filter(0, dnode);
			vin_info("egpio %d status is %d\n",
				dnode->diag_info.t.gpio.gpio_index,
				dnode->diag_info.t.gpio.gpio_value);
		}
		for (index = 0; (uint32_t)index < MON_GPIO_MAX; index++) {
			//coverity[BAD_SHIFT : SUPPRESS]
			if ((gpio_change_mask & (1UL << (uint32_t)index)) == 0U) {
				continue;
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
			dnode = (diag_node_info_t *)dnode_arry[index];
			if ((dnode == NULL) || (dnode->diag_info.t.gpio.gpio_fd <= 0)) {
				continue;
			}
			fault = mon_node_fault_judging(dnode);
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
						&mon_egpio->mgr->cam_diag_report,
						dnode, fault);
					// gpio no exception and YES lock_pin both traverse the child node here,
					// the other exception child node traversal is done in the sublist thread
					if ((fault == 0) || (DIAG_SUBTYPE(dnode->diag_id) == (uint32_t)DES_UNLOCK)) {
						mon_handle_diag_sub_list(
							&mon_egpio->mgr->cam_diag_report,
							dnode->diag_sub_list,
							init, start, clear_flag);
					}
				}
			}
		}
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
gpioe_exit:
	mon_egpio->mon_run = 0;
	vin_info("gpioe polling exit\n");
	pthread_exit(NULL);
}

void diag_gpioe_create(cam_diag_mon_s *gpioe)
{
	diag_init_list_head(&gpioe->dlist_nodes.dlist);
	pthread_mutex_init(&gpioe->dlist_nodes.list_lock, NULL);
}

void diag_gpioe_destroy(cam_diag_mon_s *gpioe)
{
	pthread_mutex_destroy(&gpioe->dlist_nodes.list_lock);
}

int32_t diag_gpioe_init(cam_diag_mon_s *gpioe)
{
	int32_t ret;
	gpioe->mon_type = (int32_t)CAM_DIAG_EGPIO;
	ret = pthread_create(&gpioe->thread_id, NULL,
				gpioe_epoll_thread, gpioe);
	if (ret != 0) {
		vin_err("pthread_create mon_egpioe failed\n");
	}
	ret = pthread_create(&gpioe->sub_thid, NULL,
				mon_sub_list_thread, gpioe);
	if (ret != 0) {
		vin_err("pthread_create mon_egpioe failed\n");
	}
	vin_info("sub_thid 0x%lx, thread_id 0x%lx\n", (uint64_t)gpioe->sub_thid, (uint64_t)gpioe->thread_id);
	vin_info("done\n");
	return ret;
}

void diag_gpioe_deinit(cam_diag_mon_s *gpioe)
{
	int32_t s;
	vin_info("sub_thid 0x%lx, thread_id 0x%lx\n", (uint64_t)gpioe->sub_thid, (uint64_t)gpioe->thread_id);
#ifdef __QNX__
	egpio_deinit(gpioe);
#endif
	// terminate_epoll
	if (gpioe->diag_fd > 0) {
		close(gpioe->diag_fd);
		gpioe->diag_fd = -1;
		vin_info("terminate_epoll\n");
	}
	if (gpioe->thread_running) {
		s = pthread_join(gpioe->thread_id, NULL);
		if (s != 0) {
			vin_err("diag_gpioe_deinit pthread_join gpioe_epoll_thread failed\n");
		}
		gpioe->thread_running = 0;
	}
	if (gpioe->sub_thread_running) {
		s = pthread_join(gpioe->sub_thid, NULL);
		if (s != 0) {
			vin_err("diag_gpioe_deinit pthread_join gpioe_sublist_thread failed\n");
		}
		gpioe->sub_thread_running = 0;
	}
	if (gpioe->diag_fd > 0) {
		close(gpioe->diag_fd);
		gpioe->diag_fd = -1;
	}
	vin_info("done\n");
}
