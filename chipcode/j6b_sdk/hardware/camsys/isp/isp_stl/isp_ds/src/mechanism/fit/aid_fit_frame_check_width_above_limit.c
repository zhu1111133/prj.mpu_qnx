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

/** @file aid_fit_frame_check_width_above_limit.c
 * 1. Reset width faults.
 * 2. Turn on mux isp outputs by changing mode slect to 15.
 * 3. Turn on cropper
 * 4. Corrupt all relevant active width registers.
 * 5. Validate that all faults were raised
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_width_above_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define ACTIVE_WIDTH_CORRUPT_DEVIATION_VALUE ( 10U )
#define ISP_OUT_FORMAT_MUX_OUT_VALUE ( 15U )
#define TEST_DELAY_SUCCESS_FRAME_DELAY ( 2U )
#define TEST_COMPLETION_FRAME_DELAY ( 3U )


#define TEST_CFG s_config_aid_fit_frame_check_width_above_limit

enum { TEST_STATE_INJECT_FAULT, TEST_STATE_CHECK_FAULTS, TEST_STATE_COOLDOWN, TEST_STATE_DONE, TEST_STATE_FAILED };

static struct {
    void *isp_base;
    void *slot_cdma_vaddr;

    struct {
        uint32_t isp_frame_check_isp_out_1_width;
        uint32_t isp_frame_check_isp_out_2_width;
        uint32_t isp_frame_check_isp_out_3_width;
        uint32_t isp_frame_check_isp_crop_width;
        uint32_t isp_frame_check_isp_width;

        uint32_t isp_out_format_mux_out_1_mode_select;
        uint32_t isp_out_format_mux_out_2_mode_select;
        uint32_t isp_out_format_mux_out_3_mode_select;

        uint32_t isp_pipeline_bypass_out_format;
        uint32_t isp_pipeline_bypass_crop;
        uint32_t isp_crop_enable;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    uint8_t state;
    uint8_t sub_state;
} TEST_CFG = {0};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_frame_check_width_above_limit_clear_faults( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_ABOVE_LIMIT, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_ABOVE_LIMIT, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_ABOVE_LIMIT, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_ABOVE_LIMIT, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_ABOVE_LIMIT, 1u );

    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_1_FAULT_O, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_2_FAULT_O, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_3_FAULT_O, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_CROP_FAULT_O, 1u );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_FAULT_O, 1u );
}

static bool aid_fit_frame_check_width_above_limit_check_faults( bool logic_and )
{
    bool ret;
    uint32_t res;

    uint32_t fault1 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_ABOVE_LIMIT );
    uint32_t fault2 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_ABOVE_LIMIT );
    uint32_t fault3 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_ABOVE_LIMIT );
    uint32_t fault4 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_ABOVE_LIMIT );
    uint32_t fault5 = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_ABOVE_LIMIT );

    if ( logic_and ) {
        res = ( fault1 & fault2 & fault3 & fault4 & fault5 );
    } else {
        res = ( fault1 | fault2 | fault3 | fault4 | fault5 );
    }

    if ( res != 0U ) {
        ret = true;
    } else {
        ret = false;
    }

    return ret;
}

static void aid_fit_frame_check_width_above_limit_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot_cdma_vaddr = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.counter = 0U;
    TEST_CFG.state = 0U;

    /*Backing up registers*/
    TEST_CFG.reg_backup.isp_frame_check_isp_out_1_width =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH );
    TEST_CFG.reg_backup.isp_frame_check_isp_out_2_width =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH );
    TEST_CFG.reg_backup.isp_frame_check_isp_out_3_width =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH );
    TEST_CFG.reg_backup.isp_frame_check_isp_crop_width =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH );
    TEST_CFG.reg_backup.isp_frame_check_isp_width =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH );

    TEST_CFG.reg_backup.isp_out_format_mux_out_1_mode_select =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT );
    TEST_CFG.reg_backup.isp_out_format_mux_out_2_mode_select =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT );
    TEST_CFG.reg_backup.isp_out_format_mux_out_3_mode_select =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT );

    TEST_CFG.reg_backup.isp_pipeline_bypass_out_format =
        reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_PIPELINE_BYPASS_OUT_FORMAT );
    TEST_CFG.reg_backup.isp_pipeline_bypass_crop = reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_PIPELINE_BYPASS_CROP );
    TEST_CFG.reg_backup.isp_crop_enable = reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_CROP_ENABLE_CROP );

    /*Enabling outputs*/
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT,
               ISP_OUT_FORMAT_MUX_OUT_VALUE );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT,
               ISP_OUT_FORMAT_MUX_OUT_VALUE );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT,
               ISP_OUT_FORMAT_MUX_OUT_VALUE );

    /*Enabling output formatter*/
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_PIPELINE_BYPASS_OUT_FORMAT, 0U );

    /*Enabling Cropper*/
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_PIPELINE_BYPASS_CROP, 0U );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_CROP_ENABLE_CROP, 1U );

    /*Clearing faults*/
    aid_fit_frame_check_width_above_limit_clear_faults();
}

