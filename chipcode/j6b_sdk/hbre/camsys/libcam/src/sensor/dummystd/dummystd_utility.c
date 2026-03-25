//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics.
* All rights reserved.
***************************************************************************/
#define pr_fmt(fmt)		"[dummystd]:" fmt


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "hb_vin.h"
#include "hb_cam_utility.h"
#include "hb_i2c.h"

#define INVALID_DEV_ADDR		(0xFF)

#define MAXSERIAL_DEV_ID_REG		(0x0D)
#define MAX9295E_DEV_ID 		(0x9B)

#include "sensor_effect_common.h"
#include "sensorstd_common.h"
#include "./serial/max_serial.h"
#include "inc/hb_vin_emb_cust_info.h"

enum MODE_TYPE {
	DUMMY_ = 0,	/* CUSTOM */
	DUMMY_D8S0 = 1,	/* MAX9295A: RAW8 */
	DUMMY_D10S0,	/* MAX9295A: RAW10 */
	DUMMY_D12S0,	/* MAX9295A: RAW12 */
	DUMMY_D4S0,	/* MAX9295A: YUV422 */
	DUMMY_D12N2S0,	/* MAX9295A: RAW12, 2lane */
	DUMMY_D4N2S0,	/* MAX9295A: YUV422, 2lane */
	DUMMY_D12L3S0,	/* MAX9295A: RAW12, 3G */
	DUMMY_D4L3S0,	/* MAX9295A: YUV422, 3G */
	DUMMY_D12N2L3S0,/* MAX9295A: RAW12, 2lane, 3G */
	DUMMY_D4N2L3S0,	/* MAX9295A: YUV422, 2lane, 3G */
	DUMMY_D8S1 = 11,/* MAX96717: RAW8 */
	DUMMY_D10S1,	/* MAX96717: RAW10 */
	DUMMY_D12S1,	/* MAX96717: RAW12 */
	DUMMY_D4S1,	/* MAX96717: YUV422 */
	DUMMY_D12N2S1,	/* MAX96717: RAW12, 2lane */
	DUMMY_D4N2S1,	/* MAX96717: YUV422, 2lane */
	DUMMY_D12L3S1,	/* MAX96717: RAW12, 3G */
	DUMMY_D4L3S1,	/* MAX96717: YUV422, 3G */
	DUMMY_D12N2L3S1,/* MAX96717: RAW12, 2lane, 3G */
	DUMMY_D4N2L3S1,	/* MAX96717: YUV422, 2lane, 3G */
	DUMMY_D8S2 = 21,/* MAX96717F: RAW8 */
	DUMMY_D10S2,	/* MAX96717F: RAW10 */
	DUMMY_D12S2,	/* MAX96717F: RAW12 */
	DUMMY_D4S2,	/* MAX96717F: YUV422 */
	DUMMY_D12N2S2,	/* MAX96717F: RAW12, 2lane */
	DUMMY_D4N2S2,	/* MAX96717F: YUV422, 2lane */
	DUMMY_D12L3S2,	/* MAX96717F: RAW12, 3G */
	DUMMY_D4L3S2,	/* MAX96717F: YUV422, 3G */
	DUMMY_D12N2L3S2,/* MAX96717F: RAW12, 2lane, 3G */
	DUMMY_D4N2L3S2,	/* MAX96717F: YUV422, 2lane, 3G */
	DUMMY_D8S3 = 31,/* MAX96793: RAW8 */
	DUMMY_D10S3,	/* MAX96793: RAW10 */
	DUMMY_D12S3,	/* MAX96793: RAW12 */
	DUMMY_D4S3,	/* MAX96793: YUV422 */
	DUMMY_D12N2S3,	/* MAX96793: RAW12, 2lane */
	DUMMY_D4N2S3,	/* MAX96793: YUV422, 2lane */
	DUMMY_D12L6S3,	/* MAX96793: RAW12, 6G */
	DUMMY_D4L6S3,	/* MAX96793: YUV422, 6G */
	DUMMY_D12N2L6S3,/* MAX96793: RAW12, 2lane, 6G */
	DUMMY_D4N2L6S3,	/* MAX96793: YUV422, 2lane, 6G */
#ifdef RLC_SERDES_SUPPORT
	DUMMY_D8S4 = 41,/* RLC90605: RAW8 */
	DUMMY_D10S4,    /* RLC90605: RAW10 */
	DUMMY_D12S4,    /* RLC90605: RAW12 */
	DUMMY_D4S4,     /* RLC90605: YUV422 */
	DUMMY_D12N2S4,  /* RLC90605: RAW12, 2lane */
	DUMMY_D4N2S4,   /* RLC90605: YUV422, 2lane */
	DUMMY_D12L3S4,  /* RLC90605: RAW12, 3G */
	DUMMY_D4L3S4,   /* RLC90605: YUV422, 3G */
	DUMMY_D12N2L3S4,/* RLC90605: RAW12, 2lane, 3G */
	DUMMY_D4N2L3S4, /* RLC90605: YUV422, 2lane, 3G */
	DUMMY_D8S6 = 51,/* RLC91201: RAW8 */
	DUMMY_D10S6,    /* RLC91201: RAW10 */
	DUMMY_D12S6,    /* RLC91201: RAW12 */
	DUMMY_D4S6,     /* RLC91201: YUV422 */
	DUMMY_D12N2S6,  /* RLC91201: RAW12, 2lane */
	DUMMY_D4N2S6,   /* RLC91201: YUV422, 2lane */
	DUMMY_D12L3S6,  /* RLC91201: RAW12, 3G */
	DUMMY_D4L3S6,   /* RLC91201: YUV422, 3G */
	DUMMY_D12N2L3S6,/* RLC91201: RAW12, 2lane, 3G */
	DUMMY_D4N2L3S6, /* RLC91201: YUV422, 2lane, 3G */
#endif
	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

static emode_data_t emode_data_common = {
	.serial_addr = 0x40,	/**> serial i2c addr */
	.sensor_addr = 0xff,	/**> sensor i2c addr */
	.eeprom_addr = 0x00,	/**> eeprom i2c addr */
	.serial_rclk_out = 0,	/**> 0: serial rclk disabl, 1: serial_rclk enable */
	.rclk_mfp = 0,		/**> if serial_rclk_out = 1, the rclk output on rclk_mfp */
};

static const sensor_emode_type_t sensor_emode[MODE_TYPE_NUM] = {
	SENSOR_EMADD(DUMMY_, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D8S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D10S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12L3S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4L3S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2L3S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2L3S0, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D8S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D10S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12L3S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4L3S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2L3S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2L3S1, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D8S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D10S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12L3S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4L3S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2L3S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2L3S2, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D8S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D10S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12L6S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4L6S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2L6S3, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2L6S3, "0.0.1", "NULL", "NULL", &emode_data_common),
#ifdef RLC_SERDES_SUPPORT
	SENSOR_EMADD(DUMMY_D8S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D10S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12L3S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4L3S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2L3S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2L3S4, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D8S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D10S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12L3S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4L3S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D12N2L3S6, "0.0.1", "NULL", "NULL", &emode_data_common),
	SENSOR_EMADD(DUMMY_D4N2L3S6, "0.0.1", "NULL", "NULL", &emode_data_common),
#endif
	SENSOR_EMEND(),
};

#define CONFIG_INDEX_ALL ( \
		DPHY_PORTB | \
		DPHY_COPY | \
		EMBEDDED_MODE | \
		MIRROR | \
		FLIP | \
		DUAL_ROI | \
		PWL_24BIT \
		)

static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info);
static int32_t sensor_config_mirror_porta_setting(sensor_info_t *sensor_info);
static int32_t sensor_config_flip_split_setting(sensor_info_t *sensor_info);

static SENSOR_CONFIG_FUNC sensor_config_index_funcs[B_CONFIG_INDEX_MAX] = {
	[B_DPHY_PORTB] = sensor_config_index_bit_valid,
	[B_DPHY_COPY] = sensor_config_index_bit_valid,
	[B_EMBEDDED_MODE] = sensor_config_index_bit_valid,
	[B_MIRROR] = sensor_config_mirror_porta_setting,
	[B_FLIP] = sensor_config_flip_split_setting,
	[B_DUAL_ROI] = sensor_config_index_bit_valid,
	[B_PWL_24BIT] = sensor_config_index_bit_valid
};

uint32_t max9295e_default_portb_setting[] = {
	0x0330, 0x85,
};

uint32_t max9295e_mirror_porta_setting[] = {
	0x0330, 0x84,
	0x0308, 0x50,
	0x0311, 0x04,
};

uint32_t max9295e_flip_split_setting[] = {
	0x0330, 0x86,
	0x0308, 0x7C,
	0x0311, 0x42,
	0x0002, 0x63,
	0x0057, 0x12,
	0x005B, 0x22,
	0x0010, 0x23,
};

uint32_t max9295e_flip_pipeyz_setting[] = {
	0x0330, 0x86,
	0x0308, 0x7C,
	0x0311, 0x42,
	0x0002, 0x63,
	0x0057, 0x01,
};

uint32_t max9295e_mirror_flip_dual_setting[] = {
	0x0330, 0x86,
	0x0308, 0x7C,
	0x0311, 0x42,
	0x0002, 0x63,
	0x0057, 0x01,
	0x005B, 0x02,
	0x0010, 0x20,
};

uint32_t max9296a_mirror_flip_dual_setting[] = {
	0x0010, 0x20,
};

uint32_t max96718_mirror_flip_tunnel_pipe_setting[] = {
	0x0010, 0x21,   // LinkA only
	0x0161, 0x32,   // Video pipe select
};

