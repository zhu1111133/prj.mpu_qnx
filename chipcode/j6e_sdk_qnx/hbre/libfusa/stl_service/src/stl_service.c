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

#include "osal.h"
#include "test_libs.h"

#include "watchdog.h"

#include "stl_service.h"
#include "diag_lib_internal.h"
#include "diag_lib_osal.h"

static int32_t efd;
// static fd_set rfds;
static pthread_t testlib_exe_id;
static pthread_t kernel_diag_id;
static pthread_t inject_diag_id;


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
 * @brief The func of handle fchm_err
 *
 * @param[in] struct user_stl_func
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
void handle_fchm_err(struct user_stl_func* stl_info)
{
    int32_t stl_status;
    int32_t ret = 0;

    stl_status = stl_get_stl_status();
    if (STL_ON_SELFCHECK == stl_status) {
        ret = user_stl_clear(stl_info);
        if (ret) {
            pr_err("user_stl_clear failed! module_id:%d\n", stl_info->module_id);
            return;
        }
        ret = hb_set_fchm_error_switch(stl_info->fchm_info.fchm_id, stl_info->fchm_info.fchm_err_code,
            TURN_ON_DETECTION);
        return;
    }
    ret = user_stl_handle(stl_info);
    if (ret) {
        pr_err("user_stl_handle failed!module_id:%d\n", stl_info->module_id);
        return;
    }
}


#if 0
/**
 * @NO{S20E02C01I}
 * @brief Set acore_pwm_period
 *
 * @param[in] pwm_period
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
int32_t diag_set_acore_pwm_period(uint64_t pwm_period)
{
    uint64_t set_pwm_period = pwm_period;
    int32_t fd;
    int32_t ret;
    uint32_t flags;

    flags = (uint32_t)O_CREAT | (uint32_t)O_TRUNC | (uint32_t)O_RDWR;
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        return -1;
    }

    ret = osal_ioctl(fd, IOCS_SET_ACORE_PWM, (uint64_t *)(&set_pwm_period));
    if (ret < 0) {
        pr_err("osal_ioctl IOCS_SET_ACORE_PWM diag dev error\n");
        close(fd);
        return -2;
    }
    close(fd);
    return 0;
}
#endif
/**
 * @NO{S20E02C01I}
 * @brief Inform to check the result of stl_selfcheck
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
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static int32_t diag_inform_check_stl_result(void)
{
    int32_t  flags;
    int32_t fd;
    int32_t ret;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    flags = (int32_t)O_CREAT | (int32_t)O_TRUNC | (int32_t)O_RDWR;
    if ((fd = open("/dev/diag_dev", flags)) < 0) {
        return -1;
    }

    ret = osal_ioctl(fd, IOCS_INFORM_CHECK_STL_RESULT, NULL, 0);
    if (ret < 0) {
        pr_err("osal_ioctl IOCS_SET_ACORE_PWM diag dev error\n");
        close(fd);
        return -2;
    }
    close(fd);
    return 0;
}

/**
 * @NO{S20E02C01I}
 * @brief Init stl_service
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
//coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
int32_t stl_service_init(void)
{
    int32_t ret;

    pr_info("stl_service_init\n");
    ret = diaglib_mq_create();
    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS], ## violation reason SYSSW_V_22.9_01
    if (ret != 0) {
        pr_err("create inject_mq failed\n");
        return -1;
    }
    pr_info("stl_service_init successfully!\n");
    return 0;
}


/**
 * @NO{S20E02C01I}
 * @brief Exec stl_service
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
int32_t stl_service_exec(void)
{
    pthread_attr_t kd_attr;
    int32_t ret;
    void *p = NULL;

    pr_info("stl_service_exec begin\n");
#if defined __linux__
    thread_attr_mask(&kd_attr);
    ret = pthread_create(&kernel_diag_id,
                 &kd_attr,
                 kernel_diag_thread,
                 NULL);
    if (0 != ret) {
        return -1;
    }
    ret = pthread_create(&inject_diag_id,
                 NULL,
                 inject_err_thread,
                 NULL);
    if (0 != ret) {
        pthread_cancel(kernel_diag_id);
        pthread_join(kernel_diag_id, &p);
        return -1;
    }

    ret = pthread_create(&testlib_exe_id,
             NULL,
             testlib_exe_thread,
             NULL);
    if (0 != ret) {
        pthread_cancel(inject_diag_id);
        pthread_join(inject_diag_id, &p);
        pthread_cancel(kernel_diag_id);
        pthread_join(kernel_diag_id, &p);
        return -1;
    }
#elif defined __QNX__
    ret = pthread_create(&testlib_exe_id,
             NULL,
             testlib_exe_thread,
             NULL);
    if (0 != ret) {
        return -1;
    }
#endif

    (void)user_stl_init();
    (void)user_stl_selfcheck();
    usleep(330000);
    (void)diag_inform_check_stl_result();
    stl_set_stl_status(STL_OFF_SELFCHECK);
    pr_info("stl_service_exec successfully\n");
    return 0;
}
