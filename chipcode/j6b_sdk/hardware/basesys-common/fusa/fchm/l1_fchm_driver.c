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
#include <linux/notifier.h>
#else
/* QNX */
#include <osal.h>
#endif

#include "l1_fchm_driver.h"
#include "l2_fchm_driver.h"
#include "../diag/diag_dev.h"
#include "../diag/diag.h"
#include "../diag/diag_error_table.h"
#include "../diag/fchm_err_define/common.h"

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct l2_fchm_hw_config *l2fchm_hw_config;
extern uint16_t l2_fchm_get_ncf_errcode(uint16_t fchm_id);
// l1_fusa ctrl reg
static struct l1_fchm_ctrl g_l1_fchm;
extern struct diag_record_stl *diag_stl;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint32_t g_os_vm_id;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static uint32_t g_selfcheck_intr_print = 0U;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint32_t g_l1_fchm_base = 0;
#ifdef __linux__
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct atomic_notifier_head panic_notifier_list;
static struct fusa_code_storage g_storage_fusa[FUSA_CODE_STORAGE_SIZE] = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static int8_t g_fusa_write_index = 0;

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
void storage_fusa_error(uint16_t fchm_id, uint16_t fchm_err_code, int64_t ms)
{
    g_storage_fusa[g_fusa_write_index] = (struct fusa_code_storage){
        .fchm_id = fchm_id,
        .fchm_err_code = fchm_err_code,
        .msec = ms % 1000,
        .sec = ms / 1000
    };
    // The maximum number of stored error codes is 20
    g_fusa_write_index = (g_fusa_write_index + 1) % FUSA_CODE_STORAGE_SIZE;
}

static int32_t fusa_panic_handler(struct notifier_block *nb,
                       unsigned long code, void *unused)
{
    int32_t i;
    osal_pr_emerg("Acore last 20 fusa message:\n");
    for (i = 0; i < FUSA_CODE_STORAGE_SIZE; i++) {
        osal_pr_emerg("#%d [%u s, %u ms] FCHM irq (%d, %d)\n", i,
                    g_storage_fusa[i].sec,
                    g_storage_fusa[i].msec,
                    g_storage_fusa[i].fchm_id,
                    g_storage_fusa[i].fchm_err_code);
    }
    return NOTIFY_DONE;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static struct notifier_block fusa_panic_blk = {
    .notifier_call = fusa_panic_handler,
    .priority = 0,
};
#endif
static void l1_fchm_clear_errcode(void)
{
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(L1_FCHM_CLEAR_ERRCODE, g_l1_fchm.l1_fchm_id_base);
}

static uint16_t l1_fchm_get_errcode(void)
{
    uint16_t fchm_id;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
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
    uint32_t *enable_base;
    uint16_t ret_fchm_id;
    uint32_t val = 0;
    uint32_t val_t;
    uint16_t index;

    if (fchm_id >= (uint16_t)g_acore_fchmid_max) {
        osal_pr_err("[%s, %d]magic1_id:%d is wrong!\n", __func__, __LINE__, fchm_id);
        return;
    }
    if (l2fchm_hw_config[fchm_id].status == (uint8_t)disable) {
        return;
    }
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    enable_base = (uint32_t *)g_l1_fchm.l1_fchm_en_base;
    index = (fchm_id - 1u)/32u;
    ret_fchm_id = (fchm_id - 1u)%32u;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(&enable_base[index]);
    val_t = (uint32_t)((uint32_t)L1_FCHM_EN_FIELD << (uint32_t)ret_fchm_id);
    val |= val_t;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, &enable_base[index]);
    diag_debug_info("[%s, %d]magic1_id:%d enable successfully\n", __func__, __LINE__, fchm_id);
}

static void l1_fchm_ioremap_resource(void)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (g_l1_fchm_base == 0u)
        return;
    if (g_l1_fchm.l1_status != 1) {
        //coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
        g_l1_fchm.l1_fchm_id_base = osal_iomap(g_l1_fchm_base + FCHM_ID_OFFSET, VAL_4);
        if (g_l1_fchm.l1_fchm_id_base == NULL) {
            return;
        }
        //coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
        g_l1_fchm.l1_fchm_ctrl_en = osal_iomap(g_l1_fchm_base + FCHM_CTRL_EN_OFFSET, VAL_4);
        if (g_l1_fchm.l1_fchm_ctrl_en == NULL) {
            return;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.6_01
        g_l1_fchm.l1_fchm_en_base = osal_iomap(g_l1_fchm_base + l1_FCHM_EN_OFFSET, VAL_4);
        if (g_l1_fchm.l1_fchm_en_base == NULL) {
            return;
        }
        g_l1_fchm.l1_status = 1;
    }
}

