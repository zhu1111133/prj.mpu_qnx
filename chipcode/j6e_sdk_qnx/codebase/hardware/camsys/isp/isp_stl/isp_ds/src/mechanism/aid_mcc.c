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

/** @file aid_mcc.c
 * MCC functions.
 * This contains the MCFE CRC function definitions.
 */

#include <arm/aid/mechanism/aid_mcc.h>
#include <arm/aid/mechanism/aid_mcc_queue.h>
#include <arm/aid/param_checks/aid_event_processing_checks.h>
#include <arm/aid/param_checks/aid_mechanism_config_checks.h>

#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/types/aid_reg_id.h>

#include "hb_comm_isp.h"

#define MCC_MAX_QUEUES_PER_SLOT 4u
#define MCC_MAX_ELEMENTS_PER_QUEUE 10u
#define MCC_MAX_FE_SLOT 4u

enum {
    AID_MCFE_SLOT_MODE_STATE_INACTIVE = 0,
    AID_MCFE_SLOT_MODE_STATE_PASS_THROUGH = 1,
    AID_MCFE_SLOT_MODE_STATE_TDMF_FIXED = 2,
    AID_MCFE_SLOT_MODE_STATE_TDMF_FLEX = 3,
    AID_MCFE_SLOT_MODE_STATE_RAM_SOURCE = 4,
    AID_MCFE_SLOT_MODE_STATE_CONFIG_TRANSFER = 5,
    AID_MCFE_SLOT_MODE_STATE_CANCEL_AND_CLEAR_ERRORS = 6
};
typedef enum {
    AID_MCFE_SLOT_MODE_MIN = 0,
    AID_MCFE_SLOT_MODE_INACTIVE,
    AID_MCFE_SLOT_MODE_NORMAL,
    AID_MCFE_SLOT_MODE_MANUAL,
    AID_MCFE_SLOT_MODE_MAX
} aid_mcfe_slot_mode_type;

static uint32_t s_manual_crc_mask[AID_NUM_SLOTS] = {0};
static mcc_queue_t s_queue_arr[ISP_IP_MAX][AID_NUM_SLOTS][MCC_MAX_QUEUES_PER_SLOT] = {0};
static const aid_mechanism_config_t *s_callback_cfg;
static uint8_t s_initialised_flag[ISP_IP_MAX] = {0};

static aid_error_t aid_mcfe_crc_read_slot_inputs( uint32_t hw_id, uint8_t *slot_inputs_buf, uint32_t slot_id )
{
    aid_error_t status = AID_SUCCESS;
    aid_reg_arr_info_t const *temp_reg_arr_info = NULL;
    uint32_t temp_var = 0;

    temp_reg_arr_info = aid_reg_io_get_reg_array( AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_INPUTS );

    for ( uint32_t i = 0; i < temp_reg_arr_info->cols; ++i ) {
        status = aid_wrp_reg_read(hw_id, AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_INPUTS, slot_id, i, &temp_var );

        if ( status != AID_SUCCESS ) {
            break;
        }

        slot_inputs_buf[i] = (uint8_t)temp_var;
    }

    return status;
}

