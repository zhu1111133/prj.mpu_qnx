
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
#include "hobot_diag.h"
#include "diag_qnx.h"
#include <regmap.h>
#else
#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/ioctl.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/fs.h>
#include <linux/poll.h>
#include <linux/eventpoll.h>
#include <linux/kthread.h>
#include <linux/delay.h>
#include <linux/time.h>
#include <linux/param.h>
#include <linux/random.h>
#include <linux/pwm.h>
#include <linux/kfifo.h>
#include <linux/eventfd.h>
#include <linux/fdtable.h>
#include <linux/rcupdate.h>
#include <linux/file.h>
#include <linux/rcupdate.h>
#include <linux/nospec.h>
#include <linux/hobot_diag.h>
#include <syscon/syscon-tee.h>
#endif

#include "diag_dev.h"
#include "diag.h"
#include "../fchm/l2_fchm_driver.h"
#include "../fchm/l1_fchm_driver.h"
#include "diag_error_table.h"

static osal_mutex_t diag_dev_ioctl_mutex;
#if defined(__linux__)
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
struct eventfd_ctx *efd_ctx = NULL;        //...and finally to eventfd context
#endif

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint16_t g_stl_run[ModuleDiag_KernelMax];
static osal_list_head_t reject_result_list;
static osal_list_head_t reject_empty_list;
static osal_spinlock_t reject_spinlock;
static int8_t inject_record_flag[ModuleId_Max];

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
struct regmap *inject_map;

