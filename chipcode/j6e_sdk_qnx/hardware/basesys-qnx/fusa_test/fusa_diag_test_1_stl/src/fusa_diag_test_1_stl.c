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
#include "fusa_diag_test_1_stl.h"
#include "hobot_diag.h"
#include "osal.h"
#include <of_fdt.h>
#include <osal_log_ctx.h>
#include <fusa_lib_driver.h>

#define pr_err osal_pr_err
#define pr_debug osal_pr_debug
#define pr_info osal_pr_info
#define pr_warn osal_pr_warn
static osal_atomic_t clear_signal;
static osal_waitqueue_t clear_queue;
static osal_atomic_t handle_signal;
static osal_waitqueue_t handle_queue;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t clear_cnt = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t handle_cnt = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static osal_fifo_t test_fchm_kfifo;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02s
static void *test_kfifo_buffer = NULL;

/***********************************************************************/
/****************************** test case ******************************/
/***********************************************************************/

static int32_t diag_stl_fusa_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
    struct fchm_info finfo;
    int32_t written;

    finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
    pr_info("diag_test_1 begin handle error! magic1_id:%d, magic2_id:%d\n", finfo.fchm_id, finfo.fchm_err_code);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    diag_send_event_hardware(cb_info->module_id, EventId_Ecc1BitErr, NCF_LEVEL, EventStaFail, &finfo);
    if (finfo.fchm_id == (uint16_t)FchmId_Bpu_Hpy || finfo.fchm_id == (uint16_t)FchmId_Bpu_Vm1 || finfo.fchm_id == (uint16_t)FchmId_Bpu_Vm0) {
        return 0;
    }
    written = osal_fifo_in(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
    if (written < sizeof(struct fchm_info)) {
        pr_err("[%s, %d] osal_fifo_in failed, written:%d, size:%ld\n", __func__, __LINE__, written,
            sizeof(struct fchm_info));
    }
    osal_atomic_set(&handle_signal, 1);
    osal_wake_up(&handle_queue);
    return 0;
}

static int32_t diag_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint16_t err_source_id;

    fchm_id = cb_info->fchm_err.fchm_id;
    fchm_err_code = cb_info->fchm_err.fchm_err_code ;
    err_source_id = cb_info->err_source_id;
    pr_info("begin inject magic1_id:%d, magic2_id:%d, source_id:%d\n", fchm_id,
        fchm_err_code, err_source_id);
    switch (fchm_err_code) {
    case 1:
        l2_fchm_cf_debug_port(fchm_id);
        break;
    case 2:
        l2_fchm_ncf_debug_port(fchm_id);
        break;
    default:
        return -1;
    }
    return 0;
}

static int32_t diag_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
    uint16_t fchm_id;

    pr_info("diag_test_1 begin diag_stl_selfcheck_cb\n");
    for (fchm_id = 1; fchm_id < L2_FCHM_ACORE_MAX; fchm_id++) {
        if (fchm_id == (uint16_t)FchmId_Bpu_Hpy || fchm_id == (uint16_t)FchmId_Bpu_Vm1 ||
            fchm_id == (uint16_t)FchmId_Bpu_Vm0) {
            continue;
        }
        //l2_fchm_cf_debug_port(fchm_id);
        l2_fchm_ncf_debug_port(fchm_id);
    }
    return 0;
}

static int32_t diag_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
    struct fchm_info finfo;
    int32_t written;

    finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
    pr_info("diag_stl_clear_cb :magic1_id:%d, magic2_id:%d \n",
        cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
    written = osal_fifo_in(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
    if (written < sizeof(struct fchm_info)) {
        pr_err("[%s, %d] osal_fifo_in failed, written:%d, size:%ld\n", __func__, __LINE__,
            written, sizeof(struct fchm_info));
    }
    osal_atomic_set(&clear_signal, 1);
    osal_wake_up(&clear_queue);
    return 0;
}

static int32_t diag_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
    pr_info("[%s, %d]diag_stl_periodic_check_cb start\n",__func__, __LINE__);
    static int32_t status = 0;

    if (status == 0) {
        status = 1;
        return 0;
    }
    return 0;
}

