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
#include <osal.h>
#include "fusa_regmap_dev.h"

#include "hobot_diag.h"
#include <regmap.h>

static struct hobot_regmap g_regmap_map[ModuleId_Max] = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
osal_spinlock_t g_regmap_spinlock;
osal_mutex_t g_regmap_ioctl_mutex;


int32_t hobot_fusa_regmap_set(uint16_t module_id, uint64_t passwd_offset, struct regmap *map)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    unsigned long flags;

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

    osal_pr_debug("[%s, %d]module_id(%d) begin read addr_offset(0x%x)!\n", __func__, __LINE__, module_id, offset);
    ret = regmap_read(g_regmap_map[module_id].map, offset, val);
    if (ret) {
        osal_pr_err("[%s, %d]regmap_read failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    osal_pr_debug("[%s, %d]module_id(%d) end read addr_offset(0x%x), the val:%u!\n", __func__, __LINE__, module_id, offset, *val);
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
    osal_pr_debug("[%s, %d]module_id(%d) begin write addr_offset(0x%x), the value:%u!\n", __func__, __LINE__, module_id, offset, value);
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
    osal_pr_debug("[%s, %d]module_id(%d) begin write addr_offset(0x%x), the mask:%d, the value:%d!\n", __func__, __LINE__, module_id, offset, mask, value);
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
const  struct file_operations hobot_regmap_dev_fops = {
    .owner        =    THIS_MODULE,
    .open        =    hobot_regmap_dev_open,
    .release    =    hobot_regmap_dev_close,
    .unlocked_ioctl    =    hobot_regmap_dev_ioctl,
    .compat_ioctl    =    hobot_regmap_dev_ioctl,
};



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

MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
