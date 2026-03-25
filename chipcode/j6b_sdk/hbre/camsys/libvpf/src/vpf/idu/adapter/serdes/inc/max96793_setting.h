//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __MAX96793_SETTING_H__
#define __MAX96793_SETTING_H__

#include "adapter_base.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DES_REG_MIPI_TX52	0x0474U
#define DES_REG_BACKTOP12	0x0313U

#define DES_TUNCONFIG	0x9U
#define DES_CSI_OUT_EN	0x2U


#define SER_REG_REG2	0x0002U
#define SER_VID_TX_EN_Z	0x43U

static uint32_t max96793_yuv422_init_setting[] = {
	0x04,0x50,0x03,0x13,0x00, //  (CSI_OUT_EN): CSI output disabled
	// Link Initialization for Deserializer
	0x04,0x50,0x00,0x10,0x01, //  (AUTO_LINK): Disabled | (Default)  (LINK_CFG): 0x1
	// Link Initialization for Deserializer
	0x04,0x50,0x00,0x01,0x02, // (Default)  (GMSL Link A I2C Port 0): Enabled
	0x04,0x50,0x00,0x03,0x57, //  (GMSL Link B I2C Port 0): Disabled
	0x00,0x01, // Warning: The actual recommended delay is 5 usec.
	// Video Transmit Configuration for Serializer(s)
	0x04,0x80,0x00,0x02,0x03, // DEV : REG2 | VID_TX_EN_Z (VID_TX_EN_Z): Disabled
	//
	// INSTRUCTIONS FOR GMSL-A SERIALIZER MAX96793
	//
	// MIPI DPHY Configuration
	0x04,0x80,0x03,0x30,0x00, // MIPI_RX : MIPI_RX0 | (Default) RSVD (Port Configuration): 1x4
	0x04,0x80,0x03,0x83,0x80, // MIPI_RX_EXT : EXT11 | (Default) Tun_Mode (Tunnel Mode): Enabled
	0x04,0x80,0x03,0x31,0x30, // MIPI_RX : MIPI_RX1 | (Default) ctrl1_num_lanes (Port B - Lane Count): 4
	0x04,0x80,0x03,0x32,0xE0, // MIPI_RX : MIPI_RX2 | (Default) phy1_lane_map (Lane Map - PHY1 D0): Lane 2 | (Default) phy1_lane_map (Lane Map - PHY1 D1): Lane 3
	0x04,0x80,0x03,0x33,0x04, // MIPI_RX : MIPI_RX3 | (Default) phy2_lane_map (Lane Map - PHY2 D0): Lane 0 | (Default) phy2_lane_map (Lane Map - PHY2 D1): Lane 1
	0x04,0x80,0x03,0x34,0x00, // MIPI_RX : MIPI_RX4 | (Default) phy1_pol_map (Polarity - PHY1 Lane 0): Normal | (Default) phy1_pol_map (Polarity - PHY1 Lane 1): Normal
	0x04,0x80,0x03,0x35,0x00, // MIPI_RX : MIPI_RX5 | (Default) phy2_pol_map (Polarity - PHY2 Lane 0): Normal | (Default) phy2_pol_map (Polarity - PHY2 Lane 1): Normal | (Default) phy2_pol_map (Polarity - PHY2 Clock Lane): Normal
	// Controller to Pipe Mapping Configuration
	0x04,0x80,0x03,0x08,0x64, // FRONTTOP : FRONTTOP_0 | (Default) RSVD (CLK_SELZ): Port B | (Default) START_PORTB (START_PORTB): Enabled
	0x04,0x80,0x03,0x11,0x40, // FRONTTOP : FRONTTOP_9 | (Default) START_PORTBZ (START_PORTBZ): Start Video
	// Pipe Configuration
	0x04,0x80,0x00,0x5B,0x00, // CFGV__VIDEO_Z : TX3 | TX_STR_SEL (TX_STR_SEL Pipe Z): 0x0
	//
	// INSTRUCTIONS FOR DESERIALIZER MAX96792A
	//
	// Video Pipes And Routing Configuration
	0x04,0x50,0x01,0x61,0x30, //  (STR_SELY): Link A Stream Id 0
	// Double Mode Configuration
	// MIPI DPHY Configuration
	0x04,0x50,0x03,0x30,0x04, // (Default)  (Port Configuration): 2 (1x4)
	0x04,0x50,0x04,0x8A,0xD0, // (Default)  (Port B - Lane Count): 4
	0x04,0x50,0x03,0x34,0xE4, // (Default)  (Lane Map - PHY2 D0): Lane 0 | (Default)  (Lane Map - PHY2 D1): Lane 1 | (Default)  (Lane Map - PHY3 D0): Lane 2 | (Default)  (Lane Map - PHY3 D1): Lane 3
	0x04,0x50,0x03,0x36,0x00, // (Default)  (Polarity - PHY2 Lane 0): Normal | (Default)  (Polarity - PHY2 Lane 1): Normal | (Default)  (Polarity - PHY3 Lane 0): Normal | (Default)  (Polarity - PHY3 Lane 1): Normal | (Default)  (Polarity - PHY2 Clock Lane): Normal
	0x04,0x50,0x1E,0x00,0xF4, //  (config_soft_rst_n - PHY2): 0x0
	// This is to set predefined (coarse) CSI output frequency
	// CSI Phy 2 is 1500 Mbps/lane.
	0x04,0x50,0x1E,0x00,0xF4, // (Default)
	0x04,0x50,0x03,0x23,0x26, // (Default)
	0x04,0x50,0x1E,0x00,0xF5, //  | (Default)  (config_soft_rst_n - PHY2): 0x1
	0x04,0x50,0x03,0x32,0x34, //  (phy_Stdby_0): Put PHY0 in standby mode |  (phy_Stdby_1): Put PHY1 in standby mode
	// Tunnel Mode Configuration
	0x04,0x50,0x04,0x74,0x09, // (Default)  (Tunneling Destination Pipe Y): 0x2 |  (Pipe Y Tunnel Mode): Enabled
};


