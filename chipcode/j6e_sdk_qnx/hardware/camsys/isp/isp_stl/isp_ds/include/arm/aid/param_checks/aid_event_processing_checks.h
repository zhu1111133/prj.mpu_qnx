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

/** @file aid_event_processing_checks.h
 * Event checks.
 * This contains private event handling check functions.
 */

#ifndef ARM_PRIVATE_AID_EVENT_PROCESSING_CHECKS_H
#define ARM_PRIVATE_AID_EVENT_PROCESSING_CHECKS_H

#include <arm/aid/param_checks/aid_event_checks.h>
#include <arm/aid/param_checks/aid_pointer_checks.h>
#include <arm/aid/param_checks/aid_slot_checks.h>
#include <arm/aid/types/aid_event_data.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if the parameters to aid_*_process_event are valid.
 * @param evt Event ID.
 * @param slot_id The ID of the slot.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_event_processing_args2( aid_event_t evt, uint8_t slot_id )
{
    bool valid = aid_check_event_id( evt ) == AID_SUCCESS;
    valid = valid && ( aid_check_slot_id( slot_id ) == AID_SUCCESS );

    return valid ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if the parameters to aid_*_process_event are valid (with data pointer).
 * @param evt Event ID.
 * @param slot_id The ID of the slot.
 * @param evt_data Event data.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 */
static inline aid_error_t aid_check_event_processing_args3( aid_event_t evt, uint8_t slot_id,
                                                            const aid_event_data_t *evt_data )
{
    bool valid = aid_check_event_processing_args2( evt, slot_id ) == AID_SUCCESS;
    valid = valid && ( aid_check_pointer( evt_data ) == AID_SUCCESS );

    return valid ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_EVENT_PROCESSING_CHECKS_H*/