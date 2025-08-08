
/*
 * Horizon Robotics
 *
 *  Copyright (C) 2020 Horizon Robotics Inc.
 *  All rights reserved.
 */

/**
 * @file hobot_deserial_dev_qnx.c
 *
 * @NO{S10E02C11}
 * @ASIL{B}
 */

#include "osal.h"
#include "hobot_sensor_ops.h"
#include "camera_dev.h"

/**
 * @NO{S10E02C08I}
 * @ASIL{B}
 * @brief hobot sensor driver init thread
 *
 * @param[in] arg: thread data
 *
 * @return (void *)0
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_02
int hobot_sensor_init(void)
{
	int32_t ret;
	ret = hobot_sensor_module_init();
	if (ret < 0)
		sen_info(NULL, "sensor init error %d\n", ret);
	return ret;
}

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
void hobot_sensor_exit(void)
{
	hobot_sensor_module_exit();
}


