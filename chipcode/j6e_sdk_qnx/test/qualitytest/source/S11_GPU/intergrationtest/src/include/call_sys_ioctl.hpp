/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef CALL_SYS_IOCTL_HPP
#define CALL_SYS_IOCTL_HPP

#include <stdint.h>

int32_t call_sync_ioctl(int32_t fd, uint64_t flags);

int32_t call_gpu_version_check(int32_t fd, void *const param);

#endif