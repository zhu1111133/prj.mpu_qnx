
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

void *hobot_sensor_thread(void *arg)
{
	int32_t ret;
	ret = hobot_sensor_module_init();
	if (ret < 0)
		sen_info(NULL, "sensor init error %d\n", ret);
	return ((void *)0);
}


