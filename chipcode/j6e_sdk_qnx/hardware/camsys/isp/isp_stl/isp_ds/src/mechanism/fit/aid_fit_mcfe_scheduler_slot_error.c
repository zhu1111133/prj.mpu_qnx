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

/** @file aid_fit_mcfe_scheduler_slot_error.c
 * 1. Set the chosen MCFE slot [X = slot_id] to any mode.
 * 2. Set Multichannel frontend: Slot cfg size [N] on the register area to zero.
 * 3. Start the slot to process the frames.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_slot_error.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_scheduler_slot_error

static struct {
    void *isp_base;

    struct {
        uint32_t slot_cfg_size;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
} TEST_CFG = {0};


static void aid_fit_mcfe_scheduler_slot_error_clear_faults( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_SLOT_ERROR, 1U );
}

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 * @warning Currently the POST scheduler only makes use of one buffer, this means only one of the fault channels will be
 * triggered.
 */
static void aid_fit_mcfe_scheduler_slot_error_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.counter = 0;

    aid_assert( TEST_CFG.slot < REG_ISP_FE_MCFE_SLOT_CFG_SIZE_SIZE_X );

    // Backup register
    TEST_CFG.reg_backup.slot_cfg_size =
        reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_SIZE, TEST_CFG.slot );

    // Clear fault
    aid_fit_mcfe_scheduler_slot_error_clear_faults();

    // Inject
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_SIZE, TEST_CFG.slot, 0U );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_scheduler_slot_error_teardown( void )
{
    // restore register
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_SIZE, TEST_CFG.slot,
                      TEST_CFG.reg_backup.slot_cfg_size );

    // Clear fault
    aid_fit_mcfe_scheduler_slot_error_clear_faults();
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
static aid_error_t aid_fit_mcfe_scheduler_slot_error_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                    const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    const uint32_t fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_SLOT_ERROR );

    if ( fault != 0u ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY;
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_mcfe_scheduler_slot_error( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_scheduler_slot_error_setup,
        .teardown = aid_fit_mcfe_scheduler_slot_error_teardown,
        .event_handler = aid_fit_mcfe_scheduler_slot_error_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_SCHEDULER_SLOT_ERROR,
        .is_recovery_required = true,
    };
    return &test;
}
