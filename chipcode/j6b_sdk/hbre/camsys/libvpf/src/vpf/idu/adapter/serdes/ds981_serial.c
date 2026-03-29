//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <getopt.h>
#include <fcntl.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdint.h>
#include <errno.h>
#include <malloc.h>
#include <math.h>
#include <sys/ioctl.h>
#ifdef __linux__
#include <linux/i2c-dev.h>
#else
#include "i2c-dev.h"
#endif
#include <limits.h>

#include "vpf_log.h"
#include "inc/ds981_setting.h"
#include "inc/ds988_setting.h"
#include "ide_i2c.h"

#define VAL_OFFSET			(1U)
#define LINE_OFFSET			(2U)
#define IS_NORMAL_MODE(m)	((m) != DSI2CSI_SINGLE_PORT0 && (m) != DSI2CSI_SINGLE_PORT1)

#define MIPI_CSI2_DT_YUV420_8_LEGACY		(0x1A)
#define MIPI_CSI2_DT_YUV422_8				(0x1E)
#define MIPI_CSI2_DT_RGB565					(0x22)
#define MIPI_CSI2_DT_RGB666					(0x22)
#define MIPI_CSI2_DT_RGB888					(0x24)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IS_NULL_RETURN(condition)						\
	do {									\
		if (NULL == (condition)) {                           		\
			vpf_err("%s NULL!",  #condition);      		\
			return -HB_DISP_FAILED;                                 \
		}                                                		\
	} while (0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define CHECK_LANE_ERR(lane, val, err)						\
	do {									\
		if ((val) & (err)) {						\
			vpf_err("lane%d %s!", (lane), #err);			\
		}								\
	} while (0)

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define CHECK_ERR(val, err)							\
	do {									\
		if ((val) & (err)) {						\
			vpf_err("%s!", #err);					\
		}								\
	} while(0)

//#define EN_SERDES_INT
//#define EN_DES_TEMP_OPTIMIZE

enum mipi_dsi_video_mode_e {
    MIPI_DSI_MODE_VIDEO_SYNC_PULSE,
    MIPI_DSI_MODE_VIDEO_SYNC_EVENT,
    MIPI_DSI_MODE_VIDEO_BURST,
    MIPI_DSI_HOST_VIDEO_MAX,
};

struct csi_dt_to_ofmt_t {
	char fmt[NAME_MAX_LENGTH];
	int32_t datatype;
	uint8_t ofmt;
};

struct oldi_fmt_to_bpc_t {
	char fmt[NAME_MAX_LENGTH];
	uint8_t bpp;
	uint8_t bpc;
};

static int32_t serdes_pin_crtl(pin_ctrl_t *pin_ctrl)
{
	uint32_t gpio_pin = 0;
	int32_t gpio_level, power_delay = 0;
	int32_t ret = 0;

	gpio_pin = (uint32_t)pin_ctrl->gpio_pin;
	gpio_level = pin_ctrl->gpio_level;
	power_delay = pin_ctrl->power_delay;
	ret = ide_power_ctrl(gpio_pin, gpio_level, power_delay);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s failed! gpio[%d]: %d\n", __func__, gpio_pin, gpio_level);
	}

	return ret;
}

static int32_t serdes_hardware_reset(struct port_info_s *port_info, enum pin_ctrl_purpose_e purpose)
{
	uint32_t i = 0;
	int32_t ret = 0;
	struct pin_ctrl_info_s *pi = NULL;
	struct serial_info_s *si = port_info->serial_info;
	struct deserial_info_s *di = port_info->deserial_info;

	if (purpose >= PIN_CTRL_PURP_MAX) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unsupported pin_ctrl purpose:%d\n", purpose);
		return -HB_DISP_FAILED;
	}

	if (si != NULL && si->init_state != WORK_STATE_INIT) {
		pi = &si->pin_ctrl_info[purpose];
		for (i = 0; i < (uint32_t)pi->pin_ctrl_num; i++) {
			ret = serdes_pin_crtl(&pi->pin_ctrl[i]);
			if (ret < 0)
				return ret;
		}
	}

	if (di != NULL && di->init_state != WORK_STATE_INIT) {
		pi = &di->pin_ctrl_info[purpose];
		for (i = 0; i < (uint32_t)pi->pin_ctrl_num; i++) {
			ret = serdes_pin_crtl(&pi->pin_ctrl[i]);
			if (ret < 0)
				return ret;
		}
	}

	return ret;
}

static int32_t modify_setting(uint32_t *setting, uint32_t size, uint8_t reg, uint8_t val)
{
	uint32_t i = 0;

	for (i = 0; i < size; i += LINE_OFFSET) {
		if (setting[i] == reg) {
			setting[i + VAL_OFFSET] = val;
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_log("change setting:[0x%x][0x%x]\n", setting[i], setting[i + VAL_OFFSET]);
		}
	}

	return 0;
}

static int32_t serial_get_tx_port(int32_t work_mode, int8_t *tx_port)
{
	switch (work_mode) {
		case (int32_t)NORMAL_SINGLE_PORT0:
			tx_port[0] = 0;
			tx_port[1] = -1;
			break;
		case (int32_t)NORMAL_SINGLE_PORT1:
			tx_port[0] = 1;
			tx_port[1] = -1;
			break;
		case (int32_t)NORMAL_LEFT_RIGHT_SPLITTER:
		case (int32_t)NORMAL_ALTER_LINE_SPLITTER:
			tx_port[0] = 0;
			tx_port[1] = 1;
			break;
		case (int32_t)DSI2CSI_SINGLE_PORT0:
		case (int32_t)DSI2CSI_SINGLE_PORT1:
			tx_port[0] = -1;
			tx_port[1] = -1;
			break;
		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("Unsupported work_mode: %d\n", work_mode);
			return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_dbg("serial tx port[0]:%d [1]:%d\n", tx_port[0], tx_port[1]);

	return 0;
}

static uint8_t serial_get_bpp(uint16_t color_coding)
{
	uint8_t bpp = 0;

	switch (color_coding) {
		case (int32_t)COLOR_CODE_16BIT_CONFIG1:
		case (int32_t)COLOR_CODE_16BIT_CONFIG2:
		case (int32_t)COLOR_CODE_16BIT_CONFIG3:
		case (int32_t)COLOR_CODE_16BIT_YCC422:
			bpp = 16U;
			break;
		case (int32_t)COLOR_CODE_18BIT_CONFIG1:
		case (int32_t)COLOR_CODE_18BIT_CONFIG2:
			bpp = 18U;
			break;
		case (int32_t)COLOR_CODE_24BIT:
			bpp = 24U;
			break;
		case (int32_t)COLOR_CODE_30BIT:
			bpp = 30U;
			break;
		default:
			bpp = 0U;
			break;
	}

	return bpp;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t serial_pre_init(struct port_info_s *port_info)
{
	uint32_t i = 0, reg_val = 0;
	struct serial_info_s *si = port_info->serial_info;
	struct dsi_channel_cfg_s *dsi = &port_info->dsi_cfg;
	int8_t tx_port[DS981_TX_MAX_PORT] = {-1, -1};
	uint8_t t_skip = (uint8_t)round((double)dsi->mipiclk / (double)dsi->lanes / 2.f * 130.f / 4000.f - 3.f);
	int32_t ret = 0;
	int32_t bus_num = si->bus_num;
	int32_t serial_addr = si->serial_addr;

	ret = serial_get_tx_port(si->work_mode, tx_port);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial get tx port failed!\n");
		return -HB_DISP_FAILED;
	}
	/* Set up Variables*/
	for (i = 0; i < DS981_TX_MAX_PORT; i++) {
		if (tx_port[i] != -1) {
			if (NULL == si->port_info[i]) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("port%d info is NULL!\n", i);
				return -HB_DISP_FAILED;
			}
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			if (NULL == ((struct port_info_s *)si->port_info[i])->deserial_info) {
				//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
				vpf_err("port%d deserial info is NULL!\n", i);
				return -HB_DISP_FAILED;
			}

			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			int32_t deserial_addr = ((struct port_info_s *)si->port_info[i])->deserial_info->deserial_addr;
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
			int32_t deserial_alias = ((struct port_info_s *)si->port_info[i])->deserial_info->deserial_alias;
			ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, SLAVE_ID_X((uint16_t)tx_port[i]), (uint8_t)SLAVE_ADDR((uint32_t)deserial_addr));
			ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, SLAVE_ALIAS_X((uint16_t)tx_port[i]),
					(uint8_t)(SLAVE_ALIAS((uint32_t)deserial_alias, (uint32_t)tx_port[i])));
			ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, (uint16_t)(SLAVE_DEST_X((uint16_t)tx_port[i])), SLAVE_DEST_VAL);
		}
	}
	/* Program DSI configs*/
	reg_val = (uint32_t)ide_i2c_read_reg8_data8(bus_num, (uint8_t)serial_addr, GENERAL_CFG2);
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, GENERAL_CFG2, (uint8_t)reg_val | DISABLE_DSI); // Disable DSI
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, PORT_SEL, TX_WRITE_PORT(0)); // Select port 0
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_CTL, DS981_PAGE_4);
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, DPHY_SKIP_TIMING);
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, TSKIP_CNT(t_skip)); // TSKIP value: t_skip

	/* Add for transmission mode test */
	if (dsi->video_mode == (uint16_t)MIPI_DSI_MODE_VIDEO_SYNC_PULSE) {
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, DPHY_DSI_CONFIG_0);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, DSI_SYNC_PULSE_MODE); // set pulse mode
	}

	/* Add for eotp test */
	if (dsi->eotp_tx_en == 0U) {
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, DPHY_DSI_CONFIG_1);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, DSI_NO_EOTPKT); // No EOT packet mode
	}
	reg_val = (uint32_t)ide_i2c_read_reg8_data8(bus_num, (uint8_t)serial_addr, BRIDGE_CTL);
	reg_val = reg_val & BRIDGE_CTL_MSK;
	reg_val = reg_val | BRIDGE_CTL_VAL((uint32_t)dsi->cntmode, (uint32_t)dsi->lanes);
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, BRIDGE_CTL, (uint8_t)reg_val); //Set lanes and cont or non-cont
	ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, PORT_SEL, TX_WRITE_PORT(0U) | TX_WRITE_PORT(1U));
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (IS_NORMAL_MODE(si->work_mode)) {
		/* Set DSI source for VPs*/
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, VP_DPHY_SEL0, (uint8_t)VP_DPHY_SEL(dsi->channel));
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, VP_DPHY_SEL1, (uint8_t)VP_DPHY_SEL(dsi->channel));
	}