static aid_error_t aid_mcfe_crc_dual_line_check_slot_mode_2_3( uint32_t hw_id, uint32_t slot_id, uint32_t *check_result )
{
    aid_error_t status = AID_SUCCESS;

    uint8_t slot_inputs_idx = 0u;
    uint8_t slot_inputs[REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_Y] = {0};
    (void)memset( slot_inputs, 0xff, sizeof( slot_inputs ) );

    *check_result = 0;

    /*Read slot inputs for specific slot*/
    status = aid_mcfe_crc_read_slot_inputs( hw_id,  slot_inputs, slot_id );


    if ( status == AID_SUCCESS ) {
        uint8_t checked_indexes[REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_Y];
        uint8_t checked_indexes_max_idx = 0u;
        (void)memset( checked_indexes, 0xff, sizeof( checked_indexes ) );

        /*Gather input buffer ids*/
        for ( slot_inputs_idx = 0u; slot_inputs_idx < REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_Y; ++slot_inputs_idx ) {
            uint8_t input_idx = slot_inputs[slot_inputs_idx];
            uint8_t already_checked_flag = 0u;

            if ( input_idx == 255u ) {
                continue;
            }

            if ( input_idx > 3u ) {
                input_idx -= 4u;
            }

            /*Checking clone to see if input_idx was already checked*/
            uint8_t idx = 0u;
            for ( idx = 0u; idx < checked_indexes_max_idx; ++idx ) {
                if ( checked_indexes[idx] == input_idx ) {
                    already_checked_flag = 1u;
                    break;
                }
            }

            if ( already_checked_flag == 1u ) {
                continue;
            }

            /*Adding input inx to checked arr*/
            checked_indexes[checked_indexes_max_idx] = input_idx;
            checked_indexes_max_idx++;

            /*Read Input write buffer 1/2*/
            uint32_t input_wb_1 = 255u;
            uint32_t input_wb_2 = 255u;

            status = aid_wrp_reg_read( hw_id, AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, input_idx, 0u, &input_wb_1 );
            if ( ( status == AID_SUCCESS ) && ( input_wb_1 != 255u ) ) {
                *check_result |= reg_array1_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG,
                                                  input_wb_1 );
            }

            if ( ( status == AID_SUCCESS ) && ( *check_result == 0u ) ) {
                status =
                    aid_wrp_reg_read( hw_id, AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_WRITE_BUFFER2, input_idx, 0u, &input_wb_2 );
                if ( ( status == AID_SUCCESS ) && ( input_wb_2 != 255u ) ) {
                    *check_result |= reg_array1_read( s_callback_cfg->isp_base_vaddr,
                                                      REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG, input_wb_2 );
                }
            }

            if ( ( status != AID_SUCCESS ) || ( *check_result != 0u ) ) {
                break;
            }
        }
    }

    return status;
}

static aid_error_t aid_mcfe_crc_dual_line_check_slot_mode_4( uint32_t hw_id, uint32_t slot_id, uint32_t *check_result )
{
    aid_error_t status = AID_SUCCESS;

    uint8_t slot_inputs[REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_Y] = {0};
    uint8_t slot_inputs_idx;

    (void)memset( slot_inputs, 0xff, sizeof( slot_inputs ) );
    *check_result = 0;

    status = aid_mcfe_crc_read_slot_inputs( hw_id,  slot_inputs, slot_id );


    if ( status == AID_SUCCESS ) {
        for ( slot_inputs_idx = 0; slot_inputs_idx < REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_Y; ++slot_inputs_idx ) {
            if ( slot_inputs[slot_inputs_idx] != 255u ) {
                *check_result = reg_array1_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG,
                                                 slot_inputs[slot_inputs_idx] );
            }

            if ( *check_result != 0u ) {
                break;
            }
        }
    }

    return status;
}

