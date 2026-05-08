/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: jiahua.zhang<jiahua.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include "diag_dev.h"

#include <devctl.h>

#include <sys/iofunc.h>
#include <sys/resmgr.h>

#include "hobot_diag.h"
#include "diag.h"
#include "l2_fchm_driver.h"
#include <regmap.h>

static osal_waitqueue_t stl_wait_selfcheck[ModuleId_Max];
static osal_atomic_t stl_selfcheck_signal[ModuleId_Max];
static osal_waitqueue_t stl_wait_periodic_notify[ModuleId_Max];
static osal_atomic_t stl_wait_periodic_signal[ModuleId_Max];
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
static osal_waitqueue_t stl_poll;
static osal_atomic_t stl_poll_signal;
static osal_spinlock_t spin_ops_info_list;
/* Global flag indicating whether periodic self-check shutdown is enabled in QNX.
 * When set to true, periodic selfcheck is disabled and no other operations will be responded to.
 */
static bool period_shutdown_flag;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t g_diag_cf_instance;
extern int32_t g_diag_ncf_instance;
extern int32_t diag_dev_probe(struct platform_device *pdev);
extern struct diag *g_diag_info;
extern struct diaglib_period_permit g_period_permit;

extern int32_t diag_probe(struct platform_device *pdev);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t diag_clear_stl_errcnt(uint16_t module_id);
extern void diag_driver_res_deinit(void);
extern void diag_cf_thread_handler(void);
extern const struct file_operations diag_dev_fops;
extern void diag_inject_result_init(void);

#define DIAG_RIGISTER_WAIT_TIME  1000 //ms
#define DIAG_PERIODIC_WAIT_TIME  300 //ms

