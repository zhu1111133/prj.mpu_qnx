//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __DS981_SETTING_H__
#define __DS981_SETTING_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "adapter_base.h"
#include "ide_utility.h"

#define DS981_TX_MAX_PORT			(2U)
#define BIT(i)						(1U << (i))													\

//#define ENABLE_PATGEN

/********reg addr********/
/*Main Page*/
#define DS981_IND_ACC_CTL			(0x40U)
#define DS981_IND_ACC_ADDR			(0x41U)
#define DS981_IND_ACC_DATA			(0x42U)
#define SLAVE_ID_X(id)				(0x70U + (id))
#define SLAVE_ALIAS_X(id)			(0x78U + (id))
#define SLAVE_DEST_X(id)			(0x88U + (id))
#define RESET_CTL					(0x01U)
#define GENERAL_CFG2				(0x02U)
#define PORT_SEL					(0x2dU)
#define BRIDGE_CTL					(0x4FU)
#define VP_DPHY_SEL0				(0xBDU)
#define VP_DPHY_SEL1				(0xBEU)
/*Page 4*/
#define DPHY_SKIP_TIMING			(0x05U)
#define INTR_CTL_DPHY				(0x0DU)
#define INTR_STS_DPHY				(0x0EU)
#define DPHY_DLANEX_ERR(x)			(0x10U + (x))
#define DPHY_ERR_CLK_LANE			(0x14U)
#define DPHY_SYNC_STS				(0x15U)
#define DPHY_FIFO_ERR				(0x16U)
#define DPHY_DSI_CONFIG_0			(0x20U) /*[4:4] DSI_SYNC_PULSE_MODE*/
#define DPHY_DSI_CONFIG_1			(0x21U) /*[0:0] DSI_NO_EOTPKT*/
#define INTR_STS_DSI_ERR			(0x23U)
#define INTR_STS_DPHY_ERR_FIFO_OVR	(0x24U)
#define INTR_CTL_DSI_ERR			(0x25U)
#define INTR_CTL_DPHY_ERR_FIFO_OVR	(0x26U)
#define CFG_DSI_ERR_EN				(0x27U)
#define CFG_DPHY_ERR_FIFO_OVR_EN	(0x28U)
#define BRIDGE_CFG					(0x55U) /*For IVI mode FPD LINK3*/
#define CSI_CFG0_VC(x)				(0x80U + (x) * 8U)
/*Page 11*/
#define LINK_LAYER_CTRL				(0x00U)
#define VP_WIDTH0					(0x20U)
#define ABUFF0_CTL0					(0x80U)
/********reg val********/
#define DS981_PAGE_4				(4U << 2U)
#define DS981_PAGE_11				(11U << 2U)
#define ADDR_AUTO_INC				BIT(1U)
#define INC_ACC_READ				BIT(0U)
#define DIG_RESET_NOREG				(0x01U)

#define SLAVE_ADDR(x)				(((x) & 0x7FU) << 1U)
#define SLAVE_ALIAS(x, y)				((((x) & 0x7FU) << 1U) + (y))
#define SLAVE_DEST_VAL				(0x00)
#define DISABLE_DSI					BIT(3U)
#define ENABLE_DSI					(~BIT(3U))
#define CRC_ERR_RESET				BIT(5U)
#define CRC_ERR_RESET_CLEAR			(~BIT(5U))
#define TX_WRITE_PORT(x)			(BIT(x) & 0x3U)

#define FORCE_SINGLE_PORT0			(0xBU << 2U)
#define FORCE_SINGLE_PORT1			(0xEU << 2U)

#define DEFAULT_DS981_ADDR			(0x58U)
#define DEFAULT_DS981_ADDR_ALIAS	(0x58U)

#define BRIDGE_CTL_MSK				(0x73U)
#define BRIDGE_CTL_VAL(c, l)		((c) << 7U | (((l) - 1U) & 0x3U) << 2U)
#define DSI_ENABLE(x)				((x) & 0xf7U)
#define GENERAL_CFG2_DEFAULT		(0xd0)
#define GENERAL_CFG_DEFAULT			(0x82U)
#define VP_DPHY_SEL(x)				(((x) & 0x3U) << 3U | ((x) & 0x3U))
#define DSI_BYTES_PER_PIXEL(x)		(((x) == 24)? 0 : (((x) == 18)? 1 : ((x) == 16 ? 2 : 3)))
#define NOK_DSI_BPP_FPDLINK3		(30U)
#define BRIDGE_CFG_VAL(x)			((x) << 3U)
#define TSKIP_CNT(x)				(((x) & 0x3FU) << 1U)
#define VPX_WIDTH(x)				((x) == 16U? 0U : ((((x) - 18U) / 6U) & 0x3U)) /*set to 18-bit for RGB565*/
#define VPX_WIDTH_VAL(x)			((x) << 6U | (x) << 4U | (x) << 2U | (x))
#define LINK_LAYER_EN(x)			(BIT((x) * 2U + 1U) | BIT((x) * 2U))
#define DSI_SYNC_PULSE_MODE			(0x5FU)
#define DSI_NO_EOTPKT				(0x1U)

