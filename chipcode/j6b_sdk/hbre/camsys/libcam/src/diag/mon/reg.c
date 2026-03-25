//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file reg.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_diag_reg"
#define CAM_DIAG_DBG	(0x19U)

#include <netinet/in.h>
#include <sys/types.h>
#include <stdint.h>
#include "legacy/camera_legacy.h"
#include "diag/mon/reg.h"

#define PRELOAD_NODE_MAX	50u
// #define VIRTUAL_IIC_READ

static int32_t time_cost_us(struct timespec *start, struct timespec *end)
{
	int32_t time_us = -1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	time_us = ((end->tv_sec * 1000000 + end->tv_nsec / 1000) -
		(start->tv_sec * 1000000 + start->tv_nsec / 1000));
	return time_us;
}

#ifdef VIRTUAL_IIC_READ
static int vin_i2c_read_block_virt(int bus, int reg_width, int device_addr,  uint32_t reg_addr, char *buffer, uint32_t size)
{
	int32_t i;
	for (i = 0; i < size; i++) {
		buffer[i] = i;
	}
	return RET_OK;
}
#endif

static int32_t reorder_data(uint16_t reg_type, uint8_t *raw, uint8_t len)
{
	if (len == sizeof(uint8_t)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		return *(uint8_t *)raw;
	}
	if (len == sizeof(uint16_t)) {
		if (DIAG_REG_IS_LITTLE_ENDIAN(reg_type)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			return *(uint16_t *)raw;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		return ntohs(*(uint16_t *)raw);
	}
	vin_err("not support len %d\n", len);
	return RET_OK;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static int32_t reg_node_block_read(cam_diag_mon_s *mon_reg, diag_node_info_t *dnode)
{
	diag_node_info_t *next, *cur;
	struct list_node *head = NULL;
	int32_t block_size = 0;
	int32_t offset;
	int32_t j, ret;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
	uint32_t reg_index = 0;
	uint8_t reg_data_buf[PRELOAD_NODE_MAX] = {0};
	uint8_t reg_addr_offset[PRELOAD_NODE_MAX] = {0};
	uint8_t reg_data_size[PRELOAD_NODE_MAX] = {0};
	int32_t reg_value;
	int32_t continue_count = 0;

	head = &mon_reg->dlist_nodes.dlist;
	cur = dnode;
	block_size +=  DIAG_REG_DATA_LEN(cur->diag_info.t.reg.reg_type);
	reg_addr_offset[continue_count] = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	reg_data_size[continue_count] = DIAG_REG_DATA_LEN(cur->diag_info.t.reg.reg_type);
	continue_count++;
	// find nodes with the same address or continue address
	while (cur->dlist_node.next != head &&
	((diag_node_info_t *)cur->dlist_node.next)->fault_judging == NULL) {
		next = (diag_node_info_t *)cur->dlist_node.next;
		if (next->diag_info.t.reg.reg_dev !=
			cur->diag_info.t.reg.reg_dev) {
			break;
		}
		if (continue_count >= (int32_t)PRELOAD_NODE_MAX) {
			vin_warn("continue count is greater than MAX\n");
			break;
		}

		offset = next->diag_info.t.reg.reg_addr -
				cur->diag_info.t.reg.reg_addr;
		if (offset == 0 || offset == DIAG_REG_DATA_LEN(cur->diag_info.t.reg.reg_type)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			reg_addr_offset[continue_count] = offset;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			//coverity[cert_str31_c_violation:SUPPRESS] ## violation reason SYSSW_V_CERTC_str31_03
			reg_data_size[continue_count] = DIAG_REG_DATA_LEN(next->diag_info.t.reg.reg_type);
			block_size += offset;
			continue_count++;
		} else {
			break;
		}
		cur = next;
	}

#ifdef 	VIRTUAL_IIC_READ
	// int vin_i2c_read_block(int bus, int reg_width, int device_addr,  uint32_t reg_addr, char *buffer, uint32_t size)
	ret = vin_i2c_read_block_virt(dnode->diag_info.t.reg.reg_bus,
#else
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	ret = vin_i2c_read_block(dnode->diag_info.t.reg.reg_bus,
#endif
			DIAG_REG_ADDR_LEN(dnode->diag_info.t.reg.reg_type),
			dnode->diag_info.t.reg.reg_dev,
			dnode->diag_info.t.reg.reg_addr,
			(char *)reg_data_buf, block_size);
	if (ret < 0) {
		vin_warn("vin_i2c_read_block %d@0x%02x 0x%x %d ret %d\n", dnode->diag_info.t.reg.reg_bus,
			 dnode->diag_info.t.reg.reg_dev, dnode->diag_info.t.reg.reg_addr, block_size, ret);
		return ret;
	}

	for (j = 0; j < block_size; j++) {
		vin_dbg("reg_data_buf[%d] 0x%x\n", j, reg_data_buf[j]);
	}

	cur = dnode;
	reg_index += reg_addr_offset[0];
	reg_value = reorder_data(cur->diag_info.t.reg.reg_type,
				&reg_data_buf[reg_index], reg_data_size[0]);
	cur->diag_info.t.reg.reg_value = reg_value;

	for (j = 1; j < continue_count; j++) {
		cur = (diag_node_info_t *)cur->dlist_node.next;
		reg_index += reg_addr_offset[j];
		if (reg_addr_offset[j] != 0u) {
			reg_value = reorder_data(cur->diag_info.t.reg.reg_type,
					&reg_data_buf[reg_index], reg_data_size[j]);
		}
		cur->diag_info.t.reg.reg_pvalue = reg_value;
	}

	return ret;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t reg_fault_judging_ad(cam_diag_mon_s *mon_reg, diag_node_info_t *node)
{
	int32_t active, min, max, mask;
	int32_t fault = 0;
	int32_t reg_type, bus, addr, ret, dev, reg_pvalue, reg_val;
	uint32_t init, start;

	if (node->inject_sfault != 0) {
		ret = node->inject_sfault;
		vin_dbg("cam diag test inject inject_sfault %d\n", node->inject_sfault);
		return ret;
	}

	if (node->fault_judging != NULL) {
		fault = node->fault_judging(node);
		if (fault < 0)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			fault = (node->stype_head->diag_status >> DIAG_SUB_ID(node->diag_id)) & DIAG_BIT(0);
		return fault;
	}

	reg_type = (int32_t)node->diag_info.t.reg.reg_type;
	bus = (int32_t)node->diag_info.t.reg.reg_bus;
	addr = (int32_t)node->diag_info.t.reg.reg_addr;
	dev = (int32_t)node->diag_info.t.reg.reg_dev;
	min = (int32_t)node->diag_info.t.reg.reg_min;
	max = (int32_t)node->diag_info.t.reg.reg_max;
	mask = (int32_t)node->diag_info.t.reg.reg_mask;
	active = (int32_t)node->diag_info.t.reg.reg_active;
	reg_pvalue = (int32_t)node->diag_info.t.reg.reg_pvalue;

	// preloaded
	if (reg_pvalue != -1) {
		node->diag_info.t.reg.reg_value = reg_pvalue;
		node->diag_info.t.reg.reg_pvalue = -1;
		vin_dbg("use preload bus %d, reg_dev %d, reg_addr %d, val %d\n",
			node->diag_info.t.reg.reg_bus,
			node->diag_info.t.reg.reg_dev,
			node->diag_info.t.reg.reg_addr,
			reg_pvalue);
	} else {
		ret = reg_node_block_read(mon_reg, node);
		if (ret < 0) {
			vin_warn("i2c read bus %d@0x%02x 0x%x ret %d\n",
					bus, dev, addr, ret);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			return (node->stype_head->diag_status >> DIAG_SUB_ID(node->diag_id)) & DIAG_BIT(0);
		}
	}

	reg_val = node->diag_info.t.reg.reg_value;
	if (DIAG_REGVTYPE((uint32_t)reg_type) == (uint32_t)VALUE_TYPE) {
		fault = ((reg_val < min || reg_val > max) ? 1 : 0);
	} else {
		fault = (((uint32_t)reg_val & (uint32_t)mask) == (uint32_t)active ? 1 : 0);
	}

	if ((DIAG_DEVTYPE(node->diag_id) == (uint32_t)CAM_DES) &&
		(DIAG_SUBTYPE(node->diag_id) == (uint32_t)DES_VID_LOCK) &&
		(fault == 1)) {

			cam_diag_get_snr_status(&init, &start);
			if (mon_node_is_invalid(node, init, start)) {
				fault = 0;
			}
	}

	vin_dbg("diag_id 0x%x, bus 0x%x, dev 0x%x, reg 0x%x, val 0x%x\n",
			node->diag_id, bus, dev, addr, reg_val);

	return fault;
}

static void prev_read_reg(cam_diag_mon_s *mon_reg)
{
	struct list_node *node, *node_n;
	diag_node_info_t *dnode = NULL;
	struct diag_mon_list *dlist_nodes = &mon_reg->dlist_nodes;

	pthread_mutex_lock(&dlist_nodes->list_lock);
	list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		vin_info("index %d bus %d dev 0x%x addr 0x%x diag_id %x stype_head %p dnode %p\n",
			mon_reg->index, dnode->diag_info.t.reg.reg_bus,
			dnode->diag_info.t.reg.reg_dev,
			dnode->diag_info.t.reg.reg_addr,
			dnode->diag_id,
			dnode->stype_head,
			dnode);
		(void)reg_fault_judging_ad(mon_reg, dnode);
		if (node_n == NULL) {
			break;
		}
	}
	pthread_mutex_unlock(&dlist_nodes->list_lock);

	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
static void *reg_polling_thread(void *reg_head)
{
	struct list_node *node, *node_n;
	int32_t fault = 0, status;
	int32_t sleep_us;
	diag_node_info_t *dnode = NULL;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	struct cam_diag_mon *mon_reg = (struct cam_diag_mon *)reg_head;
	struct diag_mon_list *dlist_nodes = &mon_reg->dlist_nodes;
	struct timespec begin, end, enter;
	uint32_t init, start;
	int32_t clear_flag = 0;
	char tname[MON_TH_NAME_LEN];

	vin_info("enter bus %d thread_id %lx\n", mon_reg->index, (uint64_t)mon_reg->thread_id);
	mon_reg->thread_running = 1;
	while (mon_reg->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		if (diag_list_empty(&dlist_nodes->dlist)) {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			if (mon_reg->mgr->diag_run == DIAG_JUDGE_CAM_INIT_DONE) {
				vin_info("bus %d reg list is empty\n", mon_reg->index);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto reg_exit;
			}
		} else {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			break;
		}
		usleep(10*1000);
	}
	if (mon_reg->mgr->diag_run == 0)
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto reg_exit;

	(void)snprintf(tname, sizeof(tname), "%s_bus%d", MON_I2C_TH, mon_reg->index);
	camera_prctl_setname(tname);
	clock_gettime(CLOCK_MONOTONIC_RAW, &enter);
	(void)hb_vin_i2c_init((uint32_t)mon_reg->index);
	// prev read clean status
	prev_read_reg(mon_reg);
	while (mon_reg->mgr->diag_run) {
		// pthread_mutex_lock(&dlist->lock);
		cam_diag_get_snr_status(&init, &start);
		clock_gettime(CLOCK_MONOTONIC_RAW, &begin);
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			vin_dbg("index %d bus %d dev 0x%x addr 0x%x\n",
				mon_reg->index, dnode->diag_info.t.reg.reg_bus,
				dnode->diag_info.t.reg.reg_dev,
				dnode->diag_info.t.reg.reg_addr);
			if (mon_node_is_invalid(dnode, init, start)) {
				vin_dbg("diag_id 0x%x mon_node_is_invalid\n",
						dnode->diag_id);
				continue;
			}
			// already be in report list
			if (dnode->node_report_next != NULL) {
				vin_dbg("diag_id 0x%x in report\n",
						dnode->diag_id);
				continue;
			}

			if ((((dnode->diag_flag & DIAG_MON_INIT) != 0u) || ((dnode->diag_flag & DIAG_MON_START) != 0u))
				 && ((dnode->diag_flag & DIAG_PREREAD_DONE) == 0u)) {
				reg_fault_judging_ad(mon_reg, dnode);
				dnode->diag_flag |= DIAG_PREREAD_DONE;
				continue;
			}

			if (((dnode->diag_flag & DIAG_MON_DELAY) != 0u) &&
				(uint32_t)time_cost_us(&enter, &begin) > MON_WAIT_TIME_US) {
				reg_fault_judging_ad(mon_reg, dnode);
				dnode->diag_flag &= (~DIAG_MON_DELAY);
				vin_dbg("diag_id 0x%x mon_delay_ready\n", dnode->diag_id);
				continue;
			}

			if ((dnode->diag_flag & DIAG_MON_DELAY) == 0u) {
				fault = reg_fault_judging_ad(mon_reg, dnode);
				status = (int32_t)dnode->stype_head->diag_status;
				if (DIAG_FLAG_ISEN(dnode, DIAG_REPORT_EN)) {
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
					//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
					//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7.01
					status &= (~DIAG_BIT(DIAG_SUB_ID(dnode->diag_id)));
					//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
					status |= (fault << DIAG_SUB_ID(dnode->diag_id));
				} else {
						if (fault != 0) {
							dnode->diag_count++;
							clock_gettime(CLOCK_MONOTONIC_RAW, &dnode->diag_tv);
						}
				}
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
				if (!status != !dnode->stype_head->diag_status) {
					mon_report_status_changed(&mon_reg->mgr->cam_diag_report,
								dnode, status);
					mon_handle_diag_sub_list(&mon_reg->mgr->cam_diag_report,
								dnode->diag_sub_list,
								init, start, clear_flag);
				} else {
					if (status != (int32_t)dnode->stype_head->diag_status) {
						if (fault != 0) {
							dnode->diag_count++;
							clock_gettime(CLOCK_MONOTONIC_RAW, &dnode->diag_tv);
						}
						vin_info("status_changed diag_id 0x%x, status %d,"
							"bus %d, dev 0x%x, reg 0x%x, value 0x%x\n",
							dnode->diag_id, status,
							dnode->diag_info.t.reg.reg_bus,
							dnode->diag_info.t.reg.reg_dev,
							dnode->diag_info.t.reg.reg_addr,
							dnode->diag_info.t.reg.reg_value);
					}
				}
				dnode->stype_head->diag_status = (uint32_t)status;
				vin_dbg("dnode->stype_head->diag_status 0x%x\n", dnode->stype_head->diag_status);
				if (fault != 0 && dnode->fault_clear != NULL) {
					dnode->fault_clear(dnode);
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		pthread_mutex_unlock(&dlist_nodes->list_lock);
		clock_gettime(CLOCK_MONOTONIC_RAW, &end);
		sleep_us = mon_reg->mgr->diag_polling_ms*1000 - time_cost_us(&begin, &end);
		vin_dbg("bus %d time_cost_us %d, sleep_us %d\n", mon_reg->index,
			time_cost_us(&begin, &end), sleep_us);
		if (sleep_us > 0) {
			usleep((uint32_t)sleep_us);
		}
	}
	hb_vin_i2c_deinit((uint32_t)mon_reg->index);

reg_exit:
	vin_info("leave bus %d thread_id %lx\n", mon_reg->index, (uint64_t)mon_reg->thread_id);
	pthread_exit(NULL);
}

void diag_reg_create(cam_diag_mon_s *reg, int32_t bus_num)
{
	int32_t i;
	for (i = 0; i < bus_num; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		diag_init_list_head(&(reg + i)->dlist_nodes.dlist);
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		pthread_mutex_init(&(reg + i)->dlist_nodes.list_lock, NULL);
	}
}

void diag_reg_destroy(cam_diag_mon_s *reg, int32_t bus_num)
{
	int32_t i;
	for (i = 0; i < bus_num; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		pthread_mutex_destroy(&(reg + i)->dlist_nodes.list_lock);
	}
}

int32_t diag_reg_init(cam_diag_mon_s *reg, int32_t bus_num)
{
	int32_t ret = 0;
	int32_t i;
	for (i = 0; i < bus_num; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		(reg + i)->index = i;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		(reg + i)->mon_type = (int32_t)CAM_DIAG_REG;
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		ret = pthread_create(&((reg + i)->thread_id), NULL,
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
				reg_polling_thread, (reg + i));
		if (ret != 0) {
			vin_err("pthread_create reg_polling_thread failed\n");
			return ret;
		}
	}
	return ret;
}

void diag_reg_deinit(cam_diag_mon_s *reg, int32_t bus_num)
{
	int32_t i;
	for (i = 0; i < bus_num; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
		if ((reg + i)->thread_running) {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
			pthread_join((reg + i)->thread_id, NULL);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.01
			(reg + i)->thread_running = 0;
		}
	}
}