#ifdef EN_SERDES_INT
	/* Enable Interrupts*/
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_CTL, DS981_PAGE_4);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, INTR_CTL_DPHY);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, INTR_DPHY_MSK);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, INTR_CTL_DSI_ERR);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, INTR_DSI_ERR_MSK);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, INTR_CTL_DPHY_ERR_FIFO_OVR);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, INTR_DPHY_ERR_FIFO_OVR_MSK);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, CFG_DSI_ERR_EN);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, DSI_ERR_EN_MSK);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, CFG_DPHY_ERR_FIFO_OVR_EN);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, DPHY_ERR_FIFO_OVR_EN_MSK);
#endif

	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)serial_addr, PORT_SEL, TX_WRITE_PORT(0U));

	return 0;
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct serial_setting_info_t ds981_init_info[] = {
	{
		.work_mode = NORMAL_SINGLE_PORT0,
		.width = 1920U,
		.height = 1080U,
		.setting_info = SETTING_INFO(ds981_single_port0_1920x1080_setting),
	},
	{
		.work_mode = NORMAL_SINGLE_PORT1,
		.width = 1920U,
		.height = 1080U,
		.setting_info = SETTING_INFO(ds981_single_port1_1920x1080_setting),
	},
	{
		.work_mode = NORMAL_LEFT_RIGHT_SPLITTER,
		.width = 3840U,
		.height = 1080U,
		.setting_info = SETTING_INFO(ds981_left_right_setting),
	},
	{
		.work_mode = NORMAL_ALTER_LINE_SPLITTER,
		.width = 1920U,
		.height = 2160U,
		.setting_info = SETTING_INFO(ds981_alter_line_setting),
	},
	{
		.work_mode = DSI2CSI_SINGLE_PORT0,
		.setting_info = SETTING_INFO(ds981_dsi2csi_port0_setting),
	},
};

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct deserial_setting_info_t ds988_init_info[] = {
	{
		.tx_port = 0U,
		.setting_info = SETTING_INFO(ds988_tx0_init_setting),
	},
	{
		.tx_port = 1U,
		.setting_info = SETTING_INFO(ds988_tx1_init_setting),
	},
};