uint32_t max96718_mirror_flip_4vc_pipey_raw12_setting[] = {
	0x0010, 0x21,   // LinkA only
	0x048B, 0x00,   // PipeZ Disable
	// Pipe y map add vc 1/2/3
	0x044B, 0xFF,   // Enable 8 Mappings
	0x044C, 0xFF,   // Enable 8 Mappings
	0x046E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x046F, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x0470, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x030B, 0x0F,   // Enable vc0~3 override pack

	0x0455, 0x6C,   // SRC  0b00101100, DT = 0x2C VC=1
	0x0456, 0x6C,   // DEST 0b00101100, DT = 0x2C VC=1
	0x0457, 0x40,   // SRC  DT = Frame Start
	0x0458, 0x40,   // DEST DT = Frame Start
	0x0459, 0x41,   // SRC  DT = Frame End
	0x045a, 0x41,   // DEST DT = Frame End
	0x045b, 0x52,   // SRC  DT = Emb
	0x045c, 0x52,   // DEST DT = Emb

	0x045d, 0xAC,   // SRC  0b00101100, DT = 0x2C VC=2
	0x045e, 0xAC,   // DEST 0b00101100, DT = 0x2C VC=2
	0x045f, 0x80,   // SRC  DT = Frame Start
	0x0460, 0x80,   // DEST DT = Frame Start
	0x0461, 0x81,   // SRC  DT = Frame End
	0x0462, 0x81,   // DEST DT = Frame End
	0x0463, 0x92,   // SRC  DT = Emb
	0x0464, 0x92,   // DEST DT = Emb

	0x0465, 0xEC,   // SRC  0b00101100, DT = 0x2C VC=3
	0x0466, 0xEC,   // DEST 0b00101100, DT = 0x2C VC=3
	0x0467, 0xC0,   // SRC  DT = Frame Start
	0x0468, 0xC0,   // DEST DT = Frame Start
	0x0469, 0xC1,   // SRC  DT = Frame End
	0x046a, 0xC1,   // DEST DT = Frame End
	0x046b, 0xD2,   // SRC  DT = Emb
	0x046c, 0xD2,   // DEST DT = Emb
};

uint32_t max96718_mirror_flip_4vc_pipey_yuv422_setting[] = {
	0x0010, 0x21,   // LinkA only
	0x048B, 0x00,   // PipeZ Disable
	// Pipe y map add vc 1/2/3
	0x044B, 0xFF,   // Enable 8 Mappings
	0x044C, 0xFF,   // Enable 8 Mappings
	0x046E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x046F, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x0470, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x030B, 0x0F,   // Enable vc0~3 override pack

	0x0455, 0x5E,   // SRC  0b00101100, DT = 0x1E VC=1
	0x0456, 0x5E,   // DEST 0b00101100, DT = 0x1E VC=1
	0x0457, 0x40,   // SRC  DT = Frame Start
	0x0458, 0x40,   // DEST DT = Frame Start
	0x0459, 0x41,   // SRC  DT = Frame End
	0x045a, 0x41,   // DEST DT = Frame End
	0x045b, 0x52,   // SRC  DT = Emb
	0x045c, 0x52,   // DEST DT = Emb

	0x045d, 0x9E,   // SRC  0b00101100, DT = 0x1E VC=2
	0x045e, 0x9E,   // DEST 0b00101100, DT = 0x1E VC=2
	0x045f, 0x80,   // SRC  DT = Frame Start
	0x0460, 0x80,   // DEST DT = Frame Start
	0x0461, 0x81,   // SRC  DT = Frame End
	0x0462, 0x81,   // DEST DT = Frame End
	0x0463, 0x92,   // SRC  DT = Emb
	0x0464, 0x92,   // DEST DT = Emb

	0x0465, 0xDE,   // SRC  0b00101100, DT = 0x1E VC=3
	0x0466, 0xDE,   // DEST 0b00101100, DT = 0x1E VC=3
	0x0467, 0xC0,   // SRC  DT = Frame Start
	0x0468, 0xC0,   // DEST DT = Frame Start
	0x0469, 0xC1,   // SRC  DT = Frame End
	0x046a, 0xC1,   // DEST DT = Frame End
	0x046b, 0xD2,   // SRC  DT = Emb
	0x046c, 0xD2,   // DEST DT = Emb
};

uint32_t max96712_mirror_flip_4vc_pipe0_raw12_setting[] = {
	// Pipe 0 map add vc 1/2/3
	0x090B, 0xFF,   // Enable 8 Mappings
	0x090C, 0xFF,   // Enable 8 Mappings
	0x092E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x092F, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x0401, 0x0F,   // Enable vc0~3 override pack

	0x0915, 0x6C,   // SRC  0b00101100, DT = 0x2C VC=1
	0x0916, 0x6C,   // DEST 0b00101100, DT = 0x2C VC=1
	0x0917, 0x40,   // SRC  DT = Frame Start
	0x0918, 0x40,   // DEST DT = Frame Start
	0x0919, 0x41,   // SRC  DT = Frame End
	0x091a, 0x41,   // DEST DT = Frame End
	0x091b, 0x52,   // SRC  DT = Emb
	0x091c, 0x52,   // DEST DT = Emb

	0x091d, 0xAC,   // SRC  0b00101100, DT = 0x2C VC=2
	0x091e, 0xAC,   // DEST 0b00101100, DT = 0x2C VC=2
	0x091f, 0x80,   // SRC  DT = Frame Start
	0x0922, 0x80,   // DEST DT = Frame Start
	0x0921, 0x81,   // SRC  DT = Frame End
	0x0922, 0x81,   // DEST DT = Frame End
	0x0923, 0x92,   // SRC  DT = Emb
	0x0924, 0x92,   // DEST DT = Emb

	0x0925, 0xEC,   // SRC  0b00101100, DT = 0x2C VC=3
	0x0926, 0xEC,   // DEST 0b00101100, DT = 0x2C VC=3
	0x0927, 0xC0,   // SRC  DT = Frame Start
	0x0928, 0xC0,   // DEST DT = Frame Start
	0x0929, 0xC1,   // SRC  DT = Frame End
	0x092a, 0xC1,   // DEST DT = Frame End
	0x092b, 0xD2,   // SRC  DT = Emb
	0x092c, 0xD2,   // DEST DT = Emb
};

uint32_t max96712_mirror_flip_4vc_pipe0_yuv422_setting[] = {
	// Pipe 0 map add vc 1/2/3
	0x090B, 0xFF,   // Enable 8 Mappings
	0x090C, 0xFF,   // Enable 8 Mappings
	0x092E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x092F, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x0401, 0x0F,   // Enable vc0~3 override pack

	0x0915, 0x5E,   // SRC  0b00101100, DT = 0x1E VC=1
	0x0916, 0x5E,   // DEST 0b00101100, DT = 0x1E VC=1
	0x0917, 0x40,   // SRC  DT = Frame Start
	0x0918, 0x40,   // DEST DT = Frame Start
	0x0919, 0x41,   // SRC  DT = Frame End
	0x091a, 0x41,   // DEST DT = Frame End
	0x091b, 0x52,   // SRC  DT = Emb
	0x091c, 0x52,   // DEST DT = Emb

	0x091d, 0x9E,   // SRC  0b00101100, DT = 0x1E VC=2
	0x091e, 0x9E,   // DEST 0b00101100, DT = 0x1E VC=2
	0x091f, 0x80,   // SRC  DT = Frame Start
	0x0922, 0x80,   // DEST DT = Frame Start
	0x0921, 0x81,   // SRC  DT = Frame End
	0x0922, 0x81,   // DEST DT = Frame End
	0x0923, 0x92,   // SRC  DT = Emb
	0x0924, 0x92,   // DEST DT = Emb

	0x0925, 0xDE,   // SRC  0b00101100, DT = 0x1E VC=3
	0x0926, 0xDE,   // DEST 0b00101100, DT = 0x1E VC=3
	0x0927, 0xC0,   // SRC  DT = Frame Start
	0x0928, 0xC0,   // DEST DT = Frame Start
	0x0929, 0xC1,   // SRC  DT = Frame End
	0x092a, 0xC1,   // DEST DT = Frame End
	0x092b, 0xD2,   // SRC  DT = Emb
	0x092c, 0xD2,   // DEST DT = Emb
};

