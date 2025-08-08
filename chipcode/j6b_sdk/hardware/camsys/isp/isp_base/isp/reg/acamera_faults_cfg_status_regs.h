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

#include "system_types.h"

#ifndef __ACAMERA_FAULTS_CFG_STATUS_REGS_H__
#define __ACAMERA_FAULTS_CFG_STATUS_REGS_H__

typedef struct {
    uint32_t addr;
    uint32_t mask;
} reg_addr_mask;

static const reg_addr_mask reg_addr_mask_lut[] = {
    {0x1c48, 0xffffffff},
    {0x1c4c, 0xffffffff},
    {0x1c50, 0xffffffff},
    {0x1c54, 0xffffffff},
    {0x1c58, 0xffffffff},
    {0x1c5c, 0xffffffff},
    {0x1c60, 0xffffffff},
    {0x1c64, 0xffffffff},
    {0x1c68, 0xffffffff},
    {0x1c6c, 0xffffffff},
    {0x1c70, 0x7ff3ffff},
    {0x1c74, 0xffffff00},
    {0x1c78, 0xffffffff},
    {0x1c7c, 0xffffffff},
    {0x1c80, 0xffffffff},
    {0x1c84, 0xffffffff},
    {0x1c88, 0xffffffff},
    {0x1c8c, 0xf},
};

#endif // __ACAMERA_FAULTS_CFG_STATUS_REGS_H__
