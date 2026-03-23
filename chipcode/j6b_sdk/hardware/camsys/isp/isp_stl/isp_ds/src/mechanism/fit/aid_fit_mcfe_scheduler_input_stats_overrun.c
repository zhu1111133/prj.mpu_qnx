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

/** @file aid_fit_mcfe_scheduler_input_stats_overrun.c
 * Configure a small frame size, so that the time taken to process the
 * frame is much less than a CDMA stats transfer time.
 * 1. Set the chosen MCFE slot [X = slot_id] into any mode.
 * 2. Set Multichannel frontend: Input stat no
 * ACK[[N] on the register area to one.
 * 3. Set Multichannel frontend: Input stat
 * valid[[N] on the register area to one.
 * 4. Set Multichannel frontend: Input stat read
 * units[N] on the register area to 0x3fff_ffff.
 * 5. Set Top: Actve width on the CDMA area to 1920.
 * 6. Set Top: Actve height on the CDMA area to 4.
 * 7. Set Raw buffers: Actve width on the register area to
 * 1920.
 * 8. Set Raw buffers: Actve height on the register area to
 * 4.
 * 9. Set Out buffers: Actve width on the register area to
 * 1920.
 * 10. Set Out buffers: Actve heigt on the register area to 4.
 * 11. Start the slot to process the frames.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_input_stats_overrun.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_scheduler_input_stats_overrun
#define AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_WIDTH ( 1920U )
#define AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_HEIGHT ( 4U )

enum test_state {
    TEST_STATE_SETUP,
    TEST_STATE_SETUP_WAIT_FOR_CLEAR,
    TEST_STATE_INJECT_REG,
    TEST_STATE_WAIT_FOR_FAULT,
    TEST_STATE_WAIT_FOR_CLEAR,
    TEST_STATE_TIMEOUT,
    TEST_STATE_DONE,
    TEST_STATE_MAX,
};

static struct {
    void *isp_base;
    void *cdma_base;

    struct {
        uint32_t base;
        uint32_t size;
        uint32_t read_units;
    } stat;
    struct {
        uint32_t input_stat_no_ack;
        uint32_t input_stat_valid;
        uint32_t input_stat_read_units;
        uint32_t top_width;
        uint32_t top_height;
        uint32_t raw_width;
        uint32_t raw_height;
        uint32_t out_width;
        uint32_t out_height;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t port;

    enum test_state state;

} TEST_CFG = {0};

static void test_clear_fault( const uint8_t port )
{
    aid_assert( port < AID_FIT_PORT_COUNT );

    switch ( port ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_0, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_1, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_2, 1U );
        break;
    case 3:
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_3, 1U );
        break;
    }
}

static void test_setup_port( const uint8_t new_port )
{

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );
    {
        for ( uint8_t port = 0; port < AID_FIT_PORT_COUNT; ++port ) {
            if ( port == new_port ) {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, new_port, TEST_CFG.stat.base );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, new_port, TEST_CFG.stat.size );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, new_port,
                                  TEST_CFG.stat.read_units );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, new_port, 1U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, new_port, 0U );
            } else {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, port, 0xff );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, port, 0U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, port, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, port, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, port, 0 );
            }
        }

        reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, TEST_CFG.slot, 0U, new_port );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, ( (uint32_t)1U << new_port ) );
    }
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void test_store_regs( const uint8_t port )
{
    aid_assert( port < AID_FIT_PORT_COUNT );
    TEST_CFG.reg_backup.input_stat_no_ack = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK );
    TEST_CFG.reg_backup.input_stat_valid = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, port );
    TEST_CFG.reg_backup.input_stat_read_units =
        reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, port );
    TEST_CFG.reg_backup.top_width = reg_read( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_WIDTH );
    TEST_CFG.reg_backup.top_height = reg_read( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_HEIGHT );
    TEST_CFG.reg_backup.raw_width = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0 );
    TEST_CFG.reg_backup.raw_height = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT, 0 );
    TEST_CFG.reg_backup.out_width = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH, 0 );
    TEST_CFG.reg_backup.out_height = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT, 0 );
}

static void test_restore_regs( const uint8_t port )
{
    aid_assert( port < AID_FIT_PORT_COUNT );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, TEST_CFG.reg_backup.input_stat_no_ack );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, port, TEST_CFG.reg_backup.input_stat_valid );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, port,
                      TEST_CFG.reg_backup.input_stat_read_units );


    reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_WIDTH, TEST_CFG.reg_backup.top_width );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_HEIGHT, TEST_CFG.reg_backup.top_height );
    reg_write( TEST_CFG.isp_base, REG_ISP_TOP_ACTIVE_WIDTH, TEST_CFG.reg_backup.top_width );
    reg_write( TEST_CFG.isp_base, REG_ISP_TOP_ACTIVE_HEIGHT, TEST_CFG.reg_backup.top_height );

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0, TEST_CFG.reg_backup.raw_width );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT, 0, TEST_CFG.reg_backup.raw_height );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH, 0, TEST_CFG.reg_backup.out_width );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT, 0, TEST_CFG.reg_backup.out_height );
}

static void test_corrupt_regs( const uint8_t port )
{
    aid_assert( port < AID_FIT_PORT_COUNT );

    // Set Multichannel frontend: Input stat read units[N] on the register area to a known bad value.
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, port, 0x3fffffff );

    // Set Raw buffers: Actve width on the register area to a known bad value.
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0,
                      AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_WIDTH );

    // Set Raw buffers: Actve height on the register area to a known bad value.
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT, 0,
                      AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_HEIGHT );

    // Set Out buffers: Actve width on the register area to a known bad value.
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH, 0,
                      AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_WIDTH );

    // Set Out buffers: Actve height on the register area to a known bad value.
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT, 0,
                      AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_HEIGHT );

    // Set Top: Actve width on the CDMA area to a known bad value.
    reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_WIDTH, AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_WIDTH );
    reg_write( TEST_CFG.isp_base, REG_ISP_TOP_ACTIVE_WIDTH, AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_WIDTH );

    // Set Top: Actve height on the CDMA area to a known bad value.
    reg_write( TEST_CFG.cdma_base, REG_ISP_TOP_ACTIVE_HEIGHT, AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_HEIGHT );
    reg_write( TEST_CFG.isp_base, REG_ISP_TOP_ACTIVE_HEIGHT, AID_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN_BAD_HEIGHT );
}

static bool test_is_fault_set( const uint8_t port )
{
    aid_assert( port < AID_FIT_PORT_COUNT );

    uint32_t fault;

    switch ( port ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_0 );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_1 );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_2 );
        break;

    case 3:
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_3 );
        break;
    }

    return ( fault != 0U );
}


static void test_set_state( enum test_state new_state )
{
    aid_assert( new_state < TEST_STATE_MAX );

    TEST_CFG.state = new_state;
    TEST_CFG.counter = 0;
}

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 * @warning Currently the POST scheduler only makes use of one buffer, this means only one of the fault channels will be
 * triggered.
 */