/* NOTE: When modifying 4vc setting, mirror&flip setting should also be modified */
uint32_t max96712_full_4vc_pipe0_raw12_setting[] = {
	// Pipe 0 map add vc 1/2/3
	0x090B, 0xFF,   // Enable 8 Mappings
	0x090C, 0xFF,   // Enable 8 Mappings
	0x092D, 0x55,
	0x092E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x092F, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x0401, 0x0F,   // Enable vc0~3 override pack

	0x090D, 0x2C,    // src vc && datatype, vc = 0, RAW12
	0x090E, 0x2C,    // dst vc && datatype, vc = 0, RAW12
	0x090F, 0x00,    // src frame start
	0x0910, 0x00,    // dst frame start
	0x0911, 0x01,    // src frame end
	0x0912, 0x01,    // dst frame end
	0x0913, 0x12,    // src embeded
	0x0914, 0x12,    // dst embeded

	0x0915, 0x6C,   // SRC  0b00101100, DT = 0x2C VC=1
	0x0916, 0x6C,   // DEST 0b00101100, DT = 0x2C VC=1
	0x0917, 0x40,   // SRC  DT = Frame Start
	0x0918, 0x40,   // DEST DT = Frame Start
	0x0919, 0x41,   // SRC  DT = Frame End
	0x091a, 0x41,   // DEST DT = Frame End
	0x091b, 0x52,   // SRC  DT = Emb
	0x091c, 0x52,   // DEST DT = Emb

	0x091d, 0xAC,   // SRC  0b00101100, DT = 0x2C VC=2
	0x091e, 0xAC,   // DEST 0b00101100, DT = 0x2C VC=2
	0x091f, 0x80,   // SRC  DT = Frame Start
	0x0922, 0x80,   // DEST DT = Frame Start
	0x0921, 0x81,   // SRC  DT = Frame End
	0x0922, 0x81,   // DEST DT = Frame End
	0x0923, 0x92,   // SRC  DT = Emb
	0x0924, 0x92,   // DEST DT = Emb

	0x0925, 0xEC,   // SRC  0b00101100, DT = 0x2C VC=3
	0x0926, 0xEC,   // DEST 0b00101100, DT = 0x2C VC=3
	0x0927, 0xC0,   // SRC  DT = Frame Start
	0x0928, 0xC0,   // DEST DT = Frame Start
	0x0929, 0xC1,   // SRC  DT = Frame End
	0x092a, 0xC1,   // DEST DT = Frame End
	0x092b, 0xD2,   // SRC  DT = Emb
	0x092c, 0xD2,   // DEST DT = Emb
};
/* NOTE: When modifying 4vc setting, mirror&flip setting should also be modified */
uint32_t max96712_full_4vc_pipe0_yuv422_setting[] = {
	// Pipe 0 map add vc 1/2/3
	0x090B, 0xFF,   // Enable 8 Mappings
	0x090C, 0xFF,   // Enable 8 Mappings
	0x092D, 0x55,
	0x092E, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x092F, 0x55,   // Destionation Controller = Controller 1. Controller 1 sends data to MIPI Port A
	0x0401, 0x0F,   // Enable vc0~3 override pack

	0x090D, 0x1E,    // src vc && datatype, vc = 0, YUV index 13
	0x090E, 0x1E,    // dst vc && datatype, vc = 0, YUV
	0x090F, 0x00,    // src frame start
	0x0910, 0x00,    // dst frame start
	0x0911, 0x01,    // src frame end
	0x0912, 0x01,    // dst frame end
	0x0913, 0x12,    // src embeded
	0x0914, 0x12,    // dst embeded

	0x0915, 0x5E,   // SRC  0b00101100, DT = 0x1E VC=1 index 29
	0x0916, 0x5E,   // DEST 0b00101100, DT = 0x1E VC=1
	0x0917, 0x40,   // SRC  DT = Frame Start
	0x0918, 0x40,   // DEST DT = Frame Start
	0x0919, 0x41,   // SRC  DT = Frame End
	0x091a, 0x41,   // DEST DT = Frame End
	0x091b, 0x52,   // SRC  DT = Emb
	0x091c, 0x52,   // DEST DT = Emb

	0x091d, 0x9E,   // SRC  0b00101100, DT = 0x1E VC=2
	0x091e, 0x9E,   // DEST 0b00101100, DT = 0x1E VC=2
	0x091f, 0x80,   // SRC  DT = Frame Start
	0x0922, 0x80,   // DEST DT = Frame Start
	0x0921, 0x81,   // SRC  DT = Frame End
	0x0922, 0x81,   // DEST DT = Frame End
	0x0923, 0x92,   // SRC  DT = Emb
	0x0924, 0x92,   // DEST DT = Emb

	0x0925, 0xDE,   // SRC  0b00101100, DT = 0x1E VC=3
	0x0926, 0xDE,   // DEST 0b00101100, DT = 0x1E VC=3
	0x0927, 0xC0,   // SRC  DT = Frame Start
	0x0928, 0xC0,   // DEST DT = Frame Start
	0x0929, 0xC1,   // SRC  DT = Frame End
	0x092a, 0xC1,   // DEST DT = Frame End
	0x092b, 0xD2,   // SRC  DT = Emb
	0x092c, 0xD2,   // DEST DT = Emb
};

uint32_t max96712_flip_pipeyz_setting[][2] = {
	{ 0x00F0, 0x21, },
	{ 0x00F0, 0x65, },
	{ 0x00F0, 0xA9, },
	{ 0x00F0, 0xED, },
};

/**
 * @NO{S10E02C05}
 * @ASIL{B}
 * @brief max serdes reg read and check
 *
 * @param[in] bus: i2c bus number
 * @param[in] addr: i2c dev addr
 * @param[in] reg: i2c reg addr to check
 * @param[in] check_mask: reg value mask to check
 * @param[in] check_val: reg value to check
 * @param[in] err_print: 0-no print, 1-print warn, 2-print err
 *
 * @return 0:Success, <0:Failure
 */
static int32_t max_read_reg_check(uint32_t bus, uint32_t addr, int32_t reg, int32_t check_mask, int32_t check_val, int32_t err_print)
{
	int32_t ret = RET_OK, get;

	get = camera_i2c_read_reg16_data8(bus, addr, reg);
	if (get >= 0) {
		if ((get & check_mask) != check_val)
			ret = -RET_ERROR;
	} else {
		ret = get;
	}
	if (ret < 0) {
		if (err_print > 1)
			cam_err("max reg %d@0x%02x 0x%04x=0x%02x & 0x%02x != 0x%02x ret %d\n",
				bus, addr, reg, get, check_mask, check_val, ret);
		else if (err_print > 0)
			cam_warn("max reg %d@0x%02x 0x%04x=0x%02x & 0x%02x != 0x%02x ret %d\n",
				bus, addr, reg, get, check_mask, check_val, ret);
	}

	return ret;
}

static int32_t serial_is_max9295e_check(sensor_info_t *sensor_info)
{
	return (max_read_reg_check(sensor_info->bus_num, sensor_info->serial_addr,
		MAXSERIAL_DEV_ID_REG, 0xFF, MAX9295E_DEV_ID, 0) == 0) ? 1 : 0;
}


static int32_t sensor_config_index_bit_valid(sensor_info_t *sensor_info)
{
	return RET_OK;
}

static int32_t sensor_config_mirror_flip_dual_setting(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, i;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;
	int32_t datatype;
	const char *dt_desp = "not support";
	int32_t src_vc = 0, dst_vc = 0, vc_num = 0;
	int32_t pipe_src = 0, pipe_dst = 0;
	uint32_t vc_filter = 0, src_map_en = 0;
	char src_vc_map[10];
	char dst_vc_map[10];

	if (deserial_if != NULL) {
		if (strcmp(deserial_if->deserial_name, "max9296") == 0) {
			if (sensor_info->serial_addr != INVALID_DEV_ADDR) {
				/* max9296 support dual mode */
				if (serial_is_max9295e_check(sensor_info) == 0) {
					cam_warn("mirror flip setting but not max9295e\n");
				}
				cam_info("mirror flip setting as PortA-PipeY PortB-PipeZ\n");
				pdata = max9295e_mirror_flip_dual_setting;
				setting_size = sizeof(max9295e_mirror_flip_dual_setting)/sizeof(uint32_t)/2;
				ret = camera_reg_i2c_write_array(sensor_info->bus_num, sensor_info->serial_addr,
						REG16_VAL8, setting_size, pdata);
				if (ret < 0) {
					cam_err("mirror flip dual ser setting fail\n");
					return -RET_ERROR;
				}
			}
			pdata = max9296a_mirror_flip_dual_setting;
			setting_size = sizeof(max9296a_mirror_flip_dual_setting)/sizeof(uint32_t)/2;
		} else if ((strcmp(deserial_if->deserial_name, "max96718") == 0) ||
				(strcmp(deserial_if->deserial_name, "max96792") == 0)) {
			if (deserial_if->deserial_attr & DES_ATTR_TUNNEL_ENABLE) {
				pdata = max96718_mirror_flip_tunnel_pipe_setting;
				setting_size = sizeof(max96718_mirror_flip_tunnel_pipe_setting)/sizeof(uint32_t)/2;
				cam_info("mirror flip setting as tunnel with PipeYZ\n");
			} else {
				/* max96718/max96792 not support dual mode: as 4VC in pipeY */
				datatype = vin_sensor_emode_parse(sensor_info, 'D');
				switch (datatype) {
					case EMODE_RAW12:
						dt_desp = "raw12";
						pdata = max96718_mirror_flip_4vc_pipey_raw12_setting;
						setting_size = sizeof(max96718_mirror_flip_4vc_pipey_raw12_setting)/sizeof(uint32_t)/2;
						break;
					case EMODE_YUV422:
						dt_desp = "yuv422";
						pdata = max96718_mirror_flip_4vc_pipey_yuv422_setting;
						setting_size = sizeof(max96718_mirror_flip_4vc_pipey_yuv422_setting)/sizeof(uint32_t)/2;
						break;
					default:
						cam_err("mirror flip setting D%d %s\n", datatype, dt_desp);
						return -1;
				}
				cam_info("mirror flip setting as 4 VC %s in PipeY\n", dt_desp);
			}
		} else if ((strcmp(deserial_if->deserial_name, "max96712") == 0) ||
			(strcmp(deserial_if->deserial_name, "max96722") == 0) ||
			(strcmp(deserial_if->deserial_name, "max96724") == 0)) {
			/* max96712/max96722/max96724 not support dual mode: as 4VC in pipe0 */
			datatype = vin_sensor_emode_parse(sensor_info, 'D');
			switch (datatype) {
				case EMODE_RAW12:
					dt_desp = "raw12";
					pdata = max96712_full_4vc_pipe0_raw12_setting;
					setting_size = sizeof(max96712_full_4vc_pipe0_raw12_setting)/sizeof(uint32_t)/2;
					break;
				case EMODE_YUV422:
					dt_desp = "yuv422";
					pdata = max96712_full_4vc_pipe0_yuv422_setting;
					setting_size = sizeof(max96712_full_4vc_pipe0_yuv422_setting)/sizeof(uint32_t)/2;
					break;
				default:
					cam_err("mirror flip setting D%d %s\n", datatype, dt_desp);
					return -1;
			}
			ret = camera_sensor_param_parse(sensor_info, "sensor_debug/vc_num", ISINT, &vc_num);
			if (ret == 0 && vc_num !=0) {

				ret = camera_sensor_param_parse(sensor_info, "sensor_debug/src_vc_map", ISSTRING, src_vc_map);
				if (ret == 0) {
					src_vc = (int32_t)strtol(src_vc_map, NULL, 0);
				}
				ret = camera_sensor_param_parse(sensor_info, "sensor_debug/dst_vc_map", ISSTRING, dst_vc_map);
				if (ret == 0) {
					dst_vc = (int32_t)strtol(dst_vc_map, NULL, 0);
				}

				if ((src_vc != 0) && (dst_vc != 0)) {
					for (i = 0; i < vc_num; i++) {
						/* NOTE: table index is the precedence relationship in the setting array */
						pipe_src = (src_vc >> (i * 4)) & 0xF;
						pipe_dst = (dst_vc >> (i * 4)) & 0xF;
						pdata[13 + 16 * i] = (pdata[13 + 16 * i] & (~0xC0)) | (pipe_src << 6);
						pdata[15 + 16 * i] = (pdata[15 + 16 * i] & (~0xC0)) | (pipe_dst << 6);

						pdata[17 + 16 * i] = (pdata[17 + 16 * i] & (~0xC0)) | (pipe_src << 6);
						pdata[19 + 16 * i] = (pdata[19 + 16 * i] & (~0xC0)) | (pipe_dst << 6);

						pdata[21 + 16 * i] = (pdata[21 + 16 * i] & (~0xC0)) | (pipe_src << 6);
						pdata[23 + 16 * i] = (pdata[23 + 16 * i] & (~0xC0)) | (pipe_dst << 6);

						pdata[25 + 16 * i] = (pdata[25 + 16 * i] & (~0xC0)) | (pipe_src << 6);
						pdata[27 + 16 * i] = (pdata[27 + 16 * i] & (~0xC0)) | (pipe_dst << 6);

						vc_filter |= BIT(pipe_src);
						src_map_en |= 0xF << (i * 4);
					}
					pdata[1] = src_map_en & 0xFF;
					pdata[3] = (src_map_en >> 8) & 0xFF;
					pdata[11] = vc_filter;
				}
				cam_info("Pipe0 setting as %d VC src 0x%x map to dst 0x%x \n", vc_num, src_vc, dst_vc);
			}
			cam_info("mirror flip setting as 4 VC %s in Pipe0\n", dt_desp);
		}
		if (deserial_if->deserial_addr != INVALID_DEV_ADDR) {
			ret = camera_reg_i2c_write_array(sensor_info->bus_num, deserial_if->deserial_addr,
					REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				cam_err("mirror flip dual des setting fail\n");
				return -RET_ERROR;
			}
		}
	}

	return ret;
}

