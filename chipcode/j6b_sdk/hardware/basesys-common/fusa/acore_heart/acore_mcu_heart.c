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
#include "acore_mcu_heart.h"

#if defined __QNX__
#include <ipc_os.h>
#include <hb_ipc_interface.h>
#include "../diag/diag_qnx.h"
#else
#include <linux/notifier.h>
#include <linux/reboot.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/debugfs.h>
#include <linux/platform_device.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/string.h>
#include <linux/stat.h>
#include <linux/completion.h>
#include <linux/of_address.h>
#include <linux/kthread.h>
#include <linux/string.h>
#include <linux/delay.h>
#include "../../mailbox/ipc/common/hb_ipc_interface.h"
#endif

#if defined __QNX__
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern void memcpy_toio(volatile void __iomem *to, const void *from, long count);
#else
/* Linux */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern struct atomic_notifier_head panic_notifier_list;
static struct notifier_block heart_panic_blk;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct notifier_block heart_stop_blk;
#endif

#if defined(__linux__)
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
static inline void diag_ipc_memcpy_toio(volatile void __iomem *to, const void *from, size_t count)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const uint8_t *f = from;
    size_t i = 0;
    for (i = 0; i < count; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        memcpy_toio(to + i, (const void *)(f + i), sizeof(uint8_t));
    }
}

static inline void diag_ipc_memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    uint8_t *t = to;
    size_t i = 0;
    for (i = 0; i < count; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        memcpy_fromio((void *)(t + i), from + i, sizeof(uint8_t));
    }
}
#elif defined(__QNX__)
static inline void diag_ipc_memcpy_toio(volatile void __iomem *to, const void *from, size_t count)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const uint8_t *f = from;
    size_t i = 0;
    for (i = 0; i < count; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        iowrite8(*(f + i), to + i);
    }
}
static inline void diag_ipc_memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    uint8_t *t = to;
    size_t i = 0;
    for (i = 0; i < count; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
    *(t + i) = ioread8(from + i);
    }
}
#endif

static int32_t heart_send = A_M_HEART_ALLOW_SEND;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct dentry *debug_heart = NULL;
extern uint32_t diag_ipc_checksum(uint8_t *buf, uint32_t len);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t g_diag_cf_instance;

static void acore_mcu_heart_ipc_send(struct heart_msg *hh_msg)
{
    uint8_t *heart_buf = NULL;
    int32_t ret;

    ret = hb_ipc_acquire_buf(g_diag_cf_instance, ACORE_MCU_HEART_CHANNEL, HEART_IPC_SIZE, &heart_buf);
    if (ret < 0) {
        osal_pr_info("[%s, %d]hb_ipc_acquire_buf(ins[%d], ch[%d]) failed: %d\n", __func__, __LINE__,
                g_diag_cf_instance, ACORE_MCU_HEART_CHANNEL, ret);
        return;
    }
    hh_msg->checksum = diag_ipc_checksum((uint8_t *)hh_msg, (uint32_t)sizeof(struct heart_msg));
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    diag_ipc_memcpy_toio((void *)heart_buf, (void *)hh_msg, sizeof(struct heart_msg));
    ret = hb_ipc_send(g_diag_cf_instance, ACORE_MCU_HEART_CHANNEL, heart_buf, sizeof(struct heart_msg));
    if (ret < 0) {
        osal_pr_err("[%s:%d]hb_ipc_send(ins[%d], ch[%d]) failed: %d\n", __func__, __LINE__,
                g_diag_cf_instance, ACORE_MCU_HEART_CHANNEL, ret);
        return;
    }
}

