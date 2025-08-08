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

#include <linux/platform_device.h>
#include <linux/module.h>
#include "system_chardev.h"
#include "hb_comm_isp.h"

#include "system_types.h"
#include "system_control.h"
#include "acamera.h"
#include "acamera_control_config.h"
#include "acamera_frame_consumer.h"
#include "system_chardev.h"
#include "isp.h"
#include "isp_drv.h"
#include "acamera_cmd_queues_config.h"
#include "isp_supply_driver.h"
#include "isp_vpf_driver.h"
#include "isp_debug.h"
#include "init.h"

static DEVICE_ATTR(isp_hblank, 0664, isp_show_blanking, isp_set_blanking);
static DEVICE_ATTR(v3a, S_IRUGO | S_IWUSR, isp_v3a_show, isp_v3a_store);

static DEVICE_ATTR(isp_cim_crc, 0664, NULL, isp_set_cim_crc);

VPF_LOADING_SHOW_MACRO(isp, isp_hw_ctx_t, loading);
VPF_LOADING_STORE_MACRO(isp, isp_hw_ctx_t, loading);

static DEVICE_ATTR(loading, 0660, isp_loading_show, isp_loading_store);/*PRQA S 4501,0636*/

static struct attribute *debug_attributes[] = {
	&dev_attr_v3a.attr,
	&dev_attr_isp_hblank.attr,
	&dev_attr_isp_cim_crc.attr,
	&dev_attr_loading.attr,
	NULL,
};

static struct attribute_group isp_attr_group = {
	.attrs	= debug_attributes,
};

int32_t isp_get_hw_id_os(void *data, uint32_t *phw_id)
{
	int32_t rc = 0;
	struct platform_device *pdev;
	struct device_node *dnode;

#ifdef CONFIG_OF
	pdev = (struct platform_device *)data;
	dnode = pdev->dev.of_node;
	rc = of_property_read_u32(dnode, "id", phw_id);
	if (rc < -1) {
		LOG(LOG_ERR, "id read is fail(%d)", rc);
	}
#endif
	return rc;
}

int32_t isp_get_platform_resource_os(struct platform_device *pdev, uint32_t hw_id, resource_size_t *start,
									      resource_size_t *end )
{
	struct resource *mem_res = NULL;

	mem_res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (mem_res == NULL) {
		LOG(LOG_ERR, "[hw%d]Failed to get io memory region(%pK)", hw_id, mem_res);
		return -EBUSY;
	}
	*start = mem_res->start;
	*end = mem_res->end;
	return 0;
}

int32_t isp_get_platform_irq_os(isp_fw_ctx_t *p_fw_ctx, struct platform_device *pdev, 
								uint32_t hw_id, uint32_t i)
{
	for (i = 0; i < MAX_ISP_IRQ_CNT; i++) {
		p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i] = platform_get_irq(pdev, i);
		if (p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i] < 0) {
			LOG(LOG_ERR, "[hw%d]Failed to get irq_num[%d]:%d",
			    hw_id, i, p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_num[i]);
			return -EBUSY;
		}
	}
	p_fw_ctx->hw_ctx[hw_id].isp_irq.irq_flags = (IRQF_TRIGGER_HIGH & IRQF_TRIGGER_MASK) | IRQF_NO_THREAD;
	p_fw_ctx->hw_ctx[hw_id].ctx_attach = p_fw_ctx->attach.ctx_attach[hw_id];
	return 0;
}

int32_t isp_create_sysfs_os(isp_fw_ctx_t *p_fw_ctx, uint32_t hw_id)
{
	int32_t rc = 0;

	rc = sysfs_create_group(&p_fw_ctx->hw_ctx[hw_id].vps_device[0].osdev.dev.kobj, &isp_attr_group);
	if (rc < 0) {
		LOG(LOG_ERR, "[hw%d]create device file failed, rc = %d\n", hw_id, rc);
	}

	return rc;
}

void isp_destroy_sysfs_os(isp_hw_ctx_t *p_hw_ctx)
{
	sysfs_remove_group(&p_hw_ctx->vps_device[0].osdev.dev.kobj, &isp_attr_group);
	vio_unregister_callback_ops(ISP_MODULE, COPS_0);
}

static const struct of_device_id isp_dt_match[] = {
	{ .compatible = "hobot,isp" },
	{}
};

MODULE_DEVICE_TABLE(of, isp_dt_match);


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
