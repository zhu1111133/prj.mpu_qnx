/*
 *    COPYRIGHT NOTICE
 *   Copyright 2024 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#ifndef HB_AON_H
#define HB_AON_H

#define AON_BASE_ADDR              (0x20140000)
#define AON_APB_REG                (AON_BASE_ADDR + 0x0)
#define BOOTSTRAP_REG              (AON_APB_REG + 0x68)

#define AON_BASE_ADDR2             (0x20144000)
#define AON_APB_REG2               (AON_BASE_ADDR2 + 0x0)
#define BOOTROM_COUNT_REG          (AON_APB_REG2 + 0x8)
#define BOOTROM_BOOTINFO_REG       (AON_APB_REG2 + 0xc)


/* mcu sram addr 0x3fff7000u, size 0x8000 */
#define AON_SRAM_BASE               (0x3fff7000)

#define AON_SRAM_POWER              (AON_SRAM_BASE + 0x0)     /* size 0x20 */
#define AON_SRAM_INT_ROUTER         (AON_SRAM_BASE + 0x20)     /* size 0x10 */
#define AON_SRAM_CAMSYS             (AON_SRAM_BASE + 0x30)     /* size 0x400 */
#define AON_SRAM_ADC                (AON_SRAM_BASE + 0x430)     /* size 0x10 */
#define	    ADC_CH0                 (AON_SRAM_ADC + 0x0)
#define	    ADC_CH1                 (AON_SRAM_ADC + 0x4)
#define	    ADC_CH2                 (AON_SRAM_ADC + 0x8)
#define AON_SRAM_SECURE_DEBUG       (AON_SRAM_BASE + 0x440)     /* size 0x40 */
#define	    SECURE_DEBUG_ANTIROLLBACK   (AON_SRAM_SECURE_DEBUG + 0x0)
#define	    SECURE_DEBUG_MASK           (AON_SRAM_SECURE_DEBUG + 0x4)
#define	    SECURE_DEBUG_SECURE_LABLE   (AON_SRAM_SECURE_DEBUG + 0x8)
#define SECURE_LIFECYCLE            (AON_SRAM_BASE + 0x460)     /* size 0x10 */
#define AON_SRAM_REMOTEPROC         (AON_SRAM_BASE + 0x480)     /* size 0x10 */
#define AON_SRAM_R52_SBIST          (AON_SRAM_BASE + 0x490)     /* size 0x20 */
#define AON_SRAM_SAFETY_LIB         (AON_SRAM_BASE + 0x4B0)     /* size 0x100 */
#define AON_SRAM_CHIP_ID            (AON_SRAM_BASE + 0x5B0)     /* size 0x20 */
#define	    CHIP_ID_BOARDUID0            (AON_SRAM_CHIP_ID + 0x0)
#define	    CHIP_ID_BOARDUID1            (AON_SRAM_CHIP_ID + 0x4)
#define	    CHIP_ID_BOARDUID2            (AON_SRAM_CHIP_ID + 0x8)
#define	    CHIP_ID_BOARDUID3            (AON_SRAM_CHIP_ID + 0xC)
#define	    CHIP_ID_CHIPID               (AON_SRAM_CHIP_ID + 0x10)
#define CHIP_PG_MAP                 (AON_SRAM_BASE + 0x5C4)
#define AON_SRAM_ADC_VALUE          (AON_SRAM_BASE + 0x5D0)     /* size 0x10 */
#define AON_SRAM_SPL_INFO           (AON_SRAM_BASE + 0x73E0)     /* size 0x10 */
#define	    SPL_INFO_SHM_SLOT            (AON_SRAM_SPL_INFO + 0x0)
#define	    SPL_INFO_SHM_BASE            (AON_SRAM_SPL_INFO + 0x4)
#define	    SPL_INFO_SHM_SIZE            (AON_SRAM_SPL_INFO + 0x8)
#define	    SPL_INFO_CURSLOT_IDX         (AON_SRAM_SPL_INFO + 0xc)
#define AON_SRAM_DDR_INIT           (AON_SRAM_BASE + 0x73F0)     /* size 0x10 */
//#define AON_SRAM_DDR_RESUME_PARAM   (0x232105E0u)     /* size 0x6C00 */


//#define U32_VAL(x) 	(*((uint32_t*)x))
#define U32_VAL(x) 	readl(x)
#define WRITE_U32_VAL(val, adr) 	writel(val, adr)

#endif
