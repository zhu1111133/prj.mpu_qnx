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

#if defined __QNX__
#include <osal.h>
#include <hobot_diag.h>
#include "l2_fchm_driver.h"
#include "../diag/diag_error_table.h"

#include <regmap.h>
#else
#include <linux/module.h>
#include <linux/init.h>
#include <linux/bits.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include "l2_fchm_driver.h"
#include "../diag/diag_error_table.h"
#endif


//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct l2_fchm_debug_info fchm_sysreg_map[L2_FCHM_ACORE_MAX];
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct l2_fchm_hw_config l2fchm_hw_config[L2_FCHM_ACORE_MAX];
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct l2_fchm_ctrl_info l2_fchm_ctrl[L2_FCHM_ACORE_MAX] = {0};
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
osal_mutex_t g_map_mutex;

/* Warning: Before calling this API, it is necessary to ensure that
   the corresponding subsystem is powered on and ready */
int32_t l2_fchm_cf_debug_port(uint16_t fchm_id)
{
    uint32_t val = 0x0;
    uint32_t err1_bit;

    osal_pr_info("[%s, %d]trigger cf debug Err, magic1_id:%d, magic2_id:1\n", __func__, __LINE__, fchm_id);
    if (fchm_id >= (uint16_t)L2_FCHM_ACORE_MAX || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if (fchm_sysreg_map[fchm_id].init_status != (uint8_t)1) {
        osal_pr_err("[%s, %d]sysreg_map magic1_id(%d) dosn't init\n", __func__, __LINE__, fchm_id);
        return -2;
    }
    osal_mutex_lock(&g_map_mutex);
    /* Unlock password */
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].passwd_addr_offset,
        UNLOCK_PASSWORD);
    /* Enable fault inject */
    regmap_read(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, &val);
    err1_bit = l2fchm_hw_config[fchm_id].err1_bit;
    /* Invert cf error */
    val |= ((uint32_t)0x1 << err1_bit);
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, val);
    osal_mutex_unlock(&g_map_mutex);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_cf_debug_port);

/* Warning: Before calling this API, it is necessary to ensure that
   the corresponding subsystem is powered on and ready */
int32_t l2_fchm_ncf_debug_port(uint16_t fchm_id)
{
    uint32_t val = 0x0;
    uint32_t err2_bit;

    osal_pr_info("[%s, %d]trigger ncf debug Err, magic1_id:%d, magic2_id:2\n", __func__, __LINE__, fchm_id);
    if (fchm_id >= (uint16_t)L2_FCHM_ACORE_MAX || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if (fchm_sysreg_map[fchm_id].init_status != (uint8_t)1) {
        osal_pr_err("[%s, %d]sysreg_map magic1_id(%d) dosn't init\n", __func__, __LINE__, fchm_id);
        return -3;
    }
    osal_mutex_lock(&g_map_mutex);
    /* Unlock password */
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].passwd_addr_offset, UNLOCK_PASSWORD);
    /* Enable fault inject */
    regmap_read(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, &val);
    err2_bit = l2fchm_hw_config[fchm_id].err2_bit;
    /* Invert ncf error */
    val |= ((uint32_t)0x1 << err2_bit);
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, val);
    osal_mutex_unlock(&g_map_mutex);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_ncf_debug_port);

/* Warning: Before calling this API, it is necessary to ensure that
   the corresponding subsystem is powered on and ready */
int32_t l2_fchm_clear_cf_debug_port(uint16_t fchm_id)
{
    uint32_t val = 0x0;
    uint32_t err1_bit;

    osal_pr_info("[%s, %d]clear cf debug error, magic1_id:%d, magic2_id:1\n", __func__, __LINE__, fchm_id);
    if (fchm_id >= (uint16_t)L2_FCHM_ACORE_MAX || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if (fchm_sysreg_map[fchm_id].init_status != (uint8_t)1) {
        osal_pr_err("[%s, %d]sysreg_map magic1_id(%d) dosn't init\n", __func__, __LINE__, fchm_id);
        return -3;
    }

    osal_mutex_lock(&g_map_mutex);
    /* Unlock password */
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].passwd_addr_offset, UNLOCK_PASSWORD);
    /* Read debug_err_ctrl val */
    regmap_read(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, &val);
    err1_bit = l2fchm_hw_config[fchm_id].err1_bit;
    /* Clear cf error */
    val &= ~((uint32_t)0x1 << err1_bit);
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, val);
    osal_mutex_unlock(&g_map_mutex);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_clear_cf_debug_port);

