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

/** @file aid_fit_mcfe_fb_manager_pool_overflow.c
 * 1. Set the chosen MCFE slot [X = slot_id] to any mode.
 * 2. Set Raw buffers: Buffer valid on the register area to zero.
 * 3. Start the slot to process the frames.
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_fb_manager_pool_overflow.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mcfe_fb_manager_pool_overflow


#define AID_FIT_FB_MANAGER_COUNT ( AID_FIT_PORT_COUNT )

enum mfmpo_state {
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
        uint32_t raw_buf_valid;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t fb_manager;
    enum mfmpo_state state;
} TEST_CFG = {0};


static void fit_mfmpo_test_clear_fault( const uint8_t fb_manager )
{
    aid_assert( fb_manager < AID_FIT_FB_MANAGER_COUNT );

    switch ( fb_manager ) {
    case 0:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW, 1U );
        break;
    case 1:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW, 1U );
        break;
    case 2:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW, 1U );
        break;
    default:
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW, 1U );
        break;
    }
}


static bool fit_mfmpo_test_is_fault_set( const uint8_t fb_manager )
{
    aid_assert( fb_manager < AID_FIT_FB_MANAGER_COUNT );

    uint32_t fault = 0U;

    switch ( fb_manager ) {
    case 0:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW );
        break;
    case 1:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW );
        break;
    case 2:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW );
        break;
    default:
        fault = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW );
        break;
    }


    return ( fault != 0U );
}

/**
 * @brief Clears faults
 *
 * @param current_fb_manager
 * @details In frame gen mode the active fb_manager will trigger the fault.
 * For this reason the test checks other ports are cleared correctly.
 */
static void fit_mfmpo_test_clear_other_faults( const uint8_t current_fb_manager )
{
    for ( uint8_t fb_manager = 0; fb_manager < AID_FIT_FB_MANAGER_COUNT; fb_manager++ ) {
        // Skip currently active fault
        if ( fb_manager == current_fb_manager ) {
            continue;
        } else {
            fit_mfmpo_test_clear_fault( fb_manager );
        }
    }
}

/**
 * @brief Clears faults
 *
 * @param current_fb_manager
 * @details In frame gen mode the active fb_manager will trigger the fault.
 * For this reason the test checks other ports are cleared correctly.
 */
static bool fit_mfmpo_test_are_other_faults_clear( const uint8_t current_fb_manager )
{
    bool fault_any = false;

    for ( uint8_t fb_manager = 0; fb_manager < AID_FIT_FB_MANAGER_COUNT; fb_manager++ ) {
        // Skip currently active fault
        if ( fb_manager == current_fb_manager ) {
            continue;
        } else {
            fault_any = fault_any || fit_mfmpo_test_is_fault_set( fb_manager );
        }
    }

    return ( fault_any == false );
}

static void fit_mfmpo_test_setup_port( const uint8_t new_fb_manager )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 0U );
    {
        for ( uint8_t fb_manager = 0; fb_manager < AID_FIT_FB_MANAGER_COUNT; ++fb_manager ) {
            if ( fb_manager == new_fb_manager ) {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, fb_manager, TEST_CFG.stat.base );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, fb_manager, TEST_CFG.stat.size );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, fb_manager,
                                  TEST_CFG.stat.read_units );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, fb_manager, 1U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, fb_manager, 0U );
            } else {
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, fb_manager, 0xff );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, fb_manager, 0U );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, fb_manager, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, fb_manager, 0 );
                reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, fb_manager, 0 );
            }
        }

        reg_array2_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, TEST_CFG.slot, 0U, new_fb_manager );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, ( (uint32_t)1U << new_fb_manager ) );
    }
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_MODE, TEST_CFG.slot, 3U );
}

static void fit_mfmpo_test_store_regs( void )
{
    TEST_CFG.reg_backup.raw_buf_valid = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0U );
}

static void fit_mfmpo_test_restore_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0U, TEST_CFG.reg_backup.raw_buf_valid );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_STATUS, 0U, 0U /* clear */ );
}

static void fit_mfmpo_test_corrupt_regs( void )
{
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0U, 0U /* invalid */ );
    reg_array1_write( TEST_CFG.isp_base, REG_ISP_FE_RAW_BUFFERS_STATUS, 0U, 0U /* clear */ );
}

static void fit_mfmpo_test_set_state( enum mfmpo_state new_state )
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
static void aid_fit_mcfe_fb_manager_pool_overflow_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.fb_manager = AID_FIT_FB_MANAGER_COUNT - 1U;
    fit_mfmpo_test_set_state( TEST_STATE_SETUP );

    TEST_CFG.stat.base = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, 0 );
    TEST_CFG.stat.size = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, 0 );
    TEST_CFG.stat.read_units = reg_array1_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, 0 );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mcfe_fb_manager_pool_overflow_teardown( void )
{
    if ( TEST_CFG.state != TEST_STATE_DONE ) {
        fit_mfmpo_test_setup_port( 0U );
        fit_mfmpo_test_restore_regs();
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW, 1U );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW, 1U );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW, 1U );
        reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW, 1U );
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
static aid_error_t aid_fit_mcfe_fb_manager_pool_overflow_event_handler( aid_event_t evt, uint8_t slot_id,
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
                fit_mfmpo_test_store_regs();
                fit_mfmpo_test_setup_port( TEST_CFG.fb_manager );
                fit_mfmpo_test_clear_other_faults( TEST_CFG.fb_manager );
                fit_mfmpo_test_set_state( TEST_STATE_SETUP_WAIT_FOR_CLEAR );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mfmpo_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_SETUP_WAIT_FOR_CLEAR:
            if ( fit_mfmpo_test_are_other_faults_clear( TEST_CFG.fb_manager ) ) {
                fit_mfmpo_test_corrupt_regs();
                fit_mfmpo_test_set_state( TEST_STATE_WAIT_FOR_FAULT );
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mfmpo_test_set_state( TEST_STATE_TIMEOUT );
            } else {
                ; /* No action, busy */
            }
            break;

        case TEST_STATE_WAIT_FOR_FAULT:
            if ( fit_mfmpo_test_is_fault_set( TEST_CFG.fb_manager ) ) {
                fit_mfmpo_test_restore_regs();

                if ( TEST_CFG.fb_manager == 0U ) {
                    fit_mfmpo_test_set_state( TEST_STATE_DONE );
                } else {
                    TEST_CFG.fb_manager--;
                    fit_mfmpo_test_set_state( TEST_STATE_SETUP );
                }


            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                fit_mfmpo_test_set_state( TEST_STATE_TIMEOUT );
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


const aid_fit_test_t *aid_fit_get_mcfe_fb_manager_pool_overflow( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mcfe_fb_manager_pool_overflow_setup,
        .teardown = aid_fit_mcfe_fb_manager_pool_overflow_teardown,
        .event_handler = aid_fit_mcfe_fb_manager_pool_overflow_event_handler,
        .fault = AID_SW_FAULT_FIT_MCFE_FB_MANAGER_POOL_OVERFLOW,
    };
    return &test;
}
