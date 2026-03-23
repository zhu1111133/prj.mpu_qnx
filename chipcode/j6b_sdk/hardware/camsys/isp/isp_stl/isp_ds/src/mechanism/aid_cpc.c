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

/** @file aid_cpc.c
 * CPC functions.
 * This contains the Config Path Check function definitions.
 * @details
 *  - CPC runs on top of TLB slot
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/mechanism/aid_cpc.h>
#include <arm/aid/param_checks/aid_event_processing_checks.h>
#include <arm/aid/param_checks/aid_mechanism_config_checks.h>
#include <arm/aid/types/aid_event.h>

#include "hb_comm_isp.h"

#define AID_CPC_CONFIG_OFFSET ( 0x18000U ) /**! Offset from base address to start comparison. */
#define AID_CPC_SAMPLE_LONG_WORDS                                                                                      \
    ( 16U ) /**! Number of registers to compare. AXI transfer size for CDMA upload is 256 bits as per RTL, 32 bytes,   \
               at minimum we need to test 8 registers.  */
#define AID_CPC_SAMPLE_PATTERN ( 0xAAAAAAAAU ) /**! Pattern to use for the sample data. */
#define AID_CPC_TEST_COUNT ( 1U )              /**! Number of frames to perform the comparison */
#define AID_CPC_EVENT                                                                                                  \
    ( AID_EVT_SOF_BE )             /**! CPC runs on SOF BE, at this point all CDMA operations should be completed. */
#define AID_CPC_SAFETY_SLOT ( 0u ) /**! Slot index for safety slot on which CPC will run */

/**
 * @brief Local module configuration for CPC
 */
static struct {
    const aid_mechanism_config_t *mech_cfg; ///< Stores pointer to mechanism config.
    void *cdma_base;                        ///< Pointer to virtual memory where context data is stored.
    const void *isp_base;                   ///< Pointer to remapped ISP register memory
    uint8_t slot_id;                        ///< Slot ID used to run CPC on
    uint8_t test_number;                    ///< Test counter, notifies user at AID_CPC_TEST_COUNT
    bool initialized;                       ///< Whether or not the module has been initialized.
} s_cpc[ISP_IP_MAX] = {0};

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_config_path_check_post_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // Check if the parameters are valid.
    aid_error_t res = aid_check_mechanism_config( cfg );

    if ( AID_SUCCESS == res ) {
        if ( s_cpc[hw_id].initialized == false ) {
            s_cpc[hw_id].mech_cfg = cfg;
            s_cpc[hw_id].slot_id = cfg->ref_slot_id + AID_CPC_SAFETY_SLOT;
            s_cpc[hw_id].isp_base = cfg->isp_base_vaddr;
            s_cpc[hw_id].cdma_base = cfg->slots[AID_CPC_SAFETY_SLOT].slot_cdma_vaddr; // Area from which CDMA should copy from

            for ( uint32_t reg = 0; reg < AID_CPC_SAMPLE_LONG_WORDS; reg++ ) {
                const uint32_t offset = AID_CPC_CONFIG_OFFSET + ( reg << 2U );
                aid_reg_io_write( s_cpc[hw_id].cdma_base, offset, 0, 31, AID_CPC_SAMPLE_PATTERN );
            }

            s_cpc[hw_id].test_number = 0;
            s_cpc[hw_id].initialized = true;
        } else {
            res = AID_ERR_BUSY;
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_config_path_check_post_stop( uint32_t hw_id )
{
    aid_error_t res = AID_SUCCESS;

    if ( s_cpc[hw_id].initialized ) {
        s_cpc[hw_id].initialized = false;
    } else {
        res = AID_ERR_NOT_READY;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_config_path_check_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id )
{
    // Check if the parameters are valid.
    aid_error_t res = aid_check_event_processing_args2( evt, slot_id );

    if ( ( res == AID_SUCCESS ) && s_cpc[hw_id].initialized ) {

        if ( ( evt == AID_CPC_EVENT ) && ( slot_id == s_cpc[hw_id].slot_id ) ) {
            // 1. Check if reg_base matches ctx_base
            for ( uint32_t reg = 0; reg < AID_CPC_SAMPLE_LONG_WORDS; reg++ ) {

                // Memory offset is common to both memory regions.
                const uint32_t offset = AID_CPC_CONFIG_OFFSET + ( reg << 2U );

                const uint32_t ddr_word = aid_reg_io_read( s_cpc[hw_id].cdma_base, offset, 0, 31 );
                const uint32_t reg_word = aid_reg_io_read( s_cpc[hw_id].isp_base, offset, 0, 31 );


                // 2. Raise fault if reg does not match ddr
                if ( ddr_word != reg_word ) { // Note that we inited these values to be the inverse of each other, if
                                              // the read does fail (which cannot happen) this will raise a fault.
                    s_cpc[hw_id].mech_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_CPC_FAIL_ON_CDMA_WRITE );
                    break; // No further checks are needed.
                }

                // 3. Invert the sample space.
                aid_reg_io_write( s_cpc[hw_id].cdma_base, offset, 0, 31, ~ddr_word );
            }

            // 4. Check if test done.
            if ( s_cpc[hw_id].test_number >= AID_CPC_TEST_COUNT ) {
                s_cpc[hw_id].mech_cfg->common.callback_status( hw_id, AID_MOD_CPC, AID_MODSTATUS_TEST_DONE );
            } else {
                // 5. Increment test_number
                s_cpc[hw_id].test_number++;
            }
        }
    }

    return res;
}
