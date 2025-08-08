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

/** @file aid_fit_mcbe_axi_writer_user_intfc.c
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_axi_writer_user_intfc.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define AID_FIT_AXI4_WRITER ( AID_FIT_PORT_COUNT - 1U )

#define TEST_CFG s_config_aid_fit_mcbe_axi_writer_user_intfc

enum mawui_state {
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
        uint32_t out_buf_line_offset;
        uint32_t pc_fifo_enable_dynamic_defects;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t axi_writer;
    enum mawui_state state;
} TEST_CFG = {0};

static void mawui_test_clear_fault( const uint8_t axi )
{
    aid_assert( axi < AID_FIT_PORT_COUNT );

    switch ( axi ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC, 1U );
        break;
    case 3:
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC, 1U );
        break;
    }
}

static bool mawui_test_is_fault_set( const uint8_t axi )
{
    aid_assert( axi < AID_FIT_PORT_COUNT );

    uint32_t fault;

    switch ( axi ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC );
        break;

    case 3:
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC );
        break;
    }

    return ( fault != 0U );
}

static inline void mawui_setup_axi_writer( const uint8_t new_axi )
{
    // set mcfe slot mode to inactive
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );

    for ( uint8_t axi = 0; axi < AID_FIT_PORT_COUNT; axi++ ) {
        if ( axi == new_axi ) {
            if ( axi == AID_FIT_AXI4_WRITER ) { // AXI Writer 4 ( PC stream )
                reg_write( TEST_CFG.cdma_base, REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS, 0x01 );
            }

            reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1, 0x00, axi, 0x00 );
        } else {
            reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1, 0x00, axi, 0xFF );
        }
    }

    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}


static void mawui_store_regs( void )
{
    TEST_CFG.reg_backup.out_buf_line_offset =
        reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET, 0U );
    TEST_CFG.reg_backup.pc_fifo_enable_dynamic_defects =
        reg_read( TEST_CFG.cdma_base, REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS );
}

static void mawui_restore_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET, 0U,
                      TEST_CFG.reg_backup.out_buf_line_offset );
    reg_write( TEST_CFG.cdma_base, REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS,
               TEST_CFG.reg_backup.pc_fifo_enable_dynamic_defects );
}

static void mawui_corrupt_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET, 0U, 1U );
}

static void mawui_set_state( enum mawui_state new_state )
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
static void aid_fit_mcbe_axi_writer_user_intfc_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.counter = 0;
    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.axi_writer = AID_FIT_AXI4_WRITER; /* start from last axi writer and work backwards */

    // Back up registers
    mawui_store_regs();

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC, 1U );

    mawui_set_state( TEST_STATE_SETUP );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcbe_axi_writer_user_intfc_teardown( void )
{
    if ( TEST_CFG.state != TEST_STATE_DONE ) {
        reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET, 0U,
                          TEST_CFG.reg_backup.out_buf_line_offset );
    }

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC, 1U );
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
static aid_error_t aid_fit_mcbe_axi_writer_user_intfc_event_handler( aid_event_t evt, uint8_t slot_id,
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
                mawui_store_regs();
                mawui_setup_axi_writer( TEST_CFG.axi_writer );
                mawui_test_clear_fault( TEST_CFG.axi_writer );
                mawui_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                TEST_CFG.state = TEST_STATE_TIMEOUT;
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( !mawui_test_is_fault_set( TEST_CFG.axi_writer ) ) {
                mawui_set_state( TEST_STATE_INJECT_REG );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                TEST_CFG.state = TEST_STATE_TIMEOUT;
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_INJECT_REG:
            if ( evt == AID_EVT_EOF_BE ) {
                mawui_corrupt_regs();
                mawui_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( ( evt == AID_EVT_EOF_BE ) && mawui_test_is_fault_set( TEST_CFG.axi_writer ) ) {
                mawui_restore_regs();
                mawui_test_clear_fault( TEST_CFG.axi_writer );
                mawui_set_state( TEST_STATE_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > ( AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) ) {
                mawui_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_CLEAR:
            if ( !mawui_test_is_fault_set( TEST_CFG.axi_writer ) ) {
                // fault cleared, check if this is the last test. Otherwise go back
                if ( TEST_CFG.axi_writer == 0U ) {
                    mawui_set_state( TEST_STATE_DONE );
                } else {
                    TEST_CFG.axi_writer--;
                    mawui_set_state( TEST_STATE_SETUP );
                }
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                mawui_set_state( TEST_STATE_TIMEOUT );
            } else {
                mawui_test_clear_fault( TEST_CFG.axi_writer );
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

const aid_fit_test_t *aid_fit_get_mcbe_axi_writer_user_intfc( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcbe_axi_writer_user_intfc_setup,
        .teardown = aid_fit_mcbe_axi_writer_user_intfc_teardown,
        .event_handler = aid_fit_mcbe_axi_writer_user_intfc_event_handler,
        .fault = AID_SW_FAULT_FIT_MCBE_AXI_WRITER_USER_INTFC,
    };
    return &test;
}