static uint32_t max96793_rgb888_init_setting[] = {
	0x04U,0x50U,0x03U,0x13U,0x00U, // BACKTOP : BACKTOP12 | CSI_OUT_EN (CSI_OUT_EN): CSI output disabled
	// Link Initialization for Deserializer
	0x04U,0x50U,0x00U,0x10U,0x01U, // TCTRL : CTRL0 | AUTO_LINK (AUTO_LINK): Disabled
	0x05U,0x50U,0x00U,0x01U,0x03U,0x03U, // DEV : REG1 | RX_RATE (RX_RATE_PHYA): 12
	0x05U,0x50U,0x00U,0x04U,0x40U,0x40U, // DEV : REG4 | GMSL3_A (GMSL3_A): Enabled
	0x05U,0x50U,0x00U,0x06U,0x10U,0x10U, // DEV : REG6 | I2CSEL (I2CSEL): I2C
	0x04U,0x50U,0x0FU,0x00U,0x01U, // GMSL1_COMMON : GMSL1_EN | (Default) LINK_EN_A (LINK_EN_A): Enabled | LINK_EN_B (LINK_EN_B): Disabled
	0x04U,0x50U,0x00U,0x10U,0x21U, // TCTRL : CTRL0 | (Default) LINK_CFG (LINK_CFG): 0x1 | RESET_ONESHOT (RESET_ONESHOT LINK A): Activated
	0x00U,0x96U, // 120 msec delay
	// Link Initialization for Deserializer
	0x04U,0x50U,0x00U,0x01U,0x02U, // DEV : REG1 | (Default) DIS_REM_CC (GMSL Link A I2C Port 0): Enabled
	0x04U,0x50U,0x00U,0x03U,0x57U, // DEV : REG3 | DIS_REM_CC_B (GMSL Link B I2C Port 0): Disabled
	0x00U,0x01U, // Warning: The actual recommended delay is 5 usec.
	// Video Transmit Configuration for Serializer(s)
	0x04U,0x80U,0x00U,0x02U,0x03U, // DEV : REG2 | VID_TX_EN_Z (VID_TX_EN_Z): Disabled
	0x04U,0x80U,0x00U,0x02U,0x03U, // DEV : REG2 | (Default) VID_TX_EN_Z (VID_TX_EN_Z): Disabled
	//
	// INSTRUCTIONS FOR GMSL-A SERIALIZER MAX96793
	//
	// MIPI D-PHY Configuration
	0x04U,0x80U,0x03U,0x30U,0x00U, // MIPI_RX : MIPI_RX0 | (Default) RSVD (Port Configuration): 1x4
	0x04U,0x80U,0x03U,0x83U,0x80U, // MIPI_RX_EXT : EXT11 | (Default) Tun_Mode (Tunnel Mode): Enabled
	0x04U,0x80U,0x03U,0x31U,0x30U, // MIPI_RX : MIPI_RX1 | (Default) ctrl1_num_lanes (Port B - Lane Count): 4
	0x04U,0x80U,0x03U,0x32U,0xE0U, // MIPI_RX : MIPI_RX2 | (Default) phy1_lane_map (Lane Map - PHY1 D0): Lane 2 | (Default) phy1_lane_map (Lane Map - PHY1 D1): Lane 3
	0x04U,0x80U,0x03U,0x33U,0x04U, // MIPI_RX : MIPI_RX3 | (Default) phy2_lane_map (Lane Map - PHY2 D0): Lane 0 | (Default) phy2_lane_map (Lane Map - PHY2 D1): Lane 1
	0x04U,0x80U,0x03U,0x34U,0x00U, // MIPI_RX : MIPI_RX4 | (Default) phy1_pol_map (Polarity - PHY1 Lane 0): Normal | (Default) phy1_pol_map (Polarity - PHY1 Lane 1): Normal
	0x04U,0x80U,0x03U,0x35U,0x00U, // MIPI_RX : MIPI_RX5 | (Default) phy2_pol_map (Polarity - PHY2 Lane 0): Normal | (Default) phy2_pol_map (Polarity - PHY2 Lane 1): Normal | (Default) phy2_pol_map (Polarity - PHY2 Clock Lane): Normal
	// Controller to Pipe Mapping Configuration
	0x04U,0x80U,0x03U,0x08U,0x64U, // FRONTTOP : FRONTTOP_0 | (Default) RSVD (CLK_SELZ): Port B | (Default) START_PORTB (START_PORTB): Enabled
	0x04U,0x80U,0x03U,0x11U,0x40U, // FRONTTOP : FRONTTOP_9 | (Default) START_PORTBZ (START_PORTBZ): Start Video
	// Pipe Configuration
	0x04U,0x80U,0x00U,0x5BU,0x00U, // CFGV__VIDEO_Z : TX3 | TX_STR_SEL (TX_STR_SEL Pipe Z): 0x0
	//
	// INSTRUCTIONS FOR DESERIALIZER MAX96792A
	//
	// Video Pipes And Routing Configuration
	0x04U,0x50U,0x01U,0x61U,0x30U, // VIDEO_PIPE_SEL : VIDEO_PIPE_SEL | VIDEO_PIPE_SEL_Y (STR_SELY): Link A Stream Id 0
	// Double Mode Configuration
	// MIPI D-PHY Configuration
	0x04U,0x50U,0x03U,0x30U,0x04U, // MIPI_PHY : MIPI_PHY0 | (Default) phy_4x2 (Port Configuration): 2 (1x4)
	0x04U,0x50U,0x04U,0x4AU,0xD0U, // MIPI_TX__1 : MIPI_TX10 | (Default) CSI2_LANE_CNT (Port A - Lane Count): 4
	0x04U,0x50U,0x03U,0x33U,0x4EU, // MIPI_PHY : MIPI_PHY3 | (Default) phy0_lane_map (Lane Map - PHY0 D0): Lane 2 | (Default) phy0_lane_map (Lane Map - PHY0 D1): Lane 3 | (Default) phy1_lane_map (Lane Map - PHY1 D0): Lane 0 | (Default) phy1_lane_map (Lane Map - PHY1 D1): Lane 1
	0x04U,0x50U,0x03U,0x35U,0x00U, // MIPI_PHY : MIPI_PHY5 | (Default) phy0_pol_map (Polarity - PHY0 Lane 0): Normal | (Default) phy0_pol_map (Polarity - PHY0 Lane 1): Normal | (Default) phy1_pol_map (Polarity - PHY1 Lane 0): Normal | (Default) phy1_pol_map (Polarity - PHY1 Lane 1): Normal | (Default) phy1_pol_map (Polarity - PHY1 Clock Lane): Normal
	0x04U,0x50U,0x1DU,0x00U,0xF4U, // DPLL__CSI2 : DPLL_0 | config_soft_rst_n (config_soft_rst_n - PHY1): 0x0
	// This is to set predefined (coarse) CSI output frequency
	// CSI Phy 1 is 1500 Mbps/lane.
	0x04U,0x50U,0x1DU,0x00U,0xF4U, // DPLL__CSI2 : DPLL_0 | (Default)
	0x04U,0x50U,0x03U,0x20U,0x2FU, // (Default)
	0x04U,0x50U,0x1DU,0x00U,0xF5U, // DPLL__CSI2 : DPLL_0 |  | (Default) config_soft_rst_n (config_soft_rst_n - PHY1): 0x1
	0x04U,0x50U,0x03U,0x32U,0x34U, // MIPI_PHY : MIPI_PHY2 | phy_Stdby_n (phy_Stdby_2): Put PHY2 in standby mode | phy_Stdby_n (phy_Stdby_3): Put PHY3 in standby mode
	// Tunnel Mode Configuration
	0x04U,0x50U,0x04U,0x74U,0x09U, // MIPI_TX__1 : MIPI_TX52 | (Default) TUN_DEST (Tunneling Destination Pipe Y): 1 | TUN_EN (Pipe Y Tunnel Mode): Enabled
	// 0x04U,0x50U,0x03U,0x13U,0x02U, // BACKTOP : BACKTOP12 | CSI_OUT_EN (CSI_OUT_EN): CSI output enabled
	// // Video Transmit Configuration for Serializer(s)
	// 0x04,0x80,0x00,0x02,0x43, // DEV : REG2 | VID_TX_EN_Z (VID_TX_EN_Z): Enabled
	// 0x04,0x80,0x00,0x02,0x43, // DEV : REG2 | (Default) VID_TX_EN_Z (VID_TX_EN_Z): Enabled
};



enum max96793_mode_t {
	SINGLE_1080_60_YUV422_8,
	SINGLE_1080_60_RGB888,
	MAX96793_WORK_MODE_MAX,
};

#ifdef __cplusplus
}
#endif
#endif