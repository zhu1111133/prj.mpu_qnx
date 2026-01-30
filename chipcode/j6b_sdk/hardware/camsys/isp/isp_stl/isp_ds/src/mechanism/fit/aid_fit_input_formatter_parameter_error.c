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

/** @file aid_fit_input_formatter_parameter_error.c
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_input_formatter_parameter_error.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_input_formatter_parameter_error

static struct {
    void *isp_base;
    void *cdma_base;

    struct {
        uint32_t bypass;
        uint32_t mode_in;
        uint32_t knee_point[3];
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
static void aid_fit_input_formatter_parameter_error_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0;
    TEST_CFG.cdma_base = cfg->slots[aid_get_safety_slot_index(TEST_CFG.slot)].slot_cdma_vaddr;

    // Back up registers
    TEST_CFG.reg_backup.bypass = reg_read( TEST_CFG.isp_base, REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER );
    TEST_CFG.reg_backup.mode_in = reg_read( TEST_CFG.isp_base, REG_ISP_INPUT_FORMATTER_MODE_IN );
    TEST_CFG.reg_backup.knee_point[0] = reg_read( TEST_CFG.isp_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT0 );
    TEST_CFG.reg_backup.knee_point[1] = reg_read( TEST_CFG.isp_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT1 );
    TEST_CFG.reg_backup.knee_point[2] = reg_read( TEST_CFG.isp_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT2 );

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR, 1U );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_input_formatter_parameter_error_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_write( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER, TEST_CFG.reg_backup.bypass );
        reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_MODE_IN, TEST_CFG.reg_backup.mode_in );
        reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT0, TEST_CFG.reg_backup.knee_point[0] );
        reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT1, TEST_CFG.reg_backup.knee_point[1] );
        reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT2, TEST_CFG.reg_backup.knee_point[2] );
    }

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR, 1U );
}

#define INPUT_FORMATTER_MODE_IN_KNEE_POINT_DECOMPANDING ( 3U )
static inline void aid_fit_input_formatter_parameter_error_inject_fault( void )
{
    // Change mode to Knee point decompanding
    reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_MODE_IN, INPUT_FORMATTER_MODE_IN_KNEE_POINT_DECOMPANDING );

    // Corrupt knee points order
    reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT2, TEST_CFG.reg_backup.knee_point[0] );
    reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT1, TEST_CFG.reg_backup.knee_point[1] );
    reg_write( TEST_CFG.cdma_base, REG_ISP_INPUT_FORMATTER_KNEE_POINT0, TEST_CFG.reg_backup.knee_point[2] );

    // Set pipeline bypass of input formatter to zero
    reg_write( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER, 0U );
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
static aid_error_t aid_fit_input_formatter_parameter_error_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                          const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( !TEST_CFG.corrupted && ( TEST_CFG.slot == slot_id ) ) {
        aid_fit_input_formatter_parameter_error_inject_fault();
        TEST_CFG.corrupted = true;
    }

    if ( TEST_CFG.corrupted &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR ) != 0u ) ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY;
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_input_formatter_parameter_error( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_input_formatter_parameter_error_setup,
        .teardown = aid_fit_input_formatter_parameter_error_teardown,
        .event_handler = aid_fit_input_formatter_parameter_error_event_handler,
        .fault = AID_SW_FAULT_FIT_INPUT_FORMATTER_PARAMETER_ERROR,
    };
    return &test;
}