#ifdef  __linux__
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void diag_eventfd_plus_one(void)
{
    static uint64_t plus_cnt;
    int32_t ret;

    if (efd_ctx == NULL) {
        plus_cnt++;
        return;
    }

    if (plus_cnt > (uint64_t)0) {
        plus_cnt++;
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        ret = eventfd_signal(efd_ctx, plus_cnt);
        if (ret < 0) {
            pr_err("[%s:%d]eventfd_signal failed:ret=%d\n", __func__, __LINE__, ret);
            return;
        }
        //pr_err("[%s:%d]eventfd_signal + %d\n", __func__, __LINE__, plus_cnt);
        plus_cnt = 0;
        return;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ret = eventfd_signal(efd_ctx, (uint64_t)1);
    if (ret < 0) {
        pr_err("[%s:%d]eventfd_signal failed:ret=%d\n", __func__, __LINE__, ret);
        return;
    }
    pr_debug("[%s:%d]eventfd_signal + 1!\n", __func__, __LINE__);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(diag_eventfd_plus_one);

static struct class  *g_diag_dev_class;
#endif /* Linux */
static int32_t diag_app_ready;

#ifdef __linux__
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static inline struct file *__fcheck_files(struct files_struct *files, unsigned int fd)
{
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
    //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
    struct fdtable *fdt = rcu_dereference_raw(files->fdt);
    //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
    if (fd < fdt->max_fds) {
        //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
        //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
        fd = array_index_nospec(fd, fdt->max_fds);
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        //coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
        //coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
        return rcu_dereference_raw(fdt->fd[fd]);
    }
    return NULL;
}
#endif
/*
 * diag driver or diag app is ready?
 * 1:ready, 0:not
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t diag_is_ready(void)
{
    if (diag_app_ready == 0) {
        return -1;
    }
    return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static const uint8_t *diag_dev_get_partion_name(uint32_t partion_id)
{
    const uint8_t *partion_name = NULL;

    switch (partion_id) {
    case (uint32_t)ACORE_VM0:
        partion_name = "ACORE_VM0";
        break;
    case (uint32_t)ACORE_VM1:
        partion_name = "ACORE_VM1";
        break;
    case (uint32_t)ACORE_VM2:
        partion_name = "ACORE_VM2";
        break;
    case (uint32_t)ACORE_VM3:
        partion_name = "ACORE_VM3";
        break;
    case (uint32_t)ACORE_VM4:
        partion_name = "ACORE_VM4";
        break;
    case (uint32_t)ACORE_VM5:
        partion_name = "ACORE_VM5";
        break;
    case (uint32_t)ACORE_VM6:
        partion_name = "ACORE_VM6";
        break;
    case (uint32_t)ACORE_VM7:
        partion_name = "ACORE_VM7";
        break;
    case (uint32_t)RCORE_VM0:
        partion_name = "RCORE_VM0";
        break;
    case (uint32_t)RCORE_VM1:
        partion_name = "RCORE_VM1";
        break;
    case (uint32_t)RCORE_VM2:
        partion_name = "RCORE_VM2";
        break;
    case (uint32_t)RCORE_VM3:
        partion_name = "RCORE_VM3";
        break;
    case (uint32_t)RCORE_VM4:
        partion_name = "RCORE_VM4";
        break;
    case (uint32_t)RCORE_VM5:
        partion_name = "RCORE_VM5";
        break;
    case (uint32_t)RCORE_VM6:
        partion_name = "RCORE_VM6";
        break;
    case (uint32_t)RCORE_VM7:
        partion_name = "RCORE_VM7";
        break;
    default:
        partion_name = NULL;
    }
    return partion_name;
}

static int32_t diag_dev_open(struct inode *inode_t, struct file *file_t)
{
    return 0;
}
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t fchm_code_detect_switch(uint16_t fchm_id, uint16_t fchm_err_code, int8_t on_off_flag);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t fchm_code_get_enable(uint16_t fchm_id, uint16_t fchm_err_code);

#ifdef __linux__
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t hobot_uio_unlock(uint16_t module_id);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t hobot_uio_lock(uint16_t module_id);
#endif

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_CALLS:SUPPRESS], ## violation reason SYSSW_V_HIS_CALLS_01
static long diag_dev_ioctl(struct file *file_t, uint32_t cmd, unsigned long arg)
{
    int32_t ret = 0;
    int8_t ret_val = -1;
    uint8_t op;
#ifdef __linux__
    struct stl_service_info stl_ser_info;
    //coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
    //coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
    int32_t pid_t;
    struct task_struct *userspace_task = NULL; //...to userspace program's task struct
    struct file *efd_file = NULL;              //...to eventfd's file struct
    uint32_t eventfd;
    struct diag_fchm_info to_user_fchm_info = {0};
    struct stl_uio_lock uio_info_t;
#endif
    struct errcode_info *err_info;
    int32_t log_sitch = 0;
    int32_t debug_sitch = 0;
    int32_t send_sitch = 0;
    struct error_info_record *module_error;
    struct error_info_record *next;
    struct fchm_info fchm_info_t;
    struct core_fchm_info core_info;
//    struct stl_location_set stl_loc;
    struct register_result_g stl_register_result;
    struct stl_permit_info stl_permit;
    struct stl_inject_info stl_inject;
    struct switch_fchm_info stl_switch;
    struct diag_record_stl *record_info;
    uint16_t module_id = 0;
    struct diaglib_period_permit period_permit = {0};
    uint16_t source_id = 0;
    uint16_t err_bit = 0;
    uint16_t fchm_id = 0;
    uint16_t fchm_err_code = 0;
    struct ncf_count cnt;
    struct stl_inject_result inject_result;
    uint32_t ncf_cnt;
    uint32_t partion_id;
    uint32_t level;
    uint32_t if_selfcheck_t;
    const uint8_t *partion_name;
    int8_t location;
    uint32_t i = 0;
    struct diag_user_msg user_event;
    struct inject_fusa_fg inj_fusa_fg;
    uint64_t flags;
    int32_t code_enable;

#ifdef __QNX__
    if (cmd == (uint32_t)IOCS_SET_PERIOD_PERMIT) {
        ret = diag_qnx_handle_set_permit_ops(arg);
        return ret;
    }
#endif 

    osal_mutex_lock(&diag_dev_ioctl_mutex);
    switch (cmd) {
#ifdef __linux__
    case IOCS_GET_FCHM_INFO:
        ret = diag_out_fchm_kfifo(&to_user_fchm_info);
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        diag_debug_info("diag dev: get fchm info:module_id:%d, magic1_id:%d, magic2_id:%d\n",
            to_user_fchm_info.module_id, to_user_fchm_info.fchm_id, to_user_fchm_info.fchm_err_code);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &to_user_fchm_info, sizeof(struct diag_fchm_info))) {
            ret = -EINVAL;
            osal_pr_err("diag dev: IOCS_GET_FCHM_INFO_OK copy to user error\n");
            break;
        }
        break;
#endif
    case IOCS_USER_EVENT_INFO:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&user_event, (void __user *)arg, sizeof(struct diag_user_msg))) {
            osal_pr_err("diag dev: IOCS_USER_EVENT_INFO copy from user error\n");
            ret = -EINVAL;
            break;
        }
        //diag_debug_info("diag dev: recv user event module_Id:%d, event_id:%d, fchm_err_code:%d, event_level:%d\n",
        //    user_event.module_id, user_event.event_id, user_event.fchm_err_code, user_event.event_level);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        if ((uint16_t)0xFFFF != user_event.fchm_err_code) {
            fchm_info_t.fchm_id = user_event.fchm_id;
            fchm_info_t.fchm_err_code = user_event.fchm_err_code;
            fchm_info_t.fchm_fault_sequence = user_event.fchm_fault_sequence;
            //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
            ret = diag_send_event_hardware_payload(user_event.module_id, user_event.event_id,
                user_event.event_level, user_event.event_status, &fchm_info_t, user_event.payload);
            break;
        }
        //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
        ret = diag_send_event_software_payload(user_event.module_id, user_event.event_id, user_event.event_level, user_event.event_status, user_event.payload);
        break;

    case IOCS_GET_REGISTER_RESULT:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_register_result, (void __user *)arg, sizeof(struct register_result_g))) {
            osal_pr_err("diag dev: IOCS_SET_STL_LOC copy from user error\n");
            ret = -EINVAL;
            break;
        }
        location = diag_get_stl_location(stl_register_result.module_id);
        if (location == (int8_t)USER_SPACE_STL || location == (int8_t)KERNEL_SPACE_STL) {
            stl_register_result.register_result = (int16_t)1;
            osal_pr_info("[Register INFO] module_id:%d has been registered!\n", stl_register_result.module_id);
        } else {
            stl_register_result.register_result = (int16_t)0;
            osal_pr_info("[Register INFO] module_id:%d has't been registered!\n", stl_register_result.module_id);
        }
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &stl_register_result, sizeof(struct register_result_g))) {
            osal_pr_err("diag dev: IOCS_GET_PERMIT_INFO copy to user error\n");
            ret = -ERANGE;
            break;
        }
        break;

    case IOCS_PRINT_SWITCH:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&log_sitch, (void __user *)arg, sizeof(int32_t))) {
            osal_pr_err("[INJECT] IOCS_LOG_SWITCH copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (log_sitch == 1)
            diag_log_open_switch();
        if (log_sitch == 2)
            diag_log_close_switch();
        break;

    case IOCS_DEBUG_SWITCH:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&debug_sitch, (void __user *)arg, sizeof(int32_t))) {
            osal_pr_err("[DEBBUG] IOCS_LOG_SWITCH copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (debug_sitch == 1)
            diag_send_open_debug_switch();
        if (debug_sitch == 2)
            diag_send_close_debug_switch();
        break;

    case IOCS_SEND_SWITCH:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&send_sitch, (void __user *)arg, sizeof(int32_t))) {
            osal_pr_err("[INJECT] IOCS_LOG_SWITCH copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (send_sitch == 1)
            diag_send_open_switch();
        if (send_sitch == 2)
            diag_send_close_switch();
        break;

    case IOCS_INJECT_ERR_INFO:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_inject, (void __user *)arg, sizeof(struct stl_inject_info))) {
            osal_pr_err("[INJECT] IOCS_INJECT_ERR_INFO copy from user error\n");
            ret = -EINVAL;
            break;
        }
        module_id = stl_inject.module_id;
        source_id = stl_inject.source_id;
        fchm_id = stl_inject.fchm_id;
        fchm_err_code = stl_inject.fchm_err_code;
        err_bit = stl_inject.err_bit;

        //coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01    
        if ((uint8_t)SELFCHECK_PHASE == diag_get_stl_phase(module_id)) {
            osal_pr_err("INJECT Failed! module_id %d is still under selfcheck\n", module_id);
            ret = -EINVAL;
            break;
        }

        osal_pr_info("[INJECT] module_id(%d), magic1_id(%d) , magic2_id(%d) begin inject fault!\n", module_id, fchm_id, fchm_err_code);
        ret = diag_driver_inject_cb(module_id, fchm_id, fchm_err_code, source_id, err_bit);
        if (ret != 0) {
            osal_pr_err("[INJECT] module_id(%d), magic1_id(%d) , magic2_id(%d) inject error failed!\n", module_id, fchm_id, fchm_err_code);
            ret = -EINVAL;
        }
        break;

    case IOCS_GET_PERMIT_INFO:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_permit, (void __user *)arg, sizeof(struct stl_permit_info))) {
            osal_pr_err("diag dev: IOCS_GET_PERMIT_INFO copy from user error\n");
            ret = -EINVAL;
            break;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        stl_permit.permit = diag_get_stl_permit(stl_permit.module_id);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &stl_permit, sizeof(struct stl_permit_info))) {
            osal_pr_err("diag dev: IOCS_GET_PERMIT_INFO copy to user error\n");
            ret = -EINVAL;
            break;
        }
        break;
        
    case IOCS_SET_INJECT_FLAG:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&inj_fusa_fg, (void __user *)arg, sizeof(struct inject_fusa_fg))) {
            osal_pr_err("[INCJET_FALG] IOCS_SET_INJECT_FLAG copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (inj_fusa_fg.module_id >= (uint16_t)ModuleId_Max) {
            osal_pr_err("[INCJET_FALG] wrong moduleid:%d\n", inj_fusa_fg.module_id);
            break;
        }
        osal_spin_lock_irqsave(&reject_spinlock, &flags);
        inject_record_flag[inj_fusa_fg.module_id] = inj_fusa_fg.get_inject_flag;
        osal_spin_unlock_irqrestore(&reject_spinlock, &flags);
        osal_pr_info("[INCJET_FALG] set moduleid:%d inject-flag to %d\n",
            inj_fusa_fg.module_id,
            inj_fusa_fg.get_inject_flag);
        break;

    case IOCS_NCF_COUNT_INFO:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&cnt, (void __user *)arg, sizeof(struct ncf_count))) {
            osal_pr_err("[COUNT] IOCS_NCF_COUNT_INFO copy from user error\n");
            ret = -EINVAL;
            break;
        }
        ncf_cnt = diag_get_ncf_errcode_count(cnt.fchm_id, cnt.fchm_err_code);
        cnt.ncf_cnt = ncf_cnt;
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &cnt, sizeof(struct ncf_count))) {
            osal_pr_err("[COUNT] IOCS_GET_PERMIT_INFO copy to user error\n");
            ret = -EINVAL;
            break;
        }
        osal_pr_info("[COUNT] the intrrupt count of (%d, %d) is %d!\n", cnt.fchm_id, cnt.fchm_err_code, ncf_cnt);
        break;

    case IOCS_GET_INJECT_RESULT:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&inject_result, (void __user *)arg, sizeof(struct stl_inject_result))) {
            osal_pr_err("[INJECT_RESULT] IOCS_GET_INJECT_RESULT copy from user error\n");
            ret = -EINVAL;
            break;
        }
        ret_val = diag_get_inject_result(inject_result.module_id, inject_result.event_id, inject_result.event_status,
                                     inject_result.event_level, inject_result.fchm_id, inject_result.fchm_err_code);
        inject_result.result = ret_val;
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &inject_result, sizeof(struct stl_inject_result))) {
            osal_pr_err("[INJECT_RESULT] IOCS_GET_INJECT_RESULT copy to user error\n");
            ret = -EINVAL;
            break;
        }
        break;

    case IOCS_DIAGDRIVER_STA:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&op, (void __user *)arg, sizeof(uint8_t))) {
            osal_pr_err("diag dev: IOCS_DIAG_STATUS copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (op == (uint8_t)DIAGDRIVER_STOPWORK) {
            diag_app_ready = 0;
        } else if (op == (uint8_t)DIAGDRIVER_STARTWORK) {
            diag_app_ready = 1;
        } else { /* to do */}
        break;

    case IOCS_GET_STL_RUN:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_permit, (void __user *)arg, sizeof(struct stl_permit_info))) {
            osal_pr_err("diag dev: IOCS_GET_STL_RUN copy from user error\n");
            ret = -EINVAL;
            break;
        }
        osal_pr_info("diag dev: IOCS_GET_STL_RUN copy from user\n");

        module_id = stl_permit.module_id;
        if (module_id == (uint16_t)0 || module_id >= (uint16_t)ModuleDiag_KernelMax) {
            osal_pr_err("diag dev: IOCS_GET_STL_RUN wrong moduleid:%d\n", module_id);
            ret = -EINVAL;
            break;
        }
        stl_permit.permit = g_stl_run[module_id];
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &stl_permit, sizeof(struct stl_permit_info))) {
            osal_pr_err("diag dev: IOCS_GET_STL_RUN copy to user error\n");
            ret = -EINVAL;
            break;
        }
        break;

    case IOCS_INFORM_CHECK_STL_RESULT:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
            osal_pr_err("diag dev: IOCS_INFORM_CHECK_STL_RESULT copy from user error\n");
            ret = -EINVAL;
            break;
        }
        (void)diag_check_selfcheck_result(module_id);
        break;

    case IOCS_UIO_LOCK:
