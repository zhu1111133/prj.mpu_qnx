//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file cam_diag.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#define pr_mod	"camera_diag"
#define CAM_DIAG_DBG	(0x3U)

#include <stdint.h>
#include <math.h>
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
#include <netinet/in.h>

#if 0
#include "inc/vin_log.h"
#include "inc/cam_common.h"
#include "inc/cam_diag.h"
#else
#include "hb_camera_error.h"
#include "legacy/camera_legacy.h"
#include "cam_runtime.h"
#include "cam_diag.h"
#endif
#include "diag/report/report.h"
#include "diag/mon/gpio.h"
#include "diag/mon/reg.h"

static cam_diag_mgr_t *g_cam_diag_mgr = NULL;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9.01
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3.01
static const char *cam_dev_name[CAM_MAX_DEV] = {
	"INVALID",
	"CAM_DES",
	"CAM_POC",
	"CAM_SER",
	"CAM_SNR",
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9.01
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3.01
static const char *diag_subtype_name[CAM_MAX_DEV][CAM_DIAG_SUBTYPE_MAX] = {
	{"INVLIAD"},
	{
		"DES_UNLOCK",
		"DES_DEC_ERR_FLAG",
		"DES_IDLE_ERR_FLAG",
		"DES_MAX_RT_FLAG_0",
		"DES_RT_CNT_FLAG_0",
		"DES_VID_PXL_CRC_ERR_0",
		"DES_LMO_ERR",
		"DES_VID_LOCK",
		"NULL",
		"DES_LCRC_ERR",
		"DES_MEM_ECC_ERR2",
		"DES_LFLT_INT",
		"DES_VDDBAD_INT",
		"DES_PORZ_INT",
		"DES_VDDCMP_INT",
		"DES_ERRB"
	},
	{
		"POC_UV_ERR",
		"POC_OV_ERR",
		"POC_OC_ERR",
		"POC_TS_ERR",
		"POC_UVDD_ERR",
		"POC_OVDD_ERR",
		"POC_UVIN_ERR",
		"POC_OVIN_ERR"
	},
	{"CAM_SER"},
	{
		"NULL",
		"SNR_INT",
		"SNR_STREAM_OFF",
		"SNR_VOLTAGE",
		"SNR_FCNT_TEST",
		"SNR_TEMP",
		"SNR_ROW_COLUMN_ID",
		"SNR_PLL_CLOCK",
		"SNR_I2C_CRC",
		"SNR_SCCB",
		"SNR_RAM_CRC",
		"SNR_ROM_CRC",
		"SNR_ONLINE_PIXEL",
		"SNR_TEST_PATTERN",
		"SNR_ERRB_CHECK"
	}
};

uint32_t cam_diag_get_port_mask(void)
{
	if (g_cam_diag_mgr == NULL) {
		return 0U;
	}
	return (uint32_t)g_cam_diag_mgr->port_mask;
}

int32_t cam_diag_set_port_mask(uint32_t port_mask, int32_t enable)
{
	if (g_cam_diag_mgr == NULL || g_cam_diag_mgr->diag_run == 0) {
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}
	pthread_mutex_lock(&g_cam_diag_mgr->lock);
	if (enable) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		g_cam_diag_mgr->port_mask |= port_mask;
	} else {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		g_cam_diag_mgr->port_mask &= (~port_mask);
	}
	pthread_mutex_unlock(&g_cam_diag_mgr->lock);
	return RET_OK;
}

uint32_t cam_diag_get_snr_status(uint32_t *init_port_mask, uint32_t *start_port_mask)
{
	int32_t status = 0;
	int32_t i;
	int32_t ret, good;
	sensor_info_t *sen_if;

	*init_port_mask = 0;
	*start_port_mask = 0;
	for (i = 0; i < (int32_t)CAM_MAX_NUM; i++) {
		good = 0;
		sen_if = NULL;
		ret = camera_run_cam_get(i, &good, NULL, &sen_if, NULL);
		if ((ret < 0) || (good == 0) || (sen_if == NULL))
			continue;
		if ((good != 0) && (sen_if->init_state == CAM_INIT)) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7.01
			*init_port_mask |= DIAG_BIT(sen_if->dev_port);
		}
		if (sen_if->start_state == CAM_START) {
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7.01
			*start_port_mask |= DIAG_BIT(sen_if->dev_port);
		}
	}

	return (uint32_t)status;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
