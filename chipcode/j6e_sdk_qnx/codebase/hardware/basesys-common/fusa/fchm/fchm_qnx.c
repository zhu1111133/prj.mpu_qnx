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
#include "l1_fchm_driver.h"
#include "l2_fchm_driver.h"
#include "fchm_err_define/common.h"

extern int32_t l1_fchm_probe(struct platform_device *pdev);
extern int32_t load_fchm_res_init(struct platform_device *pdev);
extern struct l2_fchm_hw_config *l2fchm_hw_config;
extern int32_t l2_fchm_probe(struct platform_device *pdev);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t l2_fchm_qnx_init(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,l2_fchm", l2_fchm_probe);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;;
	}
	
    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t l1_fchm_qnx_init(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,l1_fchm", l1_fchm_probe);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;
	}
    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t load_fchm_qnx_init(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,fchm_resource", load_fchm_res_init);
	if (pdev == NULL) {
		osal_pr_err("load_fchm_thread hobot,fchm_resourcen failed\n");
        return -1;
	}

    return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t load_fchm_qnx_deinit(void)
{
	uint16_t fchm_id;
    for (fchm_id = 1; fchm_id < (uint16_t)g_acore_fchmid_max; fchm_id++) {
		if (l2fchm_hw_config[fchm_id].status == (uint8_t)enable) {
			l2fchm_hw_config[fchm_id].status = (uint8_t)disable;
			l1_fchm_dynamics_disable((uint16_t)fchm_id);
			l2_fchm_disable_errcode(fchm_id);
			l2_fchm_dynamics_hw_deinit((uint16_t)fchm_id);
			osal_pr_info("[%s, %d]l2 fchm(%d) deinit successfully\n", __func__, __LINE__, fchm_id);

		}
	}
	return 0;
}