/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2025, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
/**
 * @file hb_hardware_info_j6b.h
 *
 * @NO{S05E03C02}
 * @ASIL{B}
 */
#ifndef HB_HARDWARE_INFO_J6B_H
#define HB_HARDWARE_INFO_J6B_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define MCU_UART0_REG_BASE (0x25005000)
#define MCU_UART0_REG_LENGTH (4096U)
#define MCU_UART1_REG_BASE (0x25005000)
#define MCU_UART1_REG_LENGTH (4096U)
#define CPU_UART0_REG_BASE (0x25005000)
#define CPU_UART0_REG_LENGTH (4096U)
#define CPU_UART1_REG_BASE (0x25005000)
#define CPU_UART1_REG_LENGTH (4096U)
#define CPU_MBOX0_REG_BASE (0x25870000)
#define CPU_MBOX0_REG_LENGTH (4096U)
#define CPU_MBOX1_REG_BASE (0x25880000)
#define CPU_MBOX1_REG_LENGTH (4096U)

/* cpu RTC 64KB */
#define CPU_RTC_REG_BASE (0x25A00000) //shadow
#define CPU_RTC_REG_LENGTH (0x10000U)
#define CPU_RTC_REG_TIME_VAL0 (0x28U)
#define CPU_RTC_REG_TIME_VAL1 (0x2CU)

/* cpu hwspinlock 64KB */
#define CPU_HWSPINLOCK_INS0_REG_BASE (0x25860000)
#define CPU_HWSPINLOCK_INS0_REG_LENGTH (0x10000U)

/* cpusys router 64KB */
#define CPUSYS_ROUTER_REG_BASE (0x25830000)
#define CPUSYS_ROUTER_REG_LENGTH (0x10000U)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* HB_HARDWARE_INFO_J6B_H */
