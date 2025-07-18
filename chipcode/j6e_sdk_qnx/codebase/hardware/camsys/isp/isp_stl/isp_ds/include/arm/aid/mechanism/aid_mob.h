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

/** @file aid_mob.h
 * @addtogroup  mob Module-level BIST
 * @ingroup mechanism
 * @brief This contains the Module-level BIST functions.
 * @{
 */

#ifndef ARM_AID_MOB_H
#define ARM_AID_MOB_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_event_data.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Configures and start the first safety slot to run module-level bist in fault-injection mode.
 * This returns an error when TLB is not enabled when function is called.
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_BUSY if POST already initialized,@ref AID_SUCCESS otherwise.
 * @note Runs fault-injection tests for all module bist modules. Checks fault registers
 * and raises fault-on-callback if not all faults are raised on EOF_BE.
 * Application has to disable masks during the test.
 */
aid_error_t aid_mo_bist_post_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops POST for the module.
 * @returns @ref AID_ERR_NOT_READY if not initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mo_bist_post_stop( uint32_t hw_id );

/**
 * @brief Configures and start the first safety slot to run module-level bist in test mode.
 * This returns an error when TLB is not enabled when function is called.
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_BUSY if RUNTIME already initialized, @ref AID_SUCCESS otherwise.
 * @note  Runs normal module BIST test.
 */
aid_error_t aid_mo_bist_runtime_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops POST for the module.
 * @returns @ref AID_ERR_NOT_READY if not initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mo_bist_runtime_stop( uint32_t hw_id );

/**
 * @brief On EOF_BE, raises TEST_DONE event callback to the application when the full test set is done.
 * Checks if all faults are properly raised on POST mode and raises fault if not.
 * Starts next test if it's running on RUNTIME mode.
 * @param evt The type of the event.
 * @param slot_id The ID of the slot.
 * @param evt_data Event data, controls whether the next task will be in fault-injection mode.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_NOT_READY if not initialized, @ref AID_SUCCESS otherwise.
 * @note TEST_DONE callback happens only once if it's running in POST mode.
 */
aid_error_t aid_mo_bist_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_MOB_H*/

/**@}*/