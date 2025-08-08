/**
 *
 * Device Tree binding constants for hobot firewall config
 *
 * Copyright(C) 2023-2025, Horizon Robotics Co., Ltd. All rights reserved
 * Author: Lianghong Liu <lianghong01.liu@hobot.cc>
 *
 */

#ifndef HOBOT_FIREWALL_H
#define HOBOT_FIREWALL_H
#include "hobot_j6e_pd.h"


#define RECOVERY_IDX_TOP			(0)

#define SYS_INFO_REG_ADDR			0x23200060
#define FW_SIZE					0x1EC0

#define SYS_MASK_MP4				(0x1 << 0)
#define SYS_MASK_CMN				(0x1 << 1)
#define SYS_MASK_MCU				(0x1 << 2)
#define SYS_MASK_AON				(0x1 << 3)
#define SYS_MASK_PERI				(0x1 << 4)
#define SYS_MASK_VDSP				(0x1 << 5)
#define SYS_MASK_VIDEO				(0x1 << 6)
#define SYS_MASK_GPU				(0x1 << 7)
#define SYS_MASK_HSI				(0x1 << 9)
#define SYS_MASK_CAM				(0x1 << 10)
#define SYS_MASK_BPU				(0x1 << 11)
#define SYS_MASK_DDR0				(0x1 << 12)
#define SYS_MASK_DDR1				(0x1 << 13)
#define SYS_MASK_DDR2				(0x1 << 14)
#define SYS_MASK_MP2				(0x1 << 18)

#define PERI_BASE				0x39000000
/* 16M */
#define PERI_SIZE				0x01000000
#define PERI_APB0_FW				0x39050000
#define PERI_pdma_axi_mem_fw			0x39080000
#define PERI_APB0_FW				0x39050000
#define PERI_APB0_FW				0x39050000
#define PERI_APB0_FW				0x39050000

#define VDSP_BASE				0x35000000
/* 16M */
#define VDSP_SIZE				0x01000000

#define VIDEO_BASE				0x36000000
/* 16M */
#define VIDEO_SIZE				0x01000000

#define GPU_BASE				0x26000000
/* 16M */
#define GPU_SIZE				0x01000000

#define HSI_BASE				0x33000000
/* 32M */
#define HSI_SIZE				0x02000000

#define CAM_BASE				0x37000000
/* 32M */
#define CAM_SIZE				0x2000000

#define BPU_BASE				0x28000000
/* 16M */
#define BPU_SIZE				0x01000000

#define VIDEO_BASE				0x36000000
/* 16M */
#define VIDEO_SIZE				0x01000000

#define MP2_BASE				0x30800000
/* 8M */
#define MP2_SIZE				0x00800000

#define MP4_BASE				0x30000000
/* 8M */
#define MP4_SIZE				0x00800000
#define MP4_APB1_FW				0x30000000
#define MP4_APB2_FW				0x30140000

#define MCU_BASE				0x22200000
#define MCU_SIZE				0x01CF0000

#define MCU_AXI0_FW				0x236f0000
#define MCU_AXI1_FW				0x23030000
#define MCU_AXI3_FW				0x23050000
#define MCU_APB0_FW				0x23000000
#define MCU_APB1_FW				0x23520000
#define MCU_APB2_FW				0x22200000
#define MCU_APB3_FW				0x22300000
#define MCU_APB4_FW				0x23010000
#define MCU_AHB0_FW				0x23020000
#define MCU_AHB1_FW				0x23530000

#define MEDIA_TOP_BASE				0x29000000
#define MEDIA_TOP_SIZE				0x01000000

#define MEDIA_BOTTOM_BASE			0x2a000000
#define MEDIA_BOTTOM_SIZE			0x01000000

#define CMN_BASE				0x2b000000
#define CMN_SIZE				0x05000000

