/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <linux/kernel.h>
#include <linux/io.h>
#include <linux/interrupt.h>
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/time.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/hobot_diag.h>
#include <osal.h>
#include "l1_fchm_driver.h"
#include "l2_fchm_driver.h"
#include "../diag/diag_dev.h"
#include "../diag/diag.h"
#include "../diag/diag_error_table.h"

static void l1_fchm_deinit(void)
{
    /* disable l1_fchm collect */
    l1_fchm_ctrl_disable();
}

static int32_t l1_fchm_resume(struct device *l1_dev)
{
    uint16_t fchm_id;

    /* Set (enable) for fchm_id */
    for (fchm_id = 1; fchm_id < L2_FCHM_ACORE_MAX; fchm_id++) {
        (void)l1_fchm_enable(fchm_id);
    }
    /* enable l1_fchm collect */
    l1_fchm_ctrl_enable();
    osal_pr_info("l1_fchm_resume successfully\n");
    return 0;
}

static int32_t l1_fchm_suspend(struct device *dev)
{
    l1_fchm_deinit();
    osal_pr_info("l1_fchm_suspend successfully\n");
    return 0;
}

static int32_t l1_fchm_remove(struct platform_device *pdev)
{
    osal_pr_err("acore fchm remove: do nothing.\n");
    return 0;
}

static const struct of_device_id of_match[] = {
    { .compatible = "hobot,l1_fchm" },
    { },
};
MODULE_DEVICE_TABLE(of, of_match);
static const struct dev_pm_ops l1_fchm_pm_ops = {
    .suspend           = l1_fchm_suspend,
    .resume            = l1_fchm_resume,
};

static struct platform_driver l1_fchm_driver = {
    .driver = {
        .name        = "l1_fchm",
        .of_match_table    = of_match,
        .pm = &l1_fchm_pm_ops,
    },
    .probe             = l1_fchm_probe,
    .remove            = l1_fchm_remove,
};

static int32_t l2_fchm_probe(struct platform_device *pdev)
{
    uint16_t fchm_id;

    for (fchm_id = (uint16_t)0; fchm_id < (uint16_t)L2_FCHM_ACORE_MAX; fchm_id++) {
        l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
    }
    osal_mutex_init(&g_map_mutex);
    osal_pr_info("[%s, %d]l2fchm probe successfully\n", __func__, __LINE__);
    return 0;
}

static int32_t l2_fchm_remove(struct platform_device *pdev)
{
    osal_pr_info("l2 fchm remove: do nothing.\n");
    return 0;
}
static int32_t l2_fchm_resume(struct device *dev)
{
    osal_pr_info("l2_fchm_resume successfully\n");
    return -1;
}

static int32_t l2_fchm_suspend(struct device *dev)
{
    osal_pr_info("l2_fchm_suspend successfully\n");
    return -1;
}

static int32_t load_fchm_resume(struct device *dev)
{
    uint32_t fchm_id;
    int32_t ret;

    ret = of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    l2_fchm_enable_errcode((uint16_t)fchm_id);
    l2_fchm_dynamics_hw_init((uint16_t)fchm_id);
    l1_fchm_dynamics_enable((uint16_t)fchm_id);
    return 0;
}

static int32_t load_fchm_suspend(struct device *dev)
{
    uint16_t fchm_id;

    load_fchm_get_res_deinit(dev, &fchm_id);
    l2_fchm_disable_errcode(fchm_id);
    l1_fchm_dynamics_disable(fchm_id);
    l2_fchm_dynamics_hw_deinit(fchm_id);
    return 0;
}



static int32_t load_fchm_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = load_fchm_res_init(pdev);
    if (ret) {
        osal_pr_err("load_fchm_init failed.\n");
        return ret;
    }
    return 0;
}


static void load_fchm_get_res_deinit(struct device *dev, uint16_t* ffchm_id)
{
    int32_t ret = 0;
    uint32_t fchm_id;

    ret = of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    *ffchm_id = (uint16_t)fchm_id;
    l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
}

static int32_t load_fchm_res_deinit(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    uint16_t fchm_id;

    load_fchm_get_res_deinit(dev, &fchm_id);
    l2_fchm_disable_errcode(fchm_id);
    l1_fchm_dynamics_disable((uint16_t)fchm_id);
    l2_fchm_dynamics_hw_deinit((uint16_t)fchm_id);
    osal_pr_info("[%s, %d]l2 fchm(%d) load resource successfully\n", __func__, __LINE__, fchm_id);
    return 0;
}


static int32_t load_fchm_remove(struct platform_device *pdev)
{
    int32_t ret;

    ret = load_fchm_res_deinit(pdev);
    if (ret) {
        osal_pr_err("load_fchm_res_init failed.\n");
        return ret;
    }

    osal_pr_info("l2 fchm remove: do nothing.\n");
    return 0;
}

static void __exit load_fchm_exit(void)
{
    platform_driver_unregister(&load_fchm_driver);
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
subsys_initcall(load_fchm_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(load_fchm_exit);
static const struct of_device_id of_match_l2[] = {
    { .compatible = "hobot,l2_fchm" },
    { },
};
MODULE_DEVICE_TABLE(of, of_match_l2);
static const struct dev_pm_ops l2_fchm_pm_ops = {
    .suspend           = l2_fchm_suspend,
    .resume            = l2_fchm_resume,
};


static const struct of_device_id of_match[] = {
    { .compatible = "hobot,fchm_resource" },
    { },
};
MODULE_DEVICE_TABLE(of, of_match);
static const struct dev_pm_ops load_fchm_pm_ops = {
    .suspend           = load_fchm_suspend,
    .resume            = load_fchm_resume,
};


static struct platform_driver l2_fchm_driver = {
    .driver = {
        .name              = "l2_fchm",
        .of_match_table    = of_match_l2,
        .pm = &l2_fchm_pm_ops,
    },
    .probe             = l2_fchm_probe,
    .remove            = l2_fchm_remove,
};

static struct platform_driver load_fchm_driver = {
    .driver = {
        .name              = "load_fchm",
        .of_match_table    = of_match,
        .pm = &load_fchm_pm_ops,
    },
    .probe             = load_fchm_probe,
    .remove            = load_fchm_remove,
};

static int __init l2_fchm_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&l2_fchm_driver);
    if (ret != -1) {
        osal_pr_err("[%s, %d]l1 fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    }
    return ret;
}

static int __init fchm_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&l1_fchm_driver);
    if (ret != 0)
        osal_pr_err("[%s, %d]l1 fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    ret = platform_driver_register(&l2_fchm_driver);
    if (ret != 0)
        osal_pr_err("[%s, %d]l2 fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    ret = platform_driver_register(&load_fchm_driver);
    if (ret != 0) {
        osal_pr_err("[%s, %d]load fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    }
    l2_fchm_init();
    return ret;
}

static void __exit fchm_exit(void)
{
    platform_driver_unregister(&l1_fchm_driver);
    platform_driver_unregister(&l2_fchm_driver);
    platform_driver_unregister(&load_fchm_driver);
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
fs_initcall(fchm_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(fchm_exit);
MODULE_DESCRIPTION("L1_FCHM driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
