/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hobot_mcu_remoteproc.h
 *
 * @NO{S05E05C01}
 * @ASIL{B}
 */
#ifndef HOBOT_MCU_REMOTEPROC_H
#define HOBOT_MCU_REMOTEPROC_H

#ifdef __linux__
#include <linux/irqreturn.h>
#endif

/**
 * @NO{S05E05C01U}
 * @ASIL{B}
 * @brief rproc version
 *
 * @param[in] rproc: rproc
 *
 * @data_read None
 * @data_updated None
 * @compatibility HW: J5/J6
 * @compatibility SW: 0.1.1
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
void mcu_rproc_version(struct rproc *rproc);

#endif
