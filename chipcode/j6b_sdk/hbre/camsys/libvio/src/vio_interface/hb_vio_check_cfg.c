//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*
 * Horizon Robotics
 *
 * Copyright (C) 2022 Horizon Robotics Inc.
 * All rights reserved.
 * Author:
 *
 */

#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/un.h>
#include "hb_vio_check_cfg.h"
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_02
int32_t hb_vio_cfg_check(const char *vpm_file, const char *vin_file, uint32_t cfg_index)
{
	int32_t ret = 0;
#if 0
	memset(&g_vpm_cfg, 0, sizeof(g_vpm_cfg));
	memset(&g_vin_cfg, 0, sizeof(g_vin_cfg));
	if (vin_file != NULL) {
		ret = hb_vin_parser(cfg_index, vin_file);
		if (ret < 0) {
			return ret;
		}
	}
	if (vpm_file != NULL) {
		ret = hb_vpm_parser(vpm_file);
		if (ret < 0) {
			return ret;
		}
	}
	ret = hb_cim_isp_cfg_check();
	if (ret < 0) {
		return ret;
	}
	ret = hb_isp_cfg_check();
	if (ret < 0) {
		return ret;
	}
	ret = hb_isp_pym_cfg_check();
	if (ret < 0) {
		return ret;
	}

	ret = hb_pym_gdc_cfg_check();
	if (ret < 0) {
		return ret;
	}
#endif
	return ret;
}
