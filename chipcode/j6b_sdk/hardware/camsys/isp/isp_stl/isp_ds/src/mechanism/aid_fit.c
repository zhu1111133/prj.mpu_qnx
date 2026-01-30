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

/** @file aid_fit.c
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/aid_fit.h>
#include <arm/aid/mechanism/fit/aid_fit_ca_correction_address_error.h>
#include <arm/aid/mechanism/fit/aid_fit_ca_correction_address_range_error.h>
#include <arm/aid/mechanism/fit/aid_fit_cdma_axi_overread.h>
#include <arm/aid/mechanism/fit/aid_fit_cdma_axi_overwrite.h>
#include <arm/aid/mechanism/fit/aid_fit_cdma_axi_reader_rxnfr_ostand.h>
#include <arm/aid/mechanism/fit/aid_fit_cdma_axi_writer_wmaxwait.h>
#include <arm/aid/mechanism/fit/aid_fit_cdma_axi_writer_wxact_ostand.h>
#include <arm/aid/mechanism/fit/aid_fit_config_checker_configuration_fault.h>
#include <arm/aid/mechanism/fit/aid_fit_crc_check_output_mismatch.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_fault_collector.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_hblank_above_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_hblank_below_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_height_above_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_height_below_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_manual_trigger.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_vblank_above_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_vblank_below_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_width_above_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_check_width_below_limit.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_repeat_error.h>
#include <arm/aid/mechanism/fit/aid_fit_frame_repeat_warning.h>
#include <arm/aid/mechanism/fit/aid_fit_ic_metering_access_out_of_range.h>
#include <arm/aid/mechanism/fit/aid_fit_ic_pclk_address_range.h>
#include <arm/aid/mechanism/fit/aid_fit_ic_vclk2_address_range.h>
#include <arm/aid/mechanism/fit/aid_fit_ic_vclk_address_range.h>
#include <arm/aid/mechanism/fit/aid_fit_input_formatter_parameter_error.h>
#include <arm/aid/mechanism/fit/aid_fit_iridix_internal_error.h>
#include <arm/aid/mechanism/fit/aid_fit_iridix_parameter_error.h>
#include <arm/aid/mechanism/fit/aid_fit_line_repeat_detector_error.h>
#include <arm/aid/mechanism/fit/aid_fit_line_repeat_detector_warning.h>
#include <arm/aid/mechanism/fit/aid_fit_mbist_crc_mismatch.h>
#include <arm/aid/mechanism/fit/aid_fit_mbist_test_collision.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_axi_writer_frame_dropped.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_axi_writer_user_intfc.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_axi_writer_wmaxwait.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_axi_writer_wxact_ostand.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_buffer_access_error.h>
#include <arm/aid/mechanism/fit/aid_fit_mcbe_serializer_unsupported_fmt.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_reader_armaxwait.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_reader_rxnfr_ostand.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_writer_frame_dropped.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_writer_wmaxwait.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_axi_writer_wxact_ostand.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_buffer_access_error.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_deserializer_unsupported_fmt.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_fb_manager_pool_overflow.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_input_stats_overrun.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_pq_invalid_slot_mode.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_read_geometry_mismatch.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_scheduler_slot_error.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_serializer_output_overflow.h>
#include <arm/aid/mechanism/fit/aid_fit_mcfe_serializer_unsupported_fmt.h>
#include <arm/aid/mechanism/fit/aid_fit_stream_crossbar_invalid_config.h>
#include <arm/aid/mechanism/fit/aid_fit_test_common.h>
#include <arm/aid/param_checks/aid_assert.h>
#include <arm/aid/param_checks/aid_event_processing_checks.h>
#include <arm/aid/param_checks/aid_mechanism_config_checks.h>

#include "hb_comm_isp.h"

/** @brief The state of the recovery flow. */
enum aid_recovery_flow_state {
    AID_RECOVERY_STATE_INACTIVE = 0, ///< Default state, no recovery flow is being performed.
    AID_RECOVERY_STATE_BEGIN, ///< Used to flag the request for recovery flow. Stops the MCFE scheduler and clears PQ
    AID_RECOVERY_STATE_WAIT_FOR_PQ_CLEAR,         ///< Waits for PQ to be cleared, can timeout
    AID_RECOVERY_STATE_WAIT_FOR_BUFFERS_CANCELED, ///< Pools buffer status until they are cancelled/normal, can timeout
    AID_RECOVERY_STATE_TIMEOUT,
    AID_RECOVERY_STATE_MAX, ///< Number of states in this enum
};

