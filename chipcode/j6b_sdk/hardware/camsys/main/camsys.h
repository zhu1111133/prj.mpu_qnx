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

#define CAMSYS_MAX_ENTITYS_MUN 20u
struct camsys_thread_entity {
	pthread_t thread_id;
    u32 hw_nums;
	u32 index;
	struct platform_device *pdev[8];
	s32 (*func_driver_remove)(struct platform_device *pdev);
    void* (*func_driver_probe)(void *arg);
    s32 (*func_driver_init)(void);
	void (*func_driver_exit)(void);
	int32_t (*func_driver_suspend)(struct device *dev);
	int32_t (*func_driver_resume) (struct device *dev);
    char* stl_init_symbol;
    char* stl_exit_symbol;
	void *data;
};
#if defined CONFIG_ARCH_HOBOT_SOC_SIGIE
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
/**
 * The MAX hardware instance number of IDU
 */
#define IDU_MAX_NUM  2
/**
 * The MAX hardware instance number of MIPIDEV
 */
#define MIPIDEV_MAX_NUM  2
/**
 * The MAX hardware instance number of LPWM
 */
#define LPWM_MAX_NUM	3

#define CONFIG_HOBOT_MIPI_DEV_MAX_NUM 2

#elif defined CONFIG_ARCH_HOBOT_SOC_SIGIB
/**
 * The MAX hardware instance number of CIM
 */
#define CIM_MAX_NUM		2
/**
 * The MAX hardware instance number of ISP
 */
#define ISP_MAX_NUM		1
/**
 * The MAX hardware instance number of PYM
 */
#define PYM_MAX_NUM		2
/**
 * The MAX hardware instance number of GDC
 */
#define GDC_MAX_NUM		1
/**
 * The MAX hardware instance number of STITCH
 */
#define YNR_MAX_NUM		0
/**
 * The MAX hardware instance number of STITCH
 */
#define STITCH_MAX_NUM  0
/**
 * The MAX hardware instance number of VIN
 */
#define VIN_NODE_MAX_NUM 2
/**
 * The MAX hardware instance number of IDU
 */
#define IDU_MAX_NUM  1
/**
 * The MAX hardware instance number of MIPIDEV
 */
#define MIPIDEV_MAX_NUM  1
/**
 * The MAX hardware instance number of LPWM
 */
#define LPWM_MAX_NUM	1

#define CONFIG_HOBOT_MIPI_DEV

#define CONFIG_HOBOT_MIPI_DEV_MAX_NUM 1

#define CONFIG_HOBOT_SENSOR_NUM (12u)

#endif

/*MIPI driver CONFIG*/
#define CONFIG_HOBOT_MIPI_CSI
#define CONFIG_HOBOT_MIPI_CSI_DRV
#define CONFIG_HOBOT_MIPI_HOST
#define CONFIG_HOBOT_MIPI_HOST_MAX_NUM 6
#define CONFIG_HOBOT_MIPI_PHY
#define CONFIG_HOBOT_DIAG_FUSA
#define CONFIG_HOBOT_MIPI_CSI_HOST_STL

extern void *hobot_vin_node_thread(void *arg);
extern int hobot_vin_vcon_module_init(void);
extern int j6_camsys_init(void);
extern void j6_camsys_exit(void);
extern void *vpf_thread(void *arg);
extern void *hobot_mipi_phy_thread(void *arg);
extern void *cim_thread(void *arg);
extern void *isp_thread(void *arg);
extern void *pym_thread(void *arg);
extern void *gdc_thread(void *arg);
extern void *ynr_thread(void *arg);
extern void *stitch_thread(void *arg);
extern int	hobot_sensor_init(void);
extern void hobot_sensor_exit(void);
extern int hobot_deserial_init(void);
extern void hobot_deserial_exit(void);
extern int  hobot_lpwm_init(void);
extern void hobot_lpwm_exit(void);
extern void *idu_thread(void *arg);
extern void *ide_thread(void *arg);
extern void *mipidev_thread(void *arg);
#ifndef CONFIG_ARCH_HOBOT_SOC_SIGIB
extern void *mipidsi_thread(void *arg);
#else
extern void sensor_dev_set_defualt_num(uint32_t sen_num);
#endif
extern void *mipidphy_thread(void *arg);
extern int32_t hobot_mipi_csi_debug_init(void);
extern void hobot_mipi_csi_debug_exit(void);

#endif
