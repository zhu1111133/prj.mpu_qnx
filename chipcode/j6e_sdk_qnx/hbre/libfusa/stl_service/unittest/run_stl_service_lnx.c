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
#include <stdint.h>
#include <signal.h>
#include <errno.h>
#include "stl_service.h"

static void stop_stl_service(int32_t signo)
{
    stl_service_deinit();
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
int main(void)
{
    int32_t ret;

    ret = stl_service_init();
    if (0 != ret) {
        pr_err("stl_service_init error\n");
        return -1;
    }
    ret = stl_service_exec();
    if (0 != ret) {
        pr_err("stl_service_exec error\n");
        return -2;
    }
    //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    signal(SIGINT, stop_stl_service);
    while (1) {
        sleep(10);
    }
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
    pthread_cancel(kernel_diag_id);
    pthread_join(kernel_diag_id, &p);
    pthread_cancel(inject_diag_id);
    pthread_join(inject_diag_id, &p);
    user_stl_deinit();
    //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    (void)diaglib_mq_destroy();
    (void)stl_service_sta_set(DIAGDRIVER_STOPWORK);
    return ret;
}
