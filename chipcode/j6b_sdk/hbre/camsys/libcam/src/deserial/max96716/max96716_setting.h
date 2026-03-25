//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2022 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef UTILITY_DESERIAL_MAX96716_SETTING_H_
#define UTILITY_DESERIAL_MAX96716_SETTING_H_

#define MAXIM_PHYSPEED_MASK			0x1F
#define LINK_MAX				0x02
#define VC_MAX					2
#define SETTING_SIZE	128
#define RESET_REG		       		0x10
#define RESET_VAL		       		0x80
#define MAX96716_LINK_A      		0x00
#define MAX96716_LINK_B      		0x01
#define GMSL_3GBPS		       		0x1
#define GMSL_6GBPS		       		0x2
#define GMSL_MASK		       		0x3
#define GMSL_LOCAL_CC       		BIT(5)
#define MIPICSIA_SPEED_REG			0x320
#define MIPICSIB_SPEED_REG			0x323
#define GMSL_REG_LINKA	       		0x01
#define GMSL_REG_LINKB	       		0x04
#define GMSL_REG3	       		GMSL_MASK
#define MAX96716_LINKALL		GMSL_MASK
#define MAX96716_LINKALL_REG_VALUE	0x23
#define LINKA_ONESHOT_RESET_REG		0x10
#define LINKB_ONESHOT_RESET_REG		0x12
#define MAX96716_REV_REG			0x0e
#define DES_RESET_DELAY 2000

#define GPIO_INDEX_MAX	12
#define GPIO_BASE_REG		0x2b0
#define REG_ADDR_GPIO(i)    ((GPIO_BASE_REG) + ((i) * 3))
#define MAX96716_GPIO_TX_ADDR(i, gpio) ((GPIO_BASE_REG) + (0x5000 * i) + (gpio * 3) + 1)
#define MAX96716_GPIO_RX_ADDR(i, gpio) ((GPIO_BASE_REG) + (0x5000 * i) + (gpio * 3) + 2)
#define GPIO_BASE_VAL		0x80
#define GPIO_OUT_DIS		BIT(0)
#define GPIO_TX_GMSL		BIT(1)
#define GPIO_RX_GMSL		BIT(2)
#define GPIO_OUT_HIGH		BIT(4)
#define GPIO_ID_MASK		MAXIM_PHYSPEED_MASK
#define GPIO_ID_OFFSET		4

#define GPIO_TO_TRIG_VAL	0xeb
#define GPIO_TO_DIAG_VAL	GPIO_RX_GMSL

#define NOT_INIT_FLAG           2

#define CSI_OUTPUT_EN_REG	0x313

#define GPIO_LINKB_RX_EN	GPIO_RX_GMSL
#define UART_1_EN			GPIO_OUT_HIGH
#define DUAL_link			LINK_MAX
#define CSI_NUM				LINK_MAX
#define PIPE_MAP_TO_CSI0	0x55
#define PIPE_MAP_TO_CSI1	0xAA
#define PIPE_VC0_SETTING_IDX	7
#define PIPE_VC1_SETTING_IDX	9
#define INVALID_POC_ADDR	(0xFF)
/* deserial fault count reg */
#define DEC_ERR_CNT_A_96716REG 		0x22
#define DEC_ERR_CNT_B_96716REG		0x23
#define IDLE_ERR_CNT_96716REG		0x24
#define IDLE_ERR_CNT_B_96716REG		0x5024
#define LCRC_ERR_CNT_0_96716REG		0x100
#define LCRC_ERR_CNT_1_96716REG		0x112
#define LCRC_ERR_CNT_2_96716REG		0x124
#define LCRC_ERR_CNT_3_96716REG		0x136
#define MAX_RT_ERR_CNT_96716REG		0x77
#define VID_PXL_CRC_CNT_X_96716REG	0x55c
#define VID_PXL_CRC_CNT_Y_96716REG	0x55d
#define VID_PXL_CRC_CNT_Z_96716REG	0x55e
#define VID_PXL_CRC_CNT_U_96716REG	0x55f

/* serial errg cfg */
#define	SER_ERRG_EN		0x29
#define SER_ERRG_CGF	0x2a
/* deserial errg cfg */
#define	MAX96716_ERRG_EN	0x29
#define MAX96716_ERRG_CGF	0x2a

