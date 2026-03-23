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

/** @file aid_tlb.c
 * TLB functions.
 * This contains the Top-Level BIST function definitons.
 */

#include <aid_tlb_slot_config/aid_tlb_slot_config.h>
#include <arm/aid/aid_wrapper.h>
#include <arm/aid/isp_io/aid_reg_io.h>
#include <arm/aid/isp_io/aid_reg_io_map.h>
#include <arm/aid/mechanism/aid_tlb.h>
#include <arm/aid/param_checks/aid_assert.h>
#include <arm/aid/param_checks/aid_event_processing_checks.h>
#include <arm/aid/param_checks/aid_mechanism_config_checks.h>
#include <arm/aid/util/aid_util_copy.h>
#include <arm/aid/util/aid_util_crc.h>
#include "isp_drv.h"
#include "interlock.h"

#include "hb_comm_isp.h"

// Sanity macro to check that number of BIST TLB slots does not exceed allocated safety slot number
#if AID_TLB_BIST_NUM_SLOTS > AID_SAFETY_SLOT_MAX_NUM
#error AID_TLB_BIST_NUM_SLOTS is bigger than maximum allowed safety slots number (AID_SAFETY_SLOT_MAX_NUM)
#endif

// Sanity macro to check that number of Frame Gen TLB slots does not exceed allocated safety slot number
#if AID_TLB_FRAME_GEN_NUM_SLOTS > AID_SAFETY_SLOT_MAX_NUM
#error AID_TLB_FRAME_GEN_NUM_SLOTS is bigger than maximum allowed safety slots number (AID_SAFETY_SLOT_MAX_NUM)
#endif

/**
 * @brief Histogram CRC offsets.
 * AWB doesn't have fixed size, so CRC position depends on zone configuration,
 * only base address for AWB histogram block is provided here
 *
 */
#define AID_TLB_HISTOGRAM_CRC_METERING_HIST_1_OFFSET ( 0x0882CU )
#define AID_TLB_HISTOGRAM_CRC_METERING_HIST_2_OFFSET ( 0x0906CU )
#define AID_TLB_HISTOGRAM_CRC_METERING_HIST_3_OFFSET ( 0x098ACU )
#define AID_TLB_HISTOGRAM_CRC_METERING_HIST_4_OFFSET ( 0x0A0ECU )
#define AID_TLB_HISTOGRAM_METERING_AWB_BASE_OFFSET ( 0x0D740U )

/**
 * @brief TLB Pipeline CRC enumeration to use to access reference CRCs and registers
 *
 */
enum {
    AID_TLB_PIPELINE_CRC_CHANNEL_SWITCH_CRC_OUT_1,
    AID_TLB_PIPELINE_CRC_CHANNEL_SWITCH_CRC_OUT_2,
    AID_TLB_PIPELINE_CRC_CHANNEL_SWITCH_CRC_OUT_3,
    AID_TLB_PIPELINE_CRC_CHANNEL_SWITCH_CRC_OUT_4,
    AID_TLB_PIPELINE_CRC_FRAME_SWITCH_CRC_OUT_1,
    AID_TLB_PIPELINE_CRC_FRAME_SWITCH_CRC_OUT_2,
    AID_TLB_PIPELINE_CRC_FRAME_SWITCH_CRC_OUT_3,
    AID_TLB_PIPELINE_CRC_FRAME_SWITCH_CRC_OUT_4,
    AID_TLB_PIPELINE_CRC_DEFECT_PIXEL_CRC_OUT_1,
    AID_TLB_PIPELINE_CRC_DEFECT_PIXEL_CRC_OUT_2,
    AID_TLB_PIPELINE_CRC_SHADING_CRC_OUT,
    AID_TLB_PIPELINE_CRC_MAX
};

/**
 * @brief TLB Module config CRC enumeration to use to access reference CRCs and registers
 *
 */
typedef enum {
    AID_TLB_MODULE_CONFIG_CRC_RAW_FRONTEND,
    AID_TLB_MODULE_CONFIG_CRC_DEFECT_PIXEL,
    AID_TLB_MODULE_CONFIG_CRC_FRAME_STITCH,
    AID_TLB_MODULE_CONFIG_CRC_SINTER,
    AID_TLB_MODULE_CONFIG_CRC_CA_CORRECTION,
    AID_TLB_MODULE_CONFIG_CRC_GAMMA_FESQ,
    AID_TLB_MODULE_CONFIG_CRC_GAMMA_BESQ,
    AID_TLB_MODULE_CONFIG_CRC_RADIAL_SHADING,
    AID_TLB_MODULE_CONFIG_CRC_MESH_SHADING,
    AID_TLB_MODULE_CONFIG_CRC_IRIDIX,
    AID_TLB_MODULE_CONFIG_CRC_DEMOSAIC,
    AID_TLB_MODULE_CONFIG_CRC_OUT_FORMAT,
    AID_TLB_MODULE_CONFIG_CRC_METERING_AWB,
    AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_1,
    AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_2,
    AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_3,
    AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_4,
    AID_TLB_MODULE_CONFIG_CRC_SCALER_RAW,
    AID_TLB_MODULE_CONFIG_CRC_SCALER_RGB,
    AID_TLB_MODULE_CONFIG_CRC_VIDEO_TEST_GEN,
    AID_TLB_MODULE_CONFIG_CRC_CNR,
    AID_TLB_MODULE_CONFIG_CRC_COLOR_MATRIX,
    AID_TLB_MODULE_CONFIG_CRC_PF_CORRECTION,
    AID_TLB_MODULE_CONFIG_CRC_INPUT_FORMATTER,
    AID_TLB_MODULE_CONFIG_CRC_GAMMA_FE,
    AID_TLB_MODULE_CONFIG_CRC_GAMMA_BE_0,
    AID_TLB_MODULE_CONFIG_CRC_GAMMA_BE_1,
    AID_TLB_MODULE_CONFIG_CRC_WHITE_BALANCE,
    AID_TLB_MODULE_CONFIG_CRC_CROP,
    AID_TLB_MODULE_CONFIG_CRC_CROP_RCCB,
    AID_TLB_MODULE_CONFIG_CRC_CROP_PC_FS,
    AID_TLB_MODULE_CONFIG_CRC_CROP_PC_DP,
    AID_TLB_MODULE_CONFIG_CRC_MAX
} aid_tlb_module_config_crc_t;

#define AID_TLB_IS_MODULE_BYPASSABLE( module ) ( ( ( module ) != AID_TLB_MODULE_CONFIG_CRC_METERING_AWB ) )

/**
 * @brief TLB Histogram CRC enumeration to use to access reference CRCs and registers
 *
 */
typedef enum {
    AID_TLB_HISTOGRAM_CRC_METERING_HIST_1,
    AID_TLB_HISTOGRAM_CRC_METERING_HIST_2,
    AID_TLB_HISTOGRAM_CRC_METERING_HIST_3,
    AID_TLB_HISTOGRAM_CRC_METERING_HIST_4,
    AID_TLB_HISTOGRAM_CRC_METERING_AWB,
    AID_TLB_HISTOGRAM_CRC_MAX
} aid_tlb_histogram_crc_t;


#define AID_TLB_IS_HISTOGRAM_BYPASSABLE( histogram ) ( ( ( histogram ) != AID_TLB_HISTOGRAM_CRC_METERING_AWB ) )

/**
 * @brief TLB output/BIST CRC enumeration to use to access reference CRCs and registers
 *
 */
enum {
    AID_TLB_BIST_CRC_CHECKSUM_1,
    AID_TLB_BIST_CRC_CHECKSUM_2,
    AID_TLB_BIST_CRC_CHECKSUM_3,
    AID_TLB_BIST_CRC_CHECKSUM_A1,
    AID_TLB_BIST_CRC_CHECKSUM_A2,
    AID_TLB_BIST_CRC_CHECKSUM_A3,
    AID_TLB_BIST_CRC_MAX
};

