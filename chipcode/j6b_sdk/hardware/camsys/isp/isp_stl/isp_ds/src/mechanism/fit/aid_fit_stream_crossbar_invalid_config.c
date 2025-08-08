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

/** @file aid_fit_stream_crossbar_invalid_config.c
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_stream_crossbar_invalid_config.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_stream_crossbar_invalid_config

static struct {
    void *isp_base;

    struct {
        uint32_t stream_config_select[4];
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
static void aid_fit_stream_crossbar_invalid_config_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0;

    TEST_CFG.reg_backup.stream_config_select[0] =
        reg_read( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT );
    TEST_CFG.reg_backup.stream_config_select[1] =
        reg_read( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT );
    TEST_CFG.reg_backup.stream_config_select[2] =
        reg_read( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT );
    TEST_CFG.reg_backup.stream_config_select[3] =
        reg_read( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT );

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION, 1U );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_stream_crossbar_invalid_config_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT,
                   TEST_CFG.reg_backup.stream_config_select[0] );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT,
                   TEST_CFG.reg_backup.stream_config_select[1] );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT,
                   TEST_CFG.reg_backup.stream_config_select[2] );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT,
                   TEST_CFG.reg_backup.stream_config_select[3] );
    }

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION, 1U );
}

#define CROSSBAR_STREAM_SELECT_RESERVED ( 3U )
static inline void aid_fit_stream_crossbar_invalid_config_inject_fault( void )
{
    // Set crossbar stream select config to Reserved ( 3 )
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT, CROSSBAR_STREAM_SELECT_RESERVED );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT, CROSSBAR_STREAM_SELECT_RESERVED );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT, CROSSBAR_STREAM_SELECT_RESERVED );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT, CROSSBAR_STREAM_SELECT_RESERVED );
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
static aid_error_t aid_fit_stream_crossbar_invalid_config_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                         const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( !TEST_CFG.corrupted && ( TEST_CFG.slot == slot_id ) &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION ) == 0u ) ) {
        aid_fit_stream_crossbar_invalid_config_inject_fault();
        TEST_CFG.corrupted = true;
    }

    if ( TEST_CFG.corrupted &&
         ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION ) != 0u ) ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY;
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_stream_crossbar_invalid_config( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_stream_crossbar_invalid_config_setup,
        .teardown = aid_fit_stream_crossbar_invalid_config_teardown,
        .event_handler = aid_fit_stream_crossbar_invalid_config_event_handler,
        .fault = AID_SW_FAULT_FIT_STREAM_CROSSBAR_INVALID_CONFIG,
    };
    return &test;
}