/* MASTER ID */
/* HSM SYS */
#define MASTER_ID_SECURITYISLAND_HSM_CPU                            (0x00)
#define MASTER_ID_SECURITYISLAND_DAP2HSM_APB1                       (0x01)
#define MASTER_ID_SECURITYISLAND_HSM_HASH                           (0x02)
#define MASTER_ID_SECURITYISLAND_HSM_SKE                            (0x03)

/* VIDEO SYS */
#define MASTER_ID_VIDEO_VPU                                         (0x10)
#define MASTER_ID_VIDEO_JPU0                                        (0x11)

/* CAM SYS */
#define MASTER_ID_CAM_CPE0_CIM0                                     (0x20)
#define MASTER_ID_CAM_CPE0_CIM1                                     (0x21)
#define MASTER_ID_CAM_CPE0_ISP0                                     (0x22)
#define MASTER_ID_CAM_CPE0_ISP1                                     (0x23)
#define MASTER_ID_CAM_CPE0_PYD0                                     (0x24)
#define MASTER_ID_CAM_CPE0_PYD1                                     (0x25)
#define MASTER_ID_CAM_CPE0_YNR                                      (0x26)
#define MASTER_ID_CAM_CPE1_CIM0                                     (0x28)
#define MASTER_ID_CAM_CPE1_CIM1                                     (0x29)
#define MASTER_ID_CAM_CPE1_ISP0                                     (0x2A)
#define MASTER_ID_CAM_CPE1_ISP1                                     (0x2B)
#define MASTER_ID_CAM_CPE1_PYD0                                     (0x2C)
#define MASTER_ID_CAM_CPE1_PYD1                                     (0x2D)
#define MASTER_ID_CAM_CPE1_YNR                                      (0x2E)
#define MASTER_ID_CAM_CPE_LITE_CIM0                                 (0x40)
#define MASTER_ID_CAM_CPE_LITE_CIM0_1                               (0x41)
#define MASTER_ID_CAM_CPE_LITE_GDC                                  (0x44)
#define MASTER_ID_CAM_CPE_LITE_PYM0                                 (0x45)
#define MASTER_ID_CAM_CPE_LITE_PYM1                                 (0x46)
#define MASTER_ID_CAM_CPE_LITE_STITCH0                              (0x48)
#define MASTER_ID_CAM_IDE_IDU0                                      (0x5A)
#define MASTER_ID_CAM_IDE_IDU1                                      (0x5B)
#define MASTER_ID_CAM_TCU                                           (0x5E)

/* GPU SYS */
#define MASTER_ID_GPU_GPUSLICE0                                     (0x60)

/* VDSP SYS */
/* VDSP SYS */
#define MASTER_ID_VDSP_VDSP0M0                                      (0x68)
#define MASTER_ID_VDSP_VDSP0M1                                      (0x69)
#define MASTER_ID_VDSP_CSIGHT                                       (0x6D)

/* PERI SYS */
#define MASTER_ID_PERI_UFS                                          (0x70)
#define MASTER_ID_PERI_SDEMMC0                                      (0x71)
#define MASTER_ID_PERI_USB                                          (0x73)
#define MASTER_ID_PERI_PDMA                                         (0x74)
#define MASTER_ID_PERI_CRC                                          (0x7C)

/* HSI SYS */
#define MASTER_ID_HSI_PCIE0                                         (0x90)
#define MASTER_ID_HSI_PCIE1                                         (0x91)
#define MASTER_ID_HSI_GMAC0                                         (0x98)
#define MASTER_ID_HSI_GMAC1                                         (0x99)
#define MASTER_ID_HSI_TCU                                           (0x9C)

/* TOP1 SYS */
#define MASTER_ID_TOP_MMT_DMA0                                      (0xA0)
#define MASTER_ID_TOP_MMT_DMA1                                      (0xA1)
#define MASTER_ID_TOP_DMA2                                          (0xA2)
#define MASTER_ID_TOP_MMB_TCU                                       (0xA5)