#define AID_RECOVERY_GLOBAL_FSM_READS                                                                                  \
    ( 250U ) ///< Number of dummy register reads to create the correct delay for global FSM reset

#define AID_RECOVERY_GLOBAL_ATTEMPTS                                                                                   \
    ( 25000U ) ///< Number of register reads before timeout occurs. The global recoery timeout is 50000 VCLKs.
               ///< In the worst case (VCLK=PCLK) the ISP responds within 1 clock cycle and each APB
               ///< transaction is atleast 2 cycles long, therefore the number of register reads is 25000

static struct {
    const aid_mechanism_config_t *cfg; ///< Pointer to the global config.
    const aid_fit_test_t *test;        ///< Pointer to the current running test, NULL when no tests are left to run.
    uint64_t test_started_mask;        ///< Bit mask of successful test setup calls.
    uint64_t test_failed_mask;         ///< Bit mask of failed tests.
    uint64_t test_success_mask;        ///< Bit mask of successful tests.
    uint8_t test_index;                ///< Currently running test index.
    bool is_initialized;               ///< Whether or not the module has been initialized.
    volatile bool is_running;          ///< True when there are outstanding FIT tests running, false when finished.
    bool is_done_callback_needed;      ///< True if all tests have finished without error
    struct {
        enum aid_recovery_flow_state state; ///< State of the recovery flow.
        uint32_t tries;
    } recovery;

} s_fit[ISP_IP_MAX] = {0};


/**
 * @brief FIT getter type signature.
 * @returns Pointer to test descriptor.
 * @ingroup types
 */
typedef const aid_fit_test_t *( *aid_fit_getter_t )( void );

/** Array of test getters, these tests will be executed in order of the array.*/
static const aid_fit_getter_t s_fit_getters[] = {
    aid_fit_get_mcfe_axi_writer_frame_dropped,
    aid_fit_get_mcfe_buffer_access_error,
    aid_fit_get_mcfe_scheduler_pq_invalid_slot_mode,
    aid_fit_get_mcfe_fb_manager_pool_overflow,
    aid_fit_get_mcfe_serializer_output_overflow,
    aid_fit_get_ic_metering_access_out_of_range,
    aid_fit_get_ic_pclk_address_range,
    aid_fit_get_ic_vclk_address_range,
    aid_fit_get_ic_vclk2_address_range,
    aid_fit_get_fc_vblank_above_limit,
    aid_fit_get_fc_vblank_below_limit,
    aid_fit_get_mcfe_scheduler_slot_error,
    aid_fit_get_mcfe_scheduler_read_geometry_mismatch,
    aid_fit_get_line_repeat_detr_error,
    aid_fit_get_line_repeat_detr_warning,
    aid_fit_get_crc_check_output_mismatch,
    aid_fit_get_mcfe_scheduler_input_stats_overrun,
    aid_fit_get_mcfe_axi_reader_rxnfr_ostand,
    aid_fit_get_mcfe_deserializer_unsupported_fmt,
    aid_fit_get_mcfe_axi_reader_armaxwait,
    aid_fit_get_mcfe_axi_writer_wxact_ostand,
    aid_fit_get_mcfe_axi_writer_wmaxwait,
    aid_fit_get_mcfe_serializer_unsupported_fmt,
    aid_fit_get_frame_chk_manual_trigger,
    aid_fit_get_frame_chk_hblank_above_limit,
    aid_fit_get_frame_chk_hblank_below_limit,
    aid_fit_get_frame_chk_height_above_limit,
    aid_fit_get_frame_chk_height_below_limit,
    aid_fit_get_frame_chk_width_above_limit,
    aid_fit_get_frame_chk_width_below_limit,
    aid_fit_get_frame_chk_fault_collector,
    aid_fit_get_mbist_test_collision,
    aid_fit_get_mbist_crc_mismatch,
    aid_fit_get_iridix_internal_error,
    aid_fit_get_iridix_parameter_error,
    aid_fit_get_ca_corr_address_error,
    aid_fit_get_ca_corr_address_range_error,
    aid_fit_get_config_checker_configuration_fault,
    aid_fit_get_frame_repeat_error,
    aid_fit_get_frame_repeat_warning,
    aid_fit_get_input_formatter_parameter_error,
    aid_fit_get_stream_crossbar_invalid_config,
    aid_fit_get_mcbe_buffer_access_error,
    aid_fit_get_mcbe_axi_writer_frame_dropped,
    aid_fit_get_mcbe_axi_writer_user_intfc,
    aid_fit_get_mcbe_axi_writer_wxact_ostand,
    aid_fit_get_mcbe_axi_writer_wmaxwait,
    aid_fit_get_mcbe_serializer_unsupported_fmt,
    aid_fit_get_cdma_axi_overwrite,
    aid_fit_get_cdma_axi_overread,
    aid_fit_get_cdma_axi_writer_wxact_ostand,
    aid_fit_get_cdma_axi_writer_wmaxwait,
    aid_fit_get_cdma_axi_reader_rxnfr_ostand,
};


