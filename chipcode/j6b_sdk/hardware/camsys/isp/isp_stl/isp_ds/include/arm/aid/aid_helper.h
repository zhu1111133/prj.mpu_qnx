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

/** @file aid_helper.h
 * @defgroup helper Helper API
 * @brief This contains the top-level helper API functions.
 * @ingroup aid
 * @{
 */

#ifndef ARM_AID_HELPER_H
#define ARM_AID_HELPER_H
#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_stats_type.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Calculate CRC of requested stats on a given address and check if it matches
 * with hardware.
 *
 * @pre The application must call this function on safe timings
 * so that library can read all stats values, presumably a copy of statistics,
 * or statistics on CDMA when it's safe. (ie. EOF).
 *
 * @param type Type of the statistics.
 * @param buffer Pointer to the buffer with the statistics (must be a valid 4-byte-aligned address).
 * @param sz Size of the buffer in bytes.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid
 * @returns @ref AID_ERR_CRC_MISMATCH in case of a mismatching CRC
 * @returns @ref AID_SUCCESS otherwise.
 *
 * @warning This function @b does @b not raise a fault, the fault is instead returned and the return value
 * must be checked.
 * @details The buffers are expected to be the exact size required. This will vary depending on the buffer type, see
 * #aid_stats_type_t for more details
 */
aid_error_t aid_hlp_chk_stats_crc( aid_stats_type_t type, const uint32_t *buffer, const size_t sz );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_HELPER_H*/

/**@}*/