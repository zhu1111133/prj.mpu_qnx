/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef IMU_SRC_SENSORS_SENSOR_H_
#define IMU_SRC_SENSORS_SENSOR_H_


#include "../common.h"
#include "./spi_utils.h"

/**
 * @brief construct one structure in every sensor driver
 * 
 */
struct sensor {
    char *name;  // sensor name, can match sensor with this
    int clkfd;   // get system time with this clock
    char buspath[PATH_MAX];  // spi device path
    int fd;         // opend spi bus device
    struct spi_cfg spi_cfg;  // spi configs
    bool (*probe)(struct sensor *);  // sensor probe - explicit call this in user code
    bool (*init)(struct sensor *, char *dev); // sensor init - explicit call this in user code
    void (*release)(struct sensor *);  // release resource  - explicit call this in user code
    bool (*update_gryo_accel)(struct sensor *);  // fetch sensor data - explicit call this in user code
    struct timespec ts;  // timestamp when the last sensor data fetched
    int32_t g_x;  // gyroscope
    int32_t g_y;
    int32_t g_z;
    int32_t a_x;  // accelerometer
    int32_t a_y;
    int32_t a_z;
};

// extern sensor structure
extern struct sensor asm330;
extern struct sensor iam20685;

#endif  // IMU_SRC_SENSORS_SENSOR_H_
