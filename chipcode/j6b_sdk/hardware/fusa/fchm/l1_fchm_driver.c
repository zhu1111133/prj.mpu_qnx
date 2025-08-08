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
#if defined __linux__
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
#else
/* QNX */
#include <osal.h>
#endif

#include "l1_fchm_driver.h"
#include "l2_fchm_driver.h"
#include "../diag/diag_dev.h"
#include "../diag/diag.h"
#include "../diag/diag_error_table.h"
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct l2_fchm_hw_config l2fchm_hw_config[L2_FCHM_ACORE_MAX];
extern uint16_t l2_fchm_get_ncf_errcode(uint16_t fchm_id);
// l1_fusa ctrl reg
static struct l1_fchm_ctrl g_l1_fchm;
// fusa print swtich
extern bool print_switch;
extern struct diag_record_stl *diag_stl;

static void l1_fchm_clear_errcode(void)
{
    __raw_writel(L1_FCHM_CLEAR_ERRCODE, g_l1_fchm.l1_fchm_id_base);
}

static uint16_t l1_fchm_get_errcode(void)
{
    uint16_t fchm_id;

    fchm_id = (uint16_t)__raw_readl(g_l1_fchm.l1_fchm_id_base);
    fchm_id = (fchm_id & ((uint16_t)L1_FCHM_ERR_CODE_FIELD << (uint16_t)L1_FCHM_ERR_CODE_BITS))
            >> (uint16_t)L1_FCHM_ERR_CODE_BITS;
    return fchm_id;
}

/**
 * @NO{S20E01C02I}
 * @ASIL{QM}
 * @brief Enable fchm_id collect
 * @param[in] fchm_id: l2_fchm number
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void l1_fchm_enable(uint16_t fchm_id)
{
    uint16_t ret_fchm_id;
    uint32_t val = 0;
    uint32_t val_t;

    if (fchm_id >= (uint16_t)MAX_L2_FCHM_ID) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (l2fchm_hw_config[fchm_id].status == (uint8_t)disable) {
        return;
    }
    ret_fchm_id = fchm_id - (uint16_t)VAL_1;
    val = __raw_readl(g_l1_fchm.l1_fchm_en_base);
    val_t = (uint32_t)((uint32_t)L1_FCHM_EN_FIELD << (uint32_t)ret_fchm_id);
    val |= val_t;
    __raw_writel(val, g_l1_fchm.l1_fchm_en_base);
    osal_pr_debug("[%s, %d]magic1_id:%d enable successfully\n", __func__, __LINE__, fchm_id);
}

static void l1_fchm_ioremap_resource(void)
{
    if (g_l1_fchm.l1_status != 1) {
        g_l1_fchm.l1_fchm_id_base = osal_iomap(L1_FCHM_BASE + FCHM_ID_OFFSET, VAL_4);
        if (g_l1_fchm.l1_fchm_id_base == NULL) {
            return;
        }
        g_l1_fchm.l1_fchm_ctrl_en = osal_iomap(L1_FCHM_BASE + FCHM_CTRL_EN_OFFSET, VAL_4);
        if (g_l1_fchm.l1_fchm_ctrl_en == NULL) {
            return;
        }
        g_l1_fchm.l1_fchm_en_base = osal_iomap(L1_FCHM_BASE + l1_FCHM_EN_OFFSET, VAL_4);
        if (g_l1_fchm.l1_fchm_en_base == NULL) {
            return;
        }
        g_l1_fchm.l1_status = 1;
    }
}

void l1_fchm_dynamics_enable(uint16_t fchm_id)
{
    uint32_t val = 0;
    uint16_t ret_fchm_id;
    uint32_t val_t;

    l1_fchm_ioremap_resource();
    ret_fchm_id = fchm_id - (uint16_t)VAL_1;
    val = __raw_readl(g_l1_fchm.l1_fchm_en_base);
    val_t = (uint32_t)((uint32_t)L1_FCHM_EN_FIELD << (uint32_t)ret_fchm_id);
    val |= val_t;
    __raw_writel(val, g_l1_fchm.l1_fchm_en_base);
    osal_pr_info("l1_fchm dynamics config successfully, magic1_id = %d\n", fchm_id);
}

/**
 * @NO{S20E01C02I}
 * @ASIL{QM}
 * @brief Disable fchm_id collect
 * @param[in] fchm_id: l2_fchm number
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
void l1_fchm_dynamics_disable(uint16_t fchm_id)
{
    uint16_t ret_fchm_id;
    uint32_t val = 0;
    uint32_t val_ret;

#if defined __QNX__
    /* for restart */
    l1_fchm_ioremap_resource();
#endif
    ret_fchm_id = fchm_id - VAL_1;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    val = __raw_readl((uint32_t *)g_l1_fchm.l1_fchm_en_base);
    val_ret = (uint32_t)((uint32_t)L1_FCHM_EN_FIELD << (uint32_t)ret_fchm_id);
    val &= ~val_ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    __raw_writel(val, (uint32_t *)g_l1_fchm.l1_fchm_en_base);
    osal_pr_info("[%s, %d]magic1_id:%d disable succ!\n", __func__, __LINE__, fchm_id);
}