void l1_fchm_dynamics_enable(uint16_t fchm_id)
{
    uint32_t *enable_base;
    uint16_t ret_fchm_id;
    uint32_t val = 0;
    uint32_t val_t;
    uint16_t index;

    l1_fchm_ioremap_resource();
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    enable_base = (uint32_t *)g_l1_fchm.l1_fchm_en_base;
    if (NULL == enable_base)
        return;
    index = (fchm_id - 1u)/32u;
    ret_fchm_id = (fchm_id - 1u)%32u;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(&enable_base[index]);
    val_t = (uint32_t)((uint32_t)L1_FCHM_EN_FIELD << (uint32_t)ret_fchm_id);
    val |= val_t;
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val,&enable_base[index]);
//    osal_pr_info("l1_fchm dynamics config successfully, magic1_id = %d\n", fchm_id);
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
    uint32_t *enable_base;
    uint16_t ret_fchm_id;
    uint32_t val = 0;
    uint32_t val_ret;
    uint16_t index;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    enable_base = (uint32_t *)g_l1_fchm.l1_fchm_en_base;
    if (NULL == enable_base)
        return;
    index = (fchm_id - 1u)/32u;
    ret_fchm_id = (fchm_id - 1u)%32u;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    val = __raw_readl(&enable_base[index]);
    val_ret = (uint32_t)((uint32_t)L1_FCHM_EN_FIELD << (uint32_t)ret_fchm_id);
    val &= ~val_ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(val, &enable_base[index]);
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
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(0x1, g_l1_fchm.l1_fchm_ctrl_en);
    diag_debug_info("[%s, %d]l1_fchm ctrl_enable successfully\n", __func__, __LINE__);
}

