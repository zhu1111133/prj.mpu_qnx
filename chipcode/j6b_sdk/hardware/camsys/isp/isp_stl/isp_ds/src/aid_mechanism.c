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

/** @file aid_mechanism.c
 * Mechanism API functions.
 * This contains the top-level mechanism API function definitions.
 */

#include <arm/aid/aid_mechanism.h>
#include <arm/aid/param_checks/aid_event_processing_checks.h>
#include <arm/aid/param_checks/aid_mechanism_config_checks.h>

#include <arm/aid/mechanism/aid_cpc.h>
#include <arm/aid/mechanism/aid_fit.h>
#include <arm/aid/mechanism/aid_mcc.h>
#include <arm/aid/mechanism/aid_mob.h>
#include <arm/aid/mechanism/aid_tlb.h>
#include "hb_comm_isp.h"
#include "isp.h"


static struct {
    bool initialized;           ///< Whether or not this layer has been initialized.
    aid_mechanism_config_t cfg; ///< Global config copy.
    uint32_t runtime_bitfield;  ///< Modules for which RUNTIME has been started.
    uint32_t post_bitfield;     ///< Modules for which RUNTIME has been started.
} s_mec[ISP_IP_MAX];

/**
 * @brief Tests if a given module ID is in a bitmask.
 * @param module_flag Bitmask.
 * @param module_id The module ID to test.
 * @returns True if and only if it is present.
 */
static inline bool aid_test_module_flag( uint32_t module_flag, aid_module_t module_id )
{
    uint32_t mask = (uint32_t)1u << ( (uint32_t)module_id );
    return ( module_flag & mask ) != 0u;
}

/// Common code for runtime start
static inline void aid_mec_update_module_start_runtime(uint32_t hw_id, aid_module_t module_id, aid_error_t res )
{
    if ( res == AID_SUCCESS ) {
        s_mec[hw_id].runtime_bitfield |= (uint32_t)1u << ( (uint32_t)module_id );
        s_mec[hw_id].cfg.common.callback_status( hw_id, module_id, AID_MODSTATUS_STARTED );
    } else {
        s_mec[hw_id].cfg.common.callback_status( hw_id, module_id, AID_MODSTATUS_NOT_AVAILABLE );
    }
}

/// Common code for runtime stop
static inline void aid_mec_update_module_stop_runtime( uint32_t hw_id, aid_module_t module_id )
{
    s_mec[hw_id].runtime_bitfield &= ~( (uint32_t)1u << ( (uint32_t)module_id ) );
}

/// Common code for post start
static inline void aid_mec_update_module_start_post( uint32_t hw_id, aid_module_t module_id, aid_error_t res )
{
    if ( res == AID_SUCCESS ) {
        s_mec[hw_id].post_bitfield |= (uint32_t)1u << ( (uint32_t)module_id );
        s_mec[hw_id].cfg.common.callback_status( hw_id, module_id, AID_MODSTATUS_STARTED );
    } else {
        s_mec[hw_id].cfg.common.callback_status( hw_id, module_id, AID_MODSTATUS_NOT_AVAILABLE );
    }
}

/// Common code for post start with no callback
static inline void aid_mec_update_module_start_post_silent( uint32_t hw_id, aid_module_t module_id, aid_error_t res )
{
    if ( res == AID_SUCCESS ) {
        s_mec[hw_id].post_bitfield |= (uint32_t)1u << ( (uint32_t)module_id );
    }
}

/// Common code for runtime stop
static inline void aid_mec_update_module_stop_post( uint32_t hw_id, aid_module_t module_id )
{
    s_mec[hw_id].post_bitfield &= ~( (uint32_t)1u << ( (uint32_t)module_id ) );
}

/**
 * @brief Combines two error codes in a way only the first error is kept.
 * @param first_err First error code.
 * @param res Subsequent error code.
 * @returns If first_err is @ref AID_SUCCESS, returns res, otherwise first_err
 */
