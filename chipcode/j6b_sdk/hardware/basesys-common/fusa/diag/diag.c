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

#ifdef __linux__
#include <linux/init.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/kthread.h>
#include <linux/sched.h>
#include <linux/platform_device.h>
#include <linux/sched/debug.h>
#include <linux/pid.h>
#include <linux/remoteproc.h>
#include <linux/hobot_diag.h>
#include <linux/delay.h>
#include <linux/hwspinlock.h>
#include <linux/time.h>
#include <linux/kmsg_dump.h>
#include <linux/console.h>
#include <linux/rtc.h>
#include <uapi/linux/sched/types.h>
#include <linux/freezer.h>
#include <linux/kfifo.h>
#include <net/sock.h>
#include <net/netlink.h>
#include <linux/panic.h>
#ifdef CONFIG_ARM64_PSEUDO_NMI
#include <linux/nmi.h>
#endif
#endif

#include "diag.h"
#include "diag_error_table.h"
#include "../fchm/l2_fchm_driver.h"
#include "diag_communication.h"
#include "fchm_err_define/common.h"
#include "fchm_err_define/diag_fchm_error_define.h"

#if defined __QNX__
#include <osal_log_ctx.h>
#include "diag_qnx.h"
#endif

static int32_t diag_driver_init = DIAG_DRIVER_INIT_NOT_OK;
static uint32_t g_stl_selfcheck_time = 10U;
//struct ratelimit_state print_ratelimit[EventId_Max] = {0};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
bool send_switch = true;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
bool print_switch = true;
//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
static osal_fifo_t fchm_kfifo;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static void *kfifo_buffer = NULL;
static int32_t g_kfifo_cnt = 0;
/* used to store all resources */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct diag *g_diag_info = NULL;
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
struct diag_record_stl *diag_stl;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t event_num = 0;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
struct diaglib_period_permit g_period_permit;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_02
osal_list_head_t hb_uio_list;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint16_t g_stl_run[ModuleDiag_KernelMax] = { 0 };
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t g_diag_cf_instance;
extern int32_t g_diag_ncf_instance;

/**
* @NO{S20E01C01I}
* @brief get diag_stl
*
* @param[in] None
* @param[out] None
*
* @retval : struct diag_record_stl
*
* @data_read None
* @data_updated None
*
* @callgraph
* @callergraph
* @design
*/
struct diag_record_stl *diag_get_record_stl(void)
{
    return diag_stl;
}

/**
* @NO{S20E01C01I}
* @brief get diag_stl
*
* @param[in] None
* @param[out] None
*
* @retval "= 0": success
* @retval "< 0": Failure
*
* @data_read None
* @data_updated None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_in_fchm_kfifo(struct diag_fchm_info *f_kfifo)
{
    g_kfifo_cnt++;
    if (g_kfifo_cnt < FCHM_INFO_ELEMENT_ALL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
        osal_fifo_in(&fchm_kfifo, f_kfifo, sizeof(struct diag_fchm_info));
#if defined __QNX__
        osal_atomic_inc(&stl_service_num);
        osal_wake_up(&stl_service_call);
#endif
    } else {
        osal_pr_err("[%s, %d]the resource of fchm_kfifo hasn't used up!\n", __func__, __LINE__);
    }
    return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_out_fchm_kfifo(struct diag_fchm_info *f_kfifo)
{
    int32_t ret = -1;

    if (osal_fifo_is_empty(&fchm_kfifo)) {
        osal_pr_err("[%s, %d]fchm_kfifo is empty\n", __func__, __LINE__);
        return -2;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    ret = osal_fifo_out(&fchm_kfifo, f_kfifo, sizeof(struct diag_fchm_info));
    if (ret < 0) {
        osal_pr_err("[%s, %d]osal_fifo_out failed! ret:%d\n", __func__, __LINE__, ret);
        return ret;
    }
    g_kfifo_cnt--;
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_out_fchm_kfifo);

void diag_send_open_switch(void)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    send_switch = true;
    osal_pr_info("[%s, %d]Open send event function!\n", __func__, __LINE__);
}

void diag_send_close_switch(void)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    send_switch = false;
    osal_pr_info("[%s, %d]Close send event function!\n", __func__, __LINE__);
}

void diag_log_open_switch(void)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    print_switch = true;
    osal_pr_info("[%s, %d]Open diag print log!\n", __func__, __LINE__);
}

void diag_log_close_switch(void)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    print_switch = false;
    osal_pr_info("[%s, %d]Close diag print log!\n", __func__, __LINE__);
}

static int32_t diag_insert_to_cf_list(struct diag_module_event *module_event,
    struct diag_event_info *event)
{
     //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
     uint64_t flags;

    if (module_event == NULL) {
        osal_pr_err("[%s, %d]module_event is NULL\n", __func__, __LINE__);
        return -1;
    }

     /* initialize module_event */
    memcpy(&module_event->event, event, sizeof(struct diag_event_info));
    osal_raw_spin_lock_irqsave(&g_diag_info->cf_spinlock, &flags);
    osal_list_add_tail(&module_event->list, &g_diag_info->cf_prio_list);
    osal_raw_spin_unlock_irqrestore(&g_diag_info->cf_spinlock, &flags);
    return 0;
}

static int32_t diag_insert_to_ncf_list(struct diag_module_event *module_event,
    struct diag_event_info *event)
{
     //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
     uint64_t flags;

    if (module_event == NULL) {
        osal_pr_err("[%s, %d]module_event is NULL\n", __func__, __LINE__);
        return -1;
    }

     /* initialize module_event */
    memcpy(&module_event->event, event, sizeof(struct diag_event_info));
    osal_raw_spin_lock_irqsave(&g_diag_info->ncf_spinlock, &flags);
    osal_list_add_tail(&module_event->list, &g_diag_info->ncf_prio_list);
    osal_raw_spin_unlock_irqrestore(&g_diag_info->ncf_spinlock, &flags);

