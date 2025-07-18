/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

#ifndef HOBOT_ISP_VPF_DRIVER_CONFIG_H
#define HOBOT_ISP_VPF_DRIVER_CONFIG_H

#include "isp.h"

#define ACAMERA_ISP_MAX_INPUT 16
#define MAX_FILE_NAME 100u

#define WT_CFG(a, b) (1u << a | b << (a * 2 + 8))
struct isp_subdev {
	struct vio_subdev vdev;
};

/**
 * @struct algo_ae_param_t
 * @brief Define the descriptor of isp calib.
 * @NO{S08E01C07}
 */
typedef struct isp_calib_s {
	uint32_t mode; //1 get from lib;
	char lname[MAX_FILE_NAME]; // calib lib (eg. lib*.so);
} isp_calib_t;

extern int32_t hobot_isp_device_node_init(uint32_t hw_id);
extern int32_t isp_get_version(struct vio_version_info *version);
#endif
