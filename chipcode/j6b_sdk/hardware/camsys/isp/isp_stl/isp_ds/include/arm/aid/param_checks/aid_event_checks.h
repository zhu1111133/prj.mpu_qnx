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

/** @file aid_event_checks.h
 * Event checks.
 * This contains private event check functions.
 * @ingroup param_check
 */

#ifndef ARM_PRIVATE_AID_EVENT_CHECKS_H
#define ARM_PRIVATE_AID_EVENT_CHECKS_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

// coverity[misra_c_2012_rule_8_7_violation], part of the private API
/**
 * @brief Checks if an event ID is valid.
 * @param evt Event ID.
 * @returns @ref AID_SUCCESS if valid, @ref AID_ERR_INVALID_PARAMETER otherwise.
 * @ingroup param_check
 */
static inline aid_error_t aid_check_event_id( aid_event_t evt )
{
    return ( (uint32_t)evt < (uint32_t)AID_EVT_MAX ) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
}

#ifdef __cplusplus
}
#endif

#endif /*ARM_PRIVATE_AID_EVENT_CHECKS_H*/
