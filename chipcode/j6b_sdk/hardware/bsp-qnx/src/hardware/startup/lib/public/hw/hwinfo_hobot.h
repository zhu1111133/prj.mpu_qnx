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

#ifndef __HWINFO_HB_H_INCLUDED
#define __HWINFO_HB_H_INCLUDED

#include <hw/sysinfo.h>

/*
 * =============================================================================
 *
 *                                B U S E S
 *
 * =============================================================================
*/
#define HB_HWI_I2C                        HWI_ITEM_BUS_I2C
#define HB_HWI_IIC                        "iic"

#define HB_HWI_SPI                        HWI_ITEM_BUS_SPI
#define HB_HWI_RPC_WBUF                   "wbuf"
#define HB_HWI_RPC_WBUF_SIZE              "wbuf_size"

#define HB_HWI_SDHI                       HWI_ITEM_BUS_SDIO
#define HB_HWI_SDHI_PWR                   "sdio,pwr"
#define HB_HWI_SDHI_PWR_REG               "pwr_offset"
#define HB_HWI_SDHI_PWR_VDD               "pwr_vdd"
#define HB_HWI_SDHI_PWR_IF                "pwr_if"
#define HB_HWI_SDHI_PFC                   "sdio,pfc"
#define HB_HWI_SDHI_PFC_REG               "pfc_offset"
#define HB_HWI_SDHI_PFC_PMMR              "pfc_pmmr"
#define HB_HWI_SDHI_PFC_MASK              "pfc_mask"
#define HB_HWI_SDHI_PFC_SHIFT             "pfc_shift"

#define HB_HWI_GPIO                   	  "gpio"
#define HB_HWI_PINCTRL                    "pinctrl"

#define HB_HWI_PCIE		                  "pcie"
#define HB_HWI_CAN                        "can"

/*
 * =============================================================================
 *
 *                              D E V I C E S
 *
 * =============================================================================
*/
#define HB_HWI_UART                       "scif"

#define HB_HWI_ENET                       "enet"

#define HB_HWI_RTC                        "hb_rtc"

#define HB_HWI_WDT                        "wdog"

#define HB_HWI_APT                        "apbtimer"

#define HB_HWI_THERMAL                    "thermal"

#define HB_HWI_VIO_CTL                    "vio,ctl"
#define HB_HWI_MIPI_HOST                  "hb_mipi_host"
	#define MIPI_IPI_CLK_1ST_DIV_SEL      "mipi_ipi_clk_1st_div_sel"
	#define MIPI_IPI_CLK_2ND_DIV_SEL      "mipi_ipi_clk_2nd_div_sel"
#define HB_HWI_MIPI_DEV                   "hb_mipi_dev"
#define HB_HWI_SIF                        "hb_sif"
	#define HB_HWI_SIF_RST                "sif,rst"
#define HB_HWI_IPS                        "hb_ips"
	#define HB_HWI_IPS_RST                "ips,rst"
#define HB_HWI_IPU                        "hb_ipu"
#define HB_HWI_ISP                        "hb_isp"
#define HB_HWI_IAR                        "hb_iar"

#define HB_HWI_BPU                        "bpu"
#define HB_HWI_MIPIHOST                   "mipihost"
#define HB_HWI_MIPIDEV                    "mipidev"
#define HB_HWI_MIPIDPHY                   "mipidphy"
#define HB_HWI_PYM                        "hb_pym"
#define HB_HWI_CIM                        "hb_cim"
#define HB_HWI_GDC                        "hb_gdc"
#define HB_HWI_CAMSYS                     "hb_camsys"
#define HB_HWI_ISP0                        "hb_isp0"
#define HB_HWI_STITCHING                  "stitching"
#define HB_HWI_LKOF                       "hb_lkof"

#define HB_HWI_SYSDMAC                    "sysdmac"
#define HB_HWI_PWM						  "hb_pwm"
#define HB_HWI_LPWM						  "hb_lpwm"
#define HB_HWI_SYSDMAC0                    "sysdmac0"

#define HB_HWI_SYSDMAC1                   "sysdmac1"
#define HB_HWI_LITEMMU_CIM                "hb_litemmu_cim"
#define HB_HWI_LITEMMU_PYRAMID2           "hb_litemmu_pyramid2"
#define HB_HWI_LITEMMU_GDC                "hb_litemmu_gdc"
#define HB_HWI_LITEMMU_STITCH             "hb_litemmu_stitch"
#define HB_HWI_LITEMMU_ISP0               "hb_litemmu_isp0"
#define HB_HWI_LITEMMU_ISP1               "hb_litemmu_isp1"
#define HB_HWI_LITEMMU_PYRAMID0           "hb_litemmu_pyramid0"
#define HB_HWI_LITEMMU_PYRAMID1           "hb_litemmu_pyramid1"
#define HB_HWI_LITEMMU_IDU0               "hb_litemmu_idu0"
#define HB_HWI_LITEMMU_IDU1               "hb_litemmu_idu1"
#define HB_HWI_LITEMMU_OPTICALFLOW        "hb_litemmu_opticalflow"
#define HB_HWI_LITEMMU_VPU                "hb_litemmu_vpu"
#define HB_HWI_LITEMMU_JPU                "hb_litemmu_jpu"
#define HB_HWI_LITEMMU_BPU0               "hb_litemmu_bpu0"
#define HB_HWI_LITEMMU_BPU1               "hb_litemmu_bpu1"
#define HB_HWI_LITEMMU_SPACC              "hb_litemmu_spacc"
#define HB_HWI_HWSPINLOCK                  "hwspinlock"
#define HB_HWI_REMOTEPROC0                 "remoteproc0"
#define HB_HWI_REMOTEPROC1                 "remoteproc1"
#define HB_HWI_REMOTEPROC2                 "remoteproc2"
#endif //__HWINFO_HB_H_INCLUDED

#if defined(__QNXNTO__) && defined(__USESRCVERSION)
#include <sys/srcversion.h>
__SRCVERSION("$URL$ $Rev$")
#endif
