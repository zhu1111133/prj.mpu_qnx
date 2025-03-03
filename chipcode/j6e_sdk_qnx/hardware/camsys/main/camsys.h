/**
 * @file: camsys.h
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_CAMSYS_H
#define HOBOT_CAMSYS_H
#include "osal.h"

/**
 * The MAX hardware instance number of CIM
 */
#define CIM_MAX_NUM		3
/**
 * The MAX hardware instance number of ISP
 */
#define ISP_MAX_NUM		2
/**
 * The MAX hardware instance number of PYM
 */
#define PYM_MAX_NUM		3
/**
 * The MAX hardware instance number of GDC
 */
#define GDC_MAX_NUM		1
/**
 * The MAX hardware instance number of YNR
 */
#define YNR_MAX_NUM		1
/**
 * The MAX hardware instance number of STITCH
 */
#define STITCH_MAX_NUM 1
/**
 * The MAX hardware instance number of VIN
 */
#define VIN_NODE_MAX_NUM 3
#define CAMSYS_MAX_NUM		1
/**
 * The MAX hardware instance number of MIPI PYH
 */
#define MIPI_PYH_MAX_NUM	1
/**
 * The MAX hardware instance number of LPWM
 */
#define LPWM_MAX_NUM  3
/**
 * The MAX hardware instance number of IDU
 */
#define IDU_MAX_NUM  2
/**
 * The MAX hardware instance number of MIPIDEV
 */
#define MIPIDEV_MAX_NUM  2

/*MIPI driver CONFIG*/
#define CONFIG_ARCH_HOBOT_SOC_SIGIE
#define CONFIG_HOBOT_MIPI_CSI
#define CONFIG_HOBOT_MIPI_CSI_DRV
#define CONFIG_HOBOT_MIPI_HOST
#define CONFIG_HOBOT_MIPI_HOST_MAX_NUM 6
#define CONFIG_HOBOT_MIPI_DEV_MAX_NUM 2
#define CONFIG_HOBOT_MIPI_PHY
#define CONFIG_HOBOT_DIAG_FUSA
#define CONFIG_HOBOT_MIPI_CSI_HOST_STL

extern s32 hobot_vin_node_init(int index);
extern int hobot_vin_vcon_module_init(void);
extern int j6_camsys_init(void);
extern void *vpf_thread(void *arg);
extern void *hobot_mipi_phy_thread(void *arg);
extern void *cim_thread(void *arg);
extern void *isp_thread(void *arg);
extern void *pym_thread(void *arg);
extern void *gdc_thread(void *arg);
extern void *ynr_thread(void *arg);
extern void *stitch_thread(void *arg);
extern void *hobot_sensor_thread(void *arg);
extern void *hobot_deserial_thread(void *arg);
extern int hobot_lpwm_init(void);
extern void *lpwm_thread(void *arg);
extern void *idu_thread(void *arg);
extern void *ide_thread(void *arg);
extern void *mipidev_thread(void *arg);
extern void *mipidsi_thread(void *arg);
extern void *mipidphy_thread(void *arg);
extern int32_t hobot_mipi_csi_debug_init(void);

#endif
