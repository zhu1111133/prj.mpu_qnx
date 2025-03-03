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

static int clk_freq = CIM_DEFALUT_CLK;

/**
 * Purpose: cim test pattern fps
 * Value: 1~30
 * Range: hobot_dev_cim.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static int g_tpn_fps = 30;
/**
 * Purpose: cim reset flag
 * Value: 0:disable reset when exiting; 1:enable reset when exiting.
 * Range: hobot_dev_cim.c
 * Attention: NA
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
static int g_rst_en = 1;

#ifdef __linux__
module_param(clk_freq, int, 0644);/*PRQA S 0605,0636,4501*/
module_param(g_tpn_fps, int, 0644);/*PRQA S 0605,0636,4501*/
module_param(g_rst_en, int, 0644);/*PRQA S 0605,0636,4501*/
#endif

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
    return g_rst_en;
}

void cim_attr_policy_prio_set(osal_thread_attr_t attr)
{
#ifdef __linux__
	attr.sched_policy = OSAL_SCHED_FIFO;
	attr.priority = CIM_THREAD_PRIORITY;
#else
#endif
}


