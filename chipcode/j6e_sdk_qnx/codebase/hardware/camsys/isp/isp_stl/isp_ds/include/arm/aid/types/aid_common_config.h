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

/** @file aid_common_config.h
 * Common configuration.
 * This contains the common configuration structure.
 *  @ingroup types
 */

#ifndef ARM_AID_COMMON_CONFIG_H
#define ARM_AID_COMMON_CONFIG_H

#include <arm/aid/types/aid_fault.h>
#include <arm/aid/types/aid_module.h>
#include <arm/aid/types/aid_module_status.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Fault callback function pointer type.
 * @param fault The type of the fault.
 * @ingroup types
 */
typedef void ( *aid_callback_fault_t )(uint32_t hw_id, uint8_t slot_id, aid_fault_t fault );

/**
 * @brief Module stauts callback function pointer type.
 * @param module_id The ID of the module for which the status event is raised.
 * @param module_status The status event type.
 * @ingroup types
 */
typedef void ( *aid_callback_status_t )(uint32_t hw_id, aid_module_t module_id, aid_fault_t module_status );

/**
 * @brief  General library configuration structure type.
 * @ingroup types
 */
// coverity[definition]
typedef struct {
    aid_callback_fault_t callback_fault;   ///< Fault callback.
    aid_callback_status_t callback_status; ///< Module status event callback.
} aid_common_config_t;

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_COMMON_CONFIG_H*/