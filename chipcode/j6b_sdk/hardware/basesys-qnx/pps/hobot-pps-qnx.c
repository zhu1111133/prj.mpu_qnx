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
 *	> Func: HOBOT pps driver
 **************************************************************************/
/**
 * @file hb-pps-qnx.c
 *
 * @NO{S17E04C02}
 * @ASIL{B}
 */

#include <osal_log_ctx.h>
#include "hobot-pps.h"

extern int32_t hobot_pps_probe(struct platform_device *pdev);
int main(int argc, char **argv)
{
    struct platform_device *pdev = NULL;

    pdev = qnx_drv_register_device(NULL, "hobot-pps", hobot_pps_probe);
    if (pdev != NULL) {
        pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
        pr_err("Can not find pps device\n");
        return -1;
    }

    while(1) {
        osal_msleep(1000);
    }

    //coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return 0;
}
