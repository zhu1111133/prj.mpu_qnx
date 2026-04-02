//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 *    COPYRIGHT NOTICE
 *   Copyright 2019 Horizon Robotics, Inc.
 *    All rights reserved.
 */

#ifndef __HB_TMAX96793_H__
#define __HB_TMAX96793_H__

#ifdef __cplusplus
extern "C" {
#endif

enum MODE_TYPE {
	MAX96793_NOP,
	MAX96793_TUNNEL,
	MAX96793_B2X,
	MAX96793_B2Y,
	MAX96793_B2Z,
	MAX96793_B2U,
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

#define MAX96793_ATTR_BIT_IS_ENABLE(ti, b)	((ti->txser_attr & (0x1U << (b))) != 0U)
#define MAX96793_ATTR_RESET_DISABLE(ti)		MAX96793_ATTR_BIT_IS_ENABLE(ti, 0U)
#define MAX96793_ATTR_CHECKID_ENABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 1U)
#define MAX96793_ATTR_REM_CC_DISABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 2U)
#define MAX96793_ATTR_GMSL_CHANGE(ti)		MAX96793_ATTR_BIT_IS_ENABLE(ti, 3U)
#define MAX96793_ATTR_HEARTBEAT_DISABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 4U)
#define MAX96793_ATTR_QUICK_INIT_ENABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 5U)
#define MAX96793_ATTR_INDEPENT_VS(ti)		MAX96793_ATTR_BIT_IS_ENABLE(ti, 6U)
#define MAX96793_ATTR_DUALLINK_ENABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 7U) /* not used */
#define MAX96793_ATTR_REGLDO_ENABLE(ti)		MAX96793_ATTR_BIT_IS_ENABLE(ti, 8U) /* not used */
#define MAX96793_ATTR_FORCE_CSI_ENABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 9U)
#define MAX96793_ATTR_PERF_ENABLE(ti)		MAX96793_ATTR_BIT_IS_ENABLE(ti, 10U) /* not used */
#define MAX96793_ATTR_MIPI_RESET_DISABLE(ti)	MAX96793_ATTR_BIT_IS_ENABLE(ti, 11U)
#define MAX96793_ATTR_GMSL_SETTING(ti)		(((ti->txser_attr) >> 12) & 0x3U) /* bit12-13: 0-default; 1-3g; 2-6g; 3-12g */
#define MAX96793_ATTR_INIT_ADDR(ti)		((ti->txser_attr >> 24) & 0x7F)

#define INVALID_DEV_ADDR	(0xFF)
#define MAX96793_DEFAULT_ADDR	(0x40)

#define MAX96793_DEV_ID		(0xB7)
#define MAX96793_VIDEO_TX2	(0x112)

#define MAXIM_DEV_ID_REG_ADDR	(0xD)
#define MAXIM_VIDEO_TX2_PCLKDET	(0x80)

#define MAXIM_DIAG_EN_ADDR	(0x5)
#define MAXIM_DIAG_EN_VAL	(0x90)

#define PHY_LP_ERR_MAX96793REG 		(0x33B)
#define PHY_LP_ERR_MAX96793REG_N	(6)
#define POST_MLBIST_MAX96793REG		(0x1d20)

#define MAX96793_DUMP_REGS { \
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

uint8_t max96793_reset_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0x80,		// Link Mode: Auto.
	0x00, 0x64,
};

uint8_t max96793_oneshot_reset_setting[] = {
	0x04, 0x80, 0x00, 0x10, 0x31,		// Link Mode: Auto.
};

uint8_t max96793_NOP_init_setting[] = {
	0x00, 0x0A,
};

uint8_t max96793_TUNNEL_init_setting[] = {
	0x04, 0x80, 0x03, 0x83, 0x80,  // ENABLE Tunnel mode
};

uint8_t max96793_B2X_init_setting[] = {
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

uint8_t max96793_B2Y_init_setting[] = {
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

uint8_t max96793_B2Z_init_setting[] = {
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

uint8_t max96793_B2U_init_setting[] = {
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

uint8_t max96793_cc_link_speed_setting[] = {
	0x04, 0x80, 0x00, 0x01, 0x08,		// Link Speed: 6G.
	0x04, 0x80, 0x00, 0x10, 0x31,		// Link Mode: Auto.
};

uint8_t max96793_mipi_lane_mode_setting[] = {
	0x04, 0x80, 0x03, 0x31, 0x33,		// MIPI Lane Mode .
};

uint8_t max96793_indepent_vs_setting[] = {
	0x04, 0x80, 0x03, 0x15, 0x80,  // independent VS enabled
};

uint8_t max96793_disable_heartbeat_setting[] = {
	// disable HEARTBEAT MODE PIPE Z
	0x04, 0x80, 0x01, 0x12, 0x0e,
};

uint8_t max96793_enable_force_csi_setting[] = {
	0x04, 0x80, 0x03, 0x25, 0x80,
};

uint8_t max96793_mipi_reset_setting[] = {
	0x04, 0x80, 0x03, 0x30, 0x08,
	0x04, 0x80, 0x03, 0x30, 0x00,
};

static uint8_t max96793_gmsl_setting[3][15] =
{
	{
		0x04, 0x80, 0x00, 0x01, 0x04,		//GMSL1 3G
		0x04, 0x80, 0x00, 0x28, 0x60,
		0x04, 0x80, 0x00, 0x06, 0x91,
	},
	{
		0x04, 0x80, 0x00, 0x01, 0x08,		//GMSL2 6G
		0x04, 0x80, 0x00, 0x28, 0x60,
		0x04, 0x80, 0x00, 0x06, 0x91,
	},
	{
		0x04, 0x80, 0x00, 0x01, 0x0c,		//GMSL3 12G
		0x04, 0x80, 0x00, 0x28, 0x62,
		0x04, 0x80, 0x00, 0x06, 0x11,
	}
};

enum max96793_subid_reg {
	MAX96793_UNLOCK			= 0,
	MAX96793_MIPI_ERR		= 1,
	MAX96793_POST_ERR		= 2,
	MAX96793_VID_LOCK		= 7,
};

enum max96793_subid_gpio {
	MAX96793_LOCK			= 14,
	MAX96793_ERRB			= 15,
};

#ifdef __cplusplus
}
#endif
#endif
