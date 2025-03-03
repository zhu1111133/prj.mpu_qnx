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

/** @file aid_fit_ic_vclk2_address_range.c
 * @details
 * 1. Set write units of the target slot to 0x4000_0000.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_ic_vclk2_address_range.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_ic_vclk2_address_range

static struct {
    struct {
        uint32_t write_units;
    } reg_backup;

    uint8_t slot;
    void *isp_base;

    bool corrupted;

    uint32_t counter;
} TEST_CFG = {};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 */
static void aid_fit_ic_vclk2_address_range_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );

    // Back up registers.
    TEST_CFG.reg_backup.write_units =
        reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, TEST_CFG.slot );

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE, 1U );

    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_ic_vclk2_address_range_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, TEST_CFG.slot,
                          TEST_CFG.reg_backup.write_units );
    }

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE, 1U );
    // Below fault signals is also asserted when fault injected
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_VCLK_TOP_FAULT_S_ADDRESS_RANGE, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE, 1U );
}

/**
 * @brief Event hook for running of the test.
 *
 * @param evt Event
 * @param slot_id slot ID
 * @param evt_data Event data, currently unused.
 * @return #AID_SUCCESS, test has completed with success.
 * @return #AID_ERR_TIMEOUT, test has failed.
 * @return #AID_ERR_NOT_READY, test preconditions failure (faults active).
 * @return #AID_ERR_BUSY, test is running.
 */
static aid_error_t aid_fit_ic_vclk2_address_range_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                 const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( TEST_CFG.slot == slot_id ) {

        if ( evt == AID_EVT_SOF_BE ) {
            TEST_CFG.counter++;
        }

        if ( !TEST_CFG.corrupted ) {
            if ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE ) != 0u ) {
                ret = AID_ERR_NOT_READY;
            } else {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, TEST_CFG.slot, 0x40000000U );
                TEST_CFG.corrupted = true;
                ret = AID_ERR_BUSY;
            }
        }
    }

    if ( TEST_CFG.corrupted ) {
        if ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE ) != 0u ) {
            ret = AID_SUCCESS;
        } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
            ret = AID_ERR_TIMEOUT;
        } else {
            ret = AID_ERR_BUSY;
        }
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_ic_vclk2_address_range( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_ic_vclk2_address_range_setup,
        .teardown = aid_fit_ic_vclk2_address_range_teardown,
        .event_handler = aid_fit_ic_vclk2_address_range_event_handler,
        .fault = AID_SW_FAULT_FIT_IC_VCLK2_ADDRESS_RANGE,
    };
    return &test;
}
