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

/** @file aid_fit_line_repeat_detector_warning.c
 * @details
 * 1. Set TPG test pattern type to static image (vertical bars: 3) to trigger line repeat error.
 * 2. Disabling Mesh shading and Iridix might be necessary
 * 3. Line repeat error is also triggered as a side effect
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_line_repeat_detector_warning.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_line_repeat_detector_warning

enum { TEST_STATE_INJECT_FAULT, TEST_STATE_CHECK_FAULTS, TEST_STATE_DONE, TEST_STATE_FAILED };

static struct {
    struct {
        uint32_t pattern_type;
        uint32_t bypass_iridix;
        uint32_t bypass_mesh_shading;
    } reg_backup;

    uint8_t slot;
    uint8_t state;
    void *isp_base;
    void *cdma_base;

    uint32_t counter;
} TEST_CFG = {};

/**
 * @brief Clears line repeat warning faults
 *
 */
static void aid_fit_line_repeat_detector_warning_clear_faults( void )
{
    // Warning reset also resets errors internally
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_WARN, 1U );
}

/**
 * @brief Checks faults
 *
 * @param logic_and All faults applied logical AND if true, logical OR if false
 * @return true if there is a fault (depends on logic_and)
 * @return false if there is no fault (depends on logic_and)
 */
static bool aid_fit_line_repeat_detector_warning_check_faults( bool logic_and )
{
    bool ret;

    uint32_t fault1 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_WARN );
    uint32_t fault2 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_WARN );
    uint32_t fault3 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_WARN );
    uint32_t fault4 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_WARN );
    uint32_t fault5 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_WARN );
    uint32_t fault6 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_WARN );
    uint32_t fault7 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_WARN );

    if ( logic_and ) {
        ret = ( ( ( fault1 & fault2 & fault3 & fault4 & fault5 & fault6 & fault7 ) != 0U ) ? true : false );
    } else {
        ret = ( ( ( fault1 | fault2 | fault3 | fault4 | fault5 | fault6 | fault7 ) != 0U ) ? true : false );
    }

    return ret;
}

/**
 * @brief Inject fault configuration into CDMA area
 *
 */
static inline void aid_fit_line_repeat_detector_warning_inject_fault_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE, 3U );
    reg_write( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_MESH_SHADING, 1U );
    reg_write( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_IRIDIX, 1U );
}

/**
 * @brief Restores original CDMA config
 *
 */
static inline void aid_fit_line_repeat_detector_warning_restore_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE, TEST_CFG.reg_backup.pattern_type );
    reg_write( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_MESH_SHADING, TEST_CFG.reg_backup.bypass_mesh_shading );
    reg_write( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_IRIDIX, TEST_CFG.reg_backup.bypass_iridix );
}

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_line_repeat_detector_warning_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;

    // Back up registers.
    TEST_CFG.reg_backup.pattern_type = reg_read( TEST_CFG.cdma_base, REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE );
    TEST_CFG.reg_backup.bypass_iridix = reg_read( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_IRIDIX );
    TEST_CFG.reg_backup.bypass_mesh_shading = reg_read( TEST_CFG.cdma_base, REG_ISP_PIPELINE_BYPASS_MESH_SHADING );

    // Clear faults
    aid_fit_line_repeat_detector_warning_clear_faults();

    TEST_CFG.state = TEST_STATE_INJECT_FAULT;
    TEST_CFG.counter = 0;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_line_repeat_detector_warning_teardown( void )
{
    // Restore original CDMA configuration
    aid_fit_line_repeat_detector_warning_restore_cdma_config();

    // Clear fault
    aid_fit_line_repeat_detector_warning_clear_faults();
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
static aid_error_t aid_fit_line_repeat_detector_warning_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                       const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( TEST_CFG.slot == slot_id ) {

        switch ( TEST_CFG.state ) {

        case TEST_STATE_INJECT_FAULT:
            // Check if faults are cleared
            if ( aid_fit_line_repeat_detector_warning_check_faults( false ) ) {
                ret = AID_ERR_NOT_READY;
            } else {
                aid_fit_line_repeat_detector_warning_inject_fault_cdma_config();

                TEST_CFG.counter = 0U;
                TEST_CFG.state = TEST_STATE_CHECK_FAULTS;

                ret = AID_ERR_BUSY;
            }
            break;

        case TEST_STATE_CHECK_FAULTS:
            if ( aid_fit_line_repeat_detector_warning_check_faults( true ) ) {
                aid_fit_line_repeat_detector_warning_restore_cdma_config();

                // Reset counter to wait until raised faults are resettable
                TEST_CFG.counter = 0U;
                TEST_CFG.state = TEST_STATE_DONE;

                ret = AID_ERR_BUSY;
            } else if ( TEST_CFG.counter > ( AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD + 1U ) ) {
                aid_fit_line_repeat_detector_warning_restore_cdma_config();

                // Reset counter to wait until raised faults are resettable
                TEST_CFG.counter = 0U;
                TEST_CFG.state = TEST_STATE_FAILED;

                ret = AID_ERR_BUSY;
            } else {
                ret = AID_ERR_BUSY;
            }
            break;

        // One additional frame is required after original config is recovered before fault are resetable
        // Otherwise faults stay active
        case TEST_STATE_DONE:
            if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                ret = AID_SUCCESS;
            }
            break;
        default:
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

const aid_fit_test_t *aid_fit_get_line_repeat_detr_warning( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_line_repeat_detector_warning_setup,
        .teardown = aid_fit_line_repeat_detector_warning_teardown,
        .event_handler = aid_fit_line_repeat_detector_warning_event_handler,
        .fault = AID_SW_FAULT_FIT_LINE_REPEAT_DETECTOR_WARNING,
    };
    return &test;
}
