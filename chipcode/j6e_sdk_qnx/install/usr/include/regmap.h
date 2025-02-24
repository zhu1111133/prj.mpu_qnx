/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file regmap.h
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#ifndef HB_LIB_REGMAP_H
#define HB_LIB_REGMAP_H
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <osal.h>

#include <regmap/regmap.h>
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

/**
 * @struct regmap_config
 * @brief Define the configuration of regmap information.
 * @NO{S17E09C01}
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01

/******************************************************************************/
/*------------------------------Global variables------------------------------*/
/******************************************************************************/

/******************************************************************************/
/*-------------------------Function Prototypes--------------------------------*/
/******************************************************************************/
/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief ipcfhal deinit
 *
 * @param[in] channel: channel.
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
int regmap_read(struct regmap *map, unsigned int reg, unsigned int *val);

/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief transform ipcfhal library error code to string description
 *
 * @param[in] err_code: error code
 *			range: ( , 0)
 *
 * @param[out] err_str: pointer to error string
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
int regmap_write(struct regmap *map, unsigned int reg, unsigned int val);

/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief get the version of ipcfhal library.
 *
 * @param[in] major: major version number
 * @param[in] minor: minor version number
 * @param[in] patch: patch version number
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
int regmap_write_bits(struct regmap *map, unsigned int reg, unsigned int mask, unsigned int val);

/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief IPCFHAL init.
 *
 * @param[in] channel: channel
 *
 * @retval "0": success
 * @retval "!0": failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
int regmap_update_bits(struct regmap *map, unsigned int reg, unsigned int mask, unsigned int val);

/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief regmap i2c init
 *
 * @param[in] name: IPCFHAL channel get config information
 * @param[in] json_file: config information.
 * @param[out] channel: channel information.
 *
 * @retval ">=0": success
 * @retval "<0": failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
// struct regmap *devm_regmap_init_i2c(struct i2c_client *i2c, const struct regmap_config *config);

/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief regmap mmio init
 *
 * @param[in] channel: channel information.
 *
 * @retval ">=0": success
 * @retval "<0": failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */


/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief regmap syscon ipc init
 *
 * @param[in] data: send data.
 * @param[in] length: length of data.
 *                      range: (0, pkg_size_max]
 * @param[in] channel: channel information.
 *
 * @retval ">=0": success
 * @retval "<0": failure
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
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief regmap syscon init
 *
 * @param[in] length: max length of data.
 * @param[in] timeout: 0 nonblock, >0 block timout in ms, -1 block infinite.
 * @param[in] channel: channel information
 * @param[out] data: received once data.
 *
 * @retval ">=0": success
 * @retval "<0": failure
 *
 * @compatibility HW: J5/J6
 * @compatibility SW: 1.0.0
 *
 * @callgraph
 * @callergraph
 * @design
 */
struct regmap *syscon_node_to_regmap(struct device_node *np);

/**
 * @NO{S17E09C01I}
 * @ASIL{B}
 * @brief regmap syscon init by index
 *
 * @param[in] channel: channel.
 *
 * @retval "0": success
 * @retval "!0": failure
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
 * @NO{S17E09C01I}
 * @ASIL{B}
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
void regmap_exit(struct regmap *map);

#endif /* HB_LIB_REGMAP_H */