#define MAX96716_MAX_RT_LIMIT	0x76
#define MAX96716_PYH0_DPLL		0x31d
#define MAX96716_PYH1_DPLL		0x320
#define MAX96716_PYH2_DPLL		0x323
#define MAX96716_PYH3_DPLL		0x326

#define MAX96714_MIPITX1_STATUS		0x442

#define LINKA_LOCK_REG	0x13
#define LINKB_LOCK_REG	0x5009
#define LINK_LOCK_MASK	BIT(3)
#define LINK_LOCK_TIMEOUT	200

#define MAX96716_DEVICE_REV4 4

/* Poc power down/up */
#ifndef POC_RETRY_POLICY
uint8_t poc_reset_setting[] = {
	0x03, 0x50, 0x01, 0x00,
	0x00, 0x64,
	0x03, 0x50, 0x01, 0x1f,
	0x00, 0x64,
};
#endif
enum max96716_dpll_stat {
	MAX96716_DPLL_HOLD,
	MAX96716_DPLL_REL
};

uint32_t max96716_swap_data_lane[] = {
	0x0333,0xB4,	//Map PHY0 D0 to Port A D0 | Map PHY0 D1 to Port A D1 | Map PHY1 D0 to Port A D3 | Map PHY1 D1 to Port A D2
	0x0335,0x01,	//Inverse polarity for data lane 0 of PHY0

	0x02B0,0x63,	//This GPIO source enabled for GMSL2 transmission
	0x02B1,0x61,	//TX_ID set to 1
	0x02B2,0x40,
};

/* Max96716 reset */
uint8_t max96716_reset_setting[] = {
	0x04, 0x90, 0x00, 0x10, 0xf0,
	0x00, 0x64,
};

uint32_t max96716_video_pipe_config[] = {
	 0x0161, 0x31,     // CSI output disabled
};

uint32_t max96716_phy_deskew_config[2][4] = {
	{
		0x0443, 0x00,  // disable deskew
		0x0483, 0x00,  // disable deskew
	},
	{
		0x0443, 0x81,  // enable deskew
		0x0483, 0x81,  // enable deskew
	}
};

uint32_t max96716_dphy_timing_config[] = {
	0x0331, 0x00,
	0x0332, 0xf4,
};

uint32_t phy_speed_reset_dpll_config[2][4] = {
	{
		0x1D00, 0xF4,
		0x1E00, 0xF4,
	},
	{
		0x1D00, 0xF5,
		0x1E00, 0xF5,
	}
};

uint32_t max96716_raw_single_link_config[] = {
	0x0313, 0x00,     // CSI output disabled
	0x0330, 0x04,     // 2x4 mode
	0x0319, 0x0c,     // Pipeline Y datatype 0x2c
	0x0320, 0x2c,     // MIPI CSI Port A 1200M
	0x0325, 0x80,     // Wait for a new frame
	0x0313, 0x02,     // MIPI output enable
};

uint32_t max96716_yuv_single_link_config[] = {
	0x0313, 0x00,     // CSI output disabled
	0x0330, 0x04,     // 2x4 mode
	0x0319, 0x10,     // Pipeline Y datatype 0x1E
	0x0320, 0x2c,     // MIPI CSI Port A 1200M
	0x0325, 0x80,     // Wait for a new frame
	0x0313, 0x02,     // MIPI output enable
};

uint32_t max96716_raw_pipe_setting[2][20] = {
	{
		// Pipe y map vc0 to vc0
		0x044B, 0x0F,   // Enable 3 Mappings
		0x046D, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
		// For the following MSB 2 bits = VC, LSB 6 bits =DT
		0x044D, 0x2C,   // SRC  0b00101100, DT = 0x2C VC=0
		0x044E, 0x2C,   // DEST 0b00101100, DT = 0x2C VC=0
		0x044F, 0x00,   // SRC  DT = Frame Start
		0x0450, 0x00,   // DEST DT = Frame Start
		0x0451, 0x01,   // SRC  DT = Frame End
		0x0452, 0x01,   // DEST DT = Frame End
		0x0453, 0x12,   // SRC  DT = Emb
		0x0454, 0x12,   // DEST DT = Emb
	},
	{
		// Pipe z map vc0 to vc1.
		0x048B, 0x0F,     // Enable 3 Mappings
		0x04AD, 0x55,     // Destionation Controller = Controller 1. Controller 2 sends data to MIPI Port A
		// For the following MSB 2 bits = VC, LSB 6 bits = DT
		0x048D, 0x2C,     // SRC  0b00101100, DT = 0x2C VC=0
		0x048E, 0x6C,     // DEST 0b01101100, DT = 0x2C VC=1
		0x048F, 0x00,     // SRC  DT = Frame Start
		0x0490, 0x40,     // DEST DT = Frame Start
		0x0491, 0x01,     // SRC  DT = Frame End
		0x0492, 0x41,     // DEST DT = Frame End
		0x0493, 0x12,     // SRC  DT = Emb
		0x0494, 0x52,     // DEST DT = Emb
	},
};

