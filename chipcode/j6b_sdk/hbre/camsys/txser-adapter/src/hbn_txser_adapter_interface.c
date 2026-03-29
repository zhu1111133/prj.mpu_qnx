//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#include "stdint.h"
#include "hbn_txser_adapter_interface.h"
#include "txser_adapter_common.h"
#include "camera_log.h"
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_txser_adapter_cfg_init(uint32_t port, const cJSON *board_node)
{
	int32_t ret = 0;

	ret = txser_adapter_cfg_init(port, board_node);
	if (ret) {
		cam_err("txser adapter config file init failed\n");
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_txser_adapter_init(uint32_t port)
{
	int32_t ret = 0;

	ret = txser_adapter_init(port);
	if (ret) {
		cam_err("txser adapter init failed\n");
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t hbn_txser_adapter_deinit(uint32_t port)
{
	int32_t ret = 0;

	ret = txser_adapter_deinit(port);
	if (ret) {
		cam_err("txser adapter deinit failed\n");
	}

	return ret;
}