/**
 * @brief TLB single slot configuration stucture. Holds reference CRCs and CDMA image pointer
 *
 */
typedef struct {
    const void *config_image_ptr;                          ///< Pointer to the TLB slot CDMA binary image
    uint32_t slot_cfg_read_units;                          ///< Slot config read units to be configured for this slot
    uint32_t slot_cfg_write_units;                         ///< Slot config write units to be configured for this slot
    uint32_t slot_delay;                                   ///< Slot delay to be configured for this slot
    uint32_t pipeline_crc_check[AID_TLB_PIPELINE_CRC_MAX]; ///< Array of the reference pipeline CRCs
    uint32_t module_config_crc[AID_TLB_MODULE_CONFIG_CRC_MAX]; ///< Array of the reference module configuration CRCs
    uint32_t histogram_crc[AID_TLB_HISTOGRAM_CRC_MAX];         ///< Array of the reference histogram CRCs
    uint32_t bist_crc[AID_TLB_BIST_CRC_MAX];                   ///< Array of the reference output/BIST CRCs
} aid_tlb_slot_config_entry_t;

/**
 * @brief TLB slots configuration structure. Holds configuration for all TLB slots and number of slots
 * Makes BIST<->Frame Gen switch over easier
 *
 */
typedef struct {
    const aid_tlb_slot_config_entry_t *slots; ///< Pointer to the TLB slots configuration array
    uint8_t num_slots;                        ///< Number of configured TLB slots
} aid_tlb_slot_config_t;

/**
 * @brief Wrapper macro to handle module config crc fault read
 *
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define read_module_config_crc_fault( base, module ) reg_read( base, REG_ISP_FE_FAULTS_STS_##module##_CFG_CHK )

/**
 * @brief Wrapper macro to read bist/output crc fault
 *
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define read_bist_crc_fault( base, module )                                                                            \
    reg_read( base, REG_ISP_FE_FAULTS_STS_CRC_CHECK_##module##_FAULT_CRC_MISMATCH )

/**
 * @brief   Wrapper macro to check module config crc against stored reference value
 * @return  1 if CRC matches, 0 otherwise
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define check_module_config_crc( hw_id, base, slot, module )                                                                  \
    ( {                                                                                                                \
        uint8_t res = 1U;                                                                                              \
                                                                                                                       \
        if ( !is_module_bypassed( hw_id, AID_TLB_MODULE_CONFIG_CRC_##module, slot ) ) {                                       \
            res = ( reg_read( base, REG_ISP_MODULE_CONFIG_CRC_##module ) ==                                            \
                    s_tlb[hw_id].tlb_slot_cfg->slots[slot].module_config_crc[AID_TLB_MODULE_CONFIG_CRC_##module] )            \
                      ? 1U                                                                                             \
                      : 0U;                                                                                            \
        }                                                                                                              \
        res;                                                                                                           \
    } )

/**
 * @brief   Wrapper macro to check module config crc against stored reference value
 * @details This version of the macro is for modules which cannot be bypassed.
 * @return  1 if CRC matches, 0 otherwise
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define check_module_config_crc_no_bypass( hw_id, base, slot, module )                                                        \
    ( ( reg_read( base, REG_ISP_MODULE_CONFIG_CRC_##module ) ==                                                        \
        s_tlb[hw_id].tlb_slot_cfg->slots[slot].module_config_crc[AID_TLB_MODULE_CONFIG_CRC_##module] )                        \
          ? 1U                                                                                                         \
          : 0U )

/**
 * @brief   Wrapper macro to check pipeline crc against stored reference value
 * @return  1 if CRC matches, 0 otherwise
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define check_pipeline_crc( hw_id,  base, slot, module )                                                                       \
    ( {                                                                                                                \
        uint8_t res = ( reg_read( base, REG_ISP_PIPELINE_CRC_CHECK_##module ) ==                                       \
                        s_tlb[hw_id].tlb_slot_cfg->slots[slot].pipeline_crc_check[AID_TLB_PIPELINE_CRC_##module] )            \
                          ? 1U                                                                                         \
                          : 0U;                                                                                        \
        res;                                                                                                           \
    } )

/**
 * @brief   Wrapper macro to check histogram crc against hw calculated value with a help of stored reference value
 * @return  1 if CRC matches, 0 otherwise
 */
