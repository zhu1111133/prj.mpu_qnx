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

/** @file aid_register_checks.h
 * Register checks.
 * This contains private register check functions.
 */

#ifndef ARM_PRIVATE_AID_REGISTER_CHECKS_H
#define ARM_PRIVATE_AID_REGISTER_CHECKS_H

#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_reg_id.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Check if the given register ID is valid.
 * @param reg_id Register ID to check.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_reg_id( aid_reg_id_t reg_id )
{
    aid_error_t res;
    const uint32_t index = aid_reg_id_get_index( reg_id );

    if ( aid_reg_id_is_array( reg_id ) ) {
        res = ( index < (uint32_t)AID_REG_ARRAY_ID_MAX ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
    } else {
        res = ( index < (uint32_t)AID_REG_ID_MAX ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
    }

    return res;
}

/**
 * @brief Checks if register has write permisson
 *
 * @param reg Register descriptor
 * @return true Register has write permission
 * @return false Register has no write permission
 */
static inline bool aid_reg_io_is_writable( const aid_reg_info_t *reg )
{
    return ( reg->mode & AID_REG_PERM_W ) != 0U;
}

/**
 * @brief Checks if register has read permisson
 *
 * @param reg Register descriptor
 * @return true Register has read permission
 * @return false Register has no read permission
 */
static inline bool aid_reg_io_is_readable( const aid_reg_info_t *reg )
{
    return ( reg->mode & AID_REG_PERM_R ) != 0U;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_REGISTER_CHECKS_H*/