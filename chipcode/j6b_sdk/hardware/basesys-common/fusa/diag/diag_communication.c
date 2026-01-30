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

#if defined __QNX__
#include <ipc_os.h>
#include <hb_ipc_interface.h>
#include "diag_qnx.h"
#else
#include <linux/sysfs.h>
#include <linux/fs.h>
#include <linux/time.h>
#include <asm/io.h>
#include <linux/hwspinlock.h>
#include <linux/hobot_diag.h>
#include <linux/delay.h>
#include <net/sock.h>
#include <net/netlink.h>
#include "../../mailbox/ipc/common/hb_ipc_interface.h"
#endif

#include "diag_communication.h"
#include "../acore_heart/acore_mcu_heart.h"

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t g_diag_cf_instance;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t g_diag_ncf_instance;
#if defined __QNX__
extern void memcpy_toio(volatile void __iomem *to, const void *from, long count);
#endif
#if 0
#define MINOR_VERSION   1
#define J6_AJOR_VERSION 2
static void diag_cover_info_to_payload(struct diag_msg *dmsg, uint16_t fchm_id,
    uint16_t fchm_err_code, uint32_t fchm_fault_sequence, uint8_t *payload)
{
    int32_t i;

    for (i = 0; i < MAX_PAYLOAD_SIZE; i++) {
        dmsg->data.payload[i] = payload[i];
    }

    /* Fixed occupied space */
    dmsg->data.payload[120] = (uint8_t)((fchm_fault_sequence & (uint16_t)0xFF00) >> 8);
    dmsg->data.payload[121] = (uint8_t)(fchm_fault_sequence & (uint16_t)0xFF);
    dmsg->data.payload[122] = (uint8_t)((fchm_id & (uint16_t)0xFF00) >> 8);
    dmsg->data.payload[123] = (uint8_t)(fchm_id & (uint16_t)0xFF);
    dmsg->data.payload[124] = (uint8_t)((fchm_err_code & (uint16_t)0xFF00) >> 8);
    dmsg->data.payload[125] = (uint8_t)(fchm_err_code & (uint16_t)0xFF);
//  dmsg->data.payload[126] = (uint8_t)MINOR_VERSION;
    dmsg->data.payload[127] = (uint8_t)J6_AJOR_VERSION;
}

static uint32_t diag_checksum(const struct diag_msg_data *data, uint8_t env)
{
    uint32_t sum = 0;
    int32_t i;

    if (data != NULL) {
        sum = data->module_id;
        sum += data->event_id;
        sum += data->event_sta;
        sum += data->sec;
        sum += data->msec;
        sum += data->fchm_err_code;
        sum += data->event_level;
        if (env == 1U) {
            sum += data->env_len;
            for (i = 0; i < NET_PAYLOAD_SIZE; i++) {
                sum += data->payload[i];
            }
        }
    }
    return sum;
}
#endif

#if defined(__linux__)
static inline void diag_memcpy_toio(volatile void __iomem *to, const void *from, size_t count)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const uint8_t *f = from;
    size_t i = 0;
    for (i = 0; i < count; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        memcpy_toio(to + i, (const void *)(f + i), sizeof(uint8_t));
    }
}