// coverity[misra_c_2012_rule_20_10_violation], ## use is required here
#define check_histogram_crc( hw_id,  base, slot, module )                                                                      \
    ( {                                                                                                                \
        uint8_t res = 1U;                                                                                              \
                                                                                                                       \
        if ( !is_histogram_bypassed( hw_id, AID_TLB_HISTOGRAM_CRC_##module ) ) {                                        \
                                                                                                                       \
            res = ( aid_tlb_check_histogram_crc(                                                                        \
                      base, AID_TLB_HISTOGRAM_CRC_##module##_OFFSET,                                                   \
                      (uint16_t)s_tlb[hw_id].tlb_slot_cfg->slots[slot].histogram_crc[AID_TLB_HISTOGRAM_CRC_##module] ) )      \
                      ? 1U                                                                                             \
                      : 0U;                                                                                            \
        }                                                                                                              \
        res;                                                                                                           \
    } )

/**
 * @brief Helper function to align line bit offset to a 32-bit boundary
 *
 * @param line_offset   Line offset bits
 * @return uint32_t     Aligned line offset bits
 */
static uint32_t line_offset_align_32( uint32_t line_offset_bits )
{
    return ( ( line_offset_bits + 31U ) - ( ( line_offset_bits + 31U ) % 32U ) );
}

/**
 * @brief   TLB operation modes
 * @desc    AID_TLB_MODE_FRAME_GEN - TLB module generates frames with TPG and stored slot configuration
 *          AID_TLB_MODE_BIST - TLB module is performing Top Level BIST checks
 */
typedef enum { AID_TLB_MODE_UNKNOWN, AID_TLB_MODE_FRAME_GEN, AID_TLB_MODE_BIST } aid_tlb_mode_t;

/**
 * @brief TLB module global configuration
 *
 */
static struct {
    bool initialized;                          ///< Whether or not the module has been initialized.
    const aid_mechanism_config_t *cfg;         ///< Pointer to global mechanism config.
    const aid_tlb_slot_config_t *tlb_slot_cfg; ///< Pointer to the current TLB slot configuration
    aid_tlb_mode_t mode;                       ///< Current TLB module mode.
} s_tlb[ISP_IP_MAX];


static bool aid_tlb_is_safety_slot_index_configured( uint32_t hw_id, const uint8_t safety_slot_index )
{
    return ( safety_slot_index < s_tlb[hw_id].tlb_slot_cfg->num_slots );
}


/**
 * @brief Helper function to check histogram crc
 *
 * @param base          Slot CDMA base pointer
 * @param crc_offset    Offset in bytes for HW calculated CRC
 * @param ref_crc       Reference CRC value of histogram (frame counter excluded)
 * @return true         If all histogram checks passed
 * @return false        If parameters are invalid or there is a CRC mismatch
 *
 * @details Reference CRC holds precomputed CRC value for a stat block up to frame counter.
 * Reference CRC is used as a seed to CRC function before processing frame counter data thus forming full block CRC
 * without full block read out. Afterwards full block CRC is comprared with HW generated CRC
 */
static bool aid_tlb_check_histogram_crc(const void *base, uint32_t crc_offset, uint16_t ref_crc )
{
    // Get frame counter and HW calculated CRC values
    const uint32_t frame_counter = aid_reg_io_read( base, crc_offset - 4U, 0U, 31U );
    const uint32_t hw_crc = aid_reg_io_read( base, crc_offset, 0U, 31U );

    // Compute full block CRC using ref_crc as an initial seed
    uint16_t crc_16 = aid_util_crc_byte( ref_crc, ( uint8_t )( ( frame_counter >> 24 ) & 0xFFU ) );
    crc_16 = aid_util_crc_byte( crc_16, ( ( uint8_t )( frame_counter >> 16 ) & 0xFFU ) );
    crc_16 = aid_util_crc_byte( crc_16, ( ( uint8_t )( frame_counter >> 8 ) & 0xFFU ) );
    crc_16 = aid_util_crc_byte( crc_16, ( ( uint8_t )( frame_counter >> 0 ) & 0xFFU ) );

    // Check full block CRC against hw calculated value
    return ( crc_16 == hw_crc ) ? true : false;
}

/**
 * @brief Helper function to check whether histogram is bypassed
 *
 * @param module    Histogram module ID
 * @return true     If histogram is bypassed
 * @return false    If histogram is not bypassed or can not be bypassed
 */
static inline bool is_histogram_bypassed( uint32_t hw_id, aid_tlb_histogram_crc_t module )
{
    aid_assert( AID_TLB_IS_HISTOGRAM_BYPASSABLE( module ) ); // LCOV_EXCL_LINE
    bool is_bypassed = false;
    const void *isp_base = s_tlb[hw_id].cfg->isp_base_vaddr;

    switch ( module ) {


    // Histogram position check (fronted/backend). If histogram is not on backend we assume it is bypassed
    case AID_TLB_HISTOGRAM_CRC_METERING_HIST_1:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    case AID_TLB_HISTOGRAM_CRC_METERING_HIST_2:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    case AID_TLB_HISTOGRAM_CRC_METERING_HIST_3:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    case AID_TLB_HISTOGRAM_CRC_METERING_HIST_4:
        /* fall through */

    default:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;
    }

    return is_bypassed;
}

/**
 * @brief Helper function to check whether module with configuration CRC is bypassed
 *
 * @param module    Module ID
 * @param index     Safety slot index
 * @return true     If module is bypassed
 * @return false    If module is not bypassed or can not be bypassed
 */
static inline bool is_module_bypassed( uint32_t hw_id, aid_tlb_module_config_crc_t module, uint8_t index )
{
    aid_assert( AID_TLB_IS_MODULE_BYPASSABLE( module ) ); // LCOV_EXCL_LINE
    bool is_bypassed = false;
    const void *isp_base = s_tlb[hw_id].cfg->isp_base_vaddr;
    const void *cdma_base = s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr;

    switch ( module ) {

    // Histogram position check (fronted/backend). If histogram is not on backend we assume it is bypassed
    case AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_1:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    case AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_2:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    case AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_3:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    case AID_TLB_MODULE_CONFIG_CRC_METERING_HIST_4:
        if ( reg_read( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH ) != 2U ) {
            is_bypassed = true;
        }
        break;

    // Check global demosaic bypass, then check CFA pattern to match RGGB
    case AID_TLB_MODULE_CONFIG_CRC_DEMOSAIC:
        if ( ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_DEMOSAIC ) != 0U ) ) {
            is_bypassed = true;
        }
        break;

    // Basic pipeline modules with simple bypass flag check
    case AID_TLB_MODULE_CONFIG_CRC_RAW_FRONTEND:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_DEFECT_PIXEL:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_DEFECT_PIXEL ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_FRAME_STITCH:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_FRAME_STITCH ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_SINTER:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_SINTER ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_CA_CORRECTION:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_CA_CORRECTION ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_GAMMA_FESQ:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_GAMMA_FE_SQ ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_GAMMA_BESQ:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_GAMMA_BE_SQ ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_RADIAL_SHADING:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_RADIAL_SHADING ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_MESH_SHADING:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_MESH_SHADING ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_IRIDIX:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_IRIDIX ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_SCALER_RAW:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_SCALER_RAW ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_SCALER_RGB:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_SCALER_RGB ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_VIDEO_TEST_GEN:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_VIDEO_TEST_GEN ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_CNR:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_CNR ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_COLOR_MATRIX:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_COLOR_MATRIX ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_PF_CORRECTION:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_PF_CORRECTION ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_INPUT_FORMATTER:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_GAMMA_FE:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_GAMMA_FE ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_GAMMA_BE_0:
        /* fall through */
    case AID_TLB_MODULE_CONFIG_CRC_GAMMA_BE_1:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_GAMMA_BE ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_WHITE_BALANCE:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_WHITE_BALANCE ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_CROP:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_CROP ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_CROP_RCCB:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_CROP_RCCB ) != 0U );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_CROP_PC_FS:
        is_bypassed = ( ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_CROP_PC ) != 0U ) ||
                        ( ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_FRAME_STITCH ) != 0U ) ) );
        break;
    case AID_TLB_MODULE_CONFIG_CRC_CROP_PC_DP:
        is_bypassed = ( ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_CROP_PC ) != 0U ) ||
                        ( ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_DEFECT_PIXEL ) != 0U ) ) );
        break;
    default:
        is_bypassed = ( reg_read( cdma_base, REG_ISP_PIPELINE_BYPASS_OUT_FORMAT ) != 0U );
        break;
    }

    return is_bypassed;
}

/**
 * @brief Helper function to configure slot configuration/input handshake mode
 *
 * @param slot_id       Slot ID to configure handshake
 * @return aid_error_t  Returns AID_SUCCESS if no error
 */
static aid_error_t aid_tlb_slot_handshake_config(uint32_t hw_id,  uint8_t slot_id )
{
    uint32_t slot_no_ack;

    aid_error_t res = aid_wrp_reg_read( hw_id, AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_NO_ACK, 0u, 0u, &slot_no_ack );

    if ( res == AID_SUCCESS ) {

        const uint32_t slot_mask = ( (uint32_t)1U << slot_id );

        // When handshake for slot config is enabled additional step is required to prevent automatic
        // slot triggering on scheduler visit
        uint32_t slot_cfg_available = 0U, slot_cfg_available_ack = 0U;

        res = aid_wrp_reg_read( hw_id, AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_AVAILABLE, 0u, 0u, &slot_cfg_available );
        slot_cfg_available_ack = reg_read( s_tlb[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_SLOT_CFG_AVAILABLE_ACK );

        // Set slot_id bit in slot_cfg_available to the same value as in slot_cfg_available_ack
        slot_cfg_available = ( slot_cfg_available & ~( slot_mask ) ) | ( slot_cfg_available_ack & ( slot_mask ) );

        if ( res == AID_SUCCESS ) {
            res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_AVAILABLE, 0u, 0u, slot_cfg_available );
        }

        slot_no_ack &= ~( slot_mask );

        if ( res == AID_SUCCESS ) {
            res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_NO_ACK, 0u, 0u, slot_no_ack );
        }
    }

    return res;
}

/**
 * @brief Helper function to prepare safety slots handshake (pre trigger prepare)
 *
 * @return aid_error_t Returns AID_SUCCESS if no error
 *
 * @details To prepare handshake slot bits in <Slot cfg available> must be opposite
 * to slot bits in <Slot cfg available ACK>
 */
