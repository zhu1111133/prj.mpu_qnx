//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#include <errno.h>
#include "ynr.h"
#include "hbn_vpf_interface.h"
#include "vpm_pipeline.h"
#include "ynr_vnode.h"

/**
 * @file ynr.c 
 *
 * @NO{S09E06C01U}
 * @ASIL{B}
 */

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief create pym entity
 *
 * @param[in] uint32_t pipeline_id: pipeline id 
 * @param[out] None
 *
 * @retval handle of pym entity: Success
 * @retval NULL: Fail
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

ynr_entity_t *ynr_entity_create(uint32_t pipeline_id)
{
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	ynr_entity_t *me = (ynr_entity_t *)osal_malloc(sizeof(ynr_entity_t)); /*PRQA S 2707, 5118*/

	if (me != NULL) {
		(void)memset((void *)me, 0, sizeof(ynr_entity_t));
		me->pipeline_id = pipeline_id;
		vio_log("pipe:%u  ynr entity_create done \n", pipeline_id);
	} else {
		/*! <explain> ynr entity create failed*/
		vio_err("pipe:%u  ynr entity create failed \n", pipeline_id);
		return NULL;
	}
	return me;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief destroy ynr entity
 *
 * @param[in] ynr_entity_t *handle: ynr entity handle
 * @param[out] None
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

void ynr_entity_destroy(ynr_entity_t *ynr_handle)
{
	uint32_t pipeline_id;

	if (ynr_handle == NULL) {
		vio_log("ynr_entity_destroy in but null\n");
		return;
	}
	pipeline_id = ynr_handle->pipeline_id;
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	free((void *)ynr_handle); /*PRQA S 5118*/

	vio_log("pipe:%u ynr_entity_destroy.\n", pipeline_id);
}

/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief init ynr entity
 *
 * @param[in] ynr_entity_t *handle: ynr entity handle
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t ynr_entity_init(ynr_entity_t *handle)
{
	int32_t ret = 0;
	return ret;
}
/**
 * @NO{S09E06C01}
 * @ASIL{B}
 * @brief deinit ynr entity
 *
 * @param[in] ynr_entity_t *handle: ynr entity handle
 * @param[out] None
 *
 * @retval zero: Success
 * @retval Less than zero: Fail, return error code
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */

int32_t ynr_entity_deinit(ynr_entity_t *handle)
{
	int32_t ret = 0;
	return ret;
}
