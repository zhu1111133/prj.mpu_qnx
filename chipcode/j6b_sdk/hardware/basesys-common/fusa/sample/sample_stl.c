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
#include <linux/platform_device.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/of_device.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/init.h>
#include "sample_stl.h"

void __iomem *g_base = NULL;
static struct error_val_event g_errcode_regval_21[SAMPLE_STL_MAX_ERRCODE]; // fchm_id = 21

void sample_stl_errcode_table_init(void)
{
/*  fchm_id=21,fchm_err_code=1 => bit_val = 4 and EventId_Ecc1BitErr *
 *  fchm_id=21,fchm_err_code=2 => bit_val = 8 and EventId_Ecc2BitErr */
    g_errcode_regval_21[1].bit = 2;
    g_errcode_regval_21[1].bit_val = 4;
    g_errcode_regval_21[1].event_id = EventId_Ecc1BitErr;
    g_errcode_regval_21[2].bit = 3;
    g_errcode_regval_21[2].bit_val = 8;
    g_errcode_regval_21[2].event_id = EventId_Ecc2BitErr;
    return;
}

static int32_t sample_stl_fusa_handler_cb(void *data, struct diag_cb_info* cb_info)
{
    struct fchm_info fchm_err;
    int32_t bit_val;
    int32_t val;
    int32_t ret;

    fchm_err.fchm_id = cb_info->fchm_err.fchm_id;
    fchm_err.fchm_err_code = cb_info->fchm_err.fchm_err_code ;
    fchm_err.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;

    /* Unlock password */
    stl_reg_write32(UNLOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);
    /* Read fusa_status_reg */
    val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
    /* Check bit val */
    bit_val = val & (0x1 << g_errcode_regval_21[fchm_err.fchm_err_code].bit);
    if (bit_val == g_errcode_regval_21[fchm_err.fchm_err_code].bit_val) {
        osal_pr_err(" Sample_stl find a fusa error! fchm_id:%d, fchm_err_code:%d, source_id:%d\n",
            fchm_err.fchm_id, fchm_err.fchm_err_code, fchm_err.fchm_fault_sequence);
        ret = diag_send_event_hardware(ModuleId_AcoreDiag0, g_errcode_regval_21[fchm_err.fchm_err_code].event_id, NCF_LEVEL, EventStaFail, &fchm_err);
    } else if (0 == bit_val) {
        osal_pr_err(" Sample_stl find an interrupt false alarm! fchm_id:%d, fchm_err_code:%d, source_id:%d\n",
            fchm_err.fchm_id, fchm_err.fchm_err_code, fchm_err.fchm_fault_sequence);
        ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_IrqErr, NCF_LEVEL, EventStaFail, &fchm_err);
    } else {
        osal_pr_err(" Sample_stl find an unexpected error! fchm_id:%d, fchm_err_code:%d, source_id:%d, (val:%d) vs (errcode_regval:%d)\n",
            fchm_err.fchm_id, fchm_err.fchm_err_code, fchm_err.fchm_fault_sequence, val, g_errcode_regval_21[fchm_err.fchm_err_code].bit_val);
        ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_CheckErr, NCF_LEVEL, EventStaFail, &fchm_err);
    }
    if (ret) {
        osal_pr_err("[%s, %d]Sample stl send event fail! module_id = %d\n", __func__, __LINE__, ModuleId_AcoreDiag0);
    }
    /* Clear the bit of error source, subject to actual situation */
    CLEAR_BIT(val, g_errcode_regval_21[fchm_err.fchm_err_code].bit);
    (void)stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);
    /* Clear error source, there may be other actions */
    /* Other Operations....for clearing error code */

    /* Read the status register to confirm that the error status is clear,and report the event as successful*/
    val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
    /* lock password */
    stl_reg_write32(LOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);
    /* Check bit val */
    val &= 0x1 << g_errcode_regval_21[fchm_err.fchm_err_code].bit;
    if (val != 0) {
        return CLEAR_FUSA_FAIL;
    }
    /* Report has cleared error source information successfully */
    ret = diag_send_event_hardware(ModuleId_AcoreDiag0, g_errcode_regval_21[fchm_err.fchm_err_code].event_id, NCF_LEVEL, EventStaSuccess, &fchm_err);
    return ret;
}

