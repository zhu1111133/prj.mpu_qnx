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

/** @file aid_mob.c
 * MOB functions.
 * This contains the Module-level BIST function definitons.
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/aid_mob.h>
#include <arm/aid/param_checks/aid_event_processing_checks.h>
#include <arm/aid/param_checks/aid_mechanism_config_checks.h>

#include "hb_comm_isp.h"

#define AID_MOB_POST_SAFETY_SLOT_INDEX ( 0U ) ///< Safety slot index in range 0-3 to apply POST MOB configuration to
#define AID_MOB_RUNTIME_SAFETY_SLOT_INDEX                                                                              \
    ( 3U )                                   ///< Safety slot index in range 0-3 to apply RUNTIME MOB configuration to
#define AID_MOB_TEST_MODE_POST_NORMAL ( 2U ) ///< Normal test mode for POST
#define AID_MOB_TEST_MODE_POST_FAULT_INJECTION ( 1U ) ///< Fault injection test mode for POST
#define AID_MOB_TEST_MODE_RUNTIME_NORMAL ( 60U )      ///< Normal test mode (Regular self-check) for runtime operation
#define AID_MOB_HW_BYPASS_ENABLE ( 1U )               ///< Value to be written to bypass hw module
#define AID_MOB_HW_BYPASS_DISABLE ( 0U )              ///< Value to be written to enable hw module


/**
 * @brief Wrapper macros to handle fault signal read out for hw MBIST module
 *
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define read_module_fault( base, module, type ) reg_read( base, REG_ISP_FE_FAULTS_STS_##module##_BIST_##type )

/**
 * @brief Wrapper macros to handle fault signal reset for hw MBIST module
 *
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define reset_module_fault( base, module, type ) reg_write( base, REG_ISP_FE_FAULTS_STS_##module##_BIST_##type, 1U )

/**
 * @brief MOB operation modes
 *
 */
typedef enum { AID_MOB_MODE_UNKNOWN, AID_MOB_MODE_POST, AID_MOB_MODE_RUNTIME } aid_mob_mode_t;

/**
 * @brief MOB operation submodes
 *
 */
typedef enum { AID_MOB_SUBMODE_UNKNOWN, AID_MOB_SUBMODE_NORMAL, AID_MOB_SUBMODE_FAULT_INJECTION } aid_mob_submode_t;

/**
 * @brief Local module configuration structure for MOB
 *
 */
static struct {
    const aid_mechanism_config_t *cfg; ///< Pointer to the global config.
    bool is_initialized;               ///< Whether or not the module has been initialized.
    aid_mob_mode_t mode;               ///< Current MOB mode, either AID_MOB_MODE_POST or AID_MOB_MODE_RUNTIME
    aid_mob_submode_t submode_curr;    ///< Current frame MOB submode, either SUBMODE_NORMAL or SUBMODE_FAULT_INJECTION
    aid_mob_submode_t submode_next;    ///< Next frame MOB submode, either SUBMODE_NORMAL or SUBMODE_FAULT_INJECTION
    bool submode_status;               ///< Status of the previous submode tests. True if all previous tests passed
} s_mob[ISP_IP_MAX] = {0};

/**
 * @brief       Configures Test mode register for each hw MBIST module with the supplied value
 *
 * @param[in]   test_mode Test mode value to be configured
 * @param[in]   index Safety slot index to be configured
 */
static void aid_mo_bist_write_test_mode( uint32_t hw_id, uint32_t test_mode, uint8_t index )
{
    void *base = s_mob[hw_id].cfg->slots[index].slot_cdma_vaddr;

    reg_write( base, REG_ISP_TEST_MODE_RAW_FRONTEND, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_FRAME_STITCH, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_SINTER, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_SCALER_RAW, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_RADIAL_SHADING, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_IRIDIX, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_DEMOSAIC, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_OUT_FORMAT, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_SCALER_RGB, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_CNR, test_mode );
    reg_write( base, REG_ISP_TEST_MODE_PF_CORRECTION, test_mode );
}

/**
 * @brief       Writes bypass register for each hw MBIST module with the supplied value
 *
 * @param[in]   bypass Bypass value to be configured
 * @param[in]   index Safety slot index
 */
static void aid_mo_bist_write_bypass( uint32_t hw_id, uint32_t bypass, uint8_t index )
{
    void *base = s_mob[hw_id].cfg->slots[index].slot_cdma_vaddr;

    reg_write( base, REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_FRAME_STITCH, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_SINTER, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_SCALER_RAW, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_RADIAL_SHADING, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_IRIDIX, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_DEMOSAIC, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_OUT_FORMAT, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_SCALER_RGB, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_CNR, bypass );
    reg_write( base, REG_ISP_PIPELINE_BYPASS_PF_CORRECTION, bypass );
}