#define ABUFF_TO_PORT_SET(x)		((((x) - (uint8_t)DSI2CSI_SINGLE_PORT0) << 1U) | 0x1U)
#define SRC_TO_ABUFF_SEL(x)			(((x) & 0x3U) + 0x14U)
#define SDP_TYPE_IN					(0x7U) /*ABBUFF0_CTL1: Set Pass-Through Mode*/
#define DSI_IFMT(x)					(((x) == (uint8_t)COLOR_CODE_16BIT_YCC422) ? 0x1U : 0x0U) /*0x0:RGB444/RGB888,0x1:YCbCr16*/
#define CSI_OFMT(x)					(((x) & 0xfU) << 2U)
#define CSI_LINE_LENGTH_MSB(x)		(((x) >> 8U) & 0xffU)
#define CSI_LINE_LENGTH_LSB(x)		((x) & 0xffU)

#define IS_DPHY_LANE_SYNC_ERROR		BIT(1U)
#define IS_DPHY_LANE_ERROR			BIT(0U)
#define DLANEX_SYNC_ERR(x)			BIT(x)
#define EOT_SYNC_ERROR				BIT(4U)
#define SOT_ERROR					BIT(3U)
#define SOT_SYNC_ERROR				BIT(2U)
#define CNTRL_ERR_HSRQST			BIT(1U)
#define HS_RX_TO_ERROR				BIT(0U)

#define CNTRL_ERR_HSRQST_CLK		BIT(2U)
#define HS_RX_TO_ERROR_CLK			BIT(0U)

#define DLANEX_FIFO_OVERFLOW(x)		BIT(x)

#define IS_INV_TYPE_GLW_ERR			BIT(7U)
#define IS_INV_WC_GLW_ERR			BIT(6U)
#define IS_INV_LEN_ERR				BIT(5U)
#define IS_INV_VC_ERR				BIT(4U)
#define IS_INV_DT_ERR				BIT(3U)
#define IS_CHECKSUM_ERR				BIT(2U)
#define IS_ECC_MULTI_ERR			BIT(1U)
#define IS_ECC_SINGLE_ERR			BIT(0U)

#define IS_DATA_TYPE_OVR			BIT(7U)
#define IS_I2C_WR_OVR				BIT(6U)
#define IS_SDP_WR_OVR				BIT(5U)
#define IS_DPHY_FIFO_OVR			BIT(4U)
#define IS_EOT_WITHOUT_EOTP			BIT(3U)
#define IS_EOT_SYNC_ERR				BIT(2U)
#define IS_SOT_SYNC_ERR				BIT(1U)
#define IS_SOT_ERR					BIT(0U)

#define INTR_DPHY_MSK				(0x03U)
#define INTR_DSI_ERR_MSK			(0xffU)
#define INTR_DPHY_ERR_FIFO_OVR_MSK	(0xffU)
#define DSI_ERR_EN_MSK				(0xffU)
#define DPHY_ERR_FIFO_OVR_EN_MSK	(0xffU)

/* For single 1920x1080@60fps oLDI display
 * hsa = 12, hbp = 48, hactive = 1920, hfp = 40, hline = 2020
 * vsa = 10, vbp = 40, vactive = 1080, vfp = 20, vtotal = 1150*/
static uint32_t ds981_single_port0_1920x1080_setting[] =
{
	/*Move to pre init*/
	//0x2dU, 0x01U,  //Select port 0
	//0x40U, 0x10U,  //Change indirect page to page 4
	//0x41U, 0x05U,  // DPPHY_SKIP_TIMING
	//0x42U, 0x16U,  //Port 0 TSKIP value:11
	//0x4fU, (BRIDGE_CTRL_DEFAULT & 0x73U) | 0x8cU,  //Set 4 lanes and conti mode
	//0x2dU, 0x03U,  //Select write port 0 and 1
	//0xbdU, 0x20U,  //Select dphy1 vc0 & dphy0 vc0
	//0x2dU, 0x01U,  //Select port 0

	/*Program SER to FPD-Link IV mode*/
	0x5bU, 0x23U,  //Disable FPD3 FIFO pass through
	0x05U, 0x2cU,  //Force FPD4_TX single port 0 mode

	/*Enable I2C Passthrough*/
	0x07U, GENERAL_CFG_DEFAULT | 0x08U,  //Enable I2C Passthrough
	0x2dU, 0x01U,  //Select write to port0 reg

	/*Program VP Configs*/
	0x40U, 0x32U,  //Change indirect page to page 12,  auto increment
	0x41U, 0x02U,  //H_ACTIVE0_SHADOW_VP0
	0x42U, 0x80U,  //VID H Active [7:0]
	0x42U, 0x07U,  //VID H Active [15:8]
	0x41U, 0x10U,
	0x42U, 0x80U,  //Horizontal Active [7:0]
	0x42U, 0x07U,  //Horizontal Active [15:8]
	0x42U, 0x30U,  //Horizontal Back Porch
	0x42U, 0x00U,  //Horizontal Back Porch
	0x42U, 0x0cU,  //Horizontal Sync
	0x42U, 0x00U,  //Horizontal Sync
	0x42U, 0xe4U,  //Horizontal Total
	0x42U, 0x07U,  //Horizontal Total
	0x42U, 0x38U,  //Vertical Active
	0x42U, 0x04U,  //Vertical Active
	0x42U, 0x28U,  //Vertical Back Porch
	0x42U, 0x00U,  //Vertical Back Porch
	0x42U, 0x0aU,  //Vertical Sync
	0x42U, 0x00U,  //Vertical Sync
	0x42U, 0x14U,  //Vertical Front Porch
	0x42U, 0x00U,  //Vertical Front Porch
	0x41U, 0x27U,  //VID_PROC_CFG2_VP0
	0x42U, 0x00U,  //VP_AUTO_DETECT HSYNC,  VSYNC Polarity
	0x41U, 0x23U,  //M/N Register
	0x42U, 0x85U,  //M value
	0x42U, 0x10U,  //M value
	0x42U, 0x0fU,  //N value

	/*Enable VPs*/
	0x43U, 0x00U,  //Set number of VPs used = 1,  16K:0:0:0
	0x44U, 0x01U,  //Enable video processors,  VP0_ENABLE

	/*Enable PATGEN*/
	0x40U, 0x30U,  //Change indirect page to page 12
	0x41U, 0x29U,  //FPD4_PGCFG_VP0
	0x42U, 0x08U,  //Set PATGEN Color Depth to 24bpp for VP0
#ifdef ENABLE_PATGEN
	0x41U, 0x28U,  //FPD4_PGCTL_VP0
	0x42U, 0x95U,//Enable PATGEN on VP0 - Comment out this line to disable PATGEN and enable end to end video
#endif

	/*Configure Serializer TX Link Layer*/
	0x40U, 0x2eU,  //Link layer Reg page 11,  auto increment
	0x41U, 0x01U,  //Link layer 0 stream enable
	0x42U, 0x01U,  //Link layer 0 stream enable
	0x41U, 0x06U,  //Link layer 0 time slot 0
	0x42U, 0x41U,  //Link layer 0 time slot(65)

	/*Move to post init*/
	//0x41U, 0x20U,  //Set Link layer vp bpp
	//0x42U, 0x55U,  //Set Link layer vp bpp according to VP Bit per pixel(24)
	//0x41U, 0x00U,  //Link layer 0 enable
	//0x42U, 0x03U,  //Link layer 0 enable
};

/* For single 1920x1080@60fps oLDI display
 * hsa = 12, hbp = 48, hactive = 1920, hfp = 40, hline = 2020
 * vsa = 10, vbp = 40, vactive = 1080, vfp = 20, vtotal = 1150*/
