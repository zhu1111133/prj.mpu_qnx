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

/** @file aid_fit_mbist_test_collision.c
 * @details
 * 1. Enable all MBIST tests except fault injection.
 * 2. Trigger all tests on BE_SOF in manual mode
 * 3. Check faults
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_mbist_test_collision.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_mbist_test_collision
#define MBIST_TEST_MODE ( 0x3EU )

enum { TEST_STATE_ENV_CHECK, TEST_STATE_INJECT_FAULT, TEST_STATE_CHECK_FAULTS, TEST_STATE_DONE, TEST_STATE_FAILED };

static struct {
    struct {
        uint32_t test_mode_raw_frontend;
        uint32_t test_mode_frame_stitch;
        uint32_t test_mode_sinter;
        uint32_t test_mode_scaler_raw;
        uint32_t test_mode_radial_shading;
        uint32_t test_mode_iridix;
        uint32_t test_mode_demosaic;
        uint32_t test_mode_out_format;
        uint32_t test_mode_scaler_rgb;
        uint32_t test_mode_cnr;
        uint32_t test_mode_pf_correction;
    } reg_backup;

    uint8_t slot;
    uint8_t state;
    void *isp_base;
    void *cdma_base;

    uint32_t counter;
} TEST_CFG = {};

/**
 * @brief Resets CRC related faults
 *
 */
static void aid_fit_mbist_test_collision_clear_faults( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SINTER_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_CNR_BIST_COLLISION, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_COLLISION, 1U );
}

/**
 * @brief Checks faults
 *
 * @param logic_and All faults applied logical AND if true, logical OR if false
 * @return true if there is a fault (depends on logic_and)
 * @return false if there is no fault (depends on logic_and)
 */
static bool aid_fit_mbist_test_collision_check_faults( bool logic_and )
{
    bool ret;

    uint32_t fault1 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_COLLISION );
    uint32_t fault2 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_COLLISION );
    uint32_t fault3 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SINTER_BIST_COLLISION );
    uint32_t fault4 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_COLLISION );
    uint32_t fault5 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_COLLISION );
    uint32_t fault6 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_COLLISION );
    uint32_t fault7 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_COLLISION );
    uint32_t fault8 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_COLLISION );
    uint32_t fault9 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_COLLISION );
    uint32_t fault10 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_CNR_BIST_COLLISION );
    uint32_t fault11 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_COLLISION );

    if ( logic_and ) {
        ret = ( ( ( fault1 & fault2 & fault3 & fault4 & fault5 & fault6 & fault7 & fault8 & fault9 & fault10 &
                    fault11 ) != 0U )
                    ? true
                    : false );
    } else {
        ret = ( ( ( fault1 | fault2 | fault3 | fault4 | fault5 | fault6 | fault7 | fault8 | fault9 | fault10 |
                    fault11 ) != 0U )
                    ? true
                    : false );
    }

    return ret;
}

/**
 * @brief Inject fault configuration into CDMA area
 *
 */
static inline void aid_fit_mbist_test_collision_inject_fault_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_RAW_FRONTEND, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_FRAME_STITCH, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SINTER, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SCALER_RAW, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_RADIAL_SHADING, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_IRIDIX, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_DEMOSAIC, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_OUT_FORMAT, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SCALER_RGB, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_CNR, MBIST_TEST_MODE );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_PF_CORRECTION, MBIST_TEST_MODE );

    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_TEST_TRIGGER, 1U );
}

/**
 * @brief Restores original CDMA config
 *
 */
static inline void aid_fit_mbist_test_collision_restore_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_RAW_FRONTEND, TEST_CFG.reg_backup.test_mode_raw_frontend );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_FRAME_STITCH, TEST_CFG.reg_backup.test_mode_frame_stitch );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SINTER, TEST_CFG.reg_backup.test_mode_sinter );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SCALER_RAW, TEST_CFG.reg_backup.test_mode_scaler_raw );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_RADIAL_SHADING, TEST_CFG.reg_backup.test_mode_radial_shading );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_IRIDIX, TEST_CFG.reg_backup.test_mode_iridix );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_DEMOSAIC, TEST_CFG.reg_backup.test_mode_demosaic );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_OUT_FORMAT, TEST_CFG.reg_backup.test_mode_out_format );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SCALER_RGB, TEST_CFG.reg_backup.test_mode_scaler_rgb );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_CNR, TEST_CFG.reg_backup.test_mode_cnr );
    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_PF_CORRECTION, TEST_CFG.reg_backup.test_mode_pf_correction );

    reg_write( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_TEST_TRIGGER, 0U );
}

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_mbist_test_collision_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;

    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );

    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;

    // Back up registers
    TEST_CFG.reg_backup.test_mode_raw_frontend = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_RAW_FRONTEND );
    TEST_CFG.reg_backup.test_mode_frame_stitch = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_FRAME_STITCH );
    TEST_CFG.reg_backup.test_mode_sinter = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SINTER );
    TEST_CFG.reg_backup.test_mode_scaler_raw = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SCALER_RAW );
    TEST_CFG.reg_backup.test_mode_radial_shading = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_RADIAL_SHADING );
    TEST_CFG.reg_backup.test_mode_iridix = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_IRIDIX );
    TEST_CFG.reg_backup.test_mode_demosaic = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_DEMOSAIC );
    TEST_CFG.reg_backup.test_mode_out_format = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_OUT_FORMAT );
    TEST_CFG.reg_backup.test_mode_scaler_rgb = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_SCALER_RGB );
    TEST_CFG.reg_backup.test_mode_cnr = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_CNR );
    TEST_CFG.reg_backup.test_mode_pf_correction = reg_read( TEST_CFG.cdma_base, REG_ISP_TEST_MODE_PF_CORRECTION );

    // Clear faults
    aid_fit_mbist_test_collision_clear_faults();

    TEST_CFG.state = TEST_STATE_ENV_CHECK;
    TEST_CFG.counter = 0;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_mbist_test_collision_teardown( void )
{
    // Restore original CDMA configuration
    aid_fit_mbist_test_collision_restore_cdma_config();

    // Clear faults
    aid_fit_mbist_test_collision_clear_faults();
}

/**
 * @brief Event hook for running of the test.
 *
 * @param evt Event
 * @param slot_id slot ID
 * @param evt_data Event data, currently unused.
 * @return #AID_SUCCESS, test has completed with success.
 * @return #AID_ERR_TIMEOUT, test has failed.
 * @return #AID_ERR_NOT_READY, test preconditions failure (faults active).
 * @return #AID_ERR_BUSY, test is running.
 */
static aid_error_t aid_fit_mbist_test_collision_event_handler( aid_event_t evt, uint8_t slot_id,
                                                               const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( TEST_CFG.slot == slot_id ) {

        // Check <Test mode->Test trigger> register on ISP side
        // to detect when injected CDMA configuration is actually applied

        uint32_t test_trigger = reg_read( TEST_CFG.isp_base, REG_ISP_TEST_MODE_TEST_TRIGGER );

        switch ( TEST_CFG.state ) {

        case TEST_STATE_ENV_CHECK:
            // Check if faults are cleared
            if ( aid_fit_mbist_test_collision_check_faults( false ) ) {
                ret = AID_ERR_NOT_READY;
            } else {
                TEST_CFG.state = TEST_STATE_INJECT_FAULT;
            }
            break;

        case TEST_STATE_INJECT_FAULT:
            // Injecting fault configuration
            aid_fit_mbist_test_collision_inject_fault_cdma_config();

            // Wait until current CDMA configuration is applied and move to the next state
            if ( test_trigger != 0U ) {
                TEST_CFG.state = TEST_STATE_CHECK_FAULTS;
                TEST_CFG.counter = 0U;
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                aid_fit_mbist_test_collision_restore_cdma_config();
                TEST_CFG.state = TEST_STATE_FAILED;
            } else {
                ; // Nothing to do here. Test is busy
            }
            break;

        case TEST_STATE_CHECK_FAULTS:
            if ( aid_fit_mbist_test_collision_check_faults( true ) ) {
                aid_fit_mbist_test_collision_restore_cdma_config();
                TEST_CFG.state = TEST_STATE_DONE;
            } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                aid_fit_mbist_test_collision_restore_cdma_config();
                TEST_CFG.state = TEST_STATE_FAILED;
            } else {
                ; // Nothing to do here. Test is busy
            }
            break;

        case TEST_STATE_DONE:
            ret = AID_SUCCESS;
            break;

        default:
            ret = AID_ERR_TIMEOUT;
            break;
        }

        // Reset <Test trigger register> on ISP side so next CDMA transfer will set it to 1 and
        // cause rising edge event to run MBIST in manual mode
        // Test trigger is also used to detect when CDMA configuration is applied
        if ( test_trigger != 0U ) {
            reg_write( TEST_CFG.isp_base, REG_ISP_TEST_MODE_TEST_TRIGGER, 0U );
        }

        if ( evt == AID_EVT_EOF_BE ) {
            TEST_CFG.counter++;
        }
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_mbist_test_collision( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_mbist_test_collision_setup,
        .teardown = aid_fit_mbist_test_collision_teardown,
        .event_handler = aid_fit_mbist_test_collision_event_handler,
        .fault = AID_SW_FAULT_FIT_MBIST_TEST_COLLISION,
    };
    return &test;
}
