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

/** @file aid_fit.h
 * @addtogroup  fit Fault Interrupt Test
 * @ingroup mechanism
 * @brief API for the fault interrupt test post module.
 * @{
 */

#ifndef ARM_AID_FIT_H
#define ARM_AID_FIT_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_event_data.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Starts FIT POST module.
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns #AID_ERR_BUSY if already initialized
 * @returns #AID_SUCCESS otherwise.
 */
aid_error_t aid_fit_post_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops POST for the module.
 * @returns #AID_ERR_NOT_READY if the module has not
 * been initialized
 * @returns #AID_SUCCESS otherwise.
 */
aid_error_t aid_fit_post_stop( uint32_t hw_id );

/**
 * @brief FIT event hook.
 * @param evt The type of the event.
 * @param slot_id The ID of the slot.
 * @param evt_data Event data.
 * @returns #AID_ERR_INVALID_PARAMETER if the parameters are invalid
 * @returns #AID_ERR_NOT_READY if the module has not been initialized,
 * @returns #AID_SUCCESS otherwise.
 * @warning This function will block during recovery. Ensure that your system either has interrupt preemption enabled or
 * is capable of dealing with the maximum timeout period for the recovery to take place.
 * @details In normal operation this hook runs each FIT test case. Some of the test cases may require the ISP to be
 * recovered for which a small state machine is used, this is called the recovery state machine and is a blocking
 * process.
 */
aid_error_t aid_fit_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_FIT_H*/

/**@}*/