
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "osal_log_ctx.h"
#include "rtc-j6.h"

extern int32_t j6_rtc_probe(struct platform_device *pdev);
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(int argc, char **argv)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,j6-rtc", j6_rtc_probe);
	if (pdev != NULL) {
		pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		pr_err("Can not find rtc device\n");
        return -1;
	}

	while(1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}
