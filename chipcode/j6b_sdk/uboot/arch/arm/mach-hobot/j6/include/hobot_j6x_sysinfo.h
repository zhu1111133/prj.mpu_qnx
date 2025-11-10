// SPDX-License-Identifier: BSD-2-Clause
/*
 * Copyright (c) 2023, Linaro Limited
 */

#ifndef __HOBOT_J6X_SYSINFO_H__
#define __HOBOT_J6X_SYSINFO_H__

#define SYSINFO_ADDR 0x23200060

#define MP4_SYS		BIT(0)
#define CMN_SYS		BIT(1)
#define MCU_SYS		BIT(2)
#define AON_SYS		BIT(3)
#define PERI_SYS	BIT(4)
#define VDSP_SYS	BIT(5)
#define VIDEO_SYS	BIT(6)
#define GPU_SYS		BIT(7)
#define SRAM_SYS	BIT(8)
#define HSI_SYS		BIT(9)
#define CAM_SYS		BIT(10)
#define BPU_SYS		BIT(11)
#define DDR0_SYS	BIT(12)
#define DDR1_SYS	BIT(13)
#define DDR2_SYS	BIT(14)
#define DDR3_SYS	BIT(15)
#define DDR4_SYS	BIT(16)
#define DDR5_SYS	BIT(17)
#define MP2_SYS		BIT(18)

enum hb_sys_info {
	HB_MP4_SYS = MP4_SYS,
	HB_CMN_SYS = CMN_SYS,
	HB_MCU_SYS = MCU_SYS,
	HB_AON_SYS = AON_SYS,
	HB_PERI_SYS = PERI_SYS,
	HB_VDSP_SYS = VDSP_SYS,
	HB_VIDEO_SYS = VIDEO_SYS,
	HB_GPU_SYS = GPU_SYS,
	HB_SRAM_SYS = SRAM_SYS,
	HB_HSI_SYS = HSI_SYS,
	HB_CAM_SYS = CAM_SYS,
	HB_BPU_SYS = BPU_SYS,
	HB_DDR0_SYS = DDR0_SYS,
	HB_DDR1_SYS = DDR1_SYS,
	HB_DDR2_SYS = DDR2_SYS,
	HB_DDR3_SYS = DDR3_SYS,
	HB_DDR4_SYS = DDR4_SYS,
	HB_DDR5_SYS = DDR5_SYS,
	HB_MP2_SYS = MP2_SYS,
};

struct alias_to_sys {
	enum hb_sys_info this_sys;
	char alias[32];
};
#endif /* __HOBOT_J6X_SYSINFO_H__ */
