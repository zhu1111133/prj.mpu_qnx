//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * SPDX-License-Identifier: LicenseRef-HorizonRobotics-Proprietary
 */
#include <stdio.h>
#include <pthread.h>
#include <stdint.h>
#include <unistd.h>
#include <mqueue.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include "diag_lib_internal.h"
#include "diag_lib_osal.h"
#include "logging.h"
#include "test_libs.h"
#include "mmc_stl.h"
#include "vdsp_stl.h"
#include "hwspinlock_stl.h"
#include "mailbox_stl.h"
#include "mdma_stl.h"
#include "gmac_stl.h"
#include "gpio_stl.h"

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
#include "xpcs_stl.h"
#endif

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
#include "xgmac_stl.h"
#endif

#include "stl_service.h"
static int32_t stl_run_state[ModuleId_Max] = { 0 };
static int32_t module_index[ModuleId_Max] = { 0 };
static uint8_t module_location[ModuleId_Max] = { 0 };
static int32_t module_init_status[ModuleId_Max] = {0};
static int32_t g_run_stage = 0;
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static pthread_t stl_init_id_p;

/*global stl test case array, Y: (run stl) N:(not run stl)*/
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct user_stl_run g_stl_array[USER_STL_MAX] = {
#if defined(__linux__) || (defined(__QNX__) && defined(CONFIG_ARCH_HOBOT_SOC_SIGIB))
    {(uint16_t)ModuleId_Emmc0, mmc_stl_init, mmc_stl_handle, mmc_stl_deinit, mmc_stl_inject, mmc_stl_selfcheck, mmc_stl_clear, NULL,                                (uint16_t)Permit_No_Ok},
#endif
    {(uint16_t)ModuleId_Vdsp0, vdsp_stl_init, vdsp_stl_handle, vdsp_stl_deinit, vdsp_stl_inject, vdsp_stl_selfcheck, vdsp_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Mailbox3, mailbox_stl_init, mailbox_stl_handle, mailbox_stl_deinit, mailbox_stl_inject, mailbox_stl_selfcheck, mailbox_stl_clear,     NULL, (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Mailbox4, mailbox_stl_init, mailbox_stl_handle, mailbox_stl_deinit, mailbox_stl_inject, mailbox_stl_selfcheck, mailbox_stl_clear,     NULL, (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Hwspinlock1, hwspinlock_stl_init, hwspinlock_stl_handle, hwspinlock_stl_deinit, hwspinlock_stl_inject, hwspinlock_stl_selfcheck, hwspinlock_stl_clear, NULL, (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Mdma2, mdma_stl_init, mdma_stl_handle, mdma_stl_deinit, mdma_stl_inject, mdma_stl_selfcheck, mdma_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gmac1, gmac_stl_init, gmac_stl_handle, gmac_stl_deinit, gmac_stl_inject, gmac_stl_selfcheck, gmac_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gmac2, gmac_stl_init, gmac_stl_handle, gmac_stl_deinit, gmac_stl_inject, gmac_stl_selfcheck, gmac_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gpio0, gpio_stl_init, gpio_stl_handle, gpio_stl_deinit, gpio_stl_inject, gpio_stl_selfcheck, gpio_stl_clear, gpio_stl_periodic_check,       (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gpio1, gpio_stl_init, gpio_stl_handle, gpio_stl_deinit, gpio_stl_inject, gpio_stl_selfcheck, gpio_stl_clear, gpio_stl_periodic_check,       (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gpio2, gpio_stl_init, gpio_stl_handle, gpio_stl_deinit, gpio_stl_inject, gpio_stl_selfcheck, gpio_stl_clear, gpio_stl_periodic_check,       (uint16_t)Permit_No_Ok},
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
    {(uint16_t)ModuleId_Xpcs0, xpcs_stl_init, xpcs_stl_handle, xpcs_stl_deinit, xpcs_stl_inject, xpcs_stl_selfcheck, xpcs_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xpcs1, xpcs_stl_init, xpcs_stl_handle, xpcs_stl_deinit, xpcs_stl_inject, xpcs_stl_selfcheck, xpcs_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Hwspinlock2, hwspinlock_stl_init, hwspinlock_stl_handle, hwspinlock_stl_deinit, hwspinlock_stl_inject, hwspinlock_stl_selfcheck, hwspinlock_stl_clear, NULL, (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Mdma3, mdma_stl_init, mdma_stl_handle, mdma_stl_deinit, mdma_stl_inject, mdma_stl_selfcheck, mdma_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gpio3, gpio_stl_init, gpio_stl_handle, gpio_stl_deinit, gpio_stl_inject, gpio_stl_selfcheck, gpio_stl_clear, gpio_stl_periodic_check,       (uint16_t)Permit_No_Ok},
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
    {(uint16_t)ModuleId_Vdsp1, vdsp_stl_init, vdsp_stl_handle, vdsp_stl_deinit, vdsp_stl_inject, vdsp_stl_selfcheck, vdsp_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Gmac3, gmac_stl_init, gmac_stl_handle, gmac_stl_deinit, gmac_stl_inject, gmac_stl_selfcheck, gmac_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xpcs2, xpcs_stl_init, xpcs_stl_handle, xpcs_stl_deinit, xpcs_stl_inject, xpcs_stl_selfcheck, xpcs_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xpcs3, xpcs_stl_init, xpcs_stl_handle, xpcs_stl_deinit, xpcs_stl_inject, xpcs_stl_selfcheck, xpcs_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xpcs4, xpcs_stl_init, xpcs_stl_handle, xpcs_stl_deinit, xpcs_stl_inject, xpcs_stl_selfcheck, xpcs_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xpcs5, xpcs_stl_init, xpcs_stl_handle, xpcs_stl_deinit, xpcs_stl_inject, xpcs_stl_selfcheck, xpcs_stl_clear, NULL,                          (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xgmac0, xgmac_stl_init, xgmac_stl_handle, xgmac_stl_deinit, xgmac_stl_inject, xgmac_stl_selfcheck, xgmac_stl_clear, NULL,                   (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xgmac1, xgmac_stl_init, xgmac_stl_handle, xgmac_stl_deinit, xgmac_stl_inject, xgmac_stl_selfcheck, xgmac_stl_clear, NULL,                   (uint16_t)Permit_No_Ok},
    {(uint16_t)ModuleId_Xgmac2, xgmac_stl_init, xgmac_stl_handle, xgmac_stl_deinit, xgmac_stl_inject, xgmac_stl_selfcheck, xgmac_stl_clear, NULL,                   (uint16_t)Permit_No_Ok},
#endif
#endif
};

/**
* @NO{S20E02C01U}
* @brief Determine whether stl should be loaded;
*
* @param[in] index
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
static void user_stl_load(void)
{
    struct stl_permit_info stl_run_permit = {0};
    int32_t fd;
    int32_t ret = -1;
    int32_t i;

    if ((fd = open("/dev/diag_dev", (int32_t)O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error, fd:%d\n", fd);
        return;
    }
    for (i = 0; i < USER_STL_MAX; i++) {
        stl_run_permit.module_id = g_stl_array[i].module_id;
        stl_run_permit.permit = 0;
        //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
        //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
        ret = osal_ioctl(fd, IOCS_GET_STL_RUN, (&stl_run_permit), sizeof(struct stl_permit_info));
        if (ret < 0) {
            pr_err("osal_ioctl diag dev IOCS_GET_STL_RUN error, ret:%d\n", ret);
            close(fd);
            return;
        }
        if (stl_run_permit.permit == (uint16_t)Permit_Ok) {
            pr_info(" stl load: module_id:%d\n", stl_run_permit.module_id);
            g_stl_array[i].run_permit = (uint16_t)Permit_Ok;
        } else {
            pr_info("module_id %d Permit_No_Ok!\n", stl_run_permit.module_id);
        }
    }
    close(fd);
    return;
}

/**
* @NO{S20E02C01U}
* @brief Get the permit of module_id;
*
* @param[in] module_id
* @param[out] permit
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
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static enum stl_run_permit_u user_stl_run_permit(uint16_t module_id, uint16_t *permit)
{
#ifdef __QNX__
    if (module_id == (uint16_t)ModuleId_Mdma2 || module_id == (uint16_t)ModuleId_Mdma3 ||
        module_id == (uint16_t)ModuleId_Gmac1 || module_id == (uint16_t)ModuleId_Gmac2 ||
        module_id == (uint16_t)ModuleId_Xpcs0 || module_id == (uint16_t)ModuleId_Xpcs1) {
        *permit = (uint16_t)STL_RUN_OK;
        return STL_RUN_OK;
    }
#endif
    struct stl_permit_info stl_run_permit = {0};
    int32_t fd;
    int32_t ret = -1;

    *permit = (uint16_t)STL_RUN_NOT_OK;
    if ((fd = open("/dev/diag_dev", (int32_t)O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error\n");
        return STL_RUN_NOT_OK;
    }

    stl_run_permit.module_id = module_id;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_GET_PERMIT_INFO, &stl_run_permit, sizeof(struct stl_permit_info));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_GET_PERMIT_INFO error, ret:%d\n", ret);
        close(fd);
        return STL_RUN_NOT_OK;
    }
    *permit = stl_run_permit.permit;
    close(fd);
    if (stl_run_permit.permit == (uint16_t)STL_RUN_NOT_OK) {
        return STL_RUN_NOT_OK;
    }
    return STL_RUN_OK;
}

/**
* @NO{S20E02C01U}
* @brief Get the location of module_id;
*
* @param[in] module_id
* @param[out] None
*
* @retval "USER_SPACE_LOC": user space
* @retval "KERNEL_SPACE_LOC": kernel space
*
* @data_read None
* @data_updated None
*
* @callgraph
* @callergraph
* @design
*/
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
uint8_t stl_location_module_id(uint16_t module_id)
{
    int32_t i;

    for (i = 0; i < USER_STL_MAX; i++) {
        //coverity[cert_str31_c_violation:SUPPRESS]
        if (g_stl_array[i].module_id != module_id) {
            continue;
        }
        return (uint8_t)USER_SPACE_LOC;
    }
    return (uint8_t)KERNEL_SPACE_LOC;
}

/**
* @NO{S20E02C01U}
* @brief Set the stl of module_id location;
*
* @param[in] module_id
* @param[in] stl_loc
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
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
static void stl_set_location_module_id(uint16_t module_id, uint8_t stl_loc)
{
    int32_t fd;
    int32_t ret = -1;
    uint16_t moduleid = module_id;

    if (module_id >= (uint16_t)ModuleId_Max || stl_loc == (uint8_t)0 || stl_loc > (uint8_t)KERNEL_SPACE_LOC) {
        pr_err("stl_set_location_module_id(%d) failed, stl_loc:%d\n", module_id, stl_loc);
        return;
    }
    if ((fd = open("/dev/diag_dev", (int32_t)O_RDWR, 0666)) < 0) {
        pr_err("stl_set_location_module_id open diag dev error\n");
        return;
    }

    module_location[module_id] = stl_loc;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_STL_MODULEID_FUNC, &moduleid, sizeof(uint16_t));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_STL_MODULEID_FUNC error, ret:%d\n", ret);
        close(fd);
        return;
    }
    close(fd);
    return;
}

/**
* @NO{S20E02C01U}
* @brief Periodic self check;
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
void user_stl_periodic_check(void)
{
    uint16_t permit = (uint16_t)STL_RUN_NOT_OK;
    struct user_stl_run *stl_func;
    struct user_stl_func stl_fc = {0};
    uint8_t payload[MAX_PAYLOAD_SIZE];
    static int8_t periodic_FaultCount[USER_STL_MAX] = {0};
    int32_t ret = -1;
    int32_t i;
    static int64_t old_time = 0;
    struct timespec ts;

    (void)clock_gettime(CLOCK_MONOTONIC, &ts);
	// Refresh every 3 seconds
	if ((ts.tv_sec - old_time) > 3) {
		old_time = ts.tv_sec;
		for (i = 0; i < USER_STL_MAX; i ++) {
			periodic_FaultCount[i] = 0;
		}
	}

    for (i = 0; i < USER_STL_MAX; i++) {
        stl_func = &g_stl_array[i];
        if (NULL == stl_func->stl_periodic_check_sta_u){
            continue;
        }
        if (module_init_status[stl_func->module_id] != STL_INIT_OK) {
            continue;
        }

        if (periodic_FaultCount[i] >= PERIODIC_FAULT_MAXINUM) {
            continue;
        }

        // Determine if stl needs to be executed
        (void)user_stl_run_permit(stl_func->module_id, &permit);
        if (permit == (uint16_t)STL_RUN_NOT_OK) {
            continue;
        }
        stl_fc.module_id = stl_func->module_id;
        stl_fc.private_data = stl_func->private_data;
        ret = stl_func->stl_periodic_check_sta_u(&stl_fc);
        if (ret != 0) {
            periodic_FaultCount[i]++;
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
            payload[0] = (uint8_t)((stl_fc.module_id & 0xFF00) >> 8);
            //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
            //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
            //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
            //coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
            payload[1] = (uint8_t)(stl_fc.module_id & 0xFF);
            (void)hb_send_software_event_payload(ModuleId_AcoreDiag0, EventId_PeriodCheckFail, NCF_LEVEL, EventStaFail, payload);
        }
    }
    return;
}

/**
* @NO{S20E02C01U}
* @brief init the uio_fd about the stl driver;
*
* @param[in] index_id: the num of id
* @param[out] None
*
* @retval "> 0": success
* @retval "< 0": Failure
*
* @data_read None
* @data_updated None
*
* @callgraph
* @callergraph
* @design
*/
static int32_t stl_fd_init(int32_t index_id)
{
    struct user_stl_run *stl_func;
    struct user_stl_func stl_fc = {0};
    int32_t fd = -1;

    stl_func = &g_stl_array[index_id];
    if (stl_func->stl_init_u == NULL) {
        pr_err("[warn]moduleid (%d) stl_init_func is NULL\n", stl_func->module_id);
        return -1;
    }
    stl_fc.module_id = stl_func->module_id;
#ifdef __QNX__
    stl_fc.access_addr = stl_func->access_addr;
    stl_fc.access_size = stl_func->access_size;
#endif

    fd = stl_func->stl_init_u(&stl_fc);
    if (fd < 0) {
        pr_err("[warn]moduleid (%d) stl_init_func failed\n", stl_func->module_id);
        return -2;
    }

    stl_func->private_data = stl_fc.private_data;
    pr_info( "moduleid %d stl_init_func successfully\n", stl_func->module_id);
    return fd;
}

/**
* @NO{S20E02C01I}
* @brief get the running status of stl service;
*
* @param[in] None
* @param[out] None
*
* @retval "= 1": STL_ON_SELFCHECK
* @retval "= 2": STL_OFF_SELFCHECK
*
* @data_read None
* @data_updated None
*
* @callgraph
* @callergraph
* @design
*/
int32_t stl_get_stl_status(uint16_t module_id)
{
    return stl_run_state[module_id];
}

/**
* @NO{S20E02C01I}
* @brief set the running status of stl service;
*
* @param[in] stl_status : user stl running para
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void stl_set_stl_status(uint16_t module_id, int32_t stl_status)
{
    stl_run_state[module_id] = stl_status;
}

static int32_t stl_get_stl_complete(void)
{
    uint16_t module_id;
    static int32_t cnt = 0;
    int32_t i;

    for (i = 0; i < USER_STL_MAX; i++) {
        module_id = g_stl_array[i].module_id;
        if (STL_ON_SELFCHECK == stl_run_state[module_id] && g_stl_array[i].run_permit == (uint16_t)Permit_Ok) {
            if (cnt++ >= STL_GET_STL_TIMES) {
                return 0;
            }
            usleep(500000);
            return -1;
        }
    }
    return 0;
}

static void stl_location_init(void)
{
    int32_t j;

    for (j = 1; j < (int32_t)ModuleId_Max; j++) {
        module_location[j] = (uint8_t)KERNEL_SPACE_LOC;
    }
}
static void run_user_stl_selfcheck(struct user_stl_run *stl_func);
#ifdef __QNX__
static int32_t check_stl_if_restart(uint16_t module_id);
#endif
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
static void *stl_init_thread(void *args)
{
    int32_t stl_init_status[ModuleId_Max] = {0};
    int32_t all_stl_complete = 1;
    uint16_t module_id;
    uint16_t permit = 0u;
    int32_t ret;
    int32_t i;

    while (all_stl_complete) {
        for (i = 0; i < USER_STL_MAX; i++) {
            // Determine if stl needs to be loaded from stl-dts
            if (g_stl_array[i].run_permit == (uint16_t)Permit_No_Ok) {
                continue;
            }
            module_id = g_stl_array[i].module_id;
            module_index[module_id] = i;
            if (stl_init_status[module_id] == STL_INIT_OK) {
                continue;
            }
            stl_set_stl_status(module_id, STL_ON_SELFCHECK);
            stl_set_location_module_id(module_id, (uint8_t)USER_SPACE_LOC);
            // Determine if stl needs to be executed
            (void)user_stl_run_permit(module_id, &permit);
            //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
            if (permit == (uint16_t)STL_RUN_NOT_OK && module_id != (uint16_t)ModuleId_Gmac1 &&
                module_id != (uint16_t)ModuleId_Gmac2 && module_id != (uint16_t)ModuleId_Xpcs0 &&
                module_id != (uint16_t)ModuleId_Xpcs1 && module_id != (uint16_t)ModuleId_Gpio0 &&
                module_id != (uint16_t)ModuleId_Gpio1 && module_id != (uint16_t)ModuleId_Gpio2 &&
                module_id != (uint16_t)ModuleId_Gpio3 && module_id != (uint16_t)ModuleId_Xpcs5 &&
                module_id != (uint16_t)ModuleId_Xgmac2) {
                continue;
            }
            ret = stl_fd_init(i);
            if (ret < 0) {
                continue;
            } else {
                pr_info("moduleid:%d user_stl_init succ\n", module_id);
            }
            stl_init_status[module_id] = STL_INIT_OK;
            module_init_status[module_id] = STL_INIT_OK;
            //During resume phase, STL does not require selfcheck
            if (g_run_stage == STL_INIT_STAGE) {
#ifdef __QNX__
                int32_t stl_restart_status;
                stl_restart_status = check_stl_if_restart(module_id);
                if(stl_restart_status == 2) {
                    pr_info("STL [%d] has been pulled up twice and does not require selfcheck\n", module_id);
                    stl_set_stl_status(module_id, STL_OFF_SELFCHECK);
                    continue;
                }
#endif
                run_user_stl_selfcheck(&g_stl_array[i]);
                usleep(STL_SLEFCHECK_SLEEP_TIME);
                (void)diag_inform_check_stl_result(module_id);
            }
            stl_set_stl_status(module_id, STL_OFF_SELFCHECK);
        }
        all_stl_complete = stl_get_stl_complete();
    }
    return NULL;
}

/**
* @NO{S20E02C01I}
 * @brief init all the uio_fd of the stl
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
void user_stl_init(int32_t run_stage)
{
    struct sched_param param = {0};
    pthread_attr_t kd_attr = {0};
    int32_t ret = -1;
    void *retval;

    pr_info("ALL user_stl_init begin\n");
    g_run_stage = run_stage;
    stl_location_init();
    user_stl_load();
    pthread_attr_init(&kd_attr);
    pthread_attr_setinheritsched(&kd_attr, PTHREAD_EXPLICIT_SCHED);
    pthread_attr_setschedpolicy(&kd_attr, SCHED_RR);
    param.sched_priority = 40;
    //coverity[misra_c_2012_rule_9_1_violation:SUPPRESS], ## violation reason SYSSW_V_9.1_01
    pthread_attr_setschedparam(&kd_attr, &param);
    ret = pthread_create(&stl_init_id_p, &kd_attr, stl_init_thread, NULL);
    if (ret != 0) {
        pthread_join(stl_init_id_p, &retval);
        //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
        pr_err("pthread_create stl_init_thread error, code = %ld\n", (long)retval);
        return;
    }
    pthread_join(stl_init_id_p, &retval);
    //coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_11.6_01
    pr_info("user_stl_init_thread exit code = %ld\n", (long)retval);
    return;
}

/**
* @NO{S20E02C01I}
* @brief call the user_stl_handler from the stl driver;
*
* @param[in] stl_info: the struct of the stl info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_LEVEL_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t user_stl_handle(struct user_stl_func *stl_info)
{
    uint16_t permit = (uint16_t)STL_RUN_NOT_OK;
    struct user_stl_run *stl_func;
    uint16_t module_id = stl_info->module_id;
    int32_t index_id;
    int32_t ret = -1;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (module_init_status[module_id] != (uint16_t)STL_INIT_OK) {
        pr_err("module_id =%d dosn't init ok, can't handle fault\n", module_id);
        return -3;
    }
    pr_info("Begin user_stl_handle, module_id =%d\n", module_id);
    index_id = module_index[module_id];
    stl_func = &g_stl_array[index_id];
    if (stl_func->stl_handler_u == NULL) {
        pr_err("[warn]moduleid (%d) stl_handler_u NULL\n", stl_func->module_id);
        return -1;
    }
    (void)user_stl_run_permit(module_id, &permit);
    if ((uint16_t)STL_RUN_NOT_OK == permit) {
        pr_err("module_id(%d) driver is not ready, so stl_handler_u dosn't allow to used\n", module_id);
        return -2;
    }
    ret = stl_func->stl_handler_u(stl_info);
    return ret;
}

/**
 * @NO{S20E02C01I}
 * @brief deinit all the uio_fd of the stl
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
void user_stl_deinit(void)
{
    struct user_stl_func stl_fc = {0};
    struct user_stl_run *stl_func;
    int32_t ret;
    int32_t i;

    for (i = 0; i < USER_STL_MAX; i++) {
        // Determine if stl needs to be executed
        if (g_stl_array[i].run_permit == (uint16_t)Permit_No_Ok) {
            continue;
        }
        stl_func = &g_stl_array[i];
        stl_fc.module_id = stl_func->module_id;
        stl_fc.private_data = stl_func->private_data;

        if (stl_func->stl_deinit_u == NULL) {
            pr_err("[warn]moduleid (%d) stl_deinit_u is NULL\n", stl_func->module_id);
            continue;
        }

        ret = stl_func->stl_deinit_u(&stl_fc);
        if (ret == 0) {
            module_init_status[stl_func->module_id] = 0;
        }
    }
}

/**
* @NO{S20E02C01I}
* @brief call the inject_func from the stl driver;
*
* @param[in] stl_info: the struct of the stl info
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
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_HIS_CCM_01
int32_t user_stl_inject(struct user_stl_func *stl_info)
{
    struct user_stl_run *stl_func;
    struct user_stl_func stl_fc = {0};
    uint16_t permit = (uint16_t)STL_RUN_NOT_OK;
    int32_t index_id;
    int32_t ret = -1;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (module_init_status[stl_info->module_id] != (uint16_t)STL_INIT_OK) {
        pr_err("module_id =%d dosn't init ok, can't inject fault\n", stl_info->module_id);
        return -3;
    }
    pr_info("Begin user_stl_inject, module_id =%d\n", stl_info->module_id);
    index_id = module_index[stl_info->module_id];
    stl_func = &g_stl_array[index_id];
    if (stl_func->stl_inject_u == NULL) {
        pr_err("[warn]moduleid (%d) stl_inject_u NULL\n", stl_func->module_id);
        return -1;
    }
    stl_fc.module_id = stl_info->module_id;
    stl_fc.fchm_info = stl_info->fchm_info;
    stl_fc.source_id = stl_info->source_id;
    stl_fc.err_bit = stl_info->err_bit;
    (void)user_stl_run_permit(stl_info->module_id, &permit);
    if ((uint16_t)STL_RUN_OK == permit) {
        ret = stl_func->stl_inject_u(&stl_fc);
    } else {
        pr_err("module_id(%d) stl driver is not ready, so stl_inject_u dosn't allow to used\n", stl_func->module_id);
    }
    return ret;
}

/**
* @NO{S20E02C01I}
* @brief call the clear_func from the stl driver;
*
* @param[in] stl_info: the struct of the stl info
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
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
int32_t user_stl_clear(struct user_stl_func *stl_info)
{
    struct user_stl_func stl_fc = {0};
    struct user_stl_run *stl_func;
    uint16_t permit = (uint16_t)STL_RUN_NOT_OK;
    uint16_t module_id = stl_info->module_id;
    int32_t index_id;
    int32_t ret = -1;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (module_init_status[module_id] != (uint16_t)STL_INIT_OK) {
        pr_err("module_id =%d dosn't init ok, can't claer fault\n", module_id);
        return -3;
    }
    pr_info("Begin user_stl_clear, module_id =%d\n", module_id);
    index_id = module_index[module_id];
    stl_func = &g_stl_array[index_id];
    if (stl_func->stl_clear_fusa_sta_u == NULL) {
        pr_err("[warn]moduleid (%d) stl_clear_fusa_sta_u NULL\n", stl_func->module_id);
        return -1;
    }
    stl_fc.module_id = module_id;
    stl_fc.fchm_info = stl_info->fchm_info;
    stl_fc.source_id = stl_info->source_id;
    stl_fc.err_bit = stl_info->err_bit;
    (void)user_stl_run_permit(module_id, &permit);
    if ((uint16_t)STL_RUN_OK == permit) {
        ret = stl_func->stl_clear_fusa_sta_u(&stl_fc);
    }
    return ret;
}


/**
 * @NO{S20E02C01I}
 * @brief Run the func of user_stl_selfcheck
 *
 * @param[in] struct user_stl_func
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
//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
static void run_user_stl_selfcheck(struct user_stl_run *stl_func)
{
    struct user_stl_func stl_fc = {0};
    int32_t ret = -1;

    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    if (module_init_status[stl_func->module_id] != (uint16_t)STL_INIT_OK) {
        pr_err("module_id =%d init failed, can't run selfcheck\n", stl_func->module_id);
        return;
    }
    stl_fc.module_id = stl_func->module_id;
    if (stl_func->stl_selfcheck_u == NULL) {
        pr_err("[warn]moduleid (%d) stl_selfcheck_u NULL\n", stl_func->module_id);
        return;
    }
    ret = stl_func->stl_selfcheck_u(&stl_fc);
    if (ret) {
        pr_err("moduleid(%d) stl_selfcheck_u failed, ret:%d\n", stl_func->module_id, ret);
    }
}

#ifdef __QNX__
static int32_t check_stl_if_restart(uint16_t module_id)
{
    struct get_stl_restart_status stl_restart;
    int32_t fd;
    int32_t ret = -1;

    if ((fd = open("/dev/diag_dev", (int32_t)O_RDWR, 0666)) < 0) {
        pr_err("open diag dev error, fd:%d\n", fd);
        return -1;
    }
    stl_restart.module_id = module_id;
    stl_restart.status = 0;
    //coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
    //coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
    ret = osal_ioctl(fd, IOCS_GET_STL_RESTRAT_STATUS, (&stl_restart), sizeof(struct get_stl_restart_status));
    if (ret < 0) {
        pr_err("osal_ioctl diag dev IOCS_GET_STL_RUN error, ret:%d\n", ret);
        close(fd);
        return -1;
    }
    close(fd);
    return (int32_t)stl_restart.status;
}
#endif
