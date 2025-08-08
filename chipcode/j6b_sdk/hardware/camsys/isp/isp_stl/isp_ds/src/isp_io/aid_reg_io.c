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

/** @file aid_reg_io.c
 * Lower-level ISP register IO layer.
 * This contains the ISP MMIO function definitions.
 */

#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_status_info.h>
#include <arm/aid/param_checks/aid_assert.h>
#include <arm/aid/param_checks/aid_pointer_checks.h>
#include <arm/aid/param_checks/aid_register_checks.h>

/**
 * @brief Checks if the given start bit and width is valid
 *
 * @param offset_bits Start of the bitfield
 * @param extra_bits Extra width of the bitfield
 * @return aid_error_t #AID_SUCCESS when valid,  AID_ERR_INVALID_PARAMETER otherwise
 */
static inline aid_error_t aid_reg_io_check_bit_location( const uint32_t offset_bits, const uint32_t extra_bits )
{

    aid_error_t res;

    const uint32_t max_bit_offset = 32u - 1u;
    const uint32_t field_top_bit = extra_bits + offset_bits;

    if ( extra_bits > max_bit_offset ) {
        res = AID_ERR_INVALID_PARAMETER;
    } else if ( field_top_bit > max_bit_offset ) {
        res = AID_ERR_INVALID_PARAMETER;
    } else {
        res = AID_SUCCESS;
    }

    return res;
}
/**
 * @brief Creates a bitfield mask for a given number of bits
 *
 * @param extra_bits Number of extra bits in the field, assuming a field is at least 1 bit + extra_bits
 * @return uint32_t mask where all the bits up to given width are set. For example extra_bits == 3 would return 0b1111
 * etc.
 */
static inline uint32_t aid_reg_io_create_mask( const uint32_t extra_bits )
{
    uint32_t mask;

    if ( extra_bits >= 31u ) {
        mask = 0xFFFFFFFFU;
    } else {
        mask = ( (uint32_t)1U << ( extra_bits + 1u ) ) - (uint32_t)1U;
    }

    return mask;
}


// coverity[misra_c_2012_rule_8_7_violation], part of the API
uint32_t aid_reg_io_read( const void *base, const uint32_t offset_bytes, const uint32_t offset_bits,
                          const uint32_t extra_bits )
{
    aid_assert( aid_check_pointer_aligned4( base ) == AID_SUCCESS );
    aid_assert( aid_check_offset_aligned4( offset_bytes ) == AID_SUCCESS );
    aid_assert( aid_reg_io_check_bit_location( offset_bits, extra_bits ) == AID_SUCCESS );

    uint32_t read_value = 0;

    // This check is excluded as this is checked by the assert at unit level test suite.
    if ( base != NULL /* LCOV_EXCL_LINE */ ) {
        // coverity[misra_c_2012_rule_11_5_violation]
        volatile const uint32_t *p_reg = (volatile const uint32_t *)base;
        uint32_t reg = p_reg[offset_bytes >> 2];
        reg >>= offset_bits;
        reg &= aid_reg_io_create_mask( extra_bits );
        read_value = reg;
    }

    return read_value;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
// coverity[misra_c_2012_rule_8_13_violation], part of the API
void aid_reg_io_write( void *base, const uint32_t offset_bytes, const uint32_t offset_bits, const uint32_t extra_bits,
                       uint32_t value )
{
    aid_assert( aid_check_pointer_aligned4( base ) == AID_SUCCESS );
    aid_assert( aid_check_offset_aligned4( offset_bytes ) == AID_SUCCESS );
    aid_assert( aid_reg_io_check_bit_location( offset_bits, extra_bits ) == AID_SUCCESS );

    // This check is excluded as this is checked by the assert at unit level test suite.
    if ( base != NULL /* LCOV_EXCL_LINE */ ) {
        const uint32_t mask = aid_reg_io_create_mask( extra_bits );
        const uint32_t field_value = ( value & mask ) << offset_bits;
        const uint32_t field_mask = mask << offset_bits;

        // coverity[misra_c_2012_rule_11_5_violation]
        volatile uint32_t *p_reg = (volatile uint32_t *)base;

        if ( aid_reg_is_status_reg( offset_bytes ) ) {
            p_reg[offset_bytes >> 2] = field_value;
        } else {
            uint32_t reg = p_reg[offset_bytes >> 2];
            reg &= ~field_mask;
            reg |= field_value;
            p_reg[offset_bytes >> 2] = reg;
        }
    }
}
