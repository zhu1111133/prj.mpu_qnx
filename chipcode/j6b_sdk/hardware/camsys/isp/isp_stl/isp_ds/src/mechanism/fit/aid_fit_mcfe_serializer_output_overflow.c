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

/** @file aid_fit_mcfe_serializer_output_overflow.c
 * 1. Set the chosen MCFE slot [X = slot_id] to any mode.
 * 2. Set Multichannel backend: FIFO low watermark on the register area close to Multichannel backend: FIFO high
 * watermark on the register area.
 * 3. Start the slot to process the frames
 *
 *
 * @details
 * When TPG is configured these faults are continiously triggered. For this reason the test takes a different approach
 * and manually controls frame request.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_serializer_output_overflow.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_serializer_output_overflow
#define AID_FIT_SERIALIZER_COUNT ( AID_FIT_PORT_COUNT )

enum msoo_state {
    TEST_STATE_SETUP,
    TEST_STATE_SETUP_WAIT_FOR_CLEAR,
    TEST_STATE_WAIT_FOR_FAULT,
    TEST_STATE_CLEAR,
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
        uint32_t low_watermark[AID_FIT_SERIALIZER_COUNT];
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t serializer;

    enum msoo_state state;
} TEST_CFG = {0};


static void fit_msoo_test_clear_fault( const uint8_t serializer )
{
    aid_assert( serializer < AID_FIT_PORT_COUNT );

    switch ( serializer ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_OUTPUT_OVERFLOW, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_OUTPUT_OVERFLOW, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_OUTPUT_OVERFLOW, 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_OUTPUT_OVERFLOW, 1U );
        break;
    }
}

static bool fit_msoo_test_is_fault_set( const uint8_t serializer )
{
    aid_assert( serializer < AID_FIT_PORT_COUNT );

    uint32_t fault = 0U;

    switch ( serializer ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_OUTPUT_OVERFLOW );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_OUTPUT_OVERFLOW );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_OUTPUT_OVERFLOW );
        break;
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_OUTPUT_OVERFLOW );
        break;
    }


    return ( fault != 0U );
}

static void fit_msoo_test_setup_serializer( const uint8_t new_serializer )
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

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_STATUS, 0U, 0U );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void fit_msoo_test_store_regs( const uint8_t serializer )
{
    aid_assert( serializer < AID_FIT_SERIALIZER_COUNT );

    switch ( serializer ) {
    case 0:
        TEST_CFG.reg_backup.low_watermark[0] = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK );
        break;
    case 1:
        TEST_CFG.reg_backup.low_watermark[1] = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK );
        break;
    case 2:
        TEST_CFG.reg_backup.low_watermark[2] = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK );
        break;
    default:
        TEST_CFG.reg_backup.low_watermark[3] = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK );
        break;
    }
}

static void fit_msoo_test_restore_regs( const uint8_t serializer )
{

    aid_assert( serializer < AID_FIT_SERIALIZER_COUNT );

    switch ( serializer ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK, TEST_CFG.reg_backup.low_watermark[0] );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK, TEST_CFG.reg_backup.low_watermark[1] );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK, TEST_CFG.reg_backup.low_watermark[2] );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK, TEST_CFG.reg_backup.low_watermark[3] );
        break;
    }
}

static void fit_msoo_test_corrupt_regs( const uint8_t serializer )
{
    aid_assert( serializer < AID_FIT_SERIALIZER_COUNT );

    switch ( serializer ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK,
                   reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO1_HIGH_WATERMARK ) - 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK,
                   reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO2_HIGH_WATERMARK ) - 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK,
                   reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO3_HIGH_WATERMARK ) - 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK,
                   reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_FIFO4_HIGH_WATERMARK ) - 1U );
        break;
    }
}

static void fit_msoo_disable_tpg( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE, 0U );
    reg_write( TEST_CFG.isp_base, REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE, 0U );
}

static void fit_msoo_enable_tpg( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE, 1U );
}


static void fit_msoo_request_frame( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST, 0U );
}

static void fit_msoo_test_set_state( enum msoo_state new_state )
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
static void aid_fit_mcfe_serializer_output_overflow_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.serializer = AID_FIT_SERIALIZER_COUNT - 1U;
    fit_msoo_test_set_state( TEST_STATE_SETUP );

    // store the config needed
    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );

    // Disable TPG generation and manually request a frame.
    fit_msoo_disable_tpg();
    fit_msoo_request_frame();
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_serializer_output_overflow_teardown( void )
{
    if ( TEST_CFG.state != TEST_STATE_DONE ) {
        fit_msoo_test_restore_regs( TEST_CFG.serializer );
        fit_msoo_test_clear_fault( TEST_CFG.serializer );
    }

    fit_msoo_enable_tpg();
    fit_msoo_request_frame();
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
static aid_error_t aid_fit_mcfe_serializer_output_overflow_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                          const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;


    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    switch ( TEST_CFG.state ) {
    case TEST_STATE_SETUP:
        if ( AID_EVT_SOF_BE == evt ) {
            fit_msoo_test_store_regs( TEST_CFG.serializer );
            fit_msoo_test_setup_serializer( TEST_CFG.serializer );
            fit_msoo_test_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            fit_msoo_request_frame();
        } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
            fit_msoo_test_set_state( TEST_STATE_TIMEOUT );
        } else {
            ; /* No action, busy */
        }
        break;

    case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
        if ( !fit_msoo_test_is_fault_set( TEST_CFG.serializer ) ) {
            fit_msoo_test_corrupt_regs( TEST_CFG.serializer );
            fit_msoo_test_set_state( TEST_STATE_WAIT_FOR_FAULT );
            fit_msoo_request_frame();
        } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
            fit_msoo_test_set_state( TEST_STATE_TIMEOUT );
        } else {
            fit_msoo_test_clear_fault( TEST_CFG.serializer );
            fit_msoo_request_frame();
        }
        break;

    case TEST_STATE_WAIT_FOR_FAULT:
        if ( fit_msoo_test_is_fault_set( TEST_CFG.serializer ) ) {
            fit_msoo_test_restore_regs( TEST_CFG.serializer );
            fit_msoo_test_clear_fault( TEST_CFG.serializer );
            fit_msoo_test_set_state( TEST_STATE_WAIT_FOR_CLEAR );
            fit_msoo_request_frame();
        } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
            fit_msoo_test_set_state( TEST_STATE_TIMEOUT );
        } else {
            fit_msoo_request_frame();
        }
        break;

    case TEST_STATE_WAIT_FOR_CLEAR:
        if ( !fit_msoo_test_is_fault_set( TEST_CFG.serializer ) ) {
            // fault cleared, check if this is the last test. Otherwise go back
            if ( TEST_CFG.serializer == 0U ) {
                fit_msoo_test_set_state( TEST_STATE_DONE );
            } else {
                TEST_CFG.serializer--;
                fit_msoo_test_set_state( TEST_STATE_SETUP );
            }
        } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
            fit_msoo_test_set_state( TEST_STATE_TIMEOUT );
        } else {
            fit_msoo_test_clear_fault( TEST_CFG.serializer );
        }
        fit_msoo_request_frame();
        break;

    case TEST_STATE_DONE:
        ret = AID_SUCCESS;
        break;

    case TEST_STATE_TIMEOUT:
    default:
        ret = AID_ERR_TIMEOUT;
        break;
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_mcfe_serializer_output_overflow( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_serializer_output_overflow_setup,
        .teardown = aid_fit_mcfe_serializer_output_overflow_teardown,
        .event_handler = aid_fit_mcfe_serializer_output_overflow_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_SERIALIZER_OUTPUT_OVERFLOW,
    };
    return &test;
}