/**
 * @brief       Resets BIST faults for each hw MBIST module
 *
 */
static void aid_mo_bist_reset_hw_faults( uint32_t hw_id )
{
    void *base = s_mob[hw_id].cfg->isp_base_vaddr;

    reset_module_fault( base, RAW_FRONTEND, CRC_MISMATCH );
    reset_module_fault( base, RAW_FRONTEND, TIMEOUT );
    reset_module_fault( base, RAW_FRONTEND, COLLISION );
    reset_module_fault( base, FRAME_STITCH, CRC_MISMATCH );
    reset_module_fault( base, FRAME_STITCH, TIMEOUT );
    reset_module_fault( base, FRAME_STITCH, COLLISION );
    reset_module_fault( base, SINTER, CRC_MISMATCH );
    reset_module_fault( base, SINTER, TIMEOUT );
    reset_module_fault( base, SINTER, COLLISION );
    reset_module_fault( base, SCALER_RAW, CRC_MISMATCH );
    reset_module_fault( base, SCALER_RAW, TIMEOUT );
    reset_module_fault( base, SCALER_RAW, COLLISION );
    reset_module_fault( base, RADIAL_SHADING, CRC_MISMATCH );
    reset_module_fault( base, RADIAL_SHADING, TIMEOUT );
    reset_module_fault( base, RADIAL_SHADING, COLLISION );
    reset_module_fault( base, IRIDIX, CRC_MISMATCH );
    reset_module_fault( base, IRIDIX, TIMEOUT );
    reset_module_fault( base, IRIDIX, COLLISION );
    reset_module_fault( base, DEMOSAIC, CRC_MISMATCH );
    reset_module_fault( base, DEMOSAIC, TIMEOUT );
    reset_module_fault( base, DEMOSAIC, COLLISION );
    reset_module_fault( base, OUT_FORMAT, CRC_MISMATCH );
    reset_module_fault( base, OUT_FORMAT, TIMEOUT );
    reset_module_fault( base, OUT_FORMAT, COLLISION );
    reset_module_fault( base, SCALER_RGB, CRC_MISMATCH );
    reset_module_fault( base, SCALER_RGB, TIMEOUT );
    reset_module_fault( base, SCALER_RGB, COLLISION );
    reset_module_fault( base, CNR, CRC_MISMATCH );
    reset_module_fault( base, CNR, TIMEOUT );
    reset_module_fault( base, CNR, COLLISION );
    reset_module_fault( base, PF_CORRECTION, CRC_MISMATCH );
    reset_module_fault( base, PF_CORRECTION, TIMEOUT );
    reset_module_fault( base, PF_CORRECTION, COLLISION );
}

/**
 * @brief Initialises hw MBIST modules for POST (Fault Injection) mode
 *
 */
static void aid_mo_bist_post_fault_injection_hw_init( uint32_t hw_id )
{
    // Temporarily disable hw modules with MBIST to trigger them in manual mode
    aid_mo_bist_write_bypass( hw_id, AID_MOB_HW_BYPASS_ENABLE, AID_MOB_POST_SAFETY_SLOT_INDEX );

    aid_mo_bist_write_test_mode( hw_id, AID_MOB_TEST_MODE_POST_FAULT_INJECTION, AID_MOB_POST_SAFETY_SLOT_INDEX );
}

/**
 * @brief Initialises hw MBIST modules for POST normal mode (Regular full frame self-check )
 *
 */
static void aid_mo_bist_post_normal_hw_init( uint32_t hw_id )
{
    // Temporarily disable hw modules with MBIST to trigger them in manual mode
    aid_mo_bist_write_bypass( hw_id, AID_MOB_HW_BYPASS_ENABLE, AID_MOB_POST_SAFETY_SLOT_INDEX );

    aid_mo_bist_write_test_mode( hw_id, AID_MOB_TEST_MODE_POST_NORMAL, AID_MOB_POST_SAFETY_SLOT_INDEX );
}

/**
 * @brief Reverts changes to hw MBIST modules made by aid_mo_bist_post_*_hw_init
 *
 */
static void aid_mo_bist_post_hw_deinit( uint32_t hw_id )
{
    void *base = s_mob[hw_id].cfg->slots[AID_MOB_POST_SAFETY_SLOT_INDEX].slot_cdma_vaddr;

    aid_mo_bist_write_bypass( hw_id, AID_MOB_HW_BYPASS_DISABLE, AID_MOB_POST_SAFETY_SLOT_INDEX );

    aid_mo_bist_write_test_mode( hw_id, 0U, AID_MOB_POST_SAFETY_SLOT_INDEX );

    reg_write( base, REG_ISP_TEST_MODE_TEST_TRIGGER, 0U );

    aid_mo_bist_reset_hw_faults( hw_id );
}

