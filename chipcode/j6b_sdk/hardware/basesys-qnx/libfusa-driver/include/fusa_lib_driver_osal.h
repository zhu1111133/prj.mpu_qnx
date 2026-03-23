/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/


#ifndef HB_LIB_FUSA_DRIVER_OSAL_H
#define HB_LIB_FUSA_DRIVER_OSAL_H
//coverity[misra_c_2012_rule_20_1_violation:SUPPRESS], ## violation reason SYSSW_V_20.1_01
#include "hobot_diag.h"
#include "hobot_diag_api.h"
#include "osal.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>

#if defined(__linux__)
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#elif defined(__QNX__)
#define osal_ioctl(handle, cmd, data, size)					\
	({																															\
		int __ret, __ret_value = -1;                       					\
		__ret = devctl((handle), (cmd), (data), (size), &__ret_value);  \
		(__ret == EOK) ? __ret_value : __ret;							\
	})
#else
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#endif


struct diag_qnx_stl_register {
    int32_t ops;
    struct diag_cb_info cb_info;
    osal_list_head_t list;
};

struct core_fchm_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
    uint8_t core;
};

struct set_vm_fchm_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
	uint32_t vm_id;
};


struct get_moduleid_info {
    uint16_t fchm_id;
    uint16_t fchm_err_code;
	uint16_t module_id;
};


static inline ktime_t ktime_get_boottime(void)
{
	ktime_t kt = 0;

	struct timespec tp = {0};
	int ret = 0;

	ret = clock_gettime(CLOCK_MONOTONIC, &tp);
	if (ret) {
		osal_pr_err("%s: clock_gettime error:%d\n", __func__, ret);
		return 0;
	}

	kt = tp.tv_sec * NSEC_PER_SEC + tp.tv_nsec;

	return kt;
}
static inline s64 ktime_to_ms(const ktime_t kt)
{
	return kt/NSEC_PER_MSEC;
}
static inline s64 ktime_to_us(const ktime_t kt)
{
	return kt/NSEC_PER_USEC;
}

#endif /* HB_LIB_FUSA_DRIVER_OSAL_H */
