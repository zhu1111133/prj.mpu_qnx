/*
 * Horizon Robotics
 *
 *  Copyright (C) 2022-2024 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.cc>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#ifndef __STL_SERVICE_QNX_H_
#define __STL_SERVICE_QNX_H_

#include "diag_lib_internal.h"
#include "diag_lib_osal.h"
#include "osal.h"
#include "stl_service.h"

void stl_service_set_period_permit(struct diaglib_period_permit *set_period_permit);
void *testlib_exe_thread(void *args);

#endif
