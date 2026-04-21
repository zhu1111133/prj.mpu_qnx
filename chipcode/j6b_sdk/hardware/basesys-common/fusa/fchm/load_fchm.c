/*  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#if defined __QNX__
#include <osal.h>
#include <of_fdt.h>
#else
#include <linux/module.h>
#include <linux/init.h>
#include <linux/bits.h>
#include <linux/kernel.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/pm_runtime.h>
#include <linux/pm_domain.h>
#endif
#include "l2_fchm_driver.h"
#include "l1_fchm_driver.h"
#include "../diag/fchm_err_define/common.h"

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
extern uint16_t g_cluster_fchmid[MAX_CLUSTER];
extern struct l2_fchm_hw_config *l2fchm_hw_config;
extern uint32_t fchm_init_cb[FH_MAX_NUM];

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void load_fchm_get_res_init(struct device *dev, uint16_t* ffchm_id)
{
    int32_t ret = 0;
    uint32_t fchm_id;
    uint32_t ex_err_num;
    uint32_t hw_err_num;
    uint32_t sw_err_num;
    uint32_t all_err_num;
    uint32_t ex_vid_base;
    uint32_t ex_en_base;
    uint32_t l2_fchm_sw_assert;
    uint32_t cf_err_code;
    uint32_t ncf_err_code;
    uint32_t cf_ctrl_en;
    uint32_t ncf_ctrl_en;
    uint32_t passwd_addr_offset;
    uint32_t ctrl_addr_offset;
    uint32_t err1_bit;
    uint32_t err2_bit;

    ret = of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].fchm_id = fchm_id;
    *ffchm_id = (uint16_t)fchm_id;
    ret = of_property_read_u32(dev->of_node, "ex-num", &ex_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].ex_err_num = (uint64_t)ex_err_num;
    ret = of_property_read_u32(dev->of_node, "hw-num", &hw_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].hw_err_num = (uint64_t)hw_err_num;
    ret = of_property_read_u32(dev->of_node, "sw-num", &sw_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].sw_err_num = (uint64_t)sw_err_num;
    ret = of_property_read_u32(dev->of_node, "all-num", &all_err_num);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2fchm_hw_config[fchm_id].l2_err_num = (uint64_t)all_err_num;
    ret = of_property_read_u32(dev->of_node, "ex-vid-base", &ex_vid_base);
    l2fchm_hw_config[fchm_id].ex_vid_base = (uint64_t)ex_vid_base;
    ret = of_property_read_u32(dev->of_node, "ex-en-base", &ex_en_base);
    l2fchm_hw_config[fchm_id].ex_en_base = (uint64_t)ex_en_base;
    ret = of_property_read_u32(dev->of_node, "fchm-sw-assert", &l2_fchm_sw_assert);
    l2fchm_hw_config[fchm_id].l2_fchm_sw_assert = l2_fchm_sw_assert;
    ret = of_property_read_u32(dev->of_node, "cf-code", &cf_err_code);
    l2fchm_hw_config[fchm_id].cf_err_code = cf_err_code;
    ret = of_property_read_u32(dev->of_node, "ncf-code", &ncf_err_code);
    l2fchm_hw_config[fchm_id].ncf_err_code = ncf_err_code;
    ret = of_property_read_u32(dev->of_node, "cf-ctrl", &cf_ctrl_en);
    l2fchm_hw_config[fchm_id].cf_ctrl_en = cf_ctrl_en;
    ret = of_property_read_u32(dev->of_node, "ncf-ctrl", &ncf_ctrl_en);
    l2fchm_hw_config[fchm_id].ncf_ctrl_en = ncf_ctrl_en;
    ret = of_property_read_u32(dev->of_node, "sys-pass-offset", &passwd_addr_offset);
    l2fchm_hw_config[fchm_id].passwd_addr_offset = passwd_addr_offset;
    ret = of_property_read_u32(dev->of_node, "sys-ctrl-offset", &ctrl_addr_offset);
    l2fchm_hw_config[fchm_id].ctrl_addr_offset = ctrl_addr_offset;
    ret = of_property_read_u32(dev->of_node, "err1-bit", &err1_bit);
    l2fchm_hw_config[fchm_id].err1_bit = err1_bit;
    ret = of_property_read_u32(dev->of_node, "err2-bit", &err2_bit);
    l2fchm_hw_config[fchm_id].err2_bit = err2_bit;
    l2fchm_hw_config[fchm_id].status = (uint8_t)enable;
}

#ifdef __linux__
static void load_fchm_get_res_deinit(struct device *dev, uint16_t* ffchm_id)
{
    int32_t ret = 0;
    uint32_t fchm_id;

    ret = of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    *ffchm_id = (uint16_t)fchm_id;
    l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void fchm_dynamics_init(uint16_t fchm_id)
{
#ifdef __linux__
    uint64_t flags;
    osal_raw_spin_lock_irqsave(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    l2_fchm_vid_init(fchm_id, (int8_t)ACORE_ANS);
    l2_fchm_dynamics_hw_init(fchm_id);
    l1_fchm_dynamics_enable(fchm_id);
    l2_fchm_enable_errcode(fchm_id);
    if (l2fchm_hw_config[fchm_id].load_status == 1U)
        l2_fchm_vid_init(fchm_id, (int8_t)RCORE_ANS);
    l2fchm_hw_config[fchm_id].pm_status = 1U;
    l2fchm_hw_config[fchm_id].load_status = 1U;
#ifdef __linux__
    osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    osal_pr_info("[%s, %d]l2 fchm(%d) load resource successfully\n", __func__, __LINE__, fchm_id);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void fchm_dynamics_deinit(uint16_t fchm_id)
{
#ifdef __linux__
    uint64_t flags;
    osal_raw_spin_lock_irqsave(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    l1_fchm_dynamics_disable((uint16_t)fchm_id);
    l2_fchm_disable_errcode(fchm_id);
    l2_fchm_dynamics_hw_deinit((uint16_t)fchm_id);
    l2fchm_hw_config[fchm_id].pm_status = 0U;
#ifdef __linux__
    osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    osal_pr_info("[%s, %d]l2 fchm(%d) unload resource successfully\n", __func__, __LINE__, fchm_id);
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t load_fchm_res_init(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    uint16_t fchm_id;

    load_fchm_get_res_init(dev, &fchm_id);
    (void)l2_fchm_hw_init(fchm_id);
    fchm_dynamics_init(fchm_id);
    fchm_init_cb[fchm_id] = 1U;
    return 0;
}

#ifdef __linux__
static int32_t load_fchm_res_deinit(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    uint16_t fchm_id;

    load_fchm_get_res_deinit(dev, &fchm_id);
    fchm_dynamics_deinit(fchm_id);
    l2_fchm_hw_deinit(fchm_id);
    fchm_init_cb[fchm_id] = 0U;
    return 0;
}
#endif /* Linux */

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
static bool rpm_enable = true;
module_param(rpm_enable, bool, 0444);
struct fchm_pm_notifier {
    struct notifier_block power_nb;
    void * priv;
};