#ifdef __linux__
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (copy_from_user(&uio_info_t, (void __user *)arg, sizeof(struct stl_uio_lock))) {
            osal_pr_err("diag dev: IOCS_UIO_LOCK copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (uio_info_t.lock_flag != (uint16_t)UIO_LOCK && uio_info_t.lock_flag != (uint16_t)UIO_UNLOCK) {
            osal_pr_err("diag dev: IOCS_UIO_LOCK wrong lock_flag:%d\n", uio_info_t.lock_flag);
            ret = -EINVAL;
            break;
        }
        if (uio_info_t.lock_flag == (uint16_t)UIO_LOCK) {
            hobot_uio_lock(uio_info_t.module_id);
            break;
        }
        if (uio_info_t.lock_flag == (uint16_t)UIO_UNLOCK) {
            hobot_uio_unlock(uio_info_t.module_id);
            break;
        }
#endif
        break;
    case IOCS_ERRCODE_SWITCH:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_switch, (void __user *)arg, sizeof(struct switch_fchm_info))) {
            osal_pr_err("diag dev: IOCS_ERRCODE_SWITCH copy from user error\n");
            ret = -EINVAL;
            break;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        (void)fchm_code_detect_switch(stl_switch.fchm_id, stl_switch.fchm_err_code, (int8_t)stl_switch.switch_flag);
        break;
    case IOCS_CLEAR_ERRCODE_SWITCH:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_switch, (void __user *)arg, sizeof(struct switch_fchm_info))) {
            osal_pr_err("diag dev: IOCS_ERRCODE_SWITCH copy from user error\n");
            ret = -EINVAL;
            break;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        ret = diag_fchm_detect_storm_judge(stl_switch.fchm_id, stl_switch.fchm_err_code, (int8_t)stl_switch.switch_flag);
        break;

    case IOCS_ERRCODE_ANS_CORE:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&core_info, (void __user *)arg, sizeof(struct core_fchm_info))) {
            osal_pr_err("diag dev: IOCS_ERRCODE_ANS_CORE copy from user error\n");
            ret = -EINVAL;
            break;
        }

        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        (void)fchm_code_set_answer_core(core_info.fchm_id, core_info.fchm_err_code, (int8_t)core_info.core);
        break;

    case IOCS_DYNAMIC_FCHM_FUNC:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&fchm_id, (void __user *)arg, sizeof(uint16_t))) {
            osal_pr_err("diag dev: IOCS_DYNAMIC_FCHM_FUNC copy from user error\n");
            ret = -EINVAL;
            break;
        }
        break;

