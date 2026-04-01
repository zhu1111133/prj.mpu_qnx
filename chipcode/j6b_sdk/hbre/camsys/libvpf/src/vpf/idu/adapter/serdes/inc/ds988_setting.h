//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __DS988_SETTING_H__
#define __DS988_SETTING_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "adapter_base.h"

/********reg addr********/
/*Main Page*/
#define DS988_IND_ACC_CTL		(0x40U)
#define DS988_IND_ACC_ADDR		(0x41U)
#define DS988_IND_ACC_DATA		(0x42U)
#define FPD4_DISP_MAP0_MAP1		(0xd6U)
/*Page11*/
#define OLDI_PORT(x)			(0x00U + (x))
#define OLDI_GLOBAL				(0x02U)
#define OLDI_PLL_ANA(x)			(0x20U + 2U * (x))
/********reg val********/
#define DS988_PAGE_11			(11U << 2U)
#define OLDI_CFG(x)				(BIT(4U) | ((x) & 0x1U)) //Enable single OLDI x
#define PX_TX_EN				BIT(7U)
#define PX_TX_DISEN				(0x0U)
#define FPD4_TO_DISPLAY_MAP(x)	(((x) & 0x7U) << 3U | ((x) & 0x7U))
#define BPC0_MSK				(BIT(3U) | BIT(4U))
#define BPC0(x)					(((x) << 3U) & BPC0_MSK)

static uint32_t ds988_tx0_init_setting[] =
{
	/* HBP, HTtotal, HSW must all be divisible by 4. HSW must be >=12 pixels for FPD IV mode
	 * Total Horizontal Pixels = 2020
	 * Total Vertical Lines = 1150
	 * Active Horizontal Pixels = 1920
	 * Active Vertical Lines = 1080
	 * Horizontal Back Porch = 48
	 * Vertical Back Porch = 40
	 * Horizontal Sync = 12
	 * Vertical Sync = 10
	 * Horizontal Front Porch = 40
	 * Vertical Front Porch = 20
	 * Horizontal Sync Polarity = Positive
	 * Vertical Sync Polarity = Positive
	 * Bits per pixel = 24
	 * Pixel Clock = 139.38MHz*/

	//0x01U, 0x01U,  //Soft reset
	//0xffffU, 0x28U,//Sleep 40ms

	0x40U, 0x50U,  //Select DisplayTiming and Patgen Page 20
	0x41U, 0x32U,
	0x42U, 0x06U,  //Hold Port 0 DTG in reset
	0x41U, 0x62U,
	0x42U, 0x06U,  //Hold Port 1 DTG in reset
	0x0eU, 0x03U,  //Select both Output Ports,  WRITE_PORT_0 & 1
	0xd0U, 0x00U,  //Disable FPD4 video forward to Output Port
	0xd7U, 0x00U,  //Disable FPD3 video forward to Output Port
	0x40U, 0x50U,  //Select DTG Page
	0x41U, 0x20U,
	0x42U, 0x13U,  //Set up DTG BPP,  Sync Polarities,  and Measurement Type
	0x41U, 0x29U,  //Set Hstart = (hsw + hbp, /clock?
	0x42U, 0x80U,  //Hstart upper byte, bit[7] override enable for hstart
	0x41U, 0x2aU,
	0x42U, 0x3cU,  //Hstart lower byte = hsw + hbp = 60
	0x41U, 0x2fU,  //Set HSW
	0x42U, 0x40U,  //HSW upper byte, bit[6] override enable for hswidth
	0x41U, 0x30U,
	0x42U, 0x0cU,  //HSW lower byte, hsw = 12
	0x0eU, 0x03U,  //Select both Output Ports
	0xd0U, 0x0cU,  //Enable FPD_RX video forward to Output Port
	0xd1U, 0x0fU,  //Every stream forwarded on DC
	0xd6U, 0x00U,  //Send Stream 0 to Output Port 0 & 1
	0xd7U, 0x00U,  //FPD3 mapping disabled
	0x0eU, 0x01U,  //Select Port 0
	0x40U, 0x2cU,  //Configure OLDI/RGB Port Settings(Page11)
	0x41U, 0x00U,
	0x42U, 0x2bU,  //Enable oLDI Port0,  24bpp,  Normal data output
	0x41U, 0x01U,
	0x42U, 0x08U,  //Disable oLDI Port1

	0x40U, 0x2eU,  //Configure OLDI/RGB PLL,  Page11,  auto inc
	0x41U, 0x08U,
	0x42U, 0x22U,  //PLL_NUM23_16, Numerator=2, 274, 202
	0x42U, 0xb3U,  //PLL_NUM15_8
	0x42U, 0x9aU,  //PLL_NUM7_0
	0x42U, 0xffU,  //PLL_DEN23_16, Denominator=16, 776, 900
	0x42U, 0xfeU,  //PLL_DEN15_8
	0x42U, 0xc4U,  //PLL_DEN7_0
	0x41U, 0x18U,
	0x42U, 0x24U,  //PLL_NDIV
	0x41U, 0x2dU,
	0x42U, 0x10U,  //TX_SEL_CLKDIV,  Post Divider 1
	0x40U, 0x50U,  //Select DTG Page
	0x41U, 0x32U,
	0x42U, 0x04U,  //Release Port 0 DTG
	0x41U, 0x62U,
	0x42U, 0x04U,  //Release Port 1 DTG
	0x01U, 0x40U,  //OLDI Reset,  DPTX PLL reset
//	0x40U, 0x2cU,  //Enable OLDI/RGB
//	0x41U, 0x02U,
//	0x42U, 0x11U,  //Enable OLDI interface,  single OLDI output mode
//	0x41U, 0x22U,  //P1 TX_EN
//	0x42U, 0x80U,  //Enable OLDI Port 1 transmitter
};

