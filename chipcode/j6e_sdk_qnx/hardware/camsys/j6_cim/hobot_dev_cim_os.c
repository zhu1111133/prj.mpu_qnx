/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "hobot_dev_cim.h"

/**
 * Purpose: cim clk_freq for debug
 * Value: 0~
 * Range: hobot_dev_cim_os.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int clk_freq = CIM_DEFALUT_CLK;

/**
 * Purpose: cim test pattern fps
 * Value: 1~30
 * Range: hobot_dev_cim.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int g_tpn_fps = 30;
/**
 * Purpose: cim reset flag
 * Value: 0:disable reset when exiting; 1:enable reset when exiting.
 * Range: hobot_dev_cim.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int g_cim_rst_en = 1;

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(clk_freq, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_tpn_fps, int, 0644);/*PRQA S 0605,0636,4501*/
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
osal_module_param(g_cim_rst_en, int, 0644);/*PRQA S 0605,0636,4501*/

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_06
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
osal_module_param_define(hobot_cim, MODULE_PARAM(clk_freq), MODULE_PARAM(g_tpn_fps), MODULE_PARAM(g_cim_rst_en));

int cim_clk_freq(void)
{
    return clk_freq;
}

int cim_tpn_fps(void)
{
    return g_tpn_fps;
}

int cim_reset_en(void)
{
    return g_cim_rst_en;
}

void cim_attr_policy_prio_set(osal_thread_attr_t attr)
{
	attr.sched_policy = OSAL_SCHED_FIFO;
	attr.priority = CIM_THREAD_PRIORITY;
}