/* Warning: Before calling this API, it is necessary to ensure that
   the corresponding subsystem is powered on and ready */
int32_t l2_fchm_clear_ncf_debug_port(uint16_t fchm_id)
{
    uint32_t val = 0x0;
    uint32_t err2_bit;

    osal_pr_info("[%s, %d]clear ncf debug error, magic1_id:%d\n", __func__, __LINE__, fchm_id);
    if (fchm_id >= (uint16_t)L2_FCHM_ACORE_MAX || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if (fchm_sysreg_map[fchm_id].init_status != (uint8_t)1) {
        osal_pr_err("[%s, %d]sysreg_map magic1_id(%d) dosn't init\n", __func__, __LINE__, fchm_id);
        return -3;
    }
    osal_mutex_lock(&g_map_mutex);
    /* Unlock password */
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].passwd_addr_offset, UNLOCK_PASSWORD);
    /* Read debug_err_ctrl val */
    regmap_read(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, &val);
    err2_bit = l2fchm_hw_config[fchm_id].err2_bit;
    /* Clear cf error */
    val &= ~((uint32_t)0x1 << err2_bit);
    regmap_write(fchm_sysreg_map[fchm_id].sysreg, l2fchm_hw_config[fchm_id].ctrl_addr_offset, val);
    osal_mutex_unlock(&g_map_mutex);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_clear_ncf_debug_port);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t l2_fchm_load_or_not(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)L2_FCHM_ACORE_MAX || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if (l2fchm_hw_config[fchm_id].status == (uint8_t)disable)
        return -1;
    else
        return 0;
}

void l2_fchm_ctrl_enable(uint16_t fchm_id)
{
    void __iomem *fchm_ncf_en;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]magic1_id(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return;
    }
    fchm_ncf_en = (void __iomem *)l2_fchm_ctrl[fchm_id].fchm_err_code_en;
    __raw_writel(L2_FCHM_CTRL_NCF_EN_FIELD, fchm_ncf_en);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (L2_FCHM_CTRL_NCF_EN_FIELD != __raw_readl(fchm_ncf_en)) {
        return;
    }
    osal_pr_debug("[%s, %d]Enable magic1_id(%d) collect\n", __func__, __LINE__, fchm_id);
    return;
}

static void l2_fchm_ctrl_disable(int16_t fchm_id)
{
    void __iomem *fchm_ncf_en = (void __iomem *)l2_fchm_ctrl[fchm_id].fchm_err_code_en;
    uint32_t val = 0x0;

    if (fchm_ncf_en == NULL) {
        osal_pr_err("[%s, %d]fchm_ncf_en is NULL\n", __func__, __LINE__);
        return;
    }

    __raw_writel(val, fchm_ncf_en);
    if (val != __raw_readl(fchm_ncf_en)) {
        osal_pr_warn("[%s, %d]l2 ncf have a starting err\n", __func__, __LINE__);
        return;
    }
    osal_pr_info("[%s, %d]Disable magic1_id(%d) collect error succ\n", __func__, __LINE__, fchm_id);
    return;
}