static void aid_fit_mcfe_scheduler_input_stats_overrun_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.port = AID_FIT_PORT_COUNT - 1U; /* The test runs from highest to lowest so no tear down is required. */
    test_set_state( TEST_STATE_SETUP );

    // store the config needed
    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_scheduler_input_stats_overrun_teardown( void )
{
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
static aid_error_t aid_fit_mcfe_scheduler_input_stats_overrun_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                             const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( TEST_CFG.slot == slot_id ) {
        if ( evt == AID_EVT_EOF_BE ) {
            TEST_CFG.counter++;
        }

        switch ( TEST_CFG.state ) {
        case TEST_STATE_SETUP:
            if ( AID_EVT_SOF_BE == evt ) {
                test_store_regs( TEST_CFG.port );
                test_clear_fault( TEST_CFG.port );
                test_setup_port( TEST_CFG.port );
                test_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                TEST_CFG.state = TEST_STATE_TIMEOUT;
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( !test_is_fault_set( TEST_CFG.port ) ) {
                test_set_state( TEST_STATE_INJECT_REG );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                TEST_CFG.state = TEST_STATE_TIMEOUT;
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_INJECT_REG:
            if ( evt == AID_EVT_EOF_BE ) {
                test_corrupt_regs( TEST_CFG.port );
                test_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( ( evt == AID_EVT_EOF_BE ) && test_is_fault_set( TEST_CFG.port ) ) {
                test_restore_regs( TEST_CFG.port );
                test_clear_fault( TEST_CFG.port );
                test_set_state( TEST_STATE_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > ( AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD + 3U ) ) {
                TEST_CFG.state = TEST_STATE_TIMEOUT;
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_CLEAR:
            if ( !test_is_fault_set( TEST_CFG.port ) ) {
                // fault cleared, check if this is the last test. Otherwise go back
                if ( TEST_CFG.port == 0U ) {
                    test_set_state( TEST_STATE_DONE );
                    ret = AID_SUCCESS;
                } else {
                    TEST_CFG.port--;
                    test_set_state( TEST_STATE_SETUP );
                }
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                TEST_CFG.state = TEST_STATE_TIMEOUT;
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_DONE:
            ret = AID_SUCCESS;
            break;

        case TEST_STATE_TIMEOUT:
        default:
            ret = AID_ERR_TIMEOUT;
            break;
        }

    } /* TEST_CFG.slot == slot_id  */
    else {
        ; /* Nothing to do for other slot IDs */
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_mcfe_scheduler_input_stats_overrun( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_scheduler_input_stats_overrun_setup,
        .teardown = aid_fit_mcfe_scheduler_input_stats_overrun_teardown,
        .event_handler = aid_fit_mcfe_scheduler_input_stats_overrun_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_SCHEDULER_INPUT_STATS_OVERRUN,
    };
    return &test;
}