static int32_t sample_stl_inject_cb(void *data, struct diag_cb_info* cb_info)
{
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint8_t err_source_id;
    int32_t ret;
    int32_t val;

    fchm_id = cb_info->fchm_err.fchm_id;
    fchm_err_code = cb_info->fchm_err.fchm_err_code ;
    err_source_id = cb_info->err_source_id;
    /* Unlock password */
    stl_reg_write32(UNLOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);

    switch (fchm_err_code) {
    case ERRCODE_1:
        /* Inject ERRCODE_1 */
        osal_pr_info("Moduleid: %d, begin to inject: fchm_id:%d, fchm_err_code:%d\n", ModuleId_AcoreDiag0, 21, ERRCODE_1);
        val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
        val |= 0x1 << g_errcode_regval_21[ERRCODE_1].bit;
        stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);
        break;

    case ERRCODE_2:
        /* Inject ERRCODE_2 */
        osal_pr_info("Moduleid: %d, begin to inject: fchm_id:%d, fchm_err_code:%d\n", ModuleId_AcoreDiag0, 21, ERRCODE_2);
        val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
        val |= 0x1 << g_errcode_regval_21[ERRCODE_2].bit;
        stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);
        break;
    }
    /* lock password */
    stl_reg_write32(LOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);
    return 0;
}

/* Notice! The same error only needs to be injected once! */
static int32_t sample_stl_selfcheck_cb(void *data, struct diag_cb_info* cb_info)
{
    int32_t val;

    /* Unlock password */
    stl_reg_write32(UNLOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);
#if 0
    /* Inject ERRCODE_1 */
    osal_pr_info("Moduleid: %d, begin to selfcheck: fchm_id:%d, fchm_err_code:%d\n", ModuleId_AcoreDiag0, 21, ERRCODE_1);
    val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
    val |= 0x1 << g_errcode_regval_21[ERRCODE_1].bit;
    stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);

    msleep(INJECT_ERR_INTERVAL);
#endif

    /* Inject ERRCODE_2 */
    osal_pr_info("Moduleid: %d, begin to selfcheck: fchm_id:%d, fchm_err_code:%d\n", ModuleId_AcoreDiag0, 21, ERRCODE_2);
    val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
    val |= 0x1 << g_errcode_regval_21[ERRCODE_2].bit;
    stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);

    /* lock password */
    stl_reg_write32(LOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);
    return 0;
}

static int32_t sample_stl_clear_cb(void *data, struct diag_cb_info* cb_info)
{
    int32_t val;
    int32_t ret = 0;

    /* Unlock password */
    stl_reg_write32(UNLOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);

    switch(cb_info->fchm_err.fchm_err_code) {
        case ERRCODE_1:
            osal_pr_info("module_id:%d, fchm_id:%d, fchm_err_code:%d clear fault bit.\n",
                cb_info->module_id, cb_info->fchm_err.fchm_id, ERRCODE_1);
            /* Clear error source, subject to actual situation */
            val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
            CLEAR_BIT(val, g_errcode_regval_21[ERRCODE_1].bit);
            (void)stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);
            /*Read the status register to confirm that the error status is clear successfully */
            val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
            val &= 0x1 << g_errcode_regval_21[ERRCODE_1].bit;
            if (val != 0) {
                ret =  CLEAR_FUSA_FAIL;
            }
            break;

        case ERRCODE_2:
            osal_pr_info("module_id:%d, fchm_id:%d, fchm_err_code:%d clear error.\n",
                cb_info->module_id, cb_info->fchm_err.fchm_id, ERRCODE_2);
            /* Clear error source, subject to actual situation */
            val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
            CLEAR_BIT(val, g_errcode_regval_21[ERRCODE_2].bit);
            (void)stl_reg_write32(val, g_base, FUSA_STATUS_REG_OFFSET);
            /*Read the status register to confirm that the error status is clear successfully */
            val = stl_reg_read32(g_base, FUSA_STATUS_REG_OFFSET);
            val &= 0x1 << g_errcode_regval_21[ERRCODE_2].bit;
            if (val != 0) {
                ret = CLEAR_FUSA_FAIL;
            }
            break;
    }
    /* lock password */
    stl_reg_write32(LOCK_PASSWORD, g_base, FUSA_PASSWD_REG_OFFSET);
    return ret;
}

static int32_t sample_stl_periodic_check_cb(void *data, struct diag_cb_info* cb_info)
{
    static int32_t cnt;

    osal_pr_err("diag_stl_periodic_check_cb , now cnt:%d.\n", cnt++);
    return 0;
}

