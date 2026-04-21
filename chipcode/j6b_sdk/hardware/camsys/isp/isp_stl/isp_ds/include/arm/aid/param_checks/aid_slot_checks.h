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

/** @file aid_slot_checks.h
 * Slot checks.
 * This contains private slot check functions.
 */

#ifndef ARM_PRIVATE_AID_SLOT_CHECKS_H
#define ARM_PRIVATE_AID_SLOT_CHECKS_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Check if the given slot ID is valid.
 * @param slot_id Slot ID to check.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_slot_id( uint8_t slot_id )
{
    return ( slot_id < AID_NUM_SLOTS ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_SLOT_CHECKS_H*/