aid_error_t aid_tlb_prepare_safety_slots_handshake(uint32_t hw_id )
{
    uint32_t slot_mask = 0U, slot_cfg_available = 0U;
    aid_error_t res = AID_ERR_INVALID_PARAMETER;

    isp_hw_ctx_t *p_hw_ctx = HB_NULL;

    p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
    if(p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
        LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null!\n", hw_id, p_hw_ctx);

        return AID_ERR_INVALID_PARAMETER;
    }

    if (0 != osal_sema_down_timeout(&p_hw_ctx->hw_recovery, SOFT_SEM_TIMER_OUT_MS)) {
        LOG(LOG_ERR, "[hw%d]get hw_recovery is timeout", hw_id);
        return HB_FAILURE;
     }

    // Read current SW controlled register <Slot cfg available>
    res = aid_wrp_reg_read(hw_id, AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_AVAILABLE, 0u, 0u, &slot_cfg_available );
    if ( res == AID_SUCCESS ) {
        slot_mask |= ( (uint32_t)1U << aid_get_safety_slot_id( p_hw_ctx->handshake_loop % 4 ) );
        p_hw_ctx->handshake_loop++;

        // Read HW generated ACK register <Slot cfg available ACK>
        uint32_t slot_cfg_available_ack = reg_read( s_tlb[hw_id].cfg->isp_base_vaddr, REG_ISP_FE_MCFE_SLOT_CFG_AVAILABLE_ACK );

        // Inverting slot bits in <Slot cfg available ACK> and writing them to slot bits in <Slot cfg available>
        slot_cfg_available =
            ( slot_cfg_available & ~slot_mask ) | ( ( slot_cfg_available_ack & slot_mask ) ^ slot_mask );

        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_AVAILABLE, 0u, 0u, slot_cfg_available );
    }

    osal_sema_up(&p_hw_ctx->hw_recovery);

    return res;
}

/**
 * @brief Helper function to configure slot base address, size, read and write units
 *
 * @param slot_id       Slot ID to configure
 * @param base          Slot configuration base address
 * @param size          Slot configuration size
 * @param read_units    Slot read units (read from ISP to CDMA)
 * @param write_units   Slot write units (write to ISP from CDMA)
 * @return aid_error_t  Returns AID_SUCCESS if no error
 */
static aid_error_t aid_tlb_slot_base_units_config( uint32_t hw_id, uint8_t slot_id, uint32_t base, uint32_t size, uint32_t read_units,
                                                   uint32_t write_units )
{

    // Configuring <Slot cfg base> register
    aid_error_t res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_BASE, slot_id, 0u, base );

    // Configuring <Slot cfg size> register
    if ( res == AID_SUCCESS ) {
        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_SIZE, slot_id, 0u, size );
    }

    // Configuring <Slot cfg read units> register
    if ( res == AID_SUCCESS ) {
        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_READ_UNITS, slot_id, 0u, read_units );
    }

    // Configuring <Slot cfg write units> register
    if ( res == AID_SUCCESS ) {
        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, slot_id, 0u, write_units );
    }

    return res;
}

/**
 * @brief Helper function to configure raw and out buffers for Frame Gen mode
 *
 * @param index Safety slot index
 */
static void aid_tlb_frame_gen_buffers_config( uint32_t hw_id, uint8_t index )
{
    const uint32_t slot_id = aid_get_safety_slot_id( index );
    const void *config_image_ptr = s_tlb[hw_id].tlb_slot_cfg->slots[index].config_image_ptr;
    void *isp_base = s_tlb[hw_id].cfg->isp_base_vaddr;

    // Active Width and Active Height required to configure raw and output buffer dimenstions
    const uint32_t top_active_width = reg_read( config_image_ptr, REG_ISP_TOP_ACTIVE_WIDTH );
    const uint32_t top_active_height = reg_read( config_image_ptr, REG_ISP_TOP_ACTIVE_HEIGHT );

    // Configuring <Slot inputs>, <Slot outputs buffer1>, <Slot outputs buffer2>,
    // <Input write buffer1>, <Input write buffer2>, <Input mode>, <Input msb align>, <Input data width>
    for ( uint8_t i = 0u; i < 4u; i++ ) {
        if ( i == 0U ) {
            reg_array2_write( isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, slot_id, i, 0U );
            reg_array2_write( isp_base, REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1, slot_id, i, 0U );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, i, 0U );
        } else {
            reg_array2_write( isp_base, REG_ISP_FE_MCFE_SLOT_INPUTS, slot_id, i, 0xFFU );
            reg_array2_write( isp_base, REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1, slot_id, i, 0xFFU );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1, i, 0xFFU );
        }
        reg_array2_write( isp_base, REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2, slot_id, i, 0xFFU );
        reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2, i, 0xFFU );
        reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_MODE, i, 3U );
        reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_MSB_ALIGN, i, 1U );
        reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_DATA_WIDTH, i, 12U );
    }

    // Configuring buffers
    // RAW Buffer
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH, 0U, 12U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN, 0U, 1U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_POOL_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS, 0U, s_tlb[hw_id].cfg->raw_buffer_base_addr );

    const uint32_t line_offset = line_offset_align_32( top_active_width * 12U ) / 8U;
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET, 0U, line_offset );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH, 0U, top_active_width );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT, 0U, top_active_height );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO, 0U, 0U );
    // Reset sequence
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0U, 1U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID, 0U, 1U );
    // Status reset
    reg_array1_write( isp_base, REG_ISP_FE_RAW_BUFFERS_STATUS, 0U, 0U );

    // OUT Buffer
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH, 0U, 32U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_POOL_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG, 0U, 1U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS, 0U, s_tlb[hw_id].cfg->out_buffer_base_addr );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET, 0U, top_active_width * 4U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH, 0U, top_active_width );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT, 0U, top_active_height );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO, 0U, 0U );
    // Reset sequence
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0U, 1U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0U, 0U );
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID, 0U, 1U );
    // Status reset
    reg_array1_write( isp_base, REG_ISP_FE_OUT_BUFFERS_STATUS, 0U, 0U );
}

/**
 * @brief Helper function to configure TPG for Frame Gen mode
 *
 * @param index Safety slot index
 *
 * @details In order to run TPG before MCFE, TPG configuration must be ready on ISP side
 * before enabling the scheduler as no CDMA configuration available at this moment.
 * If TPG on ISP side is not configured MCFE will not trigger the slot and CDMA configuration
 * can't be applied without a valid input source (TPG).
 */
static void aid_tlb_frame_gen_configure_tpg( uint32_t hw_id, uint8_t index )
{
    void *const base[2] = {s_tlb[hw_id].cfg->isp_base_vaddr, s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr};

    // Same settings should be applied on CDMA and ISP memory areas
    for ( uint8_t i = 0; i < 2U; i++ ) {

        // Enable TPG
        reg_write( base[i], REG_ISP_PIPELINE_BYPASS_VIDEO_TEST_GEN, 0U );

        // Set TPG position to <Before MCFE>
        reg_write( base[i], REG_ISP_FE_PIPELINE_FRONTEND_POSITION_VIDEO_TEST_GEN, 1U );

        // Enable <Generate mode>, so TPG will run in a free-run mode, without frame_request required
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE, 1U );

        // Enable <Video source>, so TPG will be valid active video source
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_VIDEO_SOURCE, 1U );

        // Enable <test_pattern_off on> to generate test pattern
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_TEST_PATTERN_OFF_ON, 1U );

        // Set <Pattern Type> to random
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE, 5U );

        // Reset <prbs rst on frame> to disable seed reload
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_PRBS_RST_ON_FRAME, 0U );

        // Trigger <Frame request> to kick-start TPG
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST, 1U );
        reg_write( base[i], REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST, 0U );
    }
}

/**
 * @brief Helper function to configure histogram position
 *
 */