static void aid_fit_frame_check_width_above_limit_reg_restore( void )
{
    /*Restoring used registers*/
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH,
               TEST_CFG.reg_backup.isp_frame_check_isp_out_1_width );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH,
               TEST_CFG.reg_backup.isp_frame_check_isp_out_2_width );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH,
               TEST_CFG.reg_backup.isp_frame_check_isp_out_3_width );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH,
               TEST_CFG.reg_backup.isp_frame_check_isp_crop_width );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH,
               TEST_CFG.reg_backup.isp_frame_check_isp_width );

    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT,
               TEST_CFG.reg_backup.isp_out_format_mux_out_1_mode_select );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT,
               TEST_CFG.reg_backup.isp_out_format_mux_out_2_mode_select );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT,
               TEST_CFG.reg_backup.isp_out_format_mux_out_3_mode_select );

    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_PIPELINE_BYPASS_OUT_FORMAT,
               TEST_CFG.reg_backup.isp_pipeline_bypass_out_format );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_PIPELINE_BYPASS_CROP, TEST_CFG.reg_backup.isp_pipeline_bypass_crop );
    reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_CROP_ENABLE_CROP, TEST_CFG.reg_backup.isp_crop_enable );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_frame_check_width_above_limit_teardown( void )
{
    /*Clearing fault register!*/
    aid_fit_frame_check_width_above_limit_clear_faults();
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
static aid_error_t aid_fit_frame_check_width_above_limit_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                        const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );
    aid_error_t ret = AID_ERR_BUSY;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( TEST_CFG.slot == slot_id ) {
        switch ( TEST_CFG.state ) {

        case TEST_STATE_INJECT_FAULT:
            if ( aid_fit_frame_check_width_above_limit_check_faults( false ) ) {
                TEST_CFG.state = TEST_STATE_FAILED;
            } else {
                uint32_t top_width = reg_read( TEST_CFG.slot_cdma_vaddr, REG_ISP_TOP_ACTIVE_WIDTH );
                reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH,
                           top_width - ACTIVE_WIDTH_CORRUPT_DEVIATION_VALUE );
                reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH,
                           top_width - ACTIVE_WIDTH_CORRUPT_DEVIATION_VALUE );
                reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH,
                           top_width - ACTIVE_WIDTH_CORRUPT_DEVIATION_VALUE );
                reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH,
                           top_width - ACTIVE_WIDTH_CORRUPT_DEVIATION_VALUE );
                reg_write( TEST_CFG.slot_cdma_vaddr, REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH,
                           top_width - ACTIVE_WIDTH_CORRUPT_DEVIATION_VALUE );
                TEST_CFG.state = TEST_STATE_CHECK_FAULTS;
            }
            break;

        case TEST_STATE_CHECK_FAULTS:
            if ( aid_fit_frame_check_width_above_limit_check_faults( true ) ) {
                TEST_CFG.counter = 0;
                TEST_CFG.state = TEST_STATE_COOLDOWN;
                aid_fit_frame_check_width_above_limit_reg_restore();
            } else if ( TEST_CFG.counter > TEST_COMPLETION_FRAME_DELAY ) {
                aid_fit_frame_check_width_above_limit_reg_restore();
                TEST_CFG.state = TEST_STATE_FAILED;
            } else {
                ; // Nothing to do, test is busy.
            }
            break;

        case TEST_STATE_COOLDOWN:
            if ( TEST_CFG.counter > TEST_DELAY_SUCCESS_FRAME_DELAY ) {
                TEST_CFG.state = TEST_STATE_DONE;
            }
            break;

        case TEST_STATE_DONE:
            ret = AID_SUCCESS;
            break;

        default:
            ret = AID_ERR_TIMEOUT;
            break;
        }
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_frame_chk_width_above_limit( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_frame_check_width_above_limit_setup,
        .teardown = aid_fit_frame_check_width_above_limit_teardown,
        .event_handler = aid_fit_frame_check_width_above_limit_event_handler,
        .fault = AID_SW_FAULT_FIT_FRAME_CHECK_WIDTH_ABOVE_LIMIT,
    };
    return &test;
}
