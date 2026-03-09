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
#include <unistd.h>
#include <stdint.h>
#include <errno.h>
#include <malloc.h>
#include <math.h>
#include <limits.h>

#include "inc/lt9611_setting.h"
#include "ide_utility.h"
#include "vpf_log.h"

static int32_t dsi2hdmi_hardware_reset(struct port_info_s *port_info, enum pin_ctrl_purpose_e purpose)
{
	int32_t i = 0;
	int32_t ret = HB_DISP_SUCCESS;
	uint32_t gpio_pin = 0;
	int32_t gpio_level, power_delay = 0;
	struct pin_ctrl_info_s *pi = NULL;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s port_info is NULL", __func__);
		return -HB_DISP_FAILED;
	}

	if (purpose >= PIN_CTRL_PURP_MAX) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s unsupported pin_ctrl purpose:%d\n", __func__, purpose);
		return -HB_DISP_FAILED;
	}

	pi = &port_info->dsi2hdmi_info->pin_ctrl_info[purpose];
	for (i = 0; i < pi->pin_ctrl_num; i++) {
		gpio_pin = (uint32_t)pi->pin_ctrl[i].gpio_pin;
		gpio_level = pi->pin_ctrl[i].gpio_level;
		power_delay = pi->pin_ctrl[i].power_delay;
		ret = ide_power_ctrl(gpio_pin, gpio_level, power_delay);
		if (ret < 0) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("%s failed! gpio[%d]: %d\n", __func__, gpio_pin, gpio_level);
			return ret;
		}
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		vpf_err("%s [%d/%d] set gpio%d to %d for purpose %d\n",
				__func__, i, pi->pin_ctrl_num, gpio_pin, gpio_level, purpose);
	}

	return ret;
}

static int32_t dsi2hdmi_init(struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s port_info is NULL", __func__);
		return -HB_DISP_FAILED;
	}

	if (port_info->dsi2hdmi_info->init_state == WORK_STATE_INIT)
		return HB_DISP_SUCCESS;
	ret = dsi2hdmi_hardware_reset(port_info, PIN_CTRL_FOR_INIT);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s panel hardware reset failed", __func__);
	}

	return ret;
}

static int32_t dsi2hdmi_deinit(struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s port_info is NULL", __func__);
		return -HB_DISP_FAILED;
	}

	ret = dsi2hdmi_hardware_reset(port_info, PIN_CTRL_FOR_DEINIT);
	if (ret != HB_DISP_SUCCESS) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s panel hardware reset failed", __func__);
	}

	return ret;
}

static int32_t dsi2hdmi_start(struct port_info_s *port_info)
{
	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s port_info is NULL", __func__);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

static int32_t dsi2hdmi_stop(struct port_info_s *port_info)
{
	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("%s port_info is NULL", __func__);
		return -HB_DISP_FAILED;
	}

	return HB_DISP_SUCCESS;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS] ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
struct adapter_ctrl_ops_t lt9611 = {
	.adapter = "lt9611",
	.init = dsi2hdmi_init,
	.start = dsi2hdmi_start,
	.stop = dsi2hdmi_stop,
	.deinit = dsi2hdmi_deinit,
};