static void aid_tlb_frame_gen_hist_position_config( uint32_t hw_id, uint32_t hist_position )
{
    void *isp_base = s_tlb[hw_id].cfg->isp_base_vaddr;

    // Configuring histograms to be on the backend (ISP Pipeline)
    reg_write( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH, 2 );
    reg_write( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH, 2 );
    reg_write( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH, 2 );
    reg_write( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH, 2 );

    // Configuring histogram position in the ISP Pipeline
    reg_write( isp_base, REG_ISP_PIPELINE_HISTOGRAM1_ISP_SWITCH, hist_position );
    reg_write( isp_base, REG_ISP_PIPELINE_HISTOGRAM2_ISP_SWITCH, hist_position );
    reg_write( isp_base, REG_ISP_PIPELINE_HISTOGRAM3_ISP_SWITCH, hist_position );
    reg_write( isp_base, REG_ISP_PIPELINE_HISTOGRAM4_ISP_SWITCH, hist_position );
}

/**
 * @brief Helper function to write reference CRC values to the slot CDMA region
 *
 * @param index Safety slot index
 */
static void aid_tlb_write_bist_reference_crcs( uint32_t hw_id, uint8_t index )
{
    void *cdma_base = s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr;
    const aid_tlb_slot_config_entry_t *tlb_slot = &s_tlb[hw_id].tlb_slot_cfg->slots[index];

    reg_write( cdma_base, REG_ISP_BIST_CRC_CHECK_CHECKSUM_1, tlb_slot->bist_crc[AID_TLB_BIST_CRC_CHECKSUM_1] );
    reg_write( cdma_base, REG_ISP_BIST_CRC_CHECK_CHECKSUM_2, tlb_slot->bist_crc[AID_TLB_BIST_CRC_CHECKSUM_2] );
    reg_write( cdma_base, REG_ISP_BIST_CRC_CHECK_CHECKSUM_3, tlb_slot->bist_crc[AID_TLB_BIST_CRC_CHECKSUM_3] );
    reg_write( cdma_base, REG_ISP_BIST_CRC_CHECK_CHECKSUM_A1, tlb_slot->bist_crc[AID_TLB_BIST_CRC_CHECKSUM_A1] );
    reg_write( cdma_base, REG_ISP_BIST_CRC_CHECK_CHECKSUM_A2, tlb_slot->bist_crc[AID_TLB_BIST_CRC_CHECKSUM_A2] );
    reg_write( cdma_base, REG_ISP_BIST_CRC_CHECK_CHECKSUM_A3, tlb_slot->bist_crc[AID_TLB_BIST_CRC_CHECKSUM_A3] );
}

/**
 * @brief Configures MCFE registers to run TLB slots in Frame Gen mode
 * No configuration handshake used (free run)
 * Input and output buffers are used to support FIT AXI tests
 *
 * @param index             Safety slot index ( 0..( AID_SAFETY_SLOT_MAX_NUM - 1 ) )
 * @param slot              Pointer to safety slot configuration
 */
static void aid_tlb_frame_gen_config_mfce( uint32_t hw_id, uint8_t index, const aid_safety_slot_config_t *slot )
{
    const uint32_t slot_id = aid_get_safety_slot_id( index );
    const uint32_t slot_cfg_base_addr = slot->slot_cdma_phy_addr;
    void *isp_base = s_tlb[hw_id].cfg->isp_base_vaddr;

    // Setting slot mode to Disabled ( 0 )
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_MODE, slot_id, 0U );

    // Disabling slot configuration handshake mechanism <Slot cfg no ACK>
    const uint32_t slot_mask = ( (uint32_t)1U << slot_id );
    uint32_t cfg_no_ack = reg_read( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_NO_ACK );
    reg_write( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_NO_ACK, ( cfg_no_ack | slot_mask ) );

    // Disabling slot input handshake mechanism <Input stat no ACK>
    cfg_no_ack = reg_read( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK );
    reg_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK, ( cfg_no_ack | (uint32_t)1U ) );

    // Configure slot config base address, size, read and write units
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_BASE, slot_id, slot_cfg_base_addr );
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_SIZE, slot_id, AID_TLB_SLOT_CDMA_IMAGE_SIZE );
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS, slot_id,
                      s_tlb[hw_id].tlb_slot_cfg->slots[index].slot_cfg_read_units );
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS, slot_id,
                      s_tlb[hw_id].tlb_slot_cfg->slots[index].slot_cfg_write_units );

    // Configure Input stat. Required in POST mode by some of the FIT tests
    for ( uint32_t i = 0U; i < 4U; i++ ) {
        if ( i == 0U ) {
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, i, slot_cfg_base_addr );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, i, AID_TLB_SLOT_CDMA_IMAGE_SIZE );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, i, 0U );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, i, 1U );
        } else {
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_BASE, i, 0U );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_SIZE, i, 0U );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS, i, 0U );
            reg_array1_write( isp_base, REG_ISP_FE_MCFE_INPUT_STAT_VALID, i, 0U );
        }
    }

    // Configure raw and out buffers
    aid_tlb_frame_gen_buffers_config( hw_id, index );

    // Configure slot delay
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_DELAY, slot_id, s_tlb[hw_id].tlb_slot_cfg->slots[index].slot_delay );

    // Pre configure histogram position on ISP to prevent slot lock-up on statistics read out when first started
    aid_tlb_frame_gen_hist_position_config( hw_id, 2U );

    // Configure TPG
    aid_tlb_frame_gen_configure_tpg( hw_id, index );

    // Configure context number
    reg_write( slot->slot_cdma_vaddr, REG_ISP_PIPELINE_CONTEXT_NO, slot_id );

    // Set <Slot cfg valid> to 1 enable CDMA transfer
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_CFG_VALID, slot_id, 1U );

    // Setting slot mode to TDMF FLEX ( 3 )
    reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_MODE, slot_id, 3U );

    // Starting MCFE scheduler
    reg_write( isp_base, REG_ISP_FE_MCFE_SCHEDULER_MODE, 1U );
}

/**
 * @brief Deinitialises MCFE registers and TLB slots in Frame Gen mode
 *
 */
static void aid_tlb_frame_gen_deinit_mfce( uint32_t hw_id )
{
    void *isp_base = s_tlb[hw_id].cfg->isp_base_vaddr;

    for ( uint8_t i = 0U; i < s_tlb[hw_id].tlb_slot_cfg->num_slots; i++ ) {
        const uint8_t slot_id = aid_get_safety_slot_id( i );

        // Setting slot mode to Disabled ( 0 )
        reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_MODE, slot_id, 0U );

        // Reset slot delay
        reg_array1_write( isp_base, REG_ISP_FE_MCFE_SLOT_DELAY, slot_id, 0U );
    }

    // Disabling MCFE scheduler
    reg_write( isp_base, REG_ISP_FE_MCFE_SCHEDULER_MODE, 0U );

    // Disable TPG on the ISP side
    // Reset TPG position
    reg_write( isp_base, REG_ISP_FE_PIPELINE_FRONTEND_POSITION_VIDEO_TEST_GEN, 0U );

    // Disable <Generate mode> TPG free-run mode
    reg_write( isp_base, REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE, 0U );

    // Disable <Video source>
    reg_write( isp_base, REG_ISP_VIDEO_TEST_GEN_VIDEO_SOURCE, 0U );

    // Disable <test_pattern_off on>
    reg_write( isp_base, REG_ISP_VIDEO_TEST_GEN_TEST_PATTERN_OFF_ON, 0U );
}

/**
 * @brief Configures MCFE registers to run TLB slots in BIST mode
 * Slot configuration handshake is used to do safety slots scheduling
 * No input or output buffers used not to generate any AXI traffic
 *
 * @param index         Safety slot index ( 0..( AID_SAFETY_SLOT_MAX_NUM - 1 ) )
 * @param slot          Pointer to safety slot configuration
 * @return aid_error_t  AID_SUCCESS if no error
 */
