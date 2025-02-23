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

/** @file aid_wrapper.h
 * @defgroup wrapper Wrapper API
 * @brief This contains the top-level wrapper API functions.
 * @ingroup aid
 * @{
 */

#ifndef ARM_AID_WRAPPER_H
#define ARM_AID_WRAPPER_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_reg_id.h>
#include <arm/aid/types/aid_types.h>
#include <arm/aid/types/aid_wrapper_config.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Reads a hardware register.
 * @param[in] reg_id Register ID.
 * @param row Row index for 1D and 2D array registers, disregarded when a register is not an array
 * @param col Column index for  2D array registers, disregarded when a register is not an array or is a 1D array
 * @param[out] data Pointer to put the read register to.
 * @returns @ref AID_ERR_NOT_READY if @ref aid_wrp_reg_start
 * has not been called yet; @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_wrp_reg_read( uint32_t hw_id, aid_reg_id_t reg_id, uint32_t row, uint32_t col, uint32_t *data );

/**
 * @brief Writes a hardware register, then read back.
 * Raises a fault if the read-back data is different from
 * what was written. If they match, update the register backup table.
 * @param reg_id Register ID.
 * @param row Row index for 1D and 2D array registers, disregarded when a register is not an array
 * @param col Column index for  2D array registers, disregarded when a register is not an array or is a 1D array
 * @param data Value to write.
 * @returns @ref AID_ERR_NOT_READY if @ref aid_wrp_reg_start
 * has not been called yet; @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_wrp_reg_write( uint32_t hw_id, aid_reg_id_t reg_id, uint32_t row, uint32_t col, uint32_t data );

/**
 * @brief Updates hardware with the backup register table.
 */
void aid_wrp_reg_update( uint32_t hw_id );

/**
 * @brief Dumps all target registers to the backup register table
 * and starts tracking changes.
 * @param cfg Pointer to the common wrapper configuration.
 * @returns @ref AID_ERR_BUSY if @ref aid_wrp_reg_start
 * has already been called; @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_wrp_reg_start( uint32_t hw_id, const aid_wrapper_config_t *cfg );

/**
 * @brief Stops tracking changes.
 * @returns @ref AID_ERR_NOT_READY if @ref aid_wrp_reg_start
 * has not been called yet; @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_wrp_reg_stop( uint32_t hw_id );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_WRAPPER_H*/

/**@}*/