static int32_t diag_register_test(void)
{
    struct diag_fusa_register *register_info = NULL;
    int32_t ret;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
    diag_set_stl_location(ModuleId_AcoreDiag0, KERNEL_SPACE_STL);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    register_info = (struct diag_fusa_register *)osal_kmalloc((size_t)sizeof(struct diag_fusa_register),
        OSAL_KMALLOC_KERNEL);
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
    register_info->module_id = ModuleId_AcoreDiag0;
    register_info->fusa_handler_cb = diag_stl_fusa_handler_cb;
    register_info->inject_cb = diag_stl_inject_cb;
    register_info->selfcheck_cb = diag_stl_selfcheck_cb;
    register_info->clear_cb = diag_stl_clear_cb;
    register_info->periodic_check_cb = diag_stl_periodic_check_cb;
    ret = diag_fusa_func_register(register_info);
    if (ret) {
        pr_err("diag_fusa_func_register fail, ret:%d.\n", ret);
        osal_kfree(register_info);
        register_info = NULL;
        return ret;
    }
    pr_info("diag_register_test succ.\n");
    osal_kfree(register_info);
    register_info = NULL;
    return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void* clear_work_handler(void *)
{
    struct fchm_info finfo;
    int32_t value;
    ktime_t ns;
    int64_t ms;

    while(1) {
        osal_wait_event_interruptible(clear_queue, osal_atomic_read(&clear_signal) == 1);

        pr_info("========[%s, %d] diag_test_1 clear_work_handler========\n", __func__, __LINE__);

        while (!osal_fifo_is_empty(&test_fchm_kfifo)) {
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
            osal_fifo_out(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
            pr_info("[%s, %d]osal_fifo_out, magic1_id:%d, magic2_id:%d\n", __func__, __LINE__,
                finfo.fchm_id, finfo.fchm_err_code);
            if (finfo.fchm_err_code == 2U) {
                value = l2_fchm_clear_ncf_debug_port(finfo.fchm_id);
                if (value != 0) {
                    pr_info("[%s, %d]clear error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                        __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
                    continue;
                }
                ns = ktime_get_boottime();
                ms = ktime_to_ms(ns);
                pr_info("[%s, %d]clear error success! [time :%ld s, %ld ms], magic1_id:%d, magic2_id:%d\n",
                    __func__, __LINE__, ms / 1000, ms % 1000, finfo.fchm_id, finfo.fchm_err_code);
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
                fchm_code_detect_switch(finfo.fchm_id, finfo.fchm_err_code, FCHM_INT_ON);
                if (finfo.fchm_id == 21U || finfo.fchm_err_code == 1U)
                    pr_info("DIAG_TEST(77) succ\n");
                clear_cnt++;
                continue;
            } else {
                value = l2_fchm_clear_cf_debug_port(finfo.fchm_id);
                if (value != 0) {
                    pr_info("[%s, %d]clear error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                        __func__, __LINE__,finfo.fchm_id, finfo.fchm_err_code, value);
                    continue;
                }
                pr_info("[%s, %d]clear error success! magic1_id:%d, magic2_id:%d\n",
                    __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code);
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
                fchm_code_detect_switch(finfo.fchm_id, finfo.fchm_err_code, FCHM_INT_ON);
                clear_cnt++;
                continue;
            }
        }
        osal_atomic_set(&clear_signal, 0);
    }

    return NULL;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void* handle_work_handler(void *)
{
    int32_t value;
    struct fchm_info finfo;

    while(1) {
        osal_wait_event_interruptible(handle_queue, (osal_atomic_read(&handle_signal) == 1));

        pr_info("========[%s, %d] diag_test_1 handle_work_handler========\n", __func__, __LINE__);
        while (!osal_fifo_is_empty(&test_fchm_kfifo)) {
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
            osal_fifo_out(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
            pr_info("[%s, %d]osal_fifo_out, magic1_id:%d, magic2_id:%d\n", __func__, __LINE__,
                finfo.fchm_id, finfo.fchm_err_code);
            if (finfo.fchm_err_code == 2U) {
                value = l2_fchm_clear_ncf_debug_port(finfo.fchm_id);
                if (value != 0) {
                    pr_info("[%s, %d]handle error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                        __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
                    continue;
                }
                pr_info("[%s, %d]handle error success! magic1_id:%d, magic2_id:%d\n",
                    __func__, __LINE__,  finfo.fchm_id, finfo.fchm_err_code);
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
                diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_Ecc1BitErr, NCF_LEVEL, EventStaSuccess, &finfo);
                pr_info("DIAG_TEST(78) succ\n");
                handle_cnt++;
                continue;
            } else {
                value = l2_fchm_clear_cf_debug_port(finfo.fchm_id);
                if (value != 0) {
                    pr_info("[%s, %d]handle error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                        __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
                    continue;
                }
                pr_info("[%s, %d]handle error success! magic1_id:%d, magic2_id:%d\n",
                    __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code);
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
                diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &finfo);
                handle_cnt++;
                continue;
            }
        }
        osal_atomic_set(&handle_signal, 0);
        osal_wake_up(&handle_queue);
    }
    return NULL;
}


static int32_t diag_test_res_init(void)
{
    pthread_t pth_clear_workqueue;
    pthread_t pth_handle_workqueue;

    osal_waitqueue_init(&handle_queue);
    osal_waitqueue_init(&clear_queue);
    osal_atomic_set(&handle_signal, 0);
    osal_atomic_set(&clear_signal, 0);

    if (pthread_create(&pth_clear_workqueue, NULL, clear_work_handler, NULL) != 0) {
		printf("Create vpf thread error\n");
		return -1;
	}

    if (pthread_create(&pth_handle_workqueue, NULL, handle_work_handler, NULL) != 0) {
		printf("Create vpf thread error\n");
		return -1;
	}

#define TETS_FCHM_INFO_NUM 100U
    test_kfifo_buffer = osal_kmalloc(TETS_FCHM_INFO_NUM * sizeof(struct fchm_info),
        OSAL_KMALLOC_KERNEL);
    if (test_kfifo_buffer == NULL) {
        pr_err("test_kfifo_buffer allocate fail\n");
        return -1;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS],	## violation reason 10_3_violation
    osal_fifo_init(&test_fchm_kfifo, test_kfifo_buffer, TETS_FCHM_INFO_NUM * sizeof(struct fchm_info));
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t  diag_test_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = diag_test_res_init();
    if (0 != ret) {
        pr_err("diag_dev_res_init failed,ret:%d\n", ret);
        return ret;
    }
    pr_info("diag_test_init probe succ\n");

    ret = diag_register_test();
    if (ret != 0) {
        pr_info("DIAG_TEST(diag_register_test) failed!\n");
        return ret;
    }
    printf("DIAG_TEST(diag_register_test) succ!\n");

    return 0;
}

module_init(diag_test_init);
module_exit(diag_test_exit);
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
