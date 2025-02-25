/*
 * Copyright (c) 2022 NVIDIA Corporation.  All rights reserved.
 *
 * NVIDIA Corporation and its licensors retain all intellectual property
 * and proprietary rights in and to this software, related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA Corporation is strictly prohibited.
 */

/**
 * @file nvdvms_types.h
 * @brief <b> NvDvms Common Types </b>
 *
 * @b Description: This file defines macros, enums and structures used
by NVDVMS components.
 */

#ifndef INCLUDED_NVDVMS_TYPES_H
#define INCLUDED_NVDVMS_TYPES_H

#include <stdint.h>

#if defined(__cplusplus)
extern "C" {
#endif

/**
 * @brief Defines NvDvms Library API return values
 */
typedef enum {
/** @brief min value of status*/
    NvDvmsMin = 0x0U,
/** @brief indicates Success */
    NvDvmsSuccess = 0x0U,
/** @brief state transition timedout */
    NvDvmsTimedout = 0x00FFU,
/** @brief rejected state transition */
    NvDvmsRejected = 0x0F0FU,
/** @brief error for invalid state transition */
    NvDvmsInvalidState = 0x0FF0U,
/** @brief error for unregistered process */
    NvDvmsUnregistered = 0x3333U,
/** @brief error */
    NvDvmsStdError = 0x33CCU,
/** @brief file name does not exist */
    NvDvmsInvalidName = 0x3C3CU,
/** @brief resmgr is busy */
    NvDvmsBusy = 0x3CC3U,
/** @brief invalid input parameters */
    NvDvmsInvalidParam = 0x5555U,
/** @brief insufficient permission */
    NvDvmsInvalidPerm = 0x55AAU,
/** @brief max value of status*/
    NvDvmsMax = NvDvmsInvalidPerm,
} NvDvmsStatus;

/**
 * @brief Defines states supported by NvDvms
 */
typedef enum {
/** @brief min value of state*/
	NVDVMS_MIN = 1,
/** @brief init state*/
	NVDVMS_INIT = NVDVMS_MIN,
/** @brief init done state*/
	NVDVMS_INIT_DONE = 2,
/** @brief start of run/operational state transition*/
	NVDVMS_OPERATIONAL_START = 3,
/** @brief run/operational state*/
	NVDVMS_OPERATIONAL = 4,
/** @brief start of suspend state transition*/
	NVDVMS_SUSPEND_START = 5,
/** @brief suspend state*/
	NVDVMS_SUSPEND = 6,
/** @brief start of resume state transition*/
	NVDVMS_RESUME_START = 7,
/** @brief resume state*/
	NVDVMS_RESUME = 8,
/** @brief resume done state*/
	NVDVMS_RESUME_DONE = 9,
/** @brief prepare for application deinit*/
	NVDVMS_DEINIT_PREPARE = 10,
/** @brief start of deinit state transition*/
	NVDVMS_DEINIT_START = 11,
/** @brief deinit state (shutdown)*/
	NVDVMS_DEINIT = 12,
/** @brief deinit state (reboot)*/
	NVDVMS_DEINIT_REBOOT = 13,
/** @brief max value of state*/
	NVDVMS_MAX = NVDVMS_DEINIT_REBOOT,
} NvDvmsState;

/**
 * @brief Defines the Reset mode for the remote VM
 */
typedef enum {
/** @brief Shutdown mode*/
        NVDVMS_RESET_MODE_SHUTDOWN = 0x0U,
/** @brief Reboot mode*/
        NVDVMS_RESET_MODE_REBOOT   = 0xFFU,
} NvDvmsResetMode;

#if defined(__cplusplus)
} /* extern "C" */
#endif

#endif //INCLUDED_NVDVMS_TYPES_H
