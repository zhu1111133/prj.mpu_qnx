//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#include "mcu_camera_list.h"

extern sensor_module_t ar0820std;
extern deserial_module_t max9296;

int32_t camera_sensor_get_ops(char *name, void **ops)
{
	int32_t ret = 0;

	if (name == NULL) {
		printf("get sensor failed, name is null \r\n");
		return -1;
	}
	if (strcmp(name, "ar0820std") == 0) {
		*ops = &ar0820std;
	} else {
		printf("get sensor failed, no name match %s \r\n", name);
		ret = -1;
	}
	return ret;
}

int32_t camera_poc_get_ops(char *name, void **ops)
{
	int32_t ret = 0;

	if (name == NULL) {
		printf("get poc failed, name is null \r\n");
		return -1;
	}
	// TBD
	return ret;
}

int32_t camera_deserial_get_ops(char *name, void **ops)
{
	int32_t ret = 0;

	if (name == NULL) {
		printf("get deserial failed, name is null \r\n");
		return -1;
	}
	if (strcmp(name, "max9296") == 0) {
		*ops = &max9296;
	} else {
		printf("get deserial failed, no name match %s \r\n", name);
		ret = -1;
	}
	return ret;
}