#ifdef __linux__
    case IOCS_REPORT_APP_READY_OK:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&stl_ser_info, (void __user *)arg, sizeof(struct stl_service_info))) {
            osal_pr_err("diag dev: IOCS_DIAG_STATUS copy from user error\n");
            ret = -EINVAL;
            break;
        }

        pid_t = stl_ser_info.pidd;
        eventfd = stl_ser_info.eventfd;
        osal_pr_info("diag dev: stl service pid:%d, eventfd:%u\n", pid_t, eventfd);
        rcu_read_lock();
        userspace_task = pid_task(find_vpid(pid_t), PIDTYPE_PID);
        efd_file = __fcheck_files(userspace_task->files, eventfd);
        rcu_read_unlock();
        efd_ctx = eventfd_ctx_fileget(efd_file);
        break;

    case IOCS_SET_PERIOD_PERMIT:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (copy_from_user(&period_permit, (void __user *)arg, sizeof(struct diaglib_period_permit))) {
            osal_pr_err("diag dev: IOCS_SET_PERIOD_PERMIT copy from user error\n");
            ret = -EINVAL;
            break;
        }
        diag_set_stl_period(&period_permit);
        osal_pr_warn("diag dev: %s stl period check func!\n", ((period_permit.all_period_permit == (uint32_t)1)? "Open":"Close"));
        break;
