/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2016-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/

#ifndef IMU_SRC_COMMON_H_
#define IMU_SRC_COMMON_H_

#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <signal.h>
#include <limits.h>
#include <fcntl.h>
#include <devctl.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <ctype.h>
#include <math.h>
#include <stdint.h>

#define pr_err(fmt, ...)     printf("[ERR] imu: "fmt, ## __VA_ARGS__)
#define pr_debug(fmt, ...)   printf("[DBG] imu: "fmt, ## __VA_ARGS__)
#define pr_verbose(fmt, ...) printf("[VER] imu: "fmt, ## __VA_ARGS__)
#define pr_warn(fmt, ...)    printf("[WARN] imu war: "fmt, ## __VA_ARGS__)
#define pr_fatal(fmt, ...)   printf("[FATAL] imu: "fmt, ## __VA_ARGS__)
#define pr_info(fmt, ...)    printf("[INFO] imu: "fmt, ## __VA_ARGS__)
#define pr_raw(fmt, ...)    printf(fmt, ## __VA_ARGS__)

#define true 1
#define false 0
typedef int bool;

#define CLOCKFD 3
#define FD_TO_CLOCKID(fd)       ((clockid_t)((((uint32_t)~(fd)) << 3) | CLOCKFD))

#endif  // IMU_SRC_COMMON_H_