#ifdef __linux__
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int acore_heart_panic_notify(struct notifier_block *this, unsigned long event, void *ptr)
{
    struct heart_msg h_msg = {0};

    //Panic, Notify rcore stop to check acore heartbeat
    osal_pr_warn("[%s, %d]Panic! Notify mcu to stop heartbeat check!\n", __func__, __LINE__);
    h_msg.heart_state = HEARTBEAT_PANIC;
    acore_mcu_heart_ipc_send(&h_msg);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(acore_heart_panic_notify);


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int acore_heart_stop_notify(struct notifier_block *this, unsigned long event, void *ptr)
{
    struct heart_msg h_msg = {0};

    //Panic, Notify rcore stop to check acore heartbeat
    osal_pr_warn("[%s, %d]Shutdown! Notify mcu to stop heartbeat check!\n", __func__, __LINE__);
    h_msg.heart_state = HEARTBEAT_STOP;
    acore_mcu_heart_ipc_send(&h_msg);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(acore_heart_stop_notify);
#endif /* Linux */

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void acore_heart_stop(void)
{
    struct heart_msg h_msg = {0};

    //Notify rcore stop to check acore heartbeat
    osal_pr_warn("[%s, %d]Stop, Notify mcu to stop heartbeat check!\n", __func__, __LINE__);
    h_msg.heart_state = HEARTBEAT_STOP;
    acore_mcu_heart_ipc_send(&h_msg);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(acore_heart_stop);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void acore_heart_start(void)
{
    struct heart_msg h_msg = {0};

    //Notify rcore restart to check acore heartbeat
    h_msg.heart_state = HEARTBEAT_START;
    acore_mcu_heart_ipc_send(&h_msg);
    osal_pr_warn("[%s, %d]Start, Notify mcu to start heartbeat check!\n", __func__, __LINE__);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(acore_heart_start);

void heartbeat_handle_cb(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf,
    uint64_t size)
{
    struct heart_msg hh_msg;
    int32_t ret = 0;
//  uint32_t checksum;

    diag_ipc_memcpy_fromio((uint8_t *)&hh_msg, buf, sizeof(struct heart_msg));
    ret = hb_ipc_release_buf(instance, chan_id, buf);
    if(ret != 0) {
        osal_pr_err("[%s, %d]hb_ipc_release_buf(ins[%d], ch[%d]) failed: %d\n", __func__, __LINE__,
            g_diag_cf_instance, ACORE_MCU_HEART_CHANNEL, ret);
    }
#if 0
    checksum = diag_ipc_checksum((uint8_t*)&hh_msg, (uint32_t)sizeof(struct heart_msg));
    if (checksum != hh_msg.checksum) {
        osal_pr_err("[%s, %d]Rcore heart-msg checksum failed! R_checksum:%d, A_get_checksum:%u\n",
            __func__, __LINE__, hh_msg.checksum, checksum);
    }
#endif
    hh_msg.h_msg.answer = hh_msg.h_msg.seed1 + hh_msg.h_msg.seed2;
    hh_msg.heart_state = HEARTBEAT_RUNTIME;
    if (heart_send == A_M_HEART_ALLOW_SEND)
        acore_mcu_heart_ipc_send(&hh_msg);
    else
        osal_pr_err("[%s, %d]Stop to send Rcore heartbeat seed1:%d, seed2:%d\n", __func__, __LINE__, hh_msg.h_msg.seed1, hh_msg.h_msg.seed2);
    return;
}

static int acore_mcu_status_show(void *data, u64 *val)
{
    return 0;
}

static int acore_mcu_heart_stop_send(void *data, u64 val)
{
    heart_send = A_M_HEART_NOT_ALLOW_SEND;
    osal_pr_warn("[%s, %d]warn! stop acore to mcu heartbeat send!\n", __func__, __LINE__);
    return 0;
}

static int acore_mcu_heart_restart_send(void *data, u64 val)
{
    heart_send = A_M_HEART_ALLOW_SEND;
    osal_pr_warn("[%s, %d]warn! restart acore to mcu heartbeat send!\n", __func__, __LINE__);
    return 0;
}

static int acore_mcu_heart_shutdown(void *data, u64 val) {
    acore_heart_stop();
    return 0;
}

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(status_attribute, acore_mcu_status_show, NULL, "%llu\n");
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(stop_attribute, NULL, acore_mcu_heart_stop_send, "%llu\n");
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(shutdown_attribute, NULL, acore_mcu_heart_shutdown, "%llu\n");
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
DEFINE_SIMPLE_ATTRIBUTE(restart_attribute, NULL, acore_mcu_heart_restart_send, "%llu\n");

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
int32_t acore_mcu_heart_debug_init(void)
{
    debug_heart = debugfs_create_dir("AM_heart", NULL);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_status", 0644, debug_heart, NULL, &status_attribute);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_stop", 0644, debug_heart, NULL, &stop_attribute);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_shutdown", 0644, debug_heart, NULL, &shutdown_attribute);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    debugfs_create_file("AM_heart_restart", 0644, debug_heart, NULL, &restart_attribute);
    osal_pr_info("[%s, %d]acore_mcu_heart_debug_init successfully\n", __func__, __LINE__);
    return 0;
}

#ifdef __linux__
static void acore_mcu_heart_debug_deinit(void)
{
    debugfs_remove_recursive(debug_heart);
}

static int32_t acore_mcu_heart_probe(struct platform_device *pdev)
{
    int32_t ret;

    /* acore mcu init */
    (void)acore_mcu_heart_debug_init();
    acore_heart_start();
    /* Registe panic_heart_handler, so it can notify Rcore to stop checking heartbeat when cpu panic*/
    heart_panic_blk.notifier_call = acore_heart_panic_notify;
    atomic_notifier_chain_register(&panic_notifier_list, &heart_panic_blk);
    heart_stop_blk.notifier_call = acore_heart_stop_notify;
    ret = register_reboot_notifier(&heart_stop_blk);
    if (ret) {
        osal_pr_err("Failed to register reboot notifier: %d\n", ret);
        return ret;
    }
    return 0;
}

static int32_t acore_mcu_heart_remove(struct platform_device *pdev)
{
    struct heart_msg h_msg = {0};

    acore_mcu_heart_debug_deinit();
    h_msg.heart_state = HEARTBEAT_STOP;
    acore_mcu_heart_ipc_send(&h_msg);
    return 0;
}

static int32_t acore_mcu_heart_suspend(struct device *dev)
{
    struct heart_msg h_msg = {0};

    //send suspend to mcu
    h_msg.heart_state = HEARTBEAT_SUSPEND;
    acore_mcu_heart_ipc_send(&h_msg);
    osal_pr_info("(acore rcore heart)suspend success\n");
    return 0;
}

static int32_t acore_mcu_heart_resume(struct device *dev)
{
    struct heart_msg h_msg = {0};

    //send suspend to mcu
    h_msg.heart_state = HEARTBEAT_RESUME;
    acore_mcu_heart_ipc_send(&h_msg);
    osal_pr_info("(acore rcore heart)resume success\n");
    return 0;
}

static const struct of_device_id of_acore_mcu_heart_match[] = {
    { .compatible = "hobot,acore_mcu_heart", },
    { /* sentinel */ }
};

static const struct dev_pm_ops acore_mcu_heart_pm_ops = {
    .suspend        = acore_mcu_heart_suspend,
    .resume         = acore_mcu_heart_resume,
};

MODULE_DEVICE_TABLE(of, of_acore_mcu_heart_match);
static struct platform_driver acore_mcu_heart_driver = {
    .probe            = acore_mcu_heart_probe,
    .remove           = acore_mcu_heart_remove,
    .driver = {
        .name        = "acore_mcu_heart",
        .of_match_table = of_acore_mcu_heart_match,
        .pm = &acore_mcu_heart_pm_ops,
    },
};

module_platform_driver(acore_mcu_heart_driver);
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");
#endif /* Linux */
