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

/** @file aid_fit_ic_metering_access_out_of_range.c
 * @details
 * To trigger ic_serror_metering_arb_access_out_of_range multibit (2-bit) fault signal
 * do the following:
 * - Bit 0 (Metering AEXP error access out of range)
 *   Asserted when number of configured AEXP zones > 225
 *   1. Set [CDMA] Statistics->AEXP Nodes Used Horiz to 20
 *   2. Set [CDMA] Statistics->AEXP Nodes Used Vert to 15
 * - Bit 1 (Metering AWB error access out of range)
 *   Asserted when number of configured AWB zones > 225
 *   1. Set [CDMA] Statistics->AWB Nodes Used Horiz to 20
 *   2. Set [CDMA] Statistics->AWB Nodes Used Vert to 15
 */

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_ic_metering_access_out_of_range.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_CFG s_config_aid_fit_ic_metering_access_out_of_range

typedef enum { TEST_STATE_RAISE_FAULTS, TEST_STATE_CHECK_FAULTS, TEST_STATE_DONE, TEST_STATE_FAILED } aid_test_state_t;

static struct {
    struct {
        uint32_t aexp_nodes_horiz;
        uint32_t aexp_nodes_vert;
        uint32_t awb_nodes_horiz;
        uint32_t awb_nodes_vert;
    } reg_backup;

    uint8_t slot;
    aid_test_state_t state;
    void *isp_base;
    void *cdma_base;
    uint32_t counter;
} TEST_CFG = {};

/**
 * @brief Inject fault configuration into CDMA area
 *
 */
static void inject_fault_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ, 20U );
    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AEXP_NODES_USED_VERT, 15U );

    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ, 20U );
    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_VERT, 15U );
}

/**
 * @brief Restores original CDMA config
 *
 */
static void restore_cdma_config( void )
{
    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ, TEST_CFG.reg_backup.aexp_nodes_horiz );
    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AEXP_NODES_USED_VERT, TEST_CFG.reg_backup.aexp_nodes_vert );

    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ, TEST_CFG.reg_backup.awb_nodes_horiz );
    reg_write( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_VERT, TEST_CFG.reg_backup.awb_nodes_vert );
}

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_ic_metering_access_out_of_range_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.cdma_base = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );

    // Back up registers.
    TEST_CFG.reg_backup.aexp_nodes_horiz = reg_read( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ );
    TEST_CFG.reg_backup.aexp_nodes_vert = reg_read( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AEXP_NODES_USED_VERT );
    TEST_CFG.reg_backup.awb_nodes_horiz = reg_read( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ );
    TEST_CFG.reg_backup.awb_nodes_vert = reg_read( TEST_CFG.cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_VERT );

    // Clear faults
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1, 1U );

    TEST_CFG.state = TEST_STATE_RAISE_FAULTS;
    TEST_CFG.counter = 0U;
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_ic_metering_access_out_of_range_teardown( void )
{
    restore_cdma_config();

    // Clear fault
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0, 1U );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1, 1U );
}

/**
 * @brief Event hook for running of the test.
 *
 * @param evt Event
 * @param slot_id slot ID
 * @param evt_data Event data, currently unused.
 * @return #AID_SUCCESS, test has completed with success.
 * @return #AID_ERR_TIMEOUT, test has failed.
 * @return #AID_ERR_NOT_READY, test precondition failure (active faults)
 * @return #AID_ERR_BUSY, test is running.
 */
static aid_error_t aid_fit_ic_metering_access_out_of_range_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                          const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );

    aid_error_t ret = AID_ERR_BUSY;

    if ( TEST_CFG.slot == slot_id ) {

        // Corrupt CDMA configuration on BE SOF, it will be applied on the next frame
        if ( evt == AID_EVT_SOF_BE ) {
            const uint32_t aexp_fault =
                reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0 );
            const uint32_t awb_fault =
                reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1 );

            switch ( TEST_CFG.state ) {

            case TEST_STATE_RAISE_FAULTS:
                // Check if fault is cleared
                if ( aexp_fault != 0U ) {
                    ret = AID_ERR_NOT_READY;
                } else if ( awb_fault != 0U ) {
                    ret = AID_ERR_NOT_READY;
                } else {
                    inject_fault_cdma_config();

                    TEST_CFG.state = TEST_STATE_CHECK_FAULTS;
                    TEST_CFG.counter = 0U;

                    ret = AID_ERR_BUSY;
                }
                break;

            case TEST_STATE_CHECK_FAULTS:
                if ( ( aexp_fault != 0U ) && ( awb_fault != 0U ) ) {
                    restore_cdma_config();
                    TEST_CFG.state = TEST_STATE_DONE;
                    ret = AID_ERR_BUSY;
                } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
                    restore_cdma_config();
                    TEST_CFG.state = TEST_STATE_FAILED;
                    ret = AID_ERR_BUSY;
                } else {
                    ret = AID_ERR_BUSY;
                }
                break;

            // One additional frame is required after original config is recovered before fault are resetable
            // Otherwise faults stay active
            case TEST_STATE_DONE:
                ret = AID_SUCCESS;
                break;
            default:
                ret = AID_ERR_TIMEOUT;
                break;
            }

            TEST_CFG.counter++;
        }
    }

    return ret;
}


const aid_fit_test_t *aid_fit_get_ic_metering_access_out_of_range( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_ic_metering_access_out_of_range_setup,
        .teardown = aid_fit_ic_metering_access_out_of_range_teardown,
        .event_handler = aid_fit_ic_metering_access_out_of_range_event_handler,
        .fault = AID_SW_FAULT_FIT_IC_METERING_ACCESS_OUT_OF_RANGE,
    };
    return &test;
}
