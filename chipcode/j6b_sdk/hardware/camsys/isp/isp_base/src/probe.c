/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#include "system_chardev.h"
#include "init.h"
#include "hb_comm_isp.h"
#ifdef __linux__
#include <linux/platform_device.h>
#elif defined(__QNX__)
#include "camsys.h"
#endif
#include "isp.h"
#include "osal.h"

int32_t isp_suspend(struct device *dev)
{
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	p_hw_ctx = (isp_hw_ctx_t *)dev_get_drvdata(dev);

	if (osal_atomic_read(&p_hw_ctx->isp_open_cnt) != 0) {
		LOG(LOG_ERR, "faild! device node cnt = %d\n", osal_atomic_read(&p_hw_ctx->isp_open_cnt));
		return HB_FAILURE;
	}

	LOG(LOG_WARNING, "[hw%d]isp_suspend ok!\n", p_hw_ctx->hw_id);

	return HB_SUCCESS;
}

static int32_t isp_resume(struct device *dev)
{
	return HB_SUCCESS;
}

#ifdef __linux__
static const struct of_device_id isp_dt_match[] = {
	{ .compatible = "hobot,isp" },
	{}
};

MODULE_DEVICE_TABLE(of, isp_dt_match);


static int32_t isp_runtime_suspend(struct device *dev)
{
	return HB_SUCCESS;
}

static int32_t isp_runtime_resume(struct device *dev)
{
	return HB_SUCCESS;
}


static const struct dev_pm_ops isp_pm_ops = {
	.suspend = isp_suspend,
	.resume = isp_resume,
	.runtime_suspend = isp_runtime_suspend,
	.runtime_resume = isp_runtime_resume,
};


static struct platform_driver isp_platform_driver = {
	.probe = isp_platform_probe,
	.remove = fw_module_remove,
	.driver = {
		.name = "hobot,isp",
		.owner = THIS_MODULE,
		.pm = &isp_pm_ops,
		.of_match_table = isp_dt_match,
	},
};


/**
 * @brief      Kernel module entry point
 *
 */

static int32_t __init fw_module_init(void)
{
	int32_t ret = platform_driver_register(&isp_platform_driver);
	if (ret != 0)
		vio_err("platform_driver_register failed: %d\n", ret);

	return ret;
}

late_initcall(fw_module_init); /*PRQA S 0605*/

static void __exit fw_module_exit(void)
{
	platform_driver_unregister(&isp_platform_driver);
}

module_exit(fw_module_exit);

MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("Chris K");
#endif
#ifdef __QNX__
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
static char isp_of_node[ISP_IP_MAX][32] = {"isp"};
#elif defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
static char isp_of_node[ISP_IP_MAX][32] = {"isp", "isp_hw1"};
#endif

void *isp_thread(void *arg)
{
        u32 index;
        int ret = 0;
        char path[128];
        struct platform_device *pdev = NULL;
        struct camsys_thread_entity* isp_entity = (struct camsys_thread_entity *)arg;
        if (isp_entity == NULL) {
                vio_err("isp_entity is null\n");
                return NULL;
        }

        index = isp_entity->index;
        ret = snprintf(path, sizeof(path), "/sys/class/vps/isp%d_src/", index);
        if (ret > 0) {
                pdev = qnx_drv_register_device_sysfs(isp_of_node[index], NULL, isp_platform_probe, path);
                if (pdev) {
                        LOG_PR_INFO( "pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
                } else {
                        LOG(LOG_ERR, "Can not find pym%d device\n", index);
                }
        }
        isp_entity->func_driver_remove = fw_module_remove;
        isp_entity->pdev[index]= pdev;
	isp_entity->func_driver_suspend = isp_suspend;
	isp_entity->func_driver_resume = isp_resume;
        return ((void *)0);
}
#endif