static int32_t sensor_config_mirror_porta_setting(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;

	if (SENSOR_CONFIG_ISEN(sensor_info, FLIP)) {
		ret = sensor_config_mirror_flip_dual_setting(sensor_info);
	} else if ((deserial_if != NULL) && (sensor_info->serial_addr != INVALID_DEV_ADDR)) {
		if (serial_is_max9295e_check(sensor_info) == 0) {
			cam_warn("mirror setting but not max9295e\n");
		}
		cam_info("mirror setting as PortA-PipeZ\n");
		pdata = max9295e_mirror_porta_setting;
		setting_size = sizeof(max9295e_mirror_porta_setting)/sizeof(uint32_t)/2;
		ret = camera_reg_i2c_write_array(sensor_info->bus_num, sensor_info->serial_addr,
			REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			cam_err("mirror porta setting fail\n");
			return -RET_ERROR;
		}
	}

	return ret;
}

static int32_t sensor_config_flip_split_setting(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;

	if (SENSOR_CONFIG_ISEN(sensor_info, MIRROR)) {
		; /* do nothing */
	} else if (deserial_if != NULL) {
		if ((sensor_info->serial_addr != INVALID_DEV_ADDR) &&
			(serial_is_max9295e_check(sensor_info) == 0)) {
			cam_warn("flip setting but not max9295e\n");
		}
		if ((strcmp(deserial_if->deserial_name, "max9296") == 0) ||
			(strcmp(deserial_if->deserial_name, "max96718") == 0)) {
			/* max9296/max96718 support splitter mode */
			cam_info("flip setting as PortA-PipeY(GMSL-A,z) PortB-PipeZ(GMSL-B,z)\n");
			pdata = max9295e_flip_split_setting;
			setting_size = sizeof(max9295e_flip_split_setting)/sizeof(uint32_t)/2;
		} else if ((strcmp(deserial_if->deserial_name, "max96712") == 0) ||
			(strcmp(deserial_if->deserial_name, "max96722") == 0) ||
			(strcmp(deserial_if->deserial_name, "max96724") == 0)) {
			/* max96718/max96722/max96724 not support splitter mode */
			cam_info("flip setting as PortA-PipeY PortB-PipeZ Link%d\n", sensor_info->deserial_port);
			if ((deserial_if->deserial_addr != INVALID_DEV_ADDR) &&
				 ((sensor_info->serial_addr != INVALID_DEV_ADDR) || ((sensor_info->isp_addr != 0U) && (sensor_info->isp_addr != INVALID_DEV_ADDR)))) {
				pdata = max96712_flip_pipeyz_setting[sensor_info->deserial_port];
					setting_size = sizeof(max96712_flip_pipeyz_setting[0])/sizeof(uint32_t)/2;
					ret = camera_reg_i2c_write_array(deserial_if->bus_num, deserial_if->deserial_addr,
								REG16_VAL8, setting_size, pdata);
					if (ret < 0) {
						cam_err("flip split setting des fail\n");
						return -RET_ERROR;
					}
			}
			pdata = max9295e_flip_pipeyz_setting;
			setting_size = sizeof(max9295e_flip_pipeyz_setting)/sizeof(uint32_t)/2;
		}
		if (sensor_info->serial_addr != INVALID_DEV_ADDR) {
			ret = camera_reg_i2c_write_array(sensor_info->bus_num, sensor_info->serial_addr,
					REG16_VAL8, setting_size, pdata);
			if (ret < 0) {
				cam_err("flip split setting fail\n");
				return -RET_ERROR;
			}
		}
	}

	return ret;
}

static int32_t max9295e_config_default_portb_fix(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	int32_t setting_size = 0;
	uint32_t *pdata = NULL;

	if (SENSOR_CONFIG_ISEN(sensor_info, MIRROR | FLIP)) {
		return ret;
	}

	if ((deserial_if != NULL) && (sensor_info->serial_addr != INVALID_DEV_ADDR)) {
		if (serial_is_max9295e_check(sensor_info) == 0) {
			return ret;
		}
		cam_info("max9295e setting as PortB enable\n");
		pdata = max9295e_default_portb_setting;
		setting_size = sizeof(max9295e_default_portb_setting)/sizeof(uint32_t)/2;
		ret = camera_reg_i2c_write_array(sensor_info->bus_num, sensor_info->serial_addr,
			REG16_VAL8, setting_size, pdata);
		if (ret < 0) {
			cam_err("max9295e setting portb fail\n");
			return -RET_ERROR;
		}
	}

	return ret;
}

static int32_t sensor_func(sensor_info_t *sensor_info, const char *func)
{
	vin_dbg("port%d: %s -- %s --\n",
		sensor_info->port, sensor_info->sensor_name, func);
	return RET_OK;
}

static void sensor_common_data_init(sensor_info_t *sensor_info,
		sensor_turning_data_t *turning_data)
{
	turning_data->bus_num = sensor_info->bus_num;
	turning_data->bus_type = sensor_info->bus_type;
	turning_data->port = sensor_info->port;
	turning_data->reg_width = sensor_info->reg_width;
	turning_data->mode = sensor_info->sensor_mode;
	turning_data->sensor_addr = sensor_info->sensor_addr;
	turning_data->sensor_data.fps = sensor_info->fps;
	strncpy(turning_data->sensor_name, sensor_info->sensor_name,
		sizeof(turning_data->sensor_name)-1);
	return;
}

