/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __MAX96717_SETTING_H__
#define __MAX96717_SETTING_H__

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

static uint32_t max96717_gmsl2_3gbps_yuv422_init_setting[] = {
	0x04,0x80,0x00,0x01,0x14, // Disable rcc and tx speed:3Gbps
	// Video Transmit Configuration for Serializer(s)
	0x04,0x80,0x00,0x02,0x03, // DEV : REG2 | VID_TX_EN_Z (VID_TX_EN_Z): Disabled
	0x04,0x80,0x03,0x31,0x31,
	0x04,0x80,0x03,0x38,0x5E,
	0x04,0x80,0x03,0x30,0x00
};


static uint32_t max96717_gmsl2_6gbps_init_setting[] = {
	0x04,0x80,0x00,0x01,0x18, // Disable rcc and tx speed:6Gbps
	// Video Transmit Configuration for Serializer(s)
	0x04,0x80,0x00,0x02,0x03, // DEV : REG2 | VID_TX_EN_Z (VID_TX_EN_Z): Disabled
	0x04,0x80,0x03,0x31,0x31,
	0x04,0x80,0x03,0x38,0x5E,
	0x04,0x80,0x03,0x30,0x00
};



enum max96717_mode_t {
	GMSL2_3Gbps_YUV422_8,
	GMSL2_6Gbps_YUV422_8,
	MAX96717_WORK_MODE_MAX,
};

#ifdef __cplusplus
}
#endif
#endif