static aid_error_t aid_mcfe_crc_dual_line_active_check( uint32_t hw_id, uint8_t slot_id, uint32_t *check_result )
{
    aid_error_t status = AID_SUCCESS;

    uint32_t slot_mode = reg_array1_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FE_MCFE_SLOT_MODE, slot_id );

    switch ( slot_mode ) {
    case 2:
        /* fall through */
    case 3:
        status = aid_mcfe_crc_dual_line_check_slot_mode_2_3( hw_id, slot_id, check_result );
        break;
    case 4:
        status = aid_mcfe_crc_dual_line_check_slot_mode_4( hw_id, slot_id, check_result );
        break;
    default:
        /* No action required */
        break;
    }

    return status;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mcfe_crc_runtime_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    static mcc_queue_data_t element_pool[AID_NUM_SLOTS * MCC_MAX_QUEUES_PER_SLOT][MCC_MAX_ELEMENTS_PER_QUEUE] = {};

    // Check if the parameters are valid.
    aid_error_t status = aid_check_mechanism_config( cfg );
    s_callback_cfg = cfg;

    if ( s_initialised_flag[hw_id] == 1u ) {
        status = AID_ERR_BUSY;
    }

    if ( status == AID_SUCCESS ) {
        uint32_t element_pool_id = 0;
        for ( uint32_t i = 0; i < AID_NUM_SLOTS; ++i ) {

            for ( uint32_t k = 0; k < MCC_MAX_QUEUES_PER_SLOT; ++k ) {
                mcc_queue_create( &s_queue_arr[hw_id][i][k], element_pool[element_pool_id], MCC_MAX_ELEMENTS_PER_QUEUE );
                element_pool_id++;
            }
        }

        s_initialised_flag[hw_id] = 1u;
    }

    return status;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mcfe_crc_runtime_stop( uint32_t hw_id )
{
    aid_error_t status = AID_SUCCESS;

    if ( s_initialised_flag[hw_id] != 1u ) {
        status = AID_ERR_NOT_READY;
    }

    if ( status == AID_SUCCESS ) {
        for ( uint32_t i = 0; i < AID_NUM_SLOTS; ++i ) {
            for ( uint32_t k = 0; k < MCC_MAX_QUEUES_PER_SLOT; ++k ) {
                mcc_queue_destroy( &s_queue_arr[hw_id][i][k] );
            }
        }
    }

    s_initialised_flag[hw_id] = 0u;

    return status;
}

static aid_error_t aid_mcfe_crc_fill_crc_op(uint32_t hw_id, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    aid_error_t status = AID_SUCCESS;
    uint32_t temp_reg;

    switch ( evt_data->port_id ) {
    case 0:
        temp_reg = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_1 );
        break;
    case 1:
        temp_reg = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_2 );
        break;
    case 2:
        temp_reg = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_3 );
        break;
    case 3:
        /* fall through */
    default:
        temp_reg = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_4 );
        break;
    }

    mcc_queue_data_t queue_el = {0};
    queue_el.CRC = temp_reg;
    status = mcc_queue_enqueue( &s_queue_arr[hw_id][slot_id][evt_data->port_id], queue_el );
    if ( status != AID_SUCCESS ) {
        s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MCC_FRAME_QUEUE_OVERFLOW );
    }

    return status;
}

static aid_error_t aid_mcfe_crc_fill_crc_op_manual(uint32_t hw_id, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    aid_error_t status = AID_SUCCESS;

    /*Saving last mask to be used on dequeue*/
    s_manual_crc_mask[slot_id] = evt_data->crc_data.valid_mask;

    for ( uint8_t i = 0; i < MCC_MAX_FE_SLOT; ++i ) {
        uint8_t mask = 1u << i;
        if ( ( s_manual_crc_mask[slot_id] & mask ) != 0u ) {
            mcc_queue_data_t queue_el = {0};
            queue_el.CRC = evt_data->crc_data.crc_array[i];

            status = mcc_queue_enqueue( &s_queue_arr[hw_id][slot_id][i], queue_el );
            if ( status != AID_SUCCESS ) {
                s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MCC_FRAME_QUEUE_OVERFLOW );
            }
        }
    }

    return status;
}

static uint32_t aid_mcfe_crc_read_channel_select( uint8_t channel_id )
{
    uint32_t output = 0;

    switch ( channel_id ) {
    case 0:
        output = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CHANNEL1_SELECT );
        break;
    case 1:
        output = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CHANNEL2_SELECT );
        break;
    case 2:
        output = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CHANNEL3_SELECT );
        break;
    case 3:
        /* fall through */
    default:
        output = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CHANNEL4_SELECT );
        break;
    }

    return output;
}

static uint32_t aid_mcfe_crc_read_crc_out( uint32_t channel_id )
{
    uint32_t output_crc = 0;

    switch ( channel_id ) {
    case 0:
        output_crc = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_1 );
        break;
    case 1:
        output_crc = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_2 );
        break;
    case 2:
        output_crc = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_3 );
        break;
    case 3:
        /* fall through */
    default:
        output_crc = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_4 );
        break;
    }

    return output_crc;
}

