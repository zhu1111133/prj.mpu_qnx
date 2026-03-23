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

/** @file aid_fit_mcfe_axi_reader_armaxwait.c
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_reader_armaxwait.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_axi_reader_armaxwait
#define AID_FIT_READER_COUNT ( AID_FIT_PORT_COUNT )

enum fit_mara_test_state {
    TEST_STATE_SETUP,
    TEST_STATE_SETUP_WAIT_FOR_CLEAR,
    TEST_STATE_WAIT_FOR_FAULT,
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
        uint32_t fifo_watermark;
        uint32_t raw_data_width;
        uint32_t armaxwait_limit;
        uint32_t max_arlen;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t reader;
    enum fit_mara_test_state state;
} TEST_CFG = {0};

static void fit_mara_test_clear_fault( const uint8_t reader )
{
    aid_assert( reader < AID_FIT_READER_COUNT );

    switch ( reader ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_ARMAXWAIT, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_ARMAXWAIT, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_ARMAXWAIT, 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_ARMAXWAIT, 1U );
        break;
    }
}

static bool fit_mara_test_is_fault_set( const uint8_t reader )
{
    aid_assert( reader < AID_FIT_READER_COUNT );
    uint32_t fault = 0;

    switch ( reader ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_ARMAXWAIT );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_ARMAXWAIT );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_ARMAXWAIT );
        break;
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_ARMAXWAIT );
        break;
    }

    return ( fault != 0U );
}

static void fit_mara_test_setup_reader( const uint8_t new_reader )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );

    for ( uint8_t reader = 0; reader < AID_FIT_READER_COUNT; ++reader ) {
        reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, TEST_CFG.slot, reader,
                          ( reader == new_reader ) ? 0U : 0xffU );
    }

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void fit_mara_test_store_regs( void )
{
    TEST_CFG.reg_backup.armaxwait_limit = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT );
    TEST_CFG.reg_backup.max_arlen = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_MAX_ARLEN );
    TEST_CFG.reg_backup.fifo_watermark = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK );
    TEST_CFG.reg_backup.raw_data_width = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U );
}

static void fit_mara_test_restore_regs( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT, TEST_CFG.reg_backup.armaxwait_limit );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_MAX_ARLEN, TEST_CFG.reg_backup.max_arlen );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK, TEST_CFG.reg_backup.fifo_watermark );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U, TEST_CFG.reg_backup.raw_data_width );
}

static void fit_mara_test_corrupt_regs( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK, 64 );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_MAX_ARLEN, 0 );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U, 32 );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT, 1 );
}


static void fit_mara_test_set_state( enum fit_mara_test_state new_state )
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
static void aid_fit_mcfe_axi_reader_armaxwait_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.reader = AID_FIT_READER_COUNT - 1U; /* The test runs from highest to lowest so no tear down is required.
                                                  */
    fit_mara_test_set_state( TEST_STATE_SETUP );

    // store the config needed
    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_axi_reader_armaxwait_teardown( void )
{
    if ( TEST_STATE_DONE != TEST_CFG.state ) {
        fit_mara_test_setup_reader( 0U );
        fit_mara_test_restore_regs();
        fit_mara_test_clear_fault( TEST_CFG.reader );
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
static aid_error_t aid_fit_mcfe_axi_reader_armaxwait_event_handler( aid_event_t evt, uint8_t slot_id,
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
                fit_mara_test_store_regs();
                fit_mara_test_setup_reader( TEST_CFG.reader );
                fit_mara_test_clear_fault( TEST_CFG.reader );
                fit_mara_test_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mara_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( !fit_mara_test_is_fault_set( TEST_CFG.reader ) ) {
                fit_mara_test_corrupt_regs();
                fit_mara_test_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mara_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( fit_mara_test_is_fault_set( TEST_CFG.reader ) ) {
                fit_mara_test_restore_regs();
                fit_mara_test_clear_fault( TEST_CFG.reader );
                fit_mara_test_set_state( TEST_STATE_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > ( AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) ) {
                fit_mara_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }

            break;

        case TEST_STATE_WAIT_FOR_CLEAR:
            if ( !fit_mara_test_is_fault_set( TEST_CFG.reader ) ) {
                // fault cleared, check if this is the last test. Otherwise go back
                if ( TEST_CFG.reader == 0U ) {
                    fit_mara_test_set_state( TEST_STATE_DONE );
                } else {
                    TEST_CFG.reader--;
                    fit_mara_test_set_state( TEST_STATE_SETUP );
                }
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mara_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                fit_mara_test_clear_fault( TEST_CFG.reader );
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


const aid_fit_test_t *aid_fit_get_mcfe_axi_reader_armaxwait( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_axi_reader_armaxwait_setup,
        .teardown = aid_fit_mcfe_axi_reader_armaxwait_teardown,
        .event_handler = aid_fit_mcfe_axi_reader_armaxwait_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_AXI_READER_ARMAXWAIT,
    };
    return &test;
}
