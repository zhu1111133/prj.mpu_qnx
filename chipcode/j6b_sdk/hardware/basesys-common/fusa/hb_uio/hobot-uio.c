/*
 * Hobot UIO base driver
 *
 * Copyright (C) 2022 horizon Inc.
 *   Author: qiang wang <qiang.wang@horizon.ai>
 */

#include <linux/io.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/sizes.h>
#include <linux/uio_driver.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/types.h>
#include <osal.h>

#define FW_ON     0  /* Firewall Gate ON */
#define FW_OFF    1  /* Firewall Gate OFF */

extern struct list_head hb_uio_list;

struct hobot_uio_private {
    atomic_t s_fw_status;
    uint16_t module_id;
    struct list_head list;
};

struct hobot_uio {
    struct uio_info info;
    struct hobot_uio_private private;
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hobot_uio_lock(uint16_t module_id)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    bool f_flag = false;
    struct hobot_uio_private *private;
    osal_pr_info("[hobot-uio]: lock for module [%d]\n", module_id);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    list_for_each_entry(private, &hb_uio_list, list) {
        if (private->module_id == module_id) {
            atomic_set(&(private->s_fw_status), FW_ON);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            f_flag = true;
        }
    }
    if (f_flag == false) {
        osal_pr_info("[hobot-uio]: cannot lock [%d]\n", module_id);
        return -1;
    }
    return 0;
}

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL_GPL(hobot_uio_lock);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t hobot_uio_unlock(uint16_t module_id)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
    bool f_flag = false;
    struct hobot_uio_private *private;

    osal_pr_info("[hobot-uio]: unlock for module [%d]\n", module_id);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    list_for_each_entry(private, &hb_uio_list, list) {
        if (private->module_id == module_id) {
            atomic_set(&(private->s_fw_status), FW_OFF);
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_02
            f_flag = true;
        }
    }
    if (f_flag == false) {
        osal_pr_info("[hobot-uio]: cannot unlock [%d]\n", module_id);
        return -1;
    }
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL_GPL(hobot_uio_unlock);

static int32_t hobot_uio_open(struct uio_info *info, struct inode *s_inode)
{
    struct hobot_uio *hb_uio;
    int32_t fw_status_t;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    hb_uio = container_of(info, struct hobot_uio, info);
    /* check FW status */
    fw_status_t = atomic_read(&(hb_uio->private.s_fw_status));
    if (fw_status_t == FW_OFF)
        return 0;
    else {
        osal_pr_err("%s: UIO dev open not permit[FW_ON]\n", hb_uio->info.name);
        return -EPERM;
    }
}

static int32_t hobot_uio_init(struct device *uio_dev)
{
    struct platform_device *pdev;
    struct resource *res;
    struct hobot_uio *hb_uio;
    const char *name;
    uint32_t module_id;
    int32_t ret;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    pdev = container_of(uio_dev, struct platform_device, dev);
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    ret = of_property_read_string(uio_dev->of_node, "tag", &name);
    if (ret) {
        dev_err(uio_dev, "[hobot-uio] failed to get tag properity\n");
        return -EIO;
    }
    ret = device_property_read_u32(uio_dev, "module-id", &module_id);
    if (ret) {
        dev_err(uio_dev, "[hobot-uio] failed to get module-id properity\n");
        return -EIO;
    }
    osal_pr_info("[hobot-uio] read uio properity tag=%s, module-id=%d\n", name, module_id);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    hb_uio = (struct hobot_uio *)devm_kzalloc(uio_dev, sizeof(struct hobot_uio), (int32_t)GFP_KERNEL);

    /* init the uio info */
    hb_uio->info.name = name;
    hb_uio->info.version = "0.1";
    hb_uio->info.irq = UIO_IRQ_NONE;
    hb_uio->info.mem[0].addr = res->start;
    hb_uio->info.mem[0].memtype = UIO_MEM_PHYS;
    hb_uio->info.mem[0].size = resource_size(res);
    hb_uio->info.open = hobot_uio_open;

    /* init the uio private */
    hb_uio->private.module_id = (uint16_t)module_id;
    atomic_set(&(hb_uio->private.s_fw_status), FW_ON);
    INIT_LIST_HEAD(&(hb_uio->private.list));
    list_add_tail(&(hb_uio->private.list), &hb_uio_list);

    /* register uio device */
    if (uio_register_device(uio_dev, &hb_uio->info))
        return -ENODEV;
    osal_pr_info("Hobot %s uio init succeed\n", hb_uio->info.name);
    platform_set_drvdata(pdev, hb_uio);
    return 0;
}

static int32_t hobot_uio_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = hobot_uio_init(&pdev->dev);
    if (0 != ret) {
        osal_pr_err("hobot_uio_init failed,ret:%d", ret);
        return ret;
    }
    osal_pr_info("hobot_uio_probe successfully\n");
    return 0;
}

static int32_t hobot_uio_remove(struct platform_device *pdev)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    struct hobot_uio *hb_uio = platform_get_drvdata(pdev);
    struct hobot_uio_private *private, *tmp;

    uio_unregister_device(&(hb_uio->info));
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    list_for_each_entry_safe(private, tmp, &hb_uio_list, list) {
        if (private->module_id == hb_uio->private.module_id) {
            list_del(&private->list);
            kfree(private);
            break;
        }
    }

    return 0;
}

static int32_t hobot_uio_suspend(struct device *dev)
{
    return 0;
}

static int32_t hobot_uio_resume(struct device *dev)
{
    return 0;
}

static const struct of_device_id hobot_uio_dt_ids[] = {
    { .compatible = "hobot-uio", },
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, hobot_uio_dt_ids);
static const struct dev_pm_ops hobot_uio_pm_ops = {
    .suspend           = hobot_uio_suspend,
    .resume            = hobot_uio_resume,
};

static struct platform_driver hobot_uio_driver = {
    .probe = hobot_uio_probe,
    .remove = hobot_uio_remove,
    .driver = {
        .name = "hobot-uio",
        .of_match_table = hobot_uio_dt_ids,
        .pm = &hobot_uio_pm_ops,
    },
};

module_platform_driver(hobot_uio_driver);
MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("Qiang Wang <qiang.wang@horizon.ai>");
