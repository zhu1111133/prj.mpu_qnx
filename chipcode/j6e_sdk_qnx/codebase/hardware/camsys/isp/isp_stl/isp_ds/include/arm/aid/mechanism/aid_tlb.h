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

/** @file aid_tlb.h
 * @addtogroup  tlb Top-Level BIST
 * @ingroup mechanism
 * @brief This contains the Top-Level BIST functions.
 * @{
 */

#ifndef ARM_AID_TLB_H
#define ARM_AID_TLB_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Configures MCFE safety slot(s) in TDMF-flex mode with max resolution,
 * then starts the slot(s) and scheduler.
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_BUSY if Frame Generator mode is already initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_tl_frame_gen_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops Frame Generator mode for the module.
 * @returns @ref AID_ERR_NOT_READY if not initialized, @ref AID_SUCCESS otherwise.
 * @note Stops and de-configures safety slot(s), then stops the MCFE scheduler.
 */
aid_error_t aid_tl_frame_gen_stop( uint32_t hw_id );

/**
 * @brief Configure MCFE safety slots in TDMF-fixed mode to reference slot
 * passed on p_cfg_tlb with regular resolution, then start the slots.
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_BUSY if BIST mode is already initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_tl_bist_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops BIST mode for the module.
 * @returns @ref AID_ERR_NOT_READY if not initialized, @ref AID_SUCCESS otherwise.
 * @note Stops and de-configures safety slots, then stops the MCFE scheduler.
 */
aid_error_t aid_tl_bist_stop( uint32_t hw_id );

/**
 * @brief Raises TEST_DONE event callback to an application when all test sets is finished.
 * Swaps test case if it's needed. Do statistic CRC & buffer CRC checks, then raise faults if any.
 * @param evt The type of the event.
 * @param slot_id The ID of the slot.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_NOT_READY if not initialized, @ref AID_SUCCESS otherwise.
 * @note TEST_DONE callback happens only once if it's running in POST mode.
 */
aid_error_t aid_tl_bist_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id );

aid_error_t aid_tlb_prepare_safety_slots_handshake(uint32_t hw_id );
#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_TLB_H*/

/**@}*/