#endif /* end of linux */

    case IOCS_GET_PERIOD_PERMIT:
#ifdef __QNX__
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&period_permit, (void __user *)arg, sizeof(struct diaglib_period_permit))) {
            osal_pr_err("diag dev: IOCS_SET_PERIOD_PERMIT copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if ((period_permit.module_id != 0U) && (period_permit.flag == STL_PERIOD_WAKEUP)) {
            diag_wake_up_period_notify(period_permit.module_id);
        }
#endif
        period_permit.all_period_permit = TURN_OFF_STL_PERIOD_CHECK;
        period_permit.period_time = DIAG_DEFAULT_PERIOD_CHECK_TIME;
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        period_permit.module_id = (uint16_t)ModuleId_AcoreDiag0;
        period_permit.module_permit = TURN_OFF_STL_PERIOD_CHECK;
        diag_get_stl_period(&period_permit);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_to_app((void __user *)arg, &period_permit, sizeof(struct diaglib_period_permit))) {
            osal_pr_err("diag dev: IOCS_GET_PERIOD_PERMIT copy to user error\n");
            ret = -EINVAL;
            break;
        }
        // osal_pr_warn("diag dev: get period info, all_period_time:%d, all_permit:%d\n", period_permit.period_time, period_permit.all_period_permit);
        break;

    case IOCS_STL_MODULEID_FUNC:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
            osal_pr_err("diag dev: IOCS_STL_MODULEID_FUNC copy from user error\n");
            ret = -EINVAL;
            break;
        }
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        (void)diag_set_stl_location(module_id, (int8_t)USER_SPACE_STL);
        break;

    case IOCS_GET_MODULE_ERR_INFO:
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
        if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
            osal_pr_err("diag dev: IOCS_GET_MODULE_ERR_INFO copy from user error\n");
            ret = -EINVAL;
            break;
        }
        if (module_id == (uint16_t)0 || module_id >= (uint16_t)ModuleDiag_KernelMax) {
            osal_pr_err("diag dev: IOCS_GET_STL_RUN wrong moduleid:%d\n", module_id);
            ret = -EINVAL;
            break;
        }
        record_info = diag_get_record_stl();
        if (record_info->stl_status[module_id].error_cnt == (uint8_t)0) {
            osal_pr_err("diag dev: IOCS_GET_MODULE_ERR_INFO, please check! module_id(%d) dosn't config fchm code\n", module_id);
            break;
        }
        location = diag_get_stl_location(module_id);
        osal_pr_info("# j6 fusa info Details:\n"
                "# Module_id: %d\n"
                "# Fchm_err_total_num: %d\n"
                "# Stl_location: %s\n"
                "%3s %6s %10s %10s %8s %13s %12s %15s %10s\n",
                module_id, record_info->stl_status[module_id].error_cnt,
                ((location == (int8_t)USER_SPACE_STL) ? "User space stl" : "Kernel space stl"),
                "NO.", "FchmId", "FchmErrCode", "IntNum", "VM", "Level", "Selfcheck" , "fusa-irq-storm" , "enable");
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        osal_list_for_each_entry_safe(module_error, next, &record_info->stl_status[module_id].errcode_list, list) {
            ncf_cnt = diag_get_ncf_errcode_count(module_error->fchm_id, module_error->fchm_err_code);
            partion_id = diag_get_partion_id_by_errcode(module_error->fchm_id, module_error->fchm_err_code);
            level = diag_get_level_by_errcode(module_error->fchm_id, module_error->fchm_err_code);
            if_selfcheck_t = diag_get_selfcheck_by_errcode(module_error->fchm_id, module_error->fchm_err_code);
            partion_name = diag_dev_get_partion_name(partion_id);
            err_info = diag_get_info_by_errcode(module_error->fchm_id, module_error->fchm_err_code);
            if (err_info == NULL) {
                osal_pr_err("[%s, %d] code_enable NULL\n", __func__, __LINE__);
                break;
            }
            code_enable = fchm_code_get_enable(module_error->fchm_id, module_error->fchm_err_code);
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            osal_pr_info("%3d %6d %8d %10u %12s %10s %12s %15d %10d\n", i, module_error->fchm_id, module_error->fchm_err_code,
                ncf_cnt, partion_name, ((level == (uint32_t)NCF_LEVEL) ? "NCF" : "CF"), ((if_selfcheck_t == (uint32_t)N) ? "N" : "Y"),
                (err_info->fusa_mask_cnt - 1), code_enable);
            i++;
        }
        break;
