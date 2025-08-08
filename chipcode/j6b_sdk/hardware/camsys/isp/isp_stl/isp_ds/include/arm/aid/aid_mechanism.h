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

/** @file aid_mechanism.h
 * @defgroup mechanism Mechanism API
 * @brief This contains the top-level mechanism API functions.
 * @ingroup aid
 * @{
 */

#ifndef ARM_AID_MECHANISM_H
#define ARM_AID_MECHANISM_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_event_data.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Starts RUNTIME modules flagged on a module_enabled parameter,
 * and starts to deliver events to them.
 * @param module_flag Bitfield list of modules, see @ref aid_module_t.
 * @returns @ref AID_SUCCESS on success.
 * @returns @ref AID_ERR_NOT_READY If the library has not been initialized, returns .
 * @returns @ref aid_error_t Depends on the modules.
 * @note Ignores modules that don't have RUNTIME.
 */
aid_error_t aid_mec_runtime_start(uint32_t hw_id, uint32_t module_flag );

/**
 * @brief Stops RUNTIME modules currently running, and stops delivering events to them.
 * @returns @ref AID_ERR_NOT_READY If the library has not been initialized
 * @returns @ref AID_SUCCESS on success.
 */
aid_error_t aid_mec_runtime_stop( uint32_t hw_id );

/**
 * @brief Starts POST modules flagged on a module_enabled parameter,
 * and starts to deliver events to them.
 * @param module_flag Bitfield list of modules, see @ref aid_module_t.
 * @returns @ref AID_SUCCESS on success.
 * @returns @ref AID_ERR_NOT_READY If the library has not been initialized.
 * @returns @ref aid_error_t Depends on the modules.
 * @note Ignores modules that don't have POST.
 */
aid_error_t aid_mec_post_start(uint32_t hw_id, uint32_t module_flag );

/**
 * @brief Stops POST modules currently running, and stops delivering events to them.
 * @returns @ref AID_ERR_NOT_READY If the library has not been initialized.
 * @returns @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mec_post_stop( uint32_t hw_id );

/**
 * @brief Process an event.
 * @param evt The type of the event.
 * @param slot_id The ID of the slot associated with the event.
 * @param evt_data The event data.
 * @returns @ref AID_SUCCESS on success.
 * @returns @ref AID_ERR_NOT_READY If the library has not been initialized.
 * @returns @ref aid_error_t Depends on the running modules.
 * @note The application must provide the required list of timing events
 * to diagnostic software together with required data via this API,
 * while mechanism modules are running.
 */
aid_error_t aid_mec_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data );

/**
 * @brief Initializes the mechanism API layer.
 * @param cfg The global mechanism configuration structure.
 * @returns @ref AID_ERR_BUSY If the library has already been initialized.
 * @returns @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mec_init( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Deinitializes the mechanism API layer.
 * @returns @ref AID_ERR_NOT_READY if the library has not been initialized.
 * @returns @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mec_deinit( uint32_t hw_id );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_MECHANISM_H*/

/**@}*/