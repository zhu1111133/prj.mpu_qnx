/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#ifndef _ACAMERA_FRAME_CONSUMER_H_
#define _ACAMERA_FRAME_CONSUMER_H_

#ifdef HOBOT_MCU_CAMSYS
#include "stdint.h"
#endif

int frame_consumer_initialize(uint32_t hw_id);
int frame_consumer_deinitialize(uint32_t hw_id);

#endif // _ACAMERA_FRAME_CONSUMER_H_
