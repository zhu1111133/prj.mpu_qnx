/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_hardware_info_j6p.h
 *
 * @NO{S05E03C02}
 * @ASIL{B}
 */
#ifndef HB_HARDWARE_INFO_J6P_H
#define HB_HARDWARE_INFO_J6P_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#if defined CONFIG_ARCH_HOBOT_SOC_SIGIP

#define MCU_UART0_REG_BASE (0x3484a000U)
#define MCU_UART0_REG_LENGTH (4096U)
#define MCU_UART1_REG_BASE (0x3484b000U)
#define MCU_UART1_REG_LENGTH (4096U)
#define CPU_UART0_REG_BASE (0x23810000U)
#define CPU_UART0_REG_LENGTH (4096U)
#define CPU_UART1_REG_BASE (0x3484c000U)
#define CPU_UART1_REG_LENGTH (4096U)
#define CPU_MBOX0_REG_BASE (0x32F00000U)
#define CPU_MBOX0_REG_LENGTH (4096U)
#define CPU_MBOX1_REG_BASE (0x32F01000U)
#define CPU_MBOX1_REG_LENGTH (4096U)

/* cpu RTC 64KB */
#define CPU_RTC_REG_BASE (0x3b420000U)
#define CPU_RTC_REG_LENGTH (0x10000U)
#define CPU_RTC_REG_TIME_VAL0 (0x10U)
#define CPU_RTC_REG_TIME_VAL1 (0x0CU)

/* cpu hwspinlock 64KB */
#define CPU_HWSPINLOCK_INS0_REG_BASE (0x32830000U)
#define CPU_HWSPINLOCK_INS0_REG_LENGTH (0x10000U)
#define CPU_HWSPINLOCK_INS1_REG_BASE (0x32840000U)
#define CPU_HWSPINLOCK_INS1_REG_LENGTH (0x10000U)

/* cpusys router 64KB */
#define CPUSYS_ROUTER_REG_BASE (0x32870000U)
#define CPUSYS_ROUTER_REG_LENGTH (0x10000U)

#endif /* CONFIG_ARCH_HOBOT_SOC_SIGIP */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* HB_HARDWARE_INFO_J6P_H */
