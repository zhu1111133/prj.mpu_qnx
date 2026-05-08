//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file mon.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_diag_mon"
#define CAM_DIAG_DBG	(0x9U)

#include <netinet/in.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/file.h>
#if 0
#include "inc/hb_vin_common.h"
#include "utility/hb_i2c.h"
#include "utility/cim/hb_utils.h"
#include "utility/hb_cam_gpio.h"
#else
#include "legacy/camera_legacy.h"
#include "hb_camera_error.h"
#endif
#include "diag/mon/mon.h"
#include "diag/report/report.h"

#define GPIO_MAX_FILE 50U

static int32_t gpio_time_cost_us(struct timespec *start, struct timespec *end)
{
	int32_t time_us = -1;
	time_us = (int32_t)((end->tv_sec * 1000000 + end->tv_nsec / 1000) -
		(start->tv_sec * 1000000 + start->tv_nsec / 1000));
	return time_us;
}

#ifdef CAM_CONFIG_DIAG_MON_OPT_EN
/* optimize mon reg with pre read */

#define PRELOAD_NODE_MAX	50u
// #define VIRTUAL_IIC_READ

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
static int32_t reg_node_block_read(diag_node_info_t *dnode)
{
	diag_node_info_t *next, *cur;
	int32_t block_size = 0;
	int32_t offset;
	int32_t j, ret;
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8.01
	uint32_t index = 0;
	uint8_t reg_data_buf[PRELOAD_NODE_MAX] = {0};
	uint8_t reg_addr_offset[PRELOAD_NODE_MAX] = {0};
	uint8_t reg_data_size[PRELOAD_NODE_MAX] = {0};
	int32_t reg_value;
	int32_t continue_count = 0;

	cur = dnode;
	block_size +=  DIAG_REG_DATA_LEN(cur->diag_info.t.reg.reg_type);
	reg_addr_offset[continue_count] = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	reg_data_size[continue_count] = DIAG_REG_DATA_LEN(cur->diag_info.t.reg.reg_type);
	continue_count++;
	// find nodes with the same address or continue address
	while (cur->node_next != NULL &&
	((diag_node_info_t *)cur->node_next)->fault_judging == NULL) {
		next = (diag_node_info_t *)cur->node_next;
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
			reg_addr_offset[continue_count] = offset;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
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
	index += reg_addr_offset[0];
	reg_value = reorder_data(cur->diag_info.t.reg.reg_type,
				&reg_data_buf[index], reg_data_size[0]);
	cur->diag_info.t.reg.reg_value = reg_value;

	for (j = 1; j < continue_count; j++) {
		cur = (diag_node_info_t *)cur->node_next;
		index += reg_addr_offset[j];
		if (reg_addr_offset[j] != 0u) {
			reg_value = reorder_data(cur->diag_info.t.reg.reg_type,
					&reg_data_buf[index], reg_data_size[j]);
		}
		cur->diag_info.t.reg.reg_pvalue = reg_value;
	}

	return ret;
}
#endif /* CAM_CONFIG_DIAG_MON_OPT_EN */

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t reg_fault_judging(diag_node_info_t *node)
{
	int32_t active, min, max, mask;
	int32_t fault = 0;
	int32_t reg_type, bus, addr, ret = -1, dev;
	int32_t reg_pvalue, reg_val;

	if (node->fault_judging != NULL) {
		fault = node->fault_judging(node);
		if (fault < 0)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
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

#ifdef CAM_CONFIG_DIAG_MON_OPT_EN
	/* reg preloaded */
	if (reg_pvalue != -1) {
		node->diag_info.t.reg.reg_value = reg_pvalue;
		node->diag_info.t.reg.reg_pvalue = -1;
		vin_dbg("use preload bus %d, reg_dev %d, reg_addr %d, val %d\n",
			node->diag_info.t.reg.reg_bus,
			node->diag_info.t.reg.reg_dev,
			node->diag_info.t.reg.reg_addr,
			reg_pvalue);
	} else {
		ret = reg_node_block_read(node);
		if (ret < 0) {
			vin_warn("i2c read bus %d@0x%02x 0x%x ret %d\n",
				 bus, dev, addr, ret);
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			return (node->stype_head->diag_status >> DIAG_SUB_ID(node->diag_id)) & DIAG_BIT(0);
		}
	}
	reg_val = node->diag_info.t.reg.reg_value;
#else
	if (DIAG_REGLEN((uint32_t)reg_type) == REG16_VAL8) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		ret = hb_vin_i2c_read_reg16_data8(bus, dev, addr);
	} else if (DIAG_REGLEN((uint32_t)reg_type) == REG16_VAL16) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		ret = hb_vin_i2c_read_reg16_data16(bus, dev, addr);
	} else if (DIAG_REGLEN((uint32_t)reg_type) == REG8_VAL16) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		ret = hb_vin_i2c_read_reg8_data16(bus, dev, addr);
	} else if (DIAG_REGLEN((uint32_t)reg_type) == REG8_VAL8) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		ret = hb_vin_i2c_read_reg8_data8(bus, dev, addr);
	} else {
		ret = -1;
	}
	if (ret < 0) {
		vin_warn("i2c read bus %d addr 0x%x dev 0x%x ret %d\n", bus, addr, dev, ret);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		return (node->stype_head->diag_status >> DIAG_SUB_ID(node->diag_id)) & DIAG_BIT(0);
	}
	reg_val = ret;
