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

/** @file aid_fit_mcfe_axi_writer_wmaxwait.c
 * 1. Set the chosen MCFE slot [X = slot_id] to any mode.
 * 2. Set Multichannel frontend: WDMA FIFO watermark on the register area to 40 ( could be system dependant )
 * 3. Set Multichannel frontend: WDMA max awlen on the register area to 0
 * 4. Set Multichannel frontend: WDMA wmaxwait limit on the register area to one.
 * 5. Start the slot to process the frames
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_writer_wmaxwait.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_axi_writer_wmaxwait
#define AID_FIT_AXI_WRITER_COUNT ( AID_FIT_PORT_COUNT )


enum maww_state {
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
        uint32_t wdma_wmaxwait;
        uint32_t wdma_fifo_watermark;
        uint32_t wdma_max_awlen;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t writer;
    enum maww_state state;
} TEST_CFG = {0};


static void fit_maww_test_clear_fault( const uint8_t writer )
{
    aid_assert( writer < AID_FIT_AXI_WRITER_COUNT );

    switch ( writer ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WMAXWAIT, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WMAXWAIT, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WMAXWAIT, 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WMAXWAIT, 1U );
        break;
    }
}

static bool fit_maww_test_is_fault_set( const uint8_t writer )
{
    aid_assert( writer < AID_FIT_AXI_WRITER_COUNT );

    uint32_t fault = 0U;

    switch ( writer ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WMAXWAIT );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WMAXWAIT );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WMAXWAIT );
        break;
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WMAXWAIT );
        break;
    }


    return ( fault != 0U );
}

static void fit_maww_test_setup( const uint8_t new_writer )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );
    {
        for ( uint8_t writer = 0; writer < AID_FIT_AXI_WRITER_COUNT; ++writer ) {
            if ( writer == new_writer ) {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, writer, TEST_CFG.stat.base );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, writer, TEST_CFG.stat.size );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, writer,
                                  TEST_CFG.stat.read_units );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, writer, 1U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, writer, 0U );
            } else {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, writer, 0xff );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, writer, 0U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, writer, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, writer, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, writer, 0 );
            }
        }

        reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, TEST_CFG.slot, 0U, new_writer );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, ( (uint32_t)1U << new_writer ) );
    }

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void fit_maww_test_store_regs( void )
{
    TEST_CFG.reg_backup.wdma_wmaxwait = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT );
    TEST_CFG.reg_backup.wdma_fifo_watermark = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK );
    TEST_CFG.reg_backup.wdma_max_awlen = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_MAX_AWLEN );
}

static void fit_maww_test_restore_regs( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT, TEST_CFG.reg_backup.wdma_wmaxwait );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK, TEST_CFG.reg_backup.wdma_fifo_watermark );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_MAX_AWLEN, TEST_CFG.reg_backup.wdma_max_awlen );
}

static void fit_maww_test_corrupt_regs( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT, 1 );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK, 40 );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_WDMA_MAX_AWLEN, 0 );
}

static void fit_maww_test_set_state( enum maww_state new_state )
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
static void aid_fit_mcfe_axi_writer_wmaxwait_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.writer =
        AID_FIT_AXI_WRITER_COUNT - 1U; /* The test runs from highest to lowest so no tear down is required. */
    fit_maww_test_set_state( TEST_STATE_SETUP );

    // store the config needed
    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_axi_writer_wmaxwait_teardown( void )
{
    if ( TEST_CFG.state != TEST_STATE_DONE ) {
        fit_maww_test_restore_regs();
        fit_maww_test_clear_fault( TEST_CFG.writer );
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
static aid_error_t aid_fit_mcfe_axi_writer_wmaxwait_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                   const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret;

    if ( TEST_CFG.slot == slot_id ) {
        if ( evt == AID_EVT_EOF_BE ) {
            TEST_CFG.counter++;
        }

        switch ( TEST_CFG.state ) {
        case TEST_STATE_SETUP:
            if ( AID_EVT_SOF_BE == evt ) {
                fit_maww_test_store_regs();
                fit_maww_test_clear_fault( TEST_CFG.writer );
                fit_maww_test_setup( TEST_CFG.writer );
                fit_maww_test_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_maww_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( !fit_maww_test_is_fault_set( TEST_CFG.writer ) ) {
                fit_maww_test_corrupt_regs();
                fit_maww_test_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_maww_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( fit_maww_test_is_fault_set( TEST_CFG.writer ) ) {
                fit_maww_test_restore_regs();
                fit_maww_test_clear_fault( TEST_CFG.writer );
                fit_maww_test_set_state( TEST_STATE_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > 2U ) {
                fit_maww_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_CLEAR:
            if ( !fit_maww_test_is_fault_set( TEST_CFG.writer ) ) {
                // fault cleared, check if this is the last test. Otherwise go back
                if ( TEST_CFG.writer == 0U ) {
                    fit_maww_test_set_state( TEST_STATE_DONE );
                } else {
                    TEST_CFG.writer--;
                    fit_maww_test_set_state( TEST_STATE_SETUP );
                }
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_maww_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        default:; /* No action required. */
            break;
        }

    } /* TEST_CFG.slot == slot_id  */
    else {
        ; /* Nothing to do for other slot IDs */
    }


    if ( TEST_CFG.state == TEST_STATE_DONE ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.state == TEST_STATE_TIMEOUT ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY; /* Nothing to do, busy */
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_mcfe_axi_writer_wmaxwait( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_axi_writer_wmaxwait_setup,
        .teardown = aid_fit_mcfe_axi_writer_wmaxwait_teardown,
        .event_handler = aid_fit_mcfe_axi_writer_wmaxwait_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_AXI_WRITER_WMAXWAIT,
    };
    return &test;
}
