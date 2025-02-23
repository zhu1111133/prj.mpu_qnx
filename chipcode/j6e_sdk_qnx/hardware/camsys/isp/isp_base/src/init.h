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

#include "init_os.h"

int32_t isp_fw_deinit_func(uint32_t hw_id);
int32_t isp_fw_init_func(uint32_t hw_id);
int32_t isp_platform_probe(struct platform_device *pdev);
int32_t fw_module_remove(struct platform_device *pdev);

#define ISP_CDMA_BUFFER_SIZE 0x00300000
#define ISP_CDMA_BUFFER_TYPE ISP_STAT_BUFFER_MASK
#define CPE_TOP_OFFSET 0x40000

//extern int32_t isp_platform_probe(struct platform_device *pdev);
//extern int32_t fw_module_remove(struct platform_device *pdev);

#endif
