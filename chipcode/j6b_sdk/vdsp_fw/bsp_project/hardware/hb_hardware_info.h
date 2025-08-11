/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_hardware_info.h
 *
 * @NO{S05E03C02}
 * @ASIL{B}
 */
#ifndef HB_HARDWARE_INFO_H
#define HB_HARDWARE_INFO_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define NUM_VDSP0			(0U)
#define NUM_VDSP1			(1U)

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE

#define MCU_UART0_REG_BASE (0x23400000U)
#define MCU_UART0_REG_LENGTH (4096U)
#define MCU_UART1_REG_BASE (0x23410000U)
#define MCU_UART1_REG_LENGTH (4096U)
#define CPU_UART0_REG_BASE (0x394A0000U)
#define CPU_UART0_REG_LENGTH (4096U)
#define CPU_UART1_REG_BASE (0x394B0000U)
#define CPU_UART1_REG_LENGTH (4096U)
#define CPU_MBOX0_REG_BASE (0x29f00000U)
#define CPU_MBOX0_REG_LENGTH (4096U)
#define CPU_MBOX1_REG_BASE (0x29f01000U)
#define CPU_MBOX1_REG_LENGTH (4096U)

/* cpu RTC 64KB */
#define CPU_RTC_REG_BASE (0x2a830000U)
#define CPU_RTC_REG_LENGTH (0x10000U)
#define CPU_RTC_REG_TIME_VAL0 (0x28U)
#define CPU_RTC_REG_TIME_VAL1 (0x2CU)

/* cpu hwspinlock 64KB */
#define CPU_HWSPINLOCK_INS0_REG_BASE (0x290C0000U)
#define CPU_HWSPINLOCK_INS0_REG_LENGTH (0x10000U)
#define CPU_HWSPINLOCK_INS1_REG_BASE (0x290D0000U)
#define CPU_HWSPINLOCK_INS1_REG_LENGTH (0x10000U)

/* cpusys router 64KB */
#define CPUSYS_ROUTER_REG_BASE (0x290F0000U)
#define CPUSYS_ROUTER_REG_LENGTH (0x10000U)

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIP

#include "hb_hardware_info_j6p.h"

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB

#include "hb_hardware_info_j6b.h"

#else

#error "unsupport platform hardware info"

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* HB_HARDWARE_INFO_H */
