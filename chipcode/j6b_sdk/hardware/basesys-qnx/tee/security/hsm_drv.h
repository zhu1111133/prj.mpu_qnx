/**
 * @file hsm.h
 * 
 * @NO{S01E04C02}
 * 
 * @ASIL{B}
 * 
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef __HSM_H_H__
#define __HSM_H_H__ /*PRQA S 0603*/ /* Linux header define style */

#ifdef __linux__
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/miscdevice.h>
#endif

#ifdef __QNX__
#include <osal.h>
#endif

#define HSM_BANNER_SIZE              (64U)
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
#define HSM_OPENINFO_BASE           (0x3FFF3000u)
#else
#define HSM_OPENINFO_BASE            (0xCDF7000U)
#endif

/**
 * @struct hsm_open_info
 * @brief Define hsm open info to host
 * @NO{S01E04C02}
 */
struct hsm_open_info
{
    uint8_t   id_data[20];
    uint8_t   ufs_trim[4];
    uint8_t   trim_data[80];
    uint8_t   partial_good[8];
    uint8_t   host_config[8];
    uint8_t   reserved[3912];
    uint8_t   hsm_banner[HSM_BANNER_SIZE];
};
/**
 * @NO{S01E04C02}
 * @brief get info from hsm
 * 
 * @retval <0: failure
 * @retval =0: success
 * 
 * @data_read hsm_open_info
 * @data_updated None
 * @compatibility None
 *  
 * @callgraph
 * @callergraph
 * @design
 */
int32_t hsm_open_info_get(struct hsm_open_info **hsm_info);

#endif //__HSM_H_H__