static inline void diag_memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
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
static inline void diag_memcpy_toio(volatile void __iomem *to, const void *from, size_t count)
{
    //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
    const uint8_t *f = from;
    size_t i = 0;
    for (i = 0; i < count; i++) {
        //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
        iowrite8(*(f + i), to + i);
    }
}
static inline void diag_memcpy_fromio(void *to, const volatile void __iomem *from, size_t count)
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

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
uint32_t diag_ipc_checksum(uint8_t *buf, uint32_t len)
{
    uint32_t ret = 0;
    uint32_t i;

    for (i = 0; i < len; i++)
    {
        ret += (uint32_t)buf[i];
        ret %= 0xFFFFFFFF;
    }
    ret = ~ret;
    return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
EXPORT_SYMBOL(diag_ipc_checksum);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void rcore_event_log_show(struct diag_event_ipcmsg *dmsg)
{
    int8_t stl_location;
    ktime_t ns;
    int64_t ms;

    /* record inject ncf error result successfully */
    diag_add_inject_result(dmsg->d_msg.module_id, dmsg->d_msg.event_id, dmsg->d_msg.event_status,
        dmsg->d_msg.event_level, dmsg->d_msg.fchm_id, dmsg->d_msg.fchm_err_code);
    ns = ktime_get_boottime();
    ms = ktime_to_ms(ns);
    stl_location = diag_get_stl_location(dmsg->d_msg.module_id);
    if (stl_location == (int8_t)USER_SPACE_STL) {
        diag_warn(print_switch, "[A][%s :%lld s, %lld ms] [U] Ack from Rcore recv_%s_msg: %d-%d-%s-%s (%d, %d, %d)\n",
            ((dmsg->d_msg.event_status == (uint8_t)EventStaFail) ? "time_6" : "time_10"),  ms / 1000,
             ms % 1000, EVENT_STA_SHOW(dmsg->d_msg.event_status), dmsg->d_msg.module_id,
            dmsg->d_msg.event_id, EVENT_LEVEL_SHOW(dmsg->d_msg.event_level), EVENT_STA_SHOW(dmsg->d_msg.event_status),
            dmsg->d_msg.fchm_id, dmsg->d_msg.fchm_err_code, dmsg->d_msg.fchm_fault_sequence);
        return;
    }
    diag_warn(print_switch, "[A][%s :%lld s, %lld ms] [K] Ack from Rcore recv_%s_msg: %d-%d-%s-%s (%d, %d, %d)\n",
        ((dmsg->d_msg.event_status == (uint8_t)EventStaFail) ? "time_4" : "time_7"), ms / 1000,
        ms % 1000, EVENT_STA_SHOW(dmsg->d_msg.event_status), dmsg->d_msg.module_id,
        dmsg->d_msg.event_id, EVENT_LEVEL_SHOW(dmsg->d_msg.event_level), EVENT_STA_SHOW(dmsg->d_msg.event_status),
        dmsg->d_msg.fchm_id, dmsg->d_msg.fchm_err_code, dmsg->d_msg.fchm_fault_sequence);
    return;
}

static void event_ncf_cb_show(uint8_t *arg, int32_t instance, int32_t chan_id, uint8_t *buf,
    uint64_t size)
{
    struct diag_event_ipcmsg dmsg;
    int32_t ret;

    if (buf == NULL) {
        osal_pr_err("[%s:%d]buf is NULL\n", __func__, __LINE__);
        return;
    }
    if (size != sizeof(struct diag_event_ipcmsg)) {
        diag_warn(print_switch, "[%s:%d]size(%llu) is wrong\n", __func__, __LINE__, size);
        return;
    }
    diag_memcpy_fromio((void *)&dmsg, (const void *)buf, sizeof(struct diag_event_ipcmsg));
    rcore_event_log_show(&dmsg);
    ret = hb_ipc_release_buf(instance, chan_id, buf);
    if(ret != 0) {
        diag_warn(print_switch, "[%s, %d]hb_ipc_release_buf(ins[%d], ch[%d]) problem: %d\n",
            __func__, __LINE__, g_diag_ncf_instance, 0, ret);
    }
    return;
}

static void event_cf_cb_show(uint8_t *arg, int32_t instance, int32_t chan_id,
    uint8_t *buf, uint64_t size)
{
    struct diag_event_ipcmsg dmsg;
    int32_t ret;

    if (buf == NULL) {
        diag_err(print_switch, "[%s:%d]buf is NULL\n", __func__, __LINE__);
        return;
    }
    if (size != sizeof(struct diag_event_ipcmsg)) {
        diag_err(print_switch, "[%s:%d]size(%llu) is wrong\n", __func__, __LINE__, size);
        return;
    }
    diag_memcpy_fromio((void *)&dmsg, (const void *)buf, sizeof(struct diag_event_ipcmsg));
    rcore_event_log_show(&dmsg);
    ret = hb_ipc_release_buf(instance, chan_id, buf);
    if(ret != 0) {
        diag_err(print_switch, "[%s, %d]hb_ipc_release_buf(ins[%d], ch[%d]) problem: %d\n",
            __func__, __LINE__, g_diag_cf_instance, 0, ret);
    }
    return;
}

static struct ipc_pool_info ipc_cf_event_shm_cfg_buf_pools0[] = {
    {
        .num_bufs = CF_EVENT_IPC_NUM, //2
        .buf_size = EVENT_IPC_SIZE,   //64
    },
};

static struct ipc_pool_info heart_ipc_shm_cfg_buf_pools0[] = {
    {
        .num_bufs = HEART_IPC_BUF_NUM, //8
        .buf_size = HEART_IPC_SIZE,    //32
    },
};

static struct ipc_pool_info ipc_ncf_event_shm_cfg_buf_pools0[] = {
    {
        .num_bufs = NCF_EVENT_IPC_NUM, //32
        .buf_size = EVENT_IPC_SIZE,    //64
    },
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct ipc_channel_info ipc_ncf_event_shm_cfg_channels0[] = {
    {
        .num_pools = 1,
        .pools = ipc_ncf_event_shm_cfg_buf_pools0,
        .recv_callback = event_ncf_cb_show,
        .userdata = NULL,
    },
};

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
static struct ipc_channel_info ipc_cf_event_shm_cfg_channels0[] = {
    {
        .num_pools = 1,
        .pools = heart_ipc_shm_cfg_buf_pools0,
        .recv_callback = heartbeat_handle_cb,
        .userdata = NULL,
    },
    {
        .num_pools = 1,
        .pools = ipc_cf_event_shm_cfg_buf_pools0,
        .recv_callback = event_cf_cb_show,
        .userdata = NULL,
    }
};

static osal_atomic_t ncf_ipc_init_status;
static osal_atomic_t cf_ipc_init_status;
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_event_to_msg(struct diag_event_ipcmsg *dmsg,
    struct diag_module_event *event)
{
    dmsg->d_msg.module_id = event->event.module_id;
    dmsg->d_msg.event_id = event->event.event_id;
    dmsg->d_msg.event_level = event->event.event_level;
    dmsg->d_msg.event_status = event->event.event_status;
    dmsg->d_msg.fchm_id = event->event.fchm_err.fchm_id;
    dmsg->d_msg.fchm_err_code = event->event.fchm_err.fchm_err_code;
    dmsg->d_msg.fchm_fault_sequence = event->event.fchm_err.fchm_fault_sequence;
    dmsg->d_msg.sec = event->event.sec;
    dmsg->d_msg.msec = event->event.msec;
    memcpy(dmsg->d_msg.payload, event->event.payload, MAX_PAYLOAD_SIZE);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_cf_event_ipc_send(struct diag_module_event *d_event)
{
    union fusa_ipcmsg dmsg;
    uint8_t *cf_buf = NULL;
    int32_t ret;
    int8_t stl_location;

    if (NULL == d_event) {
        diag_err(print_switch, "[%s:%d]event is NULL\n", __func__, __LINE__);
        return -1;
    }
    if (osal_atomic_read(&cf_ipc_init_status) != IPC_INIT_OK) {
        diag_err(print_switch, "[%s:%d]cf_ipc_init is not OK\n", __func__, __LINE__);
        return -2;
    }
    ret = hb_ipc_acquire_buf(g_diag_cf_instance, CF_EVENT_CHAN_ID, EVENT_IPC_SIZE, &cf_buf);
    if (ret < 0 || cf_buf == NULL) {
        diag_err(print_switch, "[%s, %d]hb_ipc_acquire_buf(ins[%d], ch[%d]) problem: %d\n",
            __func__, __LINE__, g_diag_cf_instance, CF_EVENT_CHAN_ID, ret);
        return ret;
    }
    stl_location = diag_get_stl_location(d_event->event.module_id);
    if (stl_location == (int8_t)USER_SPACE_STL) {
        dmsg.diag_event.msg_type = FUSA_USER_EVENT;
    } else {
        dmsg.diag_event.msg_type = FUSA_KERNEL_EVENT;
    }
    diag_event_to_msg(&dmsg.diag_event, d_event);
    dmsg.diag_event.checksum = diag_ipc_checksum((uint8_t*)&dmsg.diag_event,
        (uint32_t)sizeof(struct diag_event_ipcmsg));
    diag_memcpy_toio((void *)cf_buf, (const void *)&dmsg, sizeof(union fusa_ipcmsg));
    ret = hb_ipc_send(g_diag_cf_instance, CF_EVENT_CHAN_ID, cf_buf, sizeof(union fusa_ipcmsg));
    if (ret < 0) {
        diag_err(print_switch, "[%s:%d]hb_ipc_send(ins[%d], ch[%d]) problem: %d\n", __func__,
            __LINE__, g_diag_cf_instance, CF_EVENT_CHAN_ID, ret);
        return ret;
    }
    diag_debug(print_switch, "[%s:%d]hb_ipc_send succ! moduleid:%d, eventid:%d\n", __func__,
        __LINE__, dmsg.diag_event.d_msg.module_id, dmsg.diag_event.d_msg.event_id);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(diag_cf_event_ipc_send);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
int32_t diag_ncf_event_ipc_send(struct diag_module_event *d_event)
{
    union fusa_ipcmsg dmsg;
    uint8_t *ncf_buf = NULL;
    int32_t ret;
    int8_t stl_location;

    if (NULL == d_event) {
        diag_err(print_switch, "[%s:%d]event is NULL\n", __func__, __LINE__);
        return -1;
    }
    if (osal_atomic_read(&ncf_ipc_init_status) != IPC_INIT_OK) {
        diag_err(print_switch, "[%s:%d]ncf_ipc_init is not OK\n", __func__, __LINE__);
        return -2;
    }
    ret = hb_ipc_acquire_buf(g_diag_ncf_instance, NCF_EVENT_CHAN_ID, EVENT_IPC_SIZE, &ncf_buf);
    if (ret != 0 || ncf_buf == NULL) {
        diag_err(print_switch, "[%s, %d]hb_ipc_acquire_buf(ins[%d], ch[%d]) problem: %d\n",
            __func__, __LINE__, g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ret);
        return ret;
    }

    stl_location = diag_get_stl_location(d_event->event.module_id);
    if (stl_location == (int8_t)USER_SPACE_STL) {
        dmsg.diag_event.msg_type = FUSA_USER_EVENT;
    } else {
        dmsg.diag_event.msg_type = FUSA_KERNEL_EVENT;
    }
    diag_event_to_msg(&dmsg.diag_event, d_event);
    dmsg.diag_event.checksum = diag_ipc_checksum((uint8_t*)&dmsg.diag_event,
        (uint32_t)sizeof(struct diag_event_ipcmsg));
    diag_memcpy_toio((void *)ncf_buf, (const void *)&dmsg, sizeof(union fusa_ipcmsg));
    ret = hb_ipc_send(g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ncf_buf, sizeof(union fusa_ipcmsg));
    if (ret != 0) {
        diag_err(print_switch, "[%s:%d]hb_ipc_send(ins[%d], ch[%d]) problem: %d\n",
            __func__, __LINE__, g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ret);
        return ret;
    }
    diag_debug(print_switch, "[%s:%d]hb_ipc_send succ! moduleid:%d, eventid:%d\n", __func__, __LINE__,
            dmsg.diag_event.d_msg.module_id, dmsg.diag_event.d_msg.event_id);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(diag_ncf_event_ipc_send);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t diag_start_ipc_send(void)
{
    union fusa_ipcmsg dmsg;
    uint8_t *buf = NULL;
    int32_t ret;

    if (osal_atomic_read(&ncf_ipc_init_status) != IPC_INIT_OK) {
        osal_pr_err("[%s:%d]ncf_ipc_init_status is not OK\n", __func__, __LINE__);
        return -1;
    }
    ret = hb_ipc_acquire_buf(g_diag_ncf_instance, NCF_EVENT_CHAN_ID, EVENT_IPC_SIZE, &buf);
    if (ret < 0 || buf == NULL) {
        osal_pr_info("[%s, %d]hb_ipc_acquire_buf(ins[%d], ch[%d]) problem: %d\n", __func__, __LINE__,
            g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ret);
        return ret;
    }
    dmsg.diag_start.msg_type = FUSA_DIAG_START;
    dmsg.diag_start.checksum = diag_ipc_checksum((uint8_t*)&dmsg.diag_start,
        (uint32_t)sizeof(struct diag_start_ipcmsg));
    diag_memcpy_toio((void *)buf, (void *)&dmsg, sizeof(union fusa_ipcmsg));
    ret = hb_ipc_send(g_diag_ncf_instance, NCF_EVENT_CHAN_ID, buf, sizeof(union fusa_ipcmsg));
    if (ret < 0) {
        osal_pr_err("[%s:%d]hb_ipc_send(ins[%d], ch[%d]) problem: %d\n", __func__, __LINE__,
            g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ret);
        return ret;
    }
    osal_pr_info("[%s:%d]diag_start_ipc_send successfully!\n", __func__, __LINE__);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(diag_start_ipc_send);

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_bistend_ipc_send(void)
{
    union fusa_ipcmsg dmsg;
    uint8_t *buf = NULL;
    int32_t ret;

    if (osal_atomic_read(&ncf_ipc_init_status) != IPC_INIT_OK) {
        osal_pr_err("[%s:%d]ncf_ipc_init_status is not OK\n", __func__, __LINE__);
        return -1;
    }
    ret = hb_ipc_acquire_buf(g_diag_ncf_instance, NCF_EVENT_CHAN_ID, EVENT_IPC_SIZE, &buf);
    if (ret < 0 || buf == NULL) {
        osal_pr_info("[%s, %d]hb_ipc_acquire_buf(ins[%d], ch[%d]) failed: %d\n", __func__, __LINE__,
            g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ret);
        return ret;
    }
    dmsg.bist_end.msg_type = FUSA_BIST_END;
    dmsg.bist_end.checksum = diag_ipc_checksum((uint8_t*)&dmsg, (uint32_t)sizeof(struct bist_end_ipcmsg));
    diag_memcpy_toio((void *)buf, (void *)&dmsg, sizeof(union fusa_ipcmsg));
    ret = hb_ipc_send(g_diag_ncf_instance, NCF_EVENT_CHAN_ID, buf, sizeof(union fusa_ipcmsg));
    if (ret < 0) {
        osal_pr_err("[%s:%d]hb_ipc_send(ins[%d], ch[%d]) problem: %d\n", __func__, __LINE__,
            g_diag_ncf_instance, NCF_EVENT_CHAN_ID, ret);
        return ret;
    }
    osal_pr_info("[%s:%d]diag_bistend_ipc_send successfully!\n", __func__, __LINE__);
    return 0;
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(diag_bistend_ipc_send);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t diag_acore_mcu_ipc_init(int32_t instance)
{
    int32_t instance_cfg = 0;
    int32_t ret;
    static struct ipc_instance_cfg acore_mcu_event_instances[] = {
        {
            /* ncf event(cpu=>mcu) */
            .timeout = 100,
            .trans_flags = 0x5,
            .mbox_chan_idx = 14,
            .custom_cfg = {
                .data_local_addr  = 0,
                .data_remote_addr = 0,
                .data_size  = 0,
                .ctrl_local_addr = 0,
                .ctrl_remote_addr = 0,
                .ctrl_size = 0,
                .num_chans = 1,
                .chans = ipc_ncf_event_shm_cfg_channels0,
            },
        },
        {
            /* cf event(cpu=>mcu) */
            .timeout = 100,
            .trans_flags = 0x0,
            .mbox_chan_idx = 13,
            .custom_cfg = {
                .data_local_addr  = 0,
                .data_remote_addr = 0,
                .data_size  = 0,
                .ctrl_local_addr = 0,
                .ctrl_remote_addr = 0,
                .ctrl_size = 0,
                .num_chans  = 2,
                .chans  = ipc_cf_event_shm_cfg_channels0,
            },
        },
    };

    if (instance == g_diag_cf_instance) {
        instance_cfg = 1;
        acore_mcu_event_instances[instance_cfg].mbox_chan_idx = g_diag_cf_instance;
    } else {
        instance_cfg = 0;
        acore_mcu_event_instances[instance_cfg].mbox_chan_idx = g_diag_ncf_instance;
    }
    ret = hb_ipc_open_instance(instance, &acore_mcu_event_instances[instance_cfg]);
    if (ret < 0) {
        osal_pr_err("[%s, %d]hb_ipc_open_instance(ins[%d]) problem: %d\n", __func__, __LINE__, instance, ret);
        return ret;
    }
    ret = hb_ipc_is_remote_ready(instance);
    if (ret < 0) {
        (void)hb_ipc_close_instance(instance);
        osal_pr_err("[%s, %d]hb_ipc_is_remote_ready (ins[%d]) problem: %d\n", __func__, __LINE__, instance, ret);
        return ret;
    }
    if (instance == g_diag_ncf_instance)
        osal_atomic_set(&ncf_ipc_init_status, IPC_INIT_OK);
    if (instance == g_diag_cf_instance)
        osal_atomic_set(&cf_ipc_init_status, IPC_INIT_OK);
    return 0;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
void diag_event_ipc_init(void)
{
    int32_t ret;

    ret = diag_acore_mcu_ipc_init(g_diag_ncf_instance);
    if (ret < 0) {
        osal_pr_err("[%s, %d]diag_acore_mcu_ipc_init(ins[%d]) problem: %d\n", __func__, __LINE__, g_diag_ncf_instance, ret);
    }
    ret = diag_acore_mcu_ipc_init(g_diag_cf_instance);
    if (ret < 0) {
        osal_pr_err("[%s, %d]diag_acore_mcu_ipc_init(ins[%d]) problem: %d\n", __func__, __LINE__, g_diag_cf_instance, ret);
    }
    osal_pr_info("[%s, %d]acore to mcu ipc init successfully!\n", __func__, __LINE__);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(diag_event_ipc_init);

static int32_t diag_acore_mcu_ipc_deinit(int32_t instance)
{
    int32_t ret;

    if (instance == g_diag_ncf_instance)
        osal_atomic_set(&ncf_ipc_init_status, IPC_INIT_NOT_OK);
    if (instance == g_diag_cf_instance)
        osal_atomic_set(&cf_ipc_init_status, IPC_INIT_NOT_OK);
    ret = hb_ipc_close_instance(instance);
    return ret;
}

void diag_event_ipc_deinit(void)
{
    diag_acore_mcu_ipc_deinit(g_diag_ncf_instance);
    diag_acore_mcu_ipc_deinit(g_diag_cf_instance);
    osal_pr_info("[%s, %d]acore to mcu ipc deinit successfully!\n", __func__, __LINE__);
}
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
EXPORT_SYMBOL(diag_event_ipc_deinit);

MODULE_DESCRIPTION("Diagnose driver for Hobot J6");
MODULE_AUTHOR("zhe01.zhang@horizon.auto");
MODULE_LICENSE("GPL");