#endif /* CAM_CONFIG_DIAG_MON_OPT_EN */

	if (DIAG_REGVTYPE((uint32_t)reg_type) == (uint32_t)VALUE_TYPE) {
		fault = ((reg_val < min || reg_val > max) ? 1 : 0);
	} else {
		fault = (((uint32_t)reg_val & (uint32_t)mask) == (uint32_t)active ? 1 : 0);
	}
	node->diag_info.t.reg.reg_value = reg_val;

	vin_dbg("diag_id 0x%x, bus 0x%x, dev 0x%x, reg 0x%x, pval 0x%x val 0x%x\n",
			node->diag_id, bus, dev, addr, reg_pvalue, reg_val);

	return fault;
}

void mon_pre_read_gpio_sublist(struct cam_diag_mon *mon_gpio)
{
	diag_node_info_t *dnode, *sub_dnode;
	struct list_node *node, *node_next;
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;

	pthread_mutex_lock(&dlist_nodes->list_lock);
	if (diag_list_empty(&dlist_nodes->dlist)) {
		pthread_mutex_unlock(&dlist_nodes->list_lock);
		vin_info("gpio list is empty\n");
		return;
	}

	list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
		dnode = (diag_node_info_t *)node;
		vin_info("diag_id 0x%x diag_status %d sublist %p\n",
			dnode->diag_id, dnode->diag_status, dnode->diag_sub_list);
		for (sub_dnode = dnode->diag_sub_list; sub_dnode != NULL; sub_dnode = sub_dnode->node_next) {
			vin_info("diag_id 0x%x diag_status %d\n",
				sub_dnode->diag_id, dnode->diag_status);
			(void)mon_node_fault_judging(sub_dnode);
		}
		if (node_next == NULL) {
			break;
		}
	}
	pthread_mutex_unlock(&dlist_nodes->list_lock);
}

void mon_pre_read_dnode(diag_node_info_t *dnode)
{
	int32_t ret = 0;
	diag_node_info_t *sub_dnode = NULL;

	for (sub_dnode = dnode->diag_sub_list; sub_dnode != NULL; sub_dnode = sub_dnode->node_next) {
		vin_info("diag_id 0x%x diag_status %d\n",
			sub_dnode->diag_id, dnode->diag_status);
		ret = mon_node_fault_judging(sub_dnode);
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		if (ret == (int32_t)((dnode->diag_status >> DIAG_SUB_ID(sub_dnode->diag_id)) & DIAG_BIT(0))) {
			break;
		}
	}
}