static aid_error_t aid_tlb_bist_config_mfce( uint32_t hw_id, uint8_t index, const aid_safety_slot_config_t *slot )
{
    const uint8_t slot_id = aid_get_safety_slot_id( index );
    const uint32_t slot_cfg_base_addr = slot->slot_cdma_phy_addr;

    // Setting slot mode to Disabled ( 0 )
    aid_error_t res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_MODE, slot_id, 0u, 0u );

    // Enabling slot configuration handshake mechanism <Slot cfg no ACK>
    if ( res == AID_SUCCESS ) {
        res = aid_tlb_slot_handshake_config(hw_id, slot_id );
    }

    // Configure slot config base address, size, read and write units
    if ( res == AID_SUCCESS ) {
        res = aid_tlb_slot_base_units_config( hw_id, slot_id, slot_cfg_base_addr, AID_TLB_SLOT_CDMA_IMAGE_SIZE,
                                              s_tlb[hw_id].tlb_slot_cfg->slots[index].slot_cfg_read_units,
                                              s_tlb[hw_id].tlb_slot_cfg->slots[index].slot_cfg_write_units );
    }

    // Remove all buffers from slot inputs/outputs
    for ( uint32_t i = 0u; i < 4u; i++ ) {
        if ( res == AID_SUCCESS ) {
            res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_INPUTS, slot_id, i, 0xFFu );
        }
        if ( res == AID_SUCCESS ) {
            res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1, slot_id, i, 0xFFu );
        }
        if ( res == AID_SUCCESS ) {
            res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2, slot_id, i, 0xFFu );
        }
    }

    // Configure slot delay
    if ( res == AID_SUCCESS ) {
        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_DELAY, slot_id, 0u,
                                 s_tlb[hw_id].tlb_slot_cfg->slots[index].slot_delay );
    }

    // Configure context number
    reg_write( slot->slot_cdma_vaddr, REG_ISP_PIPELINE_CONTEXT_NO, slot_id );

    aid_tlb_write_bist_reference_crcs( hw_id, index );

    // Set <Slot cfg valid> to 1 enable CDMA transfer
    if ( res == AID_SUCCESS ) {
        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_VALID, slot_id, 0u, 1u );
    }

    // Setting slot mode to TDMF FLEX ( 3 )
    if ( res == AID_SUCCESS ) {
        res = aid_wrp_reg_write( hw_id,  AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_MODE, slot_id, 0u, 3u );
    }

    return res;
}

/**
 * @brief Helper function to check module config CRC against reference CRCs
 *
 * @param index     Safety slot index
 * @return true     Check successful
 * @return false    Check failed
 */
static bool aid_tlb_check_modules_config_crc( uint32_t hw_id, uint8_t index )
{
    const void *cdma_base = s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr;
    uint8_t match = 1U;

    match &= check_module_config_crc( hw_id, cdma_base, index, RAW_FRONTEND );
    match &= check_module_config_crc( hw_id, cdma_base, index, DEFECT_PIXEL );
    match &= check_module_config_crc( hw_id, cdma_base, index, FRAME_STITCH );
    match &= check_module_config_crc( hw_id, cdma_base, index, SINTER );
    match &= check_module_config_crc( hw_id, cdma_base, index, CA_CORRECTION );
    match &= check_module_config_crc( hw_id, cdma_base, index, GAMMA_FESQ );
    match &= check_module_config_crc( hw_id, cdma_base, index, GAMMA_BESQ );
    match &= check_module_config_crc( hw_id, cdma_base, index, RADIAL_SHADING );
    match &= check_module_config_crc( hw_id, cdma_base, index, MESH_SHADING );
    match &= check_module_config_crc( hw_id, cdma_base, index, IRIDIX );
    if (0u == index || 3u == index) {
        match &= check_module_config_crc( hw_id, cdma_base, index, DEMOSAIC );
    }
    match &= check_module_config_crc( hw_id, cdma_base, index, OUT_FORMAT );
    match &= check_module_config_crc_no_bypass( hw_id, cdma_base, index, METERING_AWB );
    match &= check_module_config_crc( hw_id, cdma_base, index, METERING_HIST_1 );
    match &= check_module_config_crc( hw_id, cdma_base, index, METERING_HIST_2 );
    match &= check_module_config_crc( hw_id, cdma_base, index, METERING_HIST_3 );
    match &= check_module_config_crc( hw_id, cdma_base, index, METERING_HIST_4 );
    match &= check_module_config_crc( hw_id, cdma_base, index, SCALER_RAW );
    match &= check_module_config_crc( hw_id, cdma_base, index, SCALER_RGB );
    match &= check_module_config_crc( hw_id, cdma_base, index, VIDEO_TEST_GEN );
    match &= check_module_config_crc( hw_id, cdma_base, index, CNR );
    match &= check_module_config_crc( hw_id, cdma_base, index, COLOR_MATRIX );
    match &= check_module_config_crc( hw_id, cdma_base, index, PF_CORRECTION );
    match &= check_module_config_crc( hw_id, cdma_base, index, INPUT_FORMATTER );
    match &= check_module_config_crc( hw_id, cdma_base, index, GAMMA_FE );
    match &= check_module_config_crc( hw_id, cdma_base, index, GAMMA_BE_0 );
    match &= check_module_config_crc( hw_id, cdma_base, index, GAMMA_BE_1 );
    match &= check_module_config_crc( hw_id, cdma_base, index, WHITE_BALANCE );
    match &= check_module_config_crc( hw_id, cdma_base, index, CROP );
    match &= check_module_config_crc( hw_id, cdma_base, index, CROP_RCCB );
    match &= check_module_config_crc( hw_id, cdma_base, index, CROP_PC_FS );
    match &= check_module_config_crc( hw_id, cdma_base, index, CROP_PC_DP );

    return ( match != 0U ) ? true : false;
}

/**
 * @brief Helper function to check pipeline CRC against reference CRCs
 *
 * @param index     Safety slot index
 * @return true     Check successful
 * @return false    Check failed
 */
static bool aid_tlb_check_pipeline_crc( uint32_t hw_id, uint8_t index )
{
    const void *cdma_base = s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr;
    uint8_t match = 1U;

    match &= check_pipeline_crc( hw_id,  cdma_base, index, CHANNEL_SWITCH_CRC_OUT_1 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, CHANNEL_SWITCH_CRC_OUT_2 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, CHANNEL_SWITCH_CRC_OUT_3 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, CHANNEL_SWITCH_CRC_OUT_4 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, FRAME_SWITCH_CRC_OUT_1 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, FRAME_SWITCH_CRC_OUT_2 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, FRAME_SWITCH_CRC_OUT_3 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, FRAME_SWITCH_CRC_OUT_4 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, DEFECT_PIXEL_CRC_OUT_1 );
    if (0 != index)
        match &= check_pipeline_crc( hw_id,  cdma_base, index, DEFECT_PIXEL_CRC_OUT_2 );
    match &= check_pipeline_crc( hw_id,  cdma_base, index, SHADING_CRC_OUT );

    return ( match != 0U ) ? true : false;
}

/**
 * @brief Helper function to check bist/output CRC against reference CRCs
 *
 * @return true     Check successful
 * @return false    Check failed
 */
static bool aid_tlb_check_bist_output_crc( uint32_t hw_id, uint8_t index )
{
    const void *base_addr = s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr;
    uint32_t status = 0U;

    status |= read_bist_crc_fault( base_addr, 1 );
    status |= read_bist_crc_fault( base_addr, 2 );
    status |= read_bist_crc_fault( base_addr, 3 );
    status |= read_bist_crc_fault( base_addr, A1 );
    status |= read_bist_crc_fault( base_addr, A2 );
    status |= read_bist_crc_fault( base_addr, A3 );

    return ( status != 0U ) ? false : true;
}