    return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void diag_record_event_occurr_time(struct diag_event_info *event)
{
    ktime_t ns;
    uint64_t ms;

    if (event == NULL) {
        diag_err(print_switch, "[%s, %d]event is NULL\n", __func__, __LINE__);
        return;
    }
    ns = ktime_get_boottime();
    ms = (uint64_t)ktime_to_ms(ns);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    event->sec = (uint32_t)(ms / 1000);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    event->msec = (uint16_t)(ms % 1000);
    return;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint8_t diag_get_stl_phase(uint16_t module_id)
{
    uint8_t stl_run_phase;

    stl_run_phase = diag_stl->stl_status[module_id].module_run_phase;
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    return stl_run_phase;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_driver_inject_cb(uint16_t module_id, uint16_t fchm_id, uint16_t fchm_err_code,
    uint16_t source_id, uint16_t err_bit)
{
    struct diag_module *diag_module_t = NULL;
    struct diag_cb_info error;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    int32_t ret = 0;

    if ((module_id >= (uint16_t)ModuleDiag_KernelMax) || (module_id == (uint16_t)0) ||
        (fchm_id == (uint16_t)0) || (fchm_id >= (uint16_t)g_acore_fchmid_max)) {
        diag_err(print_switch, "[%s, %d]invalid parameter, moduleid:%d,fchm_id:%d\n",
            __func__, __LINE__, module_id, fchm_id);
        return DIAG_EINVAL;
    }

    error.fchm_err.fchm_err_code = fchm_err_code;
    error.fchm_err.fchm_id = fchm_id;
    error.err_source_id = source_id;
    error.module_id = module_id;
    error.data = err_bit;

    osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(diag_module_t, &g_diag_info->module_list, list) {
        if (module_id != diag_module_t->module_id) {
            continue;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if ((uint8_t)NO_SELFCHECK_PHASE == diag_get_stl_phase(module_id)){
            if(diag_module_t->inject_cb != NULL) {
                osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
                osal_pr_info("[%s, %d]run inject_cb of module_id = %hu\n", __func__, __LINE__,
                    module_id);
                ret = diag_module_t->inject_cb(diag_module_t->data, &error);
                return ret;
            }
            osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
            osal_pr_info("[%s, %d] inject_cb is NULL, module_id:%d\n", __func__, __LINE__,
                module_id);
            return ret;
        }
        osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
        osal_pr_err("[%s, %d]selfcheck phase , can't inject error, module_id = %hu\n",
            __func__, __LINE__, module_id);
        return ret;
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
    osal_pr_err("[%s, %d][warn]Please check , the stl of module_id(%hu) is not registe\n",
        __func__, __LINE__, module_id);
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_driver_inject_cb);

static int32_t diagnose_send_event(struct diag_event_info *event);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_unregister_error_send(uint16_t module_id, struct fchm_info errcode)
{
    struct diag_event_info event = {0};
    uint8_t err_level = 0;
    int32_t ret = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    osal_pr_debug("[%s, %d]Please check! module_id = %hu is not register\n", __func__, __LINE__,
        module_id);
    err_level = diag_get_level_by_errcode(errcode.fchm_id, errcode.fchm_err_code);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (err_level == (uint8_t)0) {
        osal_pr_err("[%s, %d]diag_get_level_by_errcode failed, magic1_id:%d, magic2_id:%d \n",
            __func__, __LINE__, errcode.fchm_id, errcode.fchm_err_code);
        return -2;
    }
    event.module_id = module_id;
    event.event_id = (uint16_t)EventId_UnregisterHandler;
    event.event_level = err_level;
    event.event_status = (uint8_t)EventStaFail;
    event.fchm_err.fchm_id = errcode.fchm_id;
    event.fchm_err.fchm_err_code = errcode.fchm_err_code;
    event.fchm_err.fchm_fault_sequence = errcode.fchm_fault_sequence;
    ret = diagnose_send_event(&event);
    return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void diag_set_stl_phase(uint16_t module_id, uint8_t stl_run_phase)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if ((uint8_t)SELFCHECK_PHASE != stl_run_phase && (uint8_t)NO_SELFCHECK_PHASE != stl_run_phase){
        osal_pr_info("[%s, %d]wrong stl_run_para = %hu\n", __func__, __LINE__, stl_run_phase);
        return;
    }
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s:%d]module_id:%d is wrong\n", __func__, __LINE__, module_id);
        return;
    }
    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    diag_stl->stl_status[module_id].module_run_phase = stl_run_phase;
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    return;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_set_stl_phase);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t diag_driver_handle_cb(uint16_t module_id, uint16_t fchm_id, uint16_t fchm_err_code,
    uint32_t fchm_fault_sequence)
{
    struct diag_module *diag_module_t = NULL;
    struct diag_cb_info error;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    int32_t ret = 0;

    error.module_id = module_id;
    error.fchm_err.fchm_err_code = fchm_err_code;
    error.fchm_err.fchm_id = fchm_id;
    error.fchm_err.fchm_fault_sequence = fchm_fault_sequence;

    osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(diag_module_t, &g_diag_info->module_list, list) {
        if (module_id != diag_module_t->module_id) {
            continue;
        }
        if ((uint8_t)SELFCHECK_PHASE == diag_get_stl_phase(module_id)){
            if(diag_module_t->clear_cb == NULL) {
                osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
                osal_pr_err("[%s, %d]clear callback is NULL, module_id:%d\n", __func__, __LINE__, module_id);
                return -1;
            }
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            osal_pr_debug("[%s, %d]run clear callback of module_id = %hu,magic1_id = %d, magic2_id=%hu, "
                "fchm_fault_sequence=%hu\n", __func__, __LINE__, module_id, fchm_id, fchm_err_code,
                fchm_fault_sequence);
            ret = diag_module_t->clear_cb(diag_module_t->data, &error);
            if (ret == 0) {
#if defined __linux__
                //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
                uint32_t ncf_count = 0u;
                uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
                struct fchm_info fchm_err = {0};
                ncf_count = diag_get_ncf_errcode_count(fchm_id, fchm_err_code);
                if (ncf_count <= SELFCHECK_FUSA_INTR_MAX) {
                    (void)fchm_code_detect_switch(fchm_id, fchm_err_code, (int8_t)FCHM_INT_ON);
                } else {
                    fchm_err.fchm_id = fchm_id;
                    fchm_err.fchm_err_code = fchm_err_code;
                    fchm_err.fchm_fault_sequence = (uint32_t)0;
                    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
                    *(uint16_t*)&payload[0] = fchm_id;
                    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
                    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
                    //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
                    *(uint16_t*)&payload[2] = fchm_err_code;
                    (void)diag_send_event_hardware_payload((uint16_t)ModuleId_MaskFault0, (uint16_t)EventId_StopErr, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &fchm_err, payload);
                    osal_pr_warn("[%s, %d](warn) module_id:%d, The fchm code(%d, %d) appears more than 20 times in selfcheck stage!\n",
                        __func__, __LINE__, module_id, fchm_id, fchm_err_code);
                }
#endif
            } else if (ret == CLEAR_INCOMPLETE) {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                osal_pr_debug("[%s, %d]module_id (%hu) jump out interrupt clear error \n", __func__, __LINE__,
                    module_id);
            } else {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                osal_pr_debug("[%s, %d]clear_cb of module_id (%hu) id failed\n", __func__, __LINE__, module_id);
            }
            osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
            return ret;
        }
        if(diag_module_t->fusa_handler_cb != NULL) {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            osal_pr_debug("[%s, %d](warn)run fusa_handler_cb module_id = %hu,magic1_id = %d, magic2_id=%hu,"
                "fchm_fault_sequence=%hu\n", __func__, __LINE__, module_id, fchm_id, fchm_err_code,
                fchm_fault_sequence);
            ret = diag_module_t->fusa_handler_cb(diag_module_t->data, &error);
            if (ret != 0) {
                //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                osal_pr_debug("[%s, %d]Fusa handler cb failed, ret:%d, module_id (%hu)\n", __func__, __LINE__,
                    ret, module_id);
            }
        } else {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
            osal_pr_debug("[%s, %d](warn)fusa_handler_cb is NULL, module_id:%d\n", __func__, __LINE__, module_id);
        }
        osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
        return ret;
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = diag_unregister_error_send(module_id, error.fchm_err);
    return ret;
}

static void  diag_show_event_info(struct diag_event_info *event);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void cf_handle_and_move(void)
{
    struct diag_module_event *module_event;
    struct diag_module_event *next;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    osal_raw_spin_lock_irqsave(&g_diag_info->cf_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry_safe(module_event, next, &g_diag_info->cf_prio_list, list) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
        module_event = osal_list_first_entry(&g_diag_info->cf_prio_list, struct diag_module_event, list);
        osal_list_del(&module_event->list);
        osal_raw_spin_unlock_irqrestore(&g_diag_info->cf_spinlock, &flags);
        /* Print diag log */
        diag_show_event_info(&module_event->event);
        /* send cf event to Rcore */
        (void)diag_cf_event_ipc_send(module_event);
        osal_raw_spin_lock_irqsave(&g_diag_info->cf_empty_spinlock, &flags);
        osal_list_add_tail(&module_event->list, &g_diag_info->cf_empty_list);
        osal_raw_spin_unlock_irqrestore(&g_diag_info->cf_empty_spinlock, &flags);
        osal_raw_spin_lock_irqsave(&g_diag_info->cf_spinlock, &flags);
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->cf_spinlock, &flags);
}

#ifdef CONFIG_PREEMPT_RT
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void diag_cf_thread_handler(void)
#else
static void diag_cf_work_handler(struct work_struct *work)
#endif
{
    if (diag_driver_init == DIAG_DRIVER_INIT_NOT_OK) {
        osal_pr_err("[%s, %d]diag driver don't init succ\n", __func__, __LINE__);
        return;
    }
    cf_handle_and_move();
#ifdef CONFIG_PREEMPT_RT
    osal_atomic_dec(&g_diag_info->cf_handle_cnt);
#endif
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_cf_event_to_list(struct diag_event_info *event)
{
    struct diag_module_event *module_event;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    int32_t ret;

    osal_raw_spin_lock_irqsave(&g_diag_info->cf_empty_spinlock, &flags);
    if (osal_list_empty(&g_diag_info->cf_empty_list)) {
        osal_raw_spin_unlock_irqrestore(&g_diag_info->cf_empty_spinlock, &flags);
        osal_pr_err("[%s, %d]diag debug list resource has'nt been used up, module_id:%d, event_id:%d,"
            " status:%d, (%d, %d, %d)\n", __func__, __LINE__, event->module_id, event->event_id,
            event->event_status, event->fchm_err.fchm_id, event->fchm_err.fchm_err_code,
            event->fchm_err.fchm_fault_sequence);
        return -1;
    } else {
        /* get a node from debug_empty_list */
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        module_event = osal_list_first_entry(&g_diag_info->cf_empty_list,
            struct diag_module_event, list);
        osal_list_del(&module_event->list);
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->cf_empty_spinlock, &flags);
    ret = diag_insert_to_cf_list(module_event, event);
    if (ret != 0) {
        return ret;
    }

#ifdef CONFIG_PREEMPT_RT
    osal_atomic_inc(&g_diag_info->cf_handle_cnt);
#ifdef __QNX__
    osal_wake_up(&g_diag_info->cf_swait_queue);
#else
    /* linux */
    swake_up_one(&g_diag_info->cf_swait_queue);
#endif /* linux end */
#else
    schedule_work(&g_diag_info->debug_diag_work);
#endif
    return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_ncf_event_to_list(struct diag_event_info *event)
{
    struct diag_module_event *module_event;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    int32_t ret;

    osal_raw_spin_lock_irqsave(&g_diag_info->ncf_empty_spinlock, &flags);
    if (osal_list_empty(&g_diag_info->ncf_empty_list)) {
        osal_raw_spin_unlock_irqrestore(&g_diag_info->ncf_empty_spinlock, &flags);
        return -1;
    } else {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        module_event = osal_list_first_entry(&g_diag_info->ncf_empty_list,
            struct diag_module_event, list);
        osal_list_del(&module_event->list);
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->ncf_empty_spinlock, &flags);
    ret = diag_insert_to_ncf_list(module_event, event);
    if (ret != 0) {
        return ret;
    }
#ifdef CONFIG_PREEMPT_RT
#ifdef __QNX__
    osal_atomic_inc(&g_diag_info->ncf_handle_cnt);
    osal_wake_up(&g_diag_info->ncf_swait_queue);
#else
    atomic_inc(&g_diag_info->ncf_handle_cnt);
    swake_up_one(&g_diag_info->ncf_swait_queue);
#endif
#else
    schedule_work(&g_diag_info->diag_work);
#endif
    return 0;
}

static int32_t diag_module_event_add_queue(struct diag_event_info *event)
{
    int32_t ret = 0;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (event->event_level == (uint8_t)NCF_LEVEL) {
        ret = diag_ncf_event_to_list(event);
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (event->event_level == (uint8_t)CF_LEVEL) {
        ret = diag_cf_event_to_list(event);
    }
    return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void ncf_handle_and_move(void)
{
    struct diag_module_event *module_event;
    struct diag_module_event *next;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    osal_raw_spin_lock_irqsave(&g_diag_info->ncf_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry_safe(module_event, next, &g_diag_info->ncf_prio_list, list) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        module_event = osal_list_first_entry(&g_diag_info->ncf_prio_list,
            struct diag_module_event, list);
        osal_list_del(&module_event->list);
        osal_raw_spin_unlock_irqrestore(&g_diag_info->ncf_spinlock, &flags);
        /* Print diag log */
        diag_show_event_info(&module_event->event);
        /* FUNC1: send ncf event to Rcore */
        (void)diag_ncf_event_ipc_send(module_event);
        /* FUNC2: send event to diagnose service */
        //(void)diag_netlink_snd_msg(module_event, g_diag_info->diag_netlink_sock);
        osal_raw_spin_lock_irqsave(&g_diag_info->ncf_empty_spinlock, &flags);
        osal_list_add_tail(&module_event->list, &g_diag_info->ncf_empty_list);
        osal_raw_spin_unlock_irqrestore(&g_diag_info->ncf_empty_spinlock, &flags);
        osal_raw_spin_lock_irqsave(&g_diag_info->ncf_spinlock, &flags);
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->ncf_spinlock, &flags);
}

#ifdef CONFIG_PREEMPT_RT
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void diag_ncf_thread_handle_and_move(void)
#else
static void diag_ncf_work_handler(struct work_struct *work)
#endif
{
    if (diag_driver_init == DIAG_DRIVER_INIT_NOT_OK) {
        osal_pr_err("[%s, %d]diag driver don't init succ!\n", __func__, __LINE__);
        return;
    }
    ncf_handle_and_move();
#ifdef CONFIG_PREEMPT_RT
    osal_atomic_dec(&g_diag_info->ncf_handle_cnt);
#endif
}

#ifdef __linux__
#ifdef CONFIG_PREEMPT_RT
static void diag_thread_handle_eventfd(void)
#else
static void diag_work_handler_eventfd(struct work_struct *work)
#endif
{
    (void)diag_eventfd_plus_one();
#ifdef CONFIG_PREEMPT_RT
    osal_atomic_dec(&g_diag_info->eventfd_handle_cnt);
#endif
}

#ifdef CONFIG_PREEMPT_RT
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t diag_ncf_handler_thread(void *arg)
{
    struct sched_param param = { 0 };
    int32_t ret;

    param.sched_priority = DIAG_THREAD_SCHED_PRIORITY;
    (void)sched_setscheduler(current, SCHED_FIFO, &param);
    set_freezable();

    while(!kthread_should_stop()) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        ret = swait_event_interruptible_exclusive(g_diag_info->ncf_swait_queue,
            atomic_read(&g_diag_info->ncf_handle_cnt) > 0 || freezing(current));
        if (ret != 0) {
            pr_err("[%s:%d]swait_event_interruptible_exclusive failed!\n",
                __func__, __LINE__);
            return -512;
        }
        if (atomic_read(&g_diag_info->ncf_handle_cnt) > 0) {
            diag_ncf_thread_handle_and_move();
        }
        if (freezing(current))
            break;
        if (atomic_read(&g_diag_info->ncf_handle_cnt) < 0)
            break;
    }
    g_diag_info->ncf_event_handle_thread = NULL;
    return 0;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t diag_cf_handler_thread(void *arg)
{
    struct sched_param param = { 0 };
    int32_t ret;

    param.sched_priority = DIAG_THREAD_SCHED_PRIORITY;
    (void)sched_setscheduler(current, SCHED_FIFO, &param);
    set_freezable();

    while(!kthread_should_stop()) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        ret = swait_event_interruptible_exclusive(g_diag_info->cf_swait_queue,
            atomic_read(&g_diag_info->cf_handle_cnt) > 0 || freezing(current));
        if (ret != 0) {
            pr_err("[%s:%d]swait_event_interruptible_exclusive failed!\n",
                __func__, __LINE__);
            return -512;
        }
        if (atomic_read(&g_diag_info->cf_handle_cnt) > 0) {
            diag_cf_thread_handler();
        }
        if (freezing(current))
            break;
        if (atomic_read(&g_diag_info->cf_handle_cnt) < 0)
            break;
    }
    g_diag_info->cf_event_handle_thread = NULL;
    return 0;
}

/* Notify stl service to retrieve fchm_info */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t eventfd_handler_thread(void *arg)
{
    struct sched_param param = { 0 };
    int32_t ret;

    param.sched_priority = DIAG_THREAD_SCHED_PRIORITY;
    (void)sched_setscheduler(current, SCHED_FIFO, &param);
    set_freezable();
    while(!kthread_should_stop()) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        ret = swait_event_interruptible_exclusive(g_diag_info->eventfd_swait_queue,
            atomic_read(&g_diag_info->eventfd_handle_cnt) > 0 || freezing(current));
        if (ret != 0) {
            pr_err("[%s:%d]swait_event_interruptible_exclusive failed!\n",
                __func__, __LINE__);
            return -512;
        }
        if (atomic_read(&g_diag_info->eventfd_handle_cnt) > 0) {
            diag_thread_handle_eventfd();
        }
        if (freezing(current))
            break;
        if (atomic_read(&g_diag_info->eventfd_handle_cnt) < 0)
            break;
    }
    g_diag_info->eventfd_handle_thread = NULL;
    return 0;
}

#endif


static void diag_execute_polling_case(void)
{
    struct diag_module *diag_module_t = NULL;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    struct diag_cb_info error;
    int32_t ret = -1;

    error.fchm_err.fchm_err_code = (uint16_t)0;
    error.fchm_err.fchm_id = (uint16_t)0;

    if (g_period_permit.all_period_permit != (uint32_t)TURN_ON_STL_PERIOD_CHECK) {
        return;
    }
    osal_mutex_lock(&g_diag_info->module_list_mutex);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(diag_module_t, &g_diag_info->module_list, list) {
        if (diag_module_t->periodic_check == NULL) {
            continue;
        }
        error.module_id = diag_module_t->module_id;
        ret = diag_module_t->periodic_check(diag_module_t->data, &error);
        if (ret != 0) {
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
            payload[0] = (uint8_t)((diag_module_t->module_id & 0xFF00) >> 8);
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
            payload[1] = (uint8_t)(diag_module_t->module_id & 0xFF);
            (void)diag_send_event_software_payload((uint16_t)ModuleId_AcoreDiag0, (uint16_t)EventId_PeriodCheckFail, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, payload);
        }
    }
    osal_mutex_unlock(&g_diag_info->module_list_mutex);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_inform_stl_service(void)
{
#ifdef CONFIG_PREEMPT_RT
    atomic_inc(&g_diag_info->eventfd_handle_cnt);
    swake_up_one(&g_diag_info->eventfd_swait_queue);
#else
    schedule_work(&g_diag_info->eventfd_work);
#endif
    osal_pr_debug("[%s:%d]diag_inform_stl_service ok\n", __func__, __LINE__);
    return;
}

#endif /* Linux */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void diag_set_stl_period(struct diaglib_period_permit *pinfo)
{
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (pinfo->period_time != (uint32_t)0)
        g_period_permit.period_time = pinfo->period_time;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (pinfo->all_period_permit != (uint32_t)0)
        g_period_permit.all_period_permit = pinfo->all_period_permit;
    g_period_permit.module_id = pinfo->module_id;
    g_period_permit.module_permit = pinfo->module_permit;
    osal_pr_warn("[%s:%d] set period info, all_period_time:%d, all_permit:%d\n",
        __func__, __LINE__, g_period_permit.period_time, g_period_permit.all_period_permit);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_set_stl_period);

void diag_get_stl_period(struct diaglib_period_permit *pinfo)
{
    if (pinfo != NULL)
        *pinfo = g_period_permit;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_stl_period);

int32_t diag_set_stl_location(uint16_t module_id, int8_t location)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (NULL == diag_stl) {
        osal_pr_err("[%s:%d]diag_stl is NULL\n", __func__, __LINE__);
        return -1;
    }

    if (location != (int8_t)USER_SPACE_STL && location != (int8_t)KERNEL_SPACE_STL) {
        osal_pr_err("[%s:%d]set location para is wrong! location:%d\n", __func__, __LINE__, location);
        return -2;
    }
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s:%d]module_id:%d is wrong\n", __func__, __LINE__, module_id);
        return -3;
    }
    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    diag_stl->stl_status[module_id].stl_location = location;
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    osal_pr_info("[%s:%d]set module_id:%d stl location %s\n", __func__, __LINE__, module_id,
        ((location == (int8_t)KERNEL_SPACE_STL) ? "KERNEL_SPACE" : "USER_SPACE"));
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_set_stl_location);

int8_t diag_get_stl_location(uint16_t module_id)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    int8_t location;


    if (NULL == diag_stl) {
        osal_pr_err("[%s:%d]diag_stl is NULL\n", __func__, __LINE__);
        return -1;
    }
    if (module_id > (uint16_t)ModuleDiag_KernelMax) {
        return (int8_t)USER_SPACE_STL;
    }
    if (module_id == (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s:%d]module_id:%d is wrong\n", __func__, __LINE__, module_id);
        return -2;
    }
    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    location = diag_stl->stl_status[module_id].stl_location;
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    return location;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_stl_location);

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t diag_begin_fchm_callback(uint16_t fchm_id, uint16_t fchm_err_code,
    uint32_t fchm_fault_sequence)
{
    struct diag_fchm_info fk_info;
    struct fchm_info errcode;
    uint16_t module_id;
    int32_t ret = -1;

    if (diag_driver_init != DIAG_DRIVER_INIT_OK) {
        osal_pr_err("[%s:%d]diag_driver_init_ok is not ok\n", __func__, __LINE__);
        return -1;
    }

    module_id = diag_get_moduleid_by_errcode(fchm_id, fchm_err_code);
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (diag_stl->stl_status[module_id].stl_location == (int8_t)USER_SPACE_STL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        osal_pr_debug("[%s:%d]user space stl begin to callback, module_id:%d, magic1_id:%d"
            ", magic2_id:%d, f_id:%d\n", __func__, __LINE__,  module_id, fchm_id,
            fchm_err_code, fchm_fault_sequence);
        fk_info.module_id = module_id;
        fk_info.fchm_err_code = fchm_err_code;
        fk_info.fchm_id = fchm_id;
        fk_info.fchm_fault_index = fchm_fault_sequence;
        ret = diag_in_fchm_kfifo(&fk_info);
#if defined(__linux__)
        (void)diag_inform_stl_service();
#endif
        ret = 0;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    } else if (diag_stl->stl_status[module_id].stl_location == KERNEL_SPACE_STL) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        osal_pr_debug("[%s:%d]kernel space stl begin to callback, module_id:%d, magic1_id:%d,"
            "magic2_id:%d, fchm_fault_sequence:%d\n", __func__, __LINE__,
            module_id, fchm_id, fchm_err_code, fchm_fault_sequence);
        ret = diag_driver_handle_cb(module_id, fchm_id, fchm_err_code, fchm_fault_sequence);
    } else {
        osal_pr_debug("[%s:%d]wrong stl location!\n", __func__, __LINE__);
        errcode.fchm_id = fchm_id;
        errcode.fchm_err_code = fchm_err_code;
        errcode.fchm_fault_sequence = fchm_fault_sequence;
        (void)diag_unregister_error_send(module_id, errcode);
        ret = -2;
    }
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_begin_fchm_callback);

static int32_t diag_check_module_register(const struct diag_fusa_register *register_info)
{
    struct diag_module *diag_module_t = NULL;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(diag_module_t, &g_diag_info->module_list, list) {
        if (register_info->module_id != diag_module_t->module_id) {
            continue;
        }
        osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
        /* module has been registered */
        osal_pr_err("[%s, %d]###[WARN] module: %d has been registered ### \n", __func__, __LINE__,
            diag_module_t->module_id);
        return DIAG_REPEAT_REGISTER;
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
    return DIAG_NO_REGISTER;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int8_t diagnose_get_register_state(uint16_t module_id)
{
    struct diag_module *pos;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (g_diag_info == NULL) {
        osal_pr_err("[%s, %d]diagnose driver unintialized\n", __func__, __LINE__);
        return DIAG_RESOURCE_NO_READY;
    }
    if (module_id == (uint16_t)0 || module_id >= (uint16_t)ModuleDiag_KernelMax) {
        osal_pr_err("[%s, %d]invalid moduleid = %d\n", __func__, __LINE__, module_id);
        return DIAG_EINVAL;
    }

    osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(pos, &g_diag_info->module_list, list) {
        if (pos->module_id != module_id) {
            continue;
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        if (pos->module_register_status == STL_REGISTER_SUCC) {
            osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
            return 0;
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        } else if (pos->module_register_status == STL_REGISTER_FAIL) {
            osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
            return 1;
        } else {
            osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
            osal_pr_err("[%s, %d]unknown status: %d\n", __func__, __LINE__,
                pos->module_register_status);
            return -1;
        }
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
    osal_pr_err("[%s, %d]module_id: 0x%04x unregistered\n", __func__, __LINE__, module_id);
    return -1;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diagnose_get_register_state);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void  diag_show_event_info(struct diag_event_info *event)
{
    if (event->module_id >= (uint16_t)ModuleDiag_KernelMax) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        diag_warn(print_switch, "[A][%s :%d s, %d ms] [U] Rcv_%s_msg: %d-%d-%s-%s (%d, %d, %d)"
            "payload(%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d)\n",
            ((event->event_status == EventStaFail) ? "time_4" : "time_8"), event->sec,
            event->msec, EVENT_STA_SHOW(event->event_status),
            event->module_id, event->event_id, EVENT_LEVEL_SHOW(event->event_level),
            EVENT_STA_SHOW(event->event_status), event->fchm_err.fchm_id,
            event->fchm_err.fchm_err_code, event->fchm_err.fchm_fault_sequence,
            event->payload[0], event->payload[1], event->payload[2], event->payload[3],
            event->payload[4], event->payload[5], event->payload[6], event->payload[7],
            event->payload[8], event->payload[9], event->payload[10], event->payload[11],
            event->payload[12], event->payload[13], event->payload[14], event->payload[15]);
            return;
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (diag_stl->stl_status[event->module_id].stl_location == USER_SPACE_STL) {
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        diag_warn(print_switch, "[A][%s :%d s, %d ms] [U] Rcv_%s_msg: %d-%d-%s-%s (%d, %d, %d)"
            "payload(%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d)\n",
            ((event->event_status == EventStaFail) ? "time_4" : "time_8"), event->sec,
            event->msec, EVENT_STA_SHOW(event->event_status),
            event->module_id, event->event_id, EVENT_LEVEL_SHOW(event->event_level),
            EVENT_STA_SHOW(event->event_status), event->fchm_err.fchm_id,
            event->fchm_err.fchm_err_code, event->fchm_err.fchm_fault_sequence,
            event->payload[0], event->payload[1], event->payload[2], event->payload[3],
            event->payload[4], event->payload[5], event->payload[6], event->payload[7],
            event->payload[8], event->payload[9], event->payload[10], event->payload[11],
            event->payload[12], event->payload[13], event->payload[14], event->payload[15]);
            return;
    }
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    diag_warn(print_switch, "[A][%s :%d s, %d ms] [K] Rcv_%s_msg: %d-%d-%s-%s (%d, %d, %d)"
            "payload(%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d)\n",
        ((event->event_status == EventStaFail) ? "time_2" : "time_5"), event->sec,
        event->msec, EVENT_STA_SHOW(event->event_status),
        event->module_id, event->event_id, EVENT_LEVEL_SHOW(event->event_level),
        EVENT_STA_SHOW(event->event_status), event->fchm_err.fchm_id,
        event->fchm_err.fchm_err_code, event->fchm_err.fchm_fault_sequence,
        event->payload[0], event->payload[1], event->payload[2], event->payload[3],
        event->payload[4], event->payload[5], event->payload[6], event->payload[7],
        event->payload[8], event->payload[9], event->payload[10], event->payload[11],
        event->payload[12], event->payload[13], event->payload[14], event->payload[15]);
    return;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static int32_t diag_send_arg_check(struct diag_event_info *event)
{
    if (event == NULL) {
        diag_err(print_switch, "[%s, %d]event is NULL\n", __func__, __LINE__);
        return DIAG_EINVAL;
    }
    if (event->module_id == (uint16_t)0 || event->event_id == (uint16_t)0 ||
        ((event->event_level == (uint8_t)0) || (event->event_level >= (uint8_t)INVALID_LEVEL)) ||
        ((event->event_status == (uint8_t)0) || (event->event_status > (uint8_t)EventStaFail))) {
        diag_err(print_switch, "[%s, %d]invalid parameter, moduleid:%d,eventid:%d,event_prio:%d,event_sta:%d\n",
            __func__, __LINE__, event->module_id, event->event_id, event->event_level, event->event_status);
        return DIAG_EINVAL;
    }
    return 0;
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static void diag_errcode_detect_judge(struct diag_event_info *event)
{
    uint8_t fusa_mask = (uint8_t)0;

    if ((uint8_t)EventStaFail == event->event_status) {
        return;
    }
    if (event->fchm_err.fchm_id > (uint16_t)0 && event->fchm_err.fchm_id < (uint16_t)g_acore_fchmid_max) {
        fusa_mask = diag_get_mask_by_errcode(event->fchm_err.fchm_id, event->fchm_err.fchm_err_code);
        if (fusa_mask == (uint8_t)MASK_FUSA) {
            diag_warn(print_switch, "[%s, %d]stop to collect the fchm (%d, %d)\n", __func__, __LINE__, event->fchm_err.fchm_id,
                event->fchm_err.fchm_err_code);
        } else {
            (void)fchm_code_detect_switch(event->fchm_err.fchm_id, event->fchm_err.fchm_err_code, (int8_t)FCHM_INT_ON);
        }
    }
}

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static int32_t diagnose_send_event(struct diag_event_info *event)
{
    int32_t ret = 0;

    /* Determine if the event reporting function is supported */
    if (send_switch == false) {
        return DIAG_SUCC;
    }
    if (diag_driver_init != DIAG_DRIVER_INIT_OK) {
        diag_err(print_switch, "[%s, %d]diag_driver_init is not OK!\n", __func__, __LINE__);
        return DIAG_EINVAL;
    }
    ret = diag_send_arg_check(event);
    if (ret) {
        diag_err(print_switch, "[%s, %d]diagnose_send_event fail! ret = %d\n", __func__, __LINE__, ret);
        return ret;
    }
    /* If the status of hardware error is successful, to open the detect of l2fchm errcode*/
    /* But if the count of (fchm_id, fchm_err_code) exceeds MAX_FUSA_INT_CNT times, then  */
    /* stop to collect the fusa error! */
    diag_errcode_detect_judge(event);
    /* Record the specific occurr time of event */
    diag_record_event_occurr_time(event);
    /* Record Event num */
    event->event_num = event_num++;
    /* Insert event to list */
    ret = diag_module_event_add_queue(event);
    if (ret)
        return DIAG_ADD_LIST_FAIL;
    return DIAG_SUCC;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_send_event(uint16_t module_id, uint16_t event_id, uint8_t event_status)
{
    struct diag_event_info event = {0};
    int32_t ret;

    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = (uint8_t)NCF_LEVEL;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = (uint16_t)0xffff;
    event.fchm_err.fchm_id = (uint16_t)0xffff;
    event.fchm_err.fchm_fault_sequence = (uint32_t)0xffff;
    memset(event.payload, 0, MAX_PAYLOAD_SIZE);
    ret = diagnose_send_event(&event);
    if (ret != 0) {
        osal_pr_err("[%s, %d]diagnose_send_event failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_send_event);
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_send_event_payload(uint16_t module_id, uint16_t event_id,
                                        uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE])
{
    struct diag_event_info event = {0};
    int32_t ret;

    if (payload == NULL) {
        osal_pr_err("[%s, %d]payload is NULL\n", __func__, __LINE__);
        return -9;
    }

    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = (uint8_t)NCF_LEVEL;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = (uint16_t)0xffff;
    event.fchm_err.fchm_id = (uint16_t)0xffff;
    event.fchm_err.fchm_fault_sequence = (uint32_t)0xffff;
    memcpy(event.payload, payload, MAX_PAYLOAD_SIZE);
    ret = diagnose_send_event(&event);
    if (ret != 0) {
        osal_pr_err("[%s, %d]diagnose_send_event failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_send_event_payload);

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_send_event_hardware(uint16_t module_id, uint16_t event_id,
                                           uint8_t event_level, uint8_t event_status,
                                           struct fchm_info *fchm_err)
{
    struct diag_event_info event;
    uint16_t max_errcode;
    int32_t ret = 0;

    if (NULL == fchm_err) {
        osal_pr_err("[%s, %d]fchm_info is NULL!\n", __func__, __LINE__);
        return -6;
    }
    if (fchm_err->fchm_id < (uint16_t)g_acore_fchmid_max && fchm_err->fchm_id > (uint16_t)0) {
        max_errcode = diag_get_max_errorcod(fchm_err->fchm_id);
        if ((fchm_err->fchm_err_code == (uint16_t)0) || (fchm_err->fchm_err_code > max_errcode)) {
            diag_err(print_switch, "[%s, %d]invalid magic2_id parameter, moduleid:%d, eventid:%d,"
                                    "event_level:%d, event_status:%d, magic1_id:%d, magic2_id:%d\n",
                                    __func__, __LINE__, module_id, event_id, event_level, event_status,
                                    fchm_err->fchm_id, fchm_err->fchm_err_code);
            return DIAG_EINVAL;
        }
    } else {
        diag_err(print_switch, "[%s, %d]invalid magic1_id :%d, moduleid:%d, eventid:%d,"
                               "event_level:%d, event_status:%d, magic2_id:%d\n",
                               __func__, __LINE__, fchm_err->fchm_id, module_id, event_id,
                               event_level, event_status, fchm_err->fchm_err_code);
        return DIAG_EINVAL;
    }

    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = fchm_err->fchm_err_code;
    event.fchm_err.fchm_id = fchm_err->fchm_id;
    event.fchm_err.fchm_fault_sequence = fchm_err->fchm_fault_sequence;
    memset(event.payload, 0, MAX_PAYLOAD_SIZE);
    ret = diagnose_send_event(&event);
    if (ret != 0) {
        osal_pr_err("[%s, %d]diagnose_send_event failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_send_event_hardware);

//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_send_event_hardware_payload(uint16_t module_id, uint16_t event_id,
                                                       uint8_t event_level, uint8_t event_status,
                                                       struct fchm_info *fchm_err,
                                                       uint8_t payload[MAX_PAYLOAD_SIZE])
{
    struct diag_event_info event;
    uint16_t max_errcode;
    int32_t ret = 0;

    if (NULL == fchm_err) {
        osal_pr_err("[%s, %d]fchm_info is NULL!\n", __func__, __LINE__);
        return -6;
    }
    if (payload == NULL) {
        osal_pr_err("[%s, %d]payload is NULL\n", __func__, __LINE__);
        return -9;
    }
    if (fchm_err->fchm_id < (uint16_t)g_acore_fchmid_max && fchm_err->fchm_id > (uint16_t)0) {
        max_errcode = diag_get_max_errorcod(fchm_err->fchm_id);
        if ((fchm_err->fchm_err_code == (uint16_t)0) || (fchm_err->fchm_err_code > max_errcode)) {
            diag_err(print_switch, "[%s, %d]invalid magic2_id parameter, moduleid:%d, eventid:%d,"
                                    "event_level:%d, event_status:%d, magic1_id:%d, magic2_id:%d\n",
                                    __func__, __LINE__, module_id, event_id, event_level, event_status,
                                    fchm_err->fchm_id, fchm_err->fchm_err_code);
            return DIAG_EINVAL;
        }
    } else {
        diag_err(print_switch, "[%s, %d]invalid magic1_id:%d, moduleid:%d, eventid:%d,"
                               "event_level:%d, event_status:%d, magic2_id:%d\n",
                               __func__, __LINE__, fchm_err->fchm_id, module_id, event_id,
                               event_level, event_status, fchm_err->fchm_err_code);
        return DIAG_EINVAL;
    }
    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = fchm_err->fchm_err_code;
    event.fchm_err.fchm_id = fchm_err->fchm_id;
    event.fchm_err.fchm_fault_sequence = fchm_err->fchm_fault_sequence;
    memcpy(event.payload, payload, MAX_PAYLOAD_SIZE);
    ret = diagnose_send_event(&event);
    if (ret != 0) {
        osal_pr_err("[%s, %d]diagnose_send_event failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(diag_send_event_hardware_payload);

int32_t diag_send_event_software(uint16_t module_id, uint16_t event_id,
                                            uint8_t event_level, uint8_t event_status)
{
    struct diag_event_info event = {0};
    int32_t ret;

    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = (uint16_t)0xffff;
    event.fchm_err.fchm_id = (uint16_t)0xffff;
    event.fchm_err.fchm_fault_sequence = (uint32_t)0xffff;
    memset(event.payload, 0, MAX_PAYLOAD_SIZE);
    ret = diagnose_send_event(&event);
    if (ret != 0) {
        osal_pr_err("[%s, %d]diagnose_send_event failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_send_event_software);

int32_t diag_send_event_software_payload(uint16_t module_id, uint16_t event_id,
    uint8_t event_level, uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE])
{
    struct diag_event_info event = {0};
    int32_t ret;

    if (payload == NULL) {
        osal_pr_err("[%s, %d]payload is NULL\n", __func__, __LINE__);
        return -9;
    }
    event.module_id = module_id;
    event.event_id = event_id;
    event.event_level = event_level;
    event.event_status = event_status;
    event.fchm_err.fchm_err_code = (uint16_t)0xffff;
    event.fchm_err.fchm_id = (uint16_t)0xffff;
    event.fchm_err.fchm_fault_sequence = (uint32_t)0xffff;
    memcpy(event.payload, payload, MAX_PAYLOAD_SIZE);
    ret = diagnose_send_event(&event);
    if (ret != 0) {
        osal_pr_err("[%s, %d]diagnose_send_event failed, ret:%d!\n", __func__, __LINE__, ret);
        return ret;
    }
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(diag_send_event_software_payload);

static int32_t diag_register_arg_check(const struct diag_fusa_register *register_info)
{
    if (register_info == NULL) {
        osal_pr_err("[%s, %d]register_info is NULL\n", __func__, __LINE__);
        return DIAG_EINVAL;
    }
    if (register_info->module_id == (uint16_t)0 || register_info->module_id >=
        (uint16_t)ModuleDiag_KernelMax) {
        osal_pr_err("[%s, %d]invalid moduleid = %d\n", __func__, __LINE__, register_info->module_id);
        return DIAG_EINVAL;
    }

#if defined __QNX__
    if (register_info->module_id == (uint16_t)ModuleId_Bpu0 ||
                register_info->module_id == (uint16_t)ModuleId_Bpu1 ||
                register_info->module_id == (uint16_t)ModuleId_Bpu2) {
        return 0;
    }

    if (diag_stl->stl_status[register_info->module_id].stl_register == (uint8_t)NoRegistered) {
        osal_pr_warn("Waring!!! module_id [%d] re registered after STL process shutdown or coredump. FUSA thinks this may not be safe\n", register_info->module_id);
        printf("Waring!!! module_id [%d] re registered after STL process shutdown or coredump. FUSA thinks this may not be safe\n", register_info->module_id);
    }
#endif

    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t diag_register_module_to_list(const struct diag_fusa_register *register_info)
{
    struct diag_module *dig_module_t;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    dig_module_t = (struct diag_module *)osal_kzalloc(sizeof(struct diag_module), OSAL_KMALLOC_ATOMIC);
    if (dig_module_t == NULL) {
        osal_pr_err("[%s, %d]diag_module allocate fail\n", __func__, __LINE__);
        return DIAG_MEM_FAIL;
    }

    /* initialize diag_module */
    dig_module_t->module_id = register_info->module_id;
    dig_module_t->fusa_handler_cb = register_info->fusa_handler_cb;
    dig_module_t->inject_cb = register_info->inject_cb;
    dig_module_t->selfcheck_cb = register_info->selfcheck_cb;
    dig_module_t->clear_cb = register_info->clear_cb;
    dig_module_t->periodic_check = register_info->periodic_check_cb;
    dig_module_t->data = register_info->data;
    osal_pr_info("[%s, %d]### module: %d is registering ### \n", __func__, __LINE__, dig_module_t->module_id);
    /* add to module_list */
    osal_mutex_lock(&g_diag_info->module_list_mutex);
    osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
    osal_list_add_tail(&dig_module_t->list, &g_diag_info->module_list);
    dig_module_t->module_register_status = (uint8_t)STL_REGISTER_SUCC;
    dig_module_t->module_run_phase = (uint8_t)SELFCHECK_PHASE;
    osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
    osal_mutex_unlock(&g_diag_info->module_list_mutex);
    return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t module_probe[ModuleDiag_KernelMax] = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t module_remove[ModuleDiag_KernelMax] = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t module_suspend[ModuleDiag_KernelMax] = {0};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint8_t module_resume[ModuleDiag_KernelMax] = {0};
int32_t diag_report_probe_sta(uint16_t module_id, enum module_status status)
{
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__, module_id);
        return -1;
    }
    if (status != MODULE_STATE_BEGIN && status != MODULE_STATE_END) {
        osal_pr_err("[%s,%d]status is wrong, status = %d\n", __func__, __LINE__, status);
        return -2;
    }

    module_probe[module_id] = (uint8_t)status;
    osal_pr_info("[%s,%d]module:%d, report probe succ! status = %d\n", __func__, __LINE__,
        module_id, status);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_report_probe_sta);

int32_t diag_report_remove_sta(uint16_t module_id, enum module_status status)
{
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__, module_id);
        return -1;
    }
    if (status != MODULE_STATE_BEGIN && status != MODULE_STATE_END) {
        osal_pr_err("[%s,%d]status is wrong, status = %d\n", __func__, __LINE__, (uint8_t)status);
        return -2;
    }

    module_remove[module_id] = (uint8_t)status;
    module_probe[module_id] = 0;
    osal_pr_info("[%s,%d]module:%d, report remove succ! status = %d \n", __func__, __LINE__,
        module_id, (uint8_t)status);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_report_remove_sta);

int32_t diag_report_suspend_sta(uint16_t module_id, enum module_status status)
{
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__, module_id);
        return -1;
    }
    if (status != MODULE_STATE_BEGIN && status != MODULE_STATE_END) {
        osal_pr_err("[%s,%d]status is wrong, status = %d\n", __func__, __LINE__, (uint8_t)status);
        return -2;
    }

    module_suspend[module_id] = (uint8_t)status;
    module_probe[module_id] = 0;
    osal_pr_info("[%s,%d]module:%d, report suspend succ! status = %d\n", __func__, __LINE__,
        module_id, (uint8_t)status);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_report_suspend_sta);

int32_t diag_report_resume_sta(uint16_t module_id, enum module_status status)
{
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__, module_id);
        return -1;
    }
    if (status != MODULE_STATE_BEGIN && status != MODULE_STATE_END) {
        osal_pr_err("[%s,%d]status is wrong, status = %d\n", __func__, __LINE__, (uint8_t)status);
        return -2;
    }

    module_resume[module_id] = (uint8_t)status;
    osal_pr_info("[%s,%d]module:%d, report resume succ! status = %d \n", __func__, __LINE__,
        module_id, (uint8_t)status);
    if (status == MODULE_STATE_END) {
        module_probe[module_id] = (uint8_t)MODULE_STATE_END;
    }
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_report_resume_sta);

enum stl_run_permit_u diag_get_stl_permit(uint16_t module_id)
{
    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__, module_id);
        return STL_RUN_NOT_OK;
    }
    /* Only driver is ready ok && Driver not uninstalled */
    if (module_probe[module_id] == (uint8_t)MODULE_STATE_END) {
        return STL_RUN_OK;
    }
    return STL_RUN_NOT_OK;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_get_stl_permit);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_obtain_execution_permissions(uint16_t module_id)
{
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_obtain_execution_permissions);

static void diag_register_record_stl(uint16_t module_id)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__,
            module_id);
        return;
    }
    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    diag_stl->stl_status[module_id].stl_register = (uint8_t)Rigstered;
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    return;
}

static void diag_register_unrecord_stl(uint16_t module_id)
{
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__,
            module_id);
        return;
    }
    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    diag_stl->stl_status[module_id].stl_register = (uint8_t)NoRegistered;
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    return;
}

static void diag_reconfig_errcode_level(uint16_t module_id)
{
    struct error_info_record *module_error;
    struct error_info_record *next;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (module_id >= (uint16_t)ModuleId_Wwdt0 && module_id <= (uint16_t)ModuleId_Wwdt19) {
        return;
    }
    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    if (osal_list_empty(&diag_stl->stl_status[module_id].errcode_list)) {
        osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
        osal_pr_err("[%s, %d]module_id: %d stl doesn't configurate error code definition\n", __func__, __LINE__, module_id);
        return;
    }

    /* Traverse all error codes in this module */
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry_safe(module_error, next, &diag_stl->stl_status[module_id].errcode_list, list) {
        if ((uint8_t)NCF_LEVEL == module_error->errcode_level) {
            continue;
        }
        /* Reconfig the core of errcodes in this module */
        (void)fchm_code_set_answer_core(module_error->fchm_id, module_error->fchm_err_code, (int8_t)RCORE_ANS);
        /* Rcore only has one OS system (RCORE_VM0)*/
        (void)fchm_code_set_vm(module_error->fchm_id, module_error->fchm_err_code, (uint32_t)RCORE_VM0);
    }
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    return;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_selfcheck_result_show(uint16_t module_id, uint32_t selfcheck_error_cnt, uint32_t clear_fail_cnt)
{
    if (selfcheck_error_cnt == (uint32_t)0) {
        osal_pr_info("[%s, %d]Stl(module_id: %d) doesn't config selfcheck fchm code\n", __func__, __LINE__, module_id);
    } else {
        if (clear_fail_cnt) {
            osal_pr_err("[%s, %d]Stl(module_id: %d) run the selfcheck case failed! clear_fail_cnt:%d\n", __func__, __LINE__, module_id, clear_fail_cnt);
        } else {
            osal_pr_info("[%s, %d]Stl(module_id: %d) run the selfcheck case successfully\n", __func__, __LINE__, module_id);
        }
    }
}

static void diag_traverse_module_error_result(uint16_t module_id, uint32_t *selfcheck_error_cnt, uint32_t *clear_fail_cnt)
{
    struct error_info_record *module_error;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    struct error_info_record *next;
    struct fchm_info info;
    uint8_t err_level;
    uint32_t error_cnt;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry_safe(module_error, next, &diag_stl->stl_status[module_id].errcode_list, list) {
        /* Check if self checking is required for error codes */
        if ((uint8_t)N == diag_get_selfcheck_by_errcode(module_error->fchm_id, module_error->fchm_err_code)) {
            continue;
        }
#ifdef __QNX__
        if (module_id >= (uint16_t)ModuleId_Wwdt0 && module_id <= (uint16_t)ModuleId_Wwdt19) {
            continue;
        }
#endif
        (*selfcheck_error_cnt)++;
        error_cnt = diag_get_ncf_errcode_count(module_error->fchm_id, module_error->fchm_err_code);
        if (error_cnt == (uint32_t)0) {
            (*clear_fail_cnt)++;
            /* Fchm_interrupt_cnt == 0  means that the self check has failed, report the event immediately */
            info.fchm_id = module_error->fchm_id;
            info.fchm_err_code = module_error->fchm_err_code;
            info.fchm_fault_sequence = (uint32_t)0;
            err_level = diag_get_level_by_errcode(module_error->fchm_id, module_error->fchm_err_code);
            if (err_level == (uint8_t)0) {
                osal_pr_err("[%s, %d]diag_get_level_by_errcode failed, magic1_id:%d, magic2_id:%d \n",
                    __func__, __LINE__, module_error->fchm_id, module_error->fchm_err_code);
                return;
            }
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
            payload[0] = (uint8_t)((module_id & 0xFF00) >> 8);
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
            payload[1] = (uint8_t)(module_id & 0xFF);
            (void)diag_send_event_hardware_payload(ModuleId_AcoreDiag0, (uint8_t)EventId_SelfcheckFail, (uint8_t)NCF_LEVEL, (uint8_t)EventStaFail, &info, payload);
        }
#if defined __QNX__
        else {
        /* In Linux, clear cb is used to open interrupts after synchronous calls
         * while in QNX it is used for IPC communication.
         * There may be situations where clear is opened before it is completed
         * So interrupts are opened here */
            (void)fchm_code_detect_switch(module_error->fchm_id, module_error->fchm_err_code, (int8_t)FCHM_INT_ON);
        }
#endif
    }
}

void diag_userspace_selfcheck_result(void)
{
    uint32_t selfcheck_error_cnt;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    uint16_t module_id;
    uint32_t clear_fail_cnt = 0;

    osal_pr_info("[%s, %d]Begin to check the result of userspace\n", __func__, __LINE__);
    for (module_id = 1; module_id < (uint16_t)ModuleDiag_KernelMax; module_id++) {
        if (diag_stl->stl_status[module_id].stl_location == (int8_t)KERNEL_SPACE_STL ||
            diag_stl->stl_status[module_id].stl_location == (int8_t)UNKNOWN_SPACE_STL) {
            continue;
        }
        osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
        if (g_stl_run[module_id] == (uint16_t)0 || module_probe[module_id] == (uint8_t)0) {
            osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
            continue;
        }
        if (osal_list_empty(&diag_stl->stl_status[module_id].errcode_list)) {
            osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
            osal_pr_info("[%s, %d]module_id: %d stl doesn't config fchm code define\n", __func__, __LINE__, module_id);
            continue;
        }
        selfcheck_error_cnt = (uint32_t)0;
        diag_traverse_module_error_result(module_id, &selfcheck_error_cnt, &clear_fail_cnt);
        osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
        /* Show stl selfcheck result */
        diag_selfcheck_result_show(module_id, selfcheck_error_cnt, clear_fail_cnt);
        /* Reconfig errcode level */
        diag_reconfig_errcode_level(module_id);
        /* Set STL run phase */
        diag_set_stl_phase(module_id, (uint8_t)NO_SELFCHECK_PHASE);
        clear_fail_cnt = (uint32_t)0;
    }
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_kernelsapce_selfcheck_result(uint16_t module_id)
{
    uint32_t selfcheck_error_cnt = 0;
    uint32_t clear_fail_cnt = 0;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (module_id >= (uint16_t)ModuleDiag_KernelMax || module_id == (uint16_t)0) {
        osal_pr_err("[%s,%d]module_id is wrong, module_id = %d\n", __func__, __LINE__, module_id);
        return;
    }

    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    if (diag_stl->stl_status[module_id].stl_location == (int8_t)USER_SPACE_STL) {
        osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
        osal_pr_err("[%s, %d]stl(%d) location is wrong\n", __func__, __LINE__, module_id);
        return;
    }
    if (diag_stl->stl_status[module_id].stl_register == (uint8_t)NoRegistered) {
        osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
        osal_pr_err("[%s, %d]module_id: %d stl isn't registered\n", __func__, __LINE__, module_id);
        return;
    }
    if (osal_list_empty(&diag_stl->stl_status[module_id].errcode_list)) {
        osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        osal_pr_debug("[%s, %d]module_id: %d stl doesn't configurate error code definition\n", __func__, __LINE__, module_id);
        return;
    }
    /* Traverse all error codes in this module */
    diag_traverse_module_error_result(module_id, &selfcheck_error_cnt, &clear_fail_cnt);
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    /* Show stl selfcheck result */
    diag_selfcheck_result_show(module_id, selfcheck_error_cnt, clear_fail_cnt);
    /* Reconfig errcode level */
    diag_reconfig_errcode_level(module_id);
    /* Set STL run phase */
    diag_set_stl_phase(module_id, (uint8_t)NO_SELFCHECK_PHASE);
    return;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_fusa_run_selfcheck(const struct diag_fusa_register *register_info)
{
    struct diag_cb_info cb_info;
    int32_t ret;

    if (NULL == register_info->selfcheck_cb) {
        osal_pr_warn("[%s, %d](warn):module: %d selfcheck_cb is NULL\n", __func__, __LINE__, register_info->module_id);
        return;
    }

    osal_pr_info("[%s, %d]module: %d begin selfcheck\n", __func__, __LINE__, register_info->module_id);
    cb_info.module_id = register_info->module_id;
    cb_info.err_source_id = 0;
    cb_info.fchm_err.fchm_err_code = 0xFFFF;
    cb_info.fchm_err.fchm_id = 0xFFFF;
    cb_info.fchm_err.fchm_fault_sequence = 0xFFFF;
    cb_info.data = 0;
    ret = register_info->selfcheck_cb(register_info->data, &cb_info);
    if (ret) {
        osal_pr_err("[%s, %d]module: %d selfcheck_cb failed\n", __func__, __LINE__, register_info->module_id);
    } else {
        osal_pr_info("[%s, %d]module: %d end selfcheck_cb\n", __func__, __LINE__, register_info->module_id);
    }
    return;
}

int32_t diag_fusa_func_register(const struct diag_fusa_register *register_info)
{
    int32_t ret;

    if (DIAG_DRIVER_INIT_OK != diag_driver_init || NULL == g_diag_info) {
        osal_pr_err("[%s, %d]diag_driver_init is not OK\n", __func__, __LINE__);
        return DIAG_RESOURCE_NO_READY;
    }
    ret = diag_register_arg_check(register_info);
    if (ret) {
        return ret;
    }
    ret = diag_set_stl_location(register_info->module_id, (int8_t)KERNEL_SPACE_STL);
    if (ret) {
        return ret;
    }
    /* whether the module has been resigsterd */
    ret = diag_check_module_register(register_info);
    if (ret == DIAG_REPEAT_REGISTER) {
        return ret;
    }
    ret = diag_register_module_to_list(register_info);
    if (ret) {
        return ret;
    }

#if defined __QNX__
    /* The process that has been restarted will no longer perform self-check */
    if (register_info->module_id != (uint16_t)ModuleId_Bpu0 &&
                register_info->module_id != (uint16_t)ModuleId_Bpu1 &&
                register_info->module_id != (uint16_t)ModuleId_Bpu2) {
        if (diag_stl->stl_status[register_info->module_id].stl_register == (uint8_t)NoRegistered) {
            /* Record the registered module */
            diag_register_record_stl(register_info->module_id);
            diag_set_stl_phase(register_info->module_id, (uint8_t)NO_SELFCHECK_PHASE);
            return DIAG_SUCC;
        }
    }
#endif
    /* Record the registered module */
    diag_register_record_stl(register_info->module_id);
    osal_pr_info("[%s, %d]###module: %d registered succ! ###\n", __func__, __LINE__, register_info->module_id);
    /* Set STL selfcheck phase */
    diag_set_stl_phase(register_info->module_id, (uint8_t)SELFCHECK_PHASE);
    /* Begin selfcheck */
    diag_fusa_run_selfcheck(register_info);
    /* Wait time, J6E = 10ms, J6P = 0ms */
    osal_msleep(g_stl_selfcheck_time);
    /* Check self inspection results */
    diag_kernelsapce_selfcheck_result(register_info->module_id);
    return DIAG_SUCC;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_fusa_func_register);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_fusa_register_u(const struct diag_fusa_register *fusa_register)
{
    int32_t ret;

    ret = diag_fusa_func_register(fusa_register);
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_fusa_register_u);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_fusa_func_unregister(uint16_t module_id)
{
    struct diag_module *module_t = NULL;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    if (module_id == (uint16_t)0 || module_id >= (uint16_t)ModuleDiag_KernelMax) {
        osal_pr_err("[%s, %d]invalid moduleid = %d\n", __func__, __LINE__, module_id);
        return DIAG_EINVAL;
    }
    osal_pr_warn("module: %d, will be unregistered\n", module_id);
    (void)diag_clear_stl_errcnt(module_id);
    osal_mutex_lock(&g_diag_info->module_list_mutex);
    osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(module_t, &g_diag_info->module_list, list) {
        if (module_t->module_id != module_id) {
            continue;
        }
        osal_list_del(&module_t->list);
        module_t->module_register_status = (uint8_t)STL_REGISTER_FAIL;
        diag_stl->stl_status[module_id].stl_location = (int8_t)UNKNOWN_SPACE_STL;
        osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
        osal_mutex_unlock(&g_diag_info->module_list_mutex);
        osal_kfree(module_t);
        diag_register_unrecord_stl(module_id);
        osal_pr_info("[%s,%d]module_id = %d has be unregisted successfully\n",
            __func__, __LINE__, module_id);
        return DIAG_SUCC;
    }
    osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
    osal_mutex_unlock(&g_diag_info->module_list_mutex);
    osal_pr_warn("[%s,%d]module_id = %d unregisted repeatedly\n", __func__, __LINE__, module_id);
    return DIAG_UNREGISTER_FAIL;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_fusa_func_unregister);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_fusa_unregister_u(uint16_t module_id)
{
    int32_t ret;

    ret = diag_fusa_func_unregister(module_id);
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_fusa_unregister_u);

static int32_t diag_check_mcu_version(void)
{
    osal_pr_info("[%s,%d]diag check mcore software version success\n", __func__, __LINE__);
    return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_lock_init(void)
{
    osal_list_head_init(&g_diag_info->module_list);
    osal_list_head_init(&g_diag_info->ncf_prio_list);
    osal_list_head_init(&g_diag_info->ncf_prio_clear_list);
    osal_list_head_init(&g_diag_info->cf_prio_list);
    osal_list_head_init(&g_diag_info->cf_event_list);
    osal_list_head_init(&g_diag_info->ncf_empty_list);
    osal_list_head_init(&g_diag_info->cf_empty_list);
    osal_list_head_init(&hb_uio_list);
    osal_mutex_init(&g_diag_info->netlink_mutex);
    osal_mutex_init(&g_diag_info->module_list_mutex);
    osal_raw_spin_init(&g_diag_info->ncf_spinlock);
    osal_raw_spin_init(&g_diag_info->cf_spinlock);
    osal_raw_spin_init(&g_diag_info->cf_event_spinlock);
    osal_raw_spin_init(&g_diag_info->ncf_empty_spinlock);
    osal_raw_spin_init(&g_diag_info->cf_empty_spinlock);
    osal_raw_spin_init(&g_diag_info->module_list_spinlock);
    osal_raw_spin_init(&g_diag_info->diag_upgrade_spinlock);
}

#ifdef __linux__
static int32_t diag_polling_case_thread(void *arg)
{
    while(!kthread_should_stop()) {
        if (g_period_permit.all_period_permit == (uint32_t)TURN_ON_STL_PERIOD_CHECK) {
            diag_execute_polling_case();
        }
        msleep(g_period_permit.period_time);
    }
    return -1;
}

static int32_t diag_polling_check_service_init(void)
{
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    g_period_permit.period_time = (uint32_t)DIAG_DEFAULT_PERIOD_CHECK_TIME;
    g_diag_info->polling_case_thread = kthread_run(diag_polling_case_thread, NULL,
        "diag_polling_case_thread");
    if (IS_ERR(g_diag_info->polling_case_thread)) {
        pr_err("[%s,%d]diag_polling_check_service_init fail：%ld\n", __func__, __LINE__,
            PTR_ERR(g_diag_info->polling_case_thread));
        return -1;
    }
    pr_info("[%s,%d]diag_polling_check_service_init succ\n", __func__, __LINE__);
    return 0;
}

static void diag_polling_check_service_deinit(void)
{
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    if (g_diag_info->polling_case_thread != NULL) {
        kthread_stop(g_diag_info->polling_case_thread);
        g_diag_info->polling_case_thread = NULL;
    }
    pr_warn("[%s,%d]diag polling check end\n", __func__, __LINE__);
    return;
}

#ifdef CONFIG_PREEMPT_RT
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t diag_rt_handle_thread_init(void)
{
    atomic_set(&g_diag_info->ncf_handle_cnt, 0);
    atomic_set(&g_diag_info->cf_handle_cnt, 0);
    atomic_set(&g_diag_info->eventfd_handle_cnt, 0);
    if (g_diag_info->ncf_event_handle_thread == NULL) {
        g_diag_info->ncf_event_handle_thread = kthread_run(diag_ncf_handler_thread, NULL,
            "diag_ncf_handler_thread");
        if (IS_ERR(g_diag_info->ncf_event_handle_thread)) {
            pr_err("[%s,%d]ncf_handle_thread init fail：%ld\n", __func__, __LINE__,
                PTR_ERR(g_diag_info->ncf_event_handle_thread));
            return -18;
        }
    }
    if (g_diag_info->cf_event_handle_thread == NULL) {
        g_diag_info->cf_event_handle_thread = kthread_run(diag_cf_handler_thread, NULL,
            "diag_cf_handler_thread");
        if (IS_ERR(g_diag_info->cf_event_handle_thread)) {
            pr_err("[%s,%d]cf_handler_thread init fail：%ld\n", __func__, __LINE__,
                PTR_ERR(g_diag_info->cf_event_handle_thread));
            return -19;
        }
    }
    g_diag_info->eventfd_handle_thread = kthread_run(eventfd_handler_thread, NULL,
        "eventfd_handler_thread");
    if (IS_ERR(g_diag_info->eventfd_handle_thread)) {
        pr_err("[%s,%d]eventfd_handle_thread init fail：%ld\n", __func__, __LINE__,
            PTR_ERR(g_diag_info->eventfd_handle_thread));
        return -20;
    }
    return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void diag_rt_handle_thread_deinit(void)
{
    swake_up_one(&g_diag_info->ncf_swait_queue);
    swake_up_one(&g_diag_info->cf_swait_queue);
    swake_up_one(&g_diag_info->eventfd_swait_queue);
    atomic_set(&g_diag_info->ncf_handle_cnt, -100);
    atomic_set(&g_diag_info->cf_handle_cnt, -100);
    atomic_set(&g_diag_info->eventfd_handle_cnt, 0);
    if (g_diag_info->cf_event_handle_thread != NULL) {
        kthread_stop(g_diag_info->cf_event_handle_thread);
        g_diag_info->cf_event_handle_thread = NULL;
    }

    if (g_diag_info->ncf_event_handle_thread != NULL) {
        kthread_stop(g_diag_info->ncf_event_handle_thread);
        g_diag_info->ncf_event_handle_thread = NULL;
    }

    if (g_diag_info->eventfd_handle_thread != NULL) {
        kthread_stop(g_diag_info->eventfd_handle_thread);
        g_diag_info->eventfd_handle_thread = NULL;
    }
}
#endif /* CONFIG_PREEMPT_RT */


static void diag_shutdown(struct platform_device *pdev)
{
    return;
}

#endif /* Linux */

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t diag_event_resource_init(void)
{
    int32_t i;

    /* allocate 2000 module_event node and add to empty list */
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    g_diag_info->ncf_module_event = (struct diag_module_event *)osal_kmalloc((size_t)(sizeof(struct diag_module_event) *
        EVENT_NCF_ELEMENT_ALL), (int32_t)OSAL_KMALLOC_KERNEL);
    if (g_diag_info->ncf_module_event == NULL) {
        osal_pr_err("ncf event element allocate fail\n");
        return -1;
    }
    for (i = 0; i < EVENT_NCF_ELEMENT_ALL; i++) {
        osal_list_add_tail(&g_diag_info->ncf_module_event[i].list, &g_diag_info->ncf_empty_list);
    }
    /* allocate 50 CF_module_event node and add to CF_empty list */
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    g_diag_info->cf_module_event = (struct diag_module_event *)osal_kmalloc(sizeof(struct diag_module_event) *
        EVENT_CF_ELEMENT_ALL, (int32_t)OSAL_KMALLOC_KERNEL);
    if (g_diag_info->cf_module_event == NULL) {
        osal_pr_err("cf event element allocate fail\n");
        return -2;
    }
    for (i = 0; i < EVENT_CF_ELEMENT_ALL; i++) {
        osal_list_add_tail(&g_diag_info->cf_module_event[i].list, &g_diag_info->cf_empty_list);
    }
    osal_pr_info("[%s, %d]diag_event_resource_init success!\n", __func__, __LINE__);
    return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_event_resource_deinit(void)
{
    if (NULL != g_diag_info->ncf_module_event) {
        osal_kfree(g_diag_info->ncf_module_event);
        g_diag_info->ncf_module_event = NULL;
    }
    if (NULL != g_diag_info->cf_module_event) {
        osal_kfree(g_diag_info->cf_module_event);
        g_diag_info->cf_module_event = NULL;
    }
}

#ifdef __linux__
static void diag_handle_resource_init(void)
{
#ifdef CONFIG_PREEMPT_RT
    if (NULL == g_diag_info) {
        return;
    }
    g_diag_info->ncf_event_handle_thread = NULL;
    g_diag_info->cf_event_handle_thread = NULL;
    init_swait_queue_head(&g_diag_info->cf_swait_queue);
    init_swait_queue_head(&g_diag_info->ncf_swait_queue);
    init_swait_queue_head(&g_diag_info->eventfd_swait_queue);
    (void)diag_rt_handle_thread_init();
#else
    INIT_WORK(&g_diag_info->diag_work, diag_ncf_work_handler);
    INIT_WORK(&g_diag_info->debug_diag_work, diag_cf_work_handler);
#endif
    pr_info("[%s, %d]diag_handle_resource_init success!\n", __func__, __LINE__);
}
#endif /* Linux */

static void diag_handle_resource_deinit(void)
{
#ifdef CONFIG_PREEMPT_RT
    diag_rt_handle_thread_deinit();
#endif
}

static int32_t diag_kfifo_fchm_init(void)
{
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    kfifo_buffer = osal_kmalloc(FCHM_INFO_ELEMENT_ALL * sizeof(struct diag_fchm_info), (int32_t)OSAL_KMALLOC_KERNEL);
    if (kfifo_buffer == NULL) {
        osal_pr_err("kfifo_buffer allocate fail\n");
        return -1;
    }
    /* Initialize storage fchm data kfifo */
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    //coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
    osal_fifo_init(&fchm_kfifo, kfifo_buffer, FCHM_INFO_ELEMENT_ALL * sizeof(struct diag_fchm_info));
    osal_pr_info("[%s, %d]diag_kfifo_fchm_init success!\n", __func__, __LINE__);
    return 0;
}

static void diag_kfifo_fchm_deinit(void)
{
    if (NULL != kfifo_buffer) {
        osal_kfree(kfifo_buffer);
        kfifo_buffer = NULL;
    }
}

static int32_t diag_communication_init(void)
{
    /* mailbox ipc initialize */
    diag_event_ipc_init();
    osal_pr_info("diag_communication_init successfully\n");
    return 0;
}

static void diag_communication_deinit(void)
{
    diag_event_ipc_deinit();
}

static void diag_stl_info_stat_init(uint16_t module_id)
{
    struct error_info_record *module_error;
    uint16_t moduleid;
    uint16_t fchm_id;
    uint16_t max_err;
    uint16_t err;

    /* init list of all_module  */
    osal_list_head_init(&diag_stl->stl_status[module_id].errcode_list);
    /* By default, stl is in the selfcheck phase */
    diag_stl->stl_status[module_id].module_run_phase = (uint8_t)SELFCHECK_PHASE;
    diag_stl->stl_status[module_id].stl_location = (int8_t)UNKNOWN_SPACE_STL;
    diag_stl->stl_status[module_id].error_cnt = 0;
    for (fchm_id = 1; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
        max_err = diag_get_max_errorcod(fchm_id);
        for (err = 1; err <= max_err; err++) {
            moduleid = diag_get_moduleid_by_errcode(fchm_id, err);
            if (module_id != moduleid) {
                continue;
            }
            /* get a node from error_empty_list */
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            if (!osal_list_empty(&diag_stl->error_empty_list)) {
                //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
                //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
                //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
                module_error = osal_list_first_entry(&diag_stl->error_empty_list, struct error_info_record, list);
                osal_list_del(&module_error->list);
            } else {
                osal_pr_err("[%s, %d]diag_stl->error_empty_list is empty.\n", __func__, __LINE__);
                continue;
            }
            /* Fill in node information and then insert the linked list of module */
            module_error->fchm_id = fchm_id;
            module_error->fchm_err_code = err;
            module_error->if_selfcheck = diag_get_selfcheck_by_errcode(fchm_id, err);
            module_error->errcode_level = diag_get_level_by_errcode(fchm_id, err);
            osal_list_add_tail(&module_error->list, &diag_stl->stl_status[module_id].errcode_list);
            diag_stl->stl_status[moduleid].error_cnt++;
        }
    }
}

/*
 * @Description: Initialize error messages for all modules
 * #return: no return
 */
static void diag_stl_info_init(void)
{
    uint16_t module_id;
    int16_t i;

    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    diag_stl = (struct diag_record_stl *)osal_kmalloc((size_t)sizeof(struct diag_record_stl), (int32_t)OSAL_KMALLOC_KERNEL);
    if (diag_stl == NULL) {
        osal_pr_err("[%s, %d]diag_stl allocate fail\n", __func__, __LINE__);
        return;
    }
    osal_list_head_init(&diag_stl->error_empty_list);
    osal_raw_spin_init(&diag_stl->stl_info_spinlock);
    /* allocate 4000 error node and add to error_empty list */
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    diag_stl->error = (struct error_info_record *)osal_kmalloc((size_t)sizeof(struct error_info_record) *
        (size_t)ERROR_ELEMENT_ALL, (int32_t)OSAL_KMALLOC_KERNEL);
    if (diag_stl->error == NULL) {
        osal_pr_err("[%s, %d]diag_stl.error element allocate fail\n", __func__, __LINE__);
        osal_kfree(diag_stl);
        diag_stl = NULL;
        return;
    }
    for (i = 0; i < ERROR_ELEMENT_ALL; i++) {
        osal_list_add_tail(&diag_stl->error[i].list, &diag_stl->error_empty_list);
    }
    /* stl info init */

    for (module_id = 1; module_id < (uint16_t)ModuleDiag_KernelMax; module_id++) {
        diag_stl_info_stat_init(module_id);
        (void)diag_clear_stl_errcnt(module_id);
    }
    osal_pr_info("[%s, %d]diag_stl_info_init success!\n", __func__, __LINE__);
}

static void diag_stl_del_list(osal_list_head_t *err_list)
{
    struct error_info_record *pos;
    struct error_info_record *next;

    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry_safe(pos, next, err_list, list) {
        osal_list_del(&pos->list);
        pos = NULL;
    }
}

static void diag_stl_info_deinit(void)
{
    uint16_t id;

    for (id = 1; id < (uint16_t)ModuleDiag_KernelMax; id++) {
        diag_stl_del_list(&diag_stl->stl_status[id].errcode_list);
    }
    diag_stl_del_list(&diag_stl->error_empty_list);
    osal_kfree(diag_stl);
    diag_stl = NULL;
}

int32_t diag_clear_stl_errcnt(uint16_t module_id)
{
    struct error_info_record *pos;
    struct error_info_record *next;
    uint64_t flags;
    int32_t ret = 0;

    if (module_id >= (uint16_t)ModuleId_Max || module_id == (uint16_t)0) {
        return -1;
    }

    osal_raw_spin_lock_irqsave(&diag_stl->stl_info_spinlock, &flags);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry_safe(pos, next, &diag_stl->stl_status[module_id].errcode_list, list) {
        ret = diag_clear_ncf_errcode_count(pos->fchm_id, pos->fchm_err_code);
    }
    osal_raw_spin_unlock_irqrestore(&diag_stl->stl_info_spinlock, &flags);
    return ret;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_clear_stl_errcnt);

static int32_t diag_resource_init(void)
{
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    g_diag_info = (struct diag *)osal_kmalloc(sizeof(struct diag), (int32_t)OSAL_KMALLOC_KERNEL);
    if (g_diag_info == NULL) {
        osal_pr_err("[%s, %d]g_diag_info alloc failed\n", __func__, __LINE__);
        return -1;
    }
    (void)diag_lock_init();
    (void)diag_handle_resource_init();
    (void)diag_stl_info_init();
    (void)diag_communication_init();
    (void)diag_kfifo_fchm_init();
    (void)diag_event_resource_init();
    osal_pr_info("[%s, %d]diag_resource_init successfully\n", __func__, __LINE__);
    return 0;
}

static void diag_resource_deinit(void)
{
    struct diag_module *pos;
    struct diag_module *next;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    (void)diag_event_resource_deinit();
    (void)diag_communication_deinit();
    (void)diag_kfifo_fchm_deinit();
    (void)diag_stl_info_deinit();
    (void)diag_handle_resource_deinit();
    /* diag_module release */
    if (g_diag_info != NULL) {
        osal_mutex_lock(&g_diag_info->module_list_mutex);
        osal_raw_spin_lock_irqsave(&g_diag_info->module_list_spinlock, &flags);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        osal_list_for_each_entry_safe(pos, next, &g_diag_info->module_list, list) {
            osal_list_del(&pos->list);
            osal_kfree(pos);
            pos = NULL;
        }
        osal_raw_spin_unlock_irqrestore(&g_diag_info->module_list_spinlock, &flags);
        osal_mutex_unlock(&g_diag_info->module_list_mutex);
        osal_kfree(g_diag_info);
        g_diag_info = NULL;
    }
}

extern int32_t diag_start_ipc_send(void);

static int32_t diag_driver_res_init(void)
{
    int32_t ret;

    ret = diag_resource_init();
    if (ret != 0) {
        osal_pr_err("[%s,%d]diag_resource_init fail! ret=%d\n", __func__, __LINE__, ret);
        return ret;
    }
    ret = diag_polling_check_service_init();
    if (ret != 0) {
        osal_pr_err("[%s,%d]polling_check_service_init fail! ret=%d\n", __func__, __LINE__, ret);
    }
    diag_driver_init = DIAG_DRIVER_INIT_OK;
    (void)diag_start_ipc_send();
    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void diag_driver_res_deinit(void)
{
    diag_driver_init = DIAG_DRIVER_INIT_NOT_OK;
    diag_polling_check_service_deinit();
    diag_resource_deinit();
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t diag_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    int32_t ret;

    (void)diag_report_probe_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_BEGIN);
    ret = diag_check_mcu_version();
    if (ret != 0) {
        panic("version check: mcu software version check fail!\n");
    }
    ret = of_property_read_u32(dev->of_node, "ipc-cf-instance", &g_diag_cf_instance);
    ret = of_property_read_u32(dev->of_node, "ipc-ncf-instance", &g_diag_ncf_instance);
    //coverity[misra_c_2012_rule_11_9_violation:SUPPRESS], ## violation reason SYSSW_V_11.9_01
    if (of_get_property(pdev->dev.of_node, "stl_selfcheck_time", NULL)) {
        ret = of_property_read_u32(dev->of_node, "stl_selfcheck_time", &g_stl_selfcheck_time);
    }
    ret = diag_driver_res_init();
    if (ret != 0) {
        osal_pr_err("[%s,%d]diag_driver_res_init fail! ret=%d\n", __func__, __LINE__, ret);
        return ret;
    }
    (void)diag_report_probe_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_END);
    osal_pr_info("[%s,%d]diag driver init successfully!\n", __func__, __LINE__);
    return 0;
}

#ifdef __linux__
static int32_t  diag_remove(struct platform_device *pdev)
{
    (void)diag_report_remove_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_BEGIN);
    diag_driver_res_deinit();
    (void)diag_report_remove_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_END);
    pr_info("[%s,%d]diag driver remove successfully!\n", __func__, __LINE__);
    return 0;
}

static int32_t diag_suspend(struct device *dev)
{
    diag_polling_check_service_deinit();
    diag_rt_handle_thread_deinit();
    //diag_driver_res_deinit();
    pr_info("diag_suspend successfully!\n");
    return 0;
}

static int32_t diag_resume(struct device *dev)
{
    int32_t ret = 0;

    ret = diag_rt_handle_thread_init();
    if (ret != 0) {
        pr_err("[%s,%d]polling_check_service_init fail! ret=%d\n", __func__, __LINE__, ret);
    }
    ret = diag_polling_check_service_init();
    if (ret != 0) {
        pr_err("[%s,%d]polling_check_service_init fail! ret=%d\n", __func__, __LINE__, ret);
    }
    if (ret == 0)
        pr_info("diag_resume successfully\n");
    return ret;
}

static const struct of_device_id of_match[] = {
    { .compatible = "hobot,diag", },
    { /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, of_match);
static const struct dev_pm_ops diag_pm_ops = {
    .suspend           = diag_suspend,
    .resume            = diag_resume,
};

static struct platform_driver diag_driver = {
    .driver = {
        .name        = "diag",
        .of_match_table    = of_match,
        .pm = &diag_pm_ops,
    },

    .shutdown         = diag_shutdown,
    .probe            = diag_probe,
    .remove           = diag_remove,
};

static int __init diag_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&diag_driver);
    if (ret !=0) {
        osal_pr_err("diag platform_driver_register failed: %d\n", ret);
    }
    /* monitor the moduleid at the hobot_diag_id.h */
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS] ## violation reason SYSSW_V_8.6_01
    BUILD_BUG_ON(ModuleId_Max != DIAG_CHECK_MODULE_MAX_ID);
    return ret;
}

static void __exit diag_exit(void)
{
    platform_driver_unregister(&diag_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
arch_initcall(diag_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(diag_exit);
MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");
#endif /* end of linux */
