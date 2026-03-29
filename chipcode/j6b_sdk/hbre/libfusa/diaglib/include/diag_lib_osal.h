//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
#ifndef __DIAG_LIB_OSAL_H
#define __DIAG_LIB_OSAL_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <logging.h>
#include <log.h>
#ifdef __QNX__
#include <devctl.h>
#endif


#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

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


#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif
