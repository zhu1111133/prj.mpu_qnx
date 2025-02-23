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

/** @file aid_fit_ca_correction_address_error.c
 * The following rules constrain the size of the mesh:
 * - Mesh width must be less than or equal to 127.
 * - Mesh height must be less than or equal to 127.
 * - The width of each cell must be greater than or equal to the minimum cell width stated in the
 *   Chromatic Aberration Correction planes table. This value is the number of pixels that must be
 *   prefetched before calculation due to timing constraints.
 * - Mesh width x Mesh height x number of planes must be less than or equal to 8192.
 * 1. Configure CA Line offset to 256
 * 2. Set CA module Enable register to 1
 * 3. Wait for a fault
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_ca_correction_address_error.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_ca_correction_address_error

#define FAULT_INJECT_LINE_OFFSET ( 256U )

enum { TEST_STATE_ENV_CHECK, TEST_STATE_INJECT_FAULT, TEST_STATE_CHECK_FAULTS, TEST_STATE_DONE, TEST_STATE_FAILED };

static struct {
    void *isp_base;
    void *cdma_base;

    struct {
        uint32_t enable;
        uint32_t line_offset;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t state;
} TEST_CFG = {0};

/**
 * @brief Resets test related faults
 *
 */
static inline void aid_fit_ca_correction_address_error_clear_faults( void )
{
    // Reset checked fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_ADDRESS, 1U );
}

/**
 * @brief Checks faults
 *
 * @return true if there is a fault
 * @return false if there is no fault
 */
static inline bool aid_fit_ca_correction_address_error_check_faults( void )
{
    return ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_ADDRESS ) != 0U );
}

/**
 * @brief Inject fault configuration into CDMA area
 *
 */
static inline void aid_fit_ca_correction_address_error_inject_fault_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_CA_CORRECTION_LINE_OFFSET, FAULT_INJECT_LINE_OFFSET );
    reg_write( TEST_CFG.cdma_base, REG_ISP_CA_CORRECTION_ENABLE, 1U );
}

/**
 * @brief Restores original CDMA config
 *
 */
static inline void aid_fit_ca_correction_address_error_restore_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_CA_CORRECTION_LINE_OFFSET, TEST_CFG.reg_backup.line_offset );
    reg_write( TEST_CFG.cdma_base, REG_ISP_CA_CORRECTION_ENABLE, TEST_CFG.reg_backup.enable );
}

/**
 * @brief Checks that CDMA configuration has been applied
 *
 * @return true if cdma configuration loaded into ISP
 * @return false if cdma configuration is not yet loaded into ISP
 */
static inline bool aid_fit_ca_correction_address_error_check_fault_cdma_loaded( void )
{
    return ( ( reg_read( TEST_CFG.isp_base, REG_ISP_CA_CORRECTION_LINE_OFFSET ) == FAULT_INJECT_LINE_OFFSET ) &&
             ( reg_read( TEST_CFG.isp_base, REG_ISP_CA_CORRECTION_ENABLE ) == 1U ) );
}

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_ca_correction_address_error_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;

    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );

    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;

    // Back up registers
    TEST_CFG.reg_backup.enable = reg_read( TEST_CFG.cdma_base, REG_ISP_CA_CORRECTION_ENABLE );
    TEST_CFG.reg_backup.line_offset = reg_read( TEST_CFG.cdma_base, REG_ISP_CA_CORRECTION_LINE_OFFSET );

    // Clear faults
    aid_fit_ca_correction_address_error_clear_faults();

    TEST_CFG.state = TEST_STATE_ENV_CHECK;
    TEST_CFG.counter = 0U;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_ca_correction_address_error_teardown( void )
{
    // Restore original CDMA configuration
    aid_fit_ca_correction_address_error_restore_cdma_config();

    // Clear faults
    aid_fit_ca_correction_address_error_clear_faults();
}

/**
 * @brief Event hook for running of the test.
 *
 * @param evt Event
 * @param slot_id slot ID
 * @param evt_data Event data, currently unused.
 * @return #AID_SUCCESS, test has completed with success.
 * @return #AID_ERR_NOT_READY, if precondition check fails (faults are active after reset)
 * @return #AID_ERR_TIMEOUT, test has failed.
 * @return #AID_ERR_BUSY, test is running.
 */
static aid_error_t aid_fit_ca_correction_address_error_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                      const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( TEST_CFG.slot == slot_id ) {

        switch ( TEST_CFG.state ) {

        case TEST_STATE_ENV_CHECK:
            if ( aid_fit_ca_correction_address_error_check_faults() ) {
                ret = AID_ERR_NOT_READY;
            } else {
                TEST_CFG.state = TEST_STATE_INJECT_FAULT;
                TEST_CFG.counter = 0U;
            }
            break;

        case TEST_STATE_INJECT_FAULT:
            if ( aid_fit_ca_correction_address_error_check_fault_cdma_loaded() ) {
                TEST_CFG.state = TEST_STATE_CHECK_FAULTS;
                TEST_CFG.counter = 0U;
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                aid_fit_ca_correction_address_error_restore_cdma_config();
                TEST_CFG.state = TEST_STATE_FAILED;
                TEST_CFG.counter = 0U;
            } else {
                // Injecting common fault configuration
                aid_fit_ca_correction_address_error_inject_fault_cdma_config();
            }
            break;

        case TEST_STATE_CHECK_FAULTS:
            if ( aid_fit_ca_correction_address_error_check_faults() ) {
                aid_fit_ca_correction_address_error_restore_cdma_config();
                TEST_CFG.state = TEST_STATE_DONE;
                TEST_CFG.counter = 0U;
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                aid_fit_ca_correction_address_error_restore_cdma_config();
                TEST_CFG.state = TEST_STATE_FAILED;
                TEST_CFG.counter = 0U;
            } else {
                ; // Nothing to do here. Test is busy
            }
            break;

        case TEST_STATE_DONE:
            // Wait until restored CDMA configuration is written to ISP
            if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                ret = AID_SUCCESS;
            }
            break;

        default:
            // Wait until restored CDMA configuration is written to ISP
            if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                ret = AID_ERR_TIMEOUT;
            }
            break;
        }

        if ( evt == AID_EVT_EOF_BE ) {
            TEST_CFG.counter++;
        }
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_ca_corr_address_error( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_ca_correction_address_error_setup,
        .teardown = aid_fit_ca_correction_address_error_teardown,
        .event_handler = aid_fit_ca_correction_address_error_event_handler,
        .fault = AID_SW_FAULT_FIT_CA_CORRECTION_ADDRESS_ERROR,
    };
    return &test;
}