static uint32_t ds981_single_port1_1920x1080_setting[] =
{
	/*Move to pre init*/
	//0x2dU, 0x01U,  //Select port 0
	//0x40U, 0x10U,  //Change indirect page to page 4
	//0x41U, 0x05U,  // DPPHY_SKIP_TIMING
	//0x42U, 0x16U,  //Port 0 TSKIP value:11
	//0x4fU, (BRIDGE_CTRL_DEFAULT & 0x73U) | 0x8cU,  //Set 4 lanes and conti mode
	//0x2dU, 0x03U,  //Select write port 0 and 1
	//0xbdU, 0x20U,  //Select dphy1 vc0 & dphy0 vc0
	//0x2dU, 0x01U,  //Select port 0

	/*Program SER to FPD-Link IV mode*/
	0x5bU, 0x23U,  //Disable FPD3 FIFO pass through
	0x05U, 0x38U,  //Force FPD4_TX single port 1 mode

	/*Enable I2C Passthrough*/
	0x07U, GENERAL_CFG_DEFAULT | 0x08U,  //Enable I2C Passthrough
	0x2dU, 0x01U,  //Select write to port0 reg

	/*Program VP Configs*/
	0x40U, 0x32U,  //Change indirect page to page 12,  auto increment
	0x41U, 0x02U,  //H_ACTIVE0_SHADOW_VP0
	0x42U, 0x80U,  //VID H Active [7:0]
	0x42U, 0x07U,  //VID H Active [15:8]
	0x41U, 0x10U,
	0x42U, 0x80U,  //Horizontal Active [7:0]
	0x42U, 0x07U,  //Horizontal Active [15:8]
	0x42U, 0x30U,  //Horizontal Back Porch
	0x42U, 0x00U,  //Horizontal Back Porch
	0x42U, 0x0cU,  //Horizontal Sync
	0x42U, 0x00U,  //Horizontal Sync
	0x42U, 0xe4U,  //Horizontal Total
	0x42U, 0x07U,  //Horizontal Total
	0x42U, 0x38U,  //Vertical Active
	0x42U, 0x04U,  //Vertical Active
	0x42U, 0x28U,  //Vertical Back Porch
	0x42U, 0x00U,  //Vertical Back Porch
	0x42U, 0x0aU,  //Vertical Sync
	0x42U, 0x00U,  //Vertical Sync
	0x42U, 0x14U,  //Vertical Front Porch
	0x42U, 0x00U,  //Vertical Front Porch
	0x41U, 0x27U,  //VID_PROC_CFG2_VP0
	0x42U, 0x00U,  //VP_AUTO_DETECT HSYNC,  VSYNC Polarity
	0x41U, 0x23U,  //M/N Register
	0x42U, 0x85U,  //M value
	0x42U, 0x10U,  //M value
	0x42U, 0x0fU,  //N value

	/*Enable VPs*/
	0x43U, 0x00U,  //Set number of VPs used = 1,  16K:0:0:0
	0x44U, 0x01U,  //Enable video processors,  VP0_ENABLE

	/*Enable PATGEN*/
	0x40U, 0x30U,  //Change indirect page to page 12
	0x41U, 0x29U,  //FPD4_PGCFG_VP0
	0x42U, 0x08U,  //Set PATGEN Color Depth to 24bpp for VP0
#ifdef ENABLE_PATGEN
	0x41U, 0x28U,  //FPD4_PGCTL_VP0
	0x42U, 0x95U,//Enable PATGEN on VP0 - Comment out this line to disable PATGEN and enable end to end video
#endif

	/*Configure Serializer TX Link Layer*/
	0x40U, 0x2eU,  //Link layer Reg page 11,  auto increment
	0x41U, 0x11U,  //Link layer 1 stream enable
	0x42U, 0x01U,  //Link layer 1 stream enable
	0x41U, 0x16U,  //Link layer 1 time slot 0
	0x42U, 0x41U,  //Link layer 1 time slot(65)
	/*Move to post init*/
	//0x41U, 0x20U,  //Set Link layer vp bpp
	//0x42U, 0x55U,  //Set Link layer vp bpp according to VP Bit per pixel(24)
	//0x41U, 0x00U,  //Link layer 1 enable
	//0x42U, 0x0CU,  //Link layer 1 enable
};

/* For dual 1920x1080@60fps oLDI display
 * hsa = 12, hbp = 48, hactive = 1920, hfp = 40, hline = 2020
 * vsa = 10, vbp = 40, vactive = 1080, vfp = 20, vtotal = 1150*/
