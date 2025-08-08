/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include <stdio.h>
#include <pthread.h>
#include <mqueue.h>
#include <errno.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/eventfd.h>

static int32_t efd;
static fd_set rfds;

/**
 * @NO{S20E02C01I}
 * @brief Get the fchm_info from diag driver
 *
 * @param[in] fchm_info
 * @param[out] fchm_info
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
// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static int32_t stl_get_fchm_diag(struct diag_fchm_info *info)
{
    int32_t  flags;
    int32_t fd;
    int32_t ret;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags = (int32_t)O_CREAT | (int32_t)O_TRUNC | (int32_t)O_RDWR;
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    struct diag_fchm_info info_from;
    ret = osal_ioctl(fd, IOCS_GET_FCHM_INFO, &info_from, sizeof(info_from));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev error\n");
        close(fd);
        return -2;
    }

    info->module_id = info_from.module_id;
    info->fchm_id = info_from.fchm_id;
    info->fchm_err_code = info_from.fchm_err_code;
    info->fchm_fault_index = info_from.fchm_fault_index;

    close(fd);
    return 0;
}


/**
 * @NO{S20E02C01I}
 * @brief init the eventfd of stl
 *
 * @param[in] None
 * @param[out] None
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
// coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static void stl_eventfd_init(void)
{
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    efd = eventfd(0, 1);
    if (efd == -1) {
        pr_err("eventfd");
        return;
    }
    FD_ZERO(&rfds);
    if (efd < FD_SETSIZE) {
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
        FD_SET(efd, &rfds);
    } else {
        pr_err("Error: efd value %d is out of range\n", efd);
    }
    return;
}

/**
 * @NO{S20E02C01I}
 * @brief Set Stl Service Status Function
 *
 * @param[in] testcase_num
 * @param[in] testcase_result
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
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static int32_t diag_set_case_result(uint8_t testcase_num, int8_t testcase_result)
{
    struct diag_hal_case test_info;
    int32_t fd;
    int32_t ret;
    int32_t  flags;

    if (testcase_result > 1) {
        pr_err("testcase_result error\n");
        return -1;
    }
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags = (int32_t)O_CREAT | (int32_t)O_TRUNC | (int32_t)O_RDWR;
    // first of all, test kernel to diag app.
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    test_info.caes_result = testcase_result;
    test_info.case_num = testcase_num;

    ret = osal_ioctl(fd, IOCS_SEND_CASE_RESULT, &test_info, sizeof(test_info));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev error\n");
        close(fd);
        return -1;
    }

    close(fd);
    return 0;
}


/**
 * @NO{S20E02C01I}
 * @brief The func of the inject_err_thread
 *
 * @param[in] args
 * @param[out] args
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static int32_t diag_inform_app_ready_ok(void) {
    int32_t fd;
    int32_t ret;
    uint8_t cmd;
    int32_t  flags;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags = (int32_t)O_CREAT | (int32_t)O_TRUNC | (int32_t)O_RDWR;
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    ret = osal_ioctl(fd, IOCS_REPORT_APP_READY_OK, &cmd, sizeof(cmd));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev error\n");
        close(fd);
        return -1;
    }

    close(fd);
    return 0;
}

/**
* @NO{S20E02C01I}
* @brief Get period_permit
*
* @param[in] period_permit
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
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static int32_t diag_get_period_permit(struct diaglib_period_permit *permit_info)
{
    int32_t fd;
    int32_t ret;
    int32_t  flags;
    struct diaglib_period_permit ppermit;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags = (int32_t)O_CREAT | (int32_t)O_TRUNC | (int32_t)O_RDWR;
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }
    ppermit.module_id = permit_info->module_id;
    ret = osal_ioctl(fd, IOCS_GET_PERIOD_PERMIT, &ppermit, sizeof(ppermit));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev error, IOCS_GET_PERIOD_PERMIT\n");
        close(fd);
        return -1;
    }
    close(fd);
    permit_info->all_period_permit = ppermit.all_period_permit;
    permit_info->period_time = ppermit.period_time;
    permit_info->module_permit = ppermit.module_permit;
    return 0;
}

/**
 * @NO{S20E02C01I}
 * @brief The func of the testlib_exe_thread
 *
 * @param[in] args
 * @param[out] args
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *testlib_exe_thread(void *args)
{
    struct diaglib_period_permit period_t = {0};
    int32_t ret;

    period_t.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    period_t.period_time = DIAG_DEFAULT_PERIOD_CHECK_TIME;            // Default value 100ms
    while (1) {
        ret = diag_get_period_permit(&period_t);
        if (ret != 0) {
            pr_err("diag_get_period_permit error!\n");
            break;
        }
        if (period_t.all_period_permit == (uint32_t)TURN_OFF_STL_PERIOD_CHECK) {
            usleep(DIAG_DEFAULT_TIME);
            continue;
        }
        user_stl_periodic_check();
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        usleep(period_t.period_time * 1000);
    }
    return NULL;
}

/**
 * @NO{S20E02C01I}
 * @brief The func of the inject_err_thread
 *
 * @param[in] args
 * @param[out] args
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *inject_err_thread(void *args)
{
    struct user_stl_func stl_info;
    int32_t ret;

    while (1) {
        ret = hb_receive_inject_err(&stl_info);
        if (ret == 0) {
            pr_debug("inject_err_thread, module_id:%d, magic1_id:%d, magic2_id:%d, err_source_id:%d\n",
                stl_info.module_id, stl_info.fchm_info.fchm_id, stl_info.fchm_info.fchm_err_code, stl_info.source_id);
            ret = user_stl_inject(&stl_info);
            if (0 != ret) {
                pr_err("user_stl_inject failed, module_id:%d\n", stl_info.module_id);
            }
        }
    }
}


/**
* @NO{S20E02C01I}
* @brief Notify stl_service preparation OK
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
static int32_t diag_inform_diag_ready_ok(void)
{
    struct stl_service_info stl_service;
    int32_t  flags;
    int32_t fd;
    int32_t ret;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags = (int32_t)O_CREAT | (int32_t)O_TRUNC | (int32_t)O_RDWR;
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        pr_err("open diag dev error\n");
        return -1;
    }

    stl_service.pidd = getpid();
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
    stl_service.event_fd = efd;
    pr_info(" stl service pid:%d, eventfd:%d\n", stl_service.pidd, stl_service.event_fd);
    ret = osal_ioctl(fd, IOCS_REPORT_APP_READY_OK, &stl_service, sizeof(stl_service));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev error\n");
        close(fd);
        return -1;
    }
    close(fd);
    return 0;
}


/**
 * @NO{S20E02C01I}
 * @brief Thread parameter settings
 *
 * @param[in] attr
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
static int32_t thread_attr_mask(pthread_attr_t *attr)
{
    struct sched_param param;

    pthread_attr_init(attr);
    pthread_attr_setinheritsched(attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(attr, SCHED_RR);
    param.sched_priority = 40;
    pthread_attr_setschedparam(attr, &param);
    return 0;
}


/**
 * @NO{S20E02C01I}
 * @brief The func of the kernel_diag_thread
 *
 * @param[in] args
 * @param[out] args
 *
 * @return None
 *
 * @data_read None
 * @data_updated None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static void *kernel_diag_thread(void *args)
{
    struct user_stl_func stl_info = {0};
    struct diag_fchm_info info;
    struct timespec ts;
    uint64_t eftd_ctr;
    int retval;
    ssize_t s;

    (void)stl_eventfd_init();
    (void)diag_inform_diag_ready_ok();

    pr_info("kernel_diag_thread begin!\n");
    while (1) {
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        retval = select(efd + 1, &rfds, NULL, NULL, NULL);
        //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
        s = read(efd, &eftd_ctr, sizeof(uint64_t));
        (void)stl_get_fchm_diag(&info);
#if defined(__QNX__)
        (void)clock_gettime(CLOCK_MONOTONIC, &ts);
#else
        (void)clock_gettime(CLOCK_BOOTTIME, &ts);
#endif
        pr_warn("[A][time_2 :%ld s, %ld ms] [U] stl_service get fchm info, module_id:%d (%d, %d, %d) \n",
            ts.tv_sec, ts.tv_nsec / 1000000, info.module_id, info.fchm_id, info.fchm_err_code, info.fchm_fault_index);
        stl_info.module_id = info.module_id;
        stl_info.fchm_info.fchm_id = info.fchm_id;
        stl_info.fchm_info.fchm_err_code = info.fchm_err_code;
        stl_info.fchm_info.fchm_fault_sequence = info.fchm_fault_index;
        handle_fchm_err(&stl_info);
    }
}
