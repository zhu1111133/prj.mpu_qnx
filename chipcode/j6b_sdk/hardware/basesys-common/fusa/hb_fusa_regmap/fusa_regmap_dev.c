/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifdef __linux__
#include <linux/io.h>
#include <linux/device.h>
#include <linux/module.h>
#include <linux/mod_devicetable.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/sizes.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/hobot_diag.h>
#include <linux/hobot_diag_id.h>
#else
/* QNX */
#include "hobot_diag.h"
#include <regmap.h>
#endif
#include <osal.h>
#include "../diag/diag.h"
#include "fusa_regmap_dev.h"
#ifdef __linux__
static struct class *g_regmap_dev_class = NULL;
static int32_t hobot_regmap_dev_major;
static struct cdev hobot_regmap_dev_cdev;
#else
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t  hobot_fusa_regmap_init(void);
#endif

static struct hobot_regmap g_regmap_map[ModuleId_Max] = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
osal_spinlock_t g_regmap_spinlock;
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
osal_mutex_t g_regmap_ioctl_mutex;


int32_t hobot_fusa_regmap_set(uint16_t module_id, uint64_t passwd_offset, struct regmap *map)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (NULL == map) {
        osal_pr_err("[%s, %d]map is NULL!\n", __func__, __LINE__);
        return -1;
    }

    if (module_id >= (uint16_t)ModuleId_Max) {
        osal_pr_err("[%s, %d]module_id(%d) is wrong!\n", __func__, __LINE__, module_id);
        return -2;
    }

    osal_spin_lock_irqsave(&g_regmap_spinlock, &flags);
    g_regmap_map[module_id].module_id = module_id;
    g_regmap_map[module_id].passwd_offset = passwd_offset;
    g_regmap_map[module_id].map = map;
    g_regmap_map[module_id].regmap_status = REGMAP_READY_OK;
    osal_spin_unlock_irqrestore(&g_regmap_spinlock, &flags);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(hobot_fusa_regmap_set);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_fusa_regmap_read(uint16_t module_id, uint32_t offset, uint32_t *val)
{
    int32_t ret;

    if ((module_id >= (uint16_t)ModuleId_Max) || (NULL == val)) {
        osal_pr_err("[%s, %d]module_id(%d) is wrong or val is NULL!\n", __func__, __LINE__, module_id);
        return REGMAP_MODULEID_ERR;
    }

    if (g_regmap_map[module_id].regmap_status != (uint8_t)REGMAP_READY_OK) {
        osal_pr_err("[%s, %d]The regmap of module_id(%d) is not ready!\n", __func__, __LINE__, module_id);
        return REGMAP_MAP_ERR;
    }

    if (offset < g_regmap_map[module_id].passwd_offset) {
        osal_pr_err("[%s, %d]module_id(%d) dosn't access addr(%x)!\n", __func__, __LINE__, module_id, offset);
        return REGMAP_ADDR_ERR;
    }

    diag_debug_info("[%s, %d]module_id(%d) begin read addr_offset(0x%x)!\n", __func__, __LINE__, module_id, offset);
    ret = regmap_read(g_regmap_map[module_id].map, offset, val);
    if (ret) {
        osal_pr_err("[%s, %d]regmap_read failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    diag_debug_info("[%s, %d]module_id(%d) end read addr_offset(0x%x), the val:%u!\n", __func__, __LINE__, module_id, offset, *val);
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_fusa_regmap_write(uint16_t module_id, uint32_t offset, uint32_t value)
{
    int32_t ret;

    if (module_id >= (uint16_t)ModuleId_Max) {
        osal_pr_err("[%s, %d]module_id(%d) is wrong!\n", __func__, __LINE__, module_id);
        return REGMAP_MODULEID_ERR;
    }

    if (g_regmap_map[module_id].regmap_status != (uint8_t)REGMAP_READY_OK) {
        osal_pr_err("[%s, %d]The regmap of module_id(%d) is not ready!\n", __func__, __LINE__, module_id);
        return REGMAP_MAP_ERR;
    }

    if (offset < g_regmap_map[module_id].passwd_offset) {
        osal_pr_err("[%s, %d]module_id(%d) dosn't access addr(0x%x)!\n", __func__, __LINE__, module_id, offset);
        return REGMAP_ADDR_ERR;
    }
    diag_debug_info("[%s, %d]module_id(%d) begin write addr_offset(0x%x), the value:%u!\n", __func__, __LINE__, module_id, offset, value);
    ret = regmap_write(g_regmap_map[module_id].map, offset, value);
    if (ret) {
        osal_pr_err("[%s, %d]regmap_write failed, ret:%d!\n", __func__, __LINE__, ret);
        return REGMAP_ERR;
    }
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t hobot_fusa_regmap_write_bits(uint16_t module_id, uint32_t offset, uint32_t mask, uint32_t value)
{
    int32_t ret;

    if (module_id >= (uint16_t)ModuleId_Max) {
        osal_pr_err("[%s, %d]module_id(%d) is wrong!\n", __func__, __LINE__, module_id);
        return REGMAP_MODULEID_ERR;
    }

    if (g_regmap_map[module_id].regmap_status != (uint8_t)REGMAP_READY_OK) {
        osal_pr_err("[%s, %d]The regmap of module_id(%d) is not ready!\n", __func__, __LINE__, module_id);
        return REGMAP_MAP_ERR;
    }

    if (offset < g_regmap_map[module_id].passwd_offset) {
        osal_pr_err("[%s, %d]module_id(%d) dosn't access addr(0x%x)!\n", __func__, __LINE__, module_id, offset);
        return REGMAP_ADDR_ERR;
    }
    diag_debug_info("[%s, %d]module_id(%d) begin write addr_offset(0x%x), the mask:%d, the value:%d!\n", __func__, __LINE__, module_id, offset, mask, value);
    ret = regmap_write_bits(g_regmap_map[module_id].map, offset, mask, value);
    if (ret) {
        osal_pr_err("[%s, %d]regmap_update_bits failed, ret:%d!\n", __func__, __LINE__, ret);
        return REGMAP_ERR;
    }
    return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hobot_regmap_dev_open(struct inode *inode, struct file *file)
{
    return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long hobot_regmap_dev_ioctl(struct file *file, uint32_t cmd, unsigned long arg)
{
    int32_t ret = 0;
    struct hb_regmap_info info;
    uint32_t val = 0;

    osal_mutex_lock(&g_regmap_ioctl_mutex);
    switch (cmd) {
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    case (uint32_t)IOCS_REGMAP_READ:
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        if (osal_copy_from_app((struct hb_regmap_info *)&info, (struct hb_regmap_info __user *)arg, sizeof(struct hb_regmap_info))) {
            osal_pr_err("[hobot regmap]: IOCS_REGMAP_READ copy from user error\n");
            ret = -EINVAL;
            break;
        }
        ret = hobot_fusa_regmap_read(info.module_id, info.offset, &val);
        if (ret != 0)
            info.ret_status = (int16_t)ret;
        else
            info.ret_status = REGMAP_SUCC;
        info.val = val;
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        if (osal_copy_to_app((struct hb_regmap_info __user *)arg, (struct hb_regmap_info *)&info, sizeof(struct hb_regmap_info))) {
            osal_pr_err("[hobot regmap]: IOCS_REGMAP_READ copy to user error\n");
            ret = -EINVAL;
            break;
        }
        break;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    case (uint32_t)IOCS_REGMAP_WRITE:
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        if (osal_copy_from_app((struct hb_regmap_info *)&info, (struct hb_regmap_info __user *)arg, sizeof(struct hb_regmap_info))) {
            osal_pr_err("[hobot regmap]: IOCS_REGMAP_WRITE copy from user error\n");
            ret = -EINVAL;
            break;
        }
        ret = hobot_fusa_regmap_write(info.module_id, info.offset, info.val);
        if (ret != 0)
            info.ret_status = (int16_t)ret;
        else
            info.ret_status = REGMAP_SUCC;
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        if (osal_copy_to_app((struct hb_regmap_info __user *)arg, (struct hb_regmap_info *)&info, sizeof(struct hb_regmap_info))) {
            osal_pr_err("[hobot regmap]: IOCS_REGMAP_WRITE copy to user error\n");
            ret = -EINVAL;
            break;
        }
        break;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    case (uint32_t)IOCS_REGMAP_BIT_WRITE:
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        if (osal_copy_from_app((struct hb_regmap_info *)&info, (struct hb_regmap_info __user *)arg, sizeof(struct hb_regmap_info))) {
            osal_pr_err("[hobot regmap]: IOCS_REGMAP_WRITE copy from user error\n");
            ret = -EINVAL;
            break;
        }
        ret = hobot_fusa_regmap_write_bits(info.module_id, info.offset, info.mask, info.val);
        if (ret != 0)
            info.ret_status = (int16_t)ret;
        else
            info.ret_status = REGMAP_SUCC;
        //coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
        if (osal_copy_to_app((struct hb_regmap_info __user *)arg, (struct hb_regmap_info *)&info, sizeof(struct hb_regmap_info))) {
            osal_pr_err("[hobot regmap]: IOCS_REGMAP_WRITE copy to user error\n");
            ret = -EINVAL;
            break;
        }
        break;

    default:
        ret = -EINVAL;
    }
    osal_mutex_unlock(&g_regmap_ioctl_mutex);
    return ret;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t hobot_regmap_dev_close(struct inode *inode, struct file *file)
{
    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
const  struct file_operations hobot_regmap_dev_fops = {
    .owner        =    THIS_MODULE,
    .open        =    hobot_regmap_dev_open,
    .release    =    hobot_regmap_dev_close,
    .unlocked_ioctl    =    hobot_regmap_dev_ioctl,
    .compat_ioctl    =    hobot_regmap_dev_ioctl,
};

#ifdef __linux__
static int32_t  hobot_fusa_regmap_init(void)
{
    struct cdev  *p_cdev = &hobot_regmap_dev_cdev;
    struct device *g_regmap_dev;
    dev_t devno = 0;
    int32_t ret;

    hobot_regmap_dev_major = 0;
    ret = alloc_chrdev_region(&devno, 0, 1, "hobot_regmap_dev");
    if (ret) {
        osal_pr_err("Error %d while alloc chrdev diag dev", ret);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto alloc_chrdev_error;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    hobot_regmap_dev_major = MAJOR(devno);
    cdev_init(p_cdev, &hobot_regmap_dev_fops);
    p_cdev->owner = THIS_MODULE;
    ret = cdev_add(p_cdev, devno, 1);
    if (0 != ret) {
        osal_pr_err("Error %d while adding example hobot_regmap cdev", ret);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto cdev_add_error;
    }
    g_regmap_dev_class = class_create(THIS_MODULE, "hobot_regmap");
    if (IS_ERR(g_regmap_dev_class)) {
        osal_pr_err("[%s:%d] class_create error\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        ret = PTR_ERR(g_regmap_dev_class);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto class_create_error;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    g_regmap_dev = device_create(g_regmap_dev_class, NULL, MKDEV(hobot_regmap_dev_major, 0), NULL, "hb_regmap");
    if (IS_ERR(g_regmap_dev)) {
        osal_pr_err("[%s] device create error\n", __func__);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        ret = PTR_ERR(g_regmap_dev);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto device_create_error;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    osal_spin_init(&g_regmap_spinlock);
    osal_mutex_init(&g_regmap_ioctl_mutex);
    osal_pr_info("hobot fusa regmap init done\n");
    return 0;

device_create_error:
    class_destroy(g_regmap_dev_class);
class_create_error:
    cdev_del(&hobot_regmap_dev_cdev);
cdev_add_error:
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    unregister_chrdev_region(MKDEV(hobot_regmap_dev_major, 0), 1);
alloc_chrdev_error:
    return ret;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t  hobot_fusa_regmap_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = hobot_fusa_regmap_init();
    if (ret) {
        osal_pr_err("[hobot-regmap] hobot_fusa_regmap_init failed, ret:%d\n", ret);
        return ret;
    }
    osal_pr_info("hobot_regmap_probe successfully\n");
    return 0;
}

#ifdef __linux__
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void hobot_regmap_dev_release(void)
{
    osal_pr_info("hobot fusa regmap exit\n");
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    device_destroy(g_regmap_dev_class, MKDEV(hobot_regmap_dev_major, 0));
    class_destroy(g_regmap_dev_class);
    cdev_del(&hobot_regmap_dev_cdev);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    unregister_chrdev_region(MKDEV(hobot_regmap_dev_major, 0), 1);
}

static int32_t hobot_fusa_regmap_remove(struct platform_device *pdev)
{
    hobot_regmap_dev_release();
    return 0;
}

static int32_t hobot_fusa_regmap_suspend(struct device *dev)
{

    osal_pr_info("hobot_fusa_regmap_suspend successfully\n");
    return 0;
}

static int32_t hobot_fusa_regmap_resume(struct device *dev)
{
    osal_pr_info("hobot_fusa_regmap_resume successfully\n");
    return 0;
}

static const struct of_device_id of_dev_match[] = {
    { .compatible = "hobot,hobot_fusa_regmap" },
    { /* sentinel */ }
};
static const struct dev_pm_ops hobot_fusa_regmap_pm_ops = {
    .suspend           = hobot_fusa_regmap_suspend,
    .resume            = hobot_fusa_regmap_resume,
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct platform_driver hobot_fusa_dev_driver = {
    .driver = {
        .name        = "hobot_fusa_regmap",
        .of_match_table    = of_dev_match,
        .pm = &hobot_fusa_regmap_pm_ops,
    },
    .probe             = hobot_fusa_regmap_probe,
    .remove            = hobot_fusa_regmap_remove,
};

static int32_t __init hobot_regmap_dev_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&hobot_fusa_dev_driver);
    if (ret !=0) {
        osal_pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }
    return ret;
}

static void __exit hobot_regmap_dev_exit(void)
{
    platform_driver_unregister(&hobot_fusa_dev_driver);
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_init(hobot_regmap_dev_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(hobot_regmap_dev_exit);
MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
#endif
