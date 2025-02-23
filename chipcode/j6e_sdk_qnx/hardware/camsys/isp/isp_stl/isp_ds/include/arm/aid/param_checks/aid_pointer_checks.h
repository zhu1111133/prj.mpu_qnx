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

/** @file aid_pointer_checks.h
 * Pointer checks.
 * This contains private pointer check functions.
 */

#ifndef ARM_PRIVATE_AID_POINTER_CHECKS_H
#define ARM_PRIVATE_AID_POINTER_CHECKS_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if a pointer is not NULL and check its alignment.
 * @param ptr Pointer to check.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_pointer( const void *ptr )
{
    return ( ptr != NULL ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if a pointer is not NULL and check its alignment.
 * @param ptr Pointer to check.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_pointer_aligned4( const void *ptr )
{
    // coverity[misra_c_2012_rule_11_6_violation], needed
    uintptr_t addr = (uintptr_t)ptr;

    return ( ( addr != 0u ) && ( ( addr & 3u ) == 0u ) ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

/**
 * @brief Checks if offset is aligned to 4, this is required for register IO
 *
 * @param offset Byte offset to be added to base address
 * @return aid_error_t #AID_SUCCESS if aligned to 4, #AID_ERR_INVALID_PARAMETER otherwise
 */
static inline aid_error_t aid_check_offset_aligned4( const uint32_t offset )
{
    return ( ( offset & 3u ) == 0u ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_POINTER_CHECKS_H*/