/**
 * @brief Get the current test mask
 * @return uint64_t bit mask where current test is set.
 */
static uint64_t get_current_test_mask( uint32_t hw_id )
{
    return ( uint64_t )( 1ULL << s_fit[hw_id].test_index );
}

/**
 * @brief Get total test count
 *
 * @return uint8_t Total number of tests
 */
static uint8_t get_test_count( void )
{
    return ( uint8_t )( sizeof( s_fit_getters ) / sizeof( s_fit_getters[0] ) );
}

/**
 * @brief Get the first test object
 *
 * @return const aid_fit_test_t* Pointer to test descriptor. Cannot be NULL.
 * @details Resets test index to 0.
 */
static const aid_fit_test_t *get_first_test( uint32_t hw_id )
{
    aid_assert( get_test_count() > 0U );
    s_fit[hw_id].test_index = 0U;
    aid_fit_test_t const *const next = s_fit_getters[s_fit[hw_id].test_index]();

    aid_assert( next != NULL );
    if ( next != NULL /* LCOV_EXCL_LINE */ ) {
        aid_assert( next->event_handler != NULL );
        aid_assert( next->teardown != NULL );
        aid_assert( next->setup != NULL );
    }

    return next;
}

/**
 * @brief Get the next test object
 *
 * @return const aid_fit_test_t* Pointer to the next test, NULL if no tests left.
 * @details Increments the test index and returns the next test
 */
static const aid_fit_test_t *get_next_test( uint32_t hw_id )
{
    ++s_fit[hw_id].test_index;
    aid_fit_test_t const *const next =
        ( s_fit[hw_id].test_index < get_test_count() ) ? s_fit_getters[s_fit[hw_id].test_index]() : NULL;

    if ( next != NULL ) {
        aid_assert( next->event_handler != NULL );
        aid_assert( next->teardown != NULL );
        aid_assert( next->setup != NULL );
    }

    return next;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_fit_post_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // Check if the parameters are valid.
    aid_error_t res = aid_check_mechanism_config( cfg );

    if ( ( res == AID_SUCCESS ) && s_fit[hw_id].is_initialized ) {
        res = AID_ERR_BUSY;
    }

    if ( res == AID_SUCCESS ) {
        s_fit[hw_id].cfg = cfg;
        s_fit[hw_id].test_started_mask = 0U;
        s_fit[hw_id].test_failed_mask = 0U;
        s_fit[hw_id].test_success_mask = 0U;
        s_fit[hw_id].test = get_first_test( hw_id );
        s_fit[hw_id].is_initialized = true;
        s_fit[hw_id].is_running = true;
        s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_INACTIVE;
    }

    return res;
}


// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_fit_post_stop( uint32_t hw_id )
{
    aid_error_t res = AID_SUCCESS;

    if ( !s_fit[hw_id].is_initialized ) {
        res = AID_ERR_NOT_READY;
    }

    if ( res == AID_SUCCESS ) {
        s_fit[hw_id].is_running = false;
        s_fit[hw_id].is_initialized = false;
    }

    return res;
}

static bool fit_is_recovery_active( uint32_t hw_id )
{
    return s_fit[hw_id].recovery.state != AID_RECOVERY_STATE_INACTIVE;
}

static aid_error_t aid_fit_handler(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    aid_error_t res = AID_SUCCESS;

    if ( ( s_fit[hw_id].is_initialized ) && ( s_fit[hw_id].is_running ) ) {
        // Store the mask to avoid computing it again.
        const uint64_t mask = get_current_test_mask( hw_id );

        // If the test has not been started.
        if ( ( s_fit[hw_id].test_started_mask & mask ) == 0U ) {
            s_fit[hw_id].test->setup(s_fit[hw_id].cfg );
            s_fit[hw_id].test_started_mask |= mask;
        }

        aid_error_t test_res = s_fit[hw_id].test->event_handler( evt, slot_id, evt_data );

        switch ( test_res ) {
        case AID_ERR_BUSY:
            // Override this
            break;

        case AID_SUCCESS:
            // test ran and completed successfully
            s_fit[hw_id].test_success_mask |= mask;
            break;

        default:
            s_fit[hw_id].test_failed_mask |= mask;
            s_fit[hw_id].cfg->common.callback_fault( hw_id, slot_id, s_fit[hw_id].test->fault );
            res = test_res;
            break;
        }

        // If the test is either successful OR failed tear down needs to be called.
        if ( ( ( s_fit[hw_id].test_success_mask | s_fit[hw_id].test_failed_mask ) & mask ) != 0U ) {
            s_fit[hw_id].test->teardown();

            // It is possible for the tests to put the ISP into an error state preventing further tests from being ran.
            if ( s_fit[hw_id].test->is_recovery_required ) {
                s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_BEGIN;
            }

            // Check if there are more tests to run.
            const aid_fit_test_t *next = get_next_test( hw_id );

            if ( next == NULL ) {
                // No more tests, mark as finished.
                s_fit[hw_id].is_running = false;

                if ( s_fit[hw_id].test_failed_mask == 0U ) {
                    // Only raise test done if there is no fails in the tests and there are no further tests.
                    s_fit[hw_id].is_done_callback_needed = true;
                }
            } else {
                s_fit[hw_id].test = next;
            }
        }
    }

    return res;
}


static void aid_recovery_begin( uint32_t hw_id )
{
    reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_SCHEDULER_MODE, 0U /* stop scheduler */ );

    // Clear PQ
    reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_PQ_CLEAR, 0U );
    reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_PQ_CLEAR, 1U );
    reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_PQ_CLEAR, 0U );

    s_fit[hw_id].recovery.tries = 0U; // Reset global attempt counter
    s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_WAIT_FOR_PQ_CLEAR;
}

static void aid_recovery_wait_for_pq_clear( uint32_t hw_id )
{
    if ( reg_read( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_PQ_LEVEL ) == 0U ) {
        reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET, 0U );
        reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET, 1U );

        /* Once a global fsm reset is set to '1', we need to wait for atleast 500 VCLK cycles before clearing. The
         * chosen number is 250 APB reads in the worst case scenario when VCLK=PCLK, the ISP responds within 1 clock
         * cycle and each APB transaction is atleast 2 cycles long . */
        for ( uint32_t read = 0; read < AID_RECOVERY_GLOBAL_FSM_READS; read++ ) {
            // volatile to avoid optimization
            volatile uint32_t dummy =
                reg_read( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET );
            AID_UNUSED( dummy );
        }
        reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET, 0U );

        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0, 0U );
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0, 1U );
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0, 0U );

        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0, 0U );
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0, 1U );
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0, 0U );

        s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_WAIT_FOR_BUFFERS_CANCELED;

    } else if ( s_fit[hw_id].recovery.tries > AID_RECOVERY_GLOBAL_ATTEMPTS ) {
        s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_TIMEOUT;
    } else {
        s_fit[hw_id].recovery.tries++;
    }
}

