
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2024 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "hb_wdt.h"

extern int32_t hb_wdt_drv_probe(struct platform_device *pdev);
int main(int argc, char **argv)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "snps,hb_wdt", hb_wdt_drv_probe);
	if (pdev) {
		pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		pr_err("Can not find watchdog device\n");
        return -1;
	}

	while(1) {
		osal_msleep(1000);
	}

	return 0;
}
