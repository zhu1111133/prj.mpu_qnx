/**
 * @file: interlock.h
 * @
 * @NO{S08E01C04}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __INTERLOCK_H__
#define __INTERLOCK_H__



#include "acamera_isp_ctx.h"
#include "isp.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

/**
 * @NO{S08E01C04}
 * @def ISP_SLOT_STATUS_8
 * the isp slot status
 */
#define ISP_SLOT_STATUS_8 (8u)

/**
 * @NO{S08E01C04}
 * @def ISP_SCHED_STATUS_MASK
 * the isp sched status mask
 */
#define ISP_SCHED_STATUS_MASK (0xf0f00u)

/**
 * @NO{S08E01C04}
 * @def ISP_SCHED_STATUS_ADDR
 * the isp sched status addr
 */
#define ISP_SCHED_STATUS_ADDR (0x41cu)

/**
 * @NO{S08E01C04}
 * @def ISP_SCHED_ERROR_VALUE
 * the isp sched error value
 */
#define ISP_SCHED_ERROR_VALUE (0x0fu)

/**
 * @NO{S08E01C04}
 * @def ISP_RAW_BUFFER_OFFSET
 * the isp raw buffer offset
 */
#define ISP_RAW_BUFFER_OFFSET (0x800)

/**
 * @NO{S08E01C04}
 * @def ISP_OUTPUT_BUFFER_OFFSET
 * the isp output buffer offset
 */
#define ISP_OUTPUT_BUFFER_OFFSET (0x1000)

/**
 * @NO{S08E01C04}
 * @def ISP_BUFFER_SET_REG_CNT
 * the isp buffer set reg counter
 */
#define ISP_BUFFER_SET_REG_CNT (8)

/**
 * @NO{S08E01C04}
 * @def ISP_BUFFER_STATUS_OFFSET
 * the isp buffer status ddr offset
 */
#define ISP_BUFFER_STATUS_OFFSET (0x18)

extern int32_t interlock_check_manual_sched(uint32_t hw_id);
extern int32_t interlock_manual_trigger(isp_hw_ctx_t *p_hw_ctx, uint32_t slot_id);
#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