uint32_t mon_node_is_invalid(diag_node_info_t *dnode, uint32_t init, uint32_t start)
{
	uint32_t invalid = 0;

	if ((DIAG_DEVTYPE(dnode->diag_id) == (uint32_t)CAM_TXS)) {
		return RET_OK;
	}

	// port_mask, hotplug status
	if ((dnode->diag_flag & DIAG_LINK_LOCK) != 0U) {
		// ignore link lock before start
		invalid = ((dnode->port_mask & start) != 0u) ? 0u : 1u;
		return invalid;
	}

	if ((dnode->port_mask & cam_diag_get_port_mask()) == 0u && (DIAG_DEVTYPE(dnode->diag_id) != (uint32_t)CAM_POC)) {
		invalid = 1;
	} else {
		// diag flag, INIT/START
		if (dnode->diag_flag & DIAG_MON_INIT) {
			invalid = ((dnode->port_mask & init) != 0u) ? 0u : 1u;
		} else {
			if (dnode->diag_flag & DIAG_MON_START)
				invalid = ((dnode->port_mask & start) != 0u) ? 0u : 1u;
		}
	}
	if (invalid) {
		if (((dnode->diag_flag & DIAG_MON_INIT) != 0u) || ((dnode->diag_flag & DIAG_MON_START) != 0u)) {
			dnode->diag_flag &= (~DIAG_PREREAD_DONE);
		}
		vin_dbg("diag_id 0x%x port_mask 0x%x init 0x%x start 0x%x\n",
			dnode->diag_id, dnode->port_mask, init, start);
	}
	return invalid;
}

static int32_t gpio_fault_judging(diag_node_info_t *node)
{
	int32_t gpio_data_record, gpio_active_value;
	int32_t fault;
	gpio_data_record = node->diag_info.t.gpio.gpio_value;
	gpio_active_value = (int32_t)node->diag_info.t.gpio.gpio_active;
	if (gpio_data_record == gpio_active_value) {
		fault = 1;
	} else {
		fault = 0;
	}

	vin_dbg("diag_id 0x%x, gpio 0x%x, value 0x%x\n",
		node->diag_id, node->diag_info.t.gpio.gpio_index, gpio_data_record);

	return fault;
}

int32_t mon_node_fault_judging(diag_node_info_t *node)
{
	int32_t ret = 0;

	if (node->inject_sfault != 0) {
		ret = node->inject_sfault;
		vin_dbg("cam diag test inject_sfault %d\n", node->inject_sfault);
		return ret;
	}

	if (node->fault_judging != NULL) {
		ret = node->fault_judging(node);
		if (ret < 0)
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			ret = (node->stype_head->diag_status >> DIAG_SUB_ID(node->diag_id)) & DIAG_BIT(0);
		return ret;
	}

	if (node->diag_type == (uint32_t)CAM_DIAG_GPIO || node->diag_type == (uint32_t)CAM_DIAG_EGPIO) {
		ret = gpio_fault_judging(node);
	} else if (node->diag_type == (uint32_t)CAM_DIAG_REG) {
		ret = reg_fault_judging(node);
	} else {
		vin_warn("node 0x%x type %d invalid ignore\n", node->diag_id, node->diag_type);
	}
	return ret;
}

