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

/** @file aid_rbc.h
 * @addtogroup rbc Register Buffer CRC
 * @ingroup wrapper
 * @brief This contains the Register Buffer CRC checker functions.
 * @{
 */

#ifndef ARM_AID_RBC_H
#define ARM_AID_RBC_H


#ifdef __cplusplus
extern "C" {
#endif

#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_types.h>
#include <arm/aid/types/aid_wrapper_config.h>


/**
 * @brief Update the output buffer configuration CRC.
 * @param reg Register descriptor
 * @param data Value to write.
 * @returns #AID_ERR_NOT_READY if module has not been started.
 * @returns #AID_ERR_INVALID_PARAMETER if invalid register ID has been given.
 * @returns #AID_SUCCESS If the backup table has been correctly updated.
 */
aid_error_t aid_rbc_reg_write( uint32_t hw_id, const aid_reg_info_t *reg, uint32_t data );

/**
 * @brief  Compute the CRC if needed, compare CRC to hardware generated value.
 *
 * @returns #AID_ERR_NOT_READY #aid_rbc_start has not been called yet.
 * @returns #AID_SUCCESS if the hardware CRC matches the table.
 * @returns #AID_ERR_CRC_MISMATCH if the hardware CRC does not match the table, in this case the module will re-write
 * the out buffer configuration using the local backup.
 *
 * @details This function expects to be called on the correct timing such that the hardware CRC value is ready for
 * reading.
 *
 * @attention Raises #AID_SW_FAULT_RBC_CRC_MISMATCH when HW CRC does not match cache.
 * @attention Raises #AID_SW_FAULT_RBC_CRC_UNAVAILABLE when HW CRC is not available.
 *
 */
aid_error_t aid_rbc_reg_update( uint32_t hw_id );

/**
 * @brief Initializes the module. Calculates the initial value of the CRC of the buffer configuration
 * and starts tracking changes.
 * @param cfg Pointer to the common wrapper configuration.
 * @returns @ref AID_ERR_BUSY if already called;
 * @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_rbc_start( uint32_t hw_id, const aid_wrapper_config_t *cfg );

/**
 * @brief Deinitializes the module. Stops updating the internal CRC.
 */
void aid_rbc_stop( uint32_t hw_id );


#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_RBC_H*/

/**@}*/