#ifdef __QNX__
    case IOCS_GET_STL_RESTRAT_STATUS: {
        ret = diag_qnx_handle_get_restart_status(arg);
        break;
    }
#endif
    default:
        osal_pr_err("[%s, %d]invalid cmd ops\n", __func__, __LINE__);
        ret = -EINVAL;
    }
    osal_mutex_unlock(&diag_dev_ioctl_mutex);
    return ret;
}

static int32_t diag_dev_close(struct inode *inode_t, struct file *file_t)
{
    return 0;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
const struct file_operations diag_dev_fops = {
    .owner             =    THIS_MODULE,
    .open              =    diag_dev_open,
    .release           =    diag_dev_close,
    .unlocked_ioctl    =    diag_dev_ioctl,
    .compat_ioctl      =    diag_dev_ioctl,
};

#ifdef __linux__
static int32_t diag_dev_major;
static struct cdev diag_dev_cdev;
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
void diag_inject_result_init(void)
{
    struct inject_result_record *result_record;
    int32_t i;

    osal_mutex_init(&diag_dev_ioctl_mutex);
    osal_list_head_init(&reject_result_list);
    osal_list_head_init(&reject_empty_list);
    osal_spin_init(&reject_spinlock);
#define REJECT_RESULT_ALL    5000
    // For NCF
    //coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
    result_record = (struct inject_result_record *)osal_kmalloc((size_t)sizeof(struct inject_result_record) *
        (size_t)REJECT_RESULT_ALL, (int32_t)OSAL_KMALLOC_KERNEL);
    if (result_record == NULL) {
        osal_pr_err("[%s, %d]inject_result_record osal_kmalloc failed\n", __func__, __LINE__);
        result_record = NULL;
        return;
    }
    for (i = 0; i < REJECT_RESULT_ALL; i++) {
        osal_list_add_tail(&result_record[i].list, &reject_empty_list);
    }
}

int32_t diag_add_inject_result(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t event_level, uint16_t fchm_id, uint16_t fchm_err_code)
{
    struct inject_result_record *result_record;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;

    diag_debug_info("[%s, %d] add inject result, %d-%d-%d-%d (%d, %d)\n", __func__, __LINE__,
        module_id, event_id, event_level, event_status, fchm_id, fchm_err_code);
    if (module_id >= (uint16_t)ModuleId_Max)
        return 0;
    osal_spin_lock_irqsave(&reject_spinlock, &flags);
    if (inject_record_flag[module_id] == (int8_t)0 || event_level == (uint8_t)CF_LEVEL) {
        osal_spin_unlock_irqrestore(&reject_spinlock, &flags);
        return 0;
    }
    if (event_status == (uint8_t)EventStaSuccess)
        inject_record_flag[module_id] = (int8_t)0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (!osal_list_empty(&reject_empty_list)) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        result_record = osal_list_first_entry(&reject_empty_list, struct inject_result_record, list);
        osal_list_del(&result_record->list);
    } else {
        osal_spin_unlock_irqrestore(&reject_spinlock, &flags);
        diag_debug_info("[%s, %d]reject_empty_list is empty.\n", __func__, __LINE__);
        return -1;
    }
    result_record->module_id = module_id;
    result_record->event_id = event_id;
    result_record->event_level = event_level;
    result_record->event_status = event_status;
    result_record->fchm_id = fchm_id;
    result_record->fchm_err_code = fchm_err_code;
    osal_list_add_tail(&result_record->list, &reject_result_list);
    osal_spin_unlock_irqrestore(&reject_spinlock, &flags);
    return 0;
}


