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

/** @file aid_scc.c
 * SCC functions.
 * This contains the Stats Config CRC function definitions.
 */

#include <arm/aid/helper/aid_scc.h>
#include <arm/aid/param_checks/aid_assert.h>
#include <arm/aid/param_checks/aid_pointer_checks.h>
#include <arm/aid/param_checks/aid_stats_type_checks.h>
#include <arm/aid/util/aid_util_crc.h>


static inline uint8_t bf_get_8( const uint32_t y, const uint8_t start )
{
    return ( uint8_t )( ( ( y ) >> ( start ) ) & 0xffu );
}

static uint16_t calculate_crc_32bit_word( const uint32_t *stats_addr, const uint16_t crc_seed, size_t stats_size )
{
    uint16_t crc_16 = crc_seed;
    for ( size_t i = 0; i < stats_size; ++i ) {
        const uint32_t data = stats_addr[i];
        crc_16 = aid_util_crc_byte( crc_16, bf_get_8( data, 24u ) );
        crc_16 = aid_util_crc_byte( crc_16, bf_get_8( data, 16u ) );
        crc_16 = aid_util_crc_byte( crc_16, bf_get_8( data, 8u ) );
        crc_16 = aid_util_crc_byte( crc_16, bf_get_8( data, 0u ) );
    }

    return crc_16;
}

/**
 * @brief Based on different statistics buffers the size information needs to be validated differently.
 *
 * @param type Type of statistic buffer.
 * @param sz Size of the buffer in bytes
 * @return true Size is valid
 * @return false Size is not valid
 */
static bool is_buffer_size_valid( aid_stats_type_t type, const size_t sz )
{
    aid_assert( AID_IS_STATS_TYPE_VALID( type ) /* LCOV_EXCL_LINE */ ); // Assume legal type.
    bool is_valid;

    switch ( type ) {
    case AID_STATS_TYPE_HISTOGRAM:
        if ( sz != ( AID_STATS_HISTOGRAM_BUFFER_SIZE_BYTES ) ) {
            is_valid = false;
        } else {
            is_valid = true;
        }

        break;

    case AID_STATS_TYPE_AWB_METERING:
    case AID_STATS_TYPE_AE_METERING:
    default:
        if ( sz < AID_STATS_METERING_BUFFER_MIN_SZ ) {
            is_valid = false;
        } else if ( sz > AID_STATS_METERING_BUFFER_MAX_SZ ) {
            is_valid = false;
        } else if ( ( sz % 4U ) != 0U ) {
            is_valid = false;
        } else {
            is_valid = true;
        }
        break;
    }

    return is_valid;
}

/**
 * @brief Retrieves the CRC from metadata located in the buffer.
 *
 * @param type Type of stats buffer.
 * @param buffer Pointer to stats buffer
 * @param sz Size of buffer in bytes.
 * @return uint16_t CRC16 located in the buffer.
 * @details Assumes the parameters have already been checked and are valid
 */
static uint16_t meta_get_crc( aid_stats_type_t type, const uint32_t *buffer, const size_t sz )
{
    aid_assert( AID_IS_STATS_TYPE_VALID( type ) /* LCOV_EXCL_LINE */ ); // Assume legal type.

    uint16_t crc = 0xffff;

    switch ( type ) {
    case AID_STATS_TYPE_HISTOGRAM:
        crc = (uint16_t)buffer[AID_STATS_HISTOGRAM_BUFFER_SIZE_DWORDS - 1U];
        break;

    case AID_STATS_TYPE_AWB_METERING:
    case AID_STATS_TYPE_AE_METERING:
    default:
        crc = (uint16_t)buffer[( sz >> 2U ) - 1U];
        break;
    }

    return crc;
}

/**
 * @brief Returns the size of data to be check summed in dwords (uint32_t)
 *
 * @param type Type of buffer
 * @param sz Size of input in bytes.
 * @return size_t Size in dwords.
 */
static size_t meta_get_stats_size( aid_stats_type_t type, const size_t sz )
{
    aid_assert( AID_IS_STATS_TYPE_VALID( type ) /* LCOV_EXCL_LINE */ ); // Assume legal type.

    size_t words_sz = 0;

    switch ( type ) {
    case AID_STATS_TYPE_HISTOGRAM:
        /* For this type of buffer the size is hardcoded. */
        words_sz = ( AID_STATS_HISTOGRAM_BUFFER_SIZE_DWORDS - 1U );
        break;

    case AID_STATS_TYPE_AWB_METERING:
    case AID_STATS_TYPE_AE_METERING:
    default:
        /* CRC includes the meta data so we only subtract the size of the CRC field itself. Then convert to words. */
        words_sz = ( ( sz - 4U ) >> 2U );
        break;
    }

    return words_sz;
}

aid_error_t aid_check_statistics_crc( aid_stats_type_t type, const uint32_t *buffer, const size_t sz )
{
    // First check if the stats type is valid.
    aid_error_t status = AID_IS_STATS_TYPE_VALID( type ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;

    // Check pointer
    if ( status == AID_SUCCESS ) {
        status = aid_check_pointer_aligned4( buffer );
    }

    // Finally validate the size
    if ( status == AID_SUCCESS ) {
        status = is_buffer_size_valid( type, sz ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
    }


    if ( status == AID_SUCCESS ) {
        uint16_t new_stats_crc_16 = 0xffff;
        const uint16_t hardware_stats_crc_16 = meta_get_crc( type, buffer, sz );

        // The crc operates on dwords (uint32_t)
        const size_t words = meta_get_stats_size( type, sz );

        new_stats_crc_16 = calculate_crc_32bit_word( buffer, new_stats_crc_16, words );

        if ( hardware_stats_crc_16 != new_stats_crc_16 ) {
            status = AID_ERR_CRC_MISMATCH;
        }
    }

    return status;
}
