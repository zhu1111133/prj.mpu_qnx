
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

#include "diag_dev.h"
#include "diag.h"
#include "../fchm/l2_fchm_driver.h"
#include "../fchm/l1_fchm_driver.h"
#include "diag_error_table.h"
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
struct eventfd_ctx *efd_ctx = NULL;        //...and finally to eventfd context
extern uint16_t g_stl_run[ModuleDiag_KernelMax];

static int32_t diag_dev_major;
static struct cdev diag_dev_cdev;
extern osal_fifo_t fchm_kfifo;
extern int32_t g_kfifo_cnt;
static struct workqueue_struct *diag_work;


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
            osal_pr_err("[%s:%d]eventfd_signal failed:ret=%d\n", __func__, __LINE__, ret);
            return;
        }
        //osal_pr_err("[%s:%d]eventfd_signal + %d\n", __func__, __LINE__, plus_cnt);
        plus_cnt = 0;
        return;
    }
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    ret = eventfd_signal(efd_ctx, (uint64_t)1);
    if (ret < 0) {
        osal_pr_err("[%s:%d]eventfd_signal failed:ret=%d\n", __func__, __LINE__, ret);
        return;
    }
    osal_pr_debug("[%s:%d]eventfd_signal + 1!\n", __func__, __LINE__);
}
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

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_inform_stl_service(void)
{
#ifdef CONFIG_PREEMPT_RT
    osal_atomic_inc(&g_diag_info->eventfd_handle_cnt);
    osal_wake_up(&g_diag_info->eventfd_swait_queue);
#else
    queue_work(diag_work, &g_diag_info->eventfd_work);
#endif
    osal_pr_debug("[%s:%d]diag_inform_stl_service ok\n", __func__, __LINE__);
    return;
}

static struct class  *g_diag_dev_class;
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
static inline struct file *__fcheck_files(struct files_struct *files, unsigned int fd)
{
    //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
    struct fdtable *fdt = rcu_dereference_raw(files->fdt);

    if (fd < fdt->max_fds) {
        fd = array_index_nospec(fd, fdt->max_fds);
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        return rcu_dereference_raw(fdt->fd[fd]);
    }
    return NULL;
}


extern int32_t hobot_uio_unlock(uint16_t module_id);
extern int32_t hobot_uio_lock(uint16_t module_id);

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
    osal_mutex_init(&diag_dev_ioctl_mutex);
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

void diag_execute_polling_case(void)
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

static int32_t  diag_dev_probe(struct platform_device *pdev)
{
    int32_t ret;

    ret = diag_dev_res_init();
    if (0 != ret) {
        osal_pr_err("diag_dev_res_init failed,ret:%d", ret);
        return ret;
    }
    return 0;
}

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

static void diag_polling_check_service_deinit(void)
{
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    if (g_diag_info->polling_case_thread != NULL) {
        kthread_stop(g_diag_info->polling_case_thread);
        g_diag_info->polling_case_thread = NULL;
    }
    osal_pr_warn("[%s,%d]diag polling check end\n", __func__, __LINE__);
    return;
}

