/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include <stdint.h>
#include <sys/ioctl.h>

#include "common.hpp"

int32_t call_sync_ioctl(int32_t fd, uint64_t flags)
{
	dma_buf_sync_t args = { flags };
	return ioctl(fd, DMA_BUF_IOCTL_SYNC, &args);
}

int32_t call_gpu_version_check(int32_t fd, void *const param)
{
	int32_t ioctl_err = ioctl(fd, KBASE_IOCTL_VERSION_CHECK, param);

	return ioctl_err;
}