#define DIAG_QNX_THREAD_SCHED_PRIORITY  70
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void memcpy_toio(volatile void __iomem *to, const void *from, long count)
{
	/* Optimize co-aligned transfers.  Everything else gets handled
	   a byte at a time. */
	/* FIXME -- align FROM.  */
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (count >= 8 && ((u64)to & 7) == ((u64)from & 7)) {
		count -= 8;
		do {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			__raw_writeq(*(const u64 *)from, to);
			count -= 8;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			to += 8;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			from += 8;
		} while (count >= 0);
		count += 8;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (count >= 4 && ((u64)to & 3) == ((u64)from & 3)) {
		count -= 4;
		do {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			__raw_writel(*(const u32 *)from, to);
			count -= 4;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			to += 4;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			from += 4;
		} while (count >= 0);
		count += 4;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (count >= 2 && ((u64)to & 1) == ((u64)from & 1)) {
		count -= 2;
		do {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
			__raw_writew(*(const u16 *)from, to);
			count -= 2;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			to += 2;
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
			from += 2;
		} while (count >= 0);
		count += 2;
	}

	while (count > 0) {
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
		__raw_writeb(*(const u8 *) from, to);
		count--;
		to++;
		from++;
	}
	mb();
}

struct hobot_diag_dev_os {
	char name[32];
	struct qnx_cdev diag_cdev;
};
static struct hobot_diag_dev_os osdiag;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hobot_diag_dev_os osdiagdev;

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t diag_qnx_handle_get_restart_status(unsigned long arg) {
    int32_t ret = 0;
    struct get_stl_restart_status stl_restart;
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    if (osal_copy_from_app(&stl_restart, (void __user *)arg, sizeof(struct get_stl_restart_status))) {
        osal_pr_err("diag dev: IOCS_GET_MODULE_ERR_INFO copy from user error\n");
        ret = -EINVAL;
        return ret;
    }
    if (stl_restart.module_id == (uint16_t)0 || stl_restart.module_id >= (uint16_t)ModuleDiag_KernelMax) {
        osal_pr_err("diag dev: IOCS_GET_STL_RESTRAT_STATUS wrong moduleid:%d\n", stl_restart.module_id);
        ret = -EINVAL;
        return ret;
    }
    stl_restart.status = diag_get_stl_phase(stl_restart.module_id);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    if (osal_copy_to_app((void __user *)arg, &stl_restart, sizeof(struct get_stl_restart_status))) {
        osal_pr_err("diag dev: IOCS_GET_PERIOD_PERMIT copy to user error\n");
        ret = -EINVAL;
        return ret;
    }

    return ret;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t diag_qnx_pm_close_period(void) {
    int32_t ret = 0;
    struct diaglib_period_permit period_permit = {0};
    period_permit.all_period_permit = TURN_OFF_STL_PERIOD_CHECK;
    period_permit.period_time = 0;
    diag_set_stl_period(&period_permit);
    diag_notify_stl_period_info();
    ret = diag_set_stl_service_period(&period_permit);
    return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_qnx_handle_set_permit_ops(unsigned long arg) {
    int32_t ret = 0;
    struct diaglib_period_permit period_permit = {0};
    ktime_t ns;
    int64_t ms;

    ns = ktime_get_boottime();
    ms = ktime_to_ms(ns);
    osal_pr_info("diag dev: Set stl period check func start![%lld s, %lld ms]\n",
                ms / 1000,
                ms % 1000);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_02
    if (osal_copy_from_app(&period_permit, (void __user *)arg, sizeof(struct diaglib_period_permit))) {
        osal_pr_err("diag dev: IOCS_SET_PERIOD_PERMIT copy from user error\n");
        ret = -EINVAL;
        return ret;
    }

    if (period_shutdown_flag) {
        osal_pr_info("diag dev: Ready to shutdown\n");
        return ret;
    }
    if (period_permit.all_period_permit == SHUTDOWN_STL_PERIOD_FLAG) {
        period_shutdown_flag = true;
        period_permit.all_period_permit = TURN_OFF_STL_PERIOD_CHECK;
    }

    diag_set_stl_period(&period_permit);
    diag_notify_stl_period_info();
    diag_set_stl_service_period(&period_permit);
    ns = ktime_get_boottime();
    ms = ktime_to_ms(ns);
    osal_pr_info("diag dev: %s stl period check func done![%lld s, %lld ms]\n",
                (period_permit.all_period_permit == (uint32_t)1)? "Open":"Close",
                ms / 1000,
                ms % 1000);
    return ret;
}

void diag_handle_resource_init(void)
{
    if (NULL == g_diag_info) {
        return;
    }
    osal_waitqueue_init(&g_diag_info->cf_swait_queue);
    osal_waitqueue_init(&g_diag_info->ncf_swait_queue);
    (void)diag_rt_handle_thread_init();

    osal_pr_info("[%s, %d]diag_handle_resource_init success!\n", __func__, __LINE__);
}


int32_t diag_polling_check_service_init(void)
{
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    g_period_permit.period_time = (uint32_t)DIAG_DEFAULT_PERIOD_CHECK_TIME;

    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
void diag_polling_check_service_deinit(void) {
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    g_period_permit.period_time = (uint32_t)DIAG_DEFAULT_PERIOD_CHECK_TIME;
    diag_notify_stl_period_info();
    return;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void diag_notify_stl_period_info(void)
{
    struct diag_module *diag_module_t = NULL;
    struct diag_cb_info error;
    int32_t ret = -1;

    error.fchm_err.fchm_err_code = (uint16_t)0;
    error.fchm_err.fchm_id = (uint16_t)0;

    osal_mutex_lock(&g_diag_info->module_list_mutex);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    osal_list_for_each_entry(diag_module_t, &g_diag_info->module_list, list) {
        if (diag_module_t->periodic_check == NULL) {
            continue;
        }
        error.module_id = diag_module_t->module_id;
        if (diag_get_stl_phase(error.module_id) == (uint8_t)SELFCHECK_PHASE) {
            continue;
        }
        iofunc_attr_unlock(&osdiagdev.diag_cdev.iofunc_attr);

        ret = diag_module_t->periodic_check(diag_module_t->data, &error);
        if(ret != 0) {
            diag_debug_info("module_id [%d] periodic_check failed\n", diag_module_t->module_id);
        }
        iofunc_attr_lock(&osdiagdev.diag_cdev.iofunc_attr);
    }
    osal_mutex_unlock(&g_diag_info->module_list_mutex);
    return;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t diag_set_stl_service_period(struct diaglib_period_permit *period_permit) {
    struct diaglib_period_permit permit = {0};
    int32_t fd = 0;
    int32_t ret_r;

    permit.all_period_permit = period_permit->all_period_permit;

    if (period_permit->period_time != 0U)
        permit.period_time = period_permit->period_time;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/stl_service", O_RDWR)) < 0) {
        osal_pr_err("[%s, %d] open STL_SERVICE_FILE faild\n", __func__, __LINE__);
        return DIAG_EINVAL;
    }

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret_r = osal_ioctl(fd, IOCS_SET_PERIODIC_INFO, &permit, sizeof(struct diaglib_period_permit));
    if (ret_r != 0) {
        osal_pr_err("[%s, %d] osal_ioctl STL_SERVICE_FILE faild, return %d, fd = %d\n", __func__, __LINE__, ret_r, fd);
        close(fd);
        return ret_r;
    }
    close(fd);
    return DIAG_SUCC;
}

static int32_t diag_ipc_open(struct inode *inode_t, struct file *file_t)
{
    struct diag_qnx_file_private *file_data = NULL;
    struct diag_qnx_stl_callback *stl_callback = NULL;
    if (file_t->private_data == NULL) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
        file_data = (struct diag_qnx_file_private *)osal_kzalloc(sizeof(struct diag_qnx_file_private), OSAL_KMALLOC_ATOMIC);
        if (file_data == NULL) {
            osal_pr_err("[%s, %d]diag_module allocate fail\n", __func__, __LINE__);
            return -EAGAIN;
        }
        stl_callback =  &file_data->stl_callback;
        osal_list_head_init(&file_data->module_id_list);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3.03
        IOFUNC_NOTIFY_INIT(stl_callback->notify);
        osal_list_head_init(&stl_callback->ops_info_list);
        file_t->private_data = file_data;
    }
    return 0;
}

static int32_t diag_ipc_close(struct inode *inode_t, struct file *file_t)
{
    struct diag_qnx_module_list *pos;
    struct diag_qnx_module_list *next;
    if (file_t->private_data != NULL) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
        struct diag_qnx_file_private *file_data = (struct diag_qnx_file_private *)file_t->private_data;
        osal_list_head_t *module_list = &file_data->module_id_list;
        // struct diag_qnx_module_list *module_register_id = NULL;
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4.03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        osal_list_for_each_entry_safe(pos, next, module_list, list) {
            diag_fusa_func_unregister(pos->module_id);
            osal_list_del(&pos->list);
            osal_kfree(pos);
        }
    }
    return 0;
}

static void fusa_qnx_ops_callback(void *data, struct diag_cb_info* cb_info, int32_t ops) {
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    struct diag_qnx_stl_callback *stl_callback = (struct diag_qnx_stl_callback *)data;
    struct diag_qnx_stl_register *stl_register = NULL;
    osal_list_head_t *ops_info_list = &stl_callback->ops_info_list;
    uint64_t flag = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    stl_register = (struct diag_qnx_stl_register *)osal_kzalloc(sizeof(struct diag_qnx_stl_register), OSAL_KMALLOC_ATOMIC);
    if (stl_register == NULL) {
        osal_pr_err("[%s, %d]stl_register allocate failed\n", __func__, __LINE__);
        return;
    }
    stl_register->cb_info.data = cb_info->data;
    stl_register->cb_info.err_source_id = cb_info->err_source_id;
    stl_register->cb_info.fchm_err = cb_info->fchm_err;
    stl_register->cb_info.module_id = cb_info->module_id;
    stl_register->ops = ops;
    stl_callback->stl_register = stl_register;

    osal_spin_lock_irqsave(&spin_ops_info_list, &flag);
    osal_list_add_tail(&stl_register->list, ops_info_list);
    osal_spin_unlock_irqrestore(&spin_ops_info_list, &flag);

    iofunc_attr_lock(&osdiag.diag_cdev.iofunc_attr);
    iofunc_notify_trigger(stl_callback->notify, 1, IOFUNC_NOTIFY_INPUT);
    iofunc_attr_unlock(&osdiag.diag_cdev.iofunc_attr);
    return;
}

static int32_t fusa_qnx_stl_handler_cb(void *data, struct diag_cb_info* cb_info) {
    fusa_qnx_ops_callback(data, cb_info, FUSA_HANDLER_CB);
    return DIAG_SUCC;
}

static int32_t fusa_qnx_stl_inject_cb(void *data, struct diag_cb_info* cb_info) {
    fusa_qnx_ops_callback(data, cb_info, INJECT_CB);
    return DIAG_SUCC;
}

static int32_t fusa_qnx_stl_selfcheck_cb(void *data, struct diag_cb_info* cb_info) {
    int32_t ret_r;
    uint16_t module_id = cb_info->module_id;
    int64_t remain_time;

    osal_waitqueue_init(&stl_wait_selfcheck[module_id]);
    osal_atomic_set(&stl_selfcheck_signal[module_id], 0);

    fusa_qnx_ops_callback(data, cb_info, SELFCHECK_CB);
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    remain_time = osal_wait_event_interruptible_timeout(stl_wait_selfcheck[module_id],
        (osal_atomic_read(&stl_selfcheck_signal[module_id]) == 1),
        DIAG_RIGISTER_WAIT_TIME);
    if (remain_time <= 0) {
        osal_pr_err("[%s, %d]: stl_selfcheck_cb[%d] wait timeout!\n", __func__, __LINE__, cb_info->module_id);
        ret_r = DIAG_EINVAL;
    } else {
        ret_r = DIAG_SUCC;
    }

    return ret_r;
}

static int32_t fusa_qnx_stl_clear_cb(void *data, struct diag_cb_info* cb_info) {
    fusa_qnx_ops_callback(data, cb_info, CLEAR_CB);
    return DIAG_SUCC;
}


void diag_wake_up_period_notify(uint16_t module_id) {
    osal_atomic_set(&stl_wait_periodic_signal[module_id], 1);
    osal_wake_up(&stl_wait_periodic_notify[module_id]);
    return;
}

static int32_t fusa_qnx_stl_periodic_notify(void *data, struct diag_cb_info* cb_info) {
    int32_t ret_r;
    int64_t remain_time;
    uint16_t module_id = cb_info->module_id;

    osal_waitqueue_init(&stl_wait_periodic_notify[module_id]);
    osal_atomic_set(&stl_wait_periodic_signal[module_id], 0);

    fusa_qnx_ops_callback(data, cb_info, PERIODIC_CHECK);

    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    remain_time = osal_wait_event_interruptible_timeout(stl_wait_periodic_notify[module_id],
            (osal_atomic_read(&stl_wait_periodic_signal[module_id]) == 1),
            DIAG_PERIODIC_WAIT_TIME);
    if (remain_time <= 0) {
        diag_debug_info("[%s, %d]: stl_wait_periodic_notify[%d] wait timeout!\n", __func__, __LINE__, cb_info->module_id);
        ret_r = DIAG_EINVAL;
    } else {
        ret_r = DIAG_SUCC;
    }
    return ret_r;
}

//coverity[HIS_CALLS:SUPPRESS], ## violation reason SYSSW_V_HIS_CALLS_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long diag_ipc_ioctl(struct file *file_t, uint32_t cmd, unsigned long arg)
{
    struct diag_fusa_register *register_info = NULL;
    struct func_register_qnx register_qnx = {0};
    long ret;
    int64_t wait_ret;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    struct diag_qnx_file_private *file_data = (struct diag_qnx_file_private *)file_t->private_data;
    osal_list_head_t *module_list = &file_data->module_id_list;
    struct diag_qnx_stl_callback *stl_callback = &file_data->stl_callback;
    osal_list_head_t *ops_info_list = &stl_callback->ops_info_list;
    static osal_mutex_t stl_cmd_lock = PTHREAD_MUTEX_INITIALIZER;

    if (stl_callback == NULL) {
        osal_pr_err("[%s, %d]: stl_callback NULL error!\n", __func__, __LINE__);
        return DIAG_EINVAL;
    }

    if (cmd == (uint32_t)DIAG_FUSA_FUNC_REGISTER) {
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
        if (osal_copy_from_app(&register_qnx, (void __user *)arg, sizeof(struct func_register_qnx))) {
            osal_pr_err("[%s, %d]: DIAG_FUSA_FUNC_REGISTER error\n", __func__, __LINE__);
            return DIAG_EINVAL;
        }

        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
        register_info = (struct diag_fusa_register *)osal_kzalloc((size_t)sizeof(struct diag_fusa_register), OSAL_KMALLOC_KERNEL);
        if (register_info == NULL) {
            osal_pr_warn("[%s, %d]register_info allocate failed\n", __func__, __LINE__);
            return DIAG_EINVAL;
        }

        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
        register_info->module_id = register_qnx.module_id;

        if ((register_qnx.func_null_sign & FUNC_FUSA_HANDLE_CB_BIT) != 0U) {
            register_info->fusa_handler_cb = NULL;
        } else {
            register_info->fusa_handler_cb = fusa_qnx_stl_handler_cb;
        }

        if ((register_qnx.func_null_sign & FUNC_INJECT_CB_BIT) != 0U) {
            register_info->inject_cb = NULL;
        } else {
            register_info->inject_cb = fusa_qnx_stl_inject_cb;
        }

        if ((register_qnx.func_null_sign & FUNC_SLEFCHECK_CB_BIT) != 0U) {
            register_info->selfcheck_cb = NULL;
        } else {
            register_info->selfcheck_cb = fusa_qnx_stl_selfcheck_cb;
        }

        if ((register_qnx.func_null_sign & FUNC_CLEAR_CB_BIT) != 0U) {
            register_info->clear_cb = NULL;
        } else {
            register_info->clear_cb = fusa_qnx_stl_clear_cb;
        }

        if ((register_qnx.func_null_sign & FUNC_PERIODIC_NOTIFY_BIT) != 0U) {
            register_info->periodic_check_cb = NULL;
        } else {
            register_info->periodic_check_cb = fusa_qnx_stl_periodic_notify;
        }

        register_info->data = (void *)stl_callback;

        iofunc_attr_unlock(&osdiag.diag_cdev.iofunc_attr);
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        //coverity[misra_c_2012_rule_5_3_violation:SUPPRESS], ## violation reason SYSSW_V_5.3_01
        wait_ret = osal_wait_event_interruptible_timeout(stl_poll, (osal_atomic_read(&stl_poll_signal) == 1), DIAG_RIGISTER_WAIT_TIME);
        if (wait_ret <= 0) {
            iofunc_attr_lock(&osdiag.diag_cdev.iofunc_attr);
            osal_pr_err("[%s, %d]osal_wait_event_timeout stl_poll_signal error, wait_ret = %d\n", __func__, __LINE__, wait_ret);
            osal_kfree(register_info);
            return DIAG_EINVAL;
        }
        osal_pr_info("[%s, %d]: diag_fusa_func_register module_id[%d]\n", __func__, __LINE__, register_info->module_id);
        ret = diag_fusa_func_register(register_info);
        iofunc_attr_lock(&osdiag.diag_cdev.iofunc_attr);
        if (ret == 0) {
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
            struct diag_qnx_module_list *module_register_id = (struct diag_qnx_module_list *)osal_kzalloc((size_t)sizeof(struct diag_qnx_module_list), OSAL_KMALLOC_KERNEL);
            if (module_register_id == NULL) {
                osal_pr_err("[%s, %d]module_register_id allocate failed\n", __func__, __LINE__);
                osal_kfree(register_info);
                return DIAG_EINVAL;
            }
            module_register_id->module_id = register_info->module_id;
            osal_list_add_tail(&module_register_id->list, module_list);
         }
        osal_kfree(register_info);
        return ret;
    }

    osal_mutex_lock(&stl_cmd_lock);
    switch (cmd) {
        case DIAG_WAIT_EVENT: {
            struct diag_qnx_stl_register stl_register_to;
            struct diag_qnx_stl_register *stl_register_poll;
            uint64_t flag = 0;
            memset(&stl_register_to, 0, sizeof(stl_register_to));

            if (osal_list_empty(ops_info_list)) {
                osal_pr_warn("[%s, %d]: osal_list_empty\n", __func__, __LINE__);
                ret = DIAG_RESOURCE_NO_READY;
                break;
            }
            //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
            //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
            //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
            stl_register_poll = osal_list_first_entry(ops_info_list, struct diag_qnx_stl_register, list);

            stl_register_to.cb_info = stl_register_poll->cb_info;
            stl_register_to.ops = stl_register_poll->ops;
            osal_spin_lock_irqsave(&spin_ops_info_list, &flag);
            osal_list_del(&stl_register_poll->list);
            osal_spin_unlock_irqrestore(&spin_ops_info_list, &flag);
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_to_app((void __user *)arg, &stl_register_to, sizeof(struct diag_qnx_stl_register))) {
                osal_pr_err("[%s, %d]: DIAG_WAIT_EVENT copy to user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            osal_kfree(stl_register_poll);

            ret = DIAG_SUCC;
            break;
        }
        case DIAG_SEND_EVENT_HARDWARE: {
            struct diag_event_info event;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&event, (void __user *)arg, sizeof(struct diag_event_info))) {
                osal_pr_err("[%s, %d]: DIAG_SEND_EVENT_HARDWARE copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_send_event_hardware(event.module_id, event.event_id, event.event_level, event.event_status, &event.fchm_err);
            break;
        }
        case DIAG_SEND_EVENT_HARDWARE_PLAYLOAD: {
            struct diag_event_info event;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&event, (void __user *)arg, sizeof(struct diag_event_info))) {
                osal_pr_err("[%s, %d]: DIAG_SEND_EVENT_HARDWARE_PLAYLOAD copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
			}
            ret = diag_send_event_hardware_payload(event.module_id, event.event_id, event.event_level,
                                                    event.event_status, &event.fchm_err, event.payload);
            break;
        }
        case DIAG_SEND_EVENT_SOFTWARE_PLAYLOAD: {
            struct diag_event_info event;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&event, (void __user *)arg, sizeof(struct diag_event_info))) {
                osal_pr_err("[%s, %d]: DIAG_SEND_EVENT_SOFTWARE_PLAYLOAD copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_send_event_software_payload(event.module_id, event.event_id, event.event_level, event.event_status, event.payload);
            break;
        }
        case DIAG_SEND_EVENT_SOFTWARE: {
            struct diag_event_info event;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&event, (void __user *)arg, sizeof(struct diag_event_info))) {
                osal_pr_err("[%s, %d]: DIAG_SEND_EVENT_SOFTWARE copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_send_event_software(event.module_id, event.event_id, event.event_level, event.event_status);
            break;
        }
        case DIAG_SET_STL_LOCATION: {
            struct diag_stl_location stl_location;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&stl_location, (void __user *)arg, sizeof(struct diag_stl_location))) {
                osal_pr_err("[%s, %d]: DIAG_SET_STL_LOCATION copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_set_stl_location(stl_location.module_id, stl_location.location);
            break;
        }
        case DIAG_CF_DEBUG_PORT: {
            uint16_t fchm_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&fchm_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_CF_DEBUG_PORT copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = l2_fchm_cf_debug_port(fchm_id);
            break;
        }
        case DIAG_NCF_DEBUG_PORT: {
            uint16_t fchm_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&fchm_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_NCF_DEBUG_PORT copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = l2_fchm_ncf_debug_port(fchm_id);
            break;
        }
        case DIAG_CLEAR_CF_DEBUG_PORT: {
            uint16_t fchm_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&fchm_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_CLEAR_CF_DEBUG_PORT copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = l2_fchm_clear_cf_debug_port(fchm_id);
            break;
        }
        case DIAG_CLEAR_NCF_DEBUG_PORT: {
            uint16_t fchm_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&fchm_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_CLEAR_NCF_DEBUG_PORT copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = l2_fchm_clear_ncf_debug_port(fchm_id);
            break;
        }
        case DIAG_CODE_DETECT_SWITCH: {
            struct diag_detect_switch_info detect_switch_info;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&detect_switch_info, (void __user *)arg, sizeof(struct diag_detect_switch_info))) {
                osal_pr_err("[%s, %d]: DIAG_CODE_DETECT_SWITCH copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_fchm_detect_storm_judge(detect_switch_info.fchm_info.fchm_id, detect_switch_info.fchm_info.fchm_err_code,
                                            detect_switch_info.on_off_flag);
            break;
        }
        case DIAG_REPORT_PROBE_STA: {
            struct diag_report_sta report_probe_sta;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&report_probe_sta, (void __user *)arg, sizeof(struct diag_report_sta))) {
                osal_pr_err("[%s, %d]: DIAG_REPORT_PROBE_STA copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_report_probe_sta(report_probe_sta.module_id, report_probe_sta.status);
            break;
        }
        case DIAG_REPORT_REMOVE_STA: {
            struct diag_report_sta report_remove_sta;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&report_remove_sta, (void __user *)arg, sizeof(struct diag_report_sta))) {
                osal_pr_err("[%s, %d]: DIAG_REPORT_REMOVE_STA copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_report_remove_sta(report_remove_sta.module_id, report_remove_sta.status);
            break;
        }
        case DIAG_REPORT_SUSPEND_STA: {
            struct diag_report_sta report_suspend_sta;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&report_suspend_sta, (void __user *)arg, sizeof(struct diag_report_sta))) {
                osal_pr_err("[%s, %d]: DIAG_REPORT_SUSPEND_STA copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_report_suspend_sta(report_suspend_sta.module_id, report_suspend_sta.status);
            break;
        }
        case DIAG_REPORT_RESMUE_STA: {
            struct diag_report_sta report_resume_sta;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&report_resume_sta, (void __user *)arg, sizeof(struct diag_report_sta))) {
                osal_pr_err("[%s, %d]: DIAG_REPORT_RESMUE_STA copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_report_resume_sta(report_resume_sta.module_id, report_resume_sta.status);
            break;
        }
        case DIAG_FUSA_FUNC_UNREGISTER: {
            uint16_t module_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_FUSA_FUNC_UNREGISTER copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_fusa_func_unregister(module_id);
            break;
        }
        case DIAG_REPORT_SELFCHECK_STA: {
            uint16_t module_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_REPORT_SELFCHECK_STA copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            osal_atomic_set(&stl_selfcheck_signal[module_id], 1);
            osal_wake_up(&stl_wait_selfcheck[module_id]);
            ret = DIAG_SUCC;
            break;
        }
        case DIAG_CODE_SET_ANSWER_CORE: {
            struct core_fchm_info core_info;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&core_info, (void __user *)arg, sizeof(struct core_fchm_info))) {
                osal_pr_err("[%s, %d]: DIAG_CODE_SET_ANSWER_CORE copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = fchm_code_set_answer_core(core_info.fchm_id, core_info.fchm_err_code, (int8_t)core_info.core);
            break;
        }
        case DIAG_GET_MODULEID_BY_ERRCODE: {
            struct get_moduleid_info info;
            uint16_t module_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&info, (void __user *)arg, sizeof(struct get_moduleid_info))) {
                osal_pr_err("[%s, %d]: DIAG_GET_MODULEID_BY_ERRCODE copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            module_id = diag_get_moduleid_by_errcode(info.fchm_id, info.fchm_err_code);
            if (module_id == 0U) {
                osal_pr_err("[%s, %d]: diag_get_moduleid_by_errcode failed\n", __func__, __LINE__);
            }
            ret = (long)module_id;
            break;
        }
        case DIAG_OBTAIN_EXECUTION_PERMISSIONS: {
            uint16_t module_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_OBTAIN_EXECUTION_PERMISSIONS copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_obtain_execution_permissions(module_id);
            break;
        }
        case DIAG_GET_SELFCHECK_BY_ERRCODE: {
            struct fchm_info info;
            uint8_t get_selfcheck;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&info, (void __user *)arg, sizeof(struct fchm_info))) {
                osal_pr_err("[%s, %d]: DIAG_GET_SELFCHECK_BY_ERRCODE copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            get_selfcheck = diag_get_selfcheck_by_errcode(info.fchm_id, info.fchm_err_code);
            ret = (long)get_selfcheck;
            break;
        }
        case DIAG_CLEAR_STL_ERRCNT: {
            uint16_t module_id;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&module_id, (void __user *)arg, sizeof(uint16_t))) {
                osal_pr_err("[%s, %d]: DIAG_CLEAR_STL_ERRCNT copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_clear_stl_errcnt(module_id);
            break;
        }
        case DIAG_CODE_SET_VM: {
            struct set_vm_fchm_info vm_info;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&vm_info, (void __user *)arg, sizeof(struct set_vm_fchm_info))) {
                osal_pr_err("[%s, %d]: DIAG_CODE_SET_VM copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = fchm_code_set_vm(vm_info.fchm_id, vm_info.fchm_err_code, vm_info.vm_id);
            break;
        }
        case DIAG_SEND_EVENT: {
            struct diag_event_info event;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&event, (void __user *)arg, sizeof(struct diag_event_info))) {
                osal_pr_err("[%s, %d]: DIAG_SEND_EVENT copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_send_event(event.module_id, event.event_id, event.event_status);
            break;
        }
        case DIAG_SEND_EVENT_PAYLOAD: {
            struct diag_event_info event;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_03
            if (osal_copy_from_app(&event, (void __user *)arg, sizeof(struct diag_event_info))) {
                osal_pr_err("[%s, %d]: DIAG_SEND_EVENT_PAYLOAD copy from user error\n", __func__, __LINE__);
                ret = DIAG_EINVAL;
                break;
            }
            ret = diag_send_event_payload(event.module_id, event.event_id, event.event_status, event.payload);
            break;
        }
        default:
            osal_pr_err("[%s, %d]: Invalid OPS [%d]\n", __func__, __LINE__, cmd);
            ret = DIAG_EINVAL;
	}
    osal_mutex_unlock(&stl_cmd_lock);
    return ret;
}

static __poll_t diag_ipc_poll(struct file *file_t, struct poll_table_struct *wait) {
    int32_t ret = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    resmgr_context_t *ctp = (resmgr_context_t *)wait->ctp;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    io_notify_t *msg = (io_notify_t *)wait->msg;
    uint64_t flag = 0;
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5.02
    struct diag_qnx_file_private *file_data = (struct diag_qnx_file_private *)file_t->private_data;
    struct diag_qnx_stl_callback *stl_callback = &file_data->stl_callback;
    osal_list_head_t *ops_info_list = &stl_callback->ops_info_list;
    int trig_flag = 0;

    if (osal_atomic_read(&stl_poll_signal) == 0) {
        osal_atomic_set(&stl_poll_signal, 1);
        osal_wake_up(&stl_poll);
    }

    osal_spin_lock_irqsave(&spin_ops_info_list, &flag);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if (osal_list_empty(ops_info_list) == 0) {
        trig_flag |= _NOTIFY_COND_INPUT;
    }
    osal_spin_unlock_irqrestore(&spin_ops_info_list, &flag);

    ret = iofunc_notify(ctp, msg, stl_callback->notify, trig_flag , NULL, NULL);
    if (ret != -1) {
        osal_pr_err("[%s:%d]iofunc_notify failed\n",  __func__, __LINE__);
        return (__poll_t)ret;
    }

    return (__poll_t)ret;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations diag_ipc_fops = {
    .owner             =    THIS_MODULE,
    .open              =    diag_ipc_open,
    .release           =    diag_ipc_close,
    .poll              =    diag_ipc_poll,
    .unlocked_ioctl    =    diag_ipc_ioctl,
    .compat_ioctl      =    diag_ipc_ioctl,
};

static int32_t diag_qnx_probe(struct platform_device *pdev)
{
    int32_t ret;
    ret = diag_probe(pdev);
    if (ret != 0) {
        osal_pr_err("diag_probe failed\n");
        return ret;
    }
	//coverity[cert_err33_c_violation:SUPPRESS]
    snprintf(osdiag.name, sizeof(osdiag.name), "diag_ipc");
    ret = qnx_drv_register_ops(&osdiag.diag_cdev, osdiag.name, 0, &diag_ipc_fops);
    if (ret != 0) {
        osal_pr_err("Failed Register char device %s", osdiag.name);
        return ret;
    }

    return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t diag_qnx_init(void)
{
    struct platform_device *pdev = NULL;

    osal_waitqueue_init(&stl_poll);
    osal_spin_init(&spin_ops_info_list);
    period_shutdown_flag = false;

    pdev = qnx_drv_register_device(NULL, "hobot,diag", diag_qnx_probe);
    if (pdev != NULL) {
        osal_pr_info("[%s:%d] pdev->name:%s, node_name:%s\n", __func__, __LINE__, pdev->name, pdev->dev.of_node->name);
    } else {
        osal_pr_err("Can not find hobot,diag\n");
        return -1;
    }

    return DIAG_SUCC;
}

int32_t diag_dev_res_init(void)
{
    int32_t ret;
    diag_inject_result_init();
	//coverity[cert_err33_c_violation:SUPPRESS]
    snprintf(osdiagdev.name, sizeof(osdiagdev.name), "diag_dev");

    ret = qnx_drv_register_ops(&osdiagdev.diag_cdev, osdiagdev.name, 0, &diag_dev_fops);
    if (ret != 0) {
        osal_pr_err("Failed Register char device %s", osdiagdev.name);
        return -1;
    }

    return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t diag_dev_qnx_init(void)
{
    struct platform_device *pdev = NULL;

    pdev = qnx_drv_register_device(NULL, "hobot,diag_dev", diag_dev_probe);
    if (pdev != NULL) {
        osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
    } else {
        osal_pr_err("Can not find diag_dev\n");
        return -1;
    }

    return 0;
}


#ifdef CONFIG_PREEMPT_RT

static int32_t diag_ncf_handler_thread(void *arg)
{
    struct sched_param param = { 0 };
    int32_t ret_r;

    param.sched_priority = DIAG_QNX_THREAD_SCHED_PRIORITY;
    (void)sched_setscheduler(current, SCHED_FIFO, &param);
    while(!osal_thread_should_stop(&g_diag_info->ncf_event_handle_thread)) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
        ret_r = (osal_wait_event_interruptible(g_diag_info->ncf_swait_queue,
            osal_atomic_read(&g_diag_info->ncf_handle_cnt) > 0));
        if (ret_r != 0) {
            osal_pr_err("[%s:%d]osal_wait_event_interruptible failed!\n",
                __func__, __LINE__);
            return -512;
        }
        if (osal_atomic_read(&g_diag_info->ncf_handle_cnt) > 0) {
            diag_ncf_thread_handle_and_move();
        }
        if (osal_atomic_read(&g_diag_info->ncf_handle_cnt) < 0)
            break;
    }
    osal_thread_destory(&g_diag_info->ncf_event_handle_thread);
    return 0;
}

static int32_t diag_cf_handler_thread(void *arg)
{
    struct sched_param param = { 0 };
    int32_t ret_r;
    param.sched_priority = DIAG_QNX_THREAD_SCHED_PRIORITY;
    (void)sched_setscheduler(current, SCHED_FIFO, &param);

    while(!osal_thread_should_stop(&g_diag_info->cf_event_handle_thread)) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
        //coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        ret_r = osal_wait_event_interruptible(g_diag_info->cf_swait_queue,
            osal_atomic_read(&g_diag_info->cf_handle_cnt) > 0);
        if (ret_r != 0) {
            osal_pr_err("[%s:%d]osal_wait_event_interruptible failed!\n",
                __func__, __LINE__);
            return -512;
        }
        if (osal_atomic_read(&g_diag_info->cf_handle_cnt) > 0) {
            diag_cf_thread_handler();
        }
        if (osal_atomic_read(&g_diag_info->cf_handle_cnt) < 0)
            break;
    }
    osal_thread_destory(&g_diag_info->cf_event_handle_thread);
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_rt_handle_thread_init(void)
{
    int ret;
    osal_thread_attr_t attr;
    osal_atomic_set(&g_diag_info->ncf_handle_cnt, 0);
    osal_atomic_set(&g_diag_info->cf_handle_cnt, 0);

    if (osal_thread_id(&g_diag_info->ncf_event_handle_thread) == 0U) {
        memset(&attr, 0, sizeof(attr));
        //coverity[cert_err33_c_violation:SUPPRESS]
        snprintf(attr.name, sizeof(attr.name), "ncf_handler");
        attr.stack_size = FUSA_QNX_THREAD_STACK_SIZE;
        ret = osal_thread_init(&g_diag_info->ncf_event_handle_thread, &attr, diag_ncf_handler_thread, NULL);
        if (ret < 0) {
                osal_pr_err("fusa diag create %s thread failed\n", attr.name);
                return -18;
            } else {
                ret = osal_thread_start(&g_diag_info->ncf_event_handle_thread);
                if (ret < 0) {
                    osal_pr_err("fusa diag start %s thread failed\n", attr.name);
                    return -18;
                }
        }
    }

    if (osal_thread_id(&g_diag_info->cf_event_handle_thread) == 0U) {
        memset(&attr, 0, sizeof(attr));
    	//coverity[cert_err33_c_violation:SUPPRESS]
        snprintf(attr.name, sizeof(attr.name), "cf_handler");
        attr.stack_size = FUSA_QNX_THREAD_STACK_SIZE;
        ret = osal_thread_init(&g_diag_info->cf_event_handle_thread, &attr, diag_cf_handler_thread, NULL);
        if (ret < 0) {
                osal_pr_err("fusa diag create %s thread failed\n", attr.name);
                return -19;
            } else {
                ret = osal_thread_start(&g_diag_info->cf_event_handle_thread);
                if (ret < 0) {
                    osal_pr_err("fusa diag start %s thread failed\n", attr.name);
                    return -19;
                }
        }
    }

    return 0;
}
#endif


#ifdef CONFIG_PREEMPT_RT
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void diag_rt_handle_thread_deinit(void)
{
    osal_wake_up(&g_diag_info->ncf_swait_queue);
    osal_wake_up(&g_diag_info->cf_swait_queue);

    osal_atomic_set(&g_diag_info->ncf_handle_cnt, -100);
    osal_atomic_set(&g_diag_info->cf_handle_cnt, -100);
    if (osal_thread_should_stop(&g_diag_info->cf_event_handle_thread)) {
        osal_thread_destory(&g_diag_info->cf_event_handle_thread);
    }

    if (osal_thread_should_stop(&g_diag_info->ncf_event_handle_thread)) {
        osal_thread_destory(&g_diag_info->ncf_event_handle_thread);
    }
}
#endif



//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t diag_qnx_remove(void) {
    (void)diag_report_remove_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_BEGIN);
    diag_driver_res_deinit();
    (void)diag_report_remove_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_END);
    osal_pr_info("[%s,%d]diag driver remove successfully!\n", __func__, __LINE__);
    return 0;
}
