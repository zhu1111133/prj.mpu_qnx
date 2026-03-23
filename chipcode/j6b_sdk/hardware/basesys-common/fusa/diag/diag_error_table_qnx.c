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
#include "diag_error_table.h"
#include "diag_qnx.h"

extern int32_t diag_error_table_probe(struct platform_device *pdev);

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int32_t diag_error_table_qnx_init(void)
{
    struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,diag_error_table", diag_error_table_probe);
	if (pdev == NULL) {
        osal_pr_err("diag_error_table_driver platform_driver_register failed\n");
        return -1;
	}
    return 0;
}
