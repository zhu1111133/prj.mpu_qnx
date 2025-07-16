/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2021 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string.h>

#include "diag/diag.h"
#include "fchm/l2_fchm_driver.h"

#include "diag/diag_qnx.h"
#include "fchm/fchm_qnx.h"
#include "acore_mcu_heart.h"
#include "stl/stl_qnx.h"
#include "hb_fusa_regmap/fusa_regmap_qnx.h"
#include "diag_test.h"

struct workqueue_struct *system_wq;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_pl320_probe(struct platform_device *pdev);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
int32_t hb_ipc_probe(struct platform_device *pdev);


//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_HIS_STMT_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int main(int argc, char **argv)
{
	int32_t ret;
	qnx_drv_register_device("mailbox0", NULL, hb_pl320_probe);
	qnx_drv_register_device("ipc_instance13", NULL, hb_ipc_probe);
	qnx_drv_register_device("ipc_instance14", NULL, hb_ipc_probe);

	if (!alloc_system_wq())
		return DIAG_EINVAL;

	ret = diag_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = diag_dev();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_dev failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = l2_fchm();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA l2_fchm failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = load_fchm();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA load_fchm failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = l1_fchm();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA l1_fchm failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = acore_mcu_heart();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA acore_mcu_heart failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = stl();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA stl failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = hb_regmap();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA hb_regmap failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	ret = diag_test_init();
	if (ret) {
		osal_pr_err("[%s, %d]FUSA diag_test_probe failed!\n", __func__, __LINE__);
		return DIAG_EINVAL;
	}

	printf("[FUSA] probe success!\n");

	while(1) {
		osal_msleep(1000);
	}
}