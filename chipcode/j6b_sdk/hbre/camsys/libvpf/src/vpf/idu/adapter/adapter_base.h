//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __ADAPTER_BASE_H__
#define __ADAPTER_BASE_H__

#include <hbn_idu_cfg.h>

#ifndef ARRAY_SIZE
#define ARRAY_SIZE(ary) (sizeof((ary))/sizeof((ary)[0]))
#endif

#define SETTING_INFO(array) 							\
{													\
	(array), (uint32_t)(ARRAY_SIZE(array)/SETTING_STEP)		\
}

enum work_mode_t {
	NORMAL_SINGLE_PORT0,		/*dsi rx port -> FPD Link IV*/
	NORMAL_SINGLE_PORT1,		/*dsi rx port -> FPD Link IV*/
	NORMAL_LEFT_RIGHT_SPLITTER,	/*dsi rx port -> FPD Link IV, spliter for AAAABBBB, AAAABBBB img*/
	NORMAL_ALTER_LINE_SPLITTER,	/*dsi rx port -> FPD Link IV, spliter for AAAA, BBBB, AAAA, BBBB img*/
	DSI2CSI_SINGLE_PORT0,		/*dsi rx port -> dsi to csi -> FPD Link III, dsi2csi doesn't support dual mode*/
	DSI2CSI_SINGLE_PORT1,		/*dsi rx port -> dsi to csi -> FPD Link III, dsi2csi doesn't support dual mode**/
	WORK_MODE_MAX,
};

struct serdes_setting_t {
	uint32_t			*setting;
	uint32_t			setting_size;
};

struct serial_setting_info_t {
	enum work_mode_t		work_mode;
	uint32_t				width;
	uint32_t				height;
	struct serdes_setting_t	setting_info;
};

struct  deserial_setting_info_t {
	uint8_t					tx_port;
	struct serdes_setting_t	setting_info;
};

struct adapter_ctrl_ops_t {
	const char *adapter;
	int32_t (*init)(struct port_info_s *port_info);
	int32_t (*deinit)(struct port_info_s *port_info);
	int32_t (*start)(struct port_info_s *port_info);
	int32_t (*stop)(struct port_info_s *port_info);
	int32_t (*dump)(struct port_info_s *port_info);
};

int32_t adapter_ctrl(enum work_state_e ctrl, enum interface_type_e interface_type, struct port_info_s *port_info);
#endif
