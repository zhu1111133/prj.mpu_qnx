/*
 *    COPYRIGHT NOTICE
 *   Copyright 2019 Horizon Robotics, Inc.
 *    All rights reserved.
 */

#ifndef __HB_TMAX96717_H__
#define __HB_TMAX96717_H__

#ifdef __cplusplus
extern "C" {
#endif

enum MODE_TYPE {
	MAX96717_NOP,
	MAX96717_TUNNEL,
	MAX96717_B2X,
	MAX96717_B2Y,
	MAX96717_B2Z,
	MAX96717_B2U,
	MAX96717_TUNNEL_B2X,
	MAX96717_TUNNEL_B2Y,
	MAX96717_TUNNEL_B2U,
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

typedef struct emode_data_s {
	const char *setting_name;
	uint32_t setting_size;
	uint8_t *setting_regs;
} emode_data_t;

#define EMDATA_ADD(n, s) {n, sizeof(s), s}
#define LINK_ALL_FLAG 0x0f
#define MAX_BIT_NUM	8
#define PIPE_MAX	4

#define MAX96717_ATTR_BIT_IS_ENABLE(ti, b)	((ti->txser_attr & (0x1U << (b))) != 0U)
#define MAX96717_ATTR_RESET_DISABLE(ti)		MAX96717_ATTR_BIT_IS_ENABLE(ti, 0U)
#define MAX96717_ATTR_CHECKID_ENABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 1U)
#define MAX96717_ATTR_REM_CC_DISABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 2U)
#define MAX96717_ATTR_GMSL_CHANGE(ti)		MAX96717_ATTR_BIT_IS_ENABLE(ti, 3U)
#define MAX96717_ATTR_HEARTBEAT_DISABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 4U)
#define MAX96717_ATTR_QUICK_INIT_ENABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 5U)
#define MAX96717_ATTR_INDEPENT_VS(ti)		MAX96717_ATTR_BIT_IS_ENABLE(ti, 6U)
#define MAX96717_ATTR_DUALLINK_ENABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 7U) /* not used */
#define MAX96717_ATTR_REGLDO_ENABLE(ti)		MAX96717_ATTR_BIT_IS_ENABLE(ti, 8U) /* not used */
#define MAX96717_ATTR_FORCE_CSI_ENABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 9U)
#define MAX96717_ATTR_PERF_ENABLE(ti)		MAX96717_ATTR_BIT_IS_ENABLE(ti, 10U)
#define MAX96717_ATTR_MIPI_RESET_DISABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 11U)
#define MAX96717_ATTR_LANE_SWAP_ENABLE(ti)	MAX96717_ATTR_BIT_IS_ENABLE(ti, 12U)
#define MAX96717_ATTR_INIT_ADDR(ti)		((ti->txser_attr >> 24) & 0x7F)

#define INVALID_DEV_ADDR	(0xFF)
#define MAX96717_DEFAULT_ADDR	(0x40)

#define MAX96717_DEV_ID		(0xBF)
#define MAX96717_VIDEO_TX2	(0x112)

#define MAXIM_DEV_ID_REG_ADDR	(0xD)
#define MAXIM_VIDEO_TX2_PCLKDET	(0x80)

#define MAXIM_DIAG_EN_ADDR	(0x5)
#define MAXIM_DIAG_EN_VAL	(0x90)

#define PHY_LP_ERR_MAX96717REG 		(0x33B)
#define PHY_LP_ERR_MAX96717REG_N	(6)
#define POST_MLBIST_MAX96717REG		(0x1d20)

#define MAX96717_DUMP_REGS { \
	0x0013, \
	0x001B, \
	0x001D, \
	0x001F, \
	0x0112, \
	0x033B, \
	0x033C, \
	0x033D, \
	0x033E, \
	0x0343, \
	0x0344, \
}

uint8_t max96717_reset_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0x80,		// Link Mode: Auto.
	0x00, 0x64,
};

uint8_t max96717_oneshot_reset_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0x31,		// Link Mode: Auto.
};

uint8_t max96717_NOP_init_setting[] = {
	0x00, 0x0A,
};

uint8_t max96717_TUNNEL_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x80,  // ENABLE Tunnel mode
};

uint8_t max96717_TUNNEL_B2X_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x80,  // ENABLE Tunnel mode
	0x04, 0x80, 0x00, 0x5B, 0x00,	// StreamID=0
};

uint8_t max96717_TUNNEL_B2Y_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x80,  // ENABLE Tunnel mode
	0x04, 0x80, 0x00, 0x5B, 0x01,	// StreamID=1
};

uint8_t max96717_TUNNEL_B2U_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x80,  // ENABLE Tunnel mode
	0x04, 0x80, 0x00, 0x5B, 0x03,	// StreamID=3
};

