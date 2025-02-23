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

/** @file aid_row.h
 * @addtogroup  row Register Over Write
 * @ingroup wrapper
 * @brief This contains the Register Overwrite functions.
 * @{
 */

#ifndef ARM_AID_ROW_H
#define ARM_AID_ROW_H

#include <arm/aid/types/aid_types.h>

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_reg_id.h>
#include <arm/aid/types/aid_wrapper_config.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Writes a register to the backup table.
 * @param reg Register descriptor
 * @param data Value to write.
 * @returns @ref AID_ERR_NOT_READY if @ref aid_row_start
 * has not been called yet; @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_row_reg_write(uint32_t hw_id, const aid_reg_info_t *reg, uint32_t data );

/**
 * @brief Updates hardware with the backup register table.
 * @returns @ref AID_ERR_NOT_READY if @ref aid_row_start
 * has not been called yet; @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_row_reg_update( uint32_t hw_id );

/**
 * @brief Initalizes the module. Dumps all target registers to the backup register table
 * and starts tracking changes.
 * @param cfg Pointer to the common wrapper configuration.
 * @returns @ref AID_ERR_BUSY if already called;
 * @ref AID_SUCCESS otherwise.
 */
aid_error_t aid_row_start( uint32_t hw_id, const aid_wrapper_config_t *cfg );

/**
 * @brief Deinitializes the module. Stops tracking changes.
 */
void aid_row_stop( uint32_t hw_id );

#ifdef __cplusplus
}
#endif

#endif /*ARM_AID_ROW_H*/

/**@}*/