uint32_t max96716_raw_pipe_vc1_setting[2][22] = {
	{
		// Pipe y map vc 1
		0x044B, 0xFF,   // Enable 3 Mappings
		0x046E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
		0x030B, 0x03,   // Enable vc0~1 override pack
		// For the following MSB 2 bits = VC, LSB 6 bits =DT
		0x0455, 0x6C,   // SRC  0b00101100, DT = 0x2C VC=0
		0x0456, 0x6C,   // DEST 0b00101100, DT = 0x2C VC=0
		0x0457, 0x40,   // SRC  DT = Frame Start
		0x0458, 0x40,   // DEST DT = Frame Start
		0x0459, 0x41,   // SRC  DT = Frame End
		0x045a, 0x41,   // DEST DT = Frame End
		0x045b, 0x52,   // SRC  DT = Emb
		0x045c, 0x52,   // DEST DT = Emb
	},
	{
		// Pipe z map vc1.
		0x048B, 0xFF,     // Enable 3 Mappings
		0x04AE, 0x55,     // Destionation Controller = Controller 1. Controller 2 sends data to MIPI Port A
		0x030D, 0x03,     // Enable vc0~1 override pack
		// For the following MSB 2 bits = VC, LSB 6 bits = DT
		0x0495, 0x6C,     // SRC  0b00101100, DT = 0x2C VC=0
		0x0496, 0x6C,     // DEST 0b01101100, DT = 0x2C VC=1
		0x0497, 0x40,     // SRC  DT = Frame Start
		0x0498, 0x40,     // DEST DT = Frame Start
		0x0499, 0x41,     // SRC  DT = Frame End
		0x049a, 0x41,     // DEST DT = Frame End
		0x049b, 0x52,   // SRC  DT = Emb
		0x049c, 0x52,   // DEST DT = Emb
	},
};

uint32_t max96716_yuv_pipe_setting[2][20] = {
	{
		// Pipe y map to vc0
		0x044B, 0x0F,   // Enable 3 Mappings
		0x046D, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
		// For the following MSB 2 bits = VC, LSB 6 bits =DT
		0x044D, 0x1E,   // SRC  0b00101100, DT = 0x2C VC=0
		0x044E, 0x1E,   // DEST 0b00101100, DT = 0x2C VC=0
		0x044F, 0x00,   // SRC  DT = Frame Start
		0x0450, 0x00,   // DEST DT = Frame Start
		0x0451, 0x01,   // SRC  DT = Frame End
		0x0452, 0x01,   // DEST DT = Frame End
		0x0453, 0x12,   // SRC  DT = Emb
		0x0454, 0x12,   // DEST DT = Emb
	},
	{
		// Pipe z map to vc1.
		0x048B, 0x0F,     // Enable 3 Mappings
		0x04AD, 0x55,     // Destionation Controller = Controller 1. Controller 2 sends data to MIPI Port A
		// For the following MSB 2 bits = VC, LSB 6 bits = DT
		0x048D, 0x1E,     // SRC  0b00101100, DT = 0x2C VC=0
		0x048E, 0x5E,     // DEST 0b01101100, DT = 0x2C VC=1
		0x048F, 0x00,     // SRC  DT = Frame Start
		0x0490, 0x40,     // DEST DT = Frame Start
		0x0491, 0x01,     // SRC  DT = Frame End
		0x0492, 0x41,     // DEST DT = Frame End
		0x0493, 0x12,   // SRC  DT = Emb
		0x0494, 0x52,   // DEST DT = Emb
	},
};

uint32_t max96716_linka_oneshot_reset_pre_setting_6g[] = {
	0x143F, 0x3D,
	0x143E, 0xFD,
	0x14AD, 0x68,
	0x14AC, 0xA8,
	0x1418, 0x07,
	0x141F, 0xC2,
	0x148C, 0x10,
	0x1498, 0xC0,
	0x1446, 0x01,
	0x1445, 0x81,
	0x140B, 0x44,
	0x140A, 0x08,
	0x1431, 0x18,
	0x1421, 0x08,
	0x14A5, 0x70,
};