static void aid_recovery_wait_for_buffers_canceled( uint32_t hw_id )
{
    const uint32_t out_sts = reg_array1_read( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_OUT_BUFFERS_STATUS, 0 );
    const uint32_t raw_sts = reg_array1_read( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_STATUS, 0 );

    const bool out_buf_done =
        ( out_sts == 7U /* cancelled */ ) || ( out_sts == 0U /* empty */ ) || ( out_sts == 1U /* filled */ );
    const bool raw_buf_done =
        ( raw_sts == 7U /* cancelled */ ) || ( raw_sts == 0U /* empty */ ) || ( raw_sts == 1U /* filled */ );

    if ( out_buf_done && raw_buf_done ) {
        // Empty buffers
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_OUT_BUFFERS_STATUS, 0, 0U /* empty */ );
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_STATUS, 0, 0U /* empty */ );

        // Mark buffers as valid
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0, 1U );
        reg_array1_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0, 1U );

        // re-enable scheduler
        reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_SCHEDULER_MODE, 1U /* Manual scheduling */ );

        // Request frame gen to kick start
        reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST, 1U );
        reg_write( s_fit[hw_id].cfg->isp_base_vaddr, REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST, 0U );
        s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_INACTIVE;

    } else if ( s_fit[hw_id].recovery.tries > AID_RECOVERY_GLOBAL_ATTEMPTS ) {
        s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_TIMEOUT;
    } else {
        s_fit[hw_id].recovery.tries += 2U; /* tries in read ops */
    }
}

/**
 * @brief FIT recovery flow state machine
 * @details see #aid_recovery_flow_state for details of the state machine.
 */
static void aid_recovery_state_machine( uint32_t hw_id )
{
    aid_assert( s_fit[hw_id].recovery.state < AID_RECOVERY_STATE_MAX );
    aid_assert( s_fit[hw_id].recovery.state != AID_RECOVERY_STATE_INACTIVE );

    switch ( s_fit[hw_id].recovery.state ) {
        // No case for AID_RECOVERY_STATE_INACTIVE as this function should not be ran in that case.

    case AID_RECOVERY_STATE_BEGIN:
        aid_recovery_begin( hw_id );
        break;


    case AID_RECOVERY_STATE_WAIT_FOR_PQ_CLEAR:
        aid_recovery_wait_for_pq_clear( hw_id );
        break;

    case AID_RECOVERY_STATE_WAIT_FOR_BUFFERS_CANCELED:
        aid_recovery_wait_for_buffers_canceled( hw_id );
        break;

    default:
        // Timeout, or unkown state. Raise fault and disable recovery flow.
        s_fit[hw_id].is_done_callback_needed = false;
        s_fit[hw_id].recovery.state = AID_RECOVERY_STATE_INACTIVE;
        s_fit[hw_id].cfg->common.callback_fault( hw_id, ISP_INVAILD_VALUE, AID_SW_FAULT_FIT_RECOVERY_FLOW_FAILED );
        break;
    }
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_fit_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    aid_error_t res = aid_check_event_processing_args3( evt, slot_id, evt_data );

    if ( res == AID_SUCCESS ) {
        // Only run fit handler if no recovery is active.
        res = aid_fit_handler( hw_id, evt, slot_id, evt_data );

        // Run recovery state machine, this is a blocking process, if timeout occurs a fault is raised.
        while ( fit_is_recovery_active( hw_id ) ) {
            aid_recovery_state_machine(hw_id);
        }

        /* Check if callback is needed.  */
        if ( s_fit[hw_id].is_done_callback_needed ) {
            s_fit[hw_id].cfg->common.callback_status( hw_id, AID_MOD_FIT, AID_MODSTATUS_TEST_DONE );
            s_fit[hw_id].is_done_callback_needed = false;
        }
    }

    return res;
}
