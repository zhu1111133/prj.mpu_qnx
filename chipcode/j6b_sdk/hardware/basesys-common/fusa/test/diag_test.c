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

#ifdef __linux__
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
#include <linux/regmap.h>
#include <linux/mfd/syscon-ipc.h>
#include <linux/kfifo.h>
#include <linux/hobot_diag_id.h>
#include <linux/hobot_diag.h>
#include <linux/hobot_diag_api.h>
#include <linux/of.h>
#else
#include <regmap.h>
#endif
#include <osal.h>
#include "../fchm/l2_fchm_driver.h"
#include "../diag/diag.h"
#include "diag_test.h"
#include "../diag/diag_error_table.h"
#include "../diag/fchm_err_define/common.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
struct l2_fchm_debug_info *fchm_sysreg_map = NULL;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
static osal_mutex_t g_map_mutex;
#endif
#ifdef __linux__
static struct class  *g_diag_test_class;
#endif
struct device *g_diag_device;
struct work_struct clear_work;
static int32_t clear_cnt = 0;
struct work_struct handle_work;
static int32_t handle_cnt = 0;
struct workqueue_struct *clear_workqueue;
struct workqueue_struct *handle_workqueue;
osal_fifo_t test_fchm_kfifo;
void *test_kfifo_buffer = NULL;
extern struct l2_fchm_ctrl_info *l2_fchm_ctrl;
extern struct l2_fchm_hw_config *l2fchm_hw_config;
static ssize_t diag_show(struct kobject *kobj, struct kobj_attribute *attr, char *buf);
static ssize_t diag_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t n);
struct kobj_attribute diag_attr = __ATTR(diagnose, 0644, diag_show, diag_store);
#ifdef __linux__
static DEFINE_MUTEX(diag_test_ioctl_mutex);
#else
static osal_mutex_t diag_test_ioctl_mutex = PTHREAD_MUTEX_INITIALIZER;
#endif


/* Warning: Before calling this API, it is necessary to ensure that
   the corresponding subsystem is powered on and ready */
