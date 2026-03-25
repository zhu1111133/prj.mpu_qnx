//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <osal.h>
#include "hobot-uio.h"
#include "test_libs.h"
#include <of_fdt.h>
#include "diag_lib_osal.h"

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern struct user_stl_run g_stl_array[USER_STL_MAX];
static int32_t hobot_uio_probe(struct platform_device *pdev)
{
    struct resource *res;
    uint32_t module_id;
    int32_t ret;
    void __iomem *access_addr = NULL;
    int32_t access_size;
    struct device *dev = &pdev->dev;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (res == NULL) {
        pr_err("[hobot-uio] failed to get res failed\n");
        return -ENOENT;
    }

    // ret = of_property_read_string(uio_dev->of_node, "tag", &name);
    // if (ret) {
    //     printf(pdev->dev, "[hobot-uio] failed to get tag properity\n");
    //     return -EIO;
    // }
    ret = of_property_read_u32(dev->of_node, "module-id", &module_id);
    if (ret) {
        pr_err("[hobot-uio] failed to get module-id properity\n");
        return -EIO;
    }

    access_addr = devm_ioremap_resource(&pdev->dev, res);
    if (IS_ERR(access_addr)) {
        pr_err("devm_ioremap_resource failed");
        return -2;
    }
    access_size = (int32_t)res->end - (int32_t)res->start;

    for (int32_t i = 0; i < USER_STL_MAX; i++) {
        if(g_stl_array[i].module_id == module_id) {
            g_stl_array[i].access_addr = access_addr;
            g_stl_array[i].access_size = access_size;
        }
    }

    return 0;

}

int32_t hobot_uio_init()
{
    struct platform_device *pdev;
    pdev = qnx_drv_register_device(NULL, "hobot-uio", hobot_uio_probe);
	if (pdev == NULL) {
		pr_warn("hobot uio probe Empty! Check DTS!\n");
        return -1;
	}
    return 0;
}



