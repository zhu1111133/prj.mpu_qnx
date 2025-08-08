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

/** @file aid_fit_mcfe_scheduler_pq_invalid_slot_mode.c
 * @details
 *   1. Set the chosen MCFE slot [X = slot_id] into TDMF mode.
 *   2. Start the slot to process the frames.
 *   3. Set the Multichannel frontend: Start slot register to 255.
 *   4. Set the Multichannel frontend: Start slot register to [X].
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_pq_invalid_slot_mode.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_mcfe_scheduler_pq_invalid_slot_mode

static struct {
    uint32_t counter;
    struct {
        uint32_t slot_mode;
    } reg_backup;

    uint8_t slot;
    void *isp_base;
    bool corrupted;
} TEST_CFG = {0};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 */
static void aid_fit_mcfe_scheduler_pq_invalid_slot_mode_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    aid_assert( TEST_CFG.slot < REG_ISP_FE_MCFE_SLOT_MODE_SIZE_X );

    TEST_CFG.reg_backup.slot_mode = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot );

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE, 1U );

    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_scheduler_pq_invalid_slot_mode_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, TEST_CFG.reg_backup.slot_mode );
    }

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE, 1U );
}

/**
 * @brief Event hook for running of the test.
 *
 * @param evt Event
 * @param slot_id slot ID
 * @param evt_data Event data, currently unused.
 * @return #AID_SUCCESS, test has completed with success.
 * @return #AID_ERR_TIMEOUT, test has failed.
 * @return #AID_ERR_BUSY, test is running.
 */
static aid_error_t aid_fit_mcfe_scheduler_pq_invalid_slot_mode_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                              const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( !TEST_CFG.corrupted && ( TEST_CFG.slot == slot_id ) ) {
        reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3u /* TDMF - flex */ );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_START_SLOT, 0xffU );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_START_SLOT, TEST_CFG.slot );
        TEST_CFG.corrupted = true;
    }

    if ( TEST_CFG.corrupted &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE ) != 0u ) ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY;
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_mcfe_scheduler_pq_invalid_slot_mode( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_scheduler_pq_invalid_slot_mode_setup,
        .teardown = aid_fit_mcfe_scheduler_pq_invalid_slot_mode_teardown,
        .event_handler = aid_fit_mcfe_scheduler_pq_invalid_slot_mode_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_SCHEDULER_PQ_INVALID_SLOT_MODE,
    };
    return &test;
}