static int32_t serial_find_init_setting(struct port_info_s *port_info, uint32_t **setting, uint32_t *setting_size)
{
	struct dsi_channel_cfg_s *dsi = &port_info->dsi_cfg;
	uint16_t width = dsi->width;
	uint16_t height = dsi->height;
	uint32_t cfg_max = (uint32_t)ARRAY_SIZE(ds981_init_info);
	uint32_t i = 0;
	struct serial_info_s *si = port_info->serial_info;

	for (i = 0; i < cfg_max; i++) {
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		if (IS_NORMAL_MODE(si->work_mode)) {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (si->work_mode == ds981_init_info[i].work_mode &&
					width == ds981_init_info[i].width &&
					height== ds981_init_info[i].height)
				break;
		} else {
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			if (si->work_mode == ds981_init_info[i].work_mode)
				break;
		}
	}

	if (i == cfg_max) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Can't find serial setting for work mode:%d, w x h: %d x %d",
				si->work_mode, width, height);
		return -HB_DISP_FAILED;
	}
	*setting = ds981_init_info[i].setting_info.setting;
	*setting_size = ds981_init_info[i].setting_info.setting_size;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_dbg("find ser setting index:%u, size:%d\n", i, *setting_size);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t serial_post_init(struct port_info_s *port_info)
{
	static const struct csi_dt_to_ofmt_t ofmt_maps[] = {
		{"rgb888", MIPI_CSI2_DT_RGB888,				0x0U},
		{"rgb666", MIPI_CSI2_DT_RGB666,				0x1U},
		{"rgb565", MIPI_CSI2_DT_RGB565,				0x2U},
		{"yuv420", MIPI_CSI2_DT_YUV420_8_LEGACY,		0x3U},
		{"yuv422", MIPI_CSI2_DT_YUV422_8,			0x5U},
	};
	int32_t ret = 0;
	uint8_t bpp = 0, i = 0, layer_en = 0x0, ofmt = 0x0;
	struct dsi_channel_cfg_s *dsi = &port_info->dsi_cfg;
	struct serial_info_s *si = port_info->serial_info;
	enum color_coding_e color_code = dsi->color_coding;
	int8_t tx_port[DS981_TX_MAX_PORT] = {-1, -1};
	int32_t bus_num = si->bus_num;
	int32_t serial_addr = si->serial_addr;

	ret = serial_get_tx_port(si->work_mode, tx_port);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serial get tx port failed!\n");
		return -HB_DISP_FAILED;
	}
	for (i = 0; i < (uint8_t)DS981_TX_MAX_PORT; i++) {
		if (tx_port[i] != -1)
			layer_en |= LINK_LAYER_EN((uint8_t)tx_port[i]);
	}

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (IS_NORMAL_MODE(si->work_mode)) {
		/* Set Link Layer vp bpp*/
		bpp = serial_get_bpp((uint16_t)color_code);
		if (bpp == 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("bpp is zero!\n");
			return -HB_DISP_FAILED;
		}

		bpp = VPX_WIDTH(bpp);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_CTL, DS981_PAGE_11);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, VP_WIDTH0);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, VPX_WIDTH_VAL(bpp));
		/* Link Layer enable*/
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, LINK_LAYER_CTRL);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, layer_en);
	} else {
		for (i = 0; i < ARRAY_SIZE(ofmt_maps); i++) {
			if (strcmp(port_info->format, ofmt_maps[i].fmt) == 0)
				break;
		}
		if (i == ARRAY_SIZE(ofmt_maps)) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("Unsupported csi output fmt:%s, configure as RGB888!\n", port_info->format);
			i = 0;
		}
		ofmt = ofmt_maps[i].ofmt;

		/* ABUFF Register Configuration*/
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_CTL, DS981_PAGE_11 | ADDR_AUTO_INC);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, ABUFF0_CTL0);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, ABUFF_TO_PORT_SET((uint8_t)si->work_mode));
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, SDP_TYPE_IN);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, SRC_TO_ABUFF_SEL((uint8_t)dsi->channel));
		/* DSI-CSI Conversion*/
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_CTL, DS981_PAGE_4 | ADDR_AUTO_INC);
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_ADDR, CSI_CFG0_VC((uint8_t)dsi->channel));
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, DSI_IFMT((uint8_t)color_code) | CSI_OFMT(ofmt));
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, (uint8_t)CSI_LINE_LENGTH_LSB(dsi->width));
		ide_i2c_write_reg8_data8(bus_num, (uint8_t)serial_addr, DS981_IND_ACC_DATA, (uint8_t)CSI_LINE_LENGTH_MSB(dsi->width));
	}

	return 0;
}