static uint32_t ds981_left_right_setting[] =
{
	/*Move to pre init*/
	//0x2dU, 0x01U,  //Select port 0
	//0x40U, 0x10U,  //Change indirect page to page 4
	//0x41U, 0x05U,  // DPPHY_SKIP_TIMING
	//0x42U, 0x30U,  //Port 0 TSKIP value:24
	//0x4fU, (BRIDGE_CTRL_DEFAULT & 0x73U) | 0x8cU,  //Set 4 lanes and conti mode
	//0x2dU, 0x03U,  //Select write port 0 and 1
	//0xbdU, 0x20U,  //Select dphy1 vc0 & dphy0 vc0
	//0x2dU, 0x01U,  //Select port 0

	/*Program SER to FPD-Link IV mode*/
	0x5bU, 0x23U, //Disable FPD3 FIFO pass through
	0x05U, 0x3cU, //Force FPD4_TX independent mode

	/*Enable I2C Passthrough*/
	0x07U, GENERAL_CFG_DEFAULT | 0x08U,  //Enable I2C Passthrough
	0x2dU, 0x01U, //Select write to port0 reg

	/*Program VP Configs*/
	/*VP0*/
	0x40U, 0x32U, //Change indirect page to page 12,  auto increment
	0x41U, 0x02U, //H_ACTIVE0_SHADOW_VP0
	0x42U, 0x80U, //VID H Active [7:0]
	0x42U, 0x07U, //VID H Active [15:8]
	0x41U, 0x08U, //CROP_START_X0_VP0
	0x42U, 0x00U, //Crop Start X
	0x42U, 0x00U, //Crop Start X
	0x42U, 0x00U, //Crop Start Y
	0x42U, 0x00U, //Crop Start Y
	0x42U, 0x7fU, //Crop Stop X
	0x42U, 0x07U, //Crop Stop X
	0x42U, 0x37U, //Crop Stop Y
	0x42U, 0x04U, //Crop Stop Y
	0x41U, 0x10U, //VID_H_ACTIVE0_VP0
	0x42U, 0x80U, //Horizontal Active
	0x42U, 0x07U, //Horizontal Active
	0x42U, 0x30U, //Horizontal Back Porch
	0x42U, 0x00U, //Horizontal Back Porch
	0x42U, 0x0cU, //Horizontal Sync
	0x42U, 0x00U, //Horizontal Sync
	0x42U, 0xe4U, //Horizontal Total
	0x42U, 0x07U, //Horizontal Total
	0x42U, 0x38U, //Vertical Active
	0x42U, 0x04U, //Vertical Active
	0x42U, 0x28U, //Vertical Back Porch
	0x42U, 0x00U, //Vertical Back Porch
	0x42U, 0x0aU, //Vertical Sync
	0x42U, 0x00U, //Vertical Sync
	0x42U, 0x14U, //Vertical Front Porch
	0x42U, 0x00U, //Vertical Front Porch
	0x41U, 0x27U, //VID_PROC_CFG2_VP0
	0x42U, 0x00U, //VP_AUTO_DETECT HSYNC,  VSYNC Polarity
	0x41U, 0x00U, //VID_PROC_CTL_VP0
	0x42U, 0x04U, //Enable Cropping
	0x41U, 0x23U, //M/N Register
	0x42U, 0x85U, //M value
	0x42U, 0x10U, //M value
	0x42U, 0x0fU, //N value
	/*VP1*/
	0x40U, 0x32U, //Change indirect page to page 12,  auto increment
	0x41U, 0x42U,
	0x42U, 0x80U, //VID H Active
	0x42U, 0x07U, //VID H Active
	0x41U, 0x48U,
	0x42U, 0x80U, //Crop Start X
	0x42U, 0x07U, //Crop Start X
	0x42U, 0x00U, //Crop Start Y
	0x42U, 0x00U, //Crop Start Y
	0x42U, 0xffU, //Crop Stop X
	0x42U, 0x0eU, //Crop Stop X
	0x42U, 0x37U, //Crop Stop Y
	0x42U, 0x04U, //Crop Stop Y
	0x41U, 0x50U,
	0x42U, 0x80U, //Horizontal Active
	0x42U, 0x07U, //Horizontal Active
	0x42U, 0x30U, //Horizontal Back Porch
	0x42U, 0x00U, //Horizontal Back Porch
	0x42U, 0x0cU, //Horizontal Sync
	0x42U, 0x00U, //Horizontal Sync
	0x42U, 0xe4U, //Horizontal Total
	0x42U, 0x07U, //Horizontal Total
	0x42U, 0x38U, //Vertical Active
	0x42U, 0x04U, //Vertical Active
	0x42U, 0x28U, //Vertical Back Porch
	0x42U, 0x00U, //Vertical Back Porch
	0x42U, 0x0aU, //Vertical Sync
	0x42U, 0x00U, //Vertical Sync
	0x42U, 0x14U, //Vertical Front Porch
	0x42U, 0x00U, //Vertical Front Porch
	0x41U, 0x67U,
	0x42U, 0x00U, //HSYNC Polarity = +,  VSYNC Polarity = +
	0x41U, 0x40U,
	0x42U, 0x04U, //Enable Cropping
	0x41U, 0x63U, //M/N Register
	0x42U, 0x85U, //M value
	0x42U, 0x10U, //M value
	0x42U, 0x0fU, //N value

	/*Enable VPs*/
	0x43U, 0x01U, //Set number of VPs used = 2,  16K:16K:0:0
	0x44U, 0x03U, //Enable video processors,  VP0_ENABLE & VP1_ENABLE

	/*Enable PATGEN*/
	0x40U, 0x30U, //Change indirect page to page 12
	0x41U, 0x29U, //FPD4_PGCFG_VP0
	0x42U, 0x08U, //Set PATGEN Color Depth to 24bpp for VP0
#ifdef ENABLE_PATGEN
	0x41U, 0x28U, //FPD4_PGCTL_VP0
	0x42U, 0x95U, //Enable PATGEN on VP0 - Comment out this line to disable PATGEN and enable end to end video
#endif
	0x41U, 0x69U, //FPD4_PGCFG_VP1
	0x42U, 0x08U, //Set PATGEN Color Depth to 24bpp for VP1
#ifdef ENABLE_PATGEN
	0x41U, 0x68U, //FPD4_PGCTL_VP1
	0x42U, 0x95U, //Enable PATGEN on VP1 - Comment out this line to disable PATGEN and enable end to end video
#endif

	/*Configure Serializer TX Link Layer*/
	0x40U, 0x2eU, //Link layer Reg page 11,  auto increment
	0x41U, 0x01U, //Select LINK0_STREAM_EN
	0x42U, 0x01U, //Enable Link Layer 0 Streams
	0x41U, 0x06U, //Select LINK0_SLOT_REQ0
	0x42U, 0x41U, //Set number(65) of time slots
	0x41U, 0x11U, //Select LINK1_STREAM_EN
	0x42U, 0x02U, //Enable Link Layer 1 Streams
	0x41U, 0x17U, //Select LINK1_SLOT_REQ1
	0x42U, 0x41U, //Set number of time slots
	0x41U, 0x12U, //Select LINK1_MAP_REG0
	0x42U, 0x10U, //Assign link layer stream 1 map(VP1)
	0x41U, 0x13U, //Select LINK1_MAP_REG1(ignore)
	0x42U, 0x32U, //Assign link layer stream 2/3 map(ignore)
	/*Move to post init*/
	//0x41U, 0x20U, //Set Link layer vp bpp
	//0x42U, 0x55U, //Set Link layer vp bpp according to VP Bit per pixel(24)
	//0x41U, 0x00U, //Link layer enable
	//0x42U, 0x0fU, //Link layer 0 & 1 enable
};

