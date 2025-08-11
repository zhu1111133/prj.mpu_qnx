/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */

/**
 * @file hobot_mipi_csi_qnx.c
 *
 * @NO{S10E03C01}
 * @ASIL{B}
 */

#include "hobot_mipi_csi.h"
/**
 * @NO{S10E03C01I}
 * @ASIL{B}
 * @brief mipi csi init func
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern int32_t hobot_mipi_csi_module_init(void);
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern void hobot_mipi_csi_module_exit(void);
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void mipi_csi_init(void)
{
	int ret;
	ret = hobot_mipi_csi_module_init();
	if (ret < 0)
		mipi_err(NULL, "%s fail\n", __func__);
}
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void mipi_csi_deinit(void)
{
	hobot_mipi_csi_module_exit();
}