static void serial_clear_initial_errors(struct serial_info_s *si)
{
	uint8_t reg_val = 0;

	reg_val = (uint8_t)ide_i2c_read_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2, reg_val | CRC_ERR_RESET);

	reg_val = (uint8_t)ide_i2c_read_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2);
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2, (uint8_t)(reg_val & CRC_ERR_RESET_CLEAR));
	ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, PORT_SEL, TX_WRITE_PORT(0U));
}

static void deserial_post_init(struct port_info_s *port_info)
{
	static const struct oldi_fmt_to_bpc_t bpc_maps[] = {
		{"rgb666",		18U,		0x0U},
		{"rgb888",		24U,		0x1U},
		{"rgb101010",		30U,		0x2U},
	};
	uint8_t reg_val = 0, i = 0;
	struct deserial_info_s *di = port_info->deserial_info;

	for (i = 0; i < ARRAY_SIZE(bpc_maps); i++) {
		if (strcmp(port_info->format, bpc_maps[i].fmt) == 0)
			break;
	}
	if (i == ARRAY_SIZE(bpc_maps)) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Unsupported output oLDI fmt:%s, configure as RGB888!\n", port_info->format);
		i = 0;
	}

	/* Add to set bits per pixel for OLDI PORT*/
	ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_CTL, DS988_PAGE_11 | INC_ACC_READ);
	ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_ADDR, OLDI_PORT((uint8_t)di->tx_port));
	reg_val = (uint8_t)ide_i2c_read_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_DATA);
	if ((reg_val & BPC0_MSK) != BPC0(bpc_maps[i].bpc)) {
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_CTL, DS988_PAGE_11);
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_ADDR, OLDI_PORT((uint8_t)di->tx_port));
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_DATA, reg_val | BPC0(bpc_maps[i].bpc));
	}
}

