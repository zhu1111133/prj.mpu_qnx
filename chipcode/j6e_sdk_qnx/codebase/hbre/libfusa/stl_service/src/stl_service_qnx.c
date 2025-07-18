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

#include "stl_service_qnx.h"
#include "test_libs.h"
#include "stl_service.h"

static pthread_t testlib_exe_id;

static struct diaglib_period_permit period_t = {0};

void stl_service_set_period_permit(struct diaglib_period_permit *set_period_permit) {
    period_t.all_period_permit = set_period_permit->all_period_permit;
    if(set_period_permit->period_time != 0U)
        period_t.period_time = set_period_permit->period_time; 
    printf("stl_service set period permit [%s] period_time [%d]\n", 
                (period_t.all_period_permit == (uint32_t)1)? "Open":"Close",
                period_t.period_time);
    return;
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
    period_t.all_period_permit = (uint32_t)TURN_OFF_STL_PERIOD_CHECK;
    period_t.period_time = DIAG_DEFAULT_PERIOD_CHECK_TIME;            // Default value 100ms
    while (1) {
        if (period_t.all_period_permit == (uint32_t)TURN_OFF_STL_PERIOD_CHECK) {
            usleep(DIAG_DEFAULT_TIME);
            continue;
        }
        user_stl_periodic_check();
        if (period_t.period_time == 0U) {
                period_t.period_time = DIAG_DEFAULT_PERIOD_CHECK_TIME;            // Default value 100ms
        }
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        usleep(period_t.period_time * 1000);
    }
	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return NULL;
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
    int32_t ret;
    pr_info("stl_service_exec begin\n");

    ret = pthread_create(&testlib_exe_id,
             NULL,
             testlib_exe_thread,
             NULL);
    if (0 != ret) {
        return -1;
    }

    (void)user_stl_init();
    (void)user_stl_selfcheck();
    usleep(330000);
    (void)diag_inform_check_stl_result();
    stl_set_stl_status(STL_OFF_SELFCHECK);
    pr_info("stl_service_exec successfully\n");
    return 0;
}

/**
 * @NO{S20E02C01I}
 * @brief Deinit stl_service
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
int32_t stl_service_deinit(void)
{
    int32_t ret = 0;
    void *p = NULL;

    pthread_cancel(testlib_exe_id);
    pthread_join(testlib_exe_id, &p);
    user_stl_deinit();

    (void)stl_service_sta_set(DIAGDRIVER_STOPWORK);
    return ret;
}
