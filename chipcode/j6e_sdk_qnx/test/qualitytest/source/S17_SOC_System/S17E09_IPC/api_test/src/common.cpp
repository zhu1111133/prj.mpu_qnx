/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2020-2023, Horizon Robotics Co., Ltd.
 *                    All rights reserved.
 *************************************************************************/
//#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stddef.h>
#include <sys/mman.h>
#include "hb_rpmsg_interface.h"
#include "include/common.h"
#include <sys/syscall.h>
#define gettid() syscall(SYS_gettid)

#define TAG "[COMMON]"

using namespace ::testing;

