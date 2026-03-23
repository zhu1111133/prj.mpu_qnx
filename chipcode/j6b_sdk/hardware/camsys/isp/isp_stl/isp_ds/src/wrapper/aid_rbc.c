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

/** @file aid_rbc.c
 * RBC functions.
 * This contains the Register Buffer CRC checker function definitions.
 */

#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/param_checks/aid_register_checks.h>
#include <arm/aid/param_checks/aid_wrapper_config_checks.h>
#include <arm/aid/util/aid_util_crc.h>
#include <arm/aid/wrapper/aid_rbc.h>

#include "hb_comm_isp.h"

#define AID_OUT_BUFFER_DESC_MAX                                                                                        \
    64u ///< This is the number of out buffer descriptors in the hardware, specific to C78AE.

#define AID_OUT_BUFFER_DESC_SIZE                                                                                       \
    8U ///< Number of uint32_t registers for each out buffer descriptor including the CRC offsets consistent with the
       ///< hardware.

#define AID_OUT_BUFFER_STATUS_INDEX ( 6U ) ///< Index of the status for each buffer descriptor.
#define AID_OUT_BUFFER_CRC_INDEX ( 7U )    ///< Index of the CRC for each buffer descriptor.

#define AID_OUT_BUFFER_BACKUP_SIZE                                                                                     \
    ( AID_OUT_BUFFER_DESC_SIZE * AID_OUT_BUFFER_DESC_MAX ) ///< Size of the backup table, includes CRC.

#define AID_OUT_BUFFER_HW_OFFSET                                                                                       \
    0x01000U ///< Hardware offset for out buffer descriptors, required to correctly calculate the offset for the backup
             ///< table.

#define AID_RBC_CRC_SEED 0xffff

/**
 * @brief Local module configuration structure for RBC.
 *
 */
static struct {
    const aid_wrapper_config_t *cfg; ///< Pointer to global config.

    uint32_t backup[AID_OUT_BUFFER_BACKUP_SIZE]; ///< Backup buffer for the out buffer register space. Mirrors the
                                                 ///< hardware layout for simplicity, this means 2*4*64 wasted bytes.

    uint16_t crc; ///< strores the computed CRC value for the backup. Used to compare against hardware value.

    bool is_backup_changed; ///< This flag will be set when the backup table has changed since the last CRC calculation.
                            ///< Used to determine if CRC needs to be re-calculated.
    bool is_initialized;    ///< This flag indicates whether or not the module has been initialized.
} s_rbc[ISP_IP_MAX] = {0};

/**
 * @brief Helper function to get a byte from uint32_t word.
 *
 * @param y Input word
 * @param start Start bit offset
 * @return uint8_t byte
 */
static inline uint8_t rbc_get_byte( const uint32_t word, const uint8_t start )
{
    return ( uint8_t )( ( ( word ) >> ( start ) ) & 0xffu );
}

/**
 * @brief Calculates CRC16 for the out buffer configuration descriptors given the buffer pointer.
 *
 * @param backup Pointer to the buffer
 * @return uint16_t CRC
 * @note Assumes the same layout as the hardware registers, skips the status and CRC registers.
 */
static uint16_t aid_rbc_crc( uint32_t const *const backup )
{
    uint16_t crc = AID_RBC_CRC_SEED;
    for ( size_t i = 0; i < AID_OUT_BUFFER_BACKUP_SIZE; i++ ) {

        const size_t desc_index = i % AID_OUT_BUFFER_DESC_SIZE;

        switch ( desc_index ) {
            // Skip the status and CRC registers
        case AID_OUT_BUFFER_STATUS_INDEX:
        case AID_OUT_BUFFER_CRC_INDEX:
            break;
        default: {
            const uint32_t data = backup[i];
            crc = aid_util_crc_byte( crc, rbc_get_byte( data, 24u ) );
            crc = aid_util_crc_byte( crc, rbc_get_byte( data, 16u ) );
            crc = aid_util_crc_byte( crc, rbc_get_byte( data, 8u ) );
            crc = aid_util_crc_byte( crc, rbc_get_byte( data, 0u ) );
        } break;
        }
    }

    return crc;
}

static void aid_rbc_read_from_hw( uint32_t hw_id )
{
    for ( uint32_t i = 0; i < AID_OUT_BUFFER_BACKUP_SIZE; i++ ) {
        s_rbc[hw_id].backup[i] = aid_reg_io_read( s_rbc[hw_id].cfg->reg_base_addr, AID_OUT_BUFFER_HW_OFFSET + ( i << 2U ),
                                           /* offset_bits */ 0,
                                           /* extra_bits */ 31 );
    }
}