#ifdef __linux__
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
    //coverity[misra_c_2012_rule_11_8_violation:SUPPRESS], ## violation reason SYSSW_V_11.8_01
    __raw_writel(0x0, g_l1_fchm.l1_fchm_ctrl_en);
    osal_pr_info("[%s, %d]l1_fchm ctrl_disable successfully\n", __func__, __LINE__);
}
#endif

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void l1_fchm_irq_info(uint16_t fchm_id, uint16_t fchm_err_code, uint32_t fchm_fault_sequence, int64_t ms)
{
    uint16_t module_id;

    module_id = diag_get_moduleid_by_errcode(fchm_id, fchm_err_code);
    if ((diag_get_stl_phase(module_id) == (uint8_t)NO_SELFCHECK_PHASE) || (g_selfcheck_intr_print == 1U)) {
            diag_info(print_switch, "[A][time_1 :%lld s, %lld ms] FCHM Int occur (%d, %d, %d)\n",
                ms / 1000, ms % 1000, fchm_id, fchm_err_code, fchm_fault_sequence);
    }
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static irqreturn_t l1_fchm_ncf_irq_handler(int irq, void* devid)
{
    static uint32_t fchm_fault_sequence = 0;
    uint16_t fchm_err_code;
    uint16_t fchm_id;
    int32_t ret = 0;
    ktime_t ns;
    int64_t ms;
#ifdef __linux__
    uint64_t flags;
#endif

    ns = ktime_get_boottime();
    ms = ktime_to_ms(ns);
    fchm_id = l1_fchm_get_errcode();
#ifdef __linux__
    osal_raw_spin_lock_irqsave(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    if (fchm_id != 0U && l2fchm_hw_config[fchm_id].pm_status == 1U) {
        /* Obtain l2_fchm error code */
        fchm_err_code = l2_fchm_get_ncf_errcode(fchm_id);
        if (fchm_err_code != 0U) {
            /* Check if fusa interruption storm has occurred */
            check_fusa_interrupt_storm(fchm_id, fchm_err_code, ms);
            if (diag_get_partion_id_by_errcode(fchm_id, fchm_err_code) != g_os_vm_id) {
#ifdef __linux__
                osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
                diag_debug_info("[%s, %d] magic1_id:%d, magic2_id:%d dosn't belong to this domain\n", __func__, __LINE__, fchm_id, fchm_err_code);
                return IRQ_HANDLED;
            }
            fchm_fault_sequence++;
#ifdef __linux__
            /* Store error code information in memory */
            storage_fusa_error(fchm_id, fchm_err_code, ms);
#endif
            /* Print fusa info */
            l1_fchm_irq_info(fchm_id, fchm_err_code, fchm_fault_sequence, ms);
            /* Record the number of error occurrences */
            (void)diag_ncf_errcode_count_record(fchm_id, fchm_err_code);
            /* Close fchm_err_code en */
            (void)fchm_code_detect_switch(fchm_id, fchm_err_code, (int8_t)FCHM_INT_OFF);
            /* Begin to call the fusa handler */
            ret = diag_begin_fchm_callback(fchm_id, fchm_err_code, fchm_fault_sequence);
            if (ret)
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                diag_debug_info("[%s, %d]Callback problem, magic1_id = %d, magic2_id = %d\n",__func__, __LINE__, fchm_id, fchm_err_code);
        } else {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            diag_debug_info("[%s, %d]Unexpected problem happened l2_fchm, magic2_id = %d, magic1_id = %d\n", __func__, __LINE__, fchm_err_code, fchm_id);
        }
    } else {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        diag_debug_info("[%s, %d]Unexpected problem happened about l1_fchm, magic1_id = %d\n", __func__, __LINE__, fchm_id);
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
#ifdef __linux__
    osal_raw_spin_unlock_irqrestore(&l2fchm_hw_config[fchm_id].pm_sta_spinlock, &flags);
#endif
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    return IRQ_HANDLED;
}

static fchm_ret_t l1_fchm_init_hw(struct platform_device *pdev)
{
    uint32_t ncf_irq;
    int32_t ret;

    l1_fchm_ioremap_resource();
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
    struct device *dev = &pdev->dev;
    uint16_t fchm_id;
    fchm_ret_t ret;

    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ret = of_property_read_u32(dev->of_node, "vm_id", &g_os_vm_id);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ret = of_property_read_u32(dev->of_node, "selfcheck_intr_print", &g_selfcheck_intr_print);
    ret = of_property_read_u32(dev->of_node, "l1-fchm-base", &g_l1_fchm_base);
    /* Init fchm reg resource */
    ret = l1_fchm_init_hw(pdev);
    if(ret != FCHM_OK) {
        return (int32_t)ret;
    }
    for (fchm_id = (uint16_t)1; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
        l1_fchm_dynamics_disable(fchm_id);
    }
    /* enable l1_fchm collect */
    l1_fchm_ctrl_enable();
    return 0;
}

#ifdef __linux__
static void l1_fchm_deinit(void)
{
    /* disable l1_fchm collect */
    l1_fchm_ctrl_disable();
}

static int32_t l1_fchm_resume(struct device *l1_dev)
{
    /* enable l1_fchm collect */
    l1_fchm_ctrl_enable();
    pr_info("l1_fchm_resume successfully\n");
    return 0;
}

static int32_t l1_fchm_suspend(struct device *dev)
{
    l1_fchm_deinit();
    osal_pr_info("l1_fchm_suspend successfully\n");
    return 0;
}

#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t l1_fchm_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = l1_fchm_res_init(pdev);
    if (ret) {
        osal_pr_info("[%s, %d]l1_fchm_res_init failed, ret:%d\n", __func__, __LINE__, ret);
        return ret;
    }
#ifdef __linux__
    atomic_notifier_chain_register(&panic_notifier_list, &fusa_panic_blk);
#endif
    osal_pr_info("[%s, %d]l1 fchm probe successfully\n", __func__, __LINE__);
    return 0;
}

#ifdef __linux__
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

static int __init l1_fchm_init(void)
{
    int32_t ret;

    ret = platform_driver_register(&l1_fchm_driver);
    if (ret != 0)
        pr_err("[%s, %d]l1 fchm platform_driver_register failed: %d\n", __func__, __LINE__, ret);
    return ret;
}

static void __exit l1_fchm_exit(void)
{
    platform_driver_unregister(&l1_fchm_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
subsys_initcall(l1_fchm_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(l1_fchm_exit);
MODULE_DESCRIPTION("L1_FCHM driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");
#endif /* end of Linux */