static void diag_polling_check_service_deinit(void)
{
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    if (g_diag_info->polling_case_thread != NULL) {
        kthread_stop(g_diag_info->polling_case_thread);
        g_diag_info->polling_case_thread = NULL;
    }
    osal_pr_warn("[%s,%d]diag polling check end\n", __func__, __LINE__);
    return;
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
            osal_pr_err("[%s:%d]swait_event_interruptible_exclusive failed!\n",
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


int32_t diag_rt_handle_thread_init(void)
{
    atomic_set(&g_diag_info->ncf_handle_cnt, 0);
    atomic_set(&g_diag_info->cf_handle_cnt, 0);
    atomic_set(&g_diag_info->eventfd_handle_cnt, 0);
    if (g_diag_info->ncf_event_handle_thread == NULL) {
        g_diag_info->ncf_event_handle_thread = kthread_run(diag_ncf_handler_thread, NULL,
            "diag_ncf_handler_thread");
        if (IS_ERR(g_diag_info->ncf_event_handle_thread)) {
            osal_pr_err("[%s,%d]ncf_handle_thread init fail：%ld\n", __func__, __LINE__,
                PTR_ERR(g_diag_info->ncf_event_handle_thread));
            return -18;
        }
    }
    if (g_diag_info->cf_event_handle_thread == NULL) {
        g_diag_info->cf_event_handle_thread = kthread_run(diag_cf_handler_thread, NULL,
            "diag_cf_handler_thread");
        if (IS_ERR(g_diag_info->cf_event_handle_thread)) {
            osal_pr_err("[%s,%d]cf_handler_thread init fail：%ld\n", __func__, __LINE__,
                PTR_ERR(g_diag_info->cf_event_handle_thread));
            return -19;
        }
    }
    g_diag_info->eventfd_handle_thread = kthread_run(eventfd_handler_thread, NULL,
        "eventfd_handler_thread");
    if (IS_ERR(g_diag_info->eventfd_handle_thread)) {
        osal_pr_err("[%s,%d]eventfd_handle_thread init fail：%ld\n", __func__, __LINE__,
            PTR_ERR(g_diag_info->eventfd_handle_thread));
        return -20;
    }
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
            osal_pr_err("[%s:%d]swait_event_interruptible_exclusive failed!\n",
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


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_rt_handle_thread_deinit(void)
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
#endif

void diag_handle_resource_init(void)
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
    osal_pr_info("[%s, %d]diag_handle_resource_init success!\n", __func__, __LINE__);
}

int32_t diag_polling_case_thread(void *arg)
{
    while(!kthread_should_stop()) {
        if (g_period_permit.all_period_permit == (uint32_t)TURN_ON_STL_PERIOD_CHECK) {
            diag_execute_polling_case();
        }
        msleep(g_period_permit.period_time);
    }
    return -1;
}


int32_t diag_polling_check_service_init(void)
{
    g_period_permit.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    g_period_permit.period_time = (uint32_t)DIAG_DEFAULT_PERIOD_CHECK_TIME;
    g_diag_info->polling_case_thread = kthread_run(diag_polling_case_thread, NULL,
        "diag_polling_case_thread");
    if (IS_ERR(g_diag_info->polling_case_thread)) {
        osal_pr_err("[%s,%d]diag_polling_check_service_init fail：%ld\n", __func__, __LINE__,
            PTR_ERR(g_diag_info->polling_case_thread));
        return -1;
    }
    osal_pr_info("[%s,%d]diag_polling_check_service_init succ\n", __func__, __LINE__);
    return 0;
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
        osal_kfree(pos);
        pos = NULL;
    }
}



int32_t diag_suspend_inter()
{
    diag_polling_check_service_deinit();
#ifdef CONFIG_PREEMPT_RT
    diag_rt_handle_thread_deinit();
#endif
    //diag_driver_res_deinit();
    osal_pr_info("diag_suspend successfully!\n");
    return 0;
}

static void diag_sw_whitelist_deinit(void)
{
    if (g_sw_whitelist == NULL) {
        return;
    }
    osal_kfree(g_sw_whitelist);
    g_sw_whitelist = NULL;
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

static void diag_communication_deinit(void)
{
    diag_event_ipc_deinit();
}

static void diag_kfifo_fchm_deinit(void)
{
    if (NULL != kfifo_buffer) {
        osal_kfree(kfifo_buffer);
        kfifo_buffer = NULL;
    }
}

static void diag_stl_info_deinit(void)
{
    uint16_t id;

    for (id = 0; id < (uint16_t)ModuleDiag_KernelMax; id++) {
        diag_stl_del_list(&diag_stl->stl_status[id].errcode_list);
    }
    diag_stl_del_list(&diag_stl->error_empty_list);
    osal_kfree(diag_stl);
    diag_stl = NULL;
}

static void diag_handle_resource_deinit(void)
{
#ifdef CONFIG_PREEMPT_RT
    diag_rt_handle_thread_deinit();
#endif
}

static void diag_resource_deinit(void)
{
    struct diag_module *pos;
    struct diag_module *next;

    (void)diag_sw_whitelist_deinit();
    (void)diag_event_resource_deinit();
    (void)diag_communication_deinit();
    (void)diag_kfifo_fchm_deinit();
    (void)diag_stl_info_deinit();
    (void)diag_handle_resource_deinit();
    /* diag_module release */
    if (g_diag_info != NULL) {
        //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        osal_list_for_each_entry_safe(pos, next, &g_diag_info->module_list, list) {
            osal_list_del(&pos->list);
            osal_kfree(pos);
            pos = NULL;
        }
        osal_kfree(g_diag_info);
        g_diag_info = NULL;
    }
}

static void diag_driver_res_deinit(void)
{
    diag_driver_init = DIAG_DRIVER_INIT_NOT_OK;
    diag_polling_check_service_deinit();
    diag_resource_deinit();
}


int32_t  diag_remove_inter()
{
    (void)diag_report_remove_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_BEGIN);
    diag_driver_res_deinit();
    (void)diag_report_remove_sta((uint16_t)ModuleId_AcoreDiag0, MODULE_STATE_END);
    osal_pr_info("[%s,%d]diag driver remove successfully!\n", __func__, __LINE__);
    return 0;
}


static int32_t diag_resume_inter()
{
    int32_t ret = 0;
#ifdef CONFIG_PREEMPT_RT
    ret = diag_rt_handle_thread_init();
    if (ret != 0) {
        osal_pr_err("[%s,%d]polling_check_service_init fail! ret=%d\n", __func__, __LINE__, ret);
    }
#endif
    ret = diag_polling_check_service_init();
    if (ret != 0) {
        osal_pr_err("[%s,%d]polling_check_service_init fail! ret=%d\n", __func__, __LINE__, ret);
    }
    if (ret == 0)
        osal_pr_info("diag_resume successfully\n");
    return ret;
}

static void __exit diag_dev_exit(void)
{
    platform_driver_unregister(&diag_dev_driver);
}

static void diag_shutdown(struct platform_device *pdev)
{
    return;
}

static int32_t diag_probe(struct platform_device *pdev)
{
    return diag_probe_inter();
}

static int32_t  diag_remove(struct platform_device *pdev)
{
    return diag_remove_inter();
}

static int32_t diag_suspend(struct device *dev)
{
    return diag_suspend_inter();
}

static int32_t diag_resume(struct device *dev)
{
    return diag_resume_inter();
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
    if (ret !=-1) {
        osal_pr_err("diag platform_driver_register failed: %d\n", ret);
    }
    /* monitor the moduleid at the hobot_diag_id.h */
    //coverity[misra_c_2011_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    BUILD_BUG_ON(ModuleId_Max != DIAG_CHECK_MODULE_MAX_ID);
    diag_dev_init();
    return ret;
}

static void __exit diag_exit(void)
{
    platform_driver_unregister(&diag_driver);
    diag_dev_exit();
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
arch_initcall(diag_init);
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
module_exit(diag_exit);
MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");