/**
 * @brief Initialises hw MBIST modules for normal operation (Regular self-check) mode
 *
 */
static void aid_mo_bist_runtime_hw_init( uint32_t hw_id )
{
    void *base = s_mob[hw_id].cfg->slots[AID_MOB_RUNTIME_SAFETY_SLOT_INDEX].slot_cdma_vaddr;

    aid_mo_bist_write_test_mode( hw_id, AID_MOB_TEST_MODE_RUNTIME_NORMAL, AID_MOB_RUNTIME_SAFETY_SLOT_INDEX );

    // Set Test trigger to 1, so MBIST test will start automatically on slot start
    reg_write( base, REG_ISP_TEST_MODE_TEST_TRIGGER, 1U );
}

/**
 * @brief Initialises hw MBIST modules for POST operation mode
 *
 */
static void aid_mo_bist_post_hw_init( uint32_t hw_id )
{
    aid_mo_bist_post_normal_hw_init( hw_id );
    aid_mo_bist_reset_hw_faults( hw_id );
}

/**
 * @brief Reverts changes to hw MBIST modules made by aid_mo_bist_runtime_hw_init
 *
 */
static void aid_mo_bist_runtime_hw_deinit( uint32_t hw_id )
{
    void *base = s_mob[hw_id].cfg->slots[AID_MOB_RUNTIME_SAFETY_SLOT_INDEX].slot_cdma_vaddr;

    aid_mo_bist_write_test_mode( hw_id, 0U, AID_MOB_RUNTIME_SAFETY_SLOT_INDEX );

    reg_write( base, REG_ISP_TEST_MODE_TEST_TRIGGER, 0U );
}

/**
 * @brief Configures ISP register for triggering hw MBIST tests in manual mode
 *
 */
static void aid_mo_bist_runtime_pre_trigger( uint32_t hw_id )
{
    // Set Test trigger to 0 on ISP so on the next CDMA in (has it set to 1) rising edge event will occur
    reg_write( s_mob[hw_id].cfg->isp_base_vaddr, REG_ISP_TEST_MODE_TEST_TRIGGER, 0U );
}

/**
 * @brief Triggering hw MBIST tests in manual mode
 *
 */
static void aid_mo_bist_post_trigger( uint32_t hw_id )
{
    // Set Test trigger to 0 and then to 1 to create rising edge event
    reg_write( s_mob[hw_id].cfg->isp_base_vaddr, REG_ISP_TEST_MODE_TEST_TRIGGER, 0U );
    reg_write( s_mob[hw_id].cfg->isp_base_vaddr, REG_ISP_TEST_MODE_TEST_TRIGGER, 1U );
}

/**
 * @brief   Checks hw MBIST fault signals for fault Injection mode
 *
 * @return  bool Returns true if all modules raised faults, false otherwise
 */
static bool aid_mo_bist_fault_injection_check( uint32_t hw_id )
{
    uint32_t fault = 1;

    // Fault injection mode, expecting fault from every module
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RAW_FRONTEND, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, FRAME_STITCH, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SINTER, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RAW, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RADIAL_SHADING, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, IRIDIX, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, DEMOSAIC, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RGB, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, CNR, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, OUT_FORMAT, CRC_MISMATCH );
    fault &= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, PF_CORRECTION, CRC_MISMATCH );

    // Read BIST Status bit from Stats valid status to check whether all hw MBIST have been completed
    // Active state means hw MBIST is done and modules are not busy
    fault &= aid_reg_io_read( s_mob[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_INTERRUPTS_STAT_VALID_OFFSET,
                              REG_ISP_FE_INTERRUPTS_STAT_VALID_BIST_STATUS_START,
                              REG_ISP_FE_INTERRUPTS_STAT_VALID_BIST_STATUS_EXTRA_BITS );


    // Reset faults unconditionally
    aid_mo_bist_reset_hw_faults( hw_id );

    return ( ( fault != 0U ) ? true : false );
}

/**
 * @brief   Checks hw MBIST fault signals for normal operation mode
 *
 * @return  bool Returns true if no modules raised faults, false otherwise
 */
