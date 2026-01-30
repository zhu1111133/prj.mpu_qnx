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

/** @file aid_wrapper.c
 * Wrapper API functions.
 * This contains the top-level wrapper API function definitions.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/param_checks/aid_register_checks.h>
#include <arm/aid/param_checks/aid_wrapper_config_checks.h>
#include <arm/aid/types/aid_reg_id.h>
#include <arm/aid/wrapper/aid_rbc.h>
#include <arm/aid/wrapper/aid_row.h>

#include "hb_comm_isp.h"

static struct {
    bool initialized;         ///< Whether or not this layer has been initialized.
    aid_wrapper_config_t cfg; ///< Global config copy.
} s_wrp[ISP_IP_MAX] = {0};


// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_wrp_reg_read(uint32_t hw_id, aid_reg_id_t reg_id, uint32_t row, uint32_t col, uint32_t *data )
{
    aid_error_t res = (hw_id < ISP_IP_MAX) ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;

    if ( res == AID_SUCCESS ) {
        res = s_wrp[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;
    }

    if ( res == AID_SUCCESS ) {
        // Check if the parameters are valid.
        bool valid = aid_check_reg_id( reg_id ) == AID_SUCCESS;
        valid = valid && ( aid_check_pointer( data ) == AID_SUCCESS );
        res = valid ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
    }

    if ( res == AID_SUCCESS ) {
        aid_reg_info_t reg_translated = {0};          // 0 init means mode will be illegal, we can check this.
        const aid_reg_info_t *preg = &reg_translated; // By default use the array working reg

        if ( aid_reg_id_is_array( reg_id ) ) {
            aid_reg_arr_info_t const *array = aid_reg_io_get_reg_array( reg_id );
            // translate aid_reg_arr_info_t to aid_reg_info_t,
            // this takes the array LUT and indexes to calculate the final register address and bitfield
            res = aid_reg_io_array_to_reg( array, &reg_translated, row, col );
        } else {
            preg = aid_reg_io_get_reg( reg_id );
        }

        // Currently we do not have any Write only registers in the library. No permission check is needed.

        if ( res == AID_SUCCESS ) {
            // Neither module currently implements a read method. We perform the read directly here.
            // This can only fail on parameter error
            *data = aid_reg_io_read( s_wrp[hw_id].cfg.reg_base_addr, preg->offset_bytes, preg->offset_bits, preg->extra_bits );
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_wrp_reg_write(uint32_t hw_id, aid_reg_id_t reg_id, uint32_t row, uint32_t col, uint32_t data )
{
    aid_error_t res = s_wrp[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( res == AID_SUCCESS ) {
        // Check if the parameters are valid.
        bool valid = aid_check_reg_id( reg_id ) == AID_SUCCESS;
        res = valid ? AID_SUCCESS : AID_ERR_INVALID_PARAMETER;
    }


    if ( res == AID_SUCCESS ) {
        aid_reg_info_t reg_translated = {0};          // 0 init means mode will be illegal, we can check this.
        const aid_reg_info_t *preg = &reg_translated; // By default use the array working reg

        if ( aid_reg_id_is_array( reg_id ) ) {
            aid_reg_arr_info_t const *array = aid_reg_io_get_reg_array( reg_id );
            // translate aid_reg_arr_info_t to aid_reg_info_t,
            // this takes the array LUT and indexes to calculate the final register address and bitfield
            res = aid_reg_io_array_to_reg( array, &reg_translated, row, col );
        } else {
            AID_UNUSED( row ); // Unused when the register is not an array
            AID_UNUSED( col ); // Unused when the register is not an array
            preg = aid_reg_io_get_reg( reg_id );
        }

        if ( ( res == AID_SUCCESS ) && !aid_reg_io_is_writable( preg ) ) {
            res = AID_ERR_INVALID_PERMISSION;
        }

        if ( res == AID_SUCCESS ) {
            // Write to the hardware is performed first. This can only fail on parameter error
            aid_reg_io_write( s_wrp[hw_id].cfg.reg_base_addr, preg->offset_bytes, preg->offset_bits, preg->extra_bits, data );
            // Route the register write to the correct module.
            if ( aid_reg_id_is_row( reg_id ) ) {
                res = aid_row_reg_write(hw_id, preg, data );
            } else if ( aid_reg_id_is_rbc( reg_id ) ) {
                res = aid_rbc_reg_write(hw_id, preg, data );
            } else {
                ; /* No action required */
            }
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
void aid_wrp_reg_update( uint32_t hw_id )
{
    if ( s_wrp[hw_id].initialized ) {
        aid_error_t res_row = aid_row_reg_update( hw_id );
        AID_UNUSED( res_row ); // This can only fail if not started, which cannot be the case here. The initialized
                               // flag will not be set if either ROW or RBC fail to start.

        aid_error_t res_rbc = aid_rbc_reg_update( hw_id );
        AID_UNUSED( res_rbc ); // This can only fail if not started or if aid_reg_io_read fails, which cannot be the
                               // case here. We know this because the only parameter for aid_reg_io_read that could
                               // fail is the base pointer, in which case the module would not have been started.
                               // The initialized flag will not be set if either ROW or RBC fail to start.
    }
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_wrp_reg_start( uint32_t hw_id, const aid_wrapper_config_t *cfg )
{
    aid_error_t res = AID_SUCCESS;

    if ( s_wrp[hw_id].initialized ) {
        // If already initialized, return busy
        res = AID_ERR_BUSY;
    } else {
        // Not initialized, check parameters
        res = aid_check_wrapper_config( cfg );

        if ( res == AID_SUCCESS ) {
            s_wrp[hw_id].cfg = *cfg;
            res = aid_row_start( hw_id, &s_wrp[hw_id].cfg );
        }

        if ( res == AID_SUCCESS ) {
            res = aid_rbc_start( hw_id, &s_wrp[hw_id].cfg );
        }

        if ( res == AID_SUCCESS ) {
            s_wrp[hw_id].initialized = true;
        } else {
            // If start has failed, stop all modules. Only do this if the module is not initilized already.
            aid_rbc_stop( hw_id );
            aid_row_stop( hw_id );
        }
    }


    return res;
}


// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_wrp_reg_stop( uint32_t hw_id )
{
    aid_error_t res = s_wrp[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( res == AID_SUCCESS ) {
        /* Modules can be forcefully stopped.*/
        aid_rbc_stop( hw_id );
        aid_row_stop( hw_id );
        s_wrp[hw_id].initialized = false;
    }

    return res;
}
