/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2016-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_vdsp_log.h
 *
 * @NO{S05E03C01}
 * @ASIL{B}
 */
#ifndef HB_VDSP_LOG_H
#define HB_VDSP_LOG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ERR_TYPE_LEVEL			(0)
#define WARN_TYPE_LEVEL			(1)
#define INFO_TYPE_LEVEL			(2)
#define DBG_TYPE_LEVEL			(3)

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief Control current console log value.
 *
 * @param[in] type: log level
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
void log_change_console_level(int32_t type);

/**
 * @NO{S05E03C01U}
 * @ASIL{B}
 * @brief Print log.
 *
 * @param[in] type: log level
 * @param[in] fmt: log format
 *
 * @retval None
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
void vdsp_log_print(uint8_t type, const char *fmt, ...);

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DSP_INFO(fmt, ...)    vdsp_log_print(INFO_TYPE_LEVEL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DSP_ERR(fmt, ...)     vdsp_log_print(ERR_TYPE_LEVEL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DSP_WARN(fmt, ...)    vdsp_log_print(WARN_TYPE_LEVEL, fmt, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DSP_DBG(fmt, ...)     vdsp_log_print(DBG_TYPE_LEVEL, fmt, ##__VA_ARGS__)

#define DSP_INT_OUT printf

#ifdef __cplusplus
}
#endif
#endif
