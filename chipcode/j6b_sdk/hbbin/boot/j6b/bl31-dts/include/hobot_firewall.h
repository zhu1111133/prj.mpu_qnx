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
#include "hobot_j6b_pd.h"


#define RECOVERY_IDX_TOP			(0)

#define SYS_INFO_REG_ADDR			0x20144060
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
#define MASTER_ID_SECURITYISLAND_HSM_CPU                            (0x04)
#define MASTER_ID_SECURITYISLAND_DAP2HSM_APB1                       (0x01)
#define MASTER_ID_SECURITYISLAND_HSM_HASH                           (0x02)
#define MASTER_ID_SECURITYISLAND_HSM_SKE                            (0x03)

/* VIDEO SYS */
#define MASTER_ID_VIDEO_VPU0                                        (0x10)
#define MASTER_ID_VIDEO_VPU1                                        (0x13)

/* CAM SYS */
#define MASTER_ID_CAM_CPE0_CIM0                                     (0x20)
#define MASTER_ID_CAM_CPE0_CIM1                                     (0x21)
#define MASTER_ID_CAM_CPE0_ISP0                                     (0x22)
#define MASTER_ID_CAM_CPE0_ISP1                                     (0x23)
#define MASTER_ID_CAM_CPE0_PYD0                                     (0x24)
#define MASTER_ID_CAM_CPE0_PYD1                                     (0x25)
#define MASTER_ID_CAM_CPE_LITE_CIM0_0                               (0x30)
#define MASTER_ID_CAM_CPE_LITE_CIM0_1                               (0x31)
#define MASTER_ID_CAM_CPE_LITE_GDC0                                 (0x32)
#define MASTER_ID_CAM_CPE_LITE_PYD0_0                               (0x33)
#define MASTER_ID_CAM_CPE_LITE_PYD0_1                               (0x34)
#define MASTER_ID_CAM_CPE_LITE_STITCH                               (0x35)
#define MASTER_ID_CAM_IDE_IDU0                                      (0x36)

/* VDSP SYS */
/* VDSP SYS */
#define MASTER_ID_VDSP_VDSP0M0                                      (0x68)
#define MASTER_ID_VDSP_VDSP0M1                                      (0x69)
#define MASTER_ID_VDSP_CSIGHT                                       (0x6D)

/* PERI SYS */
#define MASTER_ID_PERI_SDEMMC0                                      (0x71)
#define MASTER_ID_PERI_XSPI                                         (0x72)
#define MASTER_ID_PERI_PDMA                                         (0x73)
#define MASTER_ID_PERI_ETH0_RGMII                                   (0x74)
#define MASTER_ID_PERI_ETH1_RGMII                                   (0x75)

/* TOP SYS */
#define MASTER_ID_NOC_DMA                                           (0xA0)
#define MASTER_ID_NOC_CORESIGHT_AP                                  (0xA1)
#define MASTER_ID_MT_CORESIGHT_ETR                                  (0xA2)

/* BPU SYS */
#define MASTER_ID_BPU                                               (0xB0)
#define MASTER_ID_BPU_RV                                            (0xB1)

#define MASTER_ID_BPU_ALL \
		MASTER_ID_BPU \
		MASTER_ID_BPU_RV

/* MCU SYS */
#define MASTER_ID_MCU_R52CLUSTER0_M0P0                              (0xD0)
#define MASTER_ID_MCU_R52CLUSTER1_M0P0                              (0xD1)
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
		MASTER_ID_MCU_R52CLUSTER0_M0P0 \
		MASTER_ID_MCU_R52CLUSTER1_M0P0 \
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

/* CPU SYS */
#define MASTER_ID_CPU_DSU0CORE0                                     (0xF0)
#define MASTER_ID_CPU_DSU0CORE1                                     (0xF1)
#define MASTER_ID_CPU_DSU0CORE2                                     (0xF2)
#define MASTER_ID_CPU_DSU0CORE3                                     (0xF3)
#define MASTER_ID_CPU_DSUCACHE_WRITE_BACK                           (0xFF)

#define MASTER_ID_CPU_ALL \
		MASTER_ID_CPU_DSU0CORE0  \
		MASTER_ID_CPU_DSU0CORE1 \
		MASTER_ID_CPU_DSU0CORE2 \
		MASTER_ID_CPU_DSU0CORE3 \
		MASTER_ID_CPU_DSUCACHE_WRITE_BACK

#endif /* HOBOT_FIREWALL_H */