/* For dual 1920x1080@60fps oLDI display
 * hsa = 12, hbp = 48, hactive = 1920, hfp = 40, hline = 2020
 * vsa = 10, vbp = 40, vactive = 1080, vfp = 20, vtotal = 1150*/
static uint32_t ds981_alter_line_setting[] =
{
	/*Move to pre init*/
	//0x2dU, 0x01U,  //Select port 0
	//0x40U, 0x10U,  //Change indirect page to page 4
	//0x41U, 0x05U,  // DPPHY_SKIP_TIMING
	//0x42U, 0x32U,  //Port 0 TSKIP value:25
	//0x4fU, (BRIDGE_CTRL_DEFAULT & 0x73U) | 0x8cU,  //Set 4 lanes and conti mode
	//0x2dU, 0x03U,  //Select write port 0 and 1
	//0xbdU, 0x20U,  //Select dphy1 vc0 & dphy0 vc0
	//0x2dU, 0x01U,  //Select port 0

	/*Program SER to FPD-Link IV mode*/
	0x5bU, 0x23U, //Disable FPD3 FIFO pass through
	0x05U, 0x3cU, //Force FPD4_TX independent mode

	/*Enable I2C Passthrough*/
	0x07U, GENERAL_CFG_DEFAULT | 0x08U,  //Enable I2C Passthrough
	0x2dU, 0x01U, //Select write to port0 reg

	/*Program VP Configs*/
	/*VP0*/
	0x40U, 0x32U, //Change indirect page to page 12,  auto increment
	0x41U, 0x02U, //H_ACTIVE0_SHADOW_VP0
	0x42U, 0x80U, //VID H Active [7:0]
	0x42U, 0x07U, //VID H Active [15:8]
	0x41U, 0x06U, //VFILTER_A_VP0
	0x42U, 0x01U, //Vertical Filter A = 1, extract lines (0, 2, 4 ...)
	0x42U, 0x02U, //Vertical Filter N = 2
	0x41U, 0x10U, //VID_H_ACTIVE0_VP0
	0x42U, 0x80U, //Horizontal Active
	0x42U, 0x07U, //Horizontal Active
	0x42U, 0x30U, //Horizontal Back Porch
	0x42U, 0x00U, //Horizontal Back Porch
	0x42U, 0x0cU, //Horizontal Sync
	0x42U, 0x00U, //Horizontal Sync
	0x42U, 0xe4U, //Horizontal Total
	0x42U, 0x07U, //Horizontal Total
	0x42U, 0x38U, //Vertical Active
	0x42U, 0x04U, //Vertical Active
	0x42U, 0x28U, //Vertical Back Porch
	0x42U, 0x00U, //Vertical Back Porch
	0x42U, 0x0aU, //Vertical Sync
	0x42U, 0x00U, //Vertical Sync
	0x42U, 0x14U, //Vertical Front Porch
	0x42U, 0x00U, //Vertical Front Porch
	0x41U, 0x27U, //VID_PROC_CFG2_VP0
	0x42U, 0x00U, //VP_AUTO_DETECT HSYNC,  VSYNC Polarity
	0x41U, 0x00U, //VID_PROC_CTL_VP0
	0x42U, 0x02U, //Enable Filtering
	0x41U, 0x23U, //M/N Register
	0x42U, 0x85U, //M value
	0x42U, 0x10U, //M value
	0x42U, 0x0fU, //N value
	/*VP1*/
	0x40U, 0x32U, //Change indirect page to page 12,  auto increment
	0x41U, 0x42U,
	0x42U, 0x80U, //VID H Active
	0x42U, 0x07U, //VID H Active
	0x41U, 0x46U, //VFILTER_A_VP1
	0x42U, 0x81U, //Vertical Filter A = 1, extract lines (1, 3, 5 ...)
	0x42U, 0x02U, //Vertical Filter N = 2
	0x41U, 0x50U,
	0x42U, 0x80U, //Horizontal Active
	0x42U, 0x07U, //Horizontal Active
	0x42U, 0x30U, //Horizontal Back Porch
	0x42U, 0x00U, //Horizontal Back Porch
	0x42U, 0x0cU, //Horizontal Sync
	0x42U, 0x00U, //Horizontal Sync
	0x42U, 0xe4U, //Horizontal Total
	0x42U, 0x07U, //Horizontal Total
	0x42U, 0x38U, //Vertical Active
	0x42U, 0x04U, //Vertical Active
	0x42U, 0x28U, //Vertical Back Porch
	0x42U, 0x00U, //Vertical Back Porch
	0x42U, 0x0aU, //Vertical Sync
	0x42U, 0x00U, //Vertical Sync
	0x42U, 0x14U, //Vertical Front Porch
	0x42U, 0x00U, //Vertical Front Porch
	0x41U, 0x67U,
	0x42U, 0x00U, //HSYNC Polarity = +,  VSYNC Polarity = +
	0x41U, 0x40U,
	0x42U, 0x02U, //Enable Filtering
	0x41U, 0x63U, //M/N Register
	0x42U, 0x85U, //M value
	0x42U, 0x10U, //M value
	0x42U, 0x0fU, //N value

	/*Enable VPs*/
	0x43U, 0x01U, //Set number of VPs used = 2,  16K:16K:0:0
	0x44U, 0x03U, //Enable video processors,  VP0_ENABLE & VP1_ENABLE

	/*Enable PATGEN*/
	0x40U, 0x30U, //Change indirect page to page 12
	0x41U, 0x29U, //FPD4_PGCFG_VP0
	0x42U, 0x08U, //Set PATGEN Color Depth to 24bpp for VP0
#ifdef ENABLE_PATGEN
	0x41U, 0x28U, //FPD4_PGCTL_VP0
	0x42U, 0x95U, //Enable PATGEN on VP0 - Comment out this line to disable PATGEN and enable end to end video
#endif
	0x41U, 0x69U, //FPD4_PGCFG_VP1
	0x42U, 0x08U, //Set PATGEN Color Depth to 24bpp for VP1
#ifdef ENABLE_PATGEN
	0x41U, 0x68U, //FPD4_PGCTL_VP1
	0x42U, 0x95U, //Enable PATGEN on VP1 - Comment out this line to disable PATGEN and enable end to end video
#endif

	/*Configure Serializer TX Link Layer*/
	0x40U, 0x2eU, //Link layer Reg page 11,  auto increment
	0x41U, 0x01U, //Select LINK0_STREAM_EN
	0x42U, 0x01U, //Enable Link Layer 0 Streams
	0x41U, 0x06U, //Select LINK0_SLOT_REQ0
	0x42U, 0x41U, //Set number(65) of time slots
	0x41U, 0x11U, //Select LINK1_STREAM_EN
	0x42U, 0x02U, //Enable Link Layer 1 Streams
	0x41U, 0x17U, //Select LINK1_SLOT_REQ1
	0x42U, 0x41U, //Set number of time slots
	0x41U, 0x12U, //Select LINK1_MAP_REG0
	0x42U, 0x10U, //Assign link layer stream 1 map(VP1)
	0x41U, 0x13U, //Select LINK1_MAP_REG1(ignore)
	0x42U, 0x32U, //Assign link layer stream 2/3 map(ignore)
	/*Move to post init*/
	//0x41U, 0x20U, //Set Link layer vp bpp
	//0x42U, 0x55U, //Set Link layer vp bpp according to VP Bit per pixel(24)
	//0x41U, 0x00U, //Link layer enable
	//0x42U, 0x0fU, //Link layer 0 & 1 enable
};

