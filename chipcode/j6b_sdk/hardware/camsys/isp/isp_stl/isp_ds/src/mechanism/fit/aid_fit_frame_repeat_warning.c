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

/** @file aid_fit_frame_repeat_warning.c
 * 1. Start TPG with Vertical Gradient pattern
 * 2. Wait until the proper fault is raised ( FRAME_REPEAT_WARNING )
 * 3. Check for timeout
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_repeat_warning.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define AID_FIT_FRAME_TIMEOUT_TRESHOLD 3U ///< The frame threshold after which a fault is raised
#define VTPG_VERTICAL_GRADIENT 2U
#define TEST_CFG s_config_aid_fit_frame_repeat_warning

static struct {
    void *isp_base;
    void *cdma_vaddr;

    struct {
        uint32_t tpg_pattern_type;
    } reg_backup;

    uint32_t counter;
    uint8_t slot;
    bool corrupted;
} TEST_CFG = {0};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_frame_repeat_warning_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.cdma_vaddr = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );

    // Back up registers.
    TEST_CFG.reg_backup.tpg_pattern_type = reg_read( TEST_CFG.isp_base, REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE );

    //  Clear faults
    //      Note: The test itself is for raised REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARNING,
    //      however the ERROR is raised too, therefore we need to clear it just in case.
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_ERROR, 1U );

    TEST_CFG.corrupted = false;
    TEST_CFG.counter = 0;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_frame_repeat_warning_teardown( void )
{
    if ( TEST_CFG.corrupted ) {
        reg_write( TEST_CFG.cdma_vaddr, REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE, TEST_CFG.reg_backup.tpg_pattern_type );
    }

    //  Clear faults
    //      Note: The test itself is for raised REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARNING,
    //      however the ERROR is raised too, therefore we need to clear it just in case.
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_ERROR, 1U );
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
static aid_error_t aid_fit_frame_repeat_warning_event_handler( aid_event_t evt, uint8_t slot_id,
                                                               const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );
    aid_error_t ret;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( !TEST_CFG.corrupted && ( TEST_CFG.slot == slot_id ) ) {
        uint32_t tpg_pattern_type = VTPG_VERTICAL_GRADIENT;
        reg_write( TEST_CFG.cdma_vaddr, REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE, tpg_pattern_type );
        TEST_CFG.corrupted = true;
    }

    if ( TEST_CFG.corrupted && ( reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN ) != 0u ) ) {
        ret = AID_SUCCESS;
    } else if ( TEST_CFG.counter > AID_FIT_FRAME_TIMEOUT_TRESHOLD ) {
        ret = AID_ERR_TIMEOUT;
    } else {
        ret = AID_ERR_BUSY;
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_frame_repeat_warning( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_frame_repeat_warning_setup,
        .teardown = aid_fit_frame_repeat_warning_teardown,
        .event_handler = aid_fit_frame_repeat_warning_event_handler,
        .fault = AID_SW_FAULT_FIT_FRAME_REPEAT_WARNING,
    };
    return &test;
}
