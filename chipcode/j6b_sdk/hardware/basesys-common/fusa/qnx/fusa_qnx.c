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
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#include "diag/diag.h"
#include "fchm/l2_fchm_driver.h"

extern int32_t acore_mcu_heart_qnx_init(void);
extern int32_t load_fchm_qnx_init(void);
extern int32_t l1_fchm_qnx_init(void);
extern int32_t l2_fchm_qnx_init(void);
extern int32_t stl_qnx_init(void);
extern int32_t diag_error_table_qnx_init(void);
extern int32_t diag_qnx_init(void);
extern int32_t diag_dev_qnx_init(void);
extern int32_t hb_regmap_qnx_init(void);
extern int32_t diag_test_qnx_init(void);

extern int32_t acore_mcu_heart_qnx_deinit(void);
extern int32_t load_fchm_qnx_deinit(void);
extern int32_t diag_qnx_remove(void);

struct workqueue_struct *system_wq;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_pl320_probe(struct platform_device *pdev);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_ipc_probe(struct platform_device *pdev);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t fusa_qnx_deinit(void)
{
	int32_t ret;
	ret = acore_mcu_heart_qnx_deinit();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA acore_mcu_heart_qnx_deinit failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = load_fchm_qnx_deinit();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA load_fchm_qnx_deinit failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = diag_qnx_remove();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_qnx_remove failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	return 0;
}


static void stop_fusa(int signum)
{
    fusa_qnx_deinit();
    // coverity[misra_c_2012_directive_4_7_violation:SUPPRESS], ## violation reason SYSSW_V_4.7_01
    // coverity[misra_c_2012_rule_22_8_violation:SUPPRESS], ## violation reason SYSSW_V_22.8_01
    signal(signum, SIG_DFL);
	raise(signum);
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(int argc, char **argv)
{
	int32_t ret;
	struct sigaction sa;

	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	qnx_drv_register_device("ipc_instance13", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance14", NULL, hb_ipc_probe);

	if (!alloc_system_wq())
		return DIAG_EINVAL;

	ret = diag_error_table_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_error_table_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = diag_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = diag_dev_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_dev_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = l2_fchm_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA l2_fchm_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = l1_fchm_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA l1_fchm_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = load_fchm_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA load_fchm_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = acore_mcu_heart_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA acore_mcu_heart_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = stl_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA stl_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = hb_regmap_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA hb_regmap_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = diag_test_qnx_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_test_qnx_init failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	printf("[FUSA] probe success!\n");


    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = stop_fusa;

	if(sigaction(SIGTERM, &sa, NULL) < 0) {
		osal_pr_err("sigaction SIGTERM failed");
		return -1;
	}

	while(1) {
		osal_msleep(1000);
	}
}
