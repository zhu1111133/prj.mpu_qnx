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

/** @file aid_common_config_checks.h
 * @brief  This contains private common config check functions.
 * @defgroup param_check Common config checks.
 * @ingroup types
 */

#ifndef ARM_PRIVATE_AID_COMMON_CONFIG_CHECKS_H
#define ARM_PRIVATE_AID_COMMON_CONFIG_CHECKS_H

#include <arm/aid/param_checks/aid_pointer_checks.h>
#include <arm/aid/types/aid_common_config.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if a config structure instance is valid.
 * @param cfg The config pointer.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 * @ingroup param_check
 */
static inline aid_error_t aid_check_common_config( const aid_common_config_t *cfg )
{
    // Check if the parameters are valid.
    aid_error_t res = aid_check_pointer( cfg );

    if ( res == AID_SUCCESS ) {
        // Functions pointers are not implicitely convertible to void* (per the standard)
        // Check if base addr is 4b-aligned because it's used in MMIO operations.
        bool valid = ( cfg->callback_fault != NULL ) && ( cfg->callback_status != NULL );
        res = valid ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
    }

    return res;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_COMMON_CONFIG_CHECKS_H*/
