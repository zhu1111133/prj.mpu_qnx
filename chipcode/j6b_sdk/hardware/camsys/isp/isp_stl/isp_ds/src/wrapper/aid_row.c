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

/** @file aid_row.c
 * ROW functions.
 * This contains the Register Overwrite function definitions.
 */

#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/param_checks/aid_register_checks.h>
#include <arm/aid/param_checks/aid_wrapper_config_checks.h>
#include <arm/aid/util/aid_util_copy.h>
#include <arm/aid/wrapper/aid_row.h>

#include "hb_comm_isp.h"

#define AID_REG_REGION_1_START 0x00084U ///< Starts at Frame start mask [15:0]
#define AID_REG_REGION_1_END 0x000DCU   ///< Ends at Interrupt trigger [3:0]
#define AID_REG_REGION_1_SIZE                                                                                          \
    ( AID_REG_REGION_1_END - AID_REG_REGION_1_START +                                                                  \
      4U ) ///< The start and end are inclusive, we need to add 4 bytes to account for this

#define AID_REG_REGION_2_START 0x00100 ///< Starts at Input port 1 config
#define AID_REG_REGION_2_END 0x0012C   ///< Ends at  input port 1 Frame height
#define AID_REG_REGION_2_SIZE ( AID_REG_REGION_2_END - AID_REG_REGION_2_START + 4 )

#define AID_REG_REGION_3_START 0x00140 ///< Starts at Input port 2 config
#define AID_REG_REGION_3_END 0x0016C   ///< Ends at  input port 2 Frame height
#define AID_REG_REGION_3_SIZE ( AID_REG_REGION_3_END - AID_REG_REGION_3_START + 4 )

#define AID_REG_REGION_4_START 0x00180 ///< Starts at Input port 3 config
#define AID_REG_REGION_4_END 0x001AC   ///< Ends at  input port 3 Frame height
#define AID_REG_REGION_4_SIZE ( AID_REG_REGION_4_END - AID_REG_REGION_4_START + 4 )

#define AID_REG_REGION_5_START 0x001C0 ///< Starts at Input port 4 config
#define AID_REG_REGION_5_END 0x001EC   ///< Ends at  input port 4 Frame height
#define AID_REG_REGION_5_SIZE ( AID_REG_REGION_5_END - AID_REG_REGION_5_START + 4 )

#define AID_REG_REGION_6_START 0x001F0 ///< mode request register, shared for all 4 ports
#define AID_REG_REGION_6_END 0x001F0   ///< mode request register, shared for all 4 ports
#define AID_REG_REGION_6_SIZE ( AID_REG_REGION_6_END - AID_REG_REGION_6_START + 4 )

#define AID_REG_REGION_7_START 0x003E0 ///< Starts at Stream1 crossbar config
#define AID_REG_REGION_7_END 0x003EC   ///< Ends at Stream4 crossbar config
#define AID_REG_REGION_7_SIZE ( AID_REG_REGION_7_END - AID_REG_REGION_7_START + 4 )


#define AID_REG_REGION_8_START 0x00400 ///< Stats at MCFE FIFO configuration
#define AID_REG_REGION_8_END 0x00730   ///< Ends at MCFE Fifo3/4 watermark
#define AID_REG_REGION_8_SIZE ( AID_REG_REGION_8_END - AID_REG_REGION_8_START + 4 )

#define AID_REG_REGION_9_START 0x00380 ///< Starts at Frame stats reset
#define AID_REG_REGION_9_END 0x00384   ///< Ends at Frame stats hold
#define AID_REG_REGION_9_SIZE ( AID_REG_REGION_9_END - AID_REG_REGION_9_START + 4 )

#define AID_REG_REGION_10_START 0x01C00 ///< Starts at faults_cfg Mask ic sconfig pclk top apb fault s address range
#define AID_REG_REGION_10_END 0x01C44   ///< Ends at faults_cfg Mask ro cdma axi araddr error validchk
#define AID_REG_REGION_10_SIZE ( AID_REG_REGION_10_END - AID_REG_REGION_10_START + 4 )

#define AID_REG_REGION_11_START                                                                                        \
    0x01C90 ///< Starts at faults_cfg Mask Interrupt ic sconfig pclk top apb fault s address range
#define AID_REG_REGION_11_END 0x01CD4 ///< Ends at faults_cfg Mask Interrupt ro cdma axi araddr error validchk
#define AID_REG_REGION_11_SIZE ( AID_REG_REGION_11_END - AID_REG_REGION_11_START + 4 )