uint8_t max96717_B2X_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x00,  // DISABLE Tunnel mode
	0x04, 0x80, 0x00, 0x02, 0x43,  // ENABLE pipe Z

	0x04, 0x80, 0x03, 0x08, 0x64,  // Pipes Z pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0x40,  // Pipes Z pull data from port B

	// 0x04, 0x80, 0x03, 0x0D, 0x01,	// Pipe Z pulls VC0
	// 0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,	// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,	// Pipe Z pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x00, 0x5B, 0x00,	// Pipe Z StreamID=0 as Pipe X
};

uint8_t max96717_B2Y_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x00,  // DISABLE Tunnel mode
	0x04, 0x80, 0x00, 0x02, 0x43,  // ENABLE pipe Z

	0x04, 0x80, 0x03, 0x08, 0x64,  // Pipes Z pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0x40,  // Pipes Z pull data from port B

	// 0x04, 0x80, 0x03, 0x0D, 0x01,	// Pipe Z pulls VC0
	// 0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,	// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,	// Pipe Z pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x00, 0x5B, 0x01,	// Pipe Z StreamID=1 as Pipe Y
};

uint8_t max96717_B2Z_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x00,  // DISABLE Tunnel mode
	0x04, 0x80, 0x00, 0x02, 0x43,  // ENABLE pipe Z

	0x04, 0x80, 0x03, 0x08, 0x64,  // Pipes Z pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0x40,  // Pipes Z pull data from port B

	// 0x04, 0x80, 0x03, 0x0D, 0x01,	// Pipe Z pulls VC0
	// 0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,	// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,	// Pipe Z pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x00, 0x5B, 0x02,	// Pipe Z StreamID=2 as Pipe Z
};

uint8_t max96717_B2U_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x00,  // DISABLE Tunnel mode
	0x04, 0x80, 0x00, 0x02, 0x43,  // ENABLE pipe Z

	0x04, 0x80, 0x03, 0x08, 0x64,  // Pipes Z pull clock from port B
	0x04, 0x80, 0x03, 0x11, 0x40,  // Pipes Z pull data from port B

	// 0x04, 0x80, 0x03, 0x0D, 0x01,	// Pipe Z pulls VC0
	// 0x04, 0x80, 0x03, 0x0E, 0x00,
	0x04, 0x80, 0x03, 0x18, 0x6C,	// Pipe Z pulls RAW12(DT 0x2C)
	0x04, 0x80, 0x03, 0x19, 0x5E,	// Pipe Z pulls YUV422(DT 0x1E)

	0x04, 0x80, 0x00, 0x5B, 0x03,	// Pipe Z StreamID=2 as Pipe U
};

uint8_t max96717_cc_link_speed_setting[] = {
	0x04, 0x80, 0x00, 0x01, 0x08,		// Link Speed: 6G.
};

uint8_t max96717_mipi_lane_mode_setting[] = {
	0x04, 0x80, 0x03, 0x31, 0x33,		// MIPI Lane Mode .
};

uint8_t max96717_LANE_SWAP_init_setting[] = {
	0x04, 0x80, 0x03, 0x33, 0x01,
	0x04, 0x80, 0x03, 0x35, 0x03,
};

uint8_t max96717_indepent_vs_setting[] = {
	0x04, 0x80, 0x03, 0x15, 0x80,  // independent VS enabled
};

uint8_t max96717_disable_heartbeat_setting[] = {
	// disable HEARTBEAT MODE PIPE Z
	0x04, 0x80, 0x01, 0x12, 0x0e,
};

uint8_t max96717_enable_force_csi_setting[] = {
	0x04, 0x80, 0x03, 0x25, 0x80,
};

uint8_t max96717_enable_spec_perf_setting[] = {
	0x04, 0x80, 0x03, 0x02, 0x10,	// for GMSL LINK if high temperature noise
	0x04, 0x80, 0x14, 0x17, 0x00,	// disable AGC/DFE adatation
	0x04, 0x80, 0x14, 0x32, 0x7f,	// change OSN loop mode
	0x04, 0x80, 0x14, 0xce, 0x19,	// enable GMSL negative output for 6G
};

uint8_t max96717_mipi_reset_setting[] = {
	0x04, 0x80, 0x03, 0x30, 0x08,
	0x04, 0x80, 0x03, 0x30, 0x00,
};

enum max96717_subid_reg {
	MAX96717_UNLOCK			= 0,
	MAX96717_MIPI_ERR		= 1,
	MAX96717_POST_ERR		= 2,
	MAX96717_VID_LOCK		= 7,
};

enum max96717_subid_gpio {
	MAX96717_LOCK			= 14,
	MAX96717_ERRB			= 15,
};

#ifdef __cplusplus
}
#endif
#endif