static bool aid_mo_bist_normal_check( uint32_t hw_id )
{
    uint32_t fault = 0U;

    // Normal operation, expecting no faults
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RAW_FRONTEND, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RAW_FRONTEND, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RAW_FRONTEND, COLLISION );

    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, FRAME_STITCH, CRC_MISMATCH );
    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, FRAME_STITCH, TIMEOUT );
    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, FRAME_STITCH, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SINTER, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SINTER, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SINTER, COLLISION );

    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RAW, CRC_MISMATCH );
    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RAW, TIMEOUT );
    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RAW, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RADIAL_SHADING, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RADIAL_SHADING, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, RADIAL_SHADING, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, IRIDIX, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, IRIDIX, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, IRIDIX, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, DEMOSAIC, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, DEMOSAIC, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, DEMOSAIC, COLLISION );

    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RGB, CRC_MISMATCH );
    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RGB, TIMEOUT );
    //fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, SCALER_RGB, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, CNR, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, CNR, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, CNR, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, OUT_FORMAT, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, OUT_FORMAT, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, OUT_FORMAT, COLLISION );

    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, PF_CORRECTION, CRC_MISMATCH );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, PF_CORRECTION, TIMEOUT );
    fault |= read_module_fault( s_mob[hw_id].cfg->isp_base_vaddr, PF_CORRECTION, COLLISION );

    // Read BIST Status bit from Stats valid status to check whether all hw MBIST have been completed
    // Active state means hw MBIST is done and modules are not busy
    uint32_t timeout = aid_reg_io_read( s_mob[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_INTERRUPTS_STAT_VALID_OFFSET,
                                        REG_ISP_FE_INTERRUPTS_STAT_VALID_BIST_STATUS_START,
                                        REG_ISP_FE_INTERRUPTS_STAT_VALID_BIST_STATUS_EXTRA_BITS );
    fault |= ( ( timeout != 0U ) ? 0U : 1U );

    // If there were faults raised - reset
    if ( fault != 0U ) {
        aid_mo_bist_reset_hw_faults( hw_id );
    }

    return ( ( fault == 0U ) ? true : false );
}

static void aid_mo_bist_post_process_event(uint32_t hw_id, aid_event_t event, uint8_t slot_id )
{
    // Only safety slot events allowed
    if ( slot_id == aid_get_safety_slot_id( AID_MOB_POST_SAFETY_SLOT_INDEX ) ) {

        if ( event == AID_EVT_SOF_BE ) {

            // Update slot CDMA with the next submode configuration
            // This configuration will be loaded on the next SOF and checked on the next frame EOF
            // Current frame configuration is already loaded into ISP and will be checked on the next EOF

            // Update current submode as it is already loaded into ISP
            s_mob[hw_id].submode_curr = s_mob[hw_id].submode_next;

            if ( s_mob[hw_id].submode_next == AID_MOB_SUBMODE_NORMAL ) {
                s_mob[hw_id].submode_next = AID_MOB_SUBMODE_FAULT_INJECTION;
                aid_mo_bist_post_fault_injection_hw_init( hw_id );
            } else {
                s_mob[hw_id].submode_next = AID_MOB_SUBMODE_NORMAL;
                aid_mo_bist_post_normal_hw_init( hw_id );
            }

            // Manually trigger MBIST tests for the current ISP configuration so it can be checked on the following EOF
            aid_mo_bist_post_trigger( hw_id );

        } else if ( event == AID_EVT_EOF_BE ) {
            // Depending on the current submode (current ISP configuration) check MBIST hw modules status
            if ( s_mob[hw_id].submode_curr == AID_MOB_SUBMODE_NORMAL ) {
                s_mob[hw_id].submode_status = aid_mo_bist_normal_check( hw_id );
            } else {
                s_mob[hw_id].submode_status = aid_mo_bist_fault_injection_check( hw_id ) && s_mob[hw_id].submode_status;

                // This is the last test, check final result of all subtests and report
                if ( s_mob[hw_id].submode_status ) {
                    s_mob[hw_id].cfg->common.callback_status( hw_id, AID_MOD_MOB, AID_MODSTATUS_TEST_DONE );
                } else {
                    s_mob[hw_id].cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MOB_POST_FAILED );
                }
            }
        } else {
            ; /* No action required */
        }
    }
}