static aid_error_t aid_mcfe_crc_queue_flush(uint32_t hw_id, uint8_t slot_id )
{
    aid_error_t status = AID_SUCCESS;
    uint8_t slot_input_lut[MCC_MAX_QUEUES_PER_SLOT] = {0};
    status = aid_mcfe_crc_read_slot_inputs( hw_id, slot_input_lut, slot_id );
    if ( status == AID_SUCCESS ) {
        for ( uint8_t i = 0; i < MCC_MAX_FE_SLOT; ++i ) {
            const mcc_queue_data_t *queue_el;
            if ( slot_input_lut[i] >= MCC_MAX_QUEUES_PER_SLOT ) {
                continue;
            }
            // Pop all queueed elements for current slot and input
            do {
                queue_el = mcc_queue_dequeue( &s_queue_arr[hw_id][slot_id][slot_input_lut[i]] );
            } while ( queue_el != NULL );
        }
    }
    return status;
}

static aid_error_t aid_mcfe_crc_verify_crc_op(uint32_t hw_id, uint8_t slot_id )
{
    aid_error_t status = AID_SUCCESS;

    uint32_t channel_switch_crc = 0;
    uint8_t slot_input_lut[MCC_MAX_QUEUES_PER_SLOT] = {0};
    uint32_t slot_route_dest = 0;
    uint32_t bypass_channel_switch = 0;

    /*Reading slot_input LUT*/
    status = aid_mcfe_crc_read_slot_inputs( hw_id,  slot_input_lut, slot_id );

    if ( status == AID_SUCCESS ) {

        for ( uint8_t i = 0; i < MCC_MAX_FE_SLOT; ++i ) {

            if ( slot_input_lut[i] >= 4u ) {
                continue;
            }

            uint8_t mcfe_fe_channel_output = i;

            bypass_channel_switch = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_BYPASS_CHANNEL_SWITCH );

            if ( bypass_channel_switch != 0u ) {
                slot_route_dest = i;
            } else {
                slot_route_dest = aid_mcfe_crc_read_channel_select( mcfe_fe_channel_output );
            }

            channel_switch_crc = aid_mcfe_crc_read_crc_out( slot_route_dest );

            const mcc_queue_data_t *queue_el = mcc_queue_dequeue( &s_queue_arr[hw_id][slot_id][slot_input_lut[i]] );

            uint8_t fault_raised = 0;
            if ( queue_el == NULL ) {
                s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MCC_FRAME_QUEUE_EMPTY );
                fault_raised = 1u;
            } else {
                if ( queue_el->CRC != channel_switch_crc ) {
                    s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MCC_INVALID_FRAME_CRC_SCHEDULED );
                    fault_raised = 1u;
                }
            }

            if ( fault_raised == 1u ) {
                break;
            }
        }
    }

    return status;
}

static aid_error_t aid_mcfe_crc_verify_crc_op_manual(uint32_t hw_id, uint8_t slot_id )
{
    aid_error_t status = AID_SUCCESS;

    uint32_t channel_switch_crc = 0;
    uint32_t slot_route_dest = 0;
    uint32_t bypass_channel_switch = 0;

    for ( uint8_t i = 0; i < MCC_MAX_FE_SLOT; ++i ) {

        uint8_t mask = 1u << i;
        if ( ( s_manual_crc_mask[slot_id] & mask ) == 0u ) {
            continue;
        }

        uint8_t mcfe_fe_channel_output = i;

        bypass_channel_switch = reg_read( s_callback_cfg->isp_base_vaddr, REG_ISP_PIPELINE_BYPASS_CHANNEL_SWITCH );

        if ( bypass_channel_switch != 0u ) {
            slot_route_dest = i;
        } else {
            slot_route_dest = aid_mcfe_crc_read_channel_select( mcfe_fe_channel_output );
        }

        channel_switch_crc = aid_mcfe_crc_read_crc_out( slot_route_dest );

        const mcc_queue_data_t *queue_el = mcc_queue_dequeue( &s_queue_arr[hw_id][slot_id][i] );

        uint8_t fault_raised = 0;
        if ( queue_el == NULL ) {
            s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MCC_FRAME_QUEUE_EMPTY );
            fault_raised = 1u;
        } else {
            if ( queue_el->CRC != channel_switch_crc ) {
                s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_MCC_INVALID_FRAME_CRC_SCHEDULED );
                fault_raised = 1u;
            }
        }

        if ( fault_raised == 1u ) {
            break;
        }
    }

    return status;
}

