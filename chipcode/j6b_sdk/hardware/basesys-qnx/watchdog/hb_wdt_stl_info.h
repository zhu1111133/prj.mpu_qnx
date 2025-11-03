/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2023 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
/**
 * @file hb_wdt_stl_info.h
 *
 * @NO{S17E05C02}
 * @ASIL{B}
 */
#ifndef DRIVERS_WATCHDOG_HB_WDT_STL_INFO_H_
#define DRIVERS_WATCHDOG_HB_WDT_STL_INFO_H_

#ifdef __QNX__
#include <hobot_diag_id.h>
#else
#include <linux/hobot_diag_id.h>
#endif


/**
 * @def  WDT_MP2_TIMEOUT_ERR_ERRCODE_START
 *  Start for defining cpu mp2 timeout error code range
 */
#define WDT_MP2_TIMEOUT_ERR_ERRCODE_START (124U)
/**
 * @def  WDT_MP2_TIMEOUT_ERR_ERRCODE_END
 *  End for defining cpu mp2 timeout error code range
 */
#define WDT_MP2_TIMEOUT_ERR_ERRCODE_END (125U)
/**
 * @def  WDT_MP4_TIMEOUT_ERR_ERRCODE_START
 *  Start for defining cpu mp4 timeout error code range
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define WDT_MP4_TIMEOUT_ERR_ERRCODE_START (164U)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define WDT_MP4_TIMEOUT_ERR_ERRCODE_START (110U)
#endif

/**
 * @def  WDT_MP4_TIMEOUT_ERR_ERRCODE_END
 *  End for defining cpu mp4 timeout error code range
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define WDT_MP4_TIMEOUT_ERR_ERRCODE_END (167U)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define WDT_MP4_TIMEOUT_ERR_ERRCODE_END (113U)
#endif

/**
 * @def  CPU_MP4_WDT_NUM
 *  Num of watchdog in cpu mp4
 */
#define CPU_MP4_WDT_NUM (4U)
/**
 * @def  CPU_MP2_TIMEOUT_ERRCODE_OFFSET
 *  Num of watchdog in cpu mp2
 */
#define CPU_MP2_TIMEOUT_ERRCODE_OFFSET (124U)
/**
 * @def  CPU_MP4_TIMEOUT_ERRCODE_OFFSET
 *  The error of timeout in HW RESET mode
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define CPU_MP4_TIMEOUT_ERRCODE_OFFSET (164U)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define CPU_MP4_TIMEOUT_ERRCODE_OFFSET (110U)
#endif

/**
 * @def  CPU_MP2_INT_ERRCODE_OFFSET
 *  The error of timeout in HW RESET mode
 */
#define CPU_MP2_INT_ERRCODE_OFFSET (118U)
/**
 * @def  CPU_MP4_INT_ERRCODE_OFFSET
 *  The error of timeout in HW RESET mode
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define CPU_MP4_INT_ERRCODE_OFFSET (156U)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define CPU_MP4_INT_ERRCODE_OFFSET (106U)
#endif

/**
 * @def  SYSREG_BIT_OFFSET
 *  The error of timeout in HW RESET mode
 */
#define SYSREG_BIT_OFFSET (0U)
/**
 * @def  PASSWD_OFFSET
 *  The error of timeout in HW RESET mode
 */
#define PASSWD_OFFSET (0xA000)
/**
 * @def  SYSRST_MASK_OFFSET
 *  The error of timeout in HW RESET mode
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define SYSRST_MASK_OFFSET (0xA270)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define SYSRST_MASK_OFFSET (0xA20C)
#endif

/**
 * @def  SYSRST_SET_OFFSET
 *  The error of timeout in HW RESET mode
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define SYSRST_SET_OFFSET (0xA280)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define SYSRST_SET_OFFSET (0xA210)
#endif

/**
 * @def  SYSRST_STATUS_OFFSET
 *  The error of timeout in HW RESET mode
 */
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
#define SYSRST_STATUS_OFFSET (0xA290)
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define SYSRST_STATUS_OFFSET (0xA214)
#endif

/**
 * @def  CPU_MP2_WWDT_SYSRST_BIT_MASK
 *  The error of timeout in HW RESET mode
 */
#define CPU_MP2_WWDT_SYSRST_BIT_MASK (0x3)
/**
 * @def  CPU_MP4_WWDT_SYSRST_BIT_MASK
 *  The error of timeout in HW RESET mode
 */
#define CPU_MP4_WWDT_SYSRST_BIT_MASK (0xf)

#endif
