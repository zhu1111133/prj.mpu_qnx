/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/***************************************************************************
 *	> File Name: hb_apbtimer_qnx.c
 *	> Author: bian.wu
 *	> Mail: bian.wu@horizon.cc
 *	> Created Time: 2024-10-04
 *	> Func: HOBOT apbtimer driver
 **************************************************************************/
/**
 * @file hb_apbtimer_qnx.c
 *
 * @NO{S17E04C02}
 * @ASIL{B}
 */

#include "hb_apbtimer.h"

extern const struct file_operations fops;
/************************************ Driver Operations Part **************************************/
/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief alloc char device
 * @param[in] apb_counter: potiner to struct counter
 * @param[in] name: device name
 * @param[out] None
 * @retval 0:success, others:failed
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t hb_apbtimer_alloc_chardev(counter_t* apb_counter, const char *name)
{
	int32_t ret;
	dev_t devno = apb_counter->counter_index;

	ret =  qnx_drv_register_ops(&apb_counter->cdev, name, devno, &fops);
	if (ret) {
		DEBUG("Failed Register char device %s", name);
		return -1;
	}
	apb_counter->devno = devno;

	return 0;
}

/**
 * @NO{S17E04C02U}
 * @ASIL{B}
 * @brief free char device
 * @param[in] apb_counter: potiner to struct counter
 * @param[out] None
 * @retval None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void hb_apbtimer_free_chardev(counter_t* apb_counter)
{
	/* free the resources we register last time */
	qnx_drv_unregister(&apb_counter->cdev);
}

extern int32_t hb_apbtimer_probe(struct platform_device *pdev);
int main(int argc, char **argv)
{
    struct platform_device *pdev = NULL;

    pdev = qnx_drv_register_device(NULL, "hobot,hb-timer", hb_apbtimer_probe);
    if (pdev != NULL) {
        DEBUG("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
        DEBUG("Can not find apbtimer device\n");
        return -1;
    }

    while(1) {
        osal_msleep(1000);
    }

    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return 0;
}
