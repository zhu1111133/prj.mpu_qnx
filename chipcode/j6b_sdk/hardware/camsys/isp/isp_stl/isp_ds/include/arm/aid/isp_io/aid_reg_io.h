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

/** @file aid_reg_io.h
 * @addtogroup  reg_io Lower-level ISP register IO layer.
 * @ingroup row rbc
 * @brief  Lower-level ISP register IO layer.
 * @{
 */

#ifndef ARM_AID_REG_IO_H
#define ARM_AID_REG_IO_H

#include <arm/aid/param_checks/aid_assert.h>
#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_reg_id.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief Reads an ISP memory-mapped IO register.
 * @param[in] base Base address of the ISP register block (valid & 4-byte-aligned).
 * @param offset_bytes Byte offset from base
 * @param offset_bits Start of the bit field (0..31)
 * @param extra_bits By default a field is at least 1 bit, extra_bits is used to describe the width of the field. Eg:
 * width = 1 + extra_bits. Range is (0..31).
 * @param[out] read_value Where to write the read value to.
 * @returns uint32_t register value
 */
uint32_t aid_reg_io_read( const void *base, const uint32_t offset_bytes, const uint32_t offset_bits,
                          const uint32_t extra_bits );

/**
 * @brief Writes an ISP memory-mapped IO register.
 * @param base Base address of the ISP register block (valid & 4-byte-aligned).
 * @param offset_bytes Byte offset from base
 * @param offset_bits Start of the bit field (0..31)
 * @param extra_bits By default a field is at least 1 bit, extra_bits is used to describe the width of the field. Eg:
 * width = 1 + extra_bits. Range is (0..31).
 * @param value Value to write.
 */
void aid_reg_io_write( void *base, const uint32_t offset_bytes, const uint32_t offset_bits, const uint32_t extra_bits,
                       uint32_t value );

/**
 * @brief Wrapper register read
 * @details Used to read registers internally and avoiding overly verbose code. Example use:
 * @code
 * uint32_t bypass = reg_read( base, REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND );
 * @endcode
 * @warning Internal use only.
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define reg_read( base, reg ) aid_reg_io_read( ( base ), reg##_OFFSET, reg##_START, reg##_EXTRA_BITS )

/**
 * @brief Wrapper register write
 * @details Used to write registers internally and avoiding overly verbose code. Example use:
 * @code
 * reg_write( base, REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND, bypass );
 * @endcode
 * @warning Internal use only.
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define reg_write( base, reg, value )                                                                                  \
    aid_reg_io_write( ( base ), reg##_OFFSET, reg##_START, reg##_EXTRA_BITS, ( value ) )


static inline uint32_t aid_reg_array1_read_helper( const void *const base, const uint32_t reg_offset,
                                                   const uint32_t reg_stride, const uint32_t reg_offset_bits,
                                                   const uint32_t reg_extra_bits, const uint32_t size_x,
                                                   const uint32_t index )
{
    aid_assert( ( index < size_x ) );
    const uint32_t offset_bytes = reg_offset + ( reg_stride * index );
    const uint32_t offset_align4 = offset_bytes & 0xFFFFFFFCU;
    const uint32_t bit_start = reg_offset_bits + ( ( offset_bytes & 0b11U ) << 3U );
    return aid_reg_io_read( base, offset_align4, bit_start, reg_extra_bits );
}


// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define reg_array1_read( base, reg, index )                                                                            \
    aid_reg_array1_read_helper( ( base ), reg##_OFFSET, reg##_STRIDE, reg##_START, reg##_EXTRA_BITS, reg##_SIZE_X,     \
                                ( index ) )


static inline void aid_reg_array1_write_helper( void *const base, const uint32_t reg_offset, const uint32_t reg_stride,
                                                const uint32_t reg_offset_bits, const uint32_t reg_extra_bits,
                                                const uint32_t size_x, const uint32_t index, const uint32_t value )
{
    aid_assert( ( index < size_x ) );
    const uint32_t offset_bytes = reg_offset + ( reg_stride * index );
    const uint32_t offset_align4 = offset_bytes & 0xFFFFFFFCU;
    const uint32_t bit_start = reg_offset_bits + ( ( offset_bytes & 0b11U ) << 3U );
    aid_reg_io_write( base, offset_align4, bit_start, reg_extra_bits, value );
}

// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define reg_array1_write( base, reg, index, value )                                                                    \
    aid_reg_array1_write_helper( ( base ), reg##_OFFSET, reg##_STRIDE, reg##_START, reg##_EXTRA_BITS, reg##_SIZE_X,    \
                                 ( index ), value )


static inline void aid_reg_array2_write_helper( void *const base, const uint32_t reg_offset, const uint32_t reg_stride,
                                                const uint32_t reg_offset_bits, const uint32_t size_x,
                                                const uint32_t size_y, const uint32_t reg_extra_bits, const uint32_t i,
                                                const uint32_t j, const uint32_t value )
{
    aid_assert( ( i < size_x ) );
    aid_assert( ( j < size_y ) );

    const uint32_t offset_bytes = ( reg_stride * ( j + ( i * size_y ) ) ) + reg_offset;
    const uint32_t offset_align4 = offset_bytes & 0xFFFFFFFCU;
    const uint32_t bit_start = reg_offset_bits + ( ( offset_bytes & 0b11U ) << 3U );
    aid_reg_io_write( base, offset_align4, bit_start, reg_extra_bits, value );
}

// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define reg_array2_write( base, reg, i, j, value )                                                                     \
    aid_reg_array2_write_helper( ( base ), reg##_OFFSET, reg##_STRIDE, reg##_START, reg##_SIZE_X, reg##_SIZE_Y,        \
                                 reg##_EXTRA_BITS, ( i ), ( j ), value )


#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_REG_IO_H*/

/**@}*/