/**
 * @brief Helper function to check histogram CRC hw generated values against reference CRCs
 *
 * @param index     Safety slot index
 * @return true     Check successful
 * @return false    Check failed
 */
static bool aid_tlb_check_histograms_crc( uint32_t hw_id, uint8_t index )
{
    const void *cdma_base = s_tlb[hw_id].cfg->slots[index].slot_cdma_vaddr;
    uint8_t match = 1U;

    match &= check_histogram_crc( hw_id,  cdma_base, index, METERING_HIST_1 );
    match &= check_histogram_crc( hw_id,  cdma_base, index, METERING_HIST_2 );
    match &= check_histogram_crc( hw_id,  cdma_base, index, METERING_HIST_3 );
    match &= check_histogram_crc( hw_id,  cdma_base, index, METERING_HIST_4 );

    // AWB is a dynamic histogram, so CRC position depends on zone configuration
    // Read current AWB zone configuration
    const uint32_t zones_h = reg_read( cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ );
    const uint32_t zones_v = reg_read( cdma_base, REG_ISP_STATISTICS_AWB_NODES_USED_VERT );

    if ( ( zones_h * zones_v ) <= 225U ) {

        // Each zone is 64 bit. Statistics block is followed by two 64 bit fields
        // last 64 bit field contains frame counter + CRC (32 bit | 32 bit)
        const uint32_t crc_offset =
            AID_TLB_HISTOGRAM_METERING_AWB_BASE_OFFSET + ( ( ( zones_h * zones_v ) * 8U ) + 12U );

        // Check if histogram is not bypassed and validate CRC
        if (0u == index || 3u == index) {
            match &= ( aid_tlb_check_histogram_crc(
                         cdma_base, crc_offset,
                         (uint16_t)s_tlb[hw_id].tlb_slot_cfg->slots[index].histogram_crc[AID_TLB_HISTOGRAM_CRC_METERING_AWB] ) )
                        ? 1U
                        : 0U;
        }
    } else {
        match = 0U;
    }

    return ( match != 0U ) ? true : false;
}

/**
 * @brief Helper function to check module config checker faults
 *
 * @return true     Check successful
 * @return false    Check failed
 */
static bool aid_tlb_check_modules_config_crc_faults( uint32_t hw_id )
{
    const void *base = s_tlb[hw_id].cfg->isp_base_vaddr;
    uint32_t fault = 0U;

    fault |= read_module_config_crc_fault( base, METERING_HIST_1 );
    fault |= read_module_config_crc_fault( base, METERING_HIST_2 );
    fault |= read_module_config_crc_fault( base, METERING_HIST_3 );
    fault |= read_module_config_crc_fault( base, METERING_HIST_4 );
    fault |= read_module_config_crc_fault( base, FRAME_STITCH );
    fault |= read_module_config_crc_fault( base, GAMMA_FESQ );
    fault |= read_module_config_crc_fault( base, RAW_FRONTEND );
    fault |= read_module_config_crc_fault( base, DEFECT_PIXEL );
    fault |= read_module_config_crc_fault( base, SINTER );
    fault |= read_module_config_crc_fault( base, CA_CORRECTION );
    fault |= read_module_config_crc_fault( base, GAMMA_BESQ );
    fault |= read_module_config_crc_fault( base, RADIAL_SHADING );
    fault |= read_module_config_crc_fault( base, MESH_SHADING );
    fault |= read_module_config_crc_fault( base, IRIDIX );
    fault |= read_module_config_crc_fault( base, ANTIFOG_HIST );
    fault |= read_module_config_crc_fault( base, DEMOSAIC );
    fault |= read_module_config_crc_fault( base, OUT_FORMAT );
    fault |= read_module_config_crc_fault( base, METERING_AEXP );
    fault |= read_module_config_crc_fault( base, METERING_AWB );
    fault |= read_module_config_crc_fault( base, SCALER_RAW );
    fault |= read_module_config_crc_fault( base, SCALER_RGB );
    fault |= read_module_config_crc_fault( base, VIDEO_TEST_GEN );
    fault |= read_module_config_crc_fault( base, CNR );
    fault |= read_module_config_crc_fault( base, COLOR_MATRIX );
    fault |= read_module_config_crc_fault( base, PF_CORRECTION );
    fault |= read_module_config_crc_fault( base, INPUT_FORMATTER );
    fault |= read_module_config_crc_fault( base, GAMMA_FE );
    fault |= read_module_config_crc_fault( base, GAMMA_BE_0 );
    fault |= read_module_config_crc_fault( base, GAMMA_BE_1 );
    fault |= read_module_config_crc_fault( base, WHITE_BALANCE );
    fault |= read_module_config_crc_fault( base, CROP );
    fault |= read_module_config_crc_fault( base, CROP_RCCB );
    fault |= read_module_config_crc_fault( base, CROP_PC_FS );
    fault |= read_module_config_crc_fault( base, CROP_PC_DP );

    return ( fault == 0U ) ? true : false;
}

/**
 * @brief Configures TLB slots for BIST mode
 * TLB slots CDMA images are copied to required memory addresses
 * MCFE is configured
 *
 * @return aid_error_t Returns AID_SUCCESS if no error
 */
static aid_error_t aid_tlb_bist_configure( uint32_t hw_id )
{
    aid_error_t res = AID_ERR_INVALID_PARAMETER;

    for ( uint8_t i = 0; i < s_tlb[hw_id].tlb_slot_cfg->num_slots; ++i ) {
        const aid_safety_slot_config_t *safety_slot_cfg = &s_tlb[hw_id].cfg->slots[i];

        aid_util_copy_u32( safety_slot_cfg->slot_cdma_vaddr, 0u, s_tlb[hw_id].tlb_slot_cfg->slots[i].config_image_ptr, 0u,
                           AID_TLB_SLOT_CDMA_IMAGE_SIZE );

        res = aid_tlb_bist_config_mfce( hw_id, i, safety_slot_cfg );
        if ( res != AID_SUCCESS ) {
            break;
        }
    }

    return res;
}

/**
 * @brief Configures TLB slots for Frame Gen mode
 * TLB slots CDMA images are copied to required memory addresses
 * MCFE is configured
 *
 */