/* BPU SYS */
#define MASTER_ID_BPU_LS0_0                                         (0xC0)
#define MASTER_ID_BPU_LS0_1                                         (0xC1)
#define MASTER_ID_BPU_RV                                            (0xC2)
#define MASTER_ID_BPU_LS1_0                                         (0xC8)
#define MASTER_ID_BPU_LS1_1                                         (0xC9)
#define MASTER_ID_BPU_TCU                                           (0xC3)

/* MCU SYS */
#define MASTER_ID_MCU_R52CLUSTER0                                   (0xD0)
#define MASTER_ID_MCU_R52CLUSTER1C0                                 (0xD2)
#define MASTER_ID_MCU_R52CLUSTER1C1                                 (0xD3)
#define MASTER_ID_MCU_XSPI                                          (0xD6)
#define MASTER_ID_MCU_ETHERNETRGMII                                 (0xD7)
#define MASTER_ID_MCU_MDMA0                                         (0xD8)
#define MASTER_ID_MCU_MDMA1                                         (0xD9)
#define MASTER_ID_MCU_BIF_SPI                                       (0xDA)
#define MASTER_ID_MCU_CORESIGHTETR                                  (0xDB)
#define MASTER_ID_MCU_CORESIGHTAP                                   (0xDD)
#define MASTER_ID_MCU_CRC                                           (0xDC)
#define MASTER_ID_MCU_PDMA                                          (0xDE)
#define MASTER_ID_MCU_GMTRANS                                       (0xDF)

#define MASTER_ID_MCU_ALL \
		MASTER_ID_MCU_R52CLUSTER0 \
		MASTER_ID_MCU_R52CLUSTER1C0 \
		MASTER_ID_MCU_R52CLUSTER1C1  \
		MASTER_ID_MCU_XSPI \
		MASTER_ID_MCU_ETHERNETRGMII \
		MASTER_ID_MCU_MDMA0 \
		MASTER_ID_MCU_MDMA1 \
		MASTER_ID_MCU_BIF_SPI \
		MASTER_ID_MCU_CORESIGHTETR \
		MASTER_ID_MCU_CORESIGHTAP \
		MASTER_ID_MCU_CRC \
		MASTER_ID_MCU_PDMA \
		MASTER_ID_MCU_GMTRANS

/* TOP2 SYS */
#define MASTER_ID_TOP_CMN_CORESIGHTETR                              (0xE0)
#define MASTER_ID_TOP_CMN_CORESIGHTAP                               (0xE1)
#define MASTER_ID_TOP_A78AE_CORESIGHT_ETR                           (0xE2)

/* CPU SYS */
#define MASTER_ID_CPU_CORESIGHT_CMN                                 (0xEB)
#define MASTER_ID_CPU_GICD0                                         (0xEC)
#define MASTER_ID_CPU_MSI_GEN                                       (0xEF)
#define MASTER_ID_CPU_DSU0CORE0                                     (0xF0)
#define MASTER_ID_CPU_DSU0CORE1                                     (0xF1)
#define MASTER_ID_CPU_DSU0CORE2                                     (0xF2)
#define MASTER_ID_CPU_DSU0CORE3                                     (0xF3)
#define MASTER_ID_CPU_DSU1CORE4                                     (0xF4)
#define MASTER_ID_CPU_DSU1CORE5                                     (0xF5)

#define MASTER_ID_CPU_ALL \
		MASTER_ID_CPU_CORESIGHT_CMN \
		MASTER_ID_CPU_GICD0 \
		MASTER_ID_CPU_MSI_GEN \
		MASTER_ID_CPU_DSU0CORE0  \
		MASTER_ID_CPU_DSU0CORE1 \
		MASTER_ID_CPU_DSU0CORE2 \
		MASTER_ID_CPU_DSU0CORE3 \
		MASTER_ID_CPU_DSU1CORE4 \
		MASTER_ID_CPU_DSU1CORE5

#endif /* HOBOT_FIREWALL_H */