void mon_report_status_changed(cam_report_s *report,
					diag_node_info_t *dnode, int32_t status)
{
	dnode->stype_head->diag_status = (uint32_t)status;
	if (status != 0) {
		dnode->diag_count++;
		clock_gettime(CLOCK_MONOTONIC_RAW, &dnode->diag_tv);
	}

	if ((dnode->diag_sub_list == NULL) && DIAG_FLAG_ISEN(dnode, DIAG_REPORT_EN)) {
		report_enqueue(report, dnode);
		sem_post(&report->report_sem);
		vin_dbg("enqueue report diag_id %x\n", dnode->diag_id);
	}

	if (dnode->diag_type == (uint32_t)CAM_DIAG_REG) {
		vin_info("status_changed diag_id 0x%x, status %d,"
			"bus %d, dev 0x%x, reg 0x%x, value 0x%x\n", dnode->diag_id, status,
			dnode->diag_info.t.reg.reg_bus,
			dnode->diag_info.t.reg.reg_dev,
			dnode->diag_info.t.reg.reg_addr,
			dnode->diag_info.t.reg.reg_value);
	} else {
		if (dnode->diag_type == (uint32_t)CAM_DIAG_GPIO ||
			dnode->diag_type == (uint32_t)CAM_DIAG_EGPIO)
			vin_info("status_changed diag_id 0x%x, status %d,"
				"gpio %d, value 0x%x\n", dnode->diag_id, status,
				dnode->diag_info.t.gpio.gpio_index,
				dnode->diag_info.t.gpio.gpio_value);
	}
	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mon_handle_diag_sub_list(cam_report_s *report, diag_node_info_t *sub_list,
					uint32_t init, uint32_t start, int32_t cflag)
{
	int32_t fault = 0, status;
	diag_node_info_t *dnode = NULL;

	if (sub_list == NULL) {
		return;
	}

	for (dnode = sub_list; dnode != NULL; dnode = dnode->node_next) {

		vin_dbg("diag_id 0x%x diag_status %d port_mask 0x%X\n",
			dnode->diag_id, dnode->stype_head->diag_status,
			dnode->port_mask);
		if (mon_node_is_invalid(dnode, init, start)) {
			continue;
		}
		if (dnode->node_report_next != NULL) {
			continue;
		}
		vin_dbg("diag_id 0x%x diag_status %d\n",
			dnode->diag_id, dnode->stype_head->diag_status);
		fault = mon_node_fault_judging(dnode);
		status = (int32_t)dnode->stype_head->diag_status;
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		status &= (~DIAG_BIT(DIAG_SUB_ID(dnode->diag_id)));
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		status |= (fault << DIAG_SUB_ID(dnode->diag_id));
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		if ( !status != !dnode->stype_head->diag_status) {
			mon_report_status_changed(report, dnode, status);
		} else {
			if ((uint32_t)status != dnode->stype_head->diag_status) {
				if (fault != 0) {
					dnode->diag_count++;
					clock_gettime(CLOCK_MONOTONIC_RAW, &dnode->diag_tv);
				}
				vin_info("sub_list status_changed diag_id 0x%x, status %d,"
					"bus %d, dev 0x%x, reg 0x%x, value 0x%x\n",
					dnode->diag_id, status,
					dnode->diag_info.t.reg.reg_bus,
					dnode->diag_info.t.reg.reg_dev,
					dnode->diag_info.t.reg.reg_addr,
					dnode->diag_info.t.reg.reg_value);
			}
		}
		dnode->stype_head->diag_status = (uint32_t)status;
		if (cflag == 1) {
			cam_diag_set_port_mask(dnode->port_mask, 1);
			dnode->stype_head->diag_status = 0;
		}
		if (fault == (int32_t)CAM_DIAG_FAULT && dnode->fault_clear != NULL) {
			dnode->fault_clear(dnode);
		}
	}
	return;
}

static bool gpio_is_low(diag_node_info_t *tmp)
{
	bool ret = false;
	int32_t rret;
	int32_t gpio_data_record = 0;
#if defined __linux__
	char buffer[2] = {0};

	if (tmp->diag_info.t.gpio.gpio_fd > 0) {
		if (lseek(tmp->diag_info.t.gpio.gpio_fd, 0, SEEK_SET) < 0)
			vin_err("lseek fail\n");
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		rret = read(tmp->diag_info.t.gpio.gpio_fd, buffer, sizeof(buffer));
		if (rret < 0) {
			vin_err("read err:%d\n", tmp->diag_info.t.gpio.gpio_index);
		}
		//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7.01
		gpio_data_record = atoi(buffer);
		ret = (gpio_data_record == 0) ? true : false;
	} else {
		vin_dbg("gpio_index %d, fd is %d\n", tmp->diag_info.t.gpio.gpio_index, tmp->diag_info.t.gpio.gpio_fd);
	}
#elif defined __QNX__
	rret = vin_gpio_get_value(tmp->diag_info.t.gpio.gpio_index, (uint32_t *)&gpio_data_record);
	if (rret < 0) {
		vin_err("read err:%d\n", tmp->diag_info.t.gpio.gpio_index);
	}
	ret = (gpio_data_record == 0) ? true : false;
#endif
	return ret;
}

int32_t mon_gpio_soft_filter(int cur_gpio, diag_node_info_t *tmp)
{
	int32_t tmp_gpio = 0;
	for (int cnt = 0; cnt < (int32_t)tmp->diag_info.t.gpio.gpio_count; cnt++) {
	if (gpio_is_low(tmp)) {
		cur_gpio = (cur_gpio <= 0) ? 1 : 2;
	} else {
		cur_gpio = (cur_gpio >= 0) ? -1 : -2;
	}
	vin_dbg("soft_filter cur_gpio %d\n", cur_gpio);
	if (-2 == cur_gpio || 2 == cur_gpio) {  // 2 low,   -2,high
		if (cur_gpio == 2) {
			tmp_gpio = 0;
		} else {
			tmp_gpio = 1;
		}
		break;
	} else {
		usleep(3000);  // 3ms
	}
	}
	return tmp_gpio;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
void *mon_sub_list_thread(void *mon)
{
	int32_t sleep_us;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.01
	struct cam_diag_mon *mon_gpio = (struct cam_diag_mon *)mon;
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	struct list_node *node, *node_next;
	diag_node_info_t *dnode;
	struct timespec begin, end;
	uint32_t init, start;
	int32_t clear_flag = 0;

	vin_info("%s mon_type%d sub thread enter...\n", (mon_gpio->index == 0) ? "Local" : "Remote", mon_gpio->mon_type);
	mon_gpio->sub_thread_running = 1;

	while (mon_gpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		if (diag_list_empty(&dlist_nodes->dlist)) {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			if (mon_gpio->mgr->diag_run == DIAG_JUDGE_CAM_INIT_DONE) {
				vin_info("%s mon_type%d list is empty \n", (mon_gpio->index == 0) ? "Local" : "Remote", mon_gpio->mon_type);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
				goto gpio_sub_exit;
			}
		} else {
			pthread_mutex_unlock(&dlist_nodes->list_lock);
			break;
		}
		usleep(10*1000);
	}

	if (mon_gpio->mon_type == (int32_t)CAM_DIAG_GPIO) {
		camera_prctl_setname(MON_GPIO_SUB_TH);
	} else {
		if (mon_gpio->mon_type == (int32_t)CAM_DIAG_EGPIO)
			camera_prctl_setname(MON_EGPIO_SUB_TH);
	}

	while (mon_gpio->mgr->diag_run) {
		if (mon_gpio->mon_run == 0) {
			usleep((uint32_t)mon_gpio->mgr->diag_polling_ms * (uint32_t)1000);
			continue;
		}
		cam_diag_get_snr_status(&init, &start);
		vin_dbg("init %X start %X\n", init, start);
		clock_gettime(CLOCK_MONOTONIC_RAW, &begin);
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_next, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *)node;
			vin_dbg("diag_id 0x%x diag_status %d sublist %p\n",
				dnode->diag_id, dnode->diag_status, dnode->diag_sub_list);
			// fault status poll sublist node
			if (dnode->diag_status != (uint32_t)CAM_DIAG_NORMAL) {
				mon_handle_diag_sub_list(
						&mon_gpio->mgr->cam_diag_report,
						dnode->diag_sub_list,
						init, start, clear_flag);
			}
			if (node_next == NULL) {
				break;
			}
		}
		pthread_mutex_unlock(&dlist_nodes->list_lock);
		clock_gettime(CLOCK_MONOTONIC_RAW, &end);
		sleep_us = mon_gpio->mgr->diag_polling_ms*1000 - gpio_time_cost_us(&begin, &end);
		vin_dbg("sublist cost %d us, sleep %d us\n",
			gpio_time_cost_us(&begin, &end), sleep_us);
		if (sleep_us > 0) {
			usleep((uint32_t)sleep_us);
		}
	}
gpio_sub_exit:
	vin_info("%s mon_type%d sub thread exit...\n", (mon_gpio->index == 0) ? "Local" : "Remote", mon_gpio->mon_type);
	pthread_exit(NULL);
}


int32_t mon_open_gpio_file(int32_t gpio_id, int32_t gpio_type)
{
#ifdef __linux__
	char file_path[GPIO_MAX_FILE];
#endif
	int32_t ret = 0, fd = 0;

	if (gpio_id < 0)
		return -HBN_STATUS_CAM_GPIO_OP_ERROR;

	vin_info("open gpio_id %d gpio_type %d\n", gpio_id, gpio_type);

#if defined  __linux__
	(void)snprintf(file_path, sizeof(file_path), MON_SYSFS_GPIO_DIR "/gpio%d", gpio_id);
	vin_gpio_lock();
	if (access(file_path, 0) < 0) {
		ret = vin_gpio_export((uint32_t)gpio_id);
		if (ret < 0) {
			vin_err("vin gpio %d export fail\n", gpio_id);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err_unlock;
		}
	}
#elif defined __QNX__
	vin_gpio_lock();
	ret = vin_gpio_export((uint32_t)gpio_id);
	if (ret < 0) {
		vin_err("vin gpio %d export fail\n", gpio_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err_unlock;
	}
#endif
	ret = vin_gpio_set_dir((uint32_t)gpio_id, 0);
	if (ret < 0) {
		vin_err("vin gpio %d set dir in fail\n", gpio_id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}

	if (gpio_type == (int32_t)CAM_DIAG_EGPIO) {
		ret = vin_gpio_set_edge((uint32_t)gpio_id, "both");
		if (ret < 0) {
			vin_err("vin gpio %d set edge both fail\n", gpio_id);
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}

#if defined  __linux__
	(void)snprintf(file_path, sizeof(file_path), MON_SYSFS_GPIO_DIR "/gpio%d/value", gpio_id);
	fd = open(file_path, O_RDONLY);
	if (fd < 0) {
		vin_err("mon_open_gpio_file (%s) failed, exit return err !!\n", file_path);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	ret = flock(fd, LOCK_SH | LOCK_NB);
	if (ret < 0) {
		vin_err("mon_open_gpio_file (%s) flock failed, exit return err !!\n", file_path);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_close;
	}

	vin_info("open gpio_id %d, gpio_fd %d, gpio_type %d flock sucess\n", gpio_id, fd, gpio_type);
	vin_gpio_unlock();
	return fd;
err_close:
	close(fd);
#elif defined __QNX__
	vin_gpio_unlock();
	fd = 1;
	return fd;
#endif
err:
	ret = vin_gpio_unexport((uint32_t)gpio_id);
	if (ret < 0) {
		vin_warn("vin gpio %d unexport ret %d\n", gpio_id, ret);
	}
err_unlock:
	vin_gpio_unlock();
	return -HBN_STATUS_CAM_GPIO_OP_ERROR;
}

void mon_close_gpio_file(uint32_t gpio_id, int32_t gpio_fd)
{
	int32_t ret = 0;
#ifdef __linux__
	int32_t working = 1;
	char file_path[GPIO_MAX_FILE];
#endif

	vin_dbg("close gpio file gpio_fd = %d, gpio_id = %d\n", gpio_fd, gpio_id);
	vin_gpio_lock();
#if defined __linux__
	if (gpio_fd > 0) {
		ret = flock(gpio_fd, LOCK_UN);
		if (ret < 0) {
			vin_warn("close gpio_id %d, gpio_fd %d flock unlock ret %d\n", gpio_id, gpio_fd, ret);
		} else {
			/* test if locked ? */
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			ret = flock(gpio_fd, LOCK_EX | LOCK_NB);
			if (ret == 0) {
				flock(gpio_fd, LOCK_UN);
				vin_info("close gpio_id %d, gpio_fd %d free to unexport\n", gpio_id, gpio_fd);
				working = 0;
			} else {
				vin_info("close gpio_id %d, gpio_fd %d working to keep\n", gpio_id, gpio_fd);
			}
		}
		close(gpio_fd);
	}

	if (working == 0) {
		(void)snprintf(file_path, sizeof(file_path), MON_SYSFS_GPIO_DIR "/gpio%d", gpio_id);
		if (access(file_path, 0) == 0) {
			ret = vin_gpio_unexport(gpio_id);
			if (ret < 0) {
				vin_warn("vin gpio %d unexport ret %d\n", gpio_id, ret);
			}
		}
	}
#elif defined __QNX__
	ret = vin_gpio_unexport(gpio_id);
	if (ret < 0) {
		vin_warn("vin gpio %d unexport ret %d\n", gpio_id, ret);
	}
#endif
	vin_gpio_unlock();
	return;
}
