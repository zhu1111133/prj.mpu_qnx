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
#include <osal.h>   
#include "hobot_diag.h"
#include "diag.h"

extern int32_t stl_common_probe(struct platform_device *pdev);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
osal_waitqueue_t stl_service_call;
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
osal_atomic_t stl_service_num;

#define STL_SERVICE_FILE    "/dev/stl_service"
#define STL_END_CLEAR_CB    13
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static void* handle_stl_service(void *arg) {
	int32_t ret_r;
    int32_t fd = 0;
    struct diag_fchm_info to_user_fchm_info = {0};
    osal_waitqueue_init(&stl_service_call);
    osal_atomic_set(&stl_service_num, 0);
	while (1) {
        //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_02
        ret_r = osal_wait_event_interruptible(stl_service_call, osal_atomic_read(&stl_service_num) > 0);
        if (ret_r) {
            osal_pr_err("[%s, %d] stl_wait_selfcheck faild\n", __func__, __LINE__);
        }

        fd = open(STL_SERVICE_FILE, O_RDWR);
        if (fd < 0) {
            osal_pr_err("[%s, %d] open STL_SERVICE_FILE faild\n", __func__, __LINE__);
            return NULL;
        }

        diag_out_fchm_kfifo(&to_user_fchm_info);

        ret_r = osal_ioctl(fd, IOCS_GET_FCHM_INFO, &to_user_fchm_info, sizeof(struct diag_fchm_info));
        if (ret_r != 0) {
            if(ret_r == STL_END_CLEAR_CB) {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
                (void)diag_fchm_detect_storm_judge(to_user_fchm_info.fchm_id, to_user_fchm_info.fchm_err_code, FCHM_INT_ON);
            } else {
                osal_pr_err("[%s, %d] module_id %d ioctl IOCS_GET_FCHM_INFO faild\n", __func__, __LINE__, to_user_fchm_info.module_id);
            }
        }

        osal_atomic_dec(&stl_service_num);
        close(fd);
    }
	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
    return NULL;
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
int32_t stl_qnx_init(void) {
    struct platform_device *pdev;
    pthread_t pth_handle_stl_service;
    pthread_attr_t pattr;

    pdev = qnx_drv_register_device(NULL, "hobot,stl-common-driver", stl_common_probe);
    if (pdev == NULL) {
        osal_pr_warn("hobot,stl-common-driver DTS empty\n");
    }

    pthread_attr_init(&pattr);
    pthread_attr_setstacksize(&pattr, FUSA_QNX_THREAD_STACK_SIZE);

    if (pthread_create(&pth_handle_stl_service, &pattr, handle_stl_service, NULL) != 0) {
        osal_pr_err("Create handle_stl_service error\n");
        return -1;
    }
    (void)pthread_setname_np(pth_handle_stl_service, "handle_stl_service_qnx");

    return 0;
}