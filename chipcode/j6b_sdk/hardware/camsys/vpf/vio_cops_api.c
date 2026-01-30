/**
 * @file: vio_cops_api.c
 * @
 * @NO{S090E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "vio_node_api.h"
#include "vio_cops_api.h"
#include "hobot_vpf_manager.h"

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Register callback ops;
 * @param[in] *vio_cops: point to structe vio_callback_ops instance;
 * @param[in] module_id: module id;
 * @param[in] ctype: cops_type enum;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_register_callback_ops(struct vio_callback_ops *vio_cops, u32 module_id, enum cops_type ctype)
{
	struct vio_callback_ops *vcops = NULL;
	struct hobot_vpf_dev *vpf_dev;

	if (vio_cops == NULL) {
		vio_err("%s: vio_cops is NULL\n", __func__);
		return -EINVAL;
	}

	if (ctype >= COPS_NUM) {
		vio_err("%s: wrong input parameters ctype(%d)", __func__, ctype);
		return -EINVAL;
	}

	vpf_dev = vpf_get_drvdata();
	if (module_id == CAMSYS_MODULE)
		vcops = &vpf_dev->sys_cops[ctype];
	else
		vcops = &vpf_dev->vio_cops[module_id][ctype];

	if (vcops == NULL) {
		vio_err("%s: wrong input parameters module_id(%d)", __func__, module_id);
		return -EINVAL;
	}

	osal_mutex_lock(&vpf_dev->mlock);
	vcops->cops = vio_cops->cops;
	osal_mutex_unlock(&vpf_dev->mlock);

	return 0;
}
EXPORT_SYMBOL(vio_register_callback_ops);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Unregister callback ops;
 * @param[in] module_id: module id;
 * @param[in] ctype: cops_type enum;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
void vio_unregister_callback_ops(u32 module_id, enum cops_type ctype)
{
	struct vio_callback_ops *vio_cops = NULL;
	struct hobot_vpf_dev *vpf_dev;

	if (ctype >= COPS_NUM) {
		vio_err("%s: wrong input parameters ctype(%d)", __func__, ctype);
		return;
	}

	vpf_dev = vpf_get_drvdata();
	if (module_id == CAMSYS_MODULE)
		vio_cops = &vpf_dev->sys_cops[ctype];
	else
		vio_cops = &vpf_dev->vio_cops[module_id][ctype];

	if (vio_cops == NULL) {
		vio_err("%s: wrong input parameters module_id(%d)", __func__, module_id);
		return;
	}

	osal_mutex_lock(&vpf_dev->mlock);
	vio_cops->cops = vio_cops->empty_ops;
	osal_mutex_unlock(&vpf_dev->mlock);
}
EXPORT_SYMBOL(vio_unregister_callback_ops);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Unregister callback ops;
 * @param[in] *empty_ops: point to empty ops instance;
 * @param[in] module_id: module id;
 * @param[in] ctype: cops_type enum;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
// coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void *vio_get_callback_ops(void *empty_ops, u32 module_id, enum cops_type ctype)
{
	struct vio_callback_ops *vio_cops = NULL;
	struct hobot_vpf_dev *vpf_dev;

	if (empty_ops == NULL) {
		vio_err("%s: empty_ops is NULL\n", __func__);
		return NULL;
	}

	if (ctype >= COPS_NUM) {
		vio_err("%s: wrong input parameters ctype(%d)", __func__, ctype);
		return NULL;
	}

	vpf_dev = vpf_get_drvdata();
	if (module_id == CAMSYS_MODULE)
		vio_cops = &vpf_dev->sys_cops[ctype];
	else
		vio_cops = &vpf_dev->vio_cops[module_id][ctype];

	if (vio_cops == NULL) {
		vio_err("%s: wrong input parameters module_id(%d)", __func__, module_id);
		return NULL;
	}

	osal_mutex_lock(&vpf_dev->mlock);
	if ((vio_cops->cops == NULL) || (vio_cops->cops == vio_cops->empty_ops))
		vio_cops->cops = empty_ops;
	vio_cops->empty_ops = empty_ops;
	osal_mutex_unlock(&vpf_dev->mlock);

	return vio_cops;
}
EXPORT_SYMBOL(vio_get_callback_ops);/*PRQA S 0605,0307*/
