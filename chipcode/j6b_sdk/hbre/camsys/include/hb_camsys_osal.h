 //SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
 /***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2022 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/

#ifndef HB_COMM_OSAL_H_
#define HB_COMM_OSAL_H_ /*PRQA S 0603*/
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <pthread.h>
#ifdef __QNX__
#include <devctl.h>
#include <sys/neutrino.h>
#include <sys/iomsg.h>
#endif

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif /* __cplusplus */

#if defined(__linux__)
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#elif defined(__QNX__)
typedef struct cdev_msg_s {
	struct _io_msg hdr;
	int32_t retval;
	int32_t dcmd;
	uint8_t data[0];
} cdev_msg_t;

static int32_t inline dev_io_msg(int32_t fd, int32_t dcmd, void *dev_data_ptr, size_t nbytes, int32_t *dev_info_ptr)
{
	cdev_msg_t *io_msg;
	int32_t ret = 0;
	uint64_t msg_len = 0;

	msg_len = sizeof(cdev_msg_t) + nbytes;
	io_msg = malloc(msg_len);
	if (io_msg == NULL)
		return -ENOMEM;

	io_msg->hdr.type = _IO_MSG;
	io_msg->hdr.combine_len = sizeof(io_msg->hdr);
	io_msg->hdr.subtype = 0;
	io_msg->dcmd = dcmd;

	memcpy(io_msg->data, dev_data_ptr, nbytes);
	if ((ret = MsgSend(fd, io_msg, msg_len, io_msg, msg_len)) == -1)
		goto out;
	memcpy(dev_data_ptr, io_msg->data, nbytes);
	*dev_info_ptr = io_msg->retval;

out:
	free(io_msg);
	return ret;
}

static int32_t inline dev_ioctl(int32_t handle, int32_t cmd, void *data, size_t size)
{
	int __ret, __ret_value = -1;
	__ret = devctl((handle), (cmd), (data), (size), &__ret_value);
	__ret = (__ret == EOK) ? __ret_value : -__ret;
	errno = -__ret;
	return __ret;
}

#define osal_ioctl(handle, cmd, data, size)  dev_ioctl((handle), (cmd), (data), (size));
#else
#define osal_ioctl(handle, cmd, data, size) ioctl((handle), (cmd), (data))
#endif

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#ifdef __QNX__
#ifndef _IOC_NR
#define _IOC_NR(nr)     (((nr) >> 0) & ((1 << 8) - 1))
#endif

#ifndef CLOCK_MONOTONIC_RAW
#define CLOCK_MONOTONIC_RAW  CLOCK_MONOTONIC
#endif

inline  uint16_t bswap_16(uint16_t data)
{
    uint16_t i, tmp;
	tmp = 0;
    for(i = 0; i < 4; i++)
        tmp |= (((data & (0xf << 4*i)) >> 4*i) << ((3-i)*4));
    return tmp;
}
#endif

#endif // HB_COMM_OSAL_H_