diag_node_info_t *cam_diag_get_nodes(uint32_t nums)
{
	diag_node_info_t *mem;
	diag_node_pool_t *pool;

	if (g_cam_diag_mgr == NULL) {
		vin_err("g_cam_diag_mgr is NULL");
		return NULL;
	}

	pool = &g_cam_diag_mgr->node_pool;
	if ((pool->dnode_array_index + nums) > CAM_DIAG_PORT_NODES) {
		vin_err("nums large than max limit %d\n", CAM_DIAG_PORT_NODES);
		return NULL;
	}

	pthread_mutex_lock(&pool->lock);
	mem = &pool->dnode_array[pool->dnode_array_index];
	pool->dnode_array_index += nums;
	vin_dbg("after get nodes dnode_array_index %d nums %d\n", pool->dnode_array_index, nums);
	pthread_mutex_unlock(&pool->lock);

	vin_dbg("get nodes done, current index %d\n", pool->dnode_array_index);
	return mem;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag fault inject with hardware operation
 *
 * @param[in] diag_id: diag id to inject
 * @param[in] inject: inject status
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t cam_diag_fault_inject(int32_t diag_id, int32_t inject)
{
	int32_t i, ret = -1;
	diag_node_info_t *dnodes;

	if (g_cam_diag_mgr == NULL || g_cam_diag_mgr->diag_run == 0) {
		vin_err("cam diag is not running\n");
		return ret;
	}

	dnodes = g_cam_diag_mgr->node_pool.dnode_array;
	for (i = 0; i < (int32_t)g_cam_diag_mgr->node_pool.dnode_array_index; i++) {
		if (dnodes[i].stype_head == NULL) {
			vin_dbg("diag_id is invalid %X\n", diag_id);
			continue;
		}
		// all
		if (diag_id == -1) {
			if (dnodes[i].test_fault_inject != NULL) {
				ret = dnodes[i].test_fault_inject(&dnodes[i], inject);
				if (ret < 0) {
					vin_err("inject failed diag_id %X\n", dnodes[i].diag_id);
					return (int32_t)dnodes[i].diag_id;
				}
			}
		} else {
			if (diag_id == (int32_t)dnodes[i].diag_id) {
				if (dnodes[i].test_fault_inject == NULL) {
					vin_info("diag_id 0x%X test_fault_inject is null\n", diag_id);
					return -HBN_STATUS_CAM_NOT_SUPPORT;
				}
				ret = dnodes[i].test_fault_inject(&dnodes[i], inject);
				// return ret;
				break;
			}
		}
	}

	if (ret == -1) {
		vin_err("not found diag_id %X\n", diag_id);
	} else {
		vin_info("fault_inject diag_id %X done\n", diag_id);
	}
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag soft fault inject operation
 *
 * @param[in] diag_id: diag id to inject fault
 * @param[in] inject: inject soft fault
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t cam_diag_soft_fault_inject(int32_t diag_id, int32_t inject)
{
	int32_t i, ret = 0;
	diag_node_info_t *dnodes;

	if (g_cam_diag_mgr == NULL || g_cam_diag_mgr->diag_run == 0) {
		vin_err("cam diag is not running\n");
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}

	dnodes = g_cam_diag_mgr->node_pool.dnode_array;
	for (i = 0; i < (int32_t)g_cam_diag_mgr->node_pool.dnode_array_index; i++) {
		if (dnodes[i].stype_head == NULL) {
			vin_dbg("diag_id is invalid %X\n", diag_id);
			continue;
		}
		// all
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		if ((diag_id == -1) && !(dnodes[i].diag_flag & DIAG_LINK_LOCK)) {
			dnodes[i].inject_sfault = inject;
			ret++;
		} else {
			if (diag_id == (int32_t)dnodes[i].diag_id) {
				dnodes[i].inject_sfault = inject;
				ret++;
				break;
			}
		}
	}

	vin_info("diag_id 0x%X inject node count %d\n", diag_id, ret);
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t cam_diag_fault_inject_by_port(uint32_t port_mask, int32_t inject)
{
	int32_t i, ret = -1;
	diag_node_info_t *dnodes;

	if (g_cam_diag_mgr == NULL || g_cam_diag_mgr->diag_run == 0) {
		vin_err("cam diag is not running\n");
		return ret;
	}

	dnodes = g_cam_diag_mgr->node_pool.dnode_array;
	for (i = 0; i < (int32_t)g_cam_diag_mgr->node_pool.dnode_array_index; i++) {
		if (dnodes[i].stype_head == NULL) {
			vin_dbg("diag_id is invalid %X\n", dnodes[i].diag_id);
			continue;
		}
		if (dnodes->port_mask == port_mask) {
			if (dnodes[i].test_fault_inject != NULL) {
				ret = dnodes[i].test_fault_inject(&dnodes[i], inject);
				if (ret < 0) {
					vin_err("port %d diag_id %X fault inject failed\n",
						port_mask, dnodes[i].diag_id);
					return ret;
				}
			}
		}
	}

	if (ret == -1) {
		vin_err("not found port_mask %d diag_node\n", port_mask);
	} else {
		vin_info("fault inject port_mask %d done\n", port_mask);
	}
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t cam_diag_fault_inject_by_dtype(uint32_t dev_type, int32_t inject)
{
	int32_t i, ret = -1;
	diag_node_info_t *dnodes;

	if (g_cam_diag_mgr == NULL || g_cam_diag_mgr->diag_run == 0) {
		vin_err("cam diag is not running\n");
		return ret;
	}

	dnodes = g_cam_diag_mgr->node_pool.dnode_array;
	for (i = 0; i < (int32_t)g_cam_diag_mgr->node_pool.dnode_array_index; i++) {
		if (dnodes[i].stype_head == NULL) {
			vin_dbg("diag_id is invalid %X\n", dnodes[i].diag_id);
			continue;
		}
		if (DIAG_DEVTYPE(dnodes[i].diag_id) == dev_type) {
			if (dnodes[i].test_fault_inject != NULL) {
				ret = dnodes[i].test_fault_inject(&dnodes[i], inject);
				if (ret < 0) {
					vin_err("dev_type %d diag_id %d fault inject failed\n",
						dev_type, dnodes[i].diag_id);
					return ret;
				}
			}
		}
	}

	if (ret == -1) {
		vin_err("not found dev_type %d diag_node in monitor\n", dev_type);
	} else {
		vin_info("fault inject dev_type %d done\n", dev_type);
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t cam_diag_info_dump(char *fname)
{
	int32_t i;
	FILE *pf;
	diag_node_info_t *dnodes;
	cam_diag_map_s map = {0};

	if (g_cam_diag_mgr == NULL) {
		vin_err("cam_diag_mgr is null\n");
		return HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	if (fname == NULL) {
		vin_err("fname is NULL\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}
	pf = fopen(fname, "a+");
	if (pf == NULL) {
		vin_err("failed to open %s\n", fname);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	(void)fprintf(pf, "diag id, diag status, diag valid, dev type, err subtype,"
		"err subid, map to, module id, event id, count, tv\n");
	dnodes = g_cam_diag_mgr->node_pool.dnode_array;
	for (i = 0; i < (int32_t)g_cam_diag_mgr->node_pool.dnode_array_index; i++) {
		cam_diag_mapping(dnodes[i].diag_id, &map, NULL);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		(void)fprintf(pf, "0x%x, 0x%x, 0x%x, %s, %s, 0x%x, %s, 0x%x, 0x%x, 0x%x, %ld.%ld\n",
			dnodes[i].diag_id,
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
			(dnodes[i].stype_head != NULL) ? dnodes[i].stype_head->diag_status : -1,
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
			//coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
			!!dnodes[i].stype_head,
			cam_dev_name[DIAG_DEVTYPE(dnodes[i].diag_id)],
			(diag_subtype_name[DIAG_DEVTYPE(dnodes[i].diag_id)][DIAG_SUBTYPE(dnodes[i].diag_id)] != NULL) ?
				diag_subtype_name[DIAG_DEVTYPE(dnodes[i].diag_id)][DIAG_SUBTYPE(dnodes[i].diag_id)] : "NULL",
			DIAG_SUB_ID(dnodes[i].diag_id), " ",
			map.module_id, map.event_id,
			dnodes[i].diag_count, dnodes[i].diag_tv.tv_sec, dnodes[i].diag_tv.tv_nsec);
	}
	(void)fclose(pf);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief show camera diag node info
 *
 * @param[in] diag_id: diag id to show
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t cam_diag_show_node_info(int32_t diag_id)
{
	int32_t i;
	diag_node_info_t *dnodes;

	if (g_cam_diag_mgr == NULL) {
		vin_err("cam_diag_mgr is null\n");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	dnodes = g_cam_diag_mgr->node_pool.dnode_array;
	vin_info("cam_diag_show_node_info start---------------\n");
	for (i = 0; i < (int32_t)g_cam_diag_mgr->node_pool.dnode_array_index; i++) {
		if (diag_id == -1) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
			vin_info("diag_id=0x%X, status 0x%x, count %d,"
				"type %d, port_mask 0x%x, tv %ldsec.%ldusec\n",
				dnodes[i].diag_id, (dnodes[i].stype_head != NULL) ? dnodes[i].stype_head->diag_status : -1,
				dnodes[i].diag_count, dnodes[i].diag_type, dnodes[i].port_mask,
				dnodes[i].diag_tv.tv_sec, dnodes[i].diag_tv.tv_nsec);
		} else {
			if ((uint32_t)diag_id == dnodes[i].diag_id)
				//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
				vin_info("diag_id=0x%X, status 0x%x, count %d,"
					"type %d, port_mask 0x%x, tv %ldsec.%ldusec\n",
					dnodes[i].diag_id, (dnodes[i].stype_head != NULL) ? dnodes[i].stype_head->diag_status : -1,
					dnodes[i].diag_count, dnodes[i].diag_type, dnodes[i].port_mask,
					dnodes[i].diag_tv.tv_sec, dnodes[i].diag_tv.tv_nsec);
		}
	}
	vin_info("cam_diag_show_node_info end------------------\n");
	return RET_OK;
}


static void cam_diag_link_dummy_add(diag_node_info_t *diag_node)
{
	diag_des_link_dummy_t *link_dummy;
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	uint32_t dummy_mask, dev, rx, link, index;

	if (diag_node == NULL || g_cam_diag_mgr == NULL)
		return;
	if ((DIAG_DEVTYPE(diag_node->diag_id) != (uint32_t)CAM_DES) && (DIAG_DEVTYPE(diag_node->diag_id) != (uint32_t)CAM_POC))
		return;
	dummy_mask = ((diag_node->port_mask >> DIAG_SNR_PORT_BIT_DUMMY_LINK) &
		((0x1U << DIAG_SNR_PORT_NUM_DUMMY_LINK) - 1U));
	if (dummy_mask == 0U)
		return;
	dev = DIAG_DEVINDEX(diag_node->diag_id);
	rx = ((dev >> _DIAG_DEV_RX_SHIFT) & _DIAG_DEV_RX_MASK);
	if (rx >= (uint32_t)DES_MAX_NUM)
		return;

	link_dummy = &g_cam_diag_mgr->link_dummy;
	pthread_mutex_lock(&link_dummy->lock);
	for (link = 0; link < DIAG_SNR_PORT_NUM_DUMMY_LINK; link++) {
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		if ((dummy_mask & (uint32_t)BIT(link)) == 0U)
			continue;
		index = link_dummy->count_link[rx][link];
		if (index >= (uint32_t)((uint32_t)DES_SUBTYPE_MAX + (uint32_t)POC_SUBTYPE_MAX)) {
			vin_warn("diag_id 0x%x dummy as des %d link %d over (%d > %d)\n",
				diag_node->diag_id, rx, link, index, (uint32_t)DES_SUBTYPE_MAX + (uint32_t)POC_SUBTYPE_MAX);
			continue;
		}
		vin_dbg("diag_id 0x%x dummy as des %d link %d\n",
			diag_node->diag_id, rx, link);
		link_dummy->dnode[rx][link][index] = diag_node;
		link_dummy->count_link[rx][link]++;
		link_dummy->count_des[rx]++;
		link_dummy->count_all++;
	}
	pthread_mutex_unlock(&link_dummy->lock);
}

static void cam_diag_link_dummy_flush(void)
{
	diag_des_link_dummy_t *link_dummy;
	//coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
	//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
	uint32_t rx, link, index, mask;
	int32_t ret, good = 0;
	deserial_info_t *des_if = NULL;
	diag_node_info_t *diag_node;

	if (g_cam_diag_mgr == NULL)
		return;
	link_dummy = &g_cam_diag_mgr->link_dummy;

	pthread_mutex_lock(&link_dummy->lock);
	if (link_dummy->count_all == 0U) {
		pthread_mutex_unlock(&link_dummy->lock);
		return;
	}

	for (rx = 0; rx < (uint32_t)DES_MAX_NUM; rx++) {
		if (link_dummy->count_des[rx] == 0U)
			continue;
		ret = camera_run_des_get((int32_t)rx, &good, NULL, &des_if, NULL);
		if ((ret < 0) || (good == 0) || (des_if == NULL))
			continue;
		for (link = 0; link < DIAG_SNR_PORT_NUM_DUMMY_LINK; link++) {
			if (link_dummy->count_link[rx][link] == 0U)
				continue;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			mask = camera_sensor_port_mask(des_if->sensor_info[link]);
			if (mask == 0U)
				continue;
			for (index = 0; index < link_dummy->count_link[rx][link]; index++) {
				diag_node = link_dummy->dnode[rx][link][index];
				if (diag_node == NULL)
					continue;
				/* flush port_mask from dummy to really  */
				//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
				//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
				diag_node->port_mask &= ~((uint32_t)BIT(DIAG_SNR_PORT_BIT_DUMMY_LINK + link));
				diag_node->port_mask |= mask;
				vin_dbg("diag_id 0x%x dummy to des %d link %d as 0x%x\n",
					diag_node->diag_id, rx, link, diag_node->port_mask);
			}
			link_dummy->count_des[rx] -= link_dummy->count_link[rx][link];
			link_dummy->count_all -= link_dummy->count_link[rx][link];
			link_dummy->count_link[rx][link] = 0;
		}
	}
	pthread_mutex_unlock(&link_dummy->lock);
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag function create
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
int32_t cam_diag_create(void)
{
	int32_t i;
	diag_node_pool_t *npool;
	cam_diag_mon_s *gpio;
	cam_diag_mon_s *egpio;
	cam_diag_mon_s *reg;
	cam_report_s *report;
	diag_des_link_dummy_t *link_dummy;
	camera_global_config_t *gcfg = camera_g_cfg();

	if (g_cam_diag_mgr == NULL) {
		g_cam_diag_mgr = camera_g_diag();
		if (g_cam_diag_mgr == NULL) {
			vin_err("cam_diag_mgr is null\n");
			return -HBN_STATUS_CAM_INVALID_NULL_PTR;
		}
	} else {
		vin_info("cam_diag_mgr already create\n");
		return 0;
	}

	memset(g_cam_diag_mgr, 0x0, sizeof(cam_diag_mgr_t));
	g_cam_diag_mgr->diag_polling_ms = (gcfg->diag_polling_ms == 0u) ?
		(int32_t)CAM_DIAG_DEFAULT_POLLING_MS : (int32_t)gcfg->diag_polling_ms;
	g_cam_diag_mgr->disable_link_timeout = (gcfg->disable_link_timeout == 0u) ?
		DISABLE_LINK_TIMEOUT_MS : (int32_t)gcfg->disable_link_timeout;

	reg = &g_cam_diag_mgr->mon_reg[0];
	report = &g_cam_diag_mgr->cam_diag_report;
	link_dummy = &g_cam_diag_mgr->link_dummy;

	pthread_mutex_init(&g_cam_diag_mgr->lock, NULL);
	npool = &g_cam_diag_mgr->node_pool;
	pthread_mutex_init(&npool->lock, NULL);
	pthread_mutex_init(&link_dummy->lock, NULL);

	for (i = 0; i < (int32_t)CAM_DIAG_ATTR_MAX; i++) {
		gpio = &g_cam_diag_mgr->mon_gpio[i];
		egpio = &g_cam_diag_mgr->mon_egpio[i];

		gpio->mgr = g_cam_diag_mgr;
		diag_gpio_create(gpio);

		egpio->mgr = g_cam_diag_mgr;
		diag_gpioe_create(egpio);
	}

	report->mgr = g_cam_diag_mgr;
	diag_report_create(report);

	for (i = 0; i < (int32_t)CAM_IIC_BUS_NUM; i++) {
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
		(reg + i)->mgr = g_cam_diag_mgr;
	}
	diag_reg_create(reg, (int32_t)CAM_IIC_BUS_NUM);
	vin_info("cam_diag_create done\n");
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag init for camera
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
int32_t cam_diag_init(void)
{
	int32_t ret = -1;
	uint32_t i = 0;

	if (g_cam_diag_mgr == NULL) {
		vin_err("g_cam_diag_mgr is NULL\n");
		return ret;
	}
	pthread_mutex_lock(&g_cam_diag_mgr->lock);
	if (g_cam_diag_mgr->diag_run != 0) {
		cam_diag_link_dummy_flush();
		pthread_mutex_unlock(&g_cam_diag_mgr->lock);
		return RET_OK;
	}
	if ((camera_run_cam_get_good_mask() | camera_run_des_get_good_mask() |
		camera_run_txs_get_good_mask()) == 0U) {
		vin_err("camera not good\n");
		pthread_mutex_unlock(&g_cam_diag_mgr->lock);
		return RET_OK;
	}

	g_cam_diag_mgr->diag_run = 1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	g_cam_diag_mgr->port_mask = DIAG_SNR_PORT_MASK;

	vin_info("%s run %d\n", __func__, g_cam_diag_mgr->diag_run);
	ret = diag_report_init(&g_cam_diag_mgr->cam_diag_report);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	ret = diag_reg_init(&g_cam_diag_mgr->mon_reg[0], (int32_t)CAM_IIC_BUS_NUM);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
		goto err;
	}
	for (i = 0; i < (uint32_t)CAM_DIAG_ATTR_MAX; i++) {
		g_cam_diag_mgr->mon_gpio[i].index = (int32_t)i;
		ret = diag_gpio_init(&g_cam_diag_mgr->mon_gpio[i]);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
		g_cam_diag_mgr->mon_egpio[i].index = (int32_t)i;
		ret = diag_gpioe_init(&g_cam_diag_mgr->mon_egpio[i]);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
			goto err;
		}
	}
	cam_diag_link_dummy_flush();
	vin_info("cam_diag_init done\n");
	pthread_mutex_unlock(&g_cam_diag_mgr->lock);
	return RET_OK;
err:
	pthread_mutex_unlock(&g_cam_diag_mgr->lock);
	cam_diag_deinit();
	vin_err("cam_diag_init failed %d\n", ret);
	g_cam_diag_mgr->diag_run = 0;
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag deinit for camera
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
int32_t cam_diag_deinit(void)
{
	uint32_t i;

	if (g_cam_diag_mgr == NULL) {
		vin_info("cam_diag_mgr already deinit\n");
		return RET_OK;
	}
	if ((camera_run_cam_get_good_mask() | camera_run_des_get_good_mask() |
		camera_run_txs_get_good_mask()) != 0U)
		return RET_OK;

	pthread_mutex_lock(&g_cam_diag_mgr->lock);
	g_cam_diag_mgr->diag_run = 0;
	diag_reg_deinit(&g_cam_diag_mgr->mon_reg[0], (int32_t)CAM_IIC_BUS_NUM);
	for (i = 0; i < (uint32_t)CAM_DIAG_ATTR_MAX; i++) {
		diag_gpio_deinit(&g_cam_diag_mgr->mon_gpio[i]);
		diag_gpioe_deinit(&g_cam_diag_mgr->mon_egpio[i]);
	}
	diag_report_deinit(&g_cam_diag_mgr->cam_diag_report);

	vin_info("cam_diag_deinit done\n");
	pthread_mutex_unlock(&g_cam_diag_mgr->lock);
	return RET_OK;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag function destory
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
int32_t cam_diag_destroy(void)
{
	uint32_t i;

	if (g_cam_diag_mgr == NULL) {
		vin_info("cam_diag_mgr already destroy\n");
		return RET_OK;
	}
	diag_reg_destroy(&g_cam_diag_mgr->mon_reg[0], (int32_t)CAM_IIC_BUS_NUM);
	for (i = 0; i < (uint32_t)CAM_DIAG_ATTR_MAX; i++) {
		diag_gpio_destroy(&g_cam_diag_mgr->mon_gpio[i]);
		diag_gpioe_destroy(&g_cam_diag_mgr->mon_egpio[i]);
	}
	diag_report_destroy(&g_cam_diag_mgr->cam_diag_report);
	g_cam_diag_mgr = NULL;

	vin_info("cam_diag_destory done\n");
	return RET_OK;
}

static void cam_diag_add_node(cam_diag_mon_s *diag_mon, diag_node_info_t *diag_node)
{
	pthread_mutex_lock(&diag_mon->dlist_nodes.list_lock);
	diag_list_add_tail(&diag_node->dlist_node, &diag_mon->dlist_nodes.dlist);
	diag_mon->dlist_nodes.count++;
	diag_node->stype_head = diag_node;
	pthread_mutex_unlock(&diag_mon->dlist_nodes.list_lock);

	vin_dbg("added diag_type %d, count %d\n", diag_node->diag_type, diag_mon->dlist_nodes.count);
	return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void cam_diag_insert_sort_node(cam_diag_mon_s *diag_mon, diag_node_info_t *diag_node)
{
	diag_node_info_t *dnode = NULL;
	struct list_node *node, *node_n;
	int32_t found_same_dev = 0;
	int32_t find_same_stype = 0;
	int32_t eof_continue_node = 0;
	diag_node_info_t *larger_addr_node = NULL;
	diag_node_info_t *smaller_addr_node = NULL;

	vin_info("diag_id 0x%x\n", diag_node->diag_id);

	pthread_mutex_lock(&diag_mon->dlist_nodes.list_lock);
	diag_mon->dlist_nodes.count++;
	diag_node->diag_info.t.reg.reg_pvalue = -1;

	list_for_each_safe(node, node_n, &diag_mon->dlist_nodes.dlist) {
		dnode = (diag_node_info_t *) node;
		vin_dbg("%s id %x fault_judging %p bus %d dev 0x%x addr 0x%x\n",
			__func__, dnode->diag_id,
			dnode->fault_judging, dnode->diag_info.t.reg.reg_bus,
			dnode->diag_info.t.reg.reg_dev,
			dnode->diag_info.t.reg.reg_addr);

		// find same diag sub type node
		if (find_same_stype == 0 &&
			(DIAG_SUB_TYPE(diag_node->diag_id) ==
			DIAG_SUB_TYPE(dnode->diag_id))) {
			diag_node->stype_head = dnode->stype_head;
			find_same_stype = 1;
			vin_dbg("[stype %x] sid %d\n", DIAG_SUB_TYPE(diag_node->diag_id),
				DIAG_SUB_ID(diag_node->diag_id));
		}

		// end of find continue node
		if (eof_continue_node) {
			continue;
		}

		if (dnode->diag_info.t.reg.reg_dev ==
			diag_node->diag_info.t.reg.reg_dev) {
			found_same_dev++;
			if (diag_node->diag_info.t.reg.reg_addr <=
				dnode->diag_info.t.reg.reg_addr) {
				larger_addr_node = dnode;
				eof_continue_node = 1;
			}
			smaller_addr_node = dnode;
		} else {
			if (found_same_dev != 0) {
				eof_continue_node = 1;
			}
		}
		if (node_n == NULL) {
			break;
		}
	}

	vin_dbg("bus %d addr %x dev %x\n", diag_node->diag_info.t.reg.reg_bus,
		diag_node->diag_info.t.reg.reg_addr,
		diag_node->diag_info.t.reg.reg_dev);

	// first sub type is head
	if (find_same_stype == 0) {
		vin_dbg("head [stype %x] sid %d\n", DIAG_SUB_TYPE(diag_node->diag_id),
			DIAG_SUB_ID(diag_node->diag_id));
		diag_node->stype_head = diag_node;
	}

	if (found_same_dev == 0) {
		diag_list_add((struct list_node *)diag_node,
			&diag_mon->dlist_nodes.dlist);
	} else {
		if (larger_addr_node != NULL) {
			diag_list_add_prev((struct list_node *)diag_node,
					(struct list_node *)larger_addr_node);
		} else {
			diag_list_add((struct list_node *)diag_node,
					(struct list_node *)smaller_addr_node);
		}
	}
	pthread_mutex_unlock(&diag_mon->dlist_nodes.list_lock);

	vin_dbg("added diag_type %d, count %d\n", diag_node->diag_type, diag_mon->dlist_nodes.count);
	return;
}

static int32_t diag_mask_disabled(diag_node_info_t *diag_node)
{
	int32_t ret = 0;
	uint32_t port, diag_mask_disabled_val;
	sensor_info_t *sen_if;

	if (DIAG_DEVTYPE(diag_node->diag_id) == (uint32_t)CAM_SNR) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		port = log2(diag_node->port_mask);
		ret = camera_run_cam_get_pre((int32_t)port, NULL, &sen_if, NULL);
		if ((ret < 0) || (sen_if == NULL))
			return RET_OK;
		diag_mask_disabled_val = sen_if->diag_mask_disabled;
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7.01
		if (DIAG_BIT(DIAG_SUBTYPE(diag_node->diag_id)) & diag_mask_disabled_val) {
			vin_info("port %d diag_mask_disabled 0x%x ignore diag subtype %d\n",
					port, diag_mask_disabled_val, DIAG_SUBTYPE(diag_node->diag_id));
			return 1;
		}
	}

	return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t invalid_diag_node(diag_node_info_t *diag_node)
{
	int32_t invalid = 1, gpio_index = 0;
	switch (DIAG_DEVTYPE(diag_node->diag_id)) {
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	case CAM_DES:
		if (DIAG_SUBTYPE(diag_node->diag_id) < (uint32_t)DES_SUBTYPE_MAX) {
			invalid = 0;
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	case CAM_POC:
		if (DIAG_SUBTYPE(diag_node->diag_id) < (uint32_t)POC_SUBTYPE_MAX) {
			invalid = 0;
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	case CAM_SNR:
		if (DIAG_SUBTYPE(diag_node->diag_id) < (uint32_t)SNR_SUBTYPE_MAX) {
			invalid = 0;
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	case CAM_SER:
		if (DIAG_SUBTYPE(diag_node->diag_id) < (uint32_t)SER_SUBTYPE_MAX) {
			invalid = 0;
		}
		break;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	case CAM_TXS:
		if (DIAG_SUBTYPE(diag_node->diag_id) < (uint32_t)TXS_SUBTYPE_MAX) {
			invalid = 0;
		}
		break;
	default:
		vin_dbg("default devtype\n");
		break;
	}

	if (invalid == 0 && (diag_node->diag_type == (uint32_t)CAM_DIAG_GPIO ||
		diag_node->diag_type == (uint32_t)CAM_DIAG_EGPIO)) {
		gpio_index = (int32_t)diag_node->diag_info.t.gpio.gpio_index;
		if (IS_GPIO0_GROUPA(gpio_index) == 1u ||
		IS_GPIO0_GROUPB(gpio_index) == 1u ||
		IS_GPIO0_GROUPC(gpio_index) == 1u ||
		IS_GPIO0_GROUPD(gpio_index) == 1u ||
		IS_GPIO1_GROUPA(gpio_index) == 1u ||
		IS_GPIO1_GROUPB(gpio_index) == 1u ||
		IS_GPIO1_GROUPC(gpio_index) == 1u ||
		IS_GPIO1_GROUPD(gpio_index) == 1u ) {
			invalid = 0;
		} else {
			invalid = 1;
			vin_info("diag node gpio_index %d is invalid\n", gpio_index);
		}
	}

	return invalid;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
 //coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
void cam_diag_add_subnode(diag_node_info_t *dnode,
					diag_node_info_t *sub_dnode)
{
	diag_node_info_t *temp;
#ifdef CAM_CONFIG_DIAG_MON_OPT_EN
	diag_node_info_t *last = NULL, *llast = NULL;
	int32_t v_max = 0, v_this;
	struct reg_diag_info *r_sub, *r_this;
#endif /* CAM_CONFIG_DIAG_MON_OPT_EN */

	if (dnode == NULL || sub_dnode == NULL) {
		vin_err("dnode %p, sub_dnode %p\n", dnode, sub_dnode);
		return;
	}
	if (diag_mask_disabled(dnode) != 0 || diag_mask_disabled(sub_dnode) != 0) {
		return;
	}

#ifdef CAM_CONFIG_DIAG_MON_OPT_EN
	/* add subnode in order with bus/dev/addr */
	if (sub_dnode->diag_type == (uint32_t)CAM_DIAG_REG)
		sub_dnode->diag_info.t.reg.reg_pvalue = -1;

	temp = dnode->diag_sub_list;
	if (temp == NULL) {
		/* as header if first */
		dnode->diag_sub_list = sub_dnode;
	} else if (sub_dnode->diag_type != (uint32_t)CAM_DIAG_REG) {
		/* to header if not reg */
		sub_dnode->node_next = dnode->diag_sub_list;
		dnode->diag_sub_list = sub_dnode;
	} else {
		/* add to sub_list as order if reg */
		r_sub = &sub_dnode->diag_info.t.reg;
		do {
			if (temp->diag_type != (uint32_t)CAM_DIAG_REG) {
				temp = temp->node_next;
				continue;
			}
			r_this = &temp->diag_info.t.reg;
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			v_this = (int32_t)(((r_sub->reg_bus == r_this->reg_bus) ? 2 :
				((r_sub->reg_bus > r_this->reg_bus) ? 1 : 0)) * 16);
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			v_this += (int32_t)(((r_sub->reg_dev == r_this->reg_dev) ? 2 :
				((r_sub->reg_dev > r_this->reg_dev) ? 1 : 0)) * 4);
			//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
			v_this += (int32_t)(((r_sub->reg_addr == r_this->reg_addr) ? 2 :
				((r_sub->reg_addr > r_this->reg_addr) ? 1 : 0)) * 1);
			if (v_this < v_max) {
				temp = last;
				break;
			}
			v_max = v_this;
			llast = last;
			last = temp;
			temp = temp->node_next;
		} while (temp != NULL);

		if (temp != NULL) {
			/* matched: after temp */
			sub_dnode->node_next = temp->node_next;
			temp->node_next = sub_dnode;
		} else if (last != NULL) {
			/* not match: only last */
			if (((uint32_t)v_this & 0x15U) == 0U) {
				sub_dnode->node_next = last;
				if (llast != NULL)
					llast->node_next = sub_dnode;
				if (last == dnode->diag_sub_list)
					dnode->diag_sub_list = sub_dnode;
			} else {
				sub_dnode->node_next = last->node_next;
				last->node_next = sub_dnode;
			}
		} else {
			/* as header */
			sub_dnode->node_next = dnode->diag_sub_list;
			dnode->diag_sub_list = sub_dnode;
		}
	}
	temp = dnode->diag_sub_list;
#else
	sub_dnode->node_next = dnode->diag_sub_list;
	dnode->diag_sub_list = sub_dnode;
	temp = sub_dnode->node_next;
#endif /* CAM_CONFIG_DIAG_MON_OPT_EN */

	while (NULL != temp) {
		if (DIAG_SUB_TYPE(sub_dnode->diag_id) ==
			DIAG_SUB_TYPE(temp->diag_id)) {
			sub_dnode->stype_head = temp;
		}
		temp = temp->node_next;
	}
	// not found same SUB_TYPE
	if (sub_dnode->stype_head == NULL) {
		sub_dnode->stype_head = sub_dnode;
	}
	vin_info("diag_id 0x%x, diag_node %p stype_head %p\n", sub_dnode->diag_id, sub_dnode, sub_dnode->stype_head);
	cam_diag_link_dummy_add(sub_dnode);
	return;
}

static int32_t cam_read_fcnt(diag_node_info_t *node)
{
	int32_t ret = 0, fcnt = 0;
	unsigned char val[4] = {0U};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	ret = hb_vin_i2c_read_block_reg16(node->diag_info.t.reg.reg_bus,
		node->diag_info.t.reg.reg_dev, node->diag_info.t.reg.reg_addr, val, 4U);
	if (ret < 0)
		return ret;
	if (DIAG_REG_IS_LITTLE_ENDIAN(node->diag_info.t.reg.reg_type)) {
		// fcnt = (val[3] << 24 | val[2] << 16 | val[1] << 8 | val[0]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		fcnt = *(uint32_t *)val;
	} else {
		// fcnt = (val[0] << 8 | val[1]) << 16 | (val[2] << 8 | val[3]);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		fcnt = ntohl(*(uint32_t *)val);
	}
	return fcnt;
}

static int32_t cam_get_sensor_fcnt_info(diag_node_info_t *node)
{
	int32_t fcnt = 0, fcnt_init = 0;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	int32_t port = DIAG_SNR_PORT(node->diag_id);
	fcnt_init = cam_read_fcnt(node);
	if (fcnt_init < 0) {
		vin_warn("%d port[%d] get fcnt ret %d\n", __LINE__, port, fcnt_init);
		return -HBN_STATUS_CAM_I2C_OP_ERROR;
	}
	for (int i = 0; i < 3; i++) {
		usleep(500);
		fcnt = cam_read_fcnt(node);
		if (fcnt < 0) {
			vin_warn("%d port[%d] get fcnt ret %d\n", __LINE__, port, fcnt);
			return -HBN_STATUS_CAM_I2C_OP_ERROR;
		}
		if ((fcnt_init != fcnt) && ((fcnt_init + 1) != fcnt)) {
			vin_warn("port[%d] fcnt last read = %d, now read = %d, i = %d\n",
				port, fcnt_init, fcnt, i);
			fcnt_init = fcnt;
			continue;
		} else {
			node->fcnt_tv.fcnt = (uint32_t)fcnt;
			clock_gettime(CLOCK_MONOTONIC_RAW, &node->fcnt_tv.tv);
			vin_dbg("port[%d] fcnt = %d, tv = %ld\n", port,
				node->fcnt_tv.fcnt, node->fcnt_tv.tv.tv_sec * 1000000 + node->fcnt_tv.tv.tv_nsec / 1000);
			return RET_OK;
		}
	}
	vin_warn("port[%d] fcnt reg read make some mistake\n", port);
	return -HBN_STATUS_CAM_I2C_OP_ERROR;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera fps check for FCNT node fault_judging
 *
 * @param[in] node: diag node to check for fps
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t cam_fps_check(diag_node_info_t *node)
{
	uint64_t time_diff = 0;
	int32_t fault = RET_OK;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	float fps = 0.0;
	diag_fcnt_tv_t fcnt_last = node->fcnt_tv;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	int32_t port = DIAG_SNR_PORT(node->diag_id);
	float fps_setting = (float)node->diag_info.t.reg.reg_test;
	fault = cam_get_sensor_fcnt_info(node);
	if (fault < 0) {
		vin_warn("port[%d] read sensor fcnt info ret %d\n", port, fault);
		return fault;
	}
	if (fps_setting == (float)12)
		fps_setting = (float)12.5;
	if ((float)node->fcnt_tv.fcnt < fps_setting) {
		vin_info("port[%d] get fcnt %d too small, skip fps calc\n", port, node->fcnt_tv.fcnt);
		return RET_OK;
	}
	time_diff =
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
		(uint64_t)(node->fcnt_tv.tv.tv_sec - fcnt_last.tv.tv_sec) * 1000000u +
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		(node->fcnt_tv.tv.tv_nsec - fcnt_last.tv.tv_nsec) / 1000u;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1.01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8.01
	fault = (int32_t)(node->stype_head->diag_status >> (uint32_t)DIAG_SUB_ID(node->diag_id)) & DIAG_BIT(0);
	if (time_diff > 1000000u) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7.01
		fps = (node->fcnt_tv.fcnt - fcnt_last.fcnt) * 1000000.0 / time_diff;
		vin_dbg("port[%d] read fps: %f\n", port, fps);
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
		if (fps < (fps_setting - 1) || fps > (fps_setting + 1)) {
			vin_warn("port[%d] fps check last_fcnt:%d, new_fcnt:%d, time_diff:%ld, set fps: %.01f, read fps: %f\n",
				port, fcnt_last.fcnt, node->fcnt_tv.fcnt, time_diff, fps_setting, fps);
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4.01
			if (fps < (fps_setting - 3) || fps > (fps_setting + 3)) {
				fault = 1;
			} else {
				fault = 0;
			}
		} else {
			fault = 0;
		}
	} else {
		node->fcnt_tv = fcnt_last;
	}
	return fault;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief camera diag node register
 *
 * @param[in] diag_node: diag node to register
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
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
 //coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
int32_t cam_diag_node_register(diag_node_info_t *diag_node)
{
	int32_t ret = -1;
	cam_diag_mon_s *diag_mon;
	uint32_t diag_node_type;

	if (diag_node == NULL || g_cam_diag_mgr == NULL) {
		vin_err("failed to register diag_node, args is NULL\n");
		return ret;
	}

	if (diag_mask_disabled(diag_node)) {
		return RET_OK;
	}

	if (invalid_diag_node(diag_node)) {
		vin_info("invalid diag node subtype %d\n", DIAG_SUBTYPE(diag_node->diag_id));
		return -HBN_STATUS_CAM_INVALID_PARAMETER;
	}
	if (diag_node->diag_type == (uint32_t)CAM_DIAG_GPIO) {
		diag_node_type = diag_node->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu;
		if (diag_node_type == (uint32_t)CAM_DES || diag_node_type == (uint32_t)CAM_POC || diag_node_type == (uint32_t)CAM_TXS) {
			diag_mon = &g_cam_diag_mgr->mon_gpio[CAM_DIAG_LOCAL];
		} else if (diag_node_type == (uint32_t)CAM_SNR || diag_node_type == (uint32_t)CAM_SER) {
			diag_mon = &g_cam_diag_mgr->mon_gpio[CAM_DIAG_REMOTE];
		} else {
			vin_err("not support diag_attr %d\n", diag_node->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu);
			return ret;
		}
	} else if (diag_node->diag_type == (uint32_t)CAM_DIAG_EGPIO) {
		diag_node_type = diag_node->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu;
		if (diag_node_type == (uint32_t)CAM_DES || diag_node_type == (uint32_t)CAM_POC || diag_node_type == (uint32_t)CAM_TXS) {
			diag_mon = &g_cam_diag_mgr->mon_egpio[CAM_DIAG_LOCAL];
		} else if (diag_node_type == (uint32_t)CAM_SNR || diag_node_type == (uint32_t)CAM_SER) {
			diag_mon = &g_cam_diag_mgr->mon_egpio[CAM_DIAG_REMOTE];
		} else {
			vin_err("not support diag_attr %d\n", diag_node->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu);
			return ret;
		}
	} else if (diag_node->diag_type == (uint32_t)CAM_DIAG_REG) {
		diag_mon = &g_cam_diag_mgr->mon_reg[diag_node->diag_info.t.reg.reg_bus];
		cam_diag_insert_sort_node(diag_mon, diag_node);
		cam_diag_link_dummy_add(diag_node);
		return RET_OK;
	} else {
		vin_err("not support diag_type %d\n", diag_node->diag_type);
		return ret;
	}

	cam_diag_add_node(diag_mon, diag_node);
	cam_diag_link_dummy_add(diag_node);
	return RET_OK;
}

void set_diag_thread_status(int32_t value)
{
	if (g_cam_diag_mgr == NULL) {
		return;
	}
	g_cam_diag_mgr->diag_run = value;
}

static int32_t cam_diag_put_nodes(diag_node_info_t *node)
{
	int32_t ret = RET_OK;
	diag_node_pool_t *pool;

	if (g_cam_diag_mgr == NULL) {
		vin_err("g_cam_diag_mgr is NULL");
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	}

	pool = &g_cam_diag_mgr->node_pool;

	pthread_mutex_lock(&pool->lock);
	memset(node, 0x0, sizeof(diag_node_info_t));
	pthread_mutex_unlock(&pool->lock);

	vin_dbg("put nodes done\n");
	return ret;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
static int32_t diag_subnode_unregister(diag_node_info_t *sub_list)
{
	int32_t ret = RET_OK;
	if (sub_list == NULL)
	    return ret;
	diag_node_info_t *dnode = sub_list;
	diag_node_info_t *tmpnode = NULL;
	while (dnode != NULL) {
	    vin_dbg("bus %d dev 0x%x addr 0x%x, reg_mask 0x%x\n",dnode->diag_info.t.reg.reg_bus,
			dnode->diag_info.t.reg.reg_dev, dnode->diag_info.t.reg.reg_addr, dnode->diag_info.t.reg.reg_mask);
	    tmpnode = dnode->node_next;
	    ret = cam_diag_put_nodes(dnode);
	    if (ret < 0) {
	            vin_err("cam_diag_put_nodes fail\n");
	            return -HBN_STATUS_CAM_INVALID_NODE;
	    }
	    dnode = tmpnode;
	}
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t cam_diag_desnode_unregister_with_busnum(int32_t deserial_index, uint32_t bus_num)
{
	int32_t ret = RET_OK;
	if (g_cam_diag_mgr == NULL)
		return ret;
	struct list_node *node, *node_n;
	diag_node_info_t *dnode = NULL;
	int32_t gpio_fd;
	struct cam_diag_mon *mon_reg = NULL;
	struct cam_diag_mon *mon_gpio = &g_cam_diag_mgr->mon_gpio[CAM_DIAG_LOCAL];
	struct cam_diag_mon *mon_egpio = &g_cam_diag_mgr->mon_egpio[CAM_DIAG_LOCAL];
//destroy gpio node
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	if (mon_gpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> (_DIAG_DEVINDEX_SHIFT + _DIAG_DEV_RX_SHIFT)) & 0xfu) == (uint32_t)deserial_index
				&& ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu) == (uint32_t)CAM_DES)){
				vin_dbg("index %d pin %d\n", mon_gpio->index, dnode->diag_info.t.gpio.gpio_index);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
				if (gpio_fd > 0) {
					mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index, dnode->diag_info.t.gpio.gpio_fd);
				}
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
//destroy egpio node
	dlist_nodes = &mon_egpio->dlist_nodes;
	if (mon_egpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> (_DIAG_DEVINDEX_SHIFT + _DIAG_DEV_RX_SHIFT)) & 0xfu) == (uint32_t)deserial_index
				&& ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu) == (uint32_t)CAM_DES)){
				vin_dbg("index %d pin %d\n", mon_egpio->index, dnode->diag_info.t.gpio.gpio_index);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
				if (gpio_fd > 0) {
					mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index, dnode->diag_info.t.gpio.gpio_fd);
				#ifdef __QNX__
					vin_dbg("gpio %d irq index %d unregister\n", dnode->diag_info.t.gpio.gpio_index,
							dnode->diag_info.t.gpio.irq_index);
					gpio_irq_unregister(dnode->diag_info.t.gpio.gpio_index,
								dnode->diag_info.t.gpio.irq_index);
					dnode->diag_info.t.gpio.gpio_fd = -1;
				#endif
				}
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
//destroy reg node
	if (bus_num >= CAM_IIC_BUS_NUM) {
		vin_err("bus%d is wrong\n", bus_num);
		return -HBN_STATUS_CAM_INVALID_NODE;
	}
	mon_reg = &g_cam_diag_mgr->mon_reg[bus_num];
	dlist_nodes = &mon_reg->dlist_nodes;
	if (mon_reg->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> (_DIAG_DEVINDEX_SHIFT + _DIAG_DEV_RX_SHIFT)) & 0xfu) == (uint32_t)deserial_index
				&& ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu) == (uint32_t)CAM_DES)){
				vin_dbg("index %d bus %d dev 0x%x addr 0x%x\n",
					mon_reg->index, dnode->diag_info.t.reg.reg_bus,
					dnode->diag_info.t.reg.reg_dev,
					dnode->diag_info.t.reg.reg_addr);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
err_del:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t cam_diag_camnode_unregister_with_busnum(int32_t cam_index, int32_t deserial_index, uint32_t bus_num)
{
	int32_t ret = RET_OK;
	if (g_cam_diag_mgr == NULL)
		return ret;
	struct list_node *node, *node_n;
	diag_node_info_t *dnode = NULL;
	int32_t gpio_fd;
	struct cam_diag_mon *mon_reg = NULL;
	struct cam_diag_mon *mon_gpio = &g_cam_diag_mgr->mon_gpio[CAM_DIAG_REMOTE];
	struct cam_diag_mon *mon_egpio = &g_cam_diag_mgr->mon_egpio[CAM_DIAG_REMOTE];
//destroy gpio node
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	if (mon_gpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> _DIAG_DEVINDEX_SHIFT) & 0xfu) == ((uint32_t)cam_index + 1u)
				&& (((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT) & 0xfu) == (uint32_t)CAM_SNR
				|| ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT) & 0xfu) == (uint32_t)CAM_SER)){
				vin_dbg("index %d pin %d\n", mon_gpio->index, dnode->diag_info.t.gpio.gpio_index);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
				if (gpio_fd > 0) {
					mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index, dnode->diag_info.t.gpio.gpio_fd);
				}
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
//destroy egpio node
	dlist_nodes = &mon_egpio->dlist_nodes;
	if (mon_egpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> _DIAG_DEVINDEX_SHIFT) & 0xfu) == ((uint32_t)cam_index + 1u)
				&& (((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT) & 0xfu) == (uint32_t)CAM_SNR
				|| ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT) & 0xfu) == (uint32_t)CAM_SER)){
				vin_dbg("index %d pin %d\n", mon_egpio->index, dnode->diag_info.t.gpio.gpio_index);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
				if (gpio_fd > 0) {
					mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index, dnode->diag_info.t.gpio.gpio_fd);
				#ifdef __QNX__
					vin_dbg("gpio %d irq index %d unregister\n", dnode->diag_info.t.gpio.gpio_index,
							dnode->diag_info.t.gpio.irq_index);
					gpio_irq_unregister(dnode->diag_info.t.gpio.gpio_index,
								dnode->diag_info.t.gpio.irq_index);
					dnode->diag_info.t.gpio.gpio_fd = -1;
				#endif
				}
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
//destroy reg node
	if (bus_num >= CAM_IIC_BUS_NUM) {
		vin_err("bus%d is wrong\n", bus_num);
		return -HBN_STATUS_CAM_INVALID_NODE;
	}
	mon_reg = &g_cam_diag_mgr->mon_reg[bus_num];
	dlist_nodes = &mon_reg->dlist_nodes;
	if (mon_reg->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> _DIAG_DEVINDEX_SHIFT) & 0xfu) == ((uint32_t)cam_index + 1u)
				&& (((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT) & 0xfu) == (uint32_t)CAM_SNR
				|| ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT) & 0xfu) == (uint32_t)CAM_SER)){
				vin_dbg("index %d bus %d dev 0x%x addr 0x%x\n",
					mon_reg->index, dnode->diag_info.t.reg.reg_bus,
					dnode->diag_info.t.reg.reg_dev,
					dnode->diag_info.t.reg.reg_addr);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
err_del:
	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7.01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t cam_diag_txsnode_unregister_with_busnum(int32_t txs_index, uint32_t bus_num)
{
	int32_t ret = RET_OK;
	if (g_cam_diag_mgr == NULL)
		return ret;
	struct list_node *node, *node_n;
	diag_node_info_t *dnode = NULL;
	int32_t gpio_fd;
	struct cam_diag_mon *mon_reg = NULL;
	struct cam_diag_mon *mon_gpio = &g_cam_diag_mgr->mon_gpio[CAM_DIAG_LOCAL];
	struct cam_diag_mon *mon_egpio = &g_cam_diag_mgr->mon_egpio[CAM_DIAG_LOCAL];
//destroy gpio node
	struct diag_mon_list *dlist_nodes = &mon_gpio->dlist_nodes;
	if (mon_gpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> (_DIAG_DEVINDEX_SHIFT + _DIAG_DEV_RX_SHIFT)) & 0xfu) == (uint32_t)txs_index
				&& ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu) == (uint32_t)CAM_TXS)){
				vin_dbg("index %d pin %d\n", mon_gpio->index, dnode->diag_info.t.gpio.gpio_index);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
				if (gpio_fd > 0) {
					mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index, dnode->diag_info.t.gpio.gpio_fd);
				#ifdef __QNX__
					vin_dbg("gpio %d irq index %d unregister\n", dnode->diag_info.t.gpio.gpio_index,
							dnode->diag_info.t.gpio.irq_index);
					gpio_irq_unregister(dnode->diag_info.t.gpio.gpio_index,
								dnode->diag_info.t.gpio.irq_index);
					dnode->diag_info.t.gpio.gpio_fd = -1;
				#endif
				}
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
//destroy egpio node
	dlist_nodes = &mon_egpio->dlist_nodes;
	if (mon_egpio->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> (_DIAG_DEVINDEX_SHIFT + _DIAG_DEV_RX_SHIFT)) & 0xfu) == (uint32_t)txs_index
				&& ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu) == (uint32_t)CAM_TXS)){
				vin_dbg("index %d pin %d\n", mon_egpio->index, dnode->diag_info.t.gpio.gpio_index);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				gpio_fd = dnode->diag_info.t.gpio.gpio_fd;
				if (gpio_fd > 0) {
					mon_close_gpio_file(dnode->diag_info.t.gpio.gpio_index, dnode->diag_info.t.gpio.gpio_fd);
				#ifdef __QNX__
					vin_dbg("gpio %d irq index %d unregister\n", dnode->diag_info.t.gpio.gpio_index,
							dnode->diag_info.t.gpio.irq_index);
					gpio_irq_unregister(dnode->diag_info.t.gpio.gpio_index,
								dnode->diag_info.t.gpio.irq_index);
					dnode->diag_info.t.gpio.gpio_fd = -1;
				#endif
				}
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
//destroy reg node
	if (bus_num >= CAM_IIC_BUS_NUM) {
		vin_err("bus%d is wrong\n", bus_num);
		return -HBN_STATUS_CAM_INVALID_NODE;
	}
	mon_reg = &g_cam_diag_mgr->mon_reg[bus_num];
	dlist_nodes = &mon_reg->dlist_nodes;
	if (mon_reg->mgr->diag_run) {
		pthread_mutex_lock(&dlist_nodes->list_lock);
		list_for_each_safe(node, node_n, &dlist_nodes->dlist) {
			dnode = (diag_node_info_t *) node;
			if (((dnode->diag_id >> (_DIAG_DEVINDEX_SHIFT + _DIAG_DEV_RX_SHIFT)) & 0xfu) == (uint32_t)txs_index
				&& ((dnode->diag_id >> _DIAG_DEVTYPE_SHIFT & 0xfu) == (uint32_t)CAM_TXS)){
				vin_dbg("index %d bus %d dev 0x%x addr 0x%x\n",
					mon_reg->index, dnode->diag_info.t.reg.reg_bus,
					dnode->diag_info.t.reg.reg_dev,
					dnode->diag_info.t.reg.reg_addr);
				ret = diag_subnode_unregister(dnode->diag_sub_list);
				if (ret < 0) {
					vin_err("diag_subnode_unregister fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
				diag_list_del((struct list_node *)dnode);
				ret = cam_diag_put_nodes(dnode);
				if (ret < 0) {
					vin_err("cam_diag_put_nodes fail\n");
					pthread_mutex_unlock(&dlist_nodes->list_lock);
					ret = -HBN_STATUS_CAM_INVALID_NODE;
					//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1.01
					goto err_del;
				}
			}
			if (node_n == NULL) {
				break;
			}
		}
		//destroy nodes
		pthread_mutex_unlock(&dlist_nodes->list_lock);
	}
err_del:
	return ret;
}