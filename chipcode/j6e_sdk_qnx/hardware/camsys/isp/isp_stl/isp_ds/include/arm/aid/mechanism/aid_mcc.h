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

/** @file aid_mcc.h
 * @addtogroup  mcc MCFE CRC Checker
 * @ingroup mechanism
 * @brief This contains the MCFE CRC functions.
 * @{
 */

#ifndef ARM_AID_MCC_H
#define ARM_AID_MCC_H

#include <arm/aid/mechanism/aid_mcc_queue.h>
#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_event_data.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initializes 4 circular queues for each input
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_BUSY if already initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mcfe_crc_runtime_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops RUNTIME for the module.
 * @returns @ref AID_ERR_NOT_READY if the module has not
 * been initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mcfe_crc_runtime_stop( uint32_t hw_id );

/**
 * @brief On EOF FE, reads the input CRC and enqueues it onto the corresponding queue.
 * On EOF BE, reads the input CRC and check if its in the head of any input queue.
 * @param evt The type of the event.
 * @param slot_id The ID of the slot.
 * @param evt_data Event data.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_NOT_READY if the module has not been initialized,
 * @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_mcfe_crc_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_MCC_H*/

/**@}*/