/* For dsi2csi
 * no need to set hsa/hbp/hfp/vsa/vbp/vfp
 * hactive & vactive is configurable*/
static uint32_t ds981_dsi2csi_port0_setting[] =
{
	/*Move to pre init*/
	//0x2dU, 0x01U,  //Select port 0
	//0x40U, 0x10U,  //Change indirect page to page 4
	//0x41U, 0x05U,  // DPPHY_SKIP_TIMING
	//0x42U, 0x16U,  //Port 0 TSKIP value:11
	//0x4fU, (BRIDGE_CTRL_DEFAULT & 0x73U) | 0x8cU,  //Set 4 lanes and conti mode
	//0x2dU, 0x03U,  //Select write port 0 and 1
	//0xbdU, 0x20U,  //Select dphy1 vc0 & dphy0 vc0
	//0x2dU, 0x01U,  //Select port 0

	/* IVI to ADAS */
	/* Configure Main Page Registers */
	0x02U, 0xd8U, // Setting both ports to half-rate mode and disable DSI
	0x05U, 0x00U, // FPD4_CFG

	/* Bridge Control and DSI Lanes */
	0x2dU, 0x01U, // Select Port 0
	0x4fU, 0x8dU, //P0: Bridge Control and 4 lane DSI
	0x59U, 0x05U, // Set FPD-Link III Mode Control to FPD III Independent

	/* Configure Per-Port Main Page Registers */
	0x2dU, 0x01U, // Select Port 0
	0x07U, 0x83U, // P0:General Configuration:Enable ADAS Mode
	0x6aU, 0x4aU, // P0:Back Channel Processing Configuration:
	0x6eU, 0x80U, // P0:Data Path Back Channel to Forward Channel,downsampling rate 2

	/* Bridge Control and DSI Lanes */
	0x2dU, 0x12U, // Select Port 1
	0x4fU, 0x8dU, //P1: Bridge Control and 4 lane DSI
	0x59U, 0x05U, // Set FPD-Link III Mode Control to FPD III Independent

	/* Configure Per-Port Main Page Registers */
	0x2dU, 0x12U, // Select Port 1
	0x07U, 0x83U, // P1:General Configuration:Enable ADAS Mode
	0x6aU, 0x4aU, // P1:Back Channel Processing Configuration:
	0x6eU, 0x80U, // P1:Data Path Back Channel to Forward Channel,downsampling rate 2

	0x2dU, 0x01U, // Select Port 0

	/* Set FPD4 Encoder Mode to 953 */
	0x40U, 0x24U, // 981 DFT Registers, page 9
	0x41U, 0x84U, // P0
	0x42U, 0x00U, // P0: switch to 953 Type Encoder Mode
	0x41U, 0x94U, // P1
	0x42U, 0x00U, // P1: switch to 953 Type Encoder Mode
	/* PLL Configuration */
	0x40U, 0x0aU, // FPD PLL 0-1 registers, page 2, auto increment
	/* Port 0: Data Rate for 4.16Gbps */
	/* Mash Order Port 0 */
	0x41U, 0x04U, // MASH_ORDER_CHx, Fractional
	0x42U, 0x09U,
	0x42U, 0x4dU, // NDIV_7:0_CH0
	0x42U, 0x00U, // NDIV_15:8_CHO

	0x41U, 0x0eU, // VCO_CH0
	0x42U, 0x93U, // VCO1

	0x41U, 0x13U, // PDIV_CHx
	0x42U, 0x90U,

	/* Numerator of fractional N-divider for FPD-Link Port 0 */
	0x41U, 0x1eU, // Numerator of fractional N-divider,Table 7-4. FPD-Link ADAS PLL Settings for 4.16 Gbps
	0x42U, 0x42U, //Bits[7:0]
	0x42U, 0x7bU, //Bits[15:8]
	0x42U, 0x09U, //Bits[23:16]

	/* Port 1: Data Rate for 4.16Gbps */
	/* Mash Order Port 1 */
	0x41U, 0x44U, // MASH_ORDER_CHx
	0x42U, 0x09U,
	0x42U, 0x4dU,
	0x42U, 0x00U,

	0x41U, 0x4eU, // VCO_CH1
	0x42U, 0x93U, // VCO1

	0x41U, 0x53U, // PDIV_CHx
	0x42U, 0x90U, // reference: Table 7-4. FPD-Link ADAS PLL Settings for 4.16 Gbps

	/* Numerator of fractional N-divider for FPD-Link Port 1 */
	0x41U, 0x5eU, // Numerator of fractional N-divider
	0x42U, 0x42U, //Bits[7:0]
	0x42U, 0x7bU, //Bits[15:8]
	0x42U, 0x09U, //Bits[23:16]

	0x01U, 0x30U, // Soft Reset Port0/1 PLLs
	0x01U, 0x01U, // Soft reset of the entire digital block EXCEPT register

	/*Move to post init*/
	/* DSI to CSI Conversion */
	/* Port 0:Setup DPHY Port 0 */
	//0x40U, 0x10U, // Select 981 DPHY DIG P0, already set, remove
	//0x41U, 0x05U, // Already set, remove
	//0x42U, 0x16U, // Port 0 TSKIP value, already set, remove

	/* ABUFF Registers Configuration */
	/*Move to post init*/
	//0x40U, 0x2eU, // Select 981 Link Layer page 11, Auto Increment
	/* ABUFF0 Controls */
	//0x41U, 0x80U, // Start at ABUFF0 Control 0 + Auto Increment
	//0x42U, 0x01U, // ABBUFF0_CTL0: Activate SDP Block
	//0x42U, 0x07U, // ABBUFF0_CTL1: Set Pass-Through Mode
	//0x42U, 0x14U, // ABBUFF0_CTL2: MAP ABUF to Stream 0 and SRC:DSI Port 0; VC 0

	/* DSI-CSI Conversion Configuration */
	/* Port 0:Input and Output Data Format */
	//0x40U, 0x12U, // Select 981 DPHY DIG Port 0 page 4, Auto Increment
	//0x41U, 0x80U, // P0:Select CSI_CFG0
	//0x42U, 0x00U, // P0: IFMT = RGB444/RGB888;	 OFMT = RGB888;	 CSI-2 Data Type = 0x24U

	/* CSI Line Length (Horizontal Active) */
	//0x42U, 0x80U, // P0: Horizontal Active LSB[7:0]
	//0x42U, 0x07U, // P0: Horizontal Active MSB[15:8]

	/*Move to start*/
	//0x02U, 0xd0U, // Setting both ports to half-rate mode and enable DSI
	//0x01U, 0x01U, // Resets the entire digital block except registers.  This bit is self-clearing.
};

#ifdef __cplusplus
}
#endif
#endif
