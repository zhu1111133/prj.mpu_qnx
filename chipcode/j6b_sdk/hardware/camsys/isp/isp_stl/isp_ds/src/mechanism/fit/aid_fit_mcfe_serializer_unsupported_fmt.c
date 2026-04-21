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

/** @file aid_fit_mcfe_serializer_unsupported_fmt.c
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_serializer_unsupported_fmt.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_serializer_unsupported_fmt
#define AID_FIT_SERIALIZER_COUNT ( AID_FIT_PORT_COUNT )

enum fit_msuf_state {
    TEST_STATE_SETUP,
    TEST_STATE_SETUP_WAIT_FOR_CLEAR,
    TEST_STATE_WAIT_FOR_FAULT,
    TEST_STATE_RESTORE,
    TEST_STATE_CLEAR,
    TEST_STATE_WAIT_FOR_CLEAR,
    TEST_STATE_TIMEOUT,
    TEST_STATE_DONE,
    TEST_STATE_MAX,
};
static struct {
    void *isp_base;

    struct {
        uint32_t base;
        uint32_t size;
        uint32_t read_units;
    } stat;
    struct {
        uint32_t raw_data_width;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t serializer;
    enum fit_msuf_state state;
} TEST_CFG = {0};


static void fit_msuf_clear_fault( const uint8_t serializer )
{
    aid_assert( serializer < AID_FIT_SERIALIZER_COUNT );

    switch ( serializer ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_BAD_FORMAT, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_BAD_FORMAT, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_BAD_FORMAT, 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_BAD_FORMAT, 1U );
        break;
    }
}

static bool fit_msuf_is_fault_set( const uint8_t serializer )
{
    aid_assert( serializer < AID_FIT_SERIALIZER_COUNT );

    uint32_t fault = 0U;

    switch ( serializer ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_BAD_FORMAT );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_BAD_FORMAT );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_BAD_FORMAT );
        break;
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_BAD_FORMAT );
        break;
    }


    return ( fault != 0U );
}

static void fit_msuf_setup_port( const uint8_t new_serializer )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );
    {
        for ( uint8_t serializer = 0; serializer < AID_FIT_SERIALIZER_COUNT; ++serializer ) {
            if ( serializer == new_serializer ) {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, serializer, TEST_CFG.stat.base );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, serializer, TEST_CFG.stat.size );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, serializer,
                                  TEST_CFG.stat.read_units );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, serializer, 1U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, serializer, 0U );
            } else {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, serializer, 0xff );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, serializer, 0U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, serializer, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, serializer, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, serializer, 0 );
            }
        }

        reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, TEST_CFG.slot, 0U, new_serializer );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, ( (uint32_t)1U << new_serializer ) );
    }

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void fit_msuf_store_regs( void )
{
    TEST_CFG.reg_backup.raw_data_width = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U );
}

static void fit_msuf_restore_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U, TEST_CFG.reg_backup.raw_data_width );
}

static void fit_msuf_corrupt_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U, 33 );
}


static void fit_msuf_set_state( enum fit_msuf_state new_state )
{
    aid_assert( new_state < TEST_STATE_MAX );
    TEST_CFG.state = new_state;
    TEST_CFG.counter = 0;
}


/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config

 */
static void aid_fit_mcfe_serializer_unsupported_fmt_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.serializer =
        AID_FIT_SERIALIZER_COUNT - 1U; /* The test runs from highest to lowest so no tear down is required. */
    fit_msuf_set_state( TEST_STATE_SETUP );

    // store the config needed
    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_serializer_unsupported_fmt_teardown( void )
{
    if ( TEST_CFG.state != TEST_STATE_DONE ) {
        fit_msuf_restore_regs();
        fit_msuf_clear_fault( TEST_CFG.serializer );
    }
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
static aid_error_t aid_fit_mcfe_serializer_unsupported_fmt_event_handler( aid_event_t evt, uint8_t slot_id,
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
                fit_msuf_store_regs();
                fit_msuf_clear_fault( TEST_CFG.serializer );
                fit_msuf_setup_port( TEST_CFG.serializer );
                fit_msuf_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_msuf_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( !fit_msuf_is_fault_set( TEST_CFG.serializer ) ) {
                fit_msuf_corrupt_regs();
                fit_msuf_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_msuf_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( fit_msuf_is_fault_set( TEST_CFG.serializer ) ) {
                fit_msuf_restore_regs();
                fit_msuf_set_state( TEST_STATE_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_msuf_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_CLEAR:
            // Wait 1 frame before clearing the fault.
            if ( evt == AID_EVT_EOF_BE ) {
                fit_msuf_clear_fault( TEST_CFG.serializer );
                fit_msuf_set_state( TEST_STATE_WAIT_FOR_CLEAR );
            }
            break;

        case TEST_STATE_WAIT_FOR_CLEAR:
            if ( !fit_msuf_is_fault_set( TEST_CFG.serializer ) ) {
                // fault cleared, check if this is the last test. Otherwise go back
                if ( TEST_CFG.serializer == 0U ) {
                    fit_msuf_set_state( TEST_STATE_DONE );
                } else {
                    TEST_CFG.serializer--;
                    fit_msuf_set_state( TEST_STATE_SETUP );
                }
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_msuf_set_state( TEST_STATE_TIMEOUT );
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


const aid_fit_test_t *aid_fit_get_mcfe_serializer_unsupported_fmt( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_serializer_unsupported_fmt_setup,
        .teardown = aid_fit_mcfe_serializer_unsupported_fmt_teardown,
        .event_handler = aid_fit_mcfe_serializer_unsupported_fmt_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_SERIALIZER_UNSUPPORTED_FMT,
    };
    return &test;
}
