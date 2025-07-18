/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/


#include "hobot_dev_vin_node.h"
#include "hobot_vin_node_ops.h"
#include "hobot_vpf_manager.h"
#include "vio_node_api.h"
#include "camsys.h"

#include "osal.h"

#define MODULE_NAME "VIN_NODE"

/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief: Vin_node driver detection registration function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 hobot_vin_node_probe(struct platform_device *pdev)
{
	s32 ret;
	u32 i;
	struct j6_vin_node_dev *vin_node;
	struct device *dev;
	struct device_node *dnode;


	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node = (struct j6_vin_node_dev *)osal_kzalloc(sizeof(struct j6_vin_node_dev), OSAL_KMALLOC_ATOMIC);
	if (vin_node == NULL) {
		vio_err("vin_node is NULL");
		return -ENOMEM;
	}

	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &vin_node->hw_id);
	if (ret < 0)
		vio_err("id read is fail(%d)", ret);

	platform_set_drvdata(pdev, (void *)vin_node);
	osal_mutex_init(&vin_node->mlock);  /*PRQA S 3334*/
	osal_atomic_set(&vin_node->open_cnt, 0);

	for (i = 0; i < (u32)VIN_MAX_DEVICES; i++) {
		vin_node->vin_ops[i] = &g_vin_ops[vin_node->hw_id][i];
	}
	g_vin_node_dev[vin_node->hw_id] = vin_node;
	vio_info("%s hw_id %d done\n", __func__, vin_node->hw_id);
	vio_info("[FRT:D] %s(%d)\n", __func__, ret);
	return 0;
}

/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief: Vin_node driver removal function
 * @retval 0: success
 * @retval <0: fail
 * @param[in] *pdev: platform_device
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 hobot_vin_node_remove(struct platform_device *pdev)
{
	s32 ret = 0;
	struct j6_vin_node_dev *vin_node;
	struct device *dev;

	if (pdev == NULL) {
		vio_err("%s: pdev = NULL\n", __func__);
		return -EFAULT;
	}

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node = (struct j6_vin_node_dev *)platform_get_drvdata(pdev);

	osal_kfree((void *)vin_node);
	vio_info("%s\n", __func__);
	return ret;
}


/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief vin_node sleep processing function
 * @retval 0: success
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vin_node_suspend(struct device *dev)
{
	vio_dbg("%s %d\n", __func__, __LINE__);
	return 0;
}

/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief Wake-up function of VIN_NODE
 * @retval 0: success
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vin_node_resume(struct device *dev)
{
	vio_dbg("%s %d\n", __func__, __LINE__);
	return 0;
}

/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief vin_node's runtime sleep processing function
 * @retval 0: success
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vin_node_runtime_suspend(struct device *dev)
{
	vio_dbg("%s %d\n", __func__, __LINE__);
	return 0;
}

/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief Wake-up runtime function of VIN_NODE
 * @retval 0: success
 * @param[in] *dev: device abstraction
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t hobot_vin_node_runtime_resume(struct device *dev)
{
	vio_dbg("%s %d\n", __func__, __LINE__);
	return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void *hobot_vin_node_thread(void *arg)
{

	u32 index;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct camsys_thread_entity* vin_node_entity = (struct camsys_thread_entity *)arg;
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
	static char vin_of_node[VIN_NODE_MAX_NUM][32] = {"vin_node0", "vin_node1", "vin_node4"};
#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
	static char vin_of_node[VIN_NODE_MAX_NUM][32] = {"vin_node0", "vin_node4"};
#endif
	struct platform_device *pdev = NULL;

	index = vin_node_entity->index;
	if ((int)index > VIN_NODE_MAX_NUM) {
		vio_err("vin_node init index %d not support\n", index);
		return NULL;
	}

	pdev = qnx_drv_register_device(vin_of_node[index], NULL, hobot_vin_node_probe);
	if (pdev != NULL) {
		vio_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		vio_err("Can not find vin_node%d device\n", index);
		return NULL;
	}

	vin_node_entity->func_driver_remove = hobot_vin_node_remove;
	vin_node_entity->pdev[index] = pdev;

	return NULL;
}