static int32_t load_fchm_power_cb(struct notifier_block *nb, unsigned long action, void *data)
{
    struct fchm_pm_notifier *fchm_pm_notf = container_of(nb, struct fchm_pm_notifier, power_nb);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    struct platform_device *pdev = (struct platform_device *)fchm_pm_notf->priv;

    //coverity[misra_c_2012_rule_16_4_violation:SUPPRESS], ## violation reason SYSSW_V_16.4_01
    switch (action){
    case (unsigned long)GENPD_NOTIFY_PRE_OFF:
        pr_info("[%s, %d]power off.\n", __func__, __LINE__);
        load_fchm_res_deinit(pdev);
        break;
    case (unsigned long)GENPD_NOTIFY_ON:
        pr_info("[%s, %d]power on.\n", __func__, __LINE__);
        load_fchm_res_init(pdev);
        break;
    }
    return 0;
}

static int32_t load_fchm_pm_add_notifier(struct platform_device *pdev)
{
    struct fchm_pm_notifier *fchm_pm_notf;

    fchm_pm_notf = (struct fchm_pm_notifier*)kzalloc(sizeof(struct fchm_pm_notifier), GFP_KERNEL);
    fchm_pm_notf->priv = (void *)pdev;
    fchm_pm_notf->power_nb.notifier_call = load_fchm_power_cb;
    dev_set_drvdata(&pdev->dev, fchm_pm_notf);
    dev_pm_genpd_add_notifier(&pdev->dev, &fchm_pm_notf->power_nb);
    return 0;
}

