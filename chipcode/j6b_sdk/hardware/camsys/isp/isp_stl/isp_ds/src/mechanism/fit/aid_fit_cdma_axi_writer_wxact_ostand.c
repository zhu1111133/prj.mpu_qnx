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

/** @file aid_fit_cdma_axi_writer_wxact_ostand.c
 * 1. Reset faults.
 * 2. Backup used registers.
 * 3. Corrupt all relevant registers.
 * 4. Validate that all faults were raised
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/fit/aid_fit_cdma_axi_writer_wxact_ostand.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>

#define TEST_DELAY_SUCCESS_FRAME_DELAY ( 2U )

/* ORIGINAL READ/WRITE UNIT VALUES */
#define READ_UNITS_WORKING_DEFAULT_VALUE 2147483647U
#define WRITE_UNITS_WORKING_DEFAULT_VALUE 2147483647U

#define TEST_CFG s_config_aid_fit_cdma_axi_writer_wxact_ostand

static struct {
    void *isp_base;
    void *slot_cdma_vaddr;

    struct {
        uint32_t slot_cfg_read_units;
        uint32_t slot_cfg_write_units;

        uint32_t cdma_wxact_ostand_limit;
        uint32_t cdma_max_awlen;

    } reg_backup;

    aid_error_t test_status;
    bool test_done;

    uint32_t counter;
    uint8_t slot;
    bool corrupted;
} TEST_CFG = {0};

/**
 * @brief Sets up the test
 *
 * @param cfg Pointer to mechanism config
 */
static void aid_fit_cdma_axi_writer_wxact_ostand_clear_faults( void )
{
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND, 1u );
}

static void aid_fit_cdma_axi_writer_wxact_ostand_setup( const aid_mechanism_config_t *cfg )
{
    aid_assert( cfg != NULL );

    TEST_CFG.isp_base = cfg->isp_base_vaddr;
    TEST_CFG.slot_cdma_vaddr = cfg->slots[AID_FIT_DEFAULT_SAFETY_SLOT_ID].slot_cdma_vaddr;
    TEST_CFG.slot = aid_get_safety_slot_id( AID_FIT_DEFAULT_SAFETY_SLOT_ID );
    TEST_CFG.test_done = false;
    TEST_CFG.counter = 0U;
    TEST_CFG.corrupted = false;

    TEST_CFG.reg_backup.slot_cfg_read_units = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS );

    TEST_CFG.reg_backup.slot_cfg_write_units = reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS );

    TEST_CFG.reg_backup.cdma_wxact_ostand_limit =
        reg_read( TEST_CFG.isp_base, REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT );

    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS, READ_UNITS_WORKING_DEFAULT_VALUE );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, WRITE_UNITS_WORKING_DEFAULT_VALUE );

    /*Clearing faults*/
    aid_fit_cdma_axi_writer_wxact_ostand_clear_faults();
}

static void aid_fit_cdma_axi_writer_wxact_ostand_reg_restore( void )
{
    /*Restoring used registers*/
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS, TEST_CFG.reg_backup.slot_cfg_read_units );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, TEST_CFG.reg_backup.slot_cfg_write_units );
    reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT,
               TEST_CFG.reg_backup.cdma_wxact_ostand_limit );
}

/**
 * @brief Restores registers to their previous values.
 */
static void aid_fit_cdma_axi_writer_wxact_ostand_teardown( void )
{
    /*Clearing fault register!*/
    aid_fit_cdma_axi_writer_wxact_ostand_clear_faults();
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
static aid_error_t aid_fit_cdma_axi_writer_wxact_ostand_event_handler( aid_event_t evt, uint8_t slot_id,
                                                                       const aid_event_data_t *evt_data )
{
    AID_UNUSED( evt_data );
    aid_error_t ret = AID_ERR_BUSY;

    if ( ( TEST_CFG.slot == slot_id ) && ( evt == AID_EVT_EOF_BE ) ) {
        TEST_CFG.counter++;
    }

    if ( !TEST_CFG.corrupted && ( TEST_CFG.slot == slot_id ) ) {
        /*Checking status before corrupting*/
        uint32_t faults_status = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND );

        if ( faults_status == 0U ) {

            reg_write( TEST_CFG.isp_base, REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT, 1U );

            TEST_CFG.corrupted = true;
        }
    }

    if ( !TEST_CFG.test_done ) {
        uint32_t all_faults_raised = reg_read( TEST_CFG.isp_base, REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND );
        if ( TEST_CFG.corrupted && ( all_faults_raised != 0U ) ) {
            TEST_CFG.test_done = true;
            TEST_CFG.test_status = AID_SUCCESS;
            TEST_CFG.counter = 0U;
            aid_fit_cdma_axi_writer_wxact_ostand_reg_restore();
        } else if ( TEST_CFG.counter > AID_FIT_DEFAULT_FRAME_TIMEOUT_THRESHOLD ) {
            TEST_CFG.test_done = true;
            TEST_CFG.test_status = AID_ERR_TIMEOUT;
            TEST_CFG.counter = 0U;
            aid_fit_cdma_axi_writer_wxact_ostand_reg_restore();
        } else {
            /* No action required */
        }
    } else {
        if ( TEST_CFG.counter >= TEST_DELAY_SUCCESS_FRAME_DELAY ) {
            ret = TEST_CFG.test_status;
        }
    }

    return ret;
}

const aid_fit_test_t *aid_fit_get_cdma_axi_writer_wxact_ostand( void )
{
    static const aid_fit_test_t test = {
        .setup = aid_fit_cdma_axi_writer_wxact_ostand_setup,
        .teardown = aid_fit_cdma_axi_writer_wxact_ostand_teardown,
        .event_handler = aid_fit_cdma_axi_writer_wxact_ostand_event_handler,
        .fault = AID_SW_FAULT_FIT_CDMA_AXI_WRITER_WXACT_OSTAND,
    };
    return &test;
}
