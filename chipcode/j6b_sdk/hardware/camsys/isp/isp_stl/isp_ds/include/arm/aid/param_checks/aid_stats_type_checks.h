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

/** @file aid_stats_type_checks.h
 * Stats type checks.
 * This contains private stats type check functions.
 */

#ifndef ARM_PRIVATE_AID_STAT_TYPE_CHECKS_H
#define ARM_PRIVATE_AID_STAT_TYPE_CHECKS_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_stats_type.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if a stats type is valid.
 * @param stats_type Stats type.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_stats_type( aid_stats_type_t stats_type )
{
    return ( (uint32_t)stats_type < (uint32_t)AID_STATS_TYPE_MAX ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_STAT_TYPE_CHECKS_H*/