static void load_fchm_pm_remove_notifier(struct platform_device *pdev)
{
    struct fchm_pm_notifier *fchm_pm_notf = dev_get_drvdata(&pdev->dev);

    dev_pm_genpd_remove_notifier(&pdev->dev);
    kfree(fchm_pm_notf);
    fchm_pm_notf = NULL;
}

static int32_t load_fchm_runtime_probe(struct platform_device *pdev)
{
    pm_runtime_use_autosuspend(&pdev->dev);
    pm_runtime_set_autosuspend_delay(&pdev->dev, 500);
    pm_runtime_set_active(&pdev->dev);
    if (rpm_enable) {
        pm_runtime_enable(&pdev->dev);
    } else {
        pm_runtime_disable(&pdev->dev);
    }
    return 0;
}
#endif /* end of CONFIG_ARCH_HOBOT_SOC_SIGIP */

#ifdef __linux__
static int32_t load_fchm_probe(struct platform_device *pdev)
{
    int32_t ret;

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    // For power on/off
    if (of_property_read_bool(pdev->dev.of_node, "power-domains")) {
        ret = load_fchm_runtime_probe(pdev);
        if (ret) {
            pr_err("[%s, %d]load_fchm_runtime_probe failed, ret=%d\n", __func__, __LINE__, ret);
        }
        load_fchm_pm_add_notifier(pdev);
    }
    (void)pm_runtime_get_sync(&pdev->dev);
#endif
    ret = load_fchm_res_init(pdev);
    if (ret) {
        osal_pr_err("load_fchm_init failed.\n");
    }
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    (void)pm_runtime_put_sync(&pdev->dev);
#endif
    return 0;
}

static int32_t load_fchm_remove(struct platform_device *pdev)
{
    int32_t ret;

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    if (of_property_read_bool(pdev->dev.of_node, "power-domains")) {
        if (rpm_enable)
            pm_runtime_disable(&pdev->dev);
        pm_runtime_set_suspended(&pdev->dev);
        load_fchm_pm_remove_notifier(pdev);
    }
#endif
    ret = load_fchm_res_deinit(pdev);
    if (ret) {
        pr_err("load_fchm_res_init failed.\n");
        return ret;
    }
    pr_info("[%s, %d]l2 fchm remove succ\n", __func__, __LINE__);
    return 0;
}

static int32_t load_fchm_resume(struct device *dev)
{
    uint32_t fchm_id;

    (void)of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    l2fchm_hw_config[fchm_id].status = (uint8_t)enable;
#ifdef __linux__
    uint64_t flags;
    osal_raw_spin_lock_irqsave(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
    if (l2fchm_hw_config[fchm_id].pm_status == 0U) {
        osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
        return 0;
    }
#endif
    l2_fchm_enable_errcode((uint16_t)fchm_id);
    l2_fchm_set_answer_core((uint16_t)fchm_id);
    l2_fchm_dynamics_hw_init((uint16_t)fchm_id);
    l1_fchm_dynamics_enable((uint16_t)fchm_id);
#ifdef __linux__
    osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    return 0;
}

static int32_t load_fchm_suspend(struct device *dev)
{
    uint32_t fchm_id;

    (void)of_property_read_u32(dev->of_node, "fchm-id", &fchm_id);
    l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
#ifdef __linux__
    uint64_t flags;
    osal_raw_spin_lock_irqsave(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
    if (l2fchm_hw_config[fchm_id].pm_status == 0U) {
        osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
        return 0;
    }
#endif
    l2_fchm_disable_errcode((uint16_t)fchm_id);
    l1_fchm_dynamics_disable((uint16_t)fchm_id);
    l2_fchm_dynamics_hw_deinit((uint16_t)fchm_id);
#ifdef __linux__
    osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    return 0;
}

static const struct of_device_id of_match[] = {
    { .compatible = "hobot,fchm_resource" },
    { },
};
MODULE_DEVICE_TABLE(of, of_match);
static const struct dev_pm_ops load_fchm_pm_ops = {
    .suspend           = load_fchm_suspend,
    .resume            = load_fchm_resume,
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

static int __init load_fchm_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&load_fchm_driver);
    if (ret != 0) {
        pr_err("[%s, %d]l2 fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    }
    return ret;
}

static void __exit load_fchm_exit(void)
{
    platform_driver_unregister(&load_fchm_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
subsys_initcall_sync(load_fchm_init);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
subsys_initcall(load_fchm_init);
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(load_fchm_exit);
MODULE_DESCRIPTION("L2_FCHM driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");
#endif /* end of linux */