static void aid_tlb_frame_gen_configure( uint32_t hw_id )
{
    for ( uint8_t i = 0; i < s_tlb[hw_id].tlb_slot_cfg->num_slots; ++i ) {
        const aid_safety_slot_config_t *safety_slot_cfg = &s_tlb[hw_id].cfg->slots[i];

        aid_util_copy_u32( safety_slot_cfg->slot_cdma_vaddr, 0u, s_tlb[hw_id].tlb_slot_cfg->slots[i].config_image_ptr, 0u,
                           AID_TLB_SLOT_CDMA_IMAGE_SIZE );

        aid_tlb_frame_gen_config_mfce( hw_id, i, safety_slot_cfg );
    }
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_tl_frame_gen_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // If already initialized, return an error.
    aid_error_t res = s_tlb[hw_id].initialized ? AID_ERR_BUSY : AID_SUCCESS;

    // Actual TLB Frame Gen slots CDMA binary data storage
    static const uint8_t s_tlb_frame_gen_cdma_image[AID_TLB_FRAME_GEN_NUM_SLOTS][AID_TLB_SLOT_CDMA_IMAGE_SIZE] = {
        AID_TLB_FRAME_GEN_SLOT_0_CDMA_IMAGE};

    // Actual TLB Frame Gen slots configuration storage
    static const aid_tlb_slot_config_entry_t s_tlb_frame_gen_slot_config_entry[AID_TLB_FRAME_GEN_NUM_SLOTS] = {
        AID_TLB_FRAME_GEN_SLOT_0_CONFIG};

    // Actual TLB Frame Gen configuration root struct
    static const aid_tlb_slot_config_t s_tlb_frame_gen_slot_config = {.slots = s_tlb_frame_gen_slot_config_entry,
                                                                      .num_slots = AID_TLB_FRAME_GEN_NUM_SLOTS};

    // Check if the parameters are valid.
    res = ( res == AID_SUCCESS ) ? aid_check_mechanism_config( cfg ) : res;

    if ( res == AID_SUCCESS ) {
        s_tlb[hw_id].cfg = cfg;
        s_tlb[hw_id].mode = AID_TLB_MODE_FRAME_GEN;
        s_tlb[hw_id].tlb_slot_cfg = &s_tlb_frame_gen_slot_config;
        aid_tlb_frame_gen_configure( hw_id );
        s_tlb[hw_id].initialized = true;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_tl_frame_gen_stop( uint32_t hw_id )
{
    aid_error_t res = AID_SUCCESS;

    if ( s_tlb[hw_id].initialized && ( s_tlb[hw_id].mode == AID_TLB_MODE_FRAME_GEN ) ) {
        aid_tlb_frame_gen_deinit_mfce( hw_id );
        s_tlb[hw_id].initialized = false;
        s_tlb[hw_id].cfg = NULL;
        s_tlb[hw_id].tlb_slot_cfg = NULL;
        s_tlb[hw_id].mode = AID_TLB_MODE_UNKNOWN;
    } else {
        res = AID_ERR_NOT_READY;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_tl_bist_start( uint32_t hw_id, const aid_mechanism_config_t *cfg )
{
    // If already initialized, return an error.
    aid_error_t res = s_tlb[hw_id].initialized ? AID_ERR_BUSY : AID_SUCCESS;

    // Actual TLB BIST slots CDMA binary data storage
    static const uint8_t s_tlb_bist_cdma_image[AID_TLB_BIST_NUM_SLOTS][AID_TLB_SLOT_CDMA_IMAGE_SIZE] = {
        AID_TLB_BIST_SLOT_0_CDMA_IMAGE, AID_TLB_BIST_SLOT_1_CDMA_IMAGE, AID_TLB_BIST_SLOT_2_CDMA_IMAGE,
        AID_TLB_BIST_SLOT_3_CDMA_IMAGE};

    // Actual TLB BIST slots configuration storage
    static const aid_tlb_slot_config_entry_t s_tlb_bist_slot_config_entry[AID_TLB_BIST_NUM_SLOTS] = {
        AID_TLB_BIST_SLOT_0_CONFIG, AID_TLB_BIST_SLOT_1_CONFIG, AID_TLB_BIST_SLOT_2_CONFIG, AID_TLB_BIST_SLOT_3_CONFIG};

    // Actual TLB slot configuration root struct
    static const aid_tlb_slot_config_t s_tlb_bist_slot_config = {.slots = s_tlb_bist_slot_config_entry,
                                                                 .num_slots = AID_TLB_BIST_NUM_SLOTS};


    // Check if the parameters are valid.
    res = ( res == AID_SUCCESS ) ? aid_check_mechanism_config( cfg ) : res;

    if ( res == AID_SUCCESS ) {
        s_tlb[hw_id].cfg = cfg;
        s_tlb[hw_id].mode = AID_TLB_MODE_BIST;
        s_tlb[hw_id].tlb_slot_cfg = &s_tlb_bist_slot_config;
        res = aid_tlb_bist_configure( hw_id );
        s_tlb[hw_id].initialized = ( res == AID_SUCCESS );
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_tl_bist_stop( uint32_t hw_id )
{
    aid_error_t res = AID_SUCCESS;

    if ( s_tlb[hw_id].initialized && ( s_tlb[hw_id].mode == AID_TLB_MODE_BIST ) ) {
        s_tlb[hw_id].initialized = false;
        s_tlb[hw_id].cfg = NULL;
        s_tlb[hw_id].tlb_slot_cfg = NULL;
        s_tlb[hw_id].mode = AID_TLB_MODE_UNKNOWN;
    } else {
        res = AID_ERR_NOT_READY;
    }

    return res;
}

// coverity[misra_c_2012_rule_8_7_violation], part of the API
aid_error_t aid_tl_bist_process_event(uint32_t hw_id, aid_event_t evt, uint8_t slot_id )
{
    // Check if the parameters are valid.
    aid_error_t res = aid_check_event_processing_args2( evt, slot_id );
    isp_hw_ctx_t *p_hw_ctx = HB_NULL;

    p_hw_ctx = isp_drv_get_hw_ctx(hw_id);
    if(p_hw_ctx == (isp_hw_ctx_t *)HB_NULL) {
        LOG(LOG_ERR, "[hw%d]p_hw_ctx = %pK, is null!\n", hw_id, p_hw_ctx);

        return AID_ERR_INVALID_PARAMETER;
    }

    // Process events only when initialised and in the BIST mode
    if ( ( res == AID_SUCCESS ) && s_tlb[hw_id].initialized && ( s_tlb[hw_id].mode == AID_TLB_MODE_BIST ) ) {
        aid_assert( s_tlb[hw_id].cfg != NULL );
        aid_assert( s_tlb[hw_id].tlb_slot_cfg != NULL );

        const uint8_t safety_slot_index = aid_get_safety_slot_index( slot_id );
        const bool is_ref_slot = ( slot_id == s_tlb[hw_id].cfg->ref_slot_id );
        const bool is_safety_slot = aid_is_safety_slot_id( slot_id );
        const bool is_safety_slot_configured = aid_tlb_is_safety_slot_index_configured(hw_id, safety_slot_index );

        switch ( evt ) {

        // Check for reference slot SOF to prepare configuration handshake
        case AID_EVT_SOF_BE: {
            // Check if the event for reference or TLB BIST slot
            if ( is_ref_slot && (SCHED_MODE_MANUAL != p_hw_ctx->sched_mode)) {
                res = aid_tlb_prepare_safety_slots_handshake(hw_id);
            }
            break;
        }

        // Check if slot id matches to any active safety slots and do checks
        case AID_EVT_EOF_BE: {
            if ( is_safety_slot ) {
                aid_assert( is_safety_slot_configured ); // Under normal operation we assume number of TLB slots matches
                                                         // safety slots.
                p_hw_ctx->frame_monitor.safety_slot_mcbe_counter++;

                // Pipeline CRC check
                if ( !( aid_tlb_check_modules_config_crc( hw_id, safety_slot_index ) &&
                        aid_tlb_check_pipeline_crc( hw_id,  safety_slot_index ) &&
                        aid_tlb_check_modules_config_crc_faults( hw_id ) ) ) {
                    s_tlb[hw_id].cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_TLB_PIPELINE_CRC_MISMATCH );

                } else if ( !aid_tlb_check_bist_output_crc( hw_id, safety_slot_index) ) { // BIST/Output CRC check
                    s_tlb[hw_id].cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_TLB_OUTPUT_CRC_MISMATCH );

                } else if ( !aid_tlb_check_histograms_crc( hw_id, safety_slot_index ) ) { // Histogram CRC check
                    s_tlb[hw_id].cfg->common.callback_fault( hw_id, slot_id, AID_SW_FAULT_TLB_STATS_CRC_MISMATCH );

                } else {
                    s_tlb[hw_id].cfg->common.callback_status( hw_id, AID_MOD_TLB, AID_MODSTATUS_TEST_DONE );
                }
            }
            break;
        }
        default: {
            // Nothing to be done here
            break;
        }
        }
    }

    return res;
}