static void aid_mo_bist_runtime_process_event(uint32_t hw_id, aid_event_t event, uint8_t slot_id )
{
    // Check SOF of the reference slot to make required preparations to trigger hw MBIST
    if ( ( event == AID_EVT_SOF_BE ) && ( slot_id == s_mob[hw_id].cfg->ref_slot_id ) ) {
        aid_mo_bist_runtime_pre_trigger( hw_id );

        // Check results on EOF of the safety slot
    } else if ( ( event == AID_EVT_EOF_BE ) &&
                ( slot_id == aid_get_safety_slot_id( AID_MOB_RUNTIME_SAFETY_SLOT_INDEX ) ) ) {
        if ( aid_mo_bist_normal_check( hw_id ) ) {
            s_mob[hw_id].cfg->common.callback_status( hw_id, AID_MOD_MOB, AID_MODSTATUS_TEST_DONE );
        } else {
            s_mob[hw_id].cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MOB_RUNTIME_FAILED );
        }
    } else {
        ; /* No action required */
    }
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mo_bist_post_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // If already initialized, return an error.
    aid_error_t res = s_mob[hw_id].is_initialized ? AID_ERR_BUSY : AID_SUCCESS;

    // Check if the parameters are valid.
    res = ( res == AID_SUCCESS ) ? aid_check_mechanism_config( cfg ) : res;

    if ( res == AID_SUCCESS ) {

        s_mob[hw_id].cfg = cfg;

        // Configure hardware to run MOB in POST mode.
        aid_mo_bist_post_hw_init( hw_id );

        s_mob[hw_id].mode = AID_MOB_MODE_POST;
        s_mob[hw_id].submode_curr = AID_MOB_SUBMODE_NORMAL;
        s_mob[hw_id].submode_next = AID_MOB_SUBMODE_NORMAL;
        s_mob[hw_id].submode_status = true;
        s_mob[hw_id].is_initialized = true;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mo_bist_post_stop( uint32_t hw_id )
{
    aid_error_t res = AID_SUCCESS;

    if ( s_mob[hw_id].is_initialized && ( s_mob[hw_id].mode == AID_MOB_MODE_POST ) ) {

        aid_mo_bist_post_hw_deinit( hw_id );

        s_mob[hw_id].is_initialized = false;
        s_mob[hw_id].cfg = NULL;
        s_mob[hw_id].mode = AID_MOB_MODE_UNKNOWN;
        s_mob[hw_id].submode_curr = AID_MOB_SUBMODE_UNKNOWN;
        s_mob[hw_id].submode_next = AID_MOB_SUBMODE_UNKNOWN;
        s_mob[hw_id].submode_status = false;
    } else {
        res = AID_ERR_NOT_READY;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mo_bist_runtime_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // If already initialized, return an error.
    aid_error_t res = s_mob[hw_id].is_initialized ? AID_ERR_BUSY : AID_SUCCESS;

    // Check if the parameters are valid.
    res = ( res == AID_SUCCESS ) ? aid_check_mechanism_config( cfg ) : res;

    if ( res == AID_SUCCESS ) {

        s_mob[hw_id].cfg = cfg;

        // Configure hardware to run MOB in Runtime mode.
        aid_mo_bist_runtime_hw_init( hw_id );

        s_mob[hw_id].mode = AID_MOB_MODE_RUNTIME;
        s_mob[hw_id].submode_curr = AID_MOB_SUBMODE_NORMAL;
        s_mob[hw_id].submode_next = AID_MOB_SUBMODE_NORMAL;
        s_mob[hw_id].submode_status = true;
        s_mob[hw_id].is_initialized = true;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mo_bist_runtime_stop( uint32_t hw_id )
{
    aid_error_t res = AID_SUCCESS;

    if ( s_mob[hw_id].is_initialized && ( s_mob[hw_id].mode == AID_MOB_MODE_RUNTIME ) ) {

        aid_mo_bist_runtime_hw_deinit( hw_id );

        s_mob[hw_id].is_initialized = false;
        s_mob[hw_id].cfg = NULL;
        s_mob[hw_id].mode = AID_MOB_MODE_UNKNOWN;
        s_mob[hw_id].submode_curr = AID_MOB_SUBMODE_UNKNOWN;
        s_mob[hw_id].submode_next = AID_MOB_SUBMODE_UNKNOWN;
        s_mob[hw_id].submode_status = false;
    } else {
        res = AID_ERR_NOT_READY;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mo_bist_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    // Check if the parameters are valid.
    aid_error_t res = aid_check_event_processing_args3( evt, slot_id, evt_data );

    if ( res == AID_SUCCESS ) {

        // Depending on the mode MOB is running event handling is slightly different
        switch ( s_mob[hw_id].mode ) {

        // Fault injection mode
        case AID_MOB_MODE_POST:
            aid_mo_bist_post_process_event( hw_id, evt, slot_id );
            break;

        // Normal operation mode
        case AID_MOB_MODE_RUNTIME:
            aid_mo_bist_runtime_process_event( hw_id, evt, slot_id );
            break;

        default: {
            ; /* No action required, falls here if module is not initialised */
        } break;
        }
    }

    AID_UNUSED( evt_data );

    return res;
}