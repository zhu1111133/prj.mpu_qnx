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

/** @file aid_error.h
 * Errors.
 * This contains the error enumeration.
 * @ingroup types
 */

#ifndef ARM_AID_ERROR_H
#define ARM_AID_ERROR_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  API error codes
 * @ingroup types
 */
typedef enum {
    AID_SUCCESS = 0, ///< Success.

    AID_ERR_INVALID_PARAMETER,  ///< One or more parameters are invalid.
    AID_ERR_INVALID_PERMISSION, ///< Invalid permission (e.g. writing to RO register).

    AID_ERR_OVERFLOW, ///< Mcc queue failed to enqueue an element failed.

    AID_ERR_NOT_READY, ///< Not ready.
    AID_ERR_BUSY,      ///< Busy (already initialized).
    AID_ERR_TIMEOUT,   ///< Operation has exceeded its allowed time.

    AID_ERR_CRC_MISMATCH, ///< CRC Check failed.

    AID_ERR_MAX, ///< Number of items in this enum.
} aid_error_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_ERROR_H*/