static int32_t deserial_find_init_setting(struct port_info_s *port_info, uint32_t **setting, uint32_t *setting_size)
{
	uint32_t i = 0;
	uint32_t cfg_max = (uint32_t)ARRAY_SIZE(ds988_init_info);
	struct deserial_info_s *di = port_info->deserial_info;

	for (i = 0; i < cfg_max; i++) {
		if (di->tx_port == (int32_t)ds988_init_info[i].tx_port) {
			*setting = ds988_init_info[i].setting_info.setting;
			*setting_size = ds988_init_info[i].setting_info.setting_size;
			break;
		}
	}
	if (i == cfg_max) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("Can't find deserial setting for tx_port:%d\n", di->tx_port);
		return -HB_DISP_FAILED;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	vpf_dbg("find des setting index:%u, size:%d\n", i, *setting_size);

	/* Send stream id(deserial_id) to Output Port0 & 1*/
	modify_setting(*setting, *setting_size, FPD4_DISP_MAP0_MAP1, FPD4_TO_DISPLAY_MAP((uint8_t)port_info->deserial_id));

	return 0;

}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static int32_t serdes_init(struct port_info_s *port_info)
{
	uint32_t *setting = NULL;
	uint32_t setting_size = 0;
	int32_t ret = 0;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	IS_NULL_RETURN(port_info);
	struct serial_info_s *si = port_info->serial_info;
	struct deserial_info_s *di = port_info->deserial_info;

	ret = serdes_hardware_reset(port_info, PIN_CTRL_FOR_INIT);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("serdes hw reset failed!\n");
		return -HB_DISP_FAILED;
	}

	if (si != NULL && si->init_state != WORK_STATE_INIT) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("init serial\n");
		ret = serial_pre_init(port_info);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("serial pre init failed!\n");
			return -HB_DISP_FAILED;
		}
		ret = serial_find_init_setting(port_info, &setting, &setting_size);
		if (ret < 0 || setting_size == 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("serial find init setting failed!\n");
			return -HB_DISP_FAILED;
		}
		ide_write_array(si->bus_num, (uint32_t)si->serial_addr, REG_WIDTH_8BIT, (int32_t)setting_size, setting);
		ret = serial_post_init(port_info);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("serial post init failed!\n");
			return -HB_DISP_FAILED;
		}
		si->init_state = WORK_STATE_INIT;
	}

	setting = NULL;
	setting_size = 0;
	if (di != NULL && di->init_state != WORK_STATE_INIT) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_dbg("init deserial\n");
		ret = deserial_find_init_setting(port_info, &setting, &setting_size);
		if (ret < 0 || setting_size == 0U) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("deserial init failed!\n");
			return -HB_DISP_FAILED;
		}
		ide_write_array(di->bus_num, (uint32_t)di->deserial_alias, REG_WIDTH_8BIT, (int32_t)setting_size, setting);
		deserial_post_init(port_info);
		di->init_state = WORK_STATE_INIT;
	}

	return 0;
}

