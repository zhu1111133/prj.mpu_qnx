/*
 *    COPYRIGHT NOTICE
 *   Copyright 2024 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#ifndef HB_AON_H
#define HB_AON_H

#define AON_BASE_ADDR              (0x23200000u)
//#define AON_APB_REG                (AON_BASE_ADDR + 0u)
//#define BOOTROM_COUNT_REG          (AON_APB_REG + 0x24)
//#define BOOTROM_BOOTINFO_REG       (AON_APB_REG + 0x28)
//#define RVBAR_ADDR                 (AON_APB_REG + 0x40)
//#define BOOTSTRAP_REG              (AON_APB_REG + 0x68)
#define AON_APB_REG                (0x23200000u)
#define BOOTROM_COUNT_REG          (0x23200024u)
#define BOOTROM_BOOTINFO_REG       (0x23200028u)
#define RVBAR_ADDR                 (0x23200040u)
#define BOOTSTRAP_REG              (0x23200068u)


/*
  J6E AonSram 64K
  SRAM0 0x23210000 - 0x23217FFF
  SRAM1 0x23218000 - 0x2321FFFF
 */
#define AON_SRAM_POWER              (0x23210000u)     /* size 0x20 */
#define AON_SRAM_INT_ROUTER         (0x23210020u)     /* size 0x10 */
#define AON_SRAM_CAMSYS             (0x23210030u)     /* size 0x400 */
#define AON_SRAM_ADC                (0x23210430u)     /* size 0x10 */
//#define		ADC_CH0                 (AON_SRAM_ADC + 0u)
//#define		ADC_CH1                 (AON_SRAM_ADC + 4u)
//#define		ADC_CH2                 (AON_SRAM_ADC + 8u)
#define		ADC_CH0                 (0x23210430u)
#define		ADC_CH1                 (0x23210434u)
#define		ADC_CH2                 (0x23210438u)
#define AON_SRAM_SECURE_DEBUG       (0x23210440u)     /* size 0x40 */
//#define SECURE_DEBUG_ANTIROLLBACK   (AON_SRAM_SECURE_DEBUG + 0u)
//#define SECURE_DEBUG_MASK           (AON_SRAM_SECURE_DEBUG + 4u)
//#define SECURE_DEBUG_SECURE_LABLE   (AON_SRAM_SECURE_DEBUG + 8u)
#define SECURE_DEBUG_ANTIROLLBACK   (0x23210440u)
#define SECURE_DEBUG_MASK           (0x23210444u)
#define SECURE_DEBUG_SECURE_LABLE   (0x23210448u)
#define SECURE_LIFECYCLE            (0x23210460u)
#define AON_SRAM_REMOTEPROC         (0x23210480u)     /* size 0x10 */
#define AON_SRAM_R52_SBIST          (0x23210490u)     /* size 0x20 */
#define AON_SRAM_SAFETY_LIB         (0x232104B0u)     /* size 0x100 */
#define AON_SRAM_CHIP_ID            (0x232105B0u)     /* size 0x20 */
//#define CHIP_ID_BOARDUID            (AON_SRAM_CHIP_ID + 0u)
//#define CHIP_ID_CHIPID              (AON_SRAM_CHIP_ID + 16u)
#define CHIP_ID_BOARDUID0            (0x232105B0u)
#define CHIP_ID_BOARDUID1            (0x232105B4u)
#define CHIP_ID_BOARDUID2            (0x232105B8u)
#define CHIP_ID_BOARDUID3            (0x232105Bcu)
#define CHIP_ID_CHIPID              (0x232105C0u)
#define CHIP_PG_MAP                 (0x232105C4u)
#define AON_SRAM_ADC_VALUE          (0x232105D0u)     /* size 0x10 */
#define AON_SRAM_SPL_INFO           (0x232173E0u)     /* size 0x10 */
//#define SPL_INFO_SHM_SLOT           (AON_SRAM_SPL_INFO + 0u)
//#define SPL_INFO_SHM_BASE           (AON_SRAM_SPL_INFO + 4u)
//#define SPL_INFO_SHM_SIZE           (AON_SRAM_SPL_INFO + 8u)
#define SPL_INFO_SHM_SLOT           (0x232173E0u)
#define SPL_INFO_SHM_BASE           (0x232173E4u)
#define SPL_INFO_SHM_SIZE           (0x232173E8u)
#define AON_SRAM_DDR_INIT           (0x232173F0u)     /* size 0x10 */
//#define AON_SRAM_DDR_RESUME_PARAM   (0x232105E0u)     /* size 0x6C00 */


//#define U32_VAL(x) 	(*((uint32_t*)x))
#define U32_VAL(x) 	readl(x)

#endif