enum {
    AID_ROW_BACKUP_INTERRUPTS,
    AID_ROW_BACKUP_PORT1,
    AID_ROW_BACKUP_PORT2,
    AID_ROW_BACKUP_PORT3,
    AID_ROW_BACKUP_PORT4,
    AID_ROW_BACKUP_PORT_MODE_N_FREEZE,
    AID_ROW_BACKUP_STREAM_XBAR,
    AID_ROW_BACKUP_MCFE,
    AID_ROW_BACKUP_FRAME_STATS,
    AID_ROW_BACKUP_MASK,
    AID_ROW_BACKUP_MASK_INTERRUPT,
    AID_ROW_BACKUP_MAX
};

typedef struct {
    void *ptr;
    size_t size;
    uint32_t hw_offset;
} backup_region_t;
static struct {
    bool initialized;                ///< Whether or not the module has been initialized.
    const aid_wrapper_config_t *cfg; ///< Pointer to global config.

    struct {
        uint32_t : 0;                              ///< Alignment
        uint8_t region_1[AID_REG_REGION_1_SIZE];   ///< 0x00084 -> 0x000DC
        uint8_t region_2[AID_REG_REGION_2_SIZE];   ///< 0x00100 -> 0x0012C
        uint8_t region_3[AID_REG_REGION_3_SIZE];   ///< 0x00140 -> 0x0016C
        uint8_t region_4[AID_REG_REGION_4_SIZE];   ///< 0x00180 -> 0x001AC
        uint8_t region_5[AID_REG_REGION_5_SIZE];   ///< 0x001C0 -> 0x001EC
        uint8_t region_6[AID_REG_REGION_6_SIZE];   ///< 0x001F0 -> 0x001F0
        uint8_t region_7[AID_REG_REGION_7_SIZE];   ///< 0x003E0 -> 0x003EC
        uint8_t region_8[AID_REG_REGION_8_SIZE];   ///< 0x00400 -> 0x00730
        uint8_t region_9[AID_REG_REGION_9_SIZE];   ///< 0x00380 -> 0x00384
        uint8_t region_10[AID_REG_REGION_10_SIZE]; ///< 0x01C00 -> 0x01C44
        uint8_t region_11[AID_REG_REGION_11_SIZE]; ///< 0x01C90 -> 0x01CD4
    } reg_backup;

    backup_region_t regions[AID_ROW_BACKUP_MAX]; ///<  Region descriptors
} s_row[ISP_IP_MAX];

static backup_region_t *aid_row_get_backup_table( uint32_t hw_id, const aid_reg_info_t *reg )
{
    backup_region_t *region = NULL;

    // Up casting to common type
    const size_t target = reg->offset_bytes;

    for ( uint32_t i = 0; i < (uint32_t)AID_ROW_BACKUP_MAX; i++ ) {
        const size_t lower = s_row[hw_id].regions[i].hw_offset;
        const size_t upper = lower + s_row[hw_id].regions[i].size;

        if ( ( target >= lower ) && ( target < upper ) ) {
            region = &s_row[hw_id].regions[i];
            break;
        }
    }

    return region;
}


// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_row_reg_write( uint32_t hw_id, const aid_reg_info_t *reg, uint32_t data )
{
    aid_error_t res = s_row[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( ( res == AID_SUCCESS ) && ( reg == NULL ) ) {
        res = AID_ERR_INVALID_PARAMETER;
    }

    if ( res == AID_SUCCESS ) {
        const backup_region_t *region = aid_row_get_backup_table( hw_id, reg );

        if ( region == NULL ) {
            /* This branch can only be reached if a register is not included in
             * aid_row_get_backup_table or if the hardware offsets are incorrect. Therefore we mark this as
             * unreachable for the purpose of coverage. AID_ERR_INVALID_PARAMETER is returned here to catch this in the
             * unit test.
             */
            res = AID_ERR_INVALID_PARAMETER;
        } else {
            /* subtract the backup offset from the offset bytes to fit the register in the table, and write */
            aid_reg_io_write( region->ptr, reg->offset_bytes - region->hw_offset, reg->offset_bits, reg->extra_bits,
                              data );
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_row_reg_update( uint32_t hw_id )
{
    aid_error_t res = s_row[hw_id].initialized ? AID_SUCCESS : AID_ERR_NOT_READY;

    if ( res == AID_SUCCESS ) {

        // On update the registers are updated with the backup table.
        void *dst = s_row[hw_id].cfg->reg_base_addr;

        for ( uint32_t i = 0; i < (uint32_t)AID_ROW_BACKUP_MAX; i++ ) {
            aid_util_copy_u32( dst, s_row[hw_id].regions[i].hw_offset, s_row[hw_id].regions[i].ptr, /* src_offset */ 0U,
                               s_row[hw_id].regions[i].size );
        }
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_row_start( uint32_t hw_id, const aid_wrapper_config_t *cfg )
{
    // Check if the parameters are valid.
    // If already initialized, return an error.
    aid_error_t res = s_row[hw_id].initialized ? AID_ERR_BUSY : AID_SUCCESS;
    res = ( res == AID_SUCCESS ) ? aid_check_wrapper_config( cfg ) : res;

    if ( res == AID_SUCCESS ) {
        s_row[hw_id].cfg = cfg;

        // On start we init the backup tables from the register memory
        void const *src = s_row[hw_id].cfg->reg_base_addr;

        s_row[hw_id].regions[AID_ROW_BACKUP_INTERRUPTS].ptr = (void *)&s_row[hw_id].reg_backup.region_1;
        s_row[hw_id].regions[AID_ROW_BACKUP_INTERRUPTS].size = sizeof( s_row[hw_id].reg_backup.region_1 );
        s_row[hw_id].regions[AID_ROW_BACKUP_INTERRUPTS].hw_offset = AID_REG_REGION_1_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_PORT1].ptr = (void *)&s_row[hw_id].reg_backup.region_2;
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT1].size = sizeof( s_row[hw_id].reg_backup.region_2 );
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT1].hw_offset = AID_REG_REGION_2_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_PORT2].ptr = (void *)&s_row[hw_id].reg_backup.region_3;
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT2].size = sizeof( s_row[hw_id].reg_backup.region_3 );
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT2].hw_offset = AID_REG_REGION_3_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_PORT3].ptr = (void *)&s_row[hw_id].reg_backup.region_4;
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT3].size = sizeof( s_row[hw_id].reg_backup.region_4 );
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT3].hw_offset = AID_REG_REGION_4_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_PORT4].ptr = (void *)&s_row[hw_id].reg_backup.region_5;
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT4].size = sizeof( s_row[hw_id].reg_backup.region_5 );
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT4].hw_offset = AID_REG_REGION_5_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_PORT_MODE_N_FREEZE].ptr = (void *)&s_row[hw_id].reg_backup.region_6;
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT_MODE_N_FREEZE].size = sizeof( s_row[hw_id].reg_backup.region_6 );
        s_row[hw_id].regions[AID_ROW_BACKUP_PORT_MODE_N_FREEZE].hw_offset = AID_REG_REGION_6_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_STREAM_XBAR].ptr = (void *)&s_row[hw_id].reg_backup.region_7;
        s_row[hw_id].regions[AID_ROW_BACKUP_STREAM_XBAR].size = sizeof( s_row[hw_id].reg_backup.region_7 );
        s_row[hw_id].regions[AID_ROW_BACKUP_STREAM_XBAR].hw_offset = AID_REG_REGION_7_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_MCFE].ptr = (void *)&s_row[hw_id].reg_backup.region_8;
        s_row[hw_id].regions[AID_ROW_BACKUP_MCFE].size = sizeof( s_row[hw_id].reg_backup.region_8 );
        s_row[hw_id].regions[AID_ROW_BACKUP_MCFE].hw_offset = AID_REG_REGION_8_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_FRAME_STATS].ptr = (void *)&s_row[hw_id].reg_backup.region_9;
        s_row[hw_id].regions[AID_ROW_BACKUP_FRAME_STATS].size = sizeof( s_row[hw_id].reg_backup.region_9 );
        s_row[hw_id].regions[AID_ROW_BACKUP_FRAME_STATS].hw_offset = AID_REG_REGION_9_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_MASK].ptr = (void *)&s_row[hw_id].reg_backup.region_10;
        s_row[hw_id].regions[AID_ROW_BACKUP_MASK].size = sizeof( s_row[hw_id].reg_backup.region_10 );
        s_row[hw_id].regions[AID_ROW_BACKUP_MASK].hw_offset = AID_REG_REGION_10_START;

        s_row[hw_id].regions[AID_ROW_BACKUP_MASK_INTERRUPT].ptr = (void *)&s_row[hw_id].reg_backup.region_11;
        s_row[hw_id].regions[AID_ROW_BACKUP_MASK_INTERRUPT].size = sizeof( s_row[hw_id].reg_backup.region_11 );
        s_row[hw_id].regions[AID_ROW_BACKUP_MASK_INTERRUPT].hw_offset = AID_REG_REGION_11_START;

        for ( uint32_t i = 0; i < (uint32_t)AID_ROW_BACKUP_MAX; i++ ) {
            aid_util_copy_u32( s_row[hw_id].regions[i].ptr, /* dst_offset */ 0, src, s_row[hw_id].regions[i].hw_offset,
                               s_row[hw_id].regions[i].size );
        }

        s_row[hw_id].initialized = true;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
void aid_row_stop( uint32_t hw_id )
{
    if ( s_row[hw_id].initialized ) {
        s_row[hw_id].cfg = NULL;
        s_row[hw_id].initialized = false;
    }
}
