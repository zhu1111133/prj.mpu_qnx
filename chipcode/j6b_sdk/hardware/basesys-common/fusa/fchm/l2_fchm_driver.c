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
#include <osal.h>

#if defined __QNX__
#include <hobot_diag.h>
#include <regmap.h>
#else
/* linux */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/bits.h>
#include <linux/hobot_diag.h>
#include <linux/platform_device.h>
#include <linux/of_device.h>
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/hobot_diag_id.h>
#endif

/* common */
#include "l2_fchm_driver.h"
#include "../diag/diag.h"
#include "../diag/diag_error_table.h"
#include "../diag/fchm_err_define/common.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct l2_fchm_hw_config *l2fchm_hw_config = NULL;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct l2_fchm_ctrl_info *l2_fchm_ctrl = NULL;
extern uint32_t g_os_vm_id;
static osal_raw_spinlock_t g_l2fchm_switch_spinlock;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint32_t fchm_init_cb[FH_MAX_NUM] = {0};

#ifdef __linux__
struct cluster_fchm_inf {
    uint16_t first_fchm_id;
    uint16_t sum_fchm;
};
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
struct cluster_fchm_inf g_cluster_fchmid[MAX_CLUSTER] = {{69U, 2U},   /* Cluster 0 */
                                                         {67U, 2U},   /* Cluster 1 */
                                                         {65U, 2U},   /* Cluster 2 */
                                                         {63U, 2U},   /* Cluster 3 */
                                                         {71U, 2U}};  /* Cluster 4 */

static void hobot_get_cpu_mpidr(void *mpidr)
{
    /* coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01 */
    *((uint64_t *)mpidr) = read_cpuid_mpidr() & MPIDR_HWID_BITMASK;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static void hobot_cpu_get_hw_id(uint32_t cpu, uint32_t *hw_cluster_id)
{
    uint64_t mpidr;

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    smp_call_function_single(cpu, hobot_get_cpu_mpidr, &mpidr, 1);
    /* coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01 */
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS] ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS] ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    *hw_cluster_id = MPIDR_AFFINITY_LEVEL(mpidr, 2U);
}

extern void fchm_dynamics_init(uint16_t fchm_id);
extern void fchm_dynamics_deinit(uint16_t fchm_id);
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t l2fchm_cpu_online_cb(uint32_t cpu)
{
    uint32_t hw_cluster_id;
    uint16_t fchm_id;
    uint16_t fchm_id_max;
    uint16_t i;

    hobot_cpu_get_hw_id(cpu, &hw_cluster_id);
    fchm_id = g_cluster_fchmid[hw_cluster_id].first_fchm_id;
    if (fchm_init_cb[fchm_id] == 1U) {
        fchm_id_max = fchm_id + g_cluster_fchmid[hw_cluster_id].sum_fchm;
        for (i = fchm_id; i < fchm_id_max; i++)
            fchm_dynamics_init(i);
    }
    return 0;
}

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
static int32_t l2fchm_cpu_offline_cb(uint32_t cpu)
{
    uint32_t other_cpu_state = 0U;
    uint32_t other_cpu;
    uint16_t fchm_id;
    uint32_t hw_cluster_id;
    uint32_t other_hw_cluster_id;
    uint16_t fchm_id_max;
    uint16_t i;

    hobot_cpu_get_hw_id(cpu, &hw_cluster_id);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    for_each_online_cpu(other_cpu) {
        if (other_cpu == cpu)
            continue;
        hobot_cpu_get_hw_id(other_cpu, &other_hw_cluster_id);
        if (other_hw_cluster_id == hw_cluster_id) {
            pr_debug("hw Cluster %d still has online CPU: %d\n", hw_cluster_id, other_cpu);
            other_cpu_state = 1U;
        }
    }
    if (other_cpu_state == 0U) {
        fchm_id = g_cluster_fchmid[hw_cluster_id].first_fchm_id;
        fchm_id_max = fchm_id + g_cluster_fchmid[hw_cluster_id].sum_fchm;
        for (i = fchm_id; i < fchm_id_max; i++)
            fchm_dynamics_deinit(i);
    }
    return 0;
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t l2_fchm_load_or_not(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if (l2fchm_hw_config[fchm_id].status == (uint8_t)disable)
        return -1;
    return 0;
}

/**
 * @file: l2_fchm_driver.c
 * @
 * @NO{S20E01C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 * @Requirement ID {SYSSW-S20E01C02-00009}
 */
void l2_fchm_ctrl_enable(uint16_t fchm_id)
{
    void __iomem *fchm_ncf_en;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]magic1_id(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return;
    }
    fchm_ncf_en = (void __iomem *)l2_fchm_ctrl[fchm_id].fchm_err_code_en;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(L2_FCHM_CTRL_NCF_EN_FIELD, fchm_ncf_en);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    if (L2_FCHM_CTRL_NCF_EN_FIELD != __raw_readl(fchm_ncf_en)) {
        return;
    }
    diag_debug_info("[%s, %d]Enable magic1_id(%d) collect\n", __func__, __LINE__, fchm_id);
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
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, fchm_ncf_en);
    // osal_pr_info("[%s, %d]Disable magic1_id(%d) collect error succ\n", __func__, __LINE__, fchm_id);
    return;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t l2_fchm_assert_sw_error(uint16_t fchm_id, uint16_t fchm_err_code)
{
    uint16_t errcode = fchm_err_code;
    uint16_t ex_errnum;
    uint16_t hw_errnum;
    void __iomem *addr;
    uint16_t count;
    uint32_t bit;
    uint32_t val;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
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
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(addr);
    val |= ((uint32_t)L2_FCHM_CTRL_SW_ERR_FIELD << bit);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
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

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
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
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(addr);
    val &= ~((uint32_t)L2_FCHM_CTRL_SW_ERR_FIELD << bit);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, addr);
    osal_pr_warn("[%s, %d][warn] Now! Disassert magic1_id:%d, magic2_id:%d Software code\n",
        __func__, __LINE__,fchm_id, errcode);
    return 0;
}

