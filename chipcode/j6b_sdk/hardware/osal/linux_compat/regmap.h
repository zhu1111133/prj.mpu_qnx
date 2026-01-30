/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file regmap.h
 *
 * @NO{S18E15C01}
 * @ASIL{D}
 */

#ifndef HB_LIB_REGMAP_H
#define HB_LIB_REGMAP_H
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <osal.h>

#include "../../basesys-qnx/liblinux_compat/regmap/regmap.h"
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#define IPCFHAL_CHANNEL_PACKAGE_SIZE_MIN (0u)/**< min package size*/
#define IPCFHAL_CHANNEL_ID_UNUSED (1u)/**< unused channel id*/
/******************************************************************************/
/*--------------------------------Enumerations--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-----------------------------Data Structures--------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
/**
 * @NO{S18E15C03I}
 * @ASIL{D}
 * @brief read register value through regmap.
 *
 * @param[in] map: regmap structure
 * @param[in] reg: the register to read
 * @param[out] val: read value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int regmap_read(struct regmap *map, unsigned int reg, unsigned int *val);

/**
 * @NO{S18E15C03I}
 * @ASIL{D}
 * @brief write register value through regmap.
 *
 * @param[in] map: regmap structure
 * @param[in] reg: the register to write
 * @param[in] val: write value
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
int regmap_write(struct regmap *map, unsigned int reg, unsigned int val);

/**
 * @NO{S18E15C02I}
 * @ASIL{D}
 * @brief regmap syscon ipc init
 *
 * @param[in] np: the device tree node.
 * @param[in] idx: index of regmap node in device tree.
 *
 * @return the structure of regmap, return NULL when failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct regmap *syscon_ipc_node_to_regmap(struct device_node *np, uint32_t idx);

/**
 * @NO{S18E15C02I}
 * @ASIL{D}
 * @brief regmap syscon init
 *
 * @param[in] np: the device tree node.
 *
 * @return the structure of regmap, return NULL when failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
struct regmap *syscon_node_to_regmap(struct device_node *np);

/**
 * @NO{S18E15C02I}
 * @ASIL{D}
 * @brief regmap syscon tee init
 *
 * @param[in] np: the device tree node.
 *
 * @return the structure of regmap, return NULL when failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct regmap *syscon_tee_node_to_regmap(struct device_node *np);

/**
 * @NO{S18E15C03I}
 * @ASIL{D}
 * @brief regmap exit
 *
 * @param[in] map: the regmap.
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
void regmap_exit(struct regmap *map);

#endif /* HB_LIB_REGMAP_H */
