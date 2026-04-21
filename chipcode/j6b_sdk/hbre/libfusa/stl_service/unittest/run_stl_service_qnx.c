//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * SPDX-License-Identifier: LicenseRef-HorizonRobotics-Proprietary
 */
#include <stdio.h>
#include <stdint.h>
#include <signal.h>
#include <errno.h>

#include "stl_service_qnx.h"
#include "stl_service.h"
#include "diag_lib_osal.h"
#include "diag_lib_internal.h"
#include "hobot-uio.h"
#include "diag_lib.h"
#include "qnx_cdev.h"
#include "test_libs.h"

#define PATH_NAME_LEN_DIAG 32
struct hobot_stl_service_os {
	char name[PATH_NAME_LEN_DIAG];
    //coverity[misra_c_2012_rule_5_7_violation:SUPPRESS],  ## violation reason SYSSW_V_5.7_01
	struct qnx_cdev cdev;
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct hobot_stl_service_os os_stl_service;

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t user_stl_inject(struct user_stl_func *stl_info);

static int32_t stl_service_open(struct inode *inode_t, struct file *file_t)
{
    return 0;
}

static int32_t stl_service_close(struct inode *inode_t, struct file *file_t)
{
    return 0;
}

static int32_t handle_fchm_err_qnx(struct user_stl_func* stl_info)
{
    int32_t stl_status;
    int32_t ret = 0;

    stl_status = stl_get_stl_status(stl_info->module_id);
    if (STL_ON_SELFCHECK == stl_status) {
        ret = user_stl_clear(stl_info);
        if (ret) {
            pr_err("user_stl_clear failed! module_id:%d\n", stl_info->module_id);
            return ret;
        }
        ret = STL_END_CLEAR_CB;
        return ret;
    }
    ret = user_stl_handle(stl_info);
    if (ret) {
        pr_err("user_stl_handle failed!module_id:%d\n", stl_info->module_id);
        return ret;
    }

    return ret;
}

//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static long stl_service_ioctl(struct file *file_t, uint32_t cmd, unsigned long arg) {
    struct user_stl_func stl_info;
    struct timespec ts;
    int32_t ret = 0;
    int32_t stl_status;
    switch (cmd) {
        case IOCS_GET_FCHM_INFO: {
            struct diag_fchm_info info;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
            if (osal_copy_from_app(&info, (void __user *)arg, sizeof(struct diag_fchm_info))) {
                pr_err("[%s, %d]: IOCS_GET_FCHM_INFO error\n", __func__, __LINE__);
				ret = -EINVAL;
                break;
			}
            (void)clock_gettime(CLOCK_MONOTONIC, &ts);
            pr_info("[A][time_2 :%ld s, %ld ms] [U] stl_service get fchm info, module_id:%d (%d, %d, %d) \n",
                ts.tv_sec, ts.tv_nsec / 1000000, info.module_id, info.fchm_id, info.fchm_err_code, info.fchm_fault_index);
            stl_info.module_id = info.module_id;
            stl_info.fchm_info.fchm_id = info.fchm_id;
            stl_info.fchm_info.fchm_err_code = info.fchm_err_code;
            stl_info.fchm_info.fchm_fault_sequence = info.fchm_fault_index;
            ret = handle_fchm_err_qnx(&stl_info);
            break;
        }
        case IOCS_INJECT_CB: {
            //struct user_stl_func stl_info;
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
            if (osal_copy_from_app(&stl_info, (void __user *)arg, sizeof(struct user_stl_func))) {
                pr_err("[%s, %d]: IOCS_GET_FCHM_INFO error\n", __func__, __LINE__);
				ret = -EINVAL;
                break;
			}
            pr_debug("inject_err_thread, module_id:%d, magic1_id:%d, magic2_id:%d, err_source_id:%d\n",
                stl_info.module_id, stl_info.fchm_info.fchm_id, stl_info.fchm_info.fchm_err_code, stl_info.source_id);
            stl_status = stl_get_stl_status(stl_info.module_id);
            if (STL_ON_SELFCHECK == stl_status) {
                pr_err("user_stl_inject failed, module_id %d is still under selfcheck\n", stl_info.module_id);
                ret = -EINVAL;
                break;
            }
            ret = user_stl_inject(&stl_info);
            if (ret) {
                pr_err("user_stl_inject failed\n");
				ret = -EINVAL;
                break;
            }
            break;
        }
        case IOCS_SET_PERIODIC_INFO: {
            struct diaglib_period_permit set_period_permit = {0};
            //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS],  ## violation reason SYSSW_V_11.6_02
            if (osal_copy_from_app(&set_period_permit, (void __user *)arg, sizeof(struct diaglib_period_permit))) {
                pr_err("[%s, %d]: IOCS_SET_PERIODIC_INFO error\n", __func__, __LINE__);
				ret = -EINVAL;
                break;
			}
            stl_service_set_period_permit(&set_period_permit);
            ret = 0; 
            break;
        }
        default:
            pr_err("stl_service_ioctl Illegal ops\n");
            ret = -EINVAL;
    }
    return ret;
}
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations stl_service_fops = {
    .owner             =    THIS_MODULE,
    .open              =    stl_service_open,
    .release           =    stl_service_close,
    .unlocked_ioctl    =    stl_service_ioctl,
    .compat_ioctl      =    stl_service_ioctl,
};


static void stop_stl_service(int signum)
{
    stl_service_deinit();
    // coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    // coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    //coverity[cert_err33_c_violation:SUPPRESS]
    signal(signum, SIG_DFL);
	//coverity[cert_err33_c_violation:SUPPRESS]
	raise(signum);
}

//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(void)
{
    int32_t ret;

    ret = hobot_uio_init();
    if (0 != ret) {
        pr_warn("hobot-uio dts probe Empty!\n");
    }

	memcpy(os_stl_service.name, "stl_service", 12);
	ret = qnx_drv_register_ops_unlocked(&os_stl_service.cdev, os_stl_service.name, 0, &stl_service_fops);
	if (ret) {
		pr_err("Failed Register char device %s", os_stl_service.name);
		return -1;
	}

    ret = stl_service_exec();
    if (0 != ret) {
        pr_err("stl_service_exec error\n");
        return -2;
    }

    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = stop_stl_service;

	if(sigaction(SIGTERM, &sa, NULL) < 0) {
		pr_err("sigaction SIGTERM failed");
		return -1;
	}

    while (1) {
        sleep(10);
    }
}
