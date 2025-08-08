/*
 * hobot-drivers/camsys/idu/hobot_idu_vnode_dev.c
 *
 * Copyright (C) 2020 horizon
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/poll.h>
#include <linux/delay.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/interrupt.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/uaccess.h>
#include <linux/io.h>
#include <linux/irq.h>
#include <linux/debugfs.h>

#include <vio_config.h>
#include <hobot_vpf_manager.h>
#include "vio_framemgr.h"
#include "vio_node_api.h"
#include <idu_cfg.h>

#include <hb_idu_common.h>
#include <hb_idu_hw.h>
#include "hobot_idu_vnode_ops.h"
#include "hobot_idu_vnode_dev.h"
#include "hobot_idu_vnode_debug.h"

#define MODULE_NAME "IDU_VNODE"
#define DRV_VERSION "1.0.0"

extern uint32_t g_rst_en;
module_param(g_rst_en, int, 0644); /*PRQA S 0605,0636,4501*/




#ifdef CONFIG_PM_SLEEP
static int32_t hb_idu_vnode_suspend(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_dev *idu = dev_get_drvdata(dev);

	vio_info("idu%d suspend.\n", idu->port);

	osal_disable_irq(idu->irq);

	return 0;
}

static int32_t hb_idu_vnode_resume(struct device *dev)
{
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
	struct hobot_idu_dev *idu = dev_get_drvdata(dev);

	vio_info("idu%d resume.\n", idu->port);

	osal_enable_irq(idu->irq);

	return 0;
}

static SIMPLE_DEV_PM_OPS(hb_idu_vnode, hb_idu_vnode_suspend, hb_idu_vnode_resume);
#endif

static const struct of_device_id idu_match[] = {
	{
		.compatible = "hobot,hobot-vnode-idu",
	},
	{ /* sentinel */ } /*PRQA S 1041*/
};
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
MODULE_DEVICE_TABLE(of, idu_match); /*PRQA S 0605*/

static struct platform_driver idu_driver = { 
	.probe = hobot_idu_probe,
	.remove = hobot_idu_remove,
	.driver = {
		.name = MODULE_NAME,
		.owner = THIS_MODULE,
#ifdef CONFIG_PM_SLEEP
		.pm = &hb_idu_vnode,
#endif
		.of_match_table = idu_match,

		} 
	};



module_platform_driver(idu_driver);
MODULE_VERSION(DRV_VERSION);
MODULE_DESCRIPTION(MODULE_NAME); /*PRQA S 0633*/
MODULE_LICENSE("GPL"); /*PRQA S 0633,0629*/