static int32_t sensor_param_init(sensor_info_t *sensor_info,
			sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK, enable = 0, val, v2, v3, dt;
	int32_t param_index = (sensor_info->format >> 16) & 0xFF;

	switch(param_index) {
#ifdef RLC_SERDES_SUPPORT
	case 6:
		// ovx8d
		turning_data->sensor_data.HMAX = 3952;
		turning_data->sensor_data.VMAX = 1290;

		turning_data->sensor_data.active_width = 3840;
		turning_data->sensor_data.active_height = 2160;
		turning_data->sensor_data.lines_per_second = 25809;
		turning_data->sensor_data.gain_max = 8388608;
		turning_data->sensor_data.analog_gain_max = 8388608;
		turning_data->sensor_data.digital_gain_max = 8388608;
		turning_data->sensor_data.exposure_time_min = 1;
		turning_data->sensor_data.exposure_time_max = 1257;
		turning_data->sensor_data.exposure_time_long_max = 1257;
		turning_data->sensor_data.turning_type = 6;
		turning_data->sensor_data.conversion = 1;
		turning_data->sensor_data.exposure_max_bit_width = 24;
		break;
#endif
	case 5:
		// ovx8d Nframe
		turning_data->sensor_data.HMAX = 3856;
		turning_data->sensor_data.VMAX = 2400;

		turning_data->sensor_data.active_width = 3840;
		turning_data->sensor_data.active_height = 2160;
		turning_data->sensor_data.lines_per_second = 36339;
		turning_data->sensor_data.gain_max = 8388608;
		turning_data->sensor_data.analog_gain_max = 8388608;
		turning_data->sensor_data.digital_gain_max = 8388608;
		turning_data->sensor_data.exposure_time_min = 1;
		turning_data->sensor_data.exposure_time_max = 2392;
		turning_data->sensor_data.exposure_time_long_max = 2392;
		turning_data->sensor_data.turning_type = 6;
		turning_data->sensor_data.conversion = 1;
		turning_data->sensor_data.exposure_max_bit_width = 24;
		break;
	case 4:
		// imx623
		turning_data->sensor_data.HMAX = 2400;
		turning_data->sensor_data.VMAX = 1750;

		turning_data->sensor_data.active_width = 1920;
		turning_data->sensor_data.active_height = 1536;
		turning_data->sensor_data.lines_per_second = 52500;
		turning_data->sensor_data.gain_max = 0;
		turning_data->sensor_data.analog_gain_max = 1310720;
		turning_data->sensor_data.digital_gain_max = 2088960;
		turning_data->sensor_data.exposure_time_min = 1;
		turning_data->sensor_data.exposure_time_max = 1742;
		turning_data->sensor_data.exposure_time_long_max = 0;
		turning_data->sensor_data.turning_type = 6;
		turning_data->sensor_data.conversion = 1;
		turning_data->sensor_data.exposure_max_bit_width = 24;
		turning_data->sensor_awb.rb_prec = 8;
		break;
	case 3:
		// imx728
		turning_data->sensor_data.HMAX = 3856;
		turning_data->sensor_data.VMAX = 2400;

		turning_data->sensor_data.active_width = 3840;
		turning_data->sensor_data.active_height = 2160;
		turning_data->sensor_data.lines_per_second = 96000;
		turning_data->sensor_data.gain_max = 0;
		turning_data->sensor_data.analog_gain_max = 2064384;
		turning_data->sensor_data.digital_gain_max = 2064384;
		turning_data->sensor_data.exposure_time_min = 1;
		turning_data->sensor_data.exposure_time_max = 2392;
		turning_data->sensor_data.exposure_time_long_max = 2392;
		turning_data->sensor_data.turning_type = 6;
		turning_data->sensor_data.conversion = 1;
		turning_data->sensor_data.exposure_max_bit_width = 24;
		turning_data->sensor_awb.rb_prec = 8;
		break;
	case 2:
		turning_data->sensor_data.HMAX = 2134;
		turning_data->sensor_data.VMAX = 1265;

		turning_data->sensor_data.active_width = 3840;
		turning_data->sensor_data.active_height = 2160;
		turning_data->sensor_data.lines_per_second = 37956;
		turning_data->sensor_data.gain_max = 8388608;
		turning_data->sensor_data.analog_gain_max = 8388608;
		turning_data->sensor_data.digital_gain_max = 8388608;
		turning_data->sensor_data.exposure_time_min = 2;
		turning_data->sensor_data.exposure_time_max = 1252;
		turning_data->sensor_data.exposure_time_long_max = 1252;
		turning_data->sensor_data.turning_type = 6;
		turning_data->sensor_data.conversion = 1;
		turning_data->sensor_data.exposure_max_bit_width = 24;
		break;
	case 1:
		turning_data->sensor_data.VMAX = 0x8560;
		turning_data->sensor_data.HMAX = 0xb680;

		turning_data->sensor_data.gain_max = 255 * 8192;
		turning_data->sensor_data.analog_gain_max = 255 * 8192;
		turning_data->sensor_data.digital_gain_max = 255 * 8192;
		turning_data->sensor_data.exposure_time_min = 1;
		turning_data->sensor_data.exposure_time_max = 10000;
		turning_data->sensor_data.exposure_time_long_max = 10000;
		turning_data->sensor_data.lines_per_second = 1141;  // 156M / 4440
		turning_data->sensor_data.turning_type = 6;   // gain calc
		turning_data->sensor_data.conversion = 1;
		break;
	case 0:
	default:
		turning_data->sensor_data.VMAX = 0x4752;
		turning_data->sensor_data.HMAX = 0x2c80;

		turning_data->sensor_data.gain_max = 255 * 8192;
		turning_data->sensor_data.analog_gain_max = 255 * 8192;
		turning_data->sensor_data.digital_gain_max = 255 * 8192;
		turning_data->sensor_data.exposure_time_min = 1;
		turning_data->sensor_data.exposure_time_max = 10000;
		turning_data->sensor_data.exposure_time_long_max = 10000;
		turning_data->sensor_data.lines_per_second = 1141;  // 156M / 4440
		turning_data->sensor_data.turning_type = 6;   // gain calc
		turning_data->sensor_data.conversion = 1;
		break;
	}
	if (sensor_info->sensor_clk) {
		turning_data->sensor_data.lines_per_second = sensor_info->sensor_clk;  // 156M / 4440
	}

	if (sensor_info->format != 0) {
		sensor_data_bayer_fill(&turning_data->sensor_data, sensor_info->format & 0xFF,
				(sensor_info->format >> 8) & 0xF, (sensor_info->format >> 12) & 0xF);
		sensor_data_bits_fill(&turning_data->sensor_data, (sensor_info->format >> 24) & 0xFF);
	} else {
		dt = vin_sensor_emode_parse(sensor_info, 'D');
		if (dt < 0)
			dt = 12;
		else  if (dt == EMODE_YUV422)
			dt = 16;
		sensor_data_bayer_fill(&turning_data->sensor_data, dt, 0, 0);
		if (SENSOR_CONFIG_ISEN(sensor_info, PWL_24BIT))
			sensor_data_bits_fill(&turning_data->sensor_data, 24);
		else
			sensor_data_bits_fill(&turning_data->sensor_data, 0);
	}

	/* parse from json if enable */
	ret = sensor_param_parse(sensor_info, "tuning_data/enable", ISINT, &enable);
	if ((ret == 0) && (enable > 0)) {
		ret = sensor_param_parse(sensor_info, "tuning_data/VMAX", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.VMAX = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/HMAX", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.HMAX = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/gain_max", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.gain_max = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/analog_gain_max", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.analog_gain_max = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/digital_gain_max", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.digital_gain_max = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/exposure_time_min", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.exposure_time_min = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/exposure_time_max", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.exposure_time_max = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/exposure_time_long_max", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.exposure_time_long_max = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/lines_per_second", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.lines_per_second = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/turning_type", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.turning_type = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/conversion", ISINT, &val);
		if (ret == 0) turning_data->sensor_data.conversion = val;
		ret = sensor_param_parse(sensor_info, "tuning_data/data_width", ISINT, &val);
		ret |= sensor_param_parse(sensor_info, "tuning_data/bayer_start", ISINT, &v2);
		ret |= sensor_param_parse(sensor_info, "tuning_data/bayer_pattern", ISINT, &v3);
		if (ret == 0)
			sensor_data_bayer_fill(&turning_data->sensor_data, val, v2, v3);
		ret = sensor_param_parse(sensor_info, "tuning_data/exposure_max_bit_width", ISINT, &val);
		if (ret == 0)
			sensor_data_bits_fill(&turning_data->sensor_data, val);
	}

	turning_data->sensor_data.active_width = sensor_info->width;
	turning_data->sensor_data.active_height = sensor_info->height;

	vin_dbg("%s %dx%d vmax:%d hmax:%d l:%d x:%d"
#ifndef COMP_XJ3_CAM
		" b:%d o:%d p:%d"
#endif
		"\n", __func__,
		turning_data->sensor_data.active_width, turning_data->sensor_data.active_height,
		turning_data->sensor_data.VMAX, turning_data->sensor_data.HMAX,
		turning_data->sensor_data.lines_per_second, param_index
#ifndef COMP_XJ3_CAM
		, turning_data->sensor_data.data_width,
		turning_data->sensor_data.bayer_start, turning_data->sensor_data.bayer_pattern
#endif
		);

	return ret;
}

static int32_t sensor_stream_control_set(sensor_turning_data_t *turning_data)
{
	int32_t ret = RET_OK;

	memset(&turning_data->stream_ctrl, 0, sizeof(turning_data->stream_ctrl));

	return ret;
}

static int32_t sensor_tuning_data_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	sensor_turning_data_t turning_data;

	memset(&turning_data, 0, sizeof(sensor_turning_data_t));
	sensor_common_data_init(sensor_info, &turning_data);
	sensor_param_init(sensor_info, &turning_data);

	turning_data.normal.param_hold = 0;
	turning_data.normal.param_hold_length = 0;
	turning_data.normal.s_line = 0;
	turning_data.normal.s_line_length = 0;

	sensor_stream_control_set(&turning_data);

	ret = vin_sensor_tuning_init(sensor_info, &turning_data); /* PRQA S 4513 */
	if (ret < 0) {
		vin_err("[%s: %d]: sensor_%d ioctl fail %d\n", __func__, __LINE__, sensor_info->dev_port, ret);
		return -RET_ERROR;
	}
	return ret;
}

static int32_t sensor_calib_data_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;

	sensor_func(sensor_info, __func__);
	switch (sensor_info->sensor_mode) {
		case NORMAL_M:
		case PWL_M:
		case DOL2_M:
		case DOL3_M:
		case DOL4_M:
			ret = sensor_tuning_data_init(sensor_info);
			break;
		default:
			vin_err("dummystd not support sensor_mode %d\n", sensor_info->sensor_mode);
			ret = -RET_ERROR;
			break;
	}

	return ret;
}