static aid_error_t aid_mcfe_read_slot_mode(uint32_t hw_id,  uint8_t slot_id, aid_mcfe_slot_mode_type *output )
{
    aid_error_t status = AID_SUCCESS;
    uint32_t temp_reg = 0u;

    status = aid_wrp_reg_read(hw_id, AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_MODE, slot_id, 0u, &temp_reg );

    if ( status == AID_SUCCESS ) {
        switch ( temp_reg ) {
        case AID_MCFE_SLOT_MODE_STATE_PASS_THROUGH:
            /* fall through */
        case AID_MCFE_SLOT_MODE_STATE_TDMF_FIXED:
            /* fall through */
        case AID_MCFE_SLOT_MODE_STATE_TDMF_FLEX:
            *output = AID_MCFE_SLOT_MODE_NORMAL;
            break;
        case AID_MCFE_SLOT_MODE_STATE_RAM_SOURCE:
            *output = AID_MCFE_SLOT_MODE_MANUAL;
            break;
        case AID_MCFE_SLOT_MODE_STATE_CONFIG_TRANSFER:
            /* fall through */
        case AID_MCFE_SLOT_MODE_STATE_CANCEL_AND_CLEAR_ERRORS:
            /* fall through */
        case AID_MCFE_SLOT_MODE_STATE_INACTIVE:
            /* fall through */
        default:
            *output = AID_MCFE_SLOT_MODE_INACTIVE;
            break;
        }
    }

    return status;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_mcfe_crc_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id, const aid_event_data_t *evt_data )
{
    // Check if the parameters are valid.
    aid_error_t status = aid_check_event_processing_args3( evt, slot_id, evt_data );
    aid_mcfe_slot_mode_type slot_mode = AID_MCFE_SLOT_MODE_MIN;
    uint8_t skip_flag = 0;

    if ( ( status == AID_SUCCESS ) && ( s_initialised_flag[hw_id] == 1u ) ) {
        status = aid_mcfe_read_slot_mode(hw_id,  slot_id, &slot_mode );

        if ( status == AID_SUCCESS ) {
            uint32_t check_result = 0u;
            status = aid_mcfe_crc_dual_line_active_check(hw_id, slot_id, &check_result );
            if ( ( status == AID_SUCCESS ) && ( check_result != 0u ) ) {
                s_callback_cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_FIT_MCFE_DUAL_LINE_NOT_SUPPORTED );
                skip_flag = 1;
            }
        }

        if ( status == AID_SUCCESS ) {
            if ( slot_mode == AID_MCFE_SLOT_MODE_INACTIVE ) {
                skip_flag = 1;
            }

            if ( skip_flag == 0u ) {
                switch ( evt ) {

                case AID_EVT_EOF_FE:
                    if ( slot_mode == AID_MCFE_SLOT_MODE_NORMAL ) {
                        status = aid_mcfe_crc_fill_crc_op( hw_id, slot_id, evt_data );
                    } else {
                        status = aid_mcfe_crc_fill_crc_op_manual( hw_id, slot_id, evt_data );
                    }
                    break;

                case AID_EVT_EOF_BE:
                    if ( slot_mode == AID_MCFE_SLOT_MODE_NORMAL ) {
                        status = aid_mcfe_crc_verify_crc_op( hw_id, slot_id );
                    } else {
                        status = aid_mcfe_crc_verify_crc_op_manual( hw_id, slot_id );
                    }
                    break;

                case AID_EVT_MCC_QUEUE_FLUSH:
                    status = aid_mcfe_crc_queue_flush( hw_id, slot_id );
                    break;

                default:
                    /* No action required */
                    break;
                }
            }
        }
    }

    return status;
}