//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int8_t diag_get_inject_result(uint16_t module_id, uint16_t event_id, uint8_t event_status, uint8_t event_level, uint16_t fchm_id, uint16_t fchm_err_code)
{
    struct inject_result_record *result_record;
    struct inject_result_record *next;
    struct CfInjectInfo_1 cf_info_1;
    struct CfInjectInfo_2 cf_info_2;
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
    uint64_t flags;
    int32_t ret;

    if (event_level == (uint8_t)NCF_LEVEL) {
        osal_spin_lock_irqsave(&reject_spinlock, &flags);
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        osal_list_for_each_entry_safe(result_record, next, &reject_result_list, list) {
            if (result_record->module_id == module_id && result_record->event_id == event_id &&
                result_record->event_level == event_level && result_record->event_status == event_status &&
                result_record->fchm_id == fchm_id && result_record->fchm_err_code == fchm_err_code) {
                osal_list_del(&result_record->list);
                osal_list_add_tail(&result_record->list, &reject_empty_list);
                osal_spin_unlock_irqrestore(&reject_spinlock, &flags);
                diag_debug_info("[%s, %d]get ncf inject succ, %d-%d-%d-%d (%d, %d)\n", __func__, __LINE__,
                    module_id, event_id, event_level, event_status, fchm_id, fchm_err_code);
                return 0;
            }
        }
        osal_spin_unlock_irqrestore(&reject_spinlock, &flags);
        diag_debug_info("[%s, %d]get ncf inject failed, %d-%d-%d-%d (%d, %d)\n", __func__, __LINE__,
            module_id, event_id, event_level, event_status, fchm_id, fchm_err_code);
    } else if (event_level == (uint8_t)CF_LEVEL) { // CF check cf_time_1
        ret = regmap_read(inject_map, 0x0, (unsigned int *)&cf_info_1);
        if (cf_info_1.FchmId != fchm_id || cf_info_1.ErrCode != fchm_err_code) {
            diag_debug_info("[%s, %d]get cf fchm_code, get (%d, %d), true (%d, %d)\n", __func__, __LINE__,
                cf_info_1.FchmId, cf_info_1.ErrCode, fchm_id, fchm_err_code);
            return -2;
        }
        ret = regmap_read(inject_map, 0xc, (unsigned int *)&cf_info_1);
        ret = regmap_read(inject_map, 0x10, (unsigned int *)&cf_info_2);
        if (cf_info_1.FchmId != fchm_id || cf_info_1.ErrCode != fchm_err_code ||
                cf_info_1.ModuleId != module_id || cf_info_2.EventId != event_id) {
            diag_debug_info("[%s, %d]get cf module/event, get (%d, %d), true (%d, %d), get moduleid:%d,true moduleid:%d, get eventid；%d, true eventid:%d, event_status:%d\n", __func__, __LINE__,
                cf_info_1.FchmId, cf_info_1.ErrCode, fchm_id, fchm_err_code, cf_info_1.ModuleId, module_id, cf_info_2.EventId, event_id, event_status);
            return -3;
        }
        /* After the read operation is completed, clear the SRAM values
         * to prevent retrieving the values injected by the previous command.
        */
        if (event_status == (uint8_t)EventStaSuccess) {
            regmap_write(inject_map, 0xc, 0);
            regmap_write(inject_map, 0x10, 0);
        }
        return 0;
    } else {
        osal_pr_err("[%s, %d] illegal event_status %d", __func__, __LINE__, event_status);
    }
    return -1;
}


