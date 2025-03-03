/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/


#include <linux/module.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <linux/poll.h>
#include <linux/platform_device.h>

#include "hobot_dev_vin_node.h"
#include "hobot_vin_node_ops.h"
#include "hobot_vpf_manager.h"
#include "vio_node_api.h"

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
static s32 hobot_vin_node_probe(struct platform_device *pdev)
{
	s32 ret;
	u32 i;
	struct j6_vin_node_dev *vin_node;
	struct device *dev;
#ifdef CONFIG_OF
	struct device_node *dnode;
#endif

	dev = &pdev->dev;
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	vin_node = (struct j6_vin_node_dev *)devm_kzalloc(dev, sizeof(struct j6_vin_node_dev), GFP_KERNEL);
	if (vin_node == NULL) {
		dev_err(dev, "vin_node is NULL");
		return -ENOMEM;
	}
	vin_node->osdev.pdev = pdev;

#ifdef CONFIG_OF
	dnode = dev->of_node;
	ret = of_property_read_u32(dnode, "id", &vin_node->hw_id);
	if (ret < 0)
		dev_err(dev, "id read is fail(%d)", ret);
#endif
	//ret = vin_node_device_node_init(vin_node);
	if (ret < 0) {
		vio_err("vin_node_device_node_init fail\n");
		return ret;
	}
	platform_set_drvdata(pdev, (void *)vin_node);
	osal_mutex_init(&vin_node->mlock);  /*PRQA S 3334*/
	osal_atomic_set(&vin_node->open_cnt, 0);

	for (i = 0; i < (u32)VIN_MAX_DEVICES; i++) {
		vin_node->vin_ops[i] = &g_vin_ops[vin_node->hw_id][i];
	}
	g_vin_node_dev[vin_node->hw_id] = vin_node;
	vio_info("%s hw_id %d done\n", __func__, vin_node->hw_id);
	dev_info(dev, "[FRT:D] %s(%d)\n", __func__, ret);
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

	devm_kfree(dev, (void *)vin_node);
	dev_info(dev, "%s\n", __func__);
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


static const struct of_device_id hobot_vin_node_match[] = {
	{
		.compatible = "hobot,j6-vin_node",
	},
	{},
};

static const struct dev_pm_ops hobot_vin_node_pm_ops = {
	.suspend = hobot_vin_node_suspend,
	.resume = hobot_vin_node_resume,
	.runtime_suspend = hobot_vin_node_runtime_suspend,
	.runtime_resume = hobot_vin_node_runtime_resume,
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, hobot_vin_node_match);

static struct platform_driver hobot_vin_node_driver = {
	.probe = hobot_vin_node_probe,
	.remove = hobot_vin_node_remove,
	.driver = {
		.name = MODULE_NAME,
		.owner = THIS_MODULE,
		.pm = &hobot_vin_node_pm_ops,
		.of_match_table = hobot_vin_node_match,
	}
};


/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief VIN_NODE driver initialization function
 * @retval 0: success
 * @retval <0: fail
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t __init hobot_vin_node_init(void)
{
	int32_t ret = platform_driver_register(&hobot_vin_node_driver);
	if (ret != 0)
		vio_err("J6 vin_node register failed: %d\n", ret);

	return ret;
}

late_initcall(hobot_vin_node_init);  /*PRQA S 0605*/

/**
 * @NO{S10E01C01}
 * @ASIL{B}
 * @brief VIN_NODE driver exit function
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void __exit hobot_vin_node_exit(void)
{
	platform_driver_unregister(&hobot_vin_node_driver);
}

module_exit(hobot_vin_node_exit); /*PRQA S 0605*/
MODULE_AUTHOR("Wang Fenfen<fenfen.wang@horizon.com>");
MODULE_DESCRIPTION("J6 VIN_NODE driver");
MODULE_LICENSE("GPL");



