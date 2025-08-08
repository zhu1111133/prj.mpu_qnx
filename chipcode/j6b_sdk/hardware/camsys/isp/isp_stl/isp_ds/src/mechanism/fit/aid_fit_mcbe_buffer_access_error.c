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

/** @file aid_fit_mcbe_buffer_access_error.c
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_buffer_access_error.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcbe_buffer_access_error

static struct {
    void *isp_base;

    struct {
        uint32_t buffer_valid;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    bool corrupted;
} TEST_CFG = {0};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 */
static void aid_fit_mcbe_buffer_access_error_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0;

    // back up register
    TEST_CFG.reg_backup.buffer_valid =
        reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, AID_FIT_OUT_BUFFER_INDEX );

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS, 1U );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcbe_buffer_access_error_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, AID_FIT_OUT_BUFFER_INDEX,
                          TEST_CFG.reg_backup.buffer_valid );

        // Reset buffer status once valid status is restored
        reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_STATUS, AID_FIT_OUT_BUFFER_INDEX, 0U );
    }

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS, 1U );
}

#define REG_ISP_BE_OUT_BUFFERS_BUFFER_STATUS_WRITING ( 2U )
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
static aid_error_t aid_fit_mcbe_buffer_access_error_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                   const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( !TEST_CFG.corrupted && ( TEST_CFG.slot == slot_id ) &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS ) == 0U ) ) {
        const uint32_t status =
            reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_STATUS, AID_FIT_OUT_BUFFER_INDEX );

        if ( status == REG_ISP_BE_OUT_BUFFERS_BUFFER_STATUS_WRITING ) {
            reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, AID_FIT_OUT_BUFFER_INDEX,
                              0U /* invalid */ );
            TEST_CFG.corrupted = true;
        }
    }

    if ( TEST_CFG.corrupted &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS ) != 0u ) ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY;
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_mcbe_buffer_access_error( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcbe_buffer_access_error_setup,
        .teardown = aid_fit_mcbe_buffer_access_error_teardown,
        .event_handler = aid_fit_mcbe_buffer_access_error_event_handler,
        .fault = AID_SW_FAULT_FIT_MCBE_BUFFER_ACCESS_ERROR,
    };
    return &test;
}