uint32_t max96716_linkb_oneshot_reset_pre_setting_6g[] = {
	0x153F, 0x3D,
	0x153E, 0xFD,
	0x15AD, 0x68,
	0x15AC, 0xA8,
	0x1518, 0x07,
	0x151F, 0xC2,
	0x158C, 0x10,
	0x1598, 0xC0,
	0x1546, 0x01,
	0x1545, 0x81,
	0x150B, 0x44,
	0x150A, 0x08,
	0x1531, 0x18,
	0x1521, 0x08,
	0x15A5, 0x70,
};

uint32_t max96716_linka_oneshot_reset_pre_setting_3g[] = {
	0x143F, 0x3D,
	0x143E, 0xFD,
	0x14AD, 0x68,
	0x14AC, 0xA8,
	0x148C, 0x10,
	0x1498, 0xC0,
	0x1446, 0x01,
	0x1445, 0x81,
	0x140B, 0x44,
	0x140A, 0x08,
	0x1431, 0x18,
	0x1421, 0x08,
	0x14A5, 0x70,
};

uint32_t max96716_linkb_oneshot_reset_pre_setting_3g[] = {
	0x153F, 0x3D,
	0x153E, 0xFD,
	0x15AD, 0x68,
	0x15AC, 0xA8,
	0x158C, 0x10,
	0x1598, 0xC0,
	0x1546, 0x01,
	0x1545, 0x81,
	0x150B, 0x44,
	0x150A, 0x08,
	0x1531, 0x18,
	0x1521, 0x08,
	0x15A5, 0x70,
};
uint32_t max96716_force_stream_on_setting[] = {
	0x0325, 0x80, 0x80,   // bit7 wait for a new frame
	0x0330, 0x80, 0x80,	// Force CSI output
};

uint32_t max96716_force_stream_off_setting[] = {
	0x0330, 0x04, // Disable Force CSI output
};

uint32_t max96716_stream_on_setting[] = {
	// // MAX96716 - Deserializer config
	0x0313, 0x02, 0x00,
	0x0325, 0x80, 0x80,   // bit7 wait for a new frame
	0x0313, 0x02, 0x02,   // MIPI output enable
};
uint32_t max96716_stream_off_setting[] = {
	// MAX96716 - Deserializer config
	0x0313, 0x00,
};

uint32_t max96716_phy_portb_init_setting[] = {
	0x0051, 0x81,
	0x0052, 0x82,
};

uint32_t max96716_phy_portall_init_setting[] = {
	0x0051, 0x81,
	0x0052, 0x81,
};
uint32_t max96716_phy_copy_init_setting[] = {
	0x0339, 0x80,
	0x033a, 0x42,
};

static uint32_t max96716_diag_cfg[] = {
	0x0005, 0xc0,  // ERRB_EN(bit6, default 1), PU_LF3, PU_LF2
	0x001a, 0x0f,  // LFLT_INT(bit3), IDLE_ERR(bit2),DEC_ERR_B,A(bit1,0)
	0x001c, 0x08,  // MAX_RT(bit3), WM_ERR(bit0)
	0x001e, 0xe9,  // VDDCMP_INT(bit7),VDDBAD_INT(bit5),
				   // LCRC_ERR(bit3), VID_PXL_CRC_ERR(bit0)
};

static uint32_t max96716_tunnel_diag_cfg[] = {
	0x0340, 0x20,  // TUN_DATA_CRC_ERR_OEN
};

uint32_t max96716_err_fix_3g[2][9] = {
	//  linka
	{
		0x14ad, 0x3F, 0x68,  // ErrChPhPriFR3G
		0x14ac, 0x3F, 0xa8,  // ErrChPhSecFR3G
		0x0010, 0x20, 0x20,
	},
	//  linkb
	{
		0x15ad, 0x3F, 0x68,  // ErrChPhPriFR3G linkb
		0x15ac, 0x3F, 0xa8,  // ErrChPhSecFR3G
		0x0012, 0x20, 0x20,
	}
};