static int32_t max96714_remote_control_disable(deserial_info_t *deserial_if)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;

	val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, 0x1U);
	val |= 0x10U;
	ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, 0x1U, val);
	if (ret < 0)
		vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus, slave_addr,
			0x1U, val);
	return ret;
}

static int32_t max96718_remote_control_disable(deserial_info_t *deserial_if, uint32_t remote_mask)
{
	int32_t ret = RET_OK;
	uint8_t val = 0;
	uint32_t bus = deserial_if->bus_num;
	uint8_t slave_addr = deserial_if->deserial_addr;


	if ((BIT(0) & remote_mask)) {	//LinkA remote disable
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, 0x1U);
		val |= 0x10U;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, 0x1U, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus, slave_addr,
				0x1U, val);
			return ret;
		}

	}

	if ((BIT(1) & remote_mask)) {	//LinkB remote disable
		val = hb_vin_i2c_read_reg16_data8(bus, slave_addr, 0x3U);
		val |= 0x1U;
		ret = hb_vin_i2c_write_reg16_data8(bus, slave_addr, 0x3U, val);
		if (ret < 0) {
			vin_err("write %d@0x%x reg 0x%x val 0x%x fail\n", bus, slave_addr,
				0x3U, val);
			return ret;
		}
	}

	return ret;
}

static int32_t sensor_init(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK, addr_back = 0;
	int32_t lock_timeout;
	maxdes_ops_t *maxops;
	deserial_pipe_info_t epipe_info;
	deserial_info_t *deserial_if = sensor_info->deserial_info;
	uint32_t enable_mask = 0, remote_mask = 0, i;

	sensor_func(sensor_info, __func__);
	vin_info("%s: i2c%d: serial 0x%02x extra_mode %d\n", __func__,
		sensor_info->bus_num, sensor_info->serial_addr,
		sensor_info->extra_mode);
	vin_dbg("%s %s: %dx%d@%dfps 0x%02x\n", __func__,
		sensor_info->sensor_name, sensor_info->height,
		sensor_info->width, sensor_info->fps,
		sensor_info->format);

	if (deserial_if != NULL) {
		if  (sensor_info->serial_addr != INVALID_DEV_ADDR) {
			/* reset hw serial addr by isp_addr config ? */
			if ((sensor_info->isp_addr != 0U) && (sensor_info->isp_addr != INVALID_DEV_ADDR)) {
				addr_back = emode_data_common.serial_addr;
				emode_data_common.serial_addr = sensor_info->isp_addr;
			}
			// serial init setting,i2cmap,
			ret = max_serial_init(sensor_info);
			if (addr_back != 0)
				emode_data_common.serial_addr = addr_back;
			if (ret < 0) {
				vin_err("max serial init fail\n");
				return -1;
			}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIE	//TODO: Adapt Matrix 6p/m same logic
		} else if ((SENSOR_CONFIG_ISEN(sensor_info, MIRROR) && SENSOR_CONFIG_ISEN(sensor_info, FLIP)) ||
			((!SENSOR_CONFIG_ISEN(sensor_info, MIRROR | FLIP)) && (strcmp(deserial_if->deserial_name, "max96792") != 0)) ||
			((sensor_info->isp_addr != 0U) && (sensor_info->isp_addr != INVALID_DEV_ADDR) && (strcmp(deserial_if->deserial_name, "max96792") == 0))) {
#else
		} else if ((sensor_info->isp_addr != 0U) && (sensor_info->isp_addr != INVALID_DEV_ADDR)) {
#endif
			(void)memset((void *)&epipe_info, 0, sizeof(epipe_info));
			maxops = DESERIAL_MAXOPS(deserial_if);

			if (maxops->get_pipe_info)
				(void)maxops->get_pipe_info(deserial_if, &epipe_info);
			lock_timeout = epipe_info.pipe_num * 200 - 100;

			ret = hb_vin_i2c_try_lock(deserial_if->bus_num, lock_timeout);
			if (ret < 0)
				return -1;

			ret = camera_deserial_param_parse(deserial_if, "deserial_debug/remote_mask", ISINT, &remote_mask);
			if (ret == 0) {
				for (i = 0; i < 4; i++) {
					if (!(BIT(i) & remote_mask)) {
						enable_mask |= REMTCH_MASK(i);
					}
				}
				if (maxops->remote_control != NULL) {
					ret = maxops->remote_control(deserial_if, enable_mask);
					if (ret < 0) {
						vin_err("deserial%d %s remount control channel set 0x%x fail\n",
							deserial_if->index, deserial_if->deserial_name, enable_mask);
						hb_vin_i2c_unlock(deserial_if->bus_num);
						return ret;
					}
				} else if ((strcmp(deserial_if->deserial_name, "max96714") == 0)) {
					ret = max96714_remote_control_disable(deserial_if);
					if (ret < 0) {
						vin_err("deserial%d %s remount control channel set 0x%x fail\n",
							deserial_if->index, deserial_if->deserial_name, enable_mask);
						hb_vin_i2c_unlock(deserial_if->bus_num);
						return ret;
					}
				} else if ((strcmp(deserial_if->deserial_name, "max96718") == 0)) {
					ret = max96718_remote_control_disable(deserial_if, remote_mask);
					if (ret < 0) {
						vin_err("deserial%d %s remount control channel set 0x%x fail\n",
							deserial_if->index, deserial_if->deserial_name, remote_mask);
						hb_vin_i2c_unlock(deserial_if->bus_num);
						return ret;
					}
				}
			}

			ret = maxops->link_enable(deserial_if, (uint8_t)(1 << sensor_info->deserial_port));
			if (ret < 0) {
				vin_err("%s link %d enable fail!\n", deserial_if->deserial_name,
					sensor_info->deserial_port);
				hb_vin_i2c_unlock(deserial_if->bus_num);
				return ret;
			}
			hb_vin_i2c_unlock(deserial_if->bus_num);
		}
	}


	ret = sensor_calib_data_init(sensor_info);
	if (ret < 0) {
		vin_err("sensor calib data init fail\n");
		return -1;
	}

	ret = sensor_config_do(sensor_info, CONFIG_INDEX_ALL, sensor_config_index_funcs);
	if (ret < 0) {
		vin_err("sensor config_index do fail\n");
		return ret;
	}

	ret = max9295e_config_default_portb_fix(sensor_info);
	if (ret < 0) {
		vin_err("sensor max9295e fix fail\n");
		return ret;
	}

	return ret;
}

static int32_t sensor_start(sensor_info_t *sensor_info)
{
	sensor_func(sensor_info, __func__);

	return 0;
}

static int32_t sensor_stop(sensor_info_t *sensor_info)
{
	sensor_func(sensor_info, __func__);

	return 0;
}

static int32_t sensor_deinit(sensor_info_t *sensor_info)
{
	int32_t ret = RET_OK;
	uint32_t gpio;

	sensor_func(sensor_info, __func__);
	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl((uint32_t)sensor_info->gpio_pin[gpio],
					sensor_info->gpio_level[gpio]);
				if(ret < 0) {
					vin_err("vin_power_ctrl fail\n");
					return -1;
				}
			}
		}
	}
	return ret;
}

static int32_t sensor_stream_off(sensor_info_t *sensor_info)
{
	sensor_func(sensor_info, __func__);
	return 0;
}

static int32_t sensor_stream_on(sensor_info_t *sensor_info)
{
	sensor_func(sensor_info, __func__);
	return 0;
}

static int32_t sensor_poweron(sensor_info_t *sensor_info)
{
	uint32_t gpio;
	int32_t ret = RET_OK;

	sensor_func(sensor_info, __func__);
	if(sensor_info->power_mode) {
		for(gpio = 0; gpio < sensor_info->gpio_num; gpio++) {
			if(sensor_info->gpio_pin[gpio] != -1) {
				ret = vin_power_ctrl((uint32_t)sensor_info->gpio_pin[gpio],
					sensor_info->gpio_level[gpio]);
				usleep(sensor_info->power_delay *1000);
				ret =  (int32_t)((uint32_t)ret | (uint32_t)vin_power_ctrl((uint32_t)sensor_info->gpio_pin[gpio],
						1-sensor_info->gpio_level[gpio]));
				if(ret < 0) {
					vin_err("vin_power_ctrl fail\n");
					return -HB_CAM_SENSOR_POWERON_FAIL;
				}
			}
		}
	}

	if (sensor_info->power_delay && sensor_info->power_mode) {
		vin_dbg("sleep %dms\n", sensor_info->power_delay);
		usleep(sensor_info->power_delay * 1000);
	}

	return ret;
}

static int32_t sensor_poweroff(sensor_info_t *sensor_info)
{
	int32_t gpio, ret = RET_OK;

	sensor_func(sensor_info, __func__);
	ret = sensor_deinit(sensor_info);
	if (ret < 0) {
		vin_err("%s %s deinit failed\n", sensor_info->sensor_name, __func__);
	}

	return ret;

}

static int32_t sensor_dynamic_switch_fps(sensor_info_t *sensor_info, uint32_t fps)
{
	sensor_func(sensor_info, __func__);
	vin_dbg("fps: %d\n", fps);
	return RET_OK;
}

static int32_t get_sensor_info(sensor_info_t *si, sensor_parameter_t *sp)
{
	sensor_func(si, __func__);

	sp->frame_length = si->width;
	sp->line_length = si->height;
	sp->width = si->width;
	sp->height = si->height;
	sp->fps = si->fps;
	sp->pclk = si->sensor_clk;
	sp->exp_num = 1;
	sp->lines_per_second = sp->line_length * sp->fps;
	strncpy(sp->version, "1.0.0", sizeof(sp->version)-1);

	return RET_OK;
}

