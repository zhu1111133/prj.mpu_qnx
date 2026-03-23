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

#ifndef AID_REG_STATUS_INFO_H
#define AID_REG_STATUS_INFO_H

#include <arm/aid/types/aid_types.h>

#define LUT_SIZE 17U

static bool aid_reg_is_status_reg( uint32_t const offset_bytes )
{
    bool ret = false;
    static const uint32_t status_reg_addr_lut[LUT_SIZE] = {7240, 7244, 7248, 7252, 7256, 7260, 7264, 7268, 7272,
                                                           7276, 7280, 7284, 7288, 7292, 7296, 7300, 7304};
    if ( ( offset_bytes >= status_reg_addr_lut[0] ) && ( offset_bytes <= status_reg_addr_lut[LUT_SIZE - 1U] ) ) {
        for ( uint32_t i = 0; i < LUT_SIZE; i++ ) {
            if ( offset_bytes == status_reg_addr_lut[i] ) {
                ret = true;
            }
        }
    }
    return ret;
}

#endif // AID_REG_STATUS_INFO_H