int32_t l2_fchm_assert_sw_error(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint16_t errcode = fchm_err_code;
    uint16_t ex_errnum;
    uint16_t hw_errnum;
    void __iomem *addr;
    uint16_t count;
    uint32_t bit;
    uint32_t val;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    ex_errnum = (uint16_t)l2fchm_hw_config[fchm_id].ex_err_num;
    hw_errnum = (uint16_t)l2fchm_hw_config[fchm_id].hw_err_num;
    fchm_err_code = fchm_err_code - ex_errnum - hw_errnum - (uint16_t)VAL_1;
    count = fchm_err_code / (uint16_t)VAL_32;
    bit = (uint32_t)fchm_err_code % (uint32_t)VAL_32;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    addr = l2_fchm_ctrl[fchm_id].fchm_sw_assert + count * VAL_4;
    val = __raw_readl(addr);
    val |= ((uint32_t)L2_FCHM_CTRL_SW_ERR_FIELD << bit);
    __raw_writel(val, addr);
    osal_pr_warn("[%s, %d][warn] Now! Assert magic1_id:%d, magic2_id:%d Software\n", __func__, __LINE__, fchm_id, errcode);
    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t l2_fchm_deassert_sw_error(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint16_t errcode = fchm_err_code;
    uint16_t ex_errnum;
    uint16_t hw_errnum;
    void __iomem *addr;
    uint16_t count;
    uint32_t bit;
    uint32_t val;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    ex_errnum = (uint16_t)l2fchm_hw_config[fchm_id].ex_err_num;
    hw_errnum = (uint16_t)l2fchm_hw_config[fchm_id].hw_err_num;
    fchm_err_code = fchm_err_code - ex_errnum - hw_errnum - (uint16_t)VAL_1;
    count = fchm_err_code / (uint16_t)VAL_32;
    bit = (uint32_t)fchm_err_code % (uint32_t)VAL_32;
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    addr = l2_fchm_ctrl[fchm_id].fchm_sw_assert + count * VAL_4;
    val = __raw_readl(addr);
    val &= ~((uint32_t)L2_FCHM_CTRL_SW_ERR_FIELD << bit);
    __raw_writel(val, addr);
    osal_pr_warn("[%s, %d][warn] Now! Disassert magic1_id:%d, magic2_id:%d Software code\n",
        __func__, __LINE__,fchm_id, errcode);
    return 0;
}

void l2_fchm_clear_errcode(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]magic1_id(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return;
    }
    __raw_writel(L2_FCHM_CLEAR_ERRCODE, l2_fchm_ctrl[fchm_id].fchm_err_code);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t l2_fchm_hw_init(uint16_t fchm_id)
{
    uint64_t l2_ex_vid_num;
    uint64_t l2_hw_vid_num;
    uint64_t l2_sw_vid_num;
    uint64_t l2_hw_en_num;
    uint64_t l2_sw_en_num;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    l2_fchm_ctrl[fchm_id].fchm_err_code = osal_iomap(l2fchm_hw_config[fchm_id].ncf_err_code, VAL_4);
    l2_fchm_ctrl[fchm_id].cf_fchm_err_code = osal_iomap(l2fchm_hw_config[fchm_id].cf_err_code, VAL_4);
    l2_fchm_ctrl[fchm_id].fchm_err_code_en = osal_iomap(l2fchm_hw_config[fchm_id].ncf_ctrl_en, VAL_4);
    l2_fchm_ctrl[fchm_id].fchm_reg_passwd = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        (uint32_t)L2_FCHM_PASSWORD_OFFSET, VAL_4);

    /* Initialize each l2fchm registers of vid */
    l2_ex_vid_num = l2fchm_hw_config[fchm_id].ex_err_num / VAL_8 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_ex_vid_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base, VAL_4);
    l2_hw_vid_num = l2fchm_hw_config[fchm_id].hw_err_num / VAL_8 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_hw_vid_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        l2_ex_vid_num*VAL_4, l2_hw_vid_num*VAL_4);
    l2_sw_vid_num = l2fchm_hw_config[fchm_id].sw_err_num / VAL_8 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_sw_vid_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        l2_ex_vid_num*VAL_4 + l2_hw_vid_num*VAL_4, l2_sw_vid_num*VAL_4);

    /* Initialize each l2fchm registers of enable */
    l2_fchm_ctrl[fchm_id].fchm_ex_en_set= osal_iomap(l2fchm_hw_config[fchm_id].ex_en_base, VAL_4);
    l2_hw_en_num = l2fchm_hw_config[fchm_id].hw_err_num / VAL_32 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_hw_en_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_en_base + VAL_4,
        l2_hw_en_num*VAL_4);
    l2_sw_en_num = l2fchm_hw_config[fchm_id].sw_err_num / VAL_32 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_sw_en_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_en_base + VAL_4 +
        l2_hw_en_num*VAL_4 + L2_FCHM_VID_OFFSET, l2_sw_en_num*VAL_4);

    /* Initialize each l2fchm sw assert reg */
    if ((uint16_t)FchmId_Cpu_Mp4 == fchm_id) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        l2_fchm_ctrl[fchm_id].fchm_sw_assert = osal_iomap((phys_addr_t)(l2fchm_hw_config[fchm_id].l2_fchm_sw_assert + L2_FCHM_VID_OFFSET),
            VAL_4 * VAL_16);
    } else if ((uint16_t)FchmId_Cpu_Mp2 == fchm_id) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        l2_fchm_ctrl[fchm_id].fchm_sw_assert = osal_iomap((phys_addr_t)(l2fchm_hw_config[fchm_id].l2_fchm_sw_assert + L2_FCHM_VID_OFFSET),
            VAL_4 * VAL_17);
    } else {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        l2_fchm_ctrl[fchm_id].fchm_sw_assert = osal_iomap((phys_addr_t)(l2fchm_hw_config[fchm_id].l2_fchm_sw_assert + L2_FCHM_VID_OFFSET),
            VAL_4);
    }
    /* Updata status */
    l2_fchm_ctrl[fchm_id].init_status = (uint8_t)INIT_OK;
    osal_pr_info("[%s, %d]l2_fchm(%d) hw init succ!\n", __func__, __LINE__, fchm_id);
    return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t fchm_code_detect_switch(uint16_t fchm_id, uint16_t fchm_err_code,
    int8_t on_off_flag)
{
    //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
    uint16_t errcode = fchm_err_code;
    uint16_t ex_err_num;
    uint16_t hw_err_num;
    uint16_t max_errcode;
    void __iomem *addr;
    uint32_t count;
    uint32_t bit;
    uint32_t val;
    uint32_t rd_val;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)MAX_L2_FCHM_ID ||on_off_flag >
        (int8_t)FCHM_INT_OFF || on_off_flag < (int8_t)FCHM_INT_ON ||
        fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d, or flag:%d is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code, on_off_flag);
        return -1;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code >= max_errcode) {
        osal_pr_err("[%s, %d] magic2_id:%d is wrong\n", __func__, __LINE__, fchm_err_code);
        return -1;
    }
    ex_err_num = (uint16_t)l2fchm_hw_config[fchm_id].ex_err_num;
    hw_err_num = (uint16_t)l2fchm_hw_config[fchm_id].hw_err_num;
    fchm_err_code = fchm_err_code - (uint16_t)VAL_1;
    if (fchm_err_code < ex_err_num) {
        bit = (uint32_t)fchm_err_code % VAL_32;
        addr = l2_fchm_ctrl[fchm_id].fchm_ex_en_set;
    } else if (fchm_err_code < (ex_err_num + hw_err_num)) {
        fchm_err_code = fchm_err_code - ex_err_num;
        count = (uint32_t)fchm_err_code / VAL_32;
        bit = (uint32_t)fchm_err_code % VAL_32;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_hw_en_set + count*VAL_4;
    } else {
        if (fchm_id == (uint16_t)FchmId_Bpu_Hpy || fchm_id == (uint16_t)FchmId_Bpu_Vm1 || fchm_id == (uint16_t)FchmId_Bpu_Vm0) { 
            osal_pr_err("[%s, %d] TODO: BPU fchm_sw_en_set can not R/W\n", __func__, __LINE__);
            return -3;
        }
        fchm_err_code = fchm_err_code - ex_err_num - hw_err_num;
        count = (uint32_t)fchm_err_code / VAL_32;
        bit = (uint32_t)fchm_err_code % VAL_32;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_sw_en_set + count*VAL_4;
    }
    val = __raw_readl(addr);
    if (on_off_flag == (int8_t)FCHM_INT_ON) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        val |= BIT(bit);
    } else {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        val &= ~ BIT(bit);
    }
    __raw_writel(val, addr);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    rd_val = __raw_readl(addr);
    if (val != rd_val) {
        osal_pr_debug("[%s, %d]Readback is failed, val:%d, read_val:%d\n", __func__, __LINE__, val, rd_val);
        return -3;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    osal_pr_debug("[%s, %d][warn]magic1_id:%d, magic2_id:%d %s detect\n", __func__, __LINE__,
        fchm_id, errcode, ((on_off_flag == (int8_t)FCHM_INT_ON) ? "open" : "close"));
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(fchm_code_detect_switch);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t fchm_code_set_vm(uint16_t fchm_id, uint16_t fchm_err_code,
    int8_t vm_id)
{
    //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
    uint16_t errcode = fchm_err_code;
    uint16_t ex_err_num;
    uint16_t hw_err_num;
    uint16_t max_errcode;
    void __iomem *addr;
    uint32_t core_bit;
    uint32_t count;
    uint32_t bit;
    uint32_t val;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)MAX_L2_FCHM_ID ||
        vm_id > (int8_t)RCORE_VM7 || fchm_err_code == (uint16_t)0 ||
        vm_id < (int8_t)ACORE_VM0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d, vmid:%d is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code, vm_id);
        return -2;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code >= max_errcode) {
        osal_pr_err("[%s, %d] l2_fchm driver(%d)isn't load OK or magic2_id:%d\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }
    ex_err_num = (uint16_t)l2fchm_hw_config[fchm_id].ex_err_num;
    hw_err_num = (uint16_t)l2fchm_hw_config[fchm_id].hw_err_num;
    fchm_err_code = fchm_err_code - (uint16_t)VAL_1;
    if (fchm_err_code < ex_err_num) {
        count = (uint32_t)fchm_err_code / VAL_8;
        bit = (uint32_t)fchm_err_code % VAL_8;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_ex_vid_set + count * VAL_4;
    } else if (fchm_err_code < (ex_err_num + hw_err_num)) {
        fchm_err_code = fchm_err_code - ex_err_num;
        count = (uint32_t)fchm_err_code / VAL_8;
        bit = (uint32_t)fchm_err_code % VAL_8;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_hw_vid_set + count * VAL_4;
    } else {
        fchm_err_code = fchm_err_code - ex_err_num - hw_err_num;
        count = (uint32_t)fchm_err_code / VAL_8;
        bit = (uint32_t)fchm_err_code % VAL_8;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_sw_vid_set + count * VAL_4;
    }
    core_bit = bit * (uint32_t)VAL_4;
    val = __raw_readl(addr);
    val &= ~((uint32_t)L2_FCHM_VID_VM_FIELD << (core_bit));
    val |= ((uint32_t)vm_id & (uint32_t)L2_FCHM_VID_VM_FIELD) << core_bit;
    __raw_writel(val, addr);
    osal_pr_warn("[%s, %d][warn]magic1_id:%d, magic2_id:%d set vm(%d) succ\n", __func__, __LINE__, fchm_id, errcode, vm_id);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(fchm_code_set_vm);

void l2_fchm_enable_errcode(uint16_t fchm_id)
{
    uint16_t l2_hw_en_num;
    uint16_t l2_sw_en_num;
    uint32_t i = 0;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    /* enable all ex fchm_err_code */
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
    __raw_writel(L2_FCHM_FFFFFFFF, l2_fchm_ctrl[fchm_id].fchm_ex_en_set);

    /* enable all hw fchm_err_code */
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2_hw_en_num = l2fchm_hw_config[fchm_id].hw_err_num / VAL_32 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for (i = 0; i < l2_hw_en_num; i++) {
        /* disable xpcs fchm_err_code for workaround */
        if (fchm_id == (uint16_t)FchmId_Hsi && i == (uint32_t)3) {
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
            __raw_writel(0xFFFFCFFF, l2_fchm_ctrl[fchm_id].fchm_hw_en_set + i * VAL_4);
            continue;
        }
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        __raw_writel(L2_FCHM_FFFFFFFF, l2_fchm_ctrl[fchm_id].fchm_hw_en_set + i * VAL_4);
    }

    /* enable all sw fchm_err_code */
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2_sw_en_num = l2fchm_hw_config[fchm_id].sw_err_num / VAL_32 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (fchm_id == 17 || fchm_id == 18 || fchm_id == 19) {
        /* TODO: SKIP BPU */
    } else {
        for (i = 0; i < l2_sw_en_num; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
            __raw_writel(L2_FCHM_FFFFFFFF, l2_fchm_ctrl[fchm_id].fchm_sw_en_set + i * VAL_4);
        }
        //workaroud for emmc error problem
        if (fchm_id == (uint16_t)FchmId_Peri) {
#define EMMC_NCF_ERR 10U
#define EMMC_CF_ERR  11U
            (void)fchm_code_set_vm((uint16_t)FchmId_Peri, EMMC_NCF_ERR, (int8_t)ACORE_VM0);
            (void)fchm_code_set_vm((uint16_t)FchmId_Peri, EMMC_CF_ERR, (int8_t)ACORE_VM0);
        }
    }
    return;
}

void l2_fchm_disable_errcode(uint16_t fchm_id)
{
    uint16_t l2_hw_en_num;
    uint16_t l2_sw_en_num;
    uint32_t i = 0;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }

    /* disable all ex fchm_err_code */
    __raw_writel(0, l2_fchm_ctrl[fchm_id].fchm_ex_en_set);

    /* disable all hw fchm_err_code */
    l2_hw_en_num = (uint16_t)(l2fchm_hw_config[fchm_id].hw_err_num / VAL_32 + VAL_1);
    for (i = 0; i < l2_hw_en_num; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        __raw_writel(0, l2_fchm_ctrl[fchm_id].fchm_hw_en_set +  i * VAL_4);
    }

    /* disable all sw fchm_err_code */
    l2_sw_en_num = (uint16_t)(l2fchm_hw_config[fchm_id].sw_err_num / VAL_32 + VAL_1);
    if (fchm_id == (uint16_t)FchmId_Bpu_Hpy || fchm_id == (uint16_t)FchmId_Bpu_Vm1 || fchm_id == (uint16_t)FchmId_Bpu_Vm0) { 
        /* TODO: SKIP BPU */
    } else {
        for (i = 0; i < l2_sw_en_num; i++) {
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
            __raw_writel(0, l2_fchm_ctrl[fchm_id].fchm_sw_en_set + i * VAL_4);
        }
    }
    return;
}

void l2_fchm_vid_init(uint16_t fchm_id)
{
    struct errcode_info * code_info;
    uint16_t max_code;
    uint16_t i;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    max_code = diag_get_max_errorcod(fchm_id);
    for (i = 1; i <= max_code; i++) {
        code_info = diag_get_info_by_errcode(fchm_id, i);
        if (code_info->fusa_enable == (uint8_t)Disable)
            continue;
        if (code_info->err_level == (uint8_t)CF && code_info->selfcheck_core == (uint8_t)Acore)
            (void)fchm_code_set_answer_core(fchm_id, i, (int8_t)ACORE_ANS);
    }
}

void l2_fchm_dynamics_hw_init(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    /* Set code(176) to Rcore for debug test */
#define FCHM_SW_ERR_BEGIN 176
    if (fchm_id == (uint16_t)FchmId_Cpu_Mp4)
        fchm_code_set_answer_core((uint16_t)FchmId_Cpu_Mp4, (uint16_t)FCHM_SW_ERR_BEGIN, (int8_t)RCORE_ANS);
    /* Clear ncf l2fchm error code */
    l2_fchm_clear_errcode(fchm_id);
    /* enable l2_fchm collect */
    (void)l2_fchm_ctrl_enable(fchm_id);
    osal_pr_info("l2 fchm dynamics config successfully, magic1_id = %d\n", fchm_id);
}

void l2_fchm_dynamics_hw_deinit(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2_fchm_ctrl_disable(fchm_id);
}


void l2_fchm_sysreg_init(struct platform_device *pdev, uint16_t fchm_id)
{
    // init all sysreg
    fchm_sysreg_map[fchm_id].sysreg = syscon_ipc_node_to_regmap(pdev->dev.of_node, 0);
    fchm_sysreg_map[fchm_id].init_status = (uint8_t)1;
    osal_pr_info("[%s, %d]magic1_id:%d sysreg_init successfully\n", __func__, __LINE__, fchm_id);
}

int32_t l2_fchm_probe(struct platform_device *pdev)
{
    uint16_t fchm_id;

    for (fchm_id = (uint16_t)0; fchm_id < (uint16_t)L2_FCHM_ACORE_MAX; fchm_id++) {
        l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
    }
    osal_mutex_init(&g_map_mutex);
    osal_pr_info("[%s, %d]l2fchm probe successfully\n", __func__, __LINE__);
    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint16_t l2_fchm_get_ncf_errcode(uint16_t fchm_id)
{
    void __iomem * ncf_base;
    uint16_t errcode;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]l2_fchm(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    ncf_base = l2_fchm_ctrl[fchm_id].fchm_err_code;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    errcode = (uint16_t)__raw_readl((uint32_t *)ncf_base);
    errcode = (errcode & ((uint16_t)L2_FCHM_CTRL_NCF_ERR_CODE_FIELD <<
        (uint16_t)L2_FCHM_CTRL_NCF_ERR_CODE_BITS)) >>
        (uint16_t)L2_FCHM_CTRL_NCF_ERR_CODE_BITS;
    return errcode;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_get_ncf_errcode);

int32_t fchm_code_set_answer_core(uint16_t fchm_id,
    uint16_t fchm_err_code, int8_t answer_core)
{
    uint16_t ex_err_num;
    uint16_t hw_err_num;
    uint16_t max_errcode;
    void __iomem *addr;
    uint32_t core_bit;
    uint32_t count;
    uint32_t bit;
    uint32_t val;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)MAX_L2_FCHM_ID ||
        answer_core > (int8_t)RCORE_ANS || answer_core < (int8_t)ACORE_ANS ||
        fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d, flag:%d  is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code, answer_core);
        return -2;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code >= max_errcode) {
        osal_pr_err("[%s, %d] l2_fchm driver(%d)isn't load OK or magic2_id:%d\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }
    ex_err_num = (uint16_t)l2fchm_hw_config[fchm_id].ex_err_num;
    hw_err_num = (uint16_t)l2fchm_hw_config[fchm_id].hw_err_num;
    fchm_err_code = fchm_err_code - (uint16_t)VAL_1;
    if (fchm_err_code < ex_err_num) {
        count = (uint32_t)fchm_err_code / VAL_8;
        bit = (uint32_t)fchm_err_code % VAL_8;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_ex_vid_set + count * VAL_4;
    } else if (fchm_err_code < (ex_err_num + hw_err_num)) {
        fchm_err_code = fchm_err_code - ex_err_num;
        count = (uint32_t)fchm_err_code / VAL_8;
        bit = (uint32_t)fchm_err_code % VAL_8;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_hw_vid_set + count * VAL_4;
    } else {
        fchm_err_code = fchm_err_code - ex_err_num - hw_err_num;
        count = (uint32_t)fchm_err_code / VAL_8;
        bit = (uint32_t)fchm_err_code % VAL_8;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_sw_vid_set + count * VAL_4;
    }
    core_bit = bit * VAL_4;
    val = __raw_readl(addr);
    val &= ~((uint32_t)VAL_1 << (core_bit + (uint32_t)L2_FCHM_ANSWER_CORE_BITS));
    val |= ((uint32_t)answer_core & (uint32_t)VAL_1) << (core_bit + (uint32_t)L2_FCHM_ANSWER_CORE_BITS);
    __raw_writel(val, addr);
//    osal_pr_debug("[%s, %d][warn]magic1_id:%d, magic2_id:%d set answer core(%d) succ\n",
//         __func__, __LINE__, fchm_id, errcode, answer_core);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(fchm_code_set_answer_core);

