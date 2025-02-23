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

/** @file aid_cpc.h
 * @addtogroup  cpc Config Path Checker
 * @ingroup mechanism
 * @brief This contains the Config Path Check functions.
 * @{
 */

#ifndef ARM_AID_CPC_H
#define ARM_AID_CPC_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_event.h>
#include <arm/aid/types/aid_mechanism_config.h>
#include <arm/aid/types/aid_types.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Writes predefined values on predefined address range of a register.
 * CPC will work on top of TLB POST, but start function must be called before TLB's one.
 * @param cfg Pointer to the common mechanism configuration structure.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_BUSY if already initialized, @ref AID_SUCCESS otherwise.
 * @note The predefined address be under the configured CDMA unit,and predefined values
 * must be different from the ones on CDMA so that it can be seen when it's not properly overwritten.
 */
aid_error_t aid_config_path_check_post_start( uint32_t hw_id, const aid_mechanism_config_t *cfg );

/**
 * @brief Stops POST for the module.
 * @returns @ref AID_ERR_NOT_READY if the module has not
 * been initialized, @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_config_path_check_post_stop( uint32_t hw_id );

/**
 * @brief Reads from a predefined address and check if the values match the ones on CDMA.
 * Raises a fault if they don't match or are not properly written.
 * @param evt The type of the event.
 * @param slot_id The ID of the slot.
 * @returns @ref AID_ERR_INVALID_PARAMETER if the parameters are invalid,
 * @ref AID_ERR_NOT_READY if the module has not been initialized,
 * @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_config_path_check_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_CPC_H*/

/**@}*/