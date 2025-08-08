/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file ipcf_hal_data.h
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#ifndef IPCF_HAL_DATA_H
#define IPCF_HAL_DATA_H
#ifdef __cplusplus
extern "C" {
#endif
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include <stdint.h>
#include <regmap/internal.h>
#include <regmap.h>

/******************************************************************************/
/*-----------------------------------Macros-----------------------------------*/
/******************************************************************************/
#ifdef REGMAP_DEBUG
#define regmap_dbg(fmt, ...)	printf("regmap_lib:DBG  %s()[%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
#else
#define regmap_dbg(fmt, ...) do {} while (0)
#endif
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define regmap_err(fmt, ...)	printf("regmap: %s()[%d] error: "fmt, __func__, __LINE__, ##__VA_ARGS__)
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define regmap_info(fmt, ...)	printf("regmap_lib:INFO %s()[%d]: "fmt, __func__, __LINE__, ##__VA_ARGS__)
// #define pr_warn(fmt, ...)  	printf("regmap: %s(%d)"fmt, __func__, __LINE__, ##__VA_ARGS__)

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

#ifdef __cplusplus
}
#endif

#endif/*IPCF_HAL_DATA_H*/
