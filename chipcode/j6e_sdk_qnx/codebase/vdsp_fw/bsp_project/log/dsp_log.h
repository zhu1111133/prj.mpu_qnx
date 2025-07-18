/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file vdsp_log.h
 *
 * @NO{S05E03C01}
 * @ASIL{B}
 */
#ifndef VDSP_LOG_H
#define VDSP_LOG_H

#include <hb_hardware_cfg.h>

struct hb_vdsp_log_attr {
	int32_t level;
	struct {
		int32_t state;
		int32_t level;
	} uart, shm;
};

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t _logbuffer_start[DSP_LOG_SIZE/sizeof(int32_t)];

struct hb_vdsp_log_attr* hb_vdsp_get_log_attr();

#endif
