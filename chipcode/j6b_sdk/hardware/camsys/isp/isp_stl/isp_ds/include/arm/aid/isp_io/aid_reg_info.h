/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2022 ARM or its affiliates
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

/**
 * @file aid_reg_info.h
 * @brief Register field lookup table access
 * @ingroup reg_io
 */

#ifndef AID_REG_INFO_H
#define AID_REG_INFO_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_reg_id.h>


typedef struct {
    uint32_t offset_bytes;    ///< Register byte offset.
    uint32_t mode : 2;        ///< mode bitmask bit:0 == R, bit:1 == W
    uint32_t offset_bits : 5; ///< Register bit position in the accessed memory unit 0:31
    uint32_t extra_bits : 5;  ///< Register field size, values 0:31 map to 1:32. Width of 0 is 1 bit wide.
} aid_reg_info_t;

typedef struct {
    aid_reg_info_t reg;    ///< Basic register information to store base offsets and field info
    uint16_t stride_bytes; ///< Used to calculate the address of given array cell
    uint8_t cols;          ///< Array columns, used for bound checking
    uint8_t rows;          ///< Array rows, used for bound checking
} aid_reg_arr_info_t;

/**
 * @brief Register LUT access helper
 *
 * @param id Register ID
 * @return aid_reg_info_t const* Pointer to register
 * @return NULL if invalid ID is given
 */
aid_reg_info_t const *aid_reg_io_get_reg( aid_reg_id_t const id );

/**
 * @brief Register Array LUT access helper
 *
 * @param id Register ID (Must be an array)
 * @return aid_reg_arr_info_t const* Pointer to register array
 * @return NULL if invalid ID is given
 */
aid_reg_arr_info_t const *aid_reg_io_get_reg_array( aid_reg_id_t const id );

/**
 * @brief Translates array to register for IO
 *
 * @param array[in] Pointer to array info structure
 * @param reg_out[out] Pointer to register info structure to populate
 * @param row Row index
 * @param col Column index
 * @return #AID_SUCCESS Translation successful
 * @return #AID_ERR_INVALID_PARAMETER NULL parameter or invalid array index
 */
aid_error_t aid_reg_io_array_to_reg( const aid_reg_arr_info_t *array, aid_reg_info_t *reg_out, uint32_t row,
                                     uint32_t col );


#endif