static int32_t get_intrinsic_params(sensor_info_t *si,
		sensor_intrinsic_parameter_t *sip)
{
	int32_t ret, enable = 0, val;
	double dval;
	sensor_func(si, __func__);

	memset(sip, 0, sizeof(sensor_intrinsic_parameter_t));
	sip->major_version = 1;
	sip->minor_version = 0;
	sip->vendor_id = 0x01;
	sip->module_id = 0x01;
	sip->module_serial = 0xABCD1234;
	sip->year = 2022;
	sip->month = 7;
	sip->day = 6;
	sip->cam_type = 1;
	sip->module_falg = 1;
	sip->efl_flag = 2;
	sip->cod_flag = 3;
	sip->pp_flag = 4;
	sip->distortion_flag = 5;
	sip->image_width = si->width;
	sip->image_height = si->height;
	strncpy(sip->serial_num, "dummystd_intrinstic_test", sizeof(sip->serial_num));
	sip->pp_x = 10.0;
	sip->pp_y = 20.0;
	sip->hfov = 120.0;
	sip->k1 = 1.0;
	sip->k2 = 2.0;
	sip->k3 = 3.0;
	sip->k4 = 4.0;
	sip->k5 = 5.0;
	sip->k6 = 6.0;
	sip->k7 = 7.0;
	sip->k8 = 8.0;
	sip->k9 = 9.0;
	sip->k10 = 10.0;
	sip->k11 = 11.0;
	sip->k12 = 12.0;
	sip->k13 = 13.0;
	sip->k14 = 14.0;
	sip->p1 = 1.0;
	sip->p2 = 2.0;
	sip->k1_2 = 21.0;
	sip->k2_2 = 22.0;
	sip->k3_2 = 23.0;
	sip->k4_2 = 24.0;

	/* parse from json if enable */
	ret = sensor_param_parse(si, "iparam_data/enable", ISINT, &enable);
	if ((ret == 0) && (enable > 0)) {
		ret = sensor_param_parse(si, "iparam_data/major_version", ISINT, &val);
		if (ret == 0) sip->major_version = val;
		ret = sensor_param_parse(si, "iparam_data/minor_version", ISINT, &val);
		if (ret == 0) sip->minor_version = val;
		ret = sensor_param_parse(si, "iparam_data/vendor_id", ISINT, &val);
		if (ret == 0) sip->vendor_id = val;
		ret = sensor_param_parse(si, "iparam_data/module_id", ISINT, &val);
		if (ret == 0) sip->module_id = val;
		ret = sensor_param_parse(si, "iparam_data/module_serial", ISINT, &val);
		if (ret == 0) sip->module_serial = val;
		ret = sensor_param_parse(si, "iparam_data/year", ISINT, &val);
		if (ret == 0) sip->year = val;
		ret = sensor_param_parse(si, "iparam_data/month", ISINT, &val);
		if (ret == 0) sip->month = val;
		ret = sensor_param_parse(si, "iparam_data/day", ISINT, &val);
		if (ret == 0) sip->day = val;
		ret = sensor_param_parse(si, "iparam_data/cam_type", ISINT, &val);
		if (ret == 0) sip->cam_type = val;
		ret = sensor_param_parse(si, "iparam_data/module_flag", ISINT, &val);
		if (ret == 0) sip->module_falg = val;
		ret = sensor_param_parse(si, "iparam_data/efl_flag", ISINT, &val);
		if (ret == 0) sip->efl_flag = val;
		ret = sensor_param_parse(si, "iparam_data/cod_flag", ISINT, &val);
		if (ret == 0) sip->cod_flag = val;
		ret = sensor_param_parse(si, "iparam_data/pp_flag", ISINT, &val);
		if (ret == 0) sip->pp_flag = val;
		ret = sensor_param_parse(si, "iparam_data/distortion_flag", ISINT, &val);
		if (ret == 0) sip->distortion_flag = val;
		ret = sensor_param_parse(si, "iparam_data/image_width", ISINT, &val);
		if (ret == 0) sip->image_width = val;
		ret = sensor_param_parse(si, "iparam_data/image_height", ISINT, &val);
		if (ret == 0) sip->image_height = val;
		ret = sensor_param_parse(si, "iparam_data/serial_num", ISSTRING, sip->serial_num);
		ret = sensor_param_parse(si, "iparam_data/pp_x", ISDOUBLE, &dval);
		if (ret == 0) sip->pp_x = dval;
		ret = sensor_param_parse(si, "iparam_data/pp_y", ISDOUBLE, &dval);
		if (ret == 0) sip->pp_y = dval;
		ret = sensor_param_parse(si, "iparam_data/hfov", ISDOUBLE, &dval);
		if (ret == 0) sip->hfov = dval;
		ret = sensor_param_parse(si, "iparam_data/k1", ISDOUBLE, &dval);
		if (ret == 0) sip->k1 = dval;
		ret = sensor_param_parse(si, "iparam_data/k2", ISDOUBLE, &dval);
		if (ret == 0) sip->k2 = dval;
		ret = sensor_param_parse(si, "iparam_data/k3", ISDOUBLE, &dval);
		if (ret == 0) sip->k3 = dval;
		ret = sensor_param_parse(si, "iparam_data/k4", ISDOUBLE, &dval);
		if (ret == 0) sip->k4 = dval;
		ret = sensor_param_parse(si, "iparam_data/k5", ISDOUBLE, &dval);
		if (ret == 0) sip->k5 = dval;
		ret = sensor_param_parse(si, "iparam_data/k6", ISDOUBLE, &dval);
		if (ret == 0) sip->k6 = dval;
		ret = sensor_param_parse(si, "iparam_data/k7", ISDOUBLE, &dval);
		if (ret == 0) sip->k7 = dval;
		ret = sensor_param_parse(si, "iparam_data/k8", ISDOUBLE, &dval);
		if (ret == 0) sip->k8 = dval;
		ret = sensor_param_parse(si, "iparam_data/k9", ISDOUBLE, &dval);
		if (ret == 0) sip->k9 = dval;
		ret = sensor_param_parse(si, "iparam_data/k10", ISDOUBLE, &dval);
		if (ret == 0) sip->k10 = dval;
		ret = sensor_param_parse(si, "iparam_data/k11", ISDOUBLE, &dval);
		if (ret == 0) sip->k11 = dval;
		ret = sensor_param_parse(si, "iparam_data/k12", ISDOUBLE, &dval);
		if (ret == 0) sip->k12 = dval;
		ret = sensor_param_parse(si, "iparam_data/k13", ISDOUBLE, &dval);
		if (ret == 0) sip->k13 = dval;
		ret = sensor_param_parse(si, "iparam_data/k14", ISDOUBLE, &dval);
		if (ret == 0) sip->k14 = dval;
		ret = sensor_param_parse(si, "iparam_data/p1", ISDOUBLE, &dval);
		if (ret == 0) sip->p1 = dval;
		ret = sensor_param_parse(si, "iparam_data/p2", ISDOUBLE, &dval);
		if (ret == 0) sip->p2 = dval;
		ret = sensor_param_parse(si, "iparam_data/k1_2", ISDOUBLE, &dval);
		if (ret == 0) sip->k1_2 = dval;
		ret = sensor_param_parse(si, "iparam_data/k2_2", ISDOUBLE, &dval);
		if (ret == 0) sip->k2_2 = dval;
		ret = sensor_param_parse(si, "iparam_data/k3_2", ISDOUBLE, &dval);
		if (ret == 0) sip->k3_2 = dval;
		ret = sensor_param_parse(si, "iparam_data/k4_2", ISDOUBLE, &dval);
		if (ret == 0) sip->k4_2 = dval;
	}

	return RET_OK;
}

static int32_t get_sns_info(sensor_info_t *si, cam_parameter_t *csp, uint8_t type)
{
	int32_t ret = RET_OK;

	switch (type) {
	case 0:
		ret = get_sensor_info(si, &csp->sns_param);
		break;
	case 1:
		ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
		break;
	case 3:
		ret = get_sensor_info(si, &csp->sns_param);
		if (ret == RET_OK)
			ret = get_intrinsic_params(si, &csp->sns_intrinsic_param);
		break;
	default:
		vin_err("dummystd param error type:%d i2c-num:%d eeprom-addr:0x%x\n",
				type, si->bus_num, si->eeprom_addr);
		ret = -RET_ERROR;
	}
	return ret;
}

typedef struct dummy_emb_s {
	const char *name;
	uint32_t raw_size;
	uint32_t info_size;
	int32_t (*parse_embed_data)(sensor_info_t *sensor_info, char* embed_raw, embed_data_info_t* embed_info, const struct dummy_emb_s *emb);
} dummy_emb_t;

enum ISX021SyncMode
{
	ISX021_INTERNAL_SYNCHRONIZATION = 0,
	ISX021_EXTERNAL_PULSE_SYNCHRONIZATION,
	ISX021_SHUTTER_TRIGGER_SYNCHRONIZATION
};
#define FPS_30		(30u)
#define ISX_VMAX	(1400u)
#define ISX021_CALIB_TEMPERATURE (50u)
#define ISX021_DIVID_TEMPERATURE (16u)
#define ISX021_EMB_VALID_SIZE    (256u)