/**
 * @NO{S20E01C02I}
 * @ASIL{QM}
 * @brief Enable l1_fchm ctrl enbale
 * @param[in] None
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void l1_fchm_ctrl_enable(void)
{
    __raw_writel(0x1, g_l1_fchm.l1_fchm_ctrl_en);
    osal_pr_debug("[%s, %d]l1_fchm ctrl_enable successfully\n", __func__, __LINE__);
}

/**
 * @NO{S20E01C02I}
 * @ASIL{QM}
 * @brief Enable l1_fchm ctrl disable
 * @param[in] None
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static void l1_fchm_ctrl_disable(void)
{
    __raw_writel(0x0, g_l1_fchm.l1_fchm_ctrl_en);
    osal_pr_info("[%s, %d]l1_fchm ctrl_disable successfully\n", __func__, __LINE__);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static irqreturn_t l1_fchm_ncf_irq_handler(int irq, void* devid)
{
    static uint32_t fchm_fault_sequence = 0;
    uint16_t fchm_err_code;
    uint32_t errcode_cnt;
    uint16_t fchm_id;
    uint16_t module_id;
    int32_t ret = 0;
    ktime_t ns;
    int64_t ms;

    ns = ktime_get_boottime();
    ms = ktime_to_ms(ns);
    fchm_id = l1_fchm_get_errcode();
    if (fchm_id != 0U) {
        /* Obtain l2_fchm error code */
        fchm_err_code = l2_fchm_get_ncf_errcode(fchm_id);
        if (fchm_err_code != 0U && fchm_err_code != 1U) {
            fchm_fault_sequence++;
            module_id = diag_get_moduleid_by_errcode(fchm_id, fchm_err_code);
            if (diag_stl->stl_status[module_id].module_run_phase != (uint8_t)SELFCHECK_PHASE) {
            diag_warn(print_switch, "[A][time_1 :%lld s, %lld ms] FCHM Int occur (%d, %d, %d)\n",
                ms / 1000, ms % 1000, fchm_id, fchm_err_code, fchm_fault_sequence);
            }
            /* Record the number of error occurrences */
            errcode_cnt = diag_ncf_errcode_count_record(fchm_id, fchm_err_code);
            /* Close fchm_err_code en */
            (void)fchm_code_detect_switch(fchm_id, fchm_err_code, (int8_t)FCHM_INT_OFF);
            /* Check if fusa interruption storm has occurred */
            check_fusa_interrupt_storm(fchm_id, fchm_err_code, ms);
            /* Begin to call the fusa handler */
            ret = diag_begin_fchm_callback(fchm_id, fchm_err_code, fchm_fault_sequence);
            if ((CLEAR_INCOMPLETE != ret) && (0 != ret))
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                osal_pr_debug("[%s, %d]Callback problem, magic1_id = %d, magic2_id = %d\n", __func__, __LINE__, fchm_id, fchm_err_code);
        } else if (fchm_err_code == 1U) {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            osal_pr_debug("[%s, %d] Mcu errcode dosn't need to handle, magic1_id:%d\n", __func__, __LINE__, fchm_id);
        } else {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            osal_pr_debug("[%s, %d]Unexpected problem happened l2_fchm, magic2_id = %d, magic1_id = %d\n", __func__, __LINE__, fchm_err_code, fchm_id);
        }
    } else {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        osal_pr_warn("[%s, %d]Unexpected problem happened about l1_fchm, magic1_id = %d\n", __func__, __LINE__, fchm_id);
        return IRQ_HANDLED;
    }
    /* Clear ncf l2fchm error code */
    l2_fchm_clear_errcode(fchm_id);
    /* Clear l1fchm error code */
    l1_fchm_clear_errcode();
    /* Enable l1fchm en */
    l1_fchm_enable(fchm_id);
    /* Enable l2_fchm collect */
    l2_fchm_ctrl_enable(fchm_id);
    /* Enable l1_fchm collect */
    l1_fchm_ctrl_enable();
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    return IRQ_HANDLED;
}

static fchm_ret_t l1_fchm_init_hw(struct platform_device *pdev)
{
    uint32_t ncf_irq;
    int32_t ret;

    l1_fchm_ioremap_resource();
#if defined __QNX__
    l1_fchm_ctrl_disable();
#endif
    ncf_irq = (uint32_t)platform_get_irq(pdev, 0);
    ret = devm_request_irq(&pdev->dev, ncf_irq, l1_fchm_ncf_irq_handler, IRQF_NO_THREAD, "l1_fchm", &pdev->dev);
    if (ret != 0) {
        return FCHM_FAIL;
    }

#ifdef __QNX__
    qnx_drv_set_irq_priority(ncf_irq, (OSAL_THREAD_PRI_IRQ + 5));
#endif

    osal_pr_info("[%s, %d]l1_fchm_init_hw OK! \n", __func__, __LINE__);
    return FCHM_OK;
}

static int32_t l1_fchm_res_init(struct platform_device *pdev)
{
    fchm_ret_t ret;
    uint16_t fchm_id;

    /* Init fchm reg resource */
    ret = l1_fchm_init_hw(pdev);
    if(ret != FCHM_OK) {
        return (int32_t)ret;
    }
    /* Set (enable) for fchm_id */
    for (fchm_id = 1; fchm_id < (uint16_t)L2_FCHM_ACORE_MAX; fchm_id++) {
        (void)l1_fchm_enable(fchm_id);
    }
    /* enable l1_fchm collect */
    l1_fchm_ctrl_enable();
    return 0;
}

int32_t l1_fchm_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = l1_fchm_res_init(pdev);
    if (ret) {
        osal_pr_info("[%s, %d]l1_fchm_res_init failed, ret:%d\n", __func__, __LINE__, ret);
        return ret;
    }
    osal_pr_info("[%s, %d]l1 fchm probe successfully\n", __func__, __LINE__);
    return 0;
}
MODULE_DESCRIPTION("L1_FCHM driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