static uint32_t ds988_tx1_init_setting[] =
{
	/* HBP, HTtotal, HSW must all be divisible by 4. HSW must be >=12 pixels for FPD IV mode
	 * Total Horizontal Pixels = 2020
	 * Total Vertical Lines = 1150
	 * Active Horizontal Pixels = 1920
	 * Active Vertical Lines = 1080
	 * Horizontal Back Porch = 48
	 * Vertical Back Porch = 40
	 * Horizontal Sync = 12
	 * Vertical Sync = 10
	 * Horizontal Front Porch = 40
	 * Vertical Front Porch = 20
	 * Horizontal Sync Polarity = Positive
	 * Vertical Sync Polarity = Positive
	 * Bits per pixel = 24
	 * Pixel Clock = 139.38MHz*/

	//0x01U, 0x01U,  //Soft reset
	//0xffff, 0x28U,//Sleep 40ms

	0x40U, 0x50U,  //Select DisplayTiming and Patgen Page 20
	0x41U, 0x32U,
	0x42U, 0x06U,  //Hold Port 0 DTG in reset
	0x41U, 0x62U,
	0x42U, 0x06U,  //Hold Port 1 DTG in reset
	0x0eU, 0x03U,  //Select both Output Ports,  WRITE_PORT_0 & 1
	0xd0U, 0x00U,  //Disable FPD4 video forward to Output Port
	0xd7U, 0x00U,  //Disable FPD3 video forward to Output Port
	0x40U, 0x50U,  //Select DTG Page
	0x41U, 0x20U,
	0x42U, 0x13U,  //Set up DTG BPP,  Sync Polarities,  and Measurement Type
	0x41U, 0x29U,  //Set Hstart = (hsw + hbp, /clock?
	0x42U, 0x80U,  //Hstart upper byte, bit[7] override enable for hstart
	0x41U, 0x2aU,
	0x42U, 0x3cU,  //Hstart lower byte = hsw + hbp = 60
	0x41U, 0x2fU,  //Set HSW
	0x42U, 0x40U,  //HSW upper byte, bit[6] override enable for hswidth
	0x41U, 0x30U,
	0x42U, 0x0cU,  //HSW lower byte, hsw = 12
	0x0eU, 0x03U,  //Select both Output Ports
	0xd0U, 0x0cU,  //Enable FPD_RX video forward to Output Port
	0xd1U, 0x0fU,  //Every stream forwarded on DC
	0xd6U, 0x00U,  //Send Stream 0 to Output Port 0 & 1
	0xd7U, 0x00U,  //FPD3 mapping disabled
	0x0eU, 0x01U,  //Select Port 0
	0x40U, 0x2cU,  //Configure OLDI/RGB Port Settings(Page11)
	0x41U, 0x00U,
	0x42U, 0x08U,  //Disable oLDI Port0
	0x41U, 0x01U,
	0x42U, 0x2bU,  //Enable oLDI Port1,  24bpp,  Normal data output
	0x40U, 0x2eU,  //Configure OLDI/RGB PLL,  Page11,  auto inc
	0x41U, 0x08U,
	0x42U, 0x22U,  //PLL_NUM23_16, Numerator=2, 274, 202
	0x42U, 0xb3U,  //PLL_NUM15_8
	0x42U, 0x9aU,  //PLL_NUM7_0
	0x42U, 0xffU,  //PLL_DEN23_16, Denominator=16, 776, 900
	0x42U, 0xfeU,  //PLL_DEN15_8
	0x42U, 0xc4U,  //PLL_DEN7_0
	0x41U, 0x18U,
	0x42U, 0x24U,  //PLL_NDIV
	0x41U, 0x2dU,
	0x42U, 0x10U,  //TX_SEL_CLKDIV,  Post Divider 1
	0x40U, 0x50U,  //Select DTG Page
	0x41U, 0x32U,
	0x42U, 0x04U,  //Release Port 0 DTG
	0x41U, 0x62U,
	0x42U, 0x04U,  //Release Port 1 DTG
	0x01U, 0x40U,  //OLDI Reset,  DPTX PLL reset
//	0x40U, 0x2cU,  //Enable OLDI/RGB
//	0x41U, 0x02U,
//	0x42U, 0x10U,  //Enable OLDI interface,  single OLDI output mode
//	0x41U, 0x20U,  //P0 TX_EN
//	0x42U, 0x80U,  //Enable OLDI Port 0 transmitter
};

#ifdef __cplusplus
}
#endif
#endif