static int32_t isx021_parse_embed_data(sensor_info_t *sensor_info, char* embed_raw, embed_data_info_t* embed_info, const struct dummy_emb_s *emb)
{
	int32_t i;
	const uint8_t* praw = (const uint8_t* )embed_raw;
	embed_isx021_info_t isx021_info = {0};
	embed_isx021_info_t *cust = &isx021_info;

#if 0
	vin_dbg("%x ", praw[12]);
	vin_dbg("%x ", praw[13]);
	vin_dbg("%x ", praw[16]);
	vin_dbg("%x ", praw[17]);
	vin_dbg("%x ", praw[18]);
	vin_dbg("%x ", praw[19]);
	vin_dbg("%x ", praw[19]);
	vin_dbg("%x \n", praw[225] & 0xF0 );
	vin_dbg("SP1ExpTLineExtPulse %x %x %x\n", praw[30],praw[31],praw[32]);
	vin_dbg("SP2ExpTLineExtPulse %x %x %x\n", praw[33],praw[34],praw[35]);
	vin_dbg("SP1ExpTLineShutterTrigger %x %x %x\n", praw[100],praw[101],praw[102]);
	vin_dbg("SP2ExpTLineShutterTrigger %x %x %x\n", praw[103],praw[104],praw[105]);
	vin_dbg("TemperatureSensor0 %x %x %x %x\n", praw[52],praw[53],praw[54],praw[55]);
	vin_dbg("DGain %x %x %x\n", praw[140],praw[141],praw[142]);
#endif

	/* cust info parse */
	cust->DataCountInfo = praw[0] + praw[1] * 256;
	cust->TypeOfSensor = praw[224] + (praw[225] & 0xF) * 256;//225 226
	for (i = 0; i < 10; i++)
	{
		cust->HostSeletedRegs[i] =  praw[20 + i];
	}
	cust->SP1ExpTLineExtPulse = praw[30] + praw[31] * 256 + (praw[32] & 0x3) * 256 * 256;//31 33
	cust->SP2ExpTLineExtPulse = praw[33] + praw[34]* 256 + (praw[35] & 0x3) * 256* 256;//34 36
	cust->frameCount = praw[36] + praw[37] * 256 + praw[38] * 256 * 256 + praw[39] * 256 * 256 * 256; //37 -40
	cust->frameCountEnable = praw[40]; //41
	cust->FrameIDIndicate = praw[41]; // 42
	cust->FrameMaskEnable  = praw[42] & 0x01;//43
	cust->TRCTypeReplacementEnable = praw[40] & 0x02;//43
	cust->HsyncSingleMaskEnable = praw[40] & 0x04;//43
	cust->VsyncSingleMaskEnable = praw[40] & 0x08;//43
	cust->AdjLevelVsyncSignalExtFsync = praw[48] + praw[50] * 256;//49 -50 CompensationLevelInExternalPulseBasedSync
	cust->TemperatureSensor0 = praw[52] + (praw[53] & 0x0F) * 256;//53 54
	cust->TemperatureSensor1 = praw[54] + (praw[55] & 0x0F) * 256;//55 56
	cust->ExternalFsyncDetector = praw[98];//99
	cust->SP1ExpTLineShutterTrigger = praw[100] + praw[101] * 256 + (praw[102] & 0x3) * 256 * 256;//101 103
	cust->SP2ExpTLineShutterTrigger = praw[103] + praw[104] * 256 + (praw[105] & 0x3) * 256 * 256;//104 106
	cust->AGainSP1H = praw[120] + praw[121] * 256;//121 122
	cust->AGainSP1L = praw[122] + praw[123] * 256;//123 124
	cust->AGainSP2H = praw[124] + praw[125] * 256;//125 126
	cust->AGainSP2L = praw[126] + praw[127] * 256;//126 128
	cust->DGain = praw[140] + praw[141] * 256 + praw[142] * 256 * 256;//141 143
	cust->HCompenstationLevelOpticalCenter = praw[164] + praw[165] * 256; //165 166
	cust->VCompenstationLevelOpticalCenter = praw[166] + praw[167] * 256;  //168 167
	cust->HFlippingEnable = praw[168]; //169
	cust->VFlippingEnable = praw[169]; //170
	cust->HCropOffset = praw[180] + praw[181] * 256; //181 182
	cust->VCropOffset = praw[182] + praw[183] * 256; //183 184
	cust->HCropSize = praw[184] + praw[185] * 256; // 185 186
	cust->VCropSize = praw[186] + praw[187] * 256; // 187 188
	cust->DriveMode = praw[196]; //197
	cust->SyncMethod = praw[200]; //201
	cust->AutoModeEnabel = praw[201]; //202
	cust->DriveClkHorizontal = praw[204]+ praw[205] * 256 ;//205 206
	cust->DriveClkVertical = praw[208] + praw[209] * 256 + praw[210] * 256 * 256; // 209 211
	cust->NumExtFrames = praw[212]; //213
	cust->NumExtLines = praw[213] + praw[214] * 256 + praw[215] * 256 * 256;//214 216
	cust->CropEnable = praw[216];//217
	cust->PGModeEnable = praw[217];//218
	cust->HostCommunicationMaskEnable = praw[218] & 0x1;//219
	cust->ReplacementDataTypeHostCommunicationMaskEnable = praw[218] & 0x2;//219
	cust->HsyncSignalHostCommunicationMaskEnable = praw[218] & 0x4;//219
	cust->VsyncSignalHostCommunicationMaskEnable = praw[218] & 0x8;//219

	/* cust to common info */
	embed_info->port = sensor_info->port;
	embed_info->dev_port = sensor_info->dev_port;
	embed_info->frame_count = cust->frameCount;
#if 0
	embed_info->again[0] = cust->AGainSP1H;
	embed_info->again[1] = cust->AGainSP1L;
	embed_info->again[2] = cust->AGainSP2H;
	embed_info->again[3] = cust->AGainSP2L;
	embed_info->dgain[0] = cust->DGain;
#endif
	embed_info->height = sensor_info->height;
	embed_info->width = sensor_info->width;

	if (cust->SyncMethod < ISX021_SHUTTER_TRIGGER_SYNCHRONIZATION)
	{
		embed_info->line[0] = cust->SP1ExpTLineExtPulse;
		embed_info->line[1] = cust->SP2ExpTLineExtPulse;
		embed_info->exposures[0] = (uint32_t)(cust->SP1ExpTLineExtPulse * 1000000UL / FPS_30 / ISX_VMAX);
		embed_info->exposures[1] = (uint32_t)(cust->SP2ExpTLineExtPulse * 1000000UL / FPS_30 / ISX_VMAX);
	} else {
		embed_info->line[0] = cust->SP1ExpTLineShutterTrigger;
		embed_info->line[1] = cust->SP2ExpTLineShutterTrigger;
		embed_info->exposures[0] = (uint32_t)(cust->SP1ExpTLineShutterTrigger * 1000000UL / FPS_30 / ISX_VMAX);
		embed_info->exposures[1] = (uint32_t)(cust->SP2ExpTLineShutterTrigger * 1000000UL / FPS_30 / ISX_VMAX);
	}
	embed_info->num_exp = 2;
	embed_info->exposure = embed_info->exposures[0] + embed_info->exposures[1];

	embed_info->num_temp = 2;
	embed_info->temperatures[0] = (cust->TemperatureSensor0 / ISX021_DIVID_TEMPERATURE) - ISX021_CALIB_TEMPERATURE;
	embed_info->temperatures[1] = (cust->TemperatureSensor1 / ISX021_DIVID_TEMPERATURE) - ISX021_CALIB_TEMPERATURE;
	embed_info->temperature = (embed_info->temperatures[0] + embed_info->temperatures[1]) / 2;

	/* cust info */
	embed_info->cust.name = emb->name;
	if ((embed_info->cust.size >= emb->info_size) && (embed_info->cust.info != NULL)) {
		memcpy(embed_info->cust.info, cust, emb->info_size);
	}

	return 0;
}

const dummy_emb_t dummy_emb_list[] = {
	{ "isx021", ISX021_EMB_VALID_SIZE, sizeof(embed_isx021_info_t), isx021_parse_embed_data },
};
#define DUMMY_EMB_NUM	(sizeof(dummy_emb_list)/sizeof(dummy_emb_list[0]))

static int32_t sensor_parse_embed_data(sensor_info_t *sensor_info, char* embed_raw, embed_data_info_t* embed_info)
{
	int32_t i, ret;
	int32_t param_index = (sensor_info->format >> 16) & 0xFF;
	const dummy_emb_t *emb;

	if (param_index >= DUMMY_EMB_NUM) {
		vin_err("index %d emb not support\n", param_index);
		return -HB_CAM_EMB_INFO_FAIL;
	}
	emb = &dummy_emb_list[param_index];
	if ((emb->name == NULL) || (emb->parse_embed_data == NULL)) {
		vin_err("index %d emb invalid\n", param_index);
		return -HB_CAM_EMB_INFO_FAIL;
	}
	for (i = 0; i < emb->raw_size; i+=8) {
		vin_dbg("p%ds%d %s E%03d: 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x 0x%02x\n",
				sensor_info->port, sensor_info->dev_port, emb->name, i + 1,
				embed_raw[i], embed_raw[i+1], embed_raw[i+2], embed_raw[i+3],
				embed_raw[i+4], embed_raw[i+5], embed_raw[i+6], embed_raw[i+7]);
	}
	ret = emb->parse_embed_data(sensor_info, embed_raw, embed_info, emb);
	return ret;
}



SENSOR_MODULE_ECF(dummystd, sensor_emode, sensor_config_index_funcs, CAM_MODULE_FLAG_A16D8);
sensor_module_t dummystd = {
	.module = SENSOR_MNAME(dummystd),
	.init = sensor_init,
	.start = sensor_start,
	.stop = sensor_stop,
	.deinit = sensor_deinit,
	.stream_off = sensor_stream_off,
	.stream_on = sensor_stream_on,
	.power_on = sensor_poweron,
	.power_off = sensor_poweroff,
	.get_sns_params = get_sns_info,
	.dynamic_switch_fps = sensor_dynamic_switch_fps,
	.parse_embed_data = sensor_parse_embed_data,
};