static int32_t serdes_deinit(struct port_info_s *port_info)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	IS_NULL_RETURN(port_info);
	struct serial_info_s *si = port_info->serial_info;
	struct deserial_info_s *di = port_info->deserial_info;

	// TODO
	if (si != NULL && si->init_state != WORK_STATE_DEINIT) {
		// TODO
		si->init_state = WORK_STATE_DEINIT;
	}

	if (di != NULL && di->init_state != WORK_STATE_DEINIT) {
		// TODO
		di->init_state = WORK_STATE_DEINIT;
	}

	return 0;
}

static int32_t serdes_start(struct port_info_s *port_info)
{
	uint8_t reg_val = 0;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	IS_NULL_RETURN(port_info);
	struct serial_info_s *si = port_info->serial_info;
	struct deserial_info_s *di = port_info->deserial_info;

	if (si != NULL && si->init_state != WORK_STATE_START) {
		reg_val = (uint8_t)ide_i2c_read_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2);
		ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2, (uint8_t)(reg_val & ENABLE_DSI));
		ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, RESET_CTL, DIG_RESET_NOREG);
		serial_clear_initial_errors(si);
		si->init_state = WORK_STATE_START;
	}

	if (di != NULL && di->init_state != WORK_STATE_START) {
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_CTL, DS988_PAGE_11);
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_ADDR, OLDI_GLOBAL);
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_DATA, OLDI_CFG((uint8_t)di->tx_port));
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_ADDR, OLDI_PLL_ANA((uint8_t)di->tx_port));
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_DATA, PX_TX_EN);
		di->init_state = WORK_STATE_START;
	}

	return 0;
}

static int32_t serdes_stop(struct port_info_s *port_info)
{
	uint8_t reg_val = 0;

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	IS_NULL_RETURN(port_info);
	struct serial_info_s *si = port_info->serial_info;
	struct deserial_info_s *di = port_info->deserial_info;

	if (si != NULL && si->init_state != WORK_STATE_STOP) {
		reg_val = (uint8_t)ide_i2c_read_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2);
		ide_i2c_write_reg8_data8(si->bus_num, (uint8_t)si->serial_addr, GENERAL_CFG2, reg_val | DISABLE_DSI);
		si->init_state = WORK_STATE_STOP;
	}

	if (di != NULL && di->init_state != WORK_STATE_STOP) {
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_CTL, DS988_PAGE_11);
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_ADDR, OLDI_PLL_ANA((uint8_t)di->tx_port));
		ide_i2c_write_reg8_data8(di->bus_num, (uint8_t)di->deserial_alias, DS988_IND_ACC_DATA, PX_TX_DISEN);
		di->init_state = WORK_STATE_STOP;
	}

	return 0;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
struct adapter_ctrl_ops_t ds981 = {
	.adapter = "ds981",
	.init = serdes_init,
	.start = serdes_start,
	.stop = serdes_stop,
	.deinit = serdes_deinit,
};
