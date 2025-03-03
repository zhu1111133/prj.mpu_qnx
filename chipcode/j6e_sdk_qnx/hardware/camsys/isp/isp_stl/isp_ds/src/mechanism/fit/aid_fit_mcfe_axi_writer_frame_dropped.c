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

/** @file aid_fit_mcfe_axi_writer_frame_dropped.c
 * 1. Set the chosen MCFE slot [X = slot_id] into any mode.
 * 2. Set Raw buffers: Active width on the register area to
 * 10 percent of the wanted frame width.
 * 3. Start the slot to process the frames.
 *
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_writer_frame_dropped.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_axi_writer_frame_dropped

#define AID_FIT_WRITER_COUNT ( AID_FIT_PORT_COUNT )

enum mawfd_state {
    TEST_STATE_SETUP,
    TEST_STATE_SETUP_WAIT_FOR_CLEAR,
    TEST_STATE_WAIT_FOR_FAULT,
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
        uint32_t raw_active_width;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t writer;
    enum mawfd_state state;
} TEST_CFG = {0};


static void fit_mawfd_test_clear_fault( const uint8_t writer )
{
    aid_assert( writer < AID_FIT_WRITER_COUNT );

    switch ( writer ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED, 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED, 1U );
        break;
    }
}


static bool fit_mawfd_test_is_fault_set( const uint8_t writer )
{
    aid_assert( writer < AID_FIT_WRITER_COUNT );

    uint32_t fault = 0U;

    switch ( writer ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED );
        break;
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED );
        break;
    }


    return ( fault != 0U );
}

/**
 * @brief Clears faults
 *
 * @param current_writer
 * @details In frame gen mode the active writer will trigger the dropped frame since FE runs at much higher rate. For
 * this reason the test checks other ports are cleared correctly.
 */
static void fit_mawfd_test_clear_other_faults( const uint8_t current_writer )
{
    for ( uint8_t writer = 0; writer < AID_FIT_WRITER_COUNT; writer++ ) {
        // Skip currently active fault
        if ( writer == current_writer ) {
            continue;
        } else {
            fit_mawfd_test_clear_fault( writer );
        }
    }
}

/**
 * @brief Clears faults
 *
 * @param current_writer
 * @details In frame gen mode the active writer will trigger the dropped frame since FE runs at much higher rate. For
 * this reason the test checks other ports are cleared correctly.
 */
static bool fit_mawfd_test_are_other_faults_clear( const uint8_t current_writer )
{
    bool fault_any = false;

    for ( uint8_t writer = 0; writer < AID_FIT_WRITER_COUNT; writer++ ) {
        // Skip currently active fault
        if ( writer == current_writer ) {
            continue;
        } else {
            fault_any = fault_any || fit_mawfd_test_is_fault_set( current_writer );
        }
    }

    return ( fault_any == false );
}

static void fit_mawfd_test_setup_port( const uint8_t new_writer )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );
    {
        for ( uint8_t port = 0; port < AID_FIT_PORT_COUNT; ++port ) {
            if ( port == new_writer ) {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, port, TEST_CFG.stat.base );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, port, TEST_CFG.stat.size );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, port,
                                  TEST_CFG.stat.read_units );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, port, 1U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, port, 0U );
            } else {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, port, 0xff );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, port, 0U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, port, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, port, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, port, 0 );
            }
        }

        reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, TEST_CFG.slot, 0U, new_writer );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, ( (uint32_t)1U << new_writer ) );
    }
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void fit_mawfd_test_store_regs( void )
{
    TEST_CFG.reg_backup.raw_active_width =
        reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0U );
}

static void fit_mawfd_test_restore_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0U,
                      TEST_CFG.reg_backup.raw_active_width );
}

static void fit_mawfd_test_corrupt_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0U,
                      TEST_CFG.reg_backup.raw_active_width >> 3U );
}

static void fit_mawfd_test_set_state( enum mawfd_state new_state )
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
static void aid_fit_mcfe_axi_writer_frame_dropped_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.writer = AID_FIT_WRITER_COUNT - 1U;
    fit_mawfd_test_set_state( TEST_STATE_SETUP );

    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );

    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED, 1U );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_axi_writer_frame_dropped_teardown( void )
{
    if ( TEST_CFG.state != TEST_STATE_DONE ) {
        fit_mawfd_test_setup_port( 0U );
        fit_mawfd_test_restore_regs();
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED, 1U );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED, 1U );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED, 1U );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED, 1U );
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
static aid_error_t aid_fit_mcfe_axi_writer_frame_dropped_event_handler( aid_event_t evt, uint8_t slot_id,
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
                fit_mawfd_test_store_regs();
                fit_mawfd_test_setup_port( TEST_CFG.writer );
                fit_mawfd_test_clear_other_faults( TEST_CFG.writer );
                fit_mawfd_test_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mawfd_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( fit_mawfd_test_are_other_faults_clear( TEST_CFG.writer ) ) {
                fit_mawfd_test_corrupt_regs();
                fit_mawfd_test_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mawfd_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( fit_mawfd_test_is_fault_set( TEST_CFG.writer ) ) {
                fit_mawfd_test_restore_regs();

                if ( TEST_CFG.writer == 0U ) {
                    fit_mawfd_test_set_state( TEST_STATE_DONE );
                } else {
                    TEST_CFG.writer--;
                    fit_mawfd_test_set_state( TEST_STATE_SETUP );
                }


            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mawfd_test_set_state( TEST_STATE_TIMEOUT );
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


const aid_fit_test_t *aid_fit_get_mcfe_axi_writer_frame_dropped( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_axi_writer_frame_dropped_setup,
        .teardown = aid_fit_mcfe_axi_writer_frame_dropped_teardown,
        .event_handler = aid_fit_mcfe_axi_writer_frame_dropped_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_AXI_WRITER_FRAME_DROPPED,
    };
    return &test;
}
