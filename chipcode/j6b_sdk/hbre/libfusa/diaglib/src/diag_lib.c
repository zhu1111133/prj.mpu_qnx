/*
 * Horizon Robotics
 *
 *  Copyright (C) 2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include "logging.h"
#include <string.h>
#include <sys/ioctl.h>
#include "../include/diag_lib_internal.h"
#include "../include/diag_lib.h"
#include "../include/diag_lib_osal.h"
#ifdef __QNX__
#include "../include/diag_lib_id_qnx.h"
#endif

static int32_t send_switch = 1;

#define EVENT_STA_SHOW(x) ((x) == (uint8_t)EventStaFail ) ? "Occur":"Fixed"
#define EVENT_TIME_SHOW(x) ((x) == (uint8_t)EventStaFail ) ? "time_3":"time_7"
#define EVENT_LEVEL_SHOW(x) ((x) == (uint8_t)NCF_LEVEL ) ? "NCF":"CF"

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief show the arg of user_msg
 *
 * @param[in] send_kernel_msg: struct diag_user_msg
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static void diag_user_msg_show(struct diag_user_msg *send_kernel_msg)
{
    struct timespec ts;
#ifdef __QNX__
    (void)clock_gettime(CLOCK_MONOTONIC, &ts);
#else
    (void)clock_gettime(CLOCK_BOOTTIME, &ts);
#endif
    pr_warn("[A][%s :%ld s, %ld ms] [U] stl_service Rcv_%s_msg: %d-%d-%s-%s (%d, %d, %d) \n",
        EVENT_TIME_SHOW(send_kernel_msg->event_status), ts.tv_sec, ts.tv_nsec / 1000000,
        EVENT_STA_SHOW(send_kernel_msg->event_status), send_kernel_msg->module_id,
        send_kernel_msg->event_id, EVENT_LEVEL_SHOW(send_kernel_msg->event_level),
        EVENT_STA_SHOW(send_kernel_msg->event_status), send_kernel_msg->fchm_id,
        send_kernel_msg->fchm_err_code, send_kernel_msg->fchm_fault_sequence);
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief check the arg of fchm_info
 *
 * @param[in] send_kernel_msg: struct diag_user_msg
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t diag_user_check_fchm(struct diag_user_msg *send_kernel_msg)
{
    if (send_kernel_msg->fchm_err_code != (uint16_t)0xffff) {
        if (send_kernel_msg->fchm_id == (uint16_t)0 || send_kernel_msg->fchm_id >= (uint16_t)FchmId_Mcu  ||
            send_kernel_msg->fchm_err_code == (uint16_t)0) {
            pr_err("[check fchm]invalid user msg, moduleid:%d, event_id:%d, event_level:%d, event_sta:%d, magic1_id:%d,"
                "magic2_id:%d, fchm_fault_sequence%d\n", send_kernel_msg->module_id, send_kernel_msg->event_id,
                send_kernel_msg->event_level, send_kernel_msg->event_status, send_kernel_msg->fchm_id,
                send_kernel_msg->fchm_err_code, send_kernel_msg->fchm_fault_sequence);
            return -2;
        }
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief check the arg of user_msg
 *
 * @param[in] send_kernel_msg: struct diag_user_msg
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t diag_user_check_arg(struct diag_user_msg *send_kernel_msg)
{
    int32_t ret;

    if (send_kernel_msg->module_id == (uint16_t)0 ||
        send_kernel_msg->event_level < (uint8_t)NCF_LEVEL || send_kernel_msg->event_level > (uint8_t)CF_LEVEL ||
        send_kernel_msg->event_id == (uint16_t)0 ||
        send_kernel_msg->event_status < (uint8_t)EventStaSuccess || send_kernel_msg->event_status >
        (uint8_t)EventStaFail) {
        pr_err("[check arg1]invalid user msg, moduleid:%d, event_id:%d, event_level:%d, event_sta:%d, magic1_id:%d"
            ", magic2_id:%d, fchm_fault_sequence%d\n", send_kernel_msg->module_id, send_kernel_msg->event_id,
            send_kernel_msg->event_level, send_kernel_msg->event_status, send_kernel_msg->fchm_id,
            send_kernel_msg->fchm_err_code, send_kernel_msg->fchm_fault_sequence);
        return -1;
    }
    ret = diag_user_check_fchm(send_kernel_msg);
    return ret;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief send event switch
 *
 * @param[in] send_switch
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t diag_send_switch(int32_t sendswitch)
{
    int32_t fd;
    int32_t ret;

    send_switch  = sendswitch;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("[diag_send_switch]open diag dev error\n");
        return -2;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_SEND_SWITCH, &send_switch, sizeof(int32_t));
    if (ret < 0) {
        pr_err("[diag_send_switch]osal_ioctl diag dev IOCS_SEND_SWITCH error, ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Report event API
 *
 * @param[in] send_kernel_msg: struct diag_user_msg
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t diag_report_diag_driver_msg(struct diag_user_msg *send_kernel_msg)
{
    int32_t fd;
    int32_t ret;

    /* Determine if the event reporting function is supported, 2:close send; 1:open send */
    if (send_switch == 2) {
        return 0;
    }
    ret = diag_user_check_arg(send_kernel_msg);
    if (ret != 0) {
        pr_err("diag_user_check_arg failed, ret:%d\n", ret);
        return ret;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return -3;
    }
    diag_user_msg_show(send_kernel_msg);
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_USER_EVENT_INFO, send_kernel_msg, sizeof(struct diag_user_msg));

    if (ret < 0) {
        pr_err("osal_ioctl diag dev error, ret:%d\n", ret);
        close(fd);
        return -4;
    }

    close(fd);
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Report event for J5
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event_id
 * @param[in] event_level: enum diag_event_level
 * @param[in] event_status: enum diag_event_status
 * @param[in] fchm_id: l2_fchm num
 * @param[in] fchm_err_code: error code
 * @param[in] fchm_fault_sequence: errcode sequence
 * @param[in] flags: None
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_diaglib_report_event(uint16_t module_id, uint16_t event_id, enum diag_event_level event_level, enum diag_event_status event_status,
    uint16_t fchm_id, uint16_t fchm_err_code, uint16_t fchm_fault_sequence, uint8_t flags)
{
    struct diag_user_msg send_kernel_msg = {0};
    int32_t ret;

    send_kernel_msg.module_id = module_id;
    send_kernel_msg.event_id = event_id;
    send_kernel_msg.event_level = (uint8_t)event_level;
    send_kernel_msg.event_status = (uint8_t)event_status;
    send_kernel_msg.fchm_id = fchm_id;
    send_kernel_msg.fchm_err_code = fchm_err_code;
    send_kernel_msg.fchm_fault_sequence = fchm_fault_sequence;
    ret = diag_report_diag_driver_msg(&send_kernel_msg);
    return ret;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Report event with payload for J5
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event_id
 * @param[in] event_level: enum diag_event_level
 * @param[in] event_status: enum diag_event_status
 * @param[in] fchm_id: l2_fchm num
 * @param[in] fchm_err_code: error code
 * @param[in] fchm_fault_sequence: errcode sequence
 * @param[in] flags: None
 * @param[in] payload: payload info
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_PARAM:SUPPRESS], ## violation reason SYSSW_V_HIS_PARAM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_diaglib_report_event_with_payload(uint16_t module_id, uint16_t event_id, enum diag_event_level event_level, enum diag_event_status event_status,
    uint16_t fchm_id, uint16_t fchm_err_code, uint16_t fchm_fault_sequence, uint8_t flags, uint8_t payload[DIAGLIB_EVENT_PAYLOAD_MAXSIZE])
{
    struct diag_user_msg send_kernel_msg = {0};
    int32_t ret;

    send_kernel_msg.module_id = module_id;
    send_kernel_msg.event_id = event_id;
    send_kernel_msg.event_level = (uint8_t)event_level;
    send_kernel_msg.event_status = (uint8_t)event_status;
    send_kernel_msg.fchm_id = fchm_id;
    send_kernel_msg.fchm_err_code = fchm_err_code;
    send_kernel_msg.fchm_fault_sequence = fchm_fault_sequence;
    memcpy(send_kernel_msg.payload, payload, DIAGLIB_EVENT_PAYLOAD_MAXSIZE);
    ret = diag_report_diag_driver_msg(&send_kernel_msg);
    return ret;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief report hardware(with FCHM error) event with payload for internal users
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: (uint8_t)NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: (uint8_t)EventStaSuccess=1, (uint8_t)EventStaFail=2
 * @param[in] fchm_info: struct fchm_info
 * @param[in] payload: Users can carry information with payload[16]
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_send_hardware_event_payload(uint16_t module_id, uint16_t event_id,
                                                    uint8_t event_level, uint8_t event_status,
                                                    struct fchm_err *err,
                                                    uint8_t payload[MAX_PAYLOAD_SIZE])
{
    struct diag_user_msg msg;
    int32_t ret;

    if (NULL == err) {
        pr_err("[hb_send_hardware_event_payload]fchm_info is NULL \n");
        return -2;
    }
    if (payload == NULL) {
        pr_err("[%s, %d]payload is NULL\n", __func__, __LINE__);
        return -9;
    }

    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = event_level;
    msg.event_status = event_status;
    msg.fchm_id = err->fchm_id;
    msg.fchm_err_code = err->fchm_err_code;
    msg.fchm_fault_sequence = err->fchm_fault_sequence;
    memcpy(msg.payload, payload, MAX_PAYLOAD_SIZE);
    ret = diag_report_diag_driver_msg(&msg);
    if (ret != 0) {
        pr_err("[hb_send_hardware_event_payload]diag_report_diag_driver_msg failed\n");
        return -2;
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief report hardware(with FCHM error) event for internal users
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: (uint8_t)NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: (uint8_t)EventStaSuccess=1, (uint8_t)EventStaFail=2
 * @param[in] fchm_info: struct fchm_info
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_send_hardware_event(uint16_t module_id, uint16_t event_id, uint8_t event_level,
                                         uint8_t event_status, struct fchm_err *err)
{
    struct diag_user_msg msg;
    int32_t ret;

    if (NULL == err) {
        pr_err("[hb_send_hardware_event]fchm_info is NULL \n");
        return -2;
    }

    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = event_level;
    msg.event_status = event_status;
    msg.fchm_id = err->fchm_id;
    msg.fchm_err_code = err->fchm_err_code;
    msg.fchm_fault_sequence = err->fchm_fault_sequence;
    memset(msg.payload, 0, ENV_PAYLOAD_SIZE);
    ret = diag_report_diag_driver_msg(&msg);
    if (ret != 0) {
        pr_err("[hb_send_hardware_event]diag_report_diag_driver_msg failed\n");
        return -2;
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief report software(without FCHM error) event with payload for internal users
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: (uint8_t)NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: (uint8_t)EventStaSuccess=1, (uint8_t)EventStaFail=2
 * @param[in] payload: Users can carry information with payload[16]
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_send_software_event_payload(uint16_t module_id, uint16_t event_id, uint8_t event_level,
                                                    uint8_t event_status, uint8_t payload[MAX_PAYLOAD_SIZE])
{
    struct diag_user_msg msg;
    int32_t ret;

    if (payload == NULL) {
        pr_err("[%s, %d]payload is NULL\n", __func__, __LINE__);
        return -9;
    }

    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = event_level;
    msg.event_status = event_status;
    msg.fchm_id = 0xffff;
    msg.fchm_err_code = 0xffff;
    msg.fchm_fault_sequence = 0xffff;
    memcpy(msg.payload, payload, ENV_PAYLOAD_SIZE);
    ret = diag_report_diag_driver_msg(&msg);
    if (ret != 0) {
        pr_err("[hb_send_software_event_payload]diag_report_diag_driver_msg failed\n");
        return -2;
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief report software(without FCHM Error) event for internal users
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_level: (uint8_t)NCF_LEVEL=1, CF_LEVEL=2
 * @param[in] event_status: (uint8_t)EventStaSuccess=1, (uint8_t)EventStaFail=2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_send_software_event(uint16_t module_id, uint16_t event_id,
                                       uint8_t event_level, uint8_t event_status)
{
    struct diag_user_msg msg;
    int32_t ret;

    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = event_level;
    msg.event_status = event_status;
    msg.fchm_id = 0xffff;
    msg.fchm_err_code = 0xffff;
    msg.fchm_fault_sequence = 0xffff;
    memset(msg.payload, 0, ENV_PAYLOAD_SIZE);
    ret = diag_report_diag_driver_msg(&msg);
    if (ret != 0) {
        pr_err("[hb_send_software_event]diag_report_diag_driver_msg failed\n");
        return -2;
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief report event for external customers
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_status: (uint8_t)EventStaSuccess=1, (uint8_t)EventStaFail=2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_diag_send_event(uint16_t module_id, uint16_t event_id, uint8_t event_status)
{
    struct diag_user_msg msg;
    int32_t ret;

#ifdef __QNX__
    if (module_id < (uint16_t)ModuleDiag_APPMax) {
        pr_err("[%s, %d]module_id is wrong, the range of moduleid: 0x1FFF - 0xFFFF\n", __func__, __LINE__);
        return DIAGLIB_EINVAL;
    }
#else
    if (module_id < (uint16_t)ModuleDiag_KernelMax) {
        pr_err("[%s, %d]module_id is wrong, the range of moduleid: 0x0FFF - 0xFFFF\n", __func__, __LINE__);
        return DIAGLIB_EINVAL;
    }
#endif
    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = (uint8_t)NCF_LEVEL;
    msg.event_status = event_status;
    msg.fchm_id = 0xffff;
    msg.fchm_err_code = 0xffff;
    msg.fchm_fault_sequence = 0xffff;
    memset(msg.payload, 0, ENV_PAYLOAD_SIZE);
    ret = diag_report_diag_driver_msg(&msg);
    if (ret != 0) {
        pr_err("[hb_diag_send_event]diag_report_diag_driver_msg failed\n");
        return ret;
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief report event for external customers with payload
 *
 * @param[in] module_id: module id
 * @param[in] event_id: event id
 * @param[in] event_status: (uint8_t)EventStaSuccess=1, (uint8_t)EventStaFail=2
 * @param[in] payload: Users can carry information with payload[16]
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_diag_send_event_payload(uint16_t module_id, uint16_t event_id, uint8_t event_status,
                                            uint8_t payload[DIAGLIB_EVENT_PAYLOAD_MAXSIZE])
{
    struct diag_user_msg msg;
    int32_t ret;

    if (payload == NULL) {
        pr_err("[%s, %d]payload is NULL\n", __func__, __LINE__);
        return DIAGLIB_PAYLOAD_NULL;
    }

#ifdef __QNX__
    if (module_id < (uint16_t)ModuleDiag_APPMax) {
        pr_err("[%s, %d]module_id is wrong, the range of moduleid: 0x1FFF - 0xFFFF\n", __func__, __LINE__);
        return DIAGLIB_EINVAL;
    }
#else
    if (module_id < (uint16_t)ModuleDiag_KernelMax) {
        pr_err("[%s, %d]module_id is wrong, the range of moduleid: 0x0FFF - 0xFFFF\n", __func__, __LINE__);
        return DIAGLIB_EINVAL;
    }
#endif

    msg.module_id = module_id;
    msg.event_id = event_id;
    msg.event_level = (uint8_t)NCF_LEVEL;
    msg.event_status = event_status;
    msg.fchm_id = 0xffff;
    msg.fchm_err_code = 0xffff;
    msg.fchm_fault_sequence = 0xffff;
    memcpy(msg.payload, payload, DIAGLIB_EVENT_PAYLOAD_MAXSIZE);
    ret = diag_report_diag_driver_msg(&msg);
    if (ret != 0) {
        pr_err("[hb_diag_send_event_payload]diag_report_diag_driver_msg failed\n");
        return ret;
    }
    return 0;
}


/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Switch fchm_err_code detection
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[in] on_off_flag: FCHM_INT_ON = 1, FCHM_INT_OFF = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_set_fchm_error_switch(uint16_t fchm_id, uint16_t fchm_err_code, enum fchm_turn_sta turn_state)
{
    struct switch_fchm_info info;
    int32_t fd;
    int32_t ret;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("[hb_set_fchm_error_switch]open diag dev error\n");
        return -2;
    }
    info.fchm_id = fchm_id;
    info.fchm_err_code = fchm_err_code;
    info.switch_flag = (uint8_t)turn_state;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_ERRCODE_SWITCH, &info, sizeof(struct switch_fchm_info));
    if (ret < 0) {
        pr_err("[hb_set_fchm_error_switch]osal_ioctl diag dev error, IOCS_ERRCODE_SWITCH ret:%d\n", ret);
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}


/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Switch fchm_err_code detection
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[in] on_off_flag: FCHM_INT_ON = 1, FCHM_INT_OFF = 2
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_open_clear_fchm_switch(uint16_t fchm_id, uint16_t fchm_err_code)
{
    struct switch_fchm_info info;
    int32_t fd;
    int32_t ret;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("[hb_open_clear_fchm_switch]open diag dev error\n");
        return -2;
    }
    info.fchm_id = fchm_id;
    info.fchm_err_code = fchm_err_code;
    info.switch_flag = (uint8_t)TURN_ON_DETECTION;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_CLEAR_ERRCODE_SWITCH, &info, sizeof(struct switch_fchm_info));
    if (ret < 0) {
        pr_err("[hb_open_clear_fchm_switch]osal_ioctl diag dev error, IOCS_ERRCODE_SWITCH ret:%d\n", ret);
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Switch fchm_err_code detection
 *
 * @param[in] fchm_id: fchm id with l1_fchm
 * @param[in] fchm_err_code: fchm error code with l2_fchm
 * @param[in] core: enum fchm_ans_core
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_set_fchm_answer_core(uint16_t fchm_id, uint16_t fchm_err_code, uint8_t ans_core)
{
    struct core_fchm_info info;
    int32_t fd;
    int32_t ret;

    if (fchm_id == (uint16_t)0 || fchm_id >= (uint16_t)FchmId_Mcu  || ans_core > (uint8_t)RCORE_ANS) {
        pr_err("[hb_set_fchm_answer_core]wrong para, magic1_id:%d, ans_core:%d\n", fchm_id, ans_core);
        return -1;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("[hb_set_fchm_answer_core]open diag dev error\n");
        return -2;
    }
    info.fchm_id = fchm_id;
    info.fchm_err_code = fchm_err_code;
    info.core = ans_core;
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    ret = osal_ioctl(fd, IOCS_ERRCODE_ANS_CORE, &info, sizeof(struct core_fchm_info));
    if (ret < 0) {
        pr_err("[hb_set_fchm_answer_core]osal_ioctl diag dev error, IOCS_ERRCODE_ANS_CORE ret:%d\n", ret);
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Lock/Unlock stl_uio
 *
 * @param[in] module_id: module id
 * @param[in] uio_lock: uio_lock flag
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t stl_uio_lock(uint16_t module_id, uint16_t lock)
{
    struct uio_lock uio_info;
    int32_t fd;
    int32_t ret;

    if (module_id >= (uint16_t)ModuleDiag_KernelMax) {
        pr_err("[stl_uio_lock]wrong para, module_id:%d\n", module_id);
        return -1;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/diag_dev", O_RDWR, 0666)) < 0) {
        pr_err("[stl_uio_lock]open diag dev error\n");
        return -2;
    }
    uio_info.module_id = module_id;
    uio_info.lock_flag = lock;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_UIO_LOCK, &uio_info, sizeof(struct uio_lock));
    if (ret < 0) {
        pr_err("[stl_uio_lock]osal_ioctl diag dev error, IOCS_UIO_LOCK ret:%d\n", ret);
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Lock stl_uio
 *
 * @param[in] module_id: module id
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_stl_uio_lock(uint16_t module_id)
{
    int32_t ret;

    ret = stl_uio_lock(module_id, UIO_LOCK);
    pr_debug("[hb_stl_uio_lock]module_id:%d, uio_lock! ret:%d\n",
        module_id, ret);
    return ret;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Unlock stl_uio
 *
 * @param[in] module_id: module id
 * @param[out] None
 *
 * @retval 0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_stl_uio_unlock(uint16_t module_id)
{
    int32_t ret;

    ret = stl_uio_lock(module_id, UIO_UNLOCK);
    pr_debug("[hb_stl_uio_unlock]module_id:%d, uio_unlock! ret:%d\n",
        module_id, ret);
    return ret;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Regmap read
 *
 * @param[in] module_id: module id
 * @param[in] offset: offset addr
 * @param[out] None
 *
 * @retval >= 0: mean the value of sysreg!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_regmap_read(uint16_t module_id, uint32_t offset)
{
    struct hb_regmap_info info;
    uint32_t val = 0;
    int32_t fd;
    int32_t ret;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/hb_regmap", O_RDWR, 0666)) < 0) {
        pr_err("[hb_regmap_read]open hb_regmap error\n");
        return -2;
    }
    info.module_id = module_id;
    info.offset = offset;
    info.val = 0;
    info.ret_status = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_REGMAP_READ, &info, sizeof(struct hb_regmap_info));
    if (ret < 0) {
        pr_err("[hb_regmap_read]osal_ioctl hobot regmap error, IOCS_REGMAP_READ ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    val = info.val;
    if (info.ret_status != REGMAP_SUCC) {
        pr_err("[hb_regmap_read] (moduleid:%d)regmap read failed! ret:%d\n", module_id,
            info.ret_status);
        return -4;
    }
    return (int32_t)val;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Regmap write
 *
 * @param[in] module_id: module id
 * @param[in] offset: offset addr
 * @param[in] val: the value of write
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_regmap_write(uint16_t module_id, uint32_t offset, uint32_t val)
{
    struct hb_regmap_info info;
    int32_t fd;
    int32_t ret;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/hb_regmap", O_RDWR, 0666)) < 0) {
        pr_err("[hb_regmap_write]open hb_regmap error\n");
        return -2;
    }

    info.module_id = module_id;
    info.offset = offset;
    info.val = val;
    info.ret_status = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_REGMAP_WRITE, &info, sizeof(struct hb_regmap_info));
    if (ret < 0) {
        pr_err("[hb_regmap_write]osal_ioctl hobot regmap error, IOCS_REGMAP_WRITE ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    if (info.ret_status != REGMAP_SUCC) {
        pr_err("[hb_regmap_write](moduleid:%d)regmap write failed! ret:%d\n", module_id,
            info.ret_status);
        return -4;
    }
    return 0;
}

/**
 * @NO{S20E02C02}
 * @ASIL{B}
 * @brief Regmap write
 *
 * @param[in] module_id: module id
 * @param[in] offset: offset addr
 * @param[in] mask: mask bit
 * @param[in] val: the value of write
 * @param[out] None
 *
 * @retval =0: mean succ!
 * @retval <0: mean fail!
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_regmap_write_bits(uint16_t module_id, uint32_t offset, uint32_t mask, uint32_t val)
{
    struct hb_regmap_info info;
    int32_t fd;
    int32_t ret;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    if ((fd = open("/dev/hb_regmap", O_RDWR, 0666)) < 0) {
        pr_err("[hb_regmap_write_bits]open hb_regmap error\n");
        return -2;
    }

    info.module_id = module_id;
    info.offset = offset;
    info.mask = mask;
    info.val = val;
    info.ret_status = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_REGMAP_BIT_WRITE, &info, sizeof(struct hb_regmap_info));
    if (ret < 0) {
        pr_err("[hb_regmap_write_bits]osal_ioctl hobot regmap error, IOCS_REGMAP_BIT_WRITE ret:%d\n", ret);
        close(fd);
        return -3;
    }
    close(fd);
    if (info.ret_status != REGMAP_SUCC) {
        pr_err("[hb_regmap_write_bits] (moduleid:%d)regmap write bits failed! ret:%d\n", module_id,
            info.ret_status);
        return -4;
    }
    return 0;
}
