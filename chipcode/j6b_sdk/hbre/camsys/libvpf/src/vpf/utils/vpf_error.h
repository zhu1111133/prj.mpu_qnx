//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2020 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef __HB_VPF_ERROR_H__
#define __HB_VPF_ERROR_H__

#include <stdint.h>
#include "hbn_error.h"
#include "vpf_osal.h"
#define HBN_VPF_MAX_COMMON_ERROR 128 /**< max vpf common error number  @NO{S09E05C02U} */
#define HBN_VPF_ERROR_SHIFT 16u /**< vpf error shift  @NO{S09E05C02U} */
#define HBN_VPF_ERROR_MASK 0xFFFFu /**< vpf error shift  @NO{S09E05C02U} */

struct error_entry {
	int32_t num;
	const char *tag;
	const char *str;
};

#define HBN_VPF_ERR_MAX_STR_SIZE 256
#define VPF_UTIL_UNERR(e) (-(e))

const char *vpf_strerror(int32_t err_num);
const char *vpf_err_info(int32_t error_code);
const char *vpf_err_type(int32_t error_code);
#endif //__HB_VPF_ERROR_H__