void l2_fchm_clear_errcode(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]magic1_id(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return;
    }
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(L2_FCHM_CLEAR_ERRCODE, l2_fchm_ctrl[fchm_id].fchm_err_code);
}


static inline uint64_t calc_vid_num(uint64_t err_num) {
    return (err_num < VAL_1) ? VAL_1 : ((err_num - VAL_1) / VAL_8 + VAL_1);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t l2_fchm_hw_init(uint16_t fchm_id)
{
    uint64_t l2_ex_vid_num;
    uint64_t l2_hw_vid_num;
    uint64_t l2_sw_vid_num;
    uint64_t l2_hw_en_num;
    uint64_t l2_sw_en_num;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    l2_fchm_ctrl[fchm_id].fchm_err_code = osal_iomap(l2fchm_hw_config[fchm_id].ncf_err_code, VAL_4);
    l2_fchm_ctrl[fchm_id].cf_fchm_err_code = osal_iomap(l2fchm_hw_config[fchm_id].cf_err_code, VAL_4);
    l2_fchm_ctrl[fchm_id].fchm_err_code_en = osal_iomap(l2fchm_hw_config[fchm_id].ncf_ctrl_en, VAL_4);
    l2_fchm_ctrl[fchm_id].fchm_reg_passwd = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        (uint32_t)L2_FCHM_PASSWORD_OFFSET, VAL_4);
    l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        (uint32_t)L2_FCHM_FUSA_CTRL, VAL_4);
    /* Initialize each l2fchm registers of vid */
    l2_ex_vid_num = calc_vid_num(l2fchm_hw_config[fchm_id].ex_err_num);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_ex_vid_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base, VAL_4);
    l2_hw_vid_num = calc_vid_num(l2fchm_hw_config[fchm_id].hw_err_num);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_hw_vid_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        l2_ex_vid_num*VAL_4, l2_hw_vid_num*VAL_4);
    l2_sw_vid_num = calc_vid_num(l2fchm_hw_config[fchm_id].sw_err_num);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_sw_vid_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_vid_base +
        l2_ex_vid_num*VAL_4 + l2_hw_vid_num*VAL_4, l2_sw_vid_num*VAL_4);

    /* Initialize each l2fchm registers of enable */
    //coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
    l2fchm_hw_config[fchm_id].ex_en_base |= (g_os_vm_id << 12);
    l2_fchm_ctrl[fchm_id].fchm_ex_en_set= osal_iomap(l2fchm_hw_config[fchm_id].ex_en_base, VAL_4);
    l2_hw_en_num = l2fchm_hw_config[fchm_id].hw_err_num / VAL_32 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_hw_en_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_en_base + VAL_4,
        l2_hw_en_num*VAL_4);
    l2_sw_en_num = l2fchm_hw_config[fchm_id].sw_err_num / VAL_32 + VAL_1;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    l2_fchm_ctrl[fchm_id].fchm_sw_en_set = osal_iomap(l2fchm_hw_config[fchm_id].ex_en_base + VAL_4 +
        l2_hw_en_num*VAL_4 + L2_FCHM_VID_OFFSET, l2_sw_en_num*VAL_4);
    /* Updata status */
    l2_fchm_ctrl[fchm_id].init_status = (uint8_t)INIT_OK;
    osal_pr_info("[%s, %d]l2_fchm(%d) hw init succ!\n", __func__, __LINE__, fchm_id);
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void l2_fchm_hw_deinit(uint16_t fchm_id)
{
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_err_code);
    osal_iounmap(l2_fchm_ctrl[fchm_id].cf_fchm_err_code);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_err_code_en);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_ex_vid_set);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_hw_vid_set);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_sw_vid_set);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_ex_en_set);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_hw_en_set);
    osal_iounmap(l2_fchm_ctrl[fchm_id].fchm_sw_en_set);
    l2_fchm_ctrl[fchm_id].init_status = (uint8_t)NOT_INIT_OK;
    osal_pr_info("[%s, %d]l2_fchm(%d) hw deinit succ!\n", __func__, __LINE__, fchm_id);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t fchm_code_get_enable(uint16_t fchm_id, uint16_t fchm_err_code)
{
    //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
    uint16_t ex_err_num;
    uint16_t hw_err_num;
    uint16_t max_errcode;
    void __iomem *addr;
    uint32_t count;
    uint32_t bit;
    uint32_t val;
    uint64_t flags;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)g_acore_fchmid_max ||
        fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code > max_errcode) {
        osal_pr_err("[%s, %d] magic1_id:%d magic2_id:%d is wrong\n", __func__,
            __LINE__, fchm_id, fchm_err_code);
        return -2;
    }
    if (l2fchm_hw_config[fchm_id].status != (uint8_t)enable) {
        return -3;
    }
    if (l2_fchm_ctrl[fchm_id].init_status != (uint8_t)INIT_OK) {
        return -4;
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
        fchm_err_code = fchm_err_code - ex_err_num - hw_err_num;
        count = (uint32_t)fchm_err_code / VAL_32;
        bit = (uint32_t)fchm_err_code % VAL_32;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_sw_en_set + count*VAL_4;
    }
    osal_raw_spin_lock_irqsave(&g_l2fchm_switch_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(addr);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    val = (val >> bit) & 0x1;
    osal_raw_spin_unlock_irqrestore(&g_l2fchm_switch_spinlock, &flags);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    return val;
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
    uint64_t flags;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)g_acore_fchmid_max ||on_off_flag >
        (int8_t)FCHM_INT_OFF || on_off_flag < (int8_t)FCHM_INT_ON ||
        fchm_err_code == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d or magic2_id:%d, or flag:%d is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code, on_off_flag);
        return -1;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code > max_errcode) {
        osal_pr_err("[%s, %d] magic1_id:%d magic2_id:%d is wrong\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -2;
    }
    if (l2fchm_hw_config[fchm_id].status != (uint8_t)enable) {
        return -3;
    }
    if (l2_fchm_ctrl[fchm_id].init_status != (uint8_t)INIT_OK) {
        return -4;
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
        fchm_err_code = fchm_err_code - ex_err_num - hw_err_num;
        count = (uint32_t)fchm_err_code / VAL_32;
        bit = (uint32_t)fchm_err_code % VAL_32;
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        addr = l2_fchm_ctrl[fchm_id].fchm_sw_en_set + count*VAL_4;
    }

    osal_raw_spin_lock_irqsave(&g_l2fchm_switch_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(addr);
    if (on_off_flag == (int8_t)FCHM_INT_ON) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        val |= BIT(bit);
    } else {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        val &= ~ BIT(bit);
    }
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, addr);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    rd_val = __raw_readl(addr);
    if (val != rd_val) {
        osal_raw_spin_unlock_irqrestore(&g_l2fchm_switch_spinlock, &flags);
        // diag_debug_info("[%s, %d]Readback is failed, val:%d, read_val:%d\n", __func__, __LINE__, val, rd_val);
        return -3;
    }
    osal_raw_spin_unlock_irqrestore(&g_l2fchm_switch_spinlock, &flags);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    diag_debug_info("[%s, %d][warn]magic1_id:%d, magic2_id:%d %s detect\n", __func__, __LINE__,
        fchm_id, errcode, ((on_off_flag == (int8_t)FCHM_INT_ON) ? "open" : "close"));
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(fchm_code_detect_switch);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t fchm_code_set_vm(uint16_t fchm_id, uint16_t fchm_err_code,
    uint32_t vm_id)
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
    uint64_t flags;

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)g_acore_fchmid_max ||
        vm_id > (uint32_t)RCORE_VM7 || fchm_err_code == (uint16_t)0) {
        diag_debug_info("[%s, %d]magic1_id:%d or magic2_id:%d, vmid:%d is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code, vm_id);
        return -2;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code >= max_errcode) {
        diag_debug_info("[%s, %d] l2_fchm driver(%d)isn't load OK or magic2_id:%d\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }
    if (l2fchm_hw_config[fchm_id].status != (uint8_t)enable) {
        return -3;
    }
    if (l2_fchm_ctrl[fchm_id].init_status != (uint8_t)INIT_OK) {
        return -4;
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
    osal_raw_spin_lock_irqsave(&g_l2fchm_switch_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(addr);
    val &= ~((uint32_t)L2_FCHM_VID_VM_FIELD << (core_bit));
    val |= ((uint32_t)vm_id & (uint32_t)L2_FCHM_VID_VM_FIELD) << core_bit;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, addr);
    osal_raw_spin_unlock_irqrestore(&g_l2fchm_switch_spinlock, &flags);
    diag_debug_info("[%s, %d][warn]magic1_id:%d, magic2_id:%d set vm(%d) succ\n", __func__, __LINE__, fchm_id, errcode, vm_id);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(fchm_code_set_vm);

void l2_fchm_enable_errcode(uint16_t fchm_id)
{
    struct errcode_info * code_info;
    uint16_t max_errcode;
    uint16_t errcode;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    for (errcode = 1; errcode <= max_errcode; errcode++) {
        code_info = diag_get_info_by_errcode(fchm_id, errcode);
        if (code_info == NULL) {
            osal_pr_err("[%s, %d] code_info NULL for errcode:%d\n", __func__, __LINE__, errcode);
            continue;
        }
         if (code_info->fusa_enable == (uint8_t)Enable && code_info->selfcheck_core == (uint8_t)Acore) {
            (void)fchm_code_detect_switch(fchm_id, errcode, (int8_t)FCHM_INT_ON);
        }
    }
    return;
}

void l2_fchm_disable_errcode(uint16_t fchm_id)
{
    struct errcode_info * code_info;
    uint16_t max_errcode;
    uint16_t errcode;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    for (errcode = 1; errcode <= max_errcode; errcode++) {
        code_info = diag_get_info_by_errcode(fchm_id, errcode);
        if (code_info == NULL) {
            osal_pr_err("[%s, %d] code_info NULL for errcode:%d\n", __func__, __LINE__, errcode);
            continue;
        }
        if (code_info->fusa_enable == (uint8_t)Enable) {
            (void)fchm_code_detect_switch(fchm_id, errcode, (int8_t)FCHM_INT_OFF);
        }
    }
    return;
}

void l2_fchm_vid_init(uint16_t fchm_id, int8_t core_flag)
{
    struct errcode_info * code_info;
    uint16_t max_code;
    uint16_t i;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    max_code = diag_get_max_errorcod(fchm_id);
    for (i = 1; i <= max_code; i++) {
        code_info = diag_get_info_by_errcode(fchm_id, i);
        if (code_info == NULL) {
            osal_pr_err("[%s, %d] code_info NULL\n", __func__, __LINE__);
            continue;
        } else if (code_info->fusa_enable == (uint8_t)Disable) {
            continue;
        } else {
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
            if (code_info->partion_id == (uint8_t)g_os_vm_id) {
                (void)fchm_code_set_vm(fchm_id, i, (uint32_t)code_info->partion_id);
                if (code_info->err_level == (uint8_t)CF && code_info->selfcheck_core == (uint8_t)Acore)
                    (void)fchm_code_set_answer_core(fchm_id, i, core_flag);
            }
        }
    }
}

void l2_fchm_dynamics_hw_init(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    /* Clear ncf l2fchm error code */
    l2_fchm_clear_errcode(fchm_id);
    /* enable l2_fchm collect */
    (void)l2_fchm_ctrl_enable(fchm_id);
    osal_pr_info("l2 fchm dynamics config successfully, magic1_id = %d\n", fchm_id);
}

void l2_fchm_dynamics_hw_deinit(uint16_t fchm_id)
{
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    l2_fchm_ctrl_disable(fchm_id);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t l2_fchm_probe(struct platform_device *pdev)
{
    uint16_t fchm_id;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    l2fchm_hw_config = (struct l2_fchm_hw_config *)osal_kmalloc(g_acore_fchmid_max * (size_t)sizeof(struct l2_fchm_hw_config), (int32_t)OSAL_KMALLOC_KERNEL);
    if (l2fchm_hw_config == NULL) {
        osal_pr_err("[%s, %d]l2fchm_hw_config kmalloc fail\n", __func__, __LINE__);
        return -ENOMEM;
    }
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    l2_fchm_ctrl = (struct l2_fchm_ctrl_info *)osal_kmalloc(g_acore_fchmid_max * (size_t)sizeof(struct l2_fchm_ctrl_info), (int32_t)OSAL_KMALLOC_KERNEL);
    if (l2_fchm_ctrl == NULL) {
        osal_pr_err("[%s, %d]l2_fchm_ctrl kmalloc fail\n", __func__, __LINE__);
        return -ENOMEM;
    }
    for (fchm_id = (uint16_t)0; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
        l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
        l2fchm_hw_config[fchm_id].pm_status = 0U;
        l2fchm_hw_config[fchm_id].load_status = 0U;
#ifdef __linux__
        osal_raw_spin_init(&l2fchm_hw_config[fchm_id].pm_sta_spinlock);
#endif
    }

    osal_raw_spin_init(&g_l2fchm_switch_spinlock);
#ifdef __linux__
    {
    int32_t ret;
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (of_get_property(pdev->dev.of_node, "cpuhp-setup", NULL)) {
        ret = cpuhp_setup_state(CPUHP_AP_ONLINE_DYN,
                    "hobot_cpuhp/notify-l2fchm",
                    l2fchm_cpu_online_cb,
                    l2fchm_cpu_offline_cb);
        if (ret < 0) {
            pr_err("[%s, %d]hobot_cpuhp failed:%d\n", __func__, __LINE__, ret);
        }
    }
    }
#endif
    osal_pr_info("[%s, %d]l2fchm probe successfully\n", __func__, __LINE__);
    return 0;
}

#ifdef __linux__
static int32_t l2_fchm_remove(struct platform_device *pdev)
{
    pr_info("l2 fchm remove: do nothing.\n");
    return 0;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint16_t l2_fchm_get_ncf_errcode(uint16_t fchm_id)
{
    void __iomem * ncf_base;
    uint16_t errcode;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]l2_fchm(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return 0;
    }
    ncf_base = l2_fchm_ctrl[fchm_id].fchm_err_code;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    errcode = (uint16_t)__raw_readl((uint32_t *)ncf_base);
    errcode = (errcode & ((uint16_t)L2_FCHM_CTRL_NCF_ERR_CODE_FIELD <<
        (uint16_t)L2_FCHM_CTRL_NCF_ERR_CODE_BITS)) >>
        (uint16_t)L2_FCHM_CTRL_NCF_ERR_CODE_BITS;
    return errcode;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_get_ncf_errcode);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t fchm_code_set_answer_core(uint16_t fchm_id, uint16_t fchm_err_code, int8_t answer_core)
{
    //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
    uint16_t ex_err_num;
    uint16_t hw_err_num;
    uint16_t max_errcode;
    void __iomem *addr;
    uint32_t core_bit;
    uint32_t count;
    uint32_t bit;
    uint32_t val;
    uint64_t flags;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)g_acore_fchmid_max ||
        answer_core > (int8_t)RCORE_ANS || answer_core < (int8_t)ACORE_ANS ||
        fchm_err_code == (uint16_t)0) {
        diag_debug_info("[%s, %d]magic1_id:%d or magic2_id:%d, flag:%d  is wrong\n",
            __func__, __LINE__, fchm_id, fchm_err_code, answer_core);
        return -2;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    if (fchm_err_code > max_errcode) {
        diag_debug_info("[%s, %d] l2_fchm driver(%d)isn't load OK or magic2_id:%d\n", __func__, __LINE__, fchm_id, fchm_err_code);
        return -1;
    }
    if (l2fchm_hw_config[fchm_id].status != (uint8_t)enable) {
        return -3;
    }
    if (l2_fchm_ctrl[fchm_id].init_status != (uint8_t)INIT_OK) {
        return -4;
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
    osal_raw_spin_lock_irqsave(&g_l2fchm_switch_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(addr);
    val &= ~((uint32_t)VAL_1 << (core_bit + (uint32_t)L2_FCHM_ANSWER_CORE_BITS));
    val |= ((uint32_t)answer_core & (uint32_t)VAL_1) << (core_bit + (uint32_t)L2_FCHM_ANSWER_CORE_BITS);
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, addr);
    osal_raw_spin_unlock_irqrestore(&g_l2fchm_switch_spinlock, &flags);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(fchm_code_set_answer_core);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void l2_fchm_set_answer_core(uint16_t fchm_id)
{
    struct errcode_info * code_info;
    uint16_t max_errcode;
    uint16_t errcode;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong\n", __func__, __LINE__, fchm_id);
        return;
    }
    max_errcode = diag_get_max_errorcod(fchm_id);
    for (errcode = 1; errcode <= max_errcode; errcode++) {
        code_info = diag_get_info_by_errcode(fchm_id, errcode);
        if (code_info == NULL) {
            osal_pr_err("[%s, %d] code_info NULL\n", __func__, __LINE__);
            continue;
        }
        if (code_info->fusa_enable == (uint8_t)Enable && code_info->err_level == (uint8_t)CF) {
            (void)fchm_code_set_answer_core(fchm_id, errcode, (int8_t)RCORE_ANS);
        }
    }
    return;
}

#ifdef __linux__
static int32_t l2_fchm_resume(struct device *dev)
{
    pr_info("l2_fchm_resume successfully\n");
    return 0;
}

static int32_t l2_fchm_suspend(struct device *dev)
{
    pr_info("l2_fchm_suspend successfully\n");
    return 0;
}

static const struct of_device_id of_match[] = {
    { .compatible = "hobot,l2_fchm" },
    { },
};
MODULE_DEVICE_TABLE(of, of_match);
static const struct dev_pm_ops l2_fchm_pm_ops = {
    .suspend           = l2_fchm_suspend,
    .resume            = l2_fchm_resume,
};

static struct platform_driver l2_fchm_driver = {
    .driver = {
        .name              = "l2_fchm",
        .of_match_table    = of_match,
        .pm = &l2_fchm_pm_ops,
    },
    .probe             = l2_fchm_probe,
    .remove            = l2_fchm_remove,
};

static int __init l2_fchm_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&l2_fchm_driver);
    if (ret != 0) {
        pr_err("[%s, %d]l2 fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    }
    return ret;
}

static void __exit l2_fchm_exit(void)
{
    platform_driver_unregister(&l2_fchm_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
subsys_initcall_sync(l2_fchm_init);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
subsys_initcall(l2_fchm_init);
#endif
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(l2_fchm_exit);
MODULE_DESCRIPTION("L2_FCHM driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");
#endif /* end of Linux */