static int32_t sample_stl_probe(struct platform_device *pdev)
{
    struct diag_fusa_register *register_info = NULL;
    struct resource *mem = NULL;
    int32_t ret;
    void *data; //Private data pointer

    osal_pr_info("sample stl probe begin!\n");
    /*
     * Initialize register resources
     */
    mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!mem) {
        osal_pr_err("platform_get_resource failed\n");
        return -1;
    }
    g_base = devm_ioremap_resource(&pdev->dev, mem);
    if (IS_ERR(g_base)) {
        osal_pr_err("devm_ioremap_resource failed");
        return -2;
    }
    /*
     * Initialize table is (fchm_id, fchm_err_code) vs (reg_val)
     */
    (void)sample_stl_errcode_table_init();
    /*
     * Registering callback functions with diagnostic drivers
     */
    register_info = (struct diag_fusa_register *)osal_kmalloc(&pdev->dev, (size_t)sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
    register_info->module_id = ModuleId_AcoreDiag0;
    register_info->fusa_handler_cb = sample_stl_fusa_handler_cb;
    register_info->inject_cb = sample_stl_inject_cb;
    register_info->selfcheck_cb = sample_stl_selfcheck_cb;
    register_info->clear_cb = sample_stl_clear_cb;
    register_info->periodic_check_cb = sample_stl_periodic_check_cb;
    register_info->data = (void*)data; // Private information depends on owner
    /*
     * register func means immediate selfcheck to call <sample_stl_selfcheck_cb>
     */
    ret = diag_fusa_func_register(register_info);
    if (ret) {
        osal_pr_err("diag_fusa_func_register fail, ret:%d.\n");
           goto free_resource;
    }
    dev_set_drvdata(&pdev->dev, register_info);
    osal_pr_info("sample stl probe ok!");
    return 0;

free_resource:
    devm_iounmap(&pdev->dev, g_base);
    devm_kfree(&pdev->dev, register_info);
    register_info = NULL;
    return ret;
}

static int32_t sample_stl_remove(struct platform_device *pdev)
{
    struct diag_fusa_register *register_info = dev_get_drvdata(&pdev->dev);
    int32_t ret;

    osal_pr_info("stl_remove begin\n");
    (void)diag_fusa_func_unregister(ModuleId_AcoreDiag0);
    devm_kfree(&pdev->dev, register_info);
    register_info = NULL;
    devm_iounmap(&pdev->dev, g_base);
    osal_pr_info("stl_remove ok!\n");
    return 0;
}

static int32_t sample_stl_resume(struct device *l1_dev)
{
    struct diag_fusa_register *register_info = NULL;
    int32_t ret;
    /*
     * Initialize table is (fchm_id, fchm_err_code) vs (reg_val)
     */
    (void)sample_stl_errcode_table_init();
    /*
     * Registering callback functions with diagnostic drivers
     */
    register_info = (struct diag_fusa_register *)osal_kmalloc(&pdev->dev, (size_t)sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
    register_info->module_id = ModuleId_AcoreDiag0;
    register_info->fusa_handler_cb = sample_stl_fusa_handler_cb;
    register_info->inject_cb = sample_stl_inject_cb;
    register_info->selfcheck_cb = sample_stl_selfcheck_cb;
    register_info->clear_cb = sample_stl_clear_cb;
    register_info->periodic_check_cb = sample_stl_periodic_check_cb;
    /*
     * register func means immediate selfcheck to call <sample_stl_selfcheck_cb>
     */
    ret = diag_fusa_func_register(register_info);
    if (ret) {
        osal_pr_err("diag_fusa_func_register fail, ret:%d.\n", ret);
        return ret;
    }
    osal_pr_info("l1_fchm_resume successfully\n");
    return 0;
}

static int32_t sample_stl_suspend(struct device *dev)
{
    int32_t ret;

    ret = diag_fusa_func_unregister(ModuleId_AcoreDiag0);
    if (ret) {
        osal_pr_err("diag_fusa_func_unregister fail, ret:%d.\n", ret);
        return ret;
    }
    osal_pr_info("l1_fchm_suspend successfully\n");
    return 0;
}

static const struct of_device_id of_stl_match[] = {
    { .compatible = "hobot,sample_stl" },
    { /* sentinel */ }
};
static const struct dev_pm_ops sample_stl_pm_ops = {
    .suspend           = sample_stl_suspend,
    .resume            = sample_stl_resume,
};

static struct platform_driver sample_stl_driver = {
    .driver = {
        .name        = "sample_stl",
        .of_match_table    = of_stl_match,
        .pm = &sample_stl_pm_ops,
    },
    .probe            = sample_stl_probe,
    .remove            = sample_stl_remove,
};

static int32_t __init sample_stl_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&sample_stl_driver);
    if (ret !=0) {
        osal_pr_err("stl_driver platform_driver_register failed: %d\n", ret);
    }

    return ret;
}

static void __exit sample_stl_exit(void)
{
    platform_driver_unregister(&sample_stl_driver);
}

module_init(sample_stl_init);
module_exit(sample_stl_exit);
MODULE_AUTHOR("zhe01.zhang@horizon.ai");
MODULE_LICENSE("GPL");
