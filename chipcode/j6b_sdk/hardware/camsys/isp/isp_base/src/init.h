/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2021 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/

#if !defined(__INIT_H__)
#define __INIT_H__

#ifndef HOBOT_MCU_CAMSYS
#include "vio_mem.h" //Temporary modification for mcu
#endif

int32_t isp_fw_deinit_func(uint32_t hw_id);
int32_t isp_fw_init_func(uint32_t hw_id);

#define ISP_CDMA_BUFFER_SIZE 0x00300000
#define ISP_CDMA_BUFFER_TYPE ISP_STAT_BUFFER_MASK
#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIP) || defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define CPE_TOP_OFFSET 0x40000
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
#define CPE_TOP_OFFSET (0x30000)
#define CPE_WARP_OFFSET (0x20000)
#endif

extern int32_t isp_platform_probe(struct platform_device *pdev);
extern int32_t fw_module_remove(struct platform_device *pdev);

#endif
