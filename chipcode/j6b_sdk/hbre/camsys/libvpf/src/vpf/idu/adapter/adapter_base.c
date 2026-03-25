
//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/file.h>
#include <dlfcn.h>

#include <hbn_idu_vnode.h>
#include "adapter_base.h"
#include "hbn_idu_cfg.h"
#include "utility/ide_i2c.h"
#include "vpf_log.h"

//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t adapter_board_init(enum interface_type_e interface_type, struct port_info_s *port_info)
{
	char name_buff[128] = {0};
	int32_t ret = HB_DISP_SUCCESS;

	if (OPEN_LDI == interface_type || FPD_LINK == interface_type) {
		ide_i2c_init(port_info->serial_info->bus_num);
		(void)snprintf(name_buff, sizeof(name_buff),  "lib%s.so", port_info->serial_info->serial_name);
	} else if (HDMI == interface_type) {
		(void)snprintf(name_buff, sizeof(name_buff),  "lib%s.so", port_info->dsi2hdmi_info->dsi2hdmi_name);
	} else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unknown interface_type: %d\n", (int32_t)interface_type);
	}

	if (NULL == port_info->adapter_fd) {
		port_info->adapter_fd =  dlopen(name_buff, RTLD_LAZY);
		if (port_info->adapter_fd == NULL) {
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("dlopen %s  error %s\n", name_buff, dlerror());
			//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
			goto err_init;
		}
	}

	if (OPEN_LDI == interface_type || FPD_LINK == interface_type)
		port_info->adapter_ops = dlsym(port_info->adapter_fd, port_info->serial_info->serial_name);
	else if (HDMI == interface_type)
		port_info->adapter_ops = dlsym(port_info->adapter_fd, port_info->dsi2hdmi_info->dsi2hdmi_name);
	else {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("unknown interface_type: %d\n", (int32_t)interface_type);
	}
	if (port_info->adapter_ops == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("dlsym get error %s\n", dlerror());
		ret = -HB_DISP_DLOPEN_LIBRARY_FAIL;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->init(port_info);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_01
		goto err_init;
	}

	return ret;

err_init:
	if (OPEN_LDI == interface_type || FPD_LINK == interface_type)
		ide_i2c_deinit(port_info->serial_info->bus_num);
	if (port_info->adapter_fd != NULL) {
		dlclose(port_info->adapter_fd);
		port_info->adapter_fd = NULL;
		port_info->adapter_ops = NULL;
	}

	return ret;
}

static int32_t adapter_board_start(enum interface_type_e interface_type, struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (NULL == port_info->adapter_ops || NULL == ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->start) {
		if (OPEN_LDI == interface_type || FPD_LINK == interface_type)
			ide_i2c_deinit(port_info->serial_info->bus_num);
		if (port_info->adapter_fd != NULL) {
			dlclose(port_info->adapter_fd);
			port_info->adapter_fd = NULL;
			port_info->adapter_ops = NULL;
		}
		vpf_err("Invalid adapter ops\n");
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->start(port_info);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("sub board start failed.\n");
		ret = -HB_DISP_START_FAIL;
	}

	return ret;
}

static int32_t adapter_board_stop(enum interface_type_e interface_type, struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (NULL == port_info->adapter_ops || NULL == ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->stop) {
		if (OPEN_LDI == interface_type || FPD_LINK == interface_type)
			ide_i2c_deinit(port_info->serial_info->bus_num);
		if (port_info->adapter_fd != NULL) {
			dlclose(port_info->adapter_fd);
			port_info->adapter_fd = NULL;
			port_info->adapter_ops = NULL;
		}
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->stop(port_info);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("sub board stop failed.\n");
		ret = -HB_DISP_STOP_FAIL;
	}

	return ret;
}

static int32_t adapter_board_deinit(enum interface_type_e interface_type, struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	if (OPEN_LDI == interface_type || FPD_LINK == interface_type)
		ide_i2c_deinit(port_info->serial_info->bus_num);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (NULL == port_info->adapter_ops || NULL == ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->deinit) {
		if (port_info->adapter_fd != NULL) {
			dlclose(port_info->adapter_fd);
			port_info->adapter_fd = NULL;
			port_info->adapter_ops = NULL;
		}
		return -HB_DISP_FAILED;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->deinit(port_info);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("sub board deinit failed.\n");
		ret = -HB_DISP_DEINIT_FAIL;
	}

	return ret;
}

static int32_t adapter_board_dump(enum interface_type_e interface_type, struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	if (NULL == port_info->adapter_ops || NULL == ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->dump) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("sub board can't support dump.\n");
		return -HB_DISP_FAILED;
	}
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	ret = ((struct adapter_ctrl_ops_t *)(port_info->adapter_ops))->dump(port_info);
	if (ret < 0) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("sub board dump failed.\n");
		ret =  -HB_DISP_FAILED;
	}

	return ret;
}

int32_t adapter_ctrl(enum work_state_e ctrl, enum interface_type_e interface_type, struct port_info_s *port_info)
{
	int32_t ret = HB_DISP_SUCCESS;

	if (port_info == NULL) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
		vpf_err("port info is NULL\n");
		return -HB_DISP_FAILED;
	}

	switch (ctrl) {
		case WORK_STATE_INIT:
			ret = adapter_board_init(interface_type, port_info);
			break;
		case WORK_STATE_START:
			ret = adapter_board_start(interface_type, port_info);
			break;
		case WORK_STATE_STOP:
			ret = adapter_board_stop(interface_type, port_info);
			break;
		case WORK_STATE_DEINIT:
			ret = adapter_board_deinit(interface_type, port_info);
			break;
		case WORK_STATE_ERROR:
			ret = adapter_board_dump(interface_type, port_info);
			break;
		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
			vpf_err("adaptor work mode error[%d]\n", ctrl);
			break;
	}

	return ret;
}
