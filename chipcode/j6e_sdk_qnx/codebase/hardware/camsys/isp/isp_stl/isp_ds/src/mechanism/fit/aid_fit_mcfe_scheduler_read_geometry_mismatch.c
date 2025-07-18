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

/** @file aid_fit_mcfe_scheduler_read_geometry_mismatch.c
 * @details This test will do the following:
 * 1. Set the chosen MCFE slot [X = slot_id] into TDMF mode.
 * 2. Set Raw buffers: Active width or Raw buffers: Active height on the register area different from Top: Active width
 * or Top: Active height on the CDMA [X] area.
 * 3. Start the slot to process the frames.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_read_geometry_mismatch.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_scheduler_read_geometry_mismatch

static struct {
    struct {
        uint32_t active_width;
        uint32_t active_height;
    } reg_backup;

    uint8_t slot;
    void *isp_base;
    void *cdma_base;

    bool corrupted;
    uint32_t counter;
} TEST_CFG = {};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 */
static void aid_fit_mcfe_scheduler_read_geometry_mismatch_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );

    // Back up registers.
    TEST_CFG.reg_backup.active_width = reg_read( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_WIDTH );
    TEST_CFG.reg_backup.active_height = reg_read( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_HEIGHT );

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH, 1U );

    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0U;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_scheduler_read_geometry_mismatch_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_WIDTH, TEST_CFG.reg_backup.active_width );
        reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_HEIGHT, TEST_CFG.reg_backup.active_height );
    }

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH, 1U );
}

/**
 * @brief Event hook for running of the test.
 *
 * @param evt Event
 * @param slot_id slot ID
 * @param evt_data Event data, currently unused.
 * @return #AID_SUCCESS, test has completed with success.
 * @return #AID_ERR_TIMEOUT, test has failed.
 * @return #AID_ERR_NOT_READY, test precondition failure (active faults)
 * @return #AID_ERR_BUSY, test is running.
 */
static aid_error_t aid_fit_mcfe_scheduler_read_geometry_mismatch_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                                const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_SOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( ( !TEST_CFG.corrupted ) &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH ) ==
           0U ) /* fault clear */ ) {
        const uint32_t buffer_width =
            reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, AID_FIT_RAW_BUFFER_INDEX );
        const uint32_t buffer_height =
            reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT, AID_FIT_RAW_BUFFER_INDEX );

        reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_WIDTH, buffer_width + 10U );
        reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_HEIGHT, buffer_height + 10U );
        TEST_CFG.counter = 0; // Reset the counter, successfully injected the fault
        TEST_CFG.corrupted = true;
    }

    if ( ( TEST_CFG.corrupted ) &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH ) != 0U ) ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
        // Timeout has occured.
        ret = AID_ERR_TIMEOUT;
    } else {
        ; // No action needed, busy
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_mcfe_scheduler_read_geometry_mismatch( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_scheduler_read_geometry_mismatch_setup,
        .teardown = aid_fit_mcfe_scheduler_read_geometry_mismatch_teardown,
        .event_handler = aid_fit_mcfe_scheduler_read_geometry_mismatch_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH,
    };
    return &test;
}