#ifdef __linux__
static int32_t diag_dev_res_init(void)
{
    struct cdev  *p_cdev = &diag_dev_cdev;
    struct device *g_diag_dev;
    int32_t diag_dev_ver[2] = {1, 1};
    int32_t ret;
    dev_t devno = 0;

    diag_inject_result_init();
    diag_dev_major = 0;
    ret = alloc_chrdev_region(&devno, 0, 1, "diag dev");
    if (ret) {
        osal_pr_err("Error %d while alloc chrdev diag dev", ret);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto alloc_chrdev_error;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    diag_dev_major = MAJOR(devno);
    cdev_init(p_cdev, &diag_dev_fops);
    p_cdev->owner = THIS_MODULE;
    ret = cdev_add(p_cdev, devno, 1);
    if (0 != ret) {
        osal_pr_err("Error %d while adding example diag cdev", ret);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto cdev_add_error;
    }
    g_diag_dev_class = class_create(THIS_MODULE, "diag_dev");
    if (IS_ERR(g_diag_dev_class)) {
        osal_pr_err("[%s:%d] class_create error\n", __func__, __LINE__);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        ret = PTR_ERR(g_diag_dev_class);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto class_create_error;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    g_diag_dev = device_create(g_diag_dev_class, NULL, MKDEV(diag_dev_major, 0), NULL, "diag_dev");
    if (IS_ERR(g_diag_dev)) {
        osal_pr_err("[%s] device create error\n", __func__);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        ret = PTR_ERR(g_diag_dev);
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        goto device_create_error;
    }
    osal_pr_info("diag dev [ver:%d.%d] init done\n", diag_dev_ver[0], diag_dev_ver[1]);
    return 0;

device_create_error:
    class_destroy(g_diag_dev_class);
class_create_error:
    cdev_del(&diag_dev_cdev);
cdev_add_error:
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    unregister_chrdev_region(MKDEV(diag_dev_major, 0), 1);
alloc_chrdev_error:
    return ret;
}
#endif

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t diag_dev_probe(struct platform_device *pdev) 
{
    struct device *dev = &pdev->dev;
    struct device_node *np;
    int32_t ret;

    np = of_find_node_by_name(dev->of_node, "stl_tee_regmap");
    if (np == NULL) {
        osal_pr_err("[diag_dev_probe] of_find_node_by_name failed\n");
        return -ENODEV;
    }
    inject_map = syscon_tee_node_to_regmap(np);
    //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
    if (IS_ERR(inject_map)){
        osal_pr_err("[diag_dev_probe] syscon_tee_node_to_regmap failed\n");
        //coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
        return (int32_t)PTR_ERR(inject_map);
    }
    ret = diag_dev_res_init();
    if (0 != ret) {
        osal_pr_err("diag_dev_res_init failed,ret:%d", ret);
        return ret;
    }
    return 0;
}

#ifdef __linux__
static void diag_dev_release(void)
{
    osal_pr_info("diag dev exit\n");
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    device_destroy(g_diag_dev_class, MKDEV(diag_dev_major, 0));
    class_destroy(g_diag_dev_class);
    cdev_del(&diag_dev_cdev);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    unregister_chrdev_region(MKDEV(diag_dev_major, 0), 1);
}

static int32_t diag_dev_remove(struct platform_device *pdev)
{
    diag_dev_release();
    return 0;
}

static int32_t diag_dev_suspend(struct device *dev)
{
    osal_pr_info("diag_dev_suspend successfully\n");
    return 0;
}

static int32_t diag_dev_resume(struct device *dev)
{
    osal_pr_info("diag_dev_resume successfully\n");
    return 0;
}

static const struct of_device_id of_dev_match[] = {
    { .compatible = "hobot,diag_dev" },
    { /* sentinel */ }
};
static const struct dev_pm_ops diag_dev_pm_ops = {
    .suspend           = diag_dev_suspend,
    .resume            = diag_dev_resume,
};

static struct platform_driver diag_dev_driver = {
    .driver = {
        .name        = "diag_dev",
        .of_match_table    = of_dev_match,
        .pm = &diag_dev_pm_ops,
    },
    .probe           = diag_dev_probe,
    .remove          = diag_dev_remove,
};

static int32_t __init diag_dev_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&diag_dev_driver);
    if (ret !=0) {
        osal_pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }
    return ret;
}

static void __exit diag_dev_exit(void)
{
    platform_driver_unregister(&diag_dev_driver);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_init(diag_dev_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(diag_dev_exit);
MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
#endif