uint32_t max96716_err_fix_6g[2][9] = {
	//  linka
	{
		0x143f, 0x3F, 0x3d,  // ErrChPhPri
		0x143e, 0x3F, 0xfd,  // ErrChPhSec
		0x0010, 0x20, 0x20,
	},
	//  linkb
	{
		0x153f, 0x3F, 0x3d,  // ErrChPhPri
		0x153e, 0x3F, 0xfd,  // ErrChPhSec
		0x0012, 0x20, 0x20,
	}
};

/* Single-link manual mode */
uint32_t max96716_link_enable_setting[2][6] = {
	{
		0x0f00, 0x03, 0x01,  // enable linka
		0x0010, 0x20, 0x20,
	},
	{
		0x0f00, 0x03, 0x02,  // enable linkb
		0x0012, 0x20, 0x20,
	}
};

uint32_t max96716_1249Mbps_setting[] = {
	// max96716 output: 1.249Gbps/lane
	// dphy2
	0x1E00, 0xf4,
	0x1E03, 0x92,
	0x1E07, 0x04,
	0x1E08, 0x31,
	0x1E0A, 0x91,
	0x0321, 0x5C,
	0x0322, 0x07,
	0x0323, 0x00,
	0x1E00, 0xf5,
	0xffff, 0x64,

	// dphy1
	0x1D00, 0xf4,
	0x1D03, 0x92,
	0x1D07, 0x04,
	0x1D08, 0x31,
	0x1D0A, 0x91,
	0x031E, 0x5C,
	0x031F, 0x07,
	0x0320, 0x00,
	0x1D00, 0xf5,
	0xffff, 0x64,
};

uint32_t max96716_tunnel_disable_config[] = {
	0x0474, 0x08,
	0x04b4, 0x0e,
};

uint32_t max96716_tunnel_ymode_config[] = {
	0x0473, 0x20,
	0x0474, 0x19,
	0x04b3, 0x20,
	0x04b4, 0x19,
};

uint32_t max96716_tunnel_yzmode_config[] = {
	0x0473, 0x20,
	0x0474, 0x19,
	0x04b3, 0x20,
	0x04b4, 0x1d,
};

uint32_t max96716_ldo_enable_config[] = {
	0x0010, 0x04, 0x04,    // REG_ENABLE
	0x0012, 0x10, 0x10,    // REG_MNL
};

typedef struct pipe_info_s {
	uint32_t pipe_num;
	uint32_t pipe_config_index;
	uint32_t pipe_datatype[DES_LINK_NUM_MAX];
	uint32_t pipe_to_csi[DES_LINK_NUM_MAX];
	int32_t pipe_vc_arry[LINK_MAX][VC_MAX];
	uint32_t pdata[LINK_MAX][SETTING_SIZE];
	uint32_t setting_size[LINK_MAX];
}pipe_info_t;

enum max96716_subid_reg {
	MAX96716_UNLOCK			= 0,
	MAX96716_DEC_ERR		= 1,
	MAX96716_IDLE_ERR		= 2,
	MAX96716_MAX_RT			= 3,
	MAX96716_VID_PXL_CRC	= 5,
	MAX96716_LMO_ERR		= 6,
	MAX96716_VID_LOCK		= 7,
	MAX96716_LCRC_ERR		= 9,
	MAX96716_MEM_ECC		= 10,
	MAX96716_LEFT_INT		= 11,
	MAX96716_TUN_CRC_ERR		= 15,
};

enum max96716_subid_gpio {
	MAX96716_LOCK			= 14,
	MAX96716_ERRB			= 15,
};

enum max96716_speed_tuning {
	NORMAL_TUNING	= 0,
	TINY_TUNING		= 1,
};

enum max96716_tiny_speed {
	LANE_SPEED_1249 = 1249,  // 1249Mbps/lane
};

#if 0
/****************************** MAX96716 Config API *******************************/
/*
 * max96716_reset() - Reset max96716
 */
int32_t max96716_reset(deserial_info_t *deserial_if);

/*
 * max96716_gmsl_speed_set() - Set gmsl speed mode for max96716
 * @gmsl_val: 1 means 3gbps, 2means 6gbps
 */
int32_t max96716_gmsl_speed_set(deserial_info_t *deserial_if,
                               uint16_t link_index, uint8_t gmsl_val);

/*
 * max96716_link_enable() - Enable the link specified by the link_index
 * @link_index: Link that needs to be enabled
 */
int32_t max96716_link_enable(deserial_info_t *deserial_if, uint8_t link_index);
#endif
#endif  // UTILITY_DESERIAL_MAX96716_SETTING_H_