static bool aid_rbc_is_hw_crc_ready( uint32_t hw_id )
{
    // Check if hardware CRC is ready to compare:
    bool is_hw_crc_ready = false;

    uint32_t reg_crc_invalid =
        reg_read( s_rbc[hw_id].cfg->reg_base_addr, REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_CALC_BUSY );

    if ( reg_crc_invalid == 0u ) {
        is_hw_crc_ready = true;
    } else {
        is_hw_crc_ready = false;
    }

    return is_hw_crc_ready;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_rbc_reg_write( uint32_t hw_id, const aid_reg_info_t *reg, uint32_t data )
{
    aid_error_t res = s_rbc[hw_id].is_initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( ( res == AID_SUCCESS ) && ( reg == NULL ) ) {
        res = AID_ERR_INVALID_PARAMETER;
    }

    if ( res == AID_SUCCESS ) {

        // First read the current value from backup table to check if the CRC will be impacted.
        uint32_t last_data = aid_reg_io_read( s_rbc[hw_id].backup, reg->offset_bytes - AID_OUT_BUFFER_HW_OFFSET,
                                              reg->offset_bits, reg->extra_bits );

        if ( ( last_data ^ data ) != 0U ) {
            // A change is required, let's write it to the table and re-compute the CRC.
            aid_reg_io_write( s_rbc[hw_id].backup, reg->offset_bytes - AID_OUT_BUFFER_HW_OFFSET, reg->offset_bits,
                              reg->extra_bits, data );

            // Only recompute the table CRC if we succeeded to write.
            s_rbc[hw_id].is_backup_changed = true;
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_rbc_reg_update( uint32_t hw_id )
{
    aid_error_t res = s_rbc[hw_id].is_initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( res == AID_SUCCESS ) {

        if ( s_rbc[hw_id].is_backup_changed ) {
            // Only compute the CRC when the backup table has changed to avoid needless computation.
            s_rbc[hw_id].crc = aid_rbc_crc( s_rbc[hw_id].backup );
            s_rbc[hw_id].is_backup_changed = false;
        }

        if ( aid_rbc_is_hw_crc_ready( hw_id ) ) {
            // At this point the hardware CRC is ready to be read, and we have a CRC backup value ready.
            uint32_t reg_value = reg_read( s_rbc[hw_id].cfg->reg_base_addr, REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC );

            // Lowest 16 bit are the CRC.
            const uint16_t hw_crc = ( uint16_t )( reg_value & 0xFFFFU );

            if ( hw_crc != s_rbc[hw_id].crc ) {
                /* Hardware CRC does not match our expected CRC, or we have failed to read the register. */
                /* Copy the backup to the hardware registers. */
                s_rbc[hw_id].cfg->common.callback_fault( hw_id, ISP_INVAILD_VALUE, AID_SW_FAULT_RBC_CRC_MISMATCH );
            }
        } else {
            // The hardware CRC is not ready to compare. This function assumes that the hardware CRC can be read at the
            // time of function call hence a fault is raised.
            s_rbc[hw_id].cfg->common.callback_fault( hw_id, ISP_INVAILD_VALUE, AID_SW_FAULT_RBC_CRC_UNAVAILABLE );
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_rbc_start( uint32_t hw_id, const aid_wrapper_config_t *cfg )
{
    // Check if the parameters are valid.
    // If already is_initialized, return an error.
    aid_error_t res = s_rbc[hw_id].is_initialized ? AID_ERR_BUSY : AID_SUCCESS;
    res = ( res == AID_SUCCESS ) ? aid_check_wrapper_config( cfg ) : res;

    if ( res == AID_SUCCESS ) {
        s_rbc[hw_id].cfg = cfg;

        // Initialize the local backup from hardware.
        aid_rbc_read_from_hw( hw_id );

        s_rbc[hw_id].is_backup_changed = true; // Force backup table CRC recomputation.
        s_rbc[hw_id].is_initialized = true;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
void aid_rbc_stop( uint32_t hw_id )
{
    if ( s_rbc[hw_id].is_initialized ) {
        s_rbc[hw_id].cfg = NULL;
        s_rbc[hw_id].is_initialized = false;
    }
}