int32_t l2_fchm_cf_debug_port(uint16_t fchm_id)
{
    uint32_t val = 0x0;
    uint32_t err1_bit;

    osal_pr_info("[%s, %d]trigger cf debug Err, magic1_id:%d, magic2_id:1\n", __func__, __LINE__, fchm_id);
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]l2_fchm(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return -2;
    }
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB) 
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    __raw_writel(UNLOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    val = (uint32_t)__raw_readl(l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    err1_bit = l2fchm_hw_config[fchm_id].err1_bit;
    /* Invert cf error */
    val |= ((uint32_t)0x1 << err1_bit);
    __raw_writel(val, l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    __raw_writel(LOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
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
#endif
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
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]l2_fchm(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return -2;
    }
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    __raw_writel(UNLOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    val = (uint32_t)__raw_readl(l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    err2_bit = l2fchm_hw_config[fchm_id].err2_bit;
    /* Invert cf error */
    val |= ((uint32_t)0x1 << err2_bit);
    __raw_writel(val, l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    __raw_writel(LOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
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
#endif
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
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]l2_fchm(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return -2;
    }
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB) 
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    __raw_writel(UNLOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    val = (uint32_t)__raw_readl(l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    err1_bit = l2fchm_hw_config[fchm_id].err1_bit;
    /* clear cf error */
    val &= ~ ((uint32_t)0x1 << err1_bit);
    __raw_writel(val, l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    __raw_writel(LOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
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
#endif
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
    if (fchm_id >= (uint16_t)g_acore_fchmid_max || fchm_id == (uint16_t)0) {
        osal_pr_err("[%s, %d]magic1_id(%d) is wrong\n", __func__, __LINE__, fchm_id);
        return -1;
    }
    if ((uint8_t)INIT_OK != l2_fchm_ctrl[fchm_id].init_status) {
        osal_pr_err("[%s, %d]l2_fchm(%d) hw dosn't init ok\n", __func__, __LINE__, fchm_id);
        return -2;
    }
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIB) 
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    __raw_writel(UNLOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_01
    val = (uint32_t)__raw_readl(l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    err2_bit = l2fchm_hw_config[fchm_id].err2_bit;
    /* clear ncf error */
    val &= ~ ((uint32_t)0x1 << err2_bit);
    __raw_writel(val, l2_fchm_ctrl[fchm_id].fchm_fusa_ctrl);
    __raw_writel(LOCK_PASSWORD, l2_fchm_ctrl[fchm_id].fchm_reg_passwd);
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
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
#endif
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
EXPORT_SYMBOL(l2_fchm_clear_ncf_debug_port);

extern int32_t diag_clear_stl_errcnt(uint16_t module_id);
/***********************************************************************/
/****************************** test case ******************************/
/***********************************************************************/
static int32_t diag_send_HW_event_looptime_test(uint16_t module_id,
                                                                uint16_t event_id,
                                                                uint8_t event_level,
                                                                uint8_t event_status,
                                                                uint16_t fchm_id,
                                                                uint16_t fchm_err_code,
                                                                uint32_t send_num,
                                                                uint32_t time_interval)
{
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    struct fchm_info fchm_info = {
        .fchm_id = 0,
        .fchm_err_code = 0,
        .fchm_fault_sequence = 0,
        };
    int32_t ret = 0;
    int32_t i;

    payload[0] = 1;
    fchm_info.fchm_err_code = fchm_id;
    fchm_info.fchm_id = fchm_err_code;
    fchm_info.fchm_fault_sequence = 1;

    for (i = 0; i < send_num; i++) {
        ret = diag_send_event_hardware_payload(module_id, event_id, event_level, event_status, &fchm_info, payload);
        if (ret < 0) {
            osal_pr_err("[%s, %d] diag_send_event_hardware test failed ret = %d", __func__, __LINE__, ret);
            return -1;
        }
        osal_msleep(time_interval);
    }

    return 0;
}

static int32_t diag_send_SW_event_looptime_test(uint16_t module_id,
                                                                uint16_t event_id,
                                                                uint8_t event_level,
                                                                uint8_t event_status,
                                                                uint32_t send_num,
                                                                uint32_t time_interval)
{
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    int32_t ret = 0;
    int32_t i;

    payload[0] = 1;

    for (i = 0; i < send_num; i++) {
        ret = diag_send_event_software_payload(module_id, event_id, event_level, event_status, payload);
        if (ret < 0) {
            osal_pr_err("[%s, %d] diag_send_event_hardware test failed ret = %d", __func__, __LINE__, ret);
            return -1;
        }
        osal_msleep(time_interval);
    }

    return 0;
}

static int32_t diag_stl_fusa_handler_cb(void *dev, struct diag_cb_info* cb_info)
{
    struct fchm_info finfo;
    uint32_t written;

    finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
    osal_pr_info("begin handle error! magic1_id:%d, magic2_id:%d\n", finfo.fchm_id, finfo.fchm_err_code);
    (void)diag_send_event_hardware(cb_info->module_id, EventId_Ecc1BitErr, NCF_LEVEL, EventStaFail, &finfo);
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
    if (finfo.fchm_id == FchmId_Bpu_Hpy || finfo.fchm_id == FchmId_Bpu_Vm1 || finfo.fchm_id == FchmId_Bpu_Vm0) {
        return 0;
    }
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    if (finfo.fchm_id >= FchmId_Bpu3 && finfo.fchm_id <= FchmId_Bpu0_Pwr) {
        return 0;
    }
#endif
    written = osal_fifo_in(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
    if (written < sizeof(struct fchm_info)) {
        osal_pr_err("[%s, %d] osal_fifo_in failed, written:%d, size:%ld\n", __func__, __LINE__, written,
            sizeof(struct fchm_info));
    }
    schedule_work(&handle_work);
    return 0;
}

static int32_t diag_stl_inject_cb(void *dev, struct diag_cb_info* cb_info)
{
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint8_t err_source_id;

    fchm_id = cb_info->fchm_err.fchm_id;
    fchm_err_code = cb_info->fchm_err.fchm_err_code ;
    err_source_id = cb_info->err_source_id;
    osal_pr_info("begin inject magic1_id:%d, magic2_id:%d, source_id:%d\n", fchm_id,
        fchm_err_code, err_source_id);
    switch (fchm_err_code) {
    case 1:
        l2_fchm_cf_debug_port(fchm_id);
        break;
    case 2:
        l2_fchm_ncf_debug_port(fchm_id);
        break;
    }
    return 0;
}


static int32_t diag_stl_clear_irq_strom(void *dev, struct diag_cb_info* cb_info)
{
    struct fchm_info finfo;
    uint32_t value;

    finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
    osal_pr_info("[%s, %d] magic1_id:%d, magic2_id:%d\n", __func__, __LINE__,
            finfo.fchm_id, finfo.fchm_err_code);
    if (finfo.fchm_err_code == 2) {
        value = l2_fchm_clear_ncf_debug_port(finfo.fchm_id);
        if (value != 0) {
            osal_pr_info("[%s, %d]clear error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
            return -1;
        }
        osal_pr_info("[%s, %d]clear error success! magic1_id:%d, magic2_id:%d\n",
            __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code);
        diag_fchm_detect_storm_judge(finfo.fchm_id, finfo.fchm_err_code, FCHM_INT_ON);
    }
    return 1;
}

static int32_t diag_stl_selfcheck_irq_strom(void *dev, struct diag_cb_info* cb_info)
{
    uint16_t fchm_id;

    osal_pr_info("begin diag_stl_selfcheck_irq_strom\n");

    fchm_id = 1;
    for (int32_t i = 0; i < 10; i++) {
        l2_fchm_ncf_debug_port(fchm_id);
    }
    osal_msleep(100);
    return 0;
}


static int32_t diag_stl_selfcheck_cb(void *dev, struct diag_cb_info* cb_info)
{
    uint16_t fchm_id;

    osal_pr_info("begin diag_stl_selfcheck_cb\n");
    for (fchm_id = 1; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
        if (fchm_id == FchmId_Bpu_Hpy || fchm_id == FchmId_Bpu_Vm1 ||
            fchm_id == FchmId_Bpu_Vm0) {
            continue;
        }
#endif
        //l2_fchm_cf_debug_port(fchm_id);
        l2_fchm_ncf_debug_port(fchm_id);
    }
    return 0;
}

static int32_t diag_stl_clear_cb(void *dev, struct diag_cb_info* cb_info)
{
    struct fchm_info finfo;
    uint32_t written;

    finfo.fchm_err_code = cb_info->fchm_err.fchm_err_code;
    finfo.fchm_id = cb_info->fchm_err.fchm_id;
    finfo.fchm_fault_sequence = cb_info->fchm_err.fchm_fault_sequence;
    osal_pr_info("diag_stl_clear_cb :magic1_id:%d, magic2_id:%d \n",
        cb_info->fchm_err.fchm_id, cb_info->fchm_err.fchm_err_code);
    written = osal_fifo_in(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
    if (written < sizeof(struct fchm_info)) {
        osal_pr_err("[%s, %d] osal_fifo_in failed, written:%d, size:%ld\n", __func__, __LINE__,
            written, sizeof(struct fchm_info));
    }
    schedule_work(&clear_work);
    return 1;
}

static int32_t diag_stl_periodic_check_cb(void *dev, struct diag_cb_info* cb_info)
{
    static int32_t status = 0;

    if (status == 0) {
        osal_pr_info("DIAG_TEST(76) succ\n");
        status = 1;
        return 0;
    }
    return 0;
}

static int32_t diag_test_selfcheck_irq_storm(void)
{
    struct diag_fusa_register *register_info = NULL;
    int32_t ret;

    (void)diag_set_stl_location(ModuleId_AcoreDiag0, KERNEL_SPACE_STL);
    register_info = (struct diag_fusa_register *)osal_kzalloc((size_t)sizeof(struct diag_fusa_register),
        OSAL_KMALLOC_KERNEL);
    register_info->module_id = ModuleId_AcoreDiag0;
    register_info->fusa_handler_cb = diag_stl_fusa_handler_cb;
    register_info->inject_cb = diag_stl_inject_cb;
    register_info->selfcheck_cb = diag_stl_selfcheck_irq_strom;
    register_info->clear_cb = diag_stl_clear_irq_strom;
    register_info->periodic_check_cb = diag_stl_periodic_check_cb;
    ret = diag_fusa_func_register(register_info);
    if (ret) {
        osal_pr_err("diag_fusa_func_register fail, ret:%d.\n", ret);
        osal_kfree(register_info);
        register_info = NULL;
        return ret;
    }
    osal_msleep(10);
    osal_pr_info("diag selfcheck irq strom done, start unregister\n");
    diag_fusa_func_unregister(ModuleId_AcoreDiag0);
    osal_pr_info("diag_test_selfcheck_irq_storm done.\n");
    osal_kfree(register_info);
    register_info = NULL;

    return ret;
}

static int32_t diag_register_test(void)
{
    struct diag_fusa_register *register_info = NULL;
    int32_t ret;

    (void)diag_set_stl_location(ModuleId_AcoreDiag0, KERNEL_SPACE_STL);
    register_info = (struct diag_fusa_register *)osal_kzalloc((size_t)sizeof(struct diag_fusa_register),
        OSAL_KMALLOC_KERNEL);
    register_info->module_id = ModuleId_AcoreDiag0;
    register_info->fusa_handler_cb = diag_stl_fusa_handler_cb;
    register_info->inject_cb = diag_stl_inject_cb;
    register_info->selfcheck_cb = diag_stl_selfcheck_cb;
    register_info->clear_cb = diag_stl_clear_cb;
    register_info->periodic_check_cb = diag_stl_periodic_check_cb;
    ret = diag_fusa_func_register(register_info);
    if (ret) {
        osal_pr_err("diag_fusa_func_register fail, ret:%d.\n", ret);
        osal_kfree(register_info);
        register_info = NULL;
        return ret;
    }
    osal_pr_info("diag_register_test succ.\n");
    osal_kfree(register_info);
    register_info = NULL;
    return ret;
}

void clear_work_handler(struct work_struct *work)
{
    struct fchm_info finfo;
    uint32_t value;
    int32_t ret;

    while (!osal_fifo_is_empty(&test_fchm_kfifo)) {
        ret = osal_fifo_out(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
        osal_pr_info("[%s, %d]osal_fifo_out, magic1_id:%d, magic2_id:%d\n", __func__, __LINE__,
            finfo.fchm_id, finfo.fchm_err_code);
        if (finfo.fchm_err_code == 2) {
            value = l2_fchm_clear_ncf_debug_port(finfo.fchm_id);
            if (value != 0) {
                osal_pr_info("[%s, %d]clear error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                    __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
                continue;
            }
            osal_pr_info("[%s, %d]clear error success! magic1_id:%d, magic2_id:%d\n",
                __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code);
            fchm_code_detect_switch(finfo.fchm_id, finfo.fchm_err_code, FCHM_INT_ON);
            if (finfo.fchm_id == 21 || finfo.fchm_err_code == 1)
                osal_pr_info("DIAG_TEST(77) succ\n");
            clear_cnt++;
            continue;
        } else {
            value = l2_fchm_clear_cf_debug_port(finfo.fchm_id);
            if (value != 0) {
                osal_pr_info("[%s, %d]clear error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                    __func__, __LINE__,finfo.fchm_id, finfo.fchm_err_code, value);
                continue;
            }
            osal_pr_info("[%s, %d]clear error success! magic1_id:%d, magic2_id:%d\n",
                __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code);
            fchm_code_detect_switch(finfo.fchm_id, finfo.fchm_err_code, FCHM_INT_ON);
            clear_cnt++;
            continue;
        }
    }
}

void handle_work_handler(struct work_struct *work)
{
    int32_t ret;
    uint32_t value;
    struct fchm_info finfo;

    while (!osal_fifo_is_empty(&test_fchm_kfifo)) {
        ret = osal_fifo_out(&test_fchm_kfifo, &finfo, sizeof(struct fchm_info));
        osal_pr_info("[%s, %d]osal_fifo_out, magic1_id:%d, magic2_id:%d\n", __func__, __LINE__,
            finfo.fchm_id, finfo.fchm_err_code);
        if (finfo.fchm_err_code == 2) {
            value = l2_fchm_clear_ncf_debug_port(finfo.fchm_id);
            if (value != 0) {
                osal_pr_info("[%s, %d]handle error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                    __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
                continue;
            }
            osal_pr_info("[%s, %d]handle error success! magic1_id:%d, magic2_id:%d\n",
                __func__, __LINE__,  finfo.fchm_id, finfo.fchm_err_code);
            (void)diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_Ecc1BitErr,
                NCF_LEVEL, EventStaSuccess, &finfo);
            osal_pr_info("DIAG_TEST(78) succ\n");
            handle_cnt++;
            continue;
        } else {
            value = l2_fchm_clear_cf_debug_port(finfo.fchm_id);
            if (value != 0) {
                osal_pr_info("[%s, %d]handle error failed! magic1_id:%d, magic2_id:%d, value:%d\n",
                    __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code, value);
                continue;
            }
            osal_pr_info("[%s, %d]handle error success! magic1_id:%d, magic2_id:%d\n",
                __func__, __LINE__, finfo.fchm_id, finfo.fchm_err_code);
            (void)diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr,
                NCF_LEVEL, EventStaSuccess, &finfo);
            handle_cnt++;
            continue;
        }
    }
}

static ssize_t diag_show(struct kobject *kobj,
        struct kobj_attribute *attr, char *buf)
{
    osal_pr_info("diag_show\n");
    return 0;
}

static ssize_t diag_store(struct kobject *kobj, struct kobj_attribute *attr, const char *buf, size_t n)
{
    int32_t command;
    int32_t ret = 0;
    int32_t count = 0;
    int32_t i;
    struct diag_fusa_register register_info;
    struct fchm_info finfo;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};

    ret = sscanf(buf, "%u", &command);
    if (ret < 0) {
        osal_pr_err("store input error\n");
        return 0;
    }

    switch (command) {
        // diag_register abnormal test1: NULL
        case 1:
            ret = diag_fusa_func_register(NULL);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(1) succ!\n");
                break;
            }
            osal_pr_err("DIAG_TEST(1) failed!\n");
            break;
        // diag_register abnormal test2: module_id = 0
        case 2:
            register_info.module_id = 0;
            register_info.fusa_handler_cb = NULL;
            register_info.inject_cb = NULL;
            register_info.periodic_check_cb = NULL;
            register_info.fusa_handler_cb = NULL;
            register_info.selfcheck_cb = NULL;
            register_info.data = NULL;
            ret = diag_fusa_func_register(&register_info);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(2) succ!\n");
                break;
            }
            osal_pr_err("DIAG_TEST(2) failed!\n");
            break;
        // diag_register abnormal test3: module_id = ModuleDiag_KernelMax
        case 3:
            register_info.module_id = ModuleDiag_KernelMax;
            register_info.fusa_handler_cb = NULL;
            register_info.inject_cb = NULL;
            register_info.periodic_check_cb = NULL;
            register_info.fusa_handler_cb = NULL;
            register_info.selfcheck_cb = NULL;
            register_info.data = NULL;
            ret = diag_fusa_func_register(&register_info);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(3) succ!\n");
                break;
            }
            osal_pr_err("DIAG_TEST(3) failed!\n");
            break;
        // diag_unregister abnormal test1: module_id = 0
        case 4:
            ret = diag_fusa_func_unregister(0);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("[DIAG_TEST(4) succ!\n");
                break;
            }
            osal_pr_err("DIAG_TEST(4) failed!\n");
            break;
        // diag_unregister abnormal test2: module_id = ModuleDiag_KernelMax
        case 5:
            ret = diag_fusa_func_unregister(ModuleDiag_KernelMax);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(5) succ!\n");
                break;
            }
            osal_pr_err("DIAG_TEST(5) failed!\n");
            break;
        // diag_register_unregister test: 200 times
        case 6:
            ret = 0;
            register_info.module_id = ModuleId_SwRsved0;
            register_info.fusa_handler_cb = NULL;
            register_info.inject_cb = NULL;
            register_info.periodic_check_cb = NULL;
            register_info.fusa_handler_cb = NULL;
            register_info.selfcheck_cb = NULL;
            register_info.data = NULL;
            for (i = 0; i < 200; i++) {
                ret = diag_fusa_func_register(&register_info);
                if (ret != 0) {
                    count++;
                }
                ret = diag_fusa_func_unregister(ModuleId_SwRsved0);
                if (ret != 0) {
                    count++;
                }
            }
            if (count == 0) {
                osal_pr_info("DIAG_TEST(6) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(6) failed!\n");
            break;
        // diag_register_normal test
        case 7:
            ret = diag_register_test();
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(7) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(7) succ!\n");
            break;
        // diag_send_hw_abnormal test, module_id = 0
        case 8:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(0, EventId_ParityErr, NCF_LEVEL, EventStaFail, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(8) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(8) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, module_id = 0
        case 9:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(0, EventId_ParityErr, NCF_LEVEL, EventStaFail, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(9) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(9) failed!\n");
            break;
        // diag_send_sw_abnormal test, module_id = 0
        case 10:
            ret = diag_send_event_software(0, EventId_ParityErr, NCF_LEVEL, EventStaFail);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(10) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(10) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, module_id = 0
        case 11:
            ret = diag_send_event_software_payload(0, EventId_ParityErr, NCF_LEVEL, EventStaFail, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(11) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(11) failed!\n");
            break;
        // diag_send_hw_abnormal test, event_id = 0
        case 16:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, 0, NCF_LEVEL, EventStaFail, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(16) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(16) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, event_id = 0
        case 17:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, 0, NCF_LEVEL, EventStaFail, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(17) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(17) failed!\n");
            break;
        // diag_send_sw_abnormal test, event_id = 0
        case 18:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, 0, NCF_LEVEL, EventStaFail);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(18) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(18) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, event_id = 0
        case 19:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, 0, NCF_LEVEL, EventStaFail, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(19) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(19) failed!\n");
            break;
        // diag_send_hw_abnormal test, event_id = EventId_Max
        case 20:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_Max, NCF_LEVEL, EventStaFail, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(20) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(20) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, event_id = EventId_Max
        case 21:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_Max, NCF_LEVEL, EventStaFail, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(21) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(21) failed!\n");
            break;
        // diag_send_sw_abnormal test, event_id = EventId_Max
        case 22:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, EventId_Max, NCF_LEVEL, EventStaFail);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(22) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(22) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, event_id = EventId_Max
        case 23:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, EventId_Max, NCF_LEVEL, EventStaFail, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(23) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(23) failed!\n");
            break;

        // diag_send_hw_abnormal test, event_level = 0
        case 24:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, 0, EventStaFail, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(24) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(24) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, event_level = 0
        case 25:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_ParityErr, 0, EventStaFail, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(25) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(25) failed!\n");
            break;
        // diag_send_sw_abnormal test, event_level = 0
        case 26:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, EventId_ParityErr, 0, EventStaFail);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(26) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(26) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, event_level = 0
        case 27:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, EventId_ParityErr, 0, EventStaFail, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(27) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(27) failed!\n");
            break;

        // diag_send_hw_abnormal test, event_level = CF_LEVEL + 1
        case 28:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, CF_LEVEL + 1, EventStaFail, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(28) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(28) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, event_level = CF_LEVEL + 1
        case 29:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_ParityErr, CF_LEVEL + 1, EventStaFail, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(29) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(29) failed!\n");
            break;
        // diag_send_sw_abnormal test, event_level = CF_LEVEL + 1
        case 30:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, EventId_ParityErr, CF_LEVEL + 1, EventStaFail);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(30) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(30) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, event_level = CF_LEVEL + 1
        case 31:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, EventId_ParityErr, CF_LEVEL + 1, EventStaFail, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(31) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(31) failed!\n");
            break;

        // diag_send_hw_abnormal test, event_status = 0
        case 32:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, 0, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(32) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(32) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, event_level = 0
        case 33:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, 0, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(33) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(33) failed!\n");
            break;
        // diag_send_sw_abnormal test, event_level = 0
        case 34:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, 0);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(34) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(34) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, event_level = 0
        case 35:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, 0, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(35) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(35) failed!\n");
            break;

        // diag_send_hw_abnormal test, event_status = EventStaFail + 1
        case 36:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail + 1, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(36) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(36) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, event_status = EventStaFail + 1
        case 37:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail + 1, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(37) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(37) failed!\n");
            break;
        // diag_send_sw_abnormal test, event_status = EventStaFail + 1
        case 38:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail + 1);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(38) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(38) failed!\n");
            break;
        // diag_send_sw_payload_abnormal test, event_status = EventStaFail + 1
        case 39:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail + 1, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(39) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(39) failed!\n");
            break;

        // diag_send_hw_abnormal test, fchm_info = NULL
        case 40:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail, NULL);
            if (ret == -6) {
                osal_pr_info("DIAG_TEST(40) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(40) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test, fchm_info = NULL
        case 41:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail, NULL, payload);
            if (ret == -6) {
                osal_pr_info("DIAG_TEST(41) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(41) failed!\n");
            break;

        // diag_send_hw_normal test
        case 42:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail, &finfo);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(42) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(42) failed!\n");
            break;

        // diag_send_hw_payload_normal test
        case 43:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 1;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail, &finfo, payload);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(43) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(43) failed!\n");
            break;

        // diag_send_sw_normal test
        case 44:
            ret = diag_send_event_software(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(44) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(44) failed!\n");
            break;

        // diag_send_sw_payload_normal test
        case 45:
            ret = diag_send_event_software_payload(ModuleId_AcoreDiag0, EventId_ParityErr, NCF_LEVEL, EventStaFail, payload);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(45) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(45) failed!\n");
            break;

        // user diag_send_normal test
        case 46:
            ret = diag_send_event(ModuleId_AcoreDiag0, EventId_ParityErr, EventStaFail);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(46) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(46) failed!\n");
            break;

        // user diag_send_payload_normal test
        case 47:
            ret = diag_send_event_payload(ModuleId_AcoreDiag0, EventId_ParityErr, EventStaFail, payload);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(47) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(47) failed!\n");
            break;

        // report status
        case 48:
            ret = diag_report_remove_sta(ModuleId_AcoreDiag1, MODULE_STATE_BEGIN);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(48) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(48) failed!\n");
            break;

        // report status
        case 49:
            ret = diag_report_remove_sta(ModuleId_AcoreDiag1, MODULE_STATE_END);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(49) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(49) failed!\n");
            break;

        // report status
        case 50:
            ret = diag_report_probe_sta(ModuleId_AcoreDiag1, MODULE_STATE_BEGIN);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(50) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(50) failed!\n");
            break;

        // report status
        case 51:
            ret = diag_report_probe_sta(ModuleId_AcoreDiag1, MODULE_STATE_END);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(51) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(51) failed!\n");
            break;

        // report status
        case 52:
            ret = diag_report_suspend_sta(ModuleId_AcoreDiag1, MODULE_STATE_BEGIN);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(52) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(52) failed!\n");
            break;

        // report status
        case 53:
            ret = diag_report_suspend_sta(ModuleId_AcoreDiag1, MODULE_STATE_END);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(53) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(53) failed!\n");
            break;

        // report status
        case 54:
            ret = diag_report_resume_sta(ModuleId_AcoreDiag1, MODULE_STATE_BEGIN);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(54) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(54) failed!\n");
            break;

        // report status
        case 55:
            ret = diag_report_resume_sta(ModuleId_AcoreDiag1, MODULE_STATE_END);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(55) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(55) failed!\n");
            break;

        // set status abnormal test
        case 56:
            ret = diag_report_resume_sta(0, MODULE_STATE_BEGIN);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(56) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(56) failed!\n");
            break;

        // set status abnormal test
        case 57:
            ret = diag_report_suspend_sta(0, MODULE_STATE_END);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(57) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(57) failed!\n");
            break;

        // set status abnormal test
        case 58:
            ret = diag_report_probe_sta(0, MODULE_STATE_BEGIN);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(58) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(58) failed!\n");
            break;

        // set status abnormal test
        case 59:
            ret = diag_report_remove_sta(0, MODULE_STATE_END);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(59) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(59) failed!\n");
            break;

        // set status abnormal test
        case 60:
            ret = diag_report_resume_sta(ModuleDiag_KernelMax, MODULE_STATE_BEGIN);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(60) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(60) failed!\n");
            break;

        // set status abnormal test
        case 61:
            ret = diag_report_suspend_sta(ModuleDiag_KernelMax, MODULE_STATE_END);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(61) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(61) failed!\n");
            break;

        // set status abnormal test
        case 62:
            ret = diag_report_probe_sta(ModuleDiag_KernelMax, MODULE_STATE_BEGIN);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(62) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(62) failed!\n");
            break;

        // set status abnormal test
        case 63:
            ret = diag_report_remove_sta(ModuleDiag_KernelMax, MODULE_STATE_END);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(63) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(63) failed!\n");
            break;

        // set status abnormal test
        case 64:
            ret = diag_report_resume_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_BEGIN - 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(64) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(64) failed!\n");
            break;

        // set status abnormal test
        case 65:
            ret = diag_report_suspend_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_BEGIN - 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(65) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(65) failed!\n");
            break;

        // set status abnormal test
        case 66:
            ret = diag_report_probe_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_BEGIN - 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(66) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(66) failed!\n");
            break;

        // set status abnormal test
        case 67:
            ret = diag_report_remove_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_BEGIN - 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(67) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(67) failed!\n");
            break;

        // set status abnormal test
        case 68:
            ret = diag_report_resume_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_END + 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(68) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(68) failed!\n");
            break;

        // set status abnormal test
        case 69:
            ret = diag_report_suspend_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_END + 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(69) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(69) failed!\n");
            break;

        // set status abnormal test
        case 70:
            ret = diag_report_probe_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_END + 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(70) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(70) failed!\n");
            break;

        // set status abnormal test
        case 71:
            ret = diag_report_remove_sta(ModuleId_AcoreDiag1, (enum module_status)(MODULE_STATE_END + 1));
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(71) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(71) failed!\n");
            break;

        // fchm_code_detect_switch abnormal test
        case 72:
            ret = fchm_code_detect_switch(0, 1, FCHM_INT_ON);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(72) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(72) failed!\n");
            break;

        // fchm_code_detect_switch abnormal test
        case 73:
            ret = fchm_code_detect_switch(g_acore_fchmid_max, 1, FCHM_INT_ON);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(73) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(73) failed!\n");
            break;

        // fchm_code_detect_switch abnormal test
        case 74:
            ret = fchm_code_detect_switch(23, 0, FCHM_INT_ON);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(74) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(74) failed!\n");
            break;

        // fchm_code_detect_switch abnormal test
        case 75:
            ret = fchm_code_detect_switch(23, 1000, FCHM_INT_ON);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(75) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(75) failed!\n");
            break;

        // fchm_code_detect_switch abnormal test
        case 79:
            ret = fchm_code_detect_switch(23, 10, FCHM_INT_ON - 1);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(79) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(79) failed!\n");
            break;

        // fchm_code_detect_switch abnormal test
        case 80:
            ret = fchm_code_detect_switch(23, 10, FCHM_INT_OFF + 1);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(80) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(80) failed!\n");
            break;

        case 81:
            ret = diag_fusa_func_unregister(1);
            if (ret == DIAG_SUCC) {
                osal_pr_info("[DIAG_TEST(81) succ!\n");
                break;
            }
            osal_pr_err("DIAG_TEST(81) failed!\n");
            break;
        // diag_send_hw_normal test
        case 82:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(1, EventId_ParityErr, NCF_LEVEL, EventStaFail, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(82) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(82) succ!\n");
            break;
        // diag_send_hw_payload_normal test
        case 83:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(1, EventId_ParityErr, NCF_LEVEL, EventStaFail, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(83) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(83) succ!\n");
            break;
        // diag_send_sw_normal test
        case 84:
            ret = diag_send_event_software(1, EventId_ParityErr, NCF_LEVEL, EventStaFail);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(84) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(84) succ!\n");
            break;
        // diag_send_sw_payload_normal test
        case 85:
            ret = diag_send_event_software_payload(1, EventId_ParityErr, NCF_LEVEL, EventStaFail, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(85) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(85) succ!\n");
            break;

        // diag_send_hw_payload_normal test EventStaSuccess
        case 86:
            finfo.fchm_id = 21;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(1, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(86) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(86) succ!\n");
            break;
        // diag_send_sw_normal test CF_LEVEL
        case 87:
            ret = diag_send_event_software(1, EventId_ParityErr, CF_LEVEL, EventStaSuccess);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(87) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(87) succ!\n");
            break;
        // diag_send_hw_payload_abnormal test for fchmid
        case 88:
            finfo.fchm_id = 0;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(1, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(88) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(88) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test for fchmid
        case 89:
            finfo.fchm_id = g_acore_fchmid_max;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware_payload(1, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &finfo, payload);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(89) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(89) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test for fchmid
        case 90:
            finfo.fchm_id = 0;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(1, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(90) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(90) failed!\n");
            break;
        // diag_send_hw_payload_abnormal test for fchmid
        case 91:
            finfo.fchm_id = g_acore_fchmid_max;
            finfo.fchm_err_code = 2;
            finfo.fchm_fault_sequence = 0xffff;
            ret = diag_send_event_hardware(1, EventId_ParityErr, NCF_LEVEL, EventStaSuccess, &finfo);
            if (ret == DIAG_EINVAL) {
                osal_pr_info("DIAG_TEST(91) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(91) failed!\n");
            break;
        // diag_clear_stl_errcnt test for module_id = 1
        case 92:
            ret = diag_clear_stl_errcnt(1);
            if (ret == 0) {
                osal_pr_info("DIAG_TEST(92) succ!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(92) failed!\n");
            break;
        // diag register selfcheck irq-strom test
        case 93:
            ret = diag_test_selfcheck_irq_storm();
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(93) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(93) succ!\n");
            break;
        // Trigger an unregistered interrupt
        case 94:
            ret = l2_fchm_ncf_debug_port(1);
            if (ret != 0) {
                osal_pr_info("DIAG_TEST(94) failed!\n");
                break;
            }
            osal_pr_info("DIAG_TEST(94) succ!\n");
            break;
        case 100:
            osal_pr_info("unregister diag test!!\n");
            diag_fusa_func_unregister(ModuleId_AcoreDiag0);
            break;

        default:
            osal_pr_err("Command %d not supportted\n", command);
            break;
    }

    return (ssize_t)n;
}

static int32_t diag_test_open(struct inode *inode, struct file *file)
{
    return 0;
}
static long diag_test_ioctl(struct file *file, uint32_t cmd, unsigned long arg)
{
    struct diag_test_arg test_arg;
    struct fchm_info test_fchm_info;
    uint8_t payload[MAX_PAYLOAD_SIZE] = {0};
    int32_t ret = 0;
    int32_t i;

    if (_IOC_TYPE(cmd) != DIAG_TEST_IOC_MAGIC) {
        osal_pr_err("diag_test: DIAG_TEST_IOC_MAGIC failed\n");
        return -3;
    }

    osal_mutex_lock(&diag_test_ioctl_mutex);
    switch (cmd) {
    case IOCS_DIAG_SEND_SW_TEST:
        osal_pr_info("diag_test: send SW event test begin!\n");
        if (osal_copy_from_app((struct diag_test_arg *)&test_arg, (struct diag_test_arg __user *)arg,
            sizeof(struct diag_test_arg))) {
            osal_pr_err("diag test: IOCS_DIAG_TEST_SW_TEST copy from user error\n");
            break;
        }

        ret = diag_send_SW_event_looptime_test(test_arg.module_id, test_arg.event_id,
            test_arg.event_level, test_arg.event_status, test_arg.send_num,
            test_arg.time_interval);
        if (ret != 0) {
            osal_pr_err("diag_test: IOCS_DIAG_SEND_SW_TEST failed\n");
            break;
        }

        osal_pr_info("diag_test: IOCS_DIAG_SEND_SW_TEST succ\n");
        break;

    case IOCS_DIAG_SEND_HW_TEST:
        osal_pr_info("diag_test: send HW event test begin!\n");
        if (osal_copy_from_app((struct diag_test_arg *)&test_arg, (struct diag_test_arg __user *)arg,
            sizeof(struct diag_test_arg))) {
            osal_pr_err("diag test: IOCS_DIAG_SEND_HW_TEST copy from user error\n");
            break;
        }

        ret = diag_send_HW_event_looptime_test(test_arg.module_id, test_arg.event_id, test_arg.event_level,
            test_arg.event_status, test_arg.fchm_id,  test_arg.fchm_err_code, test_arg.send_num,
            test_arg.time_interval);
        if (ret != 0) {
            osal_pr_err("diag_test: IOCS_DIAG_SEND_HW_TEST failed\n");
            break;
        }

        osal_pr_info("diag_test: IOCS_DIAG_SEND_HW_TEST succ\n");
        break;

    case IOCS_TRANSFER_TEST:
        osal_pr_info("diag_test: send event test begin!\n");
        if (osal_copy_from_app((struct diag_test_arg *)&test_arg, (struct diag_test_arg __user *)arg,
            sizeof(struct diag_test_arg))) {
            osal_pr_err("diag test: IOCS_TRANSFER_TEST copy from user error\n");
            break;
        }
        test_fchm_info.fchm_id = test_arg.fchm_id;
        test_fchm_info.fchm_err_code = test_arg.fchm_err_code;
        test_fchm_info.fchm_fault_sequence = test_arg.fchm_fault_sequence;
        for (i = 0; i < test_arg.send_num; i++) {
            if (test_arg.send_type == 1) {
                ret = diag_send_event_hardware(test_arg.module_id, test_arg.event_id,
                    test_arg.event_level, test_arg.event_status, &test_fchm_info);
            } else if (test_arg.send_type == 2) {
                ret = diag_send_event_hardware_payload(test_arg.module_id, test_arg.event_id,
                    test_arg.event_level, test_arg.event_status, &test_fchm_info, payload);
            } else if (test_arg.send_type == 3) {
                ret = diag_send_event_software(test_arg.module_id, test_arg.event_id,
                    test_arg.event_level, test_arg.event_status);
            } else if (test_arg.send_type == 4) {
                ret = diag_send_event_software_payload(test_arg.module_id, test_arg.event_id,
                    test_arg.event_level, test_arg.event_status, payload);
            } else if (test_arg.send_type == 5) {
                ret = diag_send_event(test_arg.module_id, test_arg.event_id,
                    test_arg.event_status);
            } else if (test_arg.send_type == 6) {
                ret = diag_send_event_payload(test_arg.module_id, test_arg.event_id,
                    test_arg.event_status, payload);
            }
        }
        if (ret == 0)
            osal_pr_info("diag_test: IOCS_DIAG_SEND_HW_TEST succ, ret:%d\n", test_arg.send_type);
        break;

    default:
        osal_pr_err("diag_test: illegal cmd\n");
        ret = -EINVAL;
    }

    osal_mutex_unlock(&diag_test_ioctl_mutex);
    return ret;
}

static int32_t diag_test_close(struct inode *inode, struct file *file)
{
    return 0;
}
 
const struct file_operations diag_test_fops = {
    .owner           =    THIS_MODULE,
    .open            =    diag_test_open,
    .release         =    diag_test_close,
    .unlocked_ioctl  =    diag_test_ioctl,
    .compat_ioctl    =    diag_test_ioctl,
};


#ifdef __linux__
static int32_t diag_test_major;
static struct cdev diag_test_cdev;
int32_t diag_test_res_init(void)
{
    struct cdev  *p_cdev = &diag_test_cdev;
    int32_t diag_dev_ver[2] = {1, 1};
    int32_t ret;
    dev_t devno;

    diag_test_major = 0;
    osal_pr_info("diag test init enter\n");
    ret = alloc_chrdev_region(&devno, 0, 1, "diag test tool");
    if (ret < 0) {
        osal_pr_err("[%s, %d] alloc chrdev diag test failed ret = %d",
            __func__, __LINE__, ret);
        return ret;
    }
    diag_test_major = MAJOR(devno);
    cdev_init(p_cdev, &diag_test_fops);
    p_cdev->owner = THIS_MODULE;
    ret = cdev_add(p_cdev, devno, 1);
    if (0 != ret) {
        osal_pr_err("[%s, %d] cdev_add failed, ret = %d", __func__, __LINE__, ret);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return ret;
    }
    g_diag_test_class = class_create(THIS_MODULE, "diag_test_dev");
    if (IS_ERR(g_diag_test_class)) {
        osal_pr_err("[%s:%d] class_create error\n", __func__, __LINE__);
        ret = PTR_ERR(g_diag_test_class);
        cdev_del(&diag_test_cdev);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return ret;
    }
    g_diag_device = device_create(g_diag_test_class, NULL,
        MKDEV(diag_test_major, 0), NULL, "diag_test_dev");
    if (IS_ERR(g_diag_device)) {
        osal_pr_err("[%s:%d] device create error\n", __func__, __LINE__);
        ret = PTR_ERR(g_diag_device);
        class_destroy(g_diag_test_class);
        cdev_del(&diag_test_cdev);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return ret;
    }
    if (sysfs_create_file(&g_diag_device->kobj, &diag_attr.attr) != 0) {
        osal_pr_err("[%s,%d]sysfs file create fail\n", __func__, __LINE__);
        device_destroy(g_diag_test_class, (dev_t)MKDEV(diag_test_major, 0));
        class_destroy(g_diag_test_class);
        cdev_del(&diag_test_cdev);
        unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
        return -4;
    }
    clear_workqueue = create_workqueue("clear_workqueue");
    handle_workqueue = create_workqueue("handle_workqueue");
    INIT_WORK(&clear_work, clear_work_handler);
    INIT_WORK(&handle_work, handle_work_handler);
#define TETS_FCHM_INFO_NUM 100
    test_kfifo_buffer = osal_kmalloc(TETS_FCHM_INFO_NUM * sizeof(struct fchm_info),
        OSAL_KMALLOC_KERNEL);
    if (test_kfifo_buffer == NULL) {
        osal_pr_err("test_kfifo_buffer allocate fail\n");
        return -1;
    }
    kfifo_init(&test_fchm_kfifo, test_kfifo_buffer, TETS_FCHM_INFO_NUM *
        sizeof(struct fchm_info));
    osal_pr_info("diag test [ver:%d.%d] init done\n", diag_dev_ver[0], diag_dev_ver[1]);
    return 0;
}
#endif

int32_t diag_test_probe(struct platform_device *pdev)
{
    int32_t ret;

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
    uint16_t fchm_id;

    fchm_sysreg_map = (struct l2_fchm_debug_info *)osal_kmalloc(g_acore_errcode_max * sizeof(struct l2_fchm_debug_info), (int32_t)OSAL_KMALLOC_KERNEL);
    if (fchm_sysreg_map == NULL) {
        osal_pr_err("[%s, %d]fchm_sysreg_map kmalloc fail\n", __func__, __LINE__);
        return -1;
    }
    for (fchm_id = 1; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
        fchm_sysreg_map[fchm_id].sysreg = syscon_ipc_node_to_regmap(pdev->dev.of_node, fchm_id - 1);
        fchm_sysreg_map[fchm_id].init_status = (uint8_t)1;
    }
	osal_mutex_init(&g_map_mutex);
#endif
    ret = diag_test_res_init();
    if (0 != ret) {
        osal_pr_err("diag_dev_res_init failed,ret:%d\n", ret);
        return ret;
    }
    osal_pr_info("diag_test_init probe succ\n");
    return 0;
}

#ifdef __linux__
static int32_t diag_test_remove(struct platform_device *pdev)
{
    device_destroy(g_diag_test_class, MKDEV(diag_test_major, 0));
    class_destroy(g_diag_test_class);
    cdev_del(&diag_test_cdev);
    unregister_chrdev_region(MKDEV(diag_test_major, 0), 1);
    osal_pr_err("diag_test_init remove succ\n");
    return 0;
}

static int32_t diag_test_suspend(struct device *dev)
{
    return 0;
}

static int32_t diag_test_resume(struct device *dev)
{
    return 0;
}

static const struct of_device_id of_dev_match[] = {
    { .compatible = "hobot,diag_test" },
    { /* sentinel */ }
};

static const struct dev_pm_ops diag_test_pm_ops = {
    .suspend           = diag_test_suspend,
    .resume            = diag_test_resume,
};

static struct platform_driver diag_test_driver = {
    .driver = {
        .name        = "diag_test",
        .of_match_table    = of_dev_match,
        .pm = &diag_test_pm_ops,
    },
    .probe            = diag_test_probe,
    .remove            = diag_test_remove,
};

static int32_t __init diag_test_init(void)
{
    int32_t ret;
    ret = platform_driver_register(&diag_test_driver);
    if (ret !=0) {
        osal_pr_err("diag dev platform_driver_register failed: %d\n", ret);
    }

    return ret;
}

static void __exit diag_test_exit(void)
{
    platform_driver_unregister(&diag_test_driver);
}

module_init(diag_test_init);
module_exit(diag_test_exit);
MODULE_AUTHOR("zhe01.zhang@horizon.cc");
MODULE_LICENSE("GPL");

#endif /* Linux */