static inline aid_error_t aid_combine_dispatch_err( aid_error_t first_err, aid_error_t res )
{
    return ( first_err == AID_SUCCESS ) ? res : first_err;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_runtime_start(uint32_t hw_id, uint32_t module_flag )
{
    aid_error_t res = s_mec[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;
    aid_error_t first_err = res;
    if ( res == AID_SUCCESS ) {
        // Start TLB first as MOB depends on it
        if ( aid_test_module_flag( module_flag, AID_MOD_TLB ) ) {
            res = aid_tl_bist_start( hw_id, &s_mec[hw_id].cfg );
            aid_mec_update_module_start_runtime( hw_id, AID_MOD_TLB, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }

        if ( aid_test_module_flag( module_flag, AID_MOD_MOB ) ) {
            // MOB works on top of TLB, so TLB must be started before calling MOB start
            if ( aid_test_module_flag( s_mec[hw_id].runtime_bitfield, AID_MOD_TLB ) ) {
                res = aid_mo_bist_runtime_start( hw_id, &s_mec[hw_id].cfg );
            } else {
                res = AID_ERR_NOT_READY;
            }

            aid_mec_update_module_start_runtime( hw_id, AID_MOD_MOB, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }

        if ( aid_test_module_flag( module_flag, AID_MOD_MCC ) ) {
            res = aid_mcfe_crc_runtime_start( hw_id, &s_mec[hw_id].cfg );
            aid_mec_update_module_start_runtime( hw_id, AID_MOD_MCC, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }
    }

    return first_err;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_runtime_stop( uint32_t hw_id )
{
    aid_error_t res = s_mec[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;
    aid_error_t res2;

    /*
     * Modules can be forcefully stopped.
     * This means that modules post/runtime stop functions can only return
     * either AID_SUCCESS or AID_MODULE_NOT_READY (latter can't happen here).
     * This makes the return values unused.
     */
    if ( res == AID_SUCCESS ) {
        if ( aid_test_module_flag( s_mec[hw_id].runtime_bitfield, AID_MOD_MOB ) ) {
            res2 = aid_mo_bist_runtime_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_runtime( hw_id, AID_MOD_MOB );
        }

        // Stop TLB last as MOB depends on it
        if ( aid_test_module_flag( s_mec[hw_id].runtime_bitfield, AID_MOD_TLB ) ) {
            res2 = aid_tl_bist_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_runtime( hw_id, AID_MOD_TLB );
        }

        if ( aid_test_module_flag( s_mec[hw_id].runtime_bitfield, AID_MOD_MCC ) ) {
            res2 = aid_mcfe_crc_runtime_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_runtime( hw_id, AID_MOD_MCC );
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_post_start(uint32_t hw_id, uint32_t module_flag )
{
    aid_error_t res = s_mec[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;
    aid_error_t first_err = res;
    if ( res == AID_SUCCESS ) {

        // Check if CPC, MOB or FIT is requested and start TLB Frame Generator
        if ( aid_test_module_flag( module_flag, AID_MOD_CPC ) || aid_test_module_flag( module_flag, AID_MOD_MOB ) ||
             aid_test_module_flag( module_flag, AID_MOD_FIT ) ) {

            res = aid_tl_frame_gen_start( hw_id, &s_mec[hw_id].cfg );
            aid_mec_update_module_start_post_silent( hw_id, AID_MOD_TLB, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }

        if ( aid_test_module_flag( module_flag, AID_MOD_CPC ) ) {
            // CPC works on top of TLB Frame Generator so it must be started here
            if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_TLB ) ) {
                res = aid_config_path_check_post_start( hw_id, &s_mec[hw_id].cfg );
            } else {
                res = AID_ERR_NOT_READY;
            }

            aid_mec_update_module_start_post( hw_id, AID_MOD_CPC, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }

        if ( aid_test_module_flag( module_flag, AID_MOD_MOB ) ) {
            // MOB works on top of TLB Frame Generator so it must be started here
            if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_TLB ) ) {
                res = aid_mo_bist_post_start( hw_id, &s_mec[hw_id].cfg );
            } else {
                res = AID_ERR_NOT_READY;
            }

            aid_mec_update_module_start_post( hw_id, AID_MOD_MOB, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }

        if ( aid_test_module_flag( module_flag, AID_MOD_FIT ) ) {
            // MOB works on top of TLB Frame Generator so it must be started here
            if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_TLB ) ) {
                res = aid_fit_post_start( hw_id, &s_mec[hw_id].cfg );
            } else {
                res = AID_ERR_NOT_READY;
            }

            aid_mec_update_module_start_post( hw_id, AID_MOD_FIT, res );
            first_err = aid_combine_dispatch_err( first_err, res );
        }
    }

    return first_err;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_post_stop( uint32_t hw_id )
{
    /*
     * Modules can be forcefully stopped.
     * This means that modules post/runtime stop functions can only return
     * either AID_SUCCESS or AID_MODULE_NOT_READY (latter can't happen here).
     * This makes the return values unused.
     */
    aid_error_t res = s_mec[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;
    aid_error_t res2;
    if ( res == AID_SUCCESS ) {
        // CPC works on top of TLB
        if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_CPC ) ) {
            res2 = aid_config_path_check_post_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_post( hw_id, AID_MOD_CPC );
        }

        if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_MOB ) ) {
            res2 = aid_mo_bist_post_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_post( hw_id, AID_MOD_MOB );
        }

        if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_FIT ) ) {
            res2 = aid_fit_post_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_post( hw_id, AID_MOD_FIT );
        }

        // CPC, MOB and FIT are stopped here so we can stop TLB Frame Generator
        if ( aid_test_module_flag( s_mec[hw_id].post_bitfield, AID_MOD_TLB ) ) {
            res2 = aid_tl_frame_gen_stop( hw_id );
            AID_UNUSED( res2 );
            aid_mec_update_module_stop_post( hw_id, AID_MOD_TLB );
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    // Check if the parameters are valid.
    aid_error_t res = s_mec[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( res == AID_SUCCESS ) {
        res = aid_check_event_processing_args3( evt, slot_id, evt_data );
    }

    aid_error_t first_err = res;


    // Dispatch
    if ( res == AID_SUCCESS ) {
        res = aid_config_path_check_process_event( hw_id, evt, slot_id );
        first_err = aid_combine_dispatch_err( first_err, res );

        //res = aid_mcfe_crc_process_event( hw_id, evt, slot_id, evt_data );
        //first_err = aid_combine_dispatch_err( first_err, res );

        res = aid_tl_bist_process_event( hw_id, evt, slot_id );
        first_err = aid_combine_dispatch_err( first_err, res );

        res = aid_mo_bist_process_event( hw_id, evt, slot_id, evt_data );
        first_err = aid_combine_dispatch_err( first_err, res );

        res = aid_fit_process_event( hw_id, evt, slot_id, evt_data );
        first_err = aid_combine_dispatch_err( first_err, res );
    }

    return first_err;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_init( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // Check if the parameters are valid.
    // If already initialized, return an error.
    aid_error_t res = s_mec[hw_id].initialized ? AID_ERR_BUSY : AID_SUCCESS;

    if ( res == AID_SUCCESS ) {
        res = aid_check_mechanism_config( cfg );
    }

    if ( res == AID_SUCCESS ) {
        s_mec[hw_id].cfg = *cfg;
        s_mec[hw_id].runtime_bitfield = 0;
        s_mec[hw_id].post_bitfield = 0;
        s_mec[hw_id].initialized = true;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mec_deinit( uint32_t hw_id )
{
    aid_error_t res = s_mec[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;
    aid_error_t res2;

    if ( res == AID_SUCCESS ) {
        // Note: this is no-op if stop functions have already been called.

        /*
         * Modules can be forcefully stopped.
         * This means that modules post/runtime stop functions can only return
         * either AID_SUCCESS or AID_MODULE_NOT_READY (latter can't happen here).
         * This makes the return values unused.
         */
        res2 = aid_mec_runtime_stop( hw_id );
        AID_UNUSED( res2 );
        res2 = aid_mec_post_stop( hw_id );
        AID_UNUSED( res2 );

        s_mec[hw_id].initialized = false;
    }

    return res;
}