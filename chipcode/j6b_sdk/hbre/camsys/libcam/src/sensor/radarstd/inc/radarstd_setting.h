/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef UTILITY_SENSOR_INC_LIDARSTD_SETTING_H_
#define UTILITY_SENSOR_INC_LIDARSTD_SETTING_H_

enum MODE_TYPE {
	LIROBOSENSE_D8_S1T0,
	RASINPRO_D12_S2T0C1O1,
    	MODE_TYPE_MAX,
	MODE_TYPE_NUM,
};

#define SENSOR_CUSTOM_EMODE_DATA \
	uint8_t hw_fps; \
	uint8_t trigger_stream;

#endif  // UTILITY_SENSOR_INC_LIDARSTD_SETTING_H_
