/*
 * $QNXLicenseC:
 * Copyright 2019, QNX Software Systems.
 *
 * Licensed under the Apache License, Version 2.0 (the "License"). You
 * may not reproduce, modify or distribute this software except in
 * compliance with the License. You may obtain a copy of the License
 * at: http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" basis,
 * WITHOUT WARRANTIES OF ANY KIND, either express or implied.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#ifndef __HWINFO_J6E_H_INCLUDED
#define __HWINFO_J6E_H_INCLUDED

#include <hw/sysinfo.h>

/*
 * =============================================================================
 *
 *                                B U S E S
 *
 * =============================================================================
*/
#define J6E_HWI_I2C                        HWI_ITEM_BUS_I2C
#define J6E_HWI_IIC                        "iic"

#define J6E_HWI_SPI                        HWI_ITEM_BUS_SPI
#define J6E_HWI_RPC_WBUF                   "wbuf"
#define J6E_HWI_RPC_WBUF_SIZE              "wbuf_size"

#define J6E_HWI_SDHI                       HWI_ITEM_BUS_SDIO
#define J6E_HWI_SDHI_PWR                   "sdio,pwr"
#define J6E_HWI_SDHI_PWR_REG               "pwr_offset"
#define J6E_HWI_SDHI_PWR_VDD               "pwr_vdd"
#define J6E_HWI_SDHI_PWR_IF                "pwr_if"
#define J6E_HWI_SDHI_PFC                   "sdio,pfc"
#define J6E_HWI_SDHI_PFC_REG               "pfc_offset"
#define J6E_HWI_SDHI_PFC_PMMR              "pfc_pmmr"
#define J6E_HWI_SDHI_PFC_MASK              "pfc_mask"
#define J6E_HWI_SDHI_PFC_SHIFT             "pfc_shift"

#define J6E_HWI_GPIO                   	  "gpio"
#define J6E_HWI_PINCTRL                    "pinctrl"

#define J6E_HWI_PCIE		                  "pcie"
#define J6E_HWI_CAN                        "can"

/*
 * =============================================================================
 *
 *                              D E V I C E S
 *
 * =============================================================================
*/
#define J6E_HWI_UART                       "scif"

#define J6E_HWI_ENET                       "enet"

#define J6E_HWI_RTC                        "j6e_rtc"

#define J6E_HWI_WDT                        "wdog"

#define J6E_HWI_APT                        "apbtimer"

#define J6E_HWI_THERMAL                    "thermal"

#define J6E_HWI_VIO_CTL                    "vio,ctl"
#define J6E_HWI_MIPI_HOST                  "j6e_mipi_host"
	#define MIPI_IPI_CLK_1ST_DIV_SEL      "mipi_ipi_clk_1st_div_sel"
	#define MIPI_IPI_CLK_2ND_DIV_SEL      "mipi_ipi_clk_2nd_div_sel"
#define J6E_HWI_MIPI_DEV                   "j6e_mipi_dev"
#define J6E_HWI_SIF                        "j6e_sif"
	#define J6E_HWI_SIF_RST                "sif,rst"
#define J6E_HWI_IPS                        "j6e_ips"
	#define J6E_HWI_IPS_RST                "ips,rst"
#define J6E_HWI_IPU                        "j6e_ipu"
#define J6E_HWI_ISP                        "j6e_isp"
#define J6E_HWI_IAR                        "j6e_iar"

#define J6E_HWI_BPU                        "bpu"
#define J6E_HWI_MIPIHOST                   "mipihost"
#define J6E_HWI_MIPIDEV                    "mipidev"
#define J6E_HWI_MIPIDPHY                   "mipidphy"
#define J6E_HWI_PYM                        "j6e_pym"
#define J6E_HWI_CIM                        "j6e_cim"
#define J6E_HWI_GDC                        "j6e_gdc"
#define J6E_HWI_CAMSYS                     "j6e_camsys"
#define J6E_HWI_ISP0                        "j6e_isp0"
#define J6E_HWI_STITCHING                  "stitching"
#define J6E_HWI_LKOF                       "j6e_lkof"

#define J6E_HWI_SYSDMAC                    "sysdmac"
#define J6E_HWI_PWM						  "j6e_pwm"
#define J6E_HWI_LPWM						  "j6e_lpwm"
#define J6E_HWI_SYSDMAC0                    "sysdmac0"

#define J6E_HWI_SYSDMAC1                   "sysdmac1"
#define J6E_HWI_LITEMMU_CIM                "j6e_litemmu_cim"
#define J6E_HWI_LITEMMU_PYRAMID2           "j6e_litemmu_pyramid2"
#define J6E_HWI_LITEMMU_GDC                "j6e_litemmu_gdc"
#define J6E_HWI_LITEMMU_STITCH             "j6e_litemmu_stitch"
#define J6E_HWI_LITEMMU_ISP0               "j6e_litemmu_isp0"
#define J6E_HWI_LITEMMU_ISP1               "j6e_litemmu_isp1"
#define J6E_HWI_LITEMMU_PYRAMID0           "j6e_litemmu_pyramid0"
#define J6E_HWI_LITEMMU_PYRAMID1           "j6e_litemmu_pyramid1"
#define J6E_HWI_LITEMMU_IDU0               "j6e_litemmu_idu0"
#define J6E_HWI_LITEMMU_IDU1               "j6e_litemmu_idu1"
#define J6E_HWI_LITEMMU_OPTICALFLOW        "j6e_litemmu_opticalflow"
#define J6E_HWI_LITEMMU_VPU                "j6e_litemmu_vpu"
#define J6E_HWI_LITEMMU_JPU                "j6e_litemmu_jpu"
#define J6E_HWI_LITEMMU_BPU0               "j6e_litemmu_bpu0"
#define J6E_HWI_LITEMMU_BPU1               "j6e_litemmu_bpu1"
#define J6E_HWI_LITEMMU_SPACC              "j6e_litemmu_spacc"
#define J6E_HWI_HWSPINLOCK                  "hwspinlock"
#define J6E_HWI_REMOTEPROC0                 "remoteproc0"
#define J6E_HWI_REMOTEPROC1                 "remoteproc1"
#define J6E_HWI_REMOTEPROC2                 "remoteproc2"
#endif //__HWINFO_J6E_H_INCLUDED

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
