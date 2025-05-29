/**
 * @file: hobot_vin_vcon_dev_os.c
 * @brief       vcon driver
 * @details     provide device driver os related functions
 * @date        2024-5-30
 * @version     v0.0.1
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S09E03C01}
 * @ASIL{B}
 */

#include "hobot_vin_vcon_ops.h"

/**
 * @var dummy_ok
 * dummy is ok if no sub insmod
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static uint32_t dummy_ok = 0;

/**
 * @var attr_show
 * attr info show level when insmod
 */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static int32_t attr_show = 0;

#ifdef __linux__
module_param(dummy_ok, uint, 0644);
module_param(attr_show, uint, 0644);
#endif

int32_t* vcon_attr_show_return(void)
{
	return &attr_show;
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief get the flag of dummy if ok?
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t vcon_sub_dummy_return(void)
{
	return (dummy_ok != 0u) ? 0 : (-EPERM);
}

void vcon_device_get_devnum(struct vcon_device_s *vcon, uint32_t index)
{
#ifdef __linux__
	vcon->osdev.devno = index;
#endif
}