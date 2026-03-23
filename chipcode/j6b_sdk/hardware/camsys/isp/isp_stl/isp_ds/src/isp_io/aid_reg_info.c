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

/**
 *@file aid_reg_info.c
 *@brief Register field lookup table.
 *@ingroup reg_io
 */

#include <arm/aid/isp_io/aid_reg_info.h>
#include <arm/aid/param_checks/aid_register_checks.h>
#include <arm/aid/types/aid_reg_id.h>

static uint32_t calculate_byte_offset( aid_reg_arr_info_t const *array, uint32_t row, uint32_t col )
{
    uint32_t offset;
    const uint32_t stride_bytes = array->stride_bytes;
    const uint32_t cols = array->cols;
    if ( cols == 1u ) {
        offset = ( stride_bytes * row );
    } else {
        offset = ( ( stride_bytes * col ) + ( row * ( stride_bytes * cols ) ) );
    }
    return offset + array->reg.offset_bytes;
}

aid_reg_info_t const *aid_reg_io_get_reg( aid_reg_id_t const id )
{
    static const aid_reg_info_t isp_arr_lut[AID_REG_ID_MAX] = {
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_START_MASK */
        [0] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00084, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_START_CLEAR */
        [1] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0008c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_START_LEVEL0 */
        [2] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00090, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_START_LEVEL1 */
        [3] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00094, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_END_MASK */
        [4] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00098, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_END_CLEAR */
        [5] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000a0, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_END_LEVEL0 */
        [6] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000a4, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_FRAME_END_LEVEL1 */
        [7] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000a8, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_STATS_MASK */
        [8] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000b0, .offset_bits = 0, .extra_bits = 11},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_STATS_CLEAR */
        [9] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000b8, .offset_bits = 0, .extra_bits = 11},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_STATS_LEVEL0 */
        [10] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000bc, .offset_bits = 0, .extra_bits = 11},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_STATS_LEVEL1 */
        [11] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000c0, .offset_bits = 0, .extra_bits = 11},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_MCFE_MASK */
        [12] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000c8, .offset_bits = 0, .extra_bits = 23},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_MCFE_CLEAR */
        [13] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000d0, .offset_bits = 0, .extra_bits = 23},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_MCFE_LEVEL0 */
        [14] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000d4, .offset_bits = 0, .extra_bits = 23},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_MCFE_LEVEL1 */
        [15] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000d8, .offset_bits = 0, .extra_bits = 23},
        /* AID_REG_ID_ISP_FE_INTERRUPTS_INTERRUPT_TRIGGER */
        [16] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x000dc, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_PRESET */
        [17] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VS_USE_FIELD */
        [18] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VS_TOGGLE */
        [19] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VS_POLARITY */
        [20] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VS_POLARITY_ACL */
        [21] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HS_USE_ACL */
        [22] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VC_C_SELECT */
        [23] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VC_R_SELECT */
        [24] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HS_XOR_VS */
        [25] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HS_POLARITY */
        [26] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HS_POLARITY_ACL */
        [27] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HS_POLARITY_HS */
        [28] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HS_POLARITY_VC */
        [29] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_ACL_POLARITY */
        [30] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00100, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FIELD_POLARITY */
        [31] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FIELD_TOGGLE */
        [32] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_ACLG_WINDOW0 */
        [33] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_ACLG_HSYNC */
        [34] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_ACLG_WINDOW2 */
        [35] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_ACLG_ACL */
        [36] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_ACLG_VSYNC */
        [37] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HSG_WINDOW1 */
        [38] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HSG_HSYNC */
        [39] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HSG_VSYNC */
        [40] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HSG_WINDOW2 */
        [41] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FIELDG_VSYNC */
        [42] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FIELDG_WINDOW2 */
        [43] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FIELDG_FIELD */
        [44] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FIELD_MODE */
        [45] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00104, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HC_LIMIT */
        [46] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00108, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HC_START0 */
        [47] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0010c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HC_SIZE0 */
        [48] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00110, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HC_START1 */
        [49] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00114, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_HC_SIZE1 */
        [50] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00118, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VC_LIMIT */
        [51] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0011c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VC_START */
        [52] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00120, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_VC_SIZE */
        [53] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00124, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_FREEZE_CONFIG */
        [54] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_1_MODE_REQUEST */
        [55] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 0, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_PRESET */
        [56] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VS_USE_FIELD */
        [57] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VS_TOGGLE */
        [58] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VS_POLARITY */
        [59] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VS_POLARITY_ACL */
        [60] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HS_USE_ACL */
        [61] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VC_C_SELECT */
        [62] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VC_R_SELECT */
        [63] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HS_XOR_VS */
        [64] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HS_POLARITY */
        [65] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HS_POLARITY_ACL */
        [66] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HS_POLARITY_HS */
        [67] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HS_POLARITY_VC */
        [68] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HC_R_SELECT */
        [69] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_ACL_POLARITY */
        [70] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00140, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FIELD_POLARITY */
        [71] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FIELD_TOGGLE */
        [72] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_ACLG_WINDOW0 */
        [73] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_ACLG_HSYNC */
        [74] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_ACLG_WINDOW2 */
        [75] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_ACLG_ACL */
        [76] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_ACLG_VSYNC */
        [77] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HSG_WINDOW1 */
        [78] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HSG_HSYNC */
        [79] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HSG_VSYNC */
        [80] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HSG_WINDOW2 */
        [81] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FIELDG_VSYNC */
        [82] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FIELDG_WINDOW2 */
        [83] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FIELDG_FIELD */
        [84] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FIELD_MODE */
        [85] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00144, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HC_LIMIT */
        [86] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00148, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HC_START0 */
        [87] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0014c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HC_SIZE0 */
        [88] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00150, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HC_START1 */
        [89] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00154, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_HC_SIZE1 */
        [90] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00158, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VC_LIMIT */
        [91] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0015c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VC_START */
        [92] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00160, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_VC_SIZE */
        [93] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00164, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_FREEZE_CONFIG */
        [94] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_2_MODE_REQUEST */
        [95] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 8, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_PRESET */
        [96] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VS_USE_FIELD */
        [97] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VS_TOGGLE */
        [98] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VS_POLARITY */
        [99] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VS_POLARITY_ACL */
        [100] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HS_USE_ACL */
        [101] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VC_C_SELECT */
        [102] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VC_R_SELECT */
        [103] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HS_XOR_VS */
        [104] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HS_POLARITY */
        [105] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HS_POLARITY_ACL */
        [106] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HS_POLARITY_HS */
        [107] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HS_POLARITY_VC */
        [108] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HC_R_SELECT */
        [109] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_ACL_POLARITY */
        [110] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00180, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FIELD_POLARITY */
        [111] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FIELD_TOGGLE */
        [112] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_ACLG_WINDOW0 */
        [113] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_ACLG_HSYNC */
        [114] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_ACLG_WINDOW2 */
        [115] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_ACLG_ACL */
        [116] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_ACLG_VSYNC */
        [117] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HSG_WINDOW1 */
        [118] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HSG_HSYNC */
        [119] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HSG_VSYNC */
        [120] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HSG_WINDOW2 */
        [121] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FIELDG_VSYNC */
        [122] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FIELDG_WINDOW2 */
        [123] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FIELDG_FIELD */
        [124] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FIELD_MODE */
        [125] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00184, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HC_LIMIT */
        [126] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00188, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HC_START0 */
        [127] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0018c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HC_SIZE0 */
        [128] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00190, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HC_START1 */
        [129] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00194, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_HC_SIZE1 */
        [130] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00198, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VC_LIMIT */
        [131] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0019c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VC_START */
        [132] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001a0, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_VC_SIZE */
        [133] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001a4, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_FREEZE_CONFIG */
        [134] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_3_MODE_REQUEST */
        [135] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 16, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_PRESET */
        [136] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VS_USE_FIELD */
        [137] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VS_TOGGLE */
        [138] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VS_POLARITY */
        [139] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VS_POLARITY_ACL */
        [140] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HS_USE_ACL */
        [141] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VC_C_SELECT */
        [142] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VC_R_SELECT */
        [143] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HS_XOR_VS */
        [144] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HS_POLARITY */
        [145] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HS_POLARITY_ACL */
        [146] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HS_POLARITY_HS */
        [147] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HS_POLARITY_VC */
        [148] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HC_R_SELECT */
        [149] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_ACL_POLARITY */
        [150] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c0, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FIELD_POLARITY */
        [151] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FIELD_TOGGLE */
        [152] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_ACLG_WINDOW0 */
        [153] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_ACLG_HSYNC */
        [154] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_ACLG_WINDOW2 */
        [155] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_ACLG_ACL */
        [156] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_ACLG_VSYNC */
        [157] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HSG_WINDOW1 */
        [158] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HSG_HSYNC */
        [159] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HSG_VSYNC */
        [160] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HSG_WINDOW2 */
        [161] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FIELDG_VSYNC */
        [162] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FIELDG_WINDOW2 */
        [163] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FIELDG_FIELD */
        [164] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FIELD_MODE */
        [165] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c4, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HC_LIMIT */
        [166] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001c8, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HC_START0 */
        [167] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001cc, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HC_SIZE0 */
        [168] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001d0, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HC_START1 */
        [169] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001d4, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_HC_SIZE1 */
        [170] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001d8, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VC_LIMIT */
        [171] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001dc, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VC_START */
        [172] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001e0, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_VC_SIZE */
        [173] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001e4, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_FREEZE_CONFIG */
        [174] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_INPUT_PORT_4_MODE_REQUEST */
        [175] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x001f0, .offset_bits = 24, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_1_STATS_RESET */
        [176] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00380, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_1_STATS_HOLD */
        [177] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00384, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_2_STATS_RESET */
        [178] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00380, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_2_STATS_HOLD */
        [179] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00384, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_3_STATS_RESET */
        [180] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00380, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_3_STATS_HOLD */
        [181] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00384, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_4_STATS_RESET */
        [182] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00380, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_STATS_4_STATS_HOLD */
        [183] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00384, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT */
        [184] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e0, .offset_bits = 0, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM1_SOURCE */
        [185] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e0, .offset_bits = 8, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM1_ID */
        [186] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e0, .offset_bits = 16, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT */
        [187] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e4, .offset_bits = 0, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM2_SOURCE */
        [188] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e4, .offset_bits = 8, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM2_ID */
        [189] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e4, .offset_bits = 16, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT */
        [190] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e8, .offset_bits = 0, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM3_SOURCE */
        [191] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e8, .offset_bits = 8, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM3_ID */
        [192] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003e8, .offset_bits = 16, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT */
        [193] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003ec, .offset_bits = 0, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM4_SOURCE */
        [194] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003ec, .offset_bits = 8, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_STREAM_CROSSBAR_STREAM4_ID */
        [195] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x003ec, .offset_bits = 16, .extra_bits = 2},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO_IN_CONFIGURATION */
        [196] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00400, .offset_bits = 0, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO_OUT_CONFIGURATION */
        [197] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00400, .offset_bits = 8, .extra_bits = 1},
        /* AID_REG_ID_ISP_FE_MCFE_ENABLE_FLOW_CONTROL */
        [198] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00400, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO1_LOW_WATERMARK */
        [199] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00404, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO1_HIGH_WATERMARK */
        [200] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00404, .offset_bits = 16, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO2_LOW_WATERMARK */
        [201] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00408, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO2_HIGH_WATERMARK */
        [202] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00408, .offset_bits = 16, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO3_LOW_WATERMARK */
        [203] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0040c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO3_HIGH_WATERMARK */
        [204] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0040c, .offset_bits = 16, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO4_LOW_WATERMARK */
        [205] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00410, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_FIFO4_HIGH_WATERMARK */
        [206] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00410, .offset_bits = 16, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_SCHEDULER_MODE */
        [207] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00414, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_START_SLOT */
        [208] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00418, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_START_SLOT_JOB_ID */
        [209] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00418, .offset_bits = 16, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_PQ_CLEAR */
        [210] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00418, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_MCFE_SLOT_PRIORITY */
        [211] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0042c, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_NO_ACK */
        [212] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x004b0, .offset_bits = 16, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_SLOT_CFG_AVAILABLE */
        [213] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x004b0, .offset_bits = 0, .extra_bits = 15},
        /* AID_REG_ID_ISP_FE_MCFE_INPUT_STAT_NO_ACK */
        [214] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00694, .offset_bits = 16, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_INPUT_STAT_AVAILABLE */
        [215] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00694, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_OUTPUT_HBLANK */
        [216] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00700, .offset_bits = 0, .extra_bits = 12},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_READ_FIFO_WATERMARK */
        [217] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00704, .offset_bits = 0, .extra_bits = 5},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_MAX_ARLEN */
        [218] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00704, .offset_bits = 8, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_RXACT_MAXOSTAND */
        [219] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00704, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_ARMAXWAIT_LIMIT */
        [220] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00704, .offset_bits = 24, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_RXNFR_OSTAND_LIMIT */
        [221] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00708, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_WRITE_FIFO_WATERMARK */
        [222] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00708, .offset_bits = 16, .extra_bits = 5},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_MAX_AWLEN */
        [223] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00708, .offset_bits = 24, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_WXACT_MAXOSTAND */
        [224] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0070c, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_AWMAXWAIT_LIMIT */
        [225] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0070c, .offset_bits = 8, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_WMAXWAIT_LIMIT */
        [226] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0070c, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT */
        [227] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0070c, .offset_bits = 24, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_WDMA_FIFO_WATERMARK */
        [228] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00710, .offset_bits = 0, .extra_bits = 6},
        /* AID_REG_ID_ISP_FE_MCFE_WDMA_MAX_AWLEN */
        [229] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00710, .offset_bits = 16, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_WDMA_WXACT_MAXOSTAND */
        [230] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00714, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_WDMA_AWMAXWAIT_LIMIT */
        [231] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00714, .offset_bits = 8, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT */
        [232] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00714, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_WDMA_WXACT_OSTAND_LIMIT */
        [233] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00714, .offset_bits = 24, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_RDMA_FIFO_WATERMARK */
        [234] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00718, .offset_bits = 0, .extra_bits = 6},
        /* AID_REG_ID_ISP_FE_MCFE_RDMA_MAX_ARLEN */
        [235] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0071c, .offset_bits = 0, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCFE_RDMA_RXACT_MAXOSTAND */
        [236] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0071c, .offset_bits = 8, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT */
        [237] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0071c, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCFE_RDMA_RXNFR_OSTAND_LIMIT */
        [238] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0071c, .offset_bits = 24, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_WDMA_FIFO_WATERMARK */
        [239] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00720, .offset_bits = 0, .extra_bits = 6},
        /* AID_REG_ID_ISP_FE_MCBE_WDMA_MAX_AWLEN */
        [240] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00720, .offset_bits = 16, .extra_bits = 3},
        /* AID_REG_ID_ISP_FE_MCBE_WDMA_WXACT_MAXOSTAND */
        [241] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00724, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_WDMA_AWMAXWAIT_LIMIT */
        [242] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00724, .offset_bits = 8, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_WDMA_WMAXWAIT_LIMIT */
        [243] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00724, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_WDMA_WXACT_OSTAND_LIMIT */
        [244] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00724, .offset_bits = 24, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_ENABLE_FLOW_CONTROL */
        [245] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00728, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_MCBE_FIFO1_WATERMARK */
        [246] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0072c, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_FIFO2_WATERMARK */
        [247] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0072c, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_FIFO3_WATERMARK */
        [248] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00730, .offset_bits = 0, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_MCBE_FIFO4_WATERMARK */
        [249] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00730, .offset_bits = 16, .extra_bits = 7},
        /* AID_REG_ID_ISP_FE_FRAME_CHECK_SENSOR_1_FIELD_MODE */
        [250] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x00780, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_CHECK_SENSOR_2_FIELD_MODE */
        [251] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x007a0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_CHECK_SENSOR_3_FIELD_MODE */
        [252] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x007c0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FRAME_CHECK_SENSOR_4_FIELD_MODE */
        [253] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x007e0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_PCLK_TOP_APB_FAULT_S_ADDRESS_RANGE */
        [254] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_PCLK_TOP_APB_FAULT_H_RVALID */
        [255] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_TOP_APB_FAULT_S_ADDRESS_RANGE */
        [256] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_TOP_APB_FAULT_H_RVALID */
        [257] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER1_UNSUPPORTED_FORMAT */
        [258] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER1_OUTPUT_OVERFLOW */
        [259] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC1_FIFO_CRC_MISMATCH */
        [260] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC1_CRC_FIFO_OVERFLOW */
        [261] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_BRESP */
        [262] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_AWMAXWAIT */
        [263] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_WMAXWAIT */
        [264] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_WXACT_OSTAND */
        [265] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_USER_INTFC */
        [266] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_FIFO_FULL */
        [267] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_FIFO_EMPTY */
        [268] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER1_FRAME_DROPPED */
        [269] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER1_INTERNAL */
        [270] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER1_POOL_OVERFLOW */
        [271] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER2_UNSUPPORTED_FORMAT */
        [272] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER2_OUTPUT_OVERFLOW */
        [273] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC2_FIFO_CRC_MISMATCH */
        [274] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC2_CRC_FIFO_OVERFLOW */
        [275] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_BRESP */
        [276] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_AWMAXWAIT */
        [277] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_WMAXWAIT */
        [278] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_WXACT_OSTAND */
        [279] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_USER_INTFC */
        [280] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_FIFO_FULL */
        [281] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_FIFO_EMPTY */
        [282] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER2_FRAME_DROPPED */
        [283] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER2_INTERNAL */
        [284] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER2_POOL_OVERFLOW */
        [285] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c00, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER3_UNSUPPORTED_FORMAT */
        [286] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER3_OUTPUT_OVERFLOW */
        [287] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC3_FIFO_CRC_MISMATCH */
        [288] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC3_CRC_FIFO_OVERFLOW */
        [289] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_BRESP */
        [290] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_AWMAXWAIT */
        [291] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_WMAXWAIT */
        [292] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_WXACT_OSTAND */
        [293] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_USER_INTFC */
        [294] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_FIFO_FULL */
        [295] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_FIFO_EMPTY */
        [296] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER3_FRAME_DROPPED */
        [297] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER3_INTERNAL */
        [298] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER3_POOL_OVERFLOW */
        [299] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER4_UNSUPPORTED_FORMAT */
        [300] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SERIALIZER4_OUTPUT_OVERFLOW */
        [301] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC4_FIFO_CRC_MISMATCH */
        [302] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_IN_CRC4_CRC_FIFO_OVERFLOW */
        [303] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_BRESP */
        [304] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_AWMAXWAIT */
        [305] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_WMAXWAIT */
        [306] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_WXACT_OSTAND */
        [307] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_USER_INTFC */
        [308] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_FIFO_FULL */
        [309] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_FIFO_EMPTY */
        [310] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_WRITER4_FRAME_DROPPED */
        [311] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER4_INTERNAL */
        [312] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FB_MANAGER4_POOL_OVERFLOW */
        [313] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER1_ARMAXWAIT */
        [314] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER1_RRESP */
        [315] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER1_RXNFR_OSTAND */
        [316] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER1_USER_INTFC */
        [317] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c04, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER1_FIFO_FULL */
        [318] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER1_FIFO_EMPTY */
        [319] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC1_FIFO_CRC_MISMATCH */
        [320] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC1_CRC_FIFO_OVERFLOW */
        [321] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER1_UNSUPPORTED_FORMAT */
        [322] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER1_GEOMETRY */
        [323] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER1_UNDERRUN */
        [324] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER2_ARMAXWAIT */
        [325] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER2_RRESP */
        [326] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER2_RXNFR_OSTAND */
        [327] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER2_USER_INTFC */
        [328] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER2_FIFO_FULL */
        [329] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER2_FIFO_EMPTY */
        [330] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC2_FIFO_CRC_MISMATCH */
        [331] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC2_CRC_FIFO_OVERFLOW */
        [332] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER2_UNSUPPORTED_FORMAT */
        [333] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER2_GEOMETRY */
        [334] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER2_UNDERRUN */
        [335] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER3_ARMAXWAIT */
        [336] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER3_RRESP */
        [337] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER3_RXNFR_OSTAND */
        [338] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER3_USER_INTFC */
        [339] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER3_FIFO_FULL */
        [340] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER3_FIFO_EMPTY */
        [341] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC3_FIFO_CRC_MISMATCH */
        [342] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC3_CRC_FIFO_OVERFLOW */
        [343] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER3_UNSUPPORTED_FORMAT */
        [344] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER3_GEOMETRY */
        [345] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER3_UNDERRUN */
        [346] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER4_ARMAXWAIT */
        [347] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER4_RRESP */
        [348] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER4_RXNFR_OSTAND */
        [349] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c08, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER4_USER_INTFC */
        [350] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER4_FIFO_FULL */
        [351] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_AXI_READER4_FIFO_EMPTY */
        [352] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC4_FIFO_CRC_MISMATCH */
        [353] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_FIFO_OUT_CRC4_CRC_FIFO_OVERFLOW */
        [354] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER4_UNSUPPORTED_FORMAT */
        [355] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER4_GEOMETRY */
        [356] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_DESERIALIZER4_UNDERRUN */
        [357] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SYNCHRONIZER_FRAMING */
        [358] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_INPUT_STATS_OVERRUN_0 */
        [359] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_INPUT_STATS_OVERRUN_1 */
        [360] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_INPUT_STATS_OVERRUN_2 */
        [361] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_INPUT_STATS_OVERRUN_3 */
        [362] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_CONFIG */
        [363] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_INTERNAL_ERROR */
        [364] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_READ_GEOMETRY_MISMATCH */
        [365] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_PQ_OVERFLOW */
        [366] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_PQ_UNDERFLOW */
        [367] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_PQ_INVALID_SLOT_MODE */
        [368] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCHED_SLOT_ERROR */
        [369] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SCOREBOARD_ACCESS_0 */
        [370] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SCOREBOARD_ACCESS_1 */
        [371] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SCOREBOARD_ACCESS_2 */
        [372] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SCOREBOARD_ACCESS_3 */
        [373] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SCOREBOARD_ACCESS_4 */
        [374] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_INVALID_CMD_0 */
        [375] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_INVALID_CMD_1 */
        [376] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_INVALID_CMD_2 */
        [377] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_INVALID_CMD_3 */
        [378] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_INVALID_CMD_4 */
        [379] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_SCOREBOARD_BUFFER_COLLISION */
        [380] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_CRC_MISMATCH_0 */
        [381] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c0c, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_CRC_MISMATCH_1 */
        [382] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_CRC_MISMATCH_2 */
        [383] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_CRC_MISMATCH_3 */
        [384] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_SCOREBOARD_CRC_MISMATCH_4 */
        [385] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_BUFFER_CONFIG_BUFFER_ACCESS */
        [386] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_BUFFER_CONFIG_INTERNAL_FAULT */
        [387] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_BUFFER_CONFIG_CONFIG_CRC_MISMATCH */
        [388] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_ARMAXWAIT */
        [389] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_RRESP */
        [390] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_RXNFR_OSTAND */
        [391] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_USER_INTFC */
        [392] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_RFIFO_FULL */
        [393] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_RFIFO_EMPTY */
        [394] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_BRESP */
        [395] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_AWMAXWAIT */
        [396] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_WMAXWAIT */
        [397] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_WXACT_OSTAND */
        [398] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_WFIFO_FULL */
        [399] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_WFIFO_EMPTY */
        [400] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_READ_OVERFLOW */
        [401] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_AXI_OVERREAD */
        [402] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_AXI_OVERWRITE */
        [403] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_CONFIG_DMA_INTERNAL */
        [404] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_ACCESS_OOR_0 */
        [405] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_ACCESS_OOR_1 */
        [406] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_ACCESS_OOR_2 */
        [407] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_ACCESS_OOR_3 */
        [408] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_ACCESS_OOR_4 */
        [409] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCFE_ERROR_ARBITER_BC_FIFO_OVERFLOW */
        [410] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER1_UNSUPPORTED_FORMAT */
        [411] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER1_OUTPUT_OVERFLOW */
        [412] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC1_FIFO_CRC_MISMATCH */
        [413] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c10, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC1_CRC_FIFO_OVERFLOW */
        [414] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_BRESP */
        [415] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_AWMAXWAIT */
        [416] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_WMAXWAIT */
        [417] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_WXACT_OSTAND */
        [418] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_USER_INTFC */
        [419] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_FIFO_FULL */
        [420] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_FIFO_EMPTY */
        [421] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER1_FRAME_DROPPED */
        [422] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER1_INTERNAL */
        [423] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER1_POOL_OVERFLOW */
        [424] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER2_UNSUPPORTED_FORMAT */
        [425] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER2_OUTPUT_OVERFLOW */
        [426] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC2_FIFO_CRC_MISMATCH */
        [427] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC2_CRC_FIFO_OVERFLOW */
        [428] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_BRESP */
        [429] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_AWMAXWAIT */
        [430] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_WMAXWAIT */
        [431] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_WXACT_OSTAND */
        [432] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_USER_INTFC */
        [433] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_FIFO_FULL */
        [434] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_FIFO_EMPTY */
        [435] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER2_FRAME_DROPPED */
        [436] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER2_INTERNAL */
        [437] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER2_POOL_OVERFLOW */
        [438] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER3_UNSUPPORTED_FORMAT */
        [439] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER3_OUTPUT_OVERFLOW */
        [440] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC3_FIFO_CRC_MISMATCH */
        [441] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC3_CRC_FIFO_OVERFLOW */
        [442] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_BRESP */
        [443] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_AWMAXWAIT */
        [444] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_WMAXWAIT */
        [445] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c14, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_WXACT_OSTAND */
        [446] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_USER_INTFC */
        [447] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_FIFO_FULL */
        [448] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_FIFO_EMPTY */
        [449] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER3_FRAME_DROPPED */
        [450] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER3_INTERNAL */
        [451] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER3_POOL_OVERFLOW */
        [452] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER4_UNSUPPORTED_FORMAT */
        [453] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SERIALIZER4_OUTPUT_OVERFLOW */
        [454] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC4_FIFO_CRC_MISMATCH */
        [455] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FIFO_IN_CRC4_CRC_FIFO_OVERFLOW */
        [456] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_BRESP */
        [457] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_AWMAXWAIT */
        [458] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_WMAXWAIT */
        [459] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_WXACT_OSTAND */
        [460] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_USER_INTFC */
        [461] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_FIFO_FULL */
        [462] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_FIFO_EMPTY */
        [463] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_AXI_WRITER4_FRAME_DROPPED */
        [464] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER4_INTERNAL */
        [465] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_FB_MANAGER4_POOL_OVERFLOW */
        [466] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SCOREBOARD_ACCESS_0 */
        [467] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SCOREBOARD_ACCESS_1 */
        [468] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SCOREBOARD_ACCESS_2 */
        [469] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SCOREBOARD_ACCESS_3 */
        [470] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SCOREBOARD_ACCESS_4 */
        [471] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_INVALID_CMD_0 */
        [472] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_INVALID_CMD_1 */
        [473] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_INVALID_CMD_2 */
        [474] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_INVALID_CMD_3 */
        [475] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_INVALID_CMD_4 */
        [476] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_SCOREBOARD_BUFFER_COLLISION */
        [477] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c18, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_CRC_MISMATCH_0 */
        [478] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_CRC_MISMATCH_1 */
        [479] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_CRC_MISMATCH_2 */
        [480] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_CRC_MISMATCH_3 */
        [481] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_SCOREBOARD_CRC_MISMATCH_4 */
        [482] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_BUFFER_CONFIG_BUFFER_ACCESS */
        [483] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_BUFFER_CONFIG_INTERNAL_FAULT */
        [484] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_BUFFER_CONFIG_CONFIG_CRC_MISMATCH */
        [485] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_ACCESS_OOR_0 */
        [486] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_ACCESS_OOR_1 */
        [487] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_ACCESS_OOR_2 */
        [488] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_ACCESS_OOR_3 */
        [489] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_ACCESS_OOR_4 */
        [490] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MCBE_ERROR_ARBITER_BC_FIFO_OVERFLOW */
        [491] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_STREAM_CROSSBAR_ERROR_INVALID_CONFIGURATION */
        [492] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_VIDEO_TEST_GEN_CONFIG_CHECKER_CONFIG_ERROR */
        [493] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RAW_BIST_SEQUENCER_TIMEOUT */
        [494] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RAW_BIST_SEQUENCER_COLLISION */
        [495] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RAW_CONFIG_CHECKER_CONFIG_ERROR */
        [496] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RGB_BIST_SEQUENCER_TIMEOUT */
        [497] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RGB_BIST_SEQUENCER_COLLISION */
        [498] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RGB_CONFIG_CHECKER_CONFIG_ERROR */
        [499] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RGB_REPEATING_LINE_WARNING */
        [500] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RGB_REPEATING_LINE_ERROR */
        [501] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SCALER_RGB_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [502] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_1_FAULT_O */
        [503] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_1_REPEAT_WARNING */
        [504] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c1c, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_1_REPEAT_ERROR */
        [505] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_HIST_1_CONFIG_CHECKER_CONFIG_ERROR */
        [506] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_2_FAULT_O */
        [507] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_2_REPEAT_WARNING */
        [508] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_2_REPEAT_ERROR */
        [509] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_HIST_2_CONFIG_CHECKER_CONFIG_ERROR */
        [510] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_3_FAULT_O */
        [511] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_3_REPEAT_WARNING */
        [512] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_3_REPEAT_ERROR */
        [513] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_HIST_3_CONFIG_CHECKER_CONFIG_ERROR */
        [514] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_4_FAULT_O */
        [515] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_4_REPEAT_WARNING */
        [516] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_SENSOR_4_REPEAT_ERROR */
        [517] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_HIST_4_CONFIG_CHECKER_CONFIG_ERROR */
        [518] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_FAULT_O */
        [519] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_INPUT_FORMATTER_PARAMETER_ERROR */
        [520] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_INPUT_FORMATTER_CONFIG_CHECKER_CONFIG_ERROR */
        [521] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_STITCH_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [522] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_STITCH_BIST_SEQUENCER_TIMEOUT */
        [523] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_STITCH_BIST_SEQUENCER_COLLISION */
        [524] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_STITCH_CONFIG_CHECKER_CONFIG_ERROR */
        [525] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH1_REPEATING_LINE_WARNING */
        [526] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH1_REPEATING_LINE_ERROR */
        [527] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH1_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [528] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH2_REPEATING_LINE_WARNING */
        [529] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH2_REPEATING_LINE_ERROR */
        [530] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH2_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [531] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH3_REPEATING_LINE_WARNING */
        [532] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH3_REPEATING_LINE_ERROR */
        [533] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FSTITCH3_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [534] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_ISP_REPEAT_WARNING */
        [535] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_ISP_REPEAT_ERROR */
        [536] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c20, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_GAMMA_FE_CONFIG_CHECKER_CONFIG_ERROR */
        [537] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_GAMMA_FESQ_CONFIG_CHECKER_CONFIG_ERROR */
        [538] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [539] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_BIST_SEQUENCER_TIMEOUT */
        [540] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_BIST_SEQUENCER_COLLISION */
        [541] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_CONFIG_CHECKER_CONFIG_ERROR */
        [542] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_EXP_FIFO_ERROR_SERIALIZER_UNSUPPORTED_FORMAT */
        [543] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_EXP_FIFO_ERROR_SERIALIZER_OUTPUT_OVERFLOW */
        [544] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_EXP_FIFO_ERROR_FIFO_IN_CRC_FIFO_CRC_MISMATCH */
        [545] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_EXP_FIFO_ERROR_FIFO_IN_CRC_CRC_FIFO_OVERFLOW */
        [546] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_EXP_FIFO_ERROR_DESERIALIZER_UNSUPPORTED_FORMAT */
        [547] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_EXP_FIFO_ERROR_DESERIALIZER_GEOMETRY */
        [548] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEFECT_PIXEL_CONFIG_CHECKER_CONFIG_ERROR */
        [549] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SINTER_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [550] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SINTER_BIST_SEQUENCER_TIMEOUT */
        [551] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SINTER_BIST_SEQUENCER_COLLISION */
        [552] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SINTER_CONFIG_CHECKER_CONFIG_ERROR */
        [553] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CA_CORRECTION_DELAY_LINE_CHECKER_DELAY_LINE_ERROR */
        [554] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CA_CORRECTION_ERROR_RANGE */
        [555] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CA_CORRECTION_ERROR_CACHE */
        [556] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CA_CORRECTION_ERROR_ADDRESS */
        [557] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CA_CORRECTION_CONFIG_CHECKER_CONFIG_ERROR */
        [558] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_GAMMA_BESQ_CONFIG_CHECKER_CONFIG_ERROR */
        [559] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_GAMMA_BE0_CONFIG_CHECKER_CONFIG_ERROR */
        [560] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_GAMMA_BE1_CONFIG_CHECKER_CONFIG_ERROR */
        [561] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WHITE_BALANCE_CONFIG_CHECKER_CONFIG_ERROR */
        [562] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RADIAL_SHADING_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [563] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RSHADING_BIST_SEQUENCER_TIMEOUT */
        [564] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RSHADING_BIST_SEQUENCER_COLLISION */
        [565] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RADIAL_SHADING_CONFIG_CHECKER_CONFIG_ERROR */
        [566] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_MESH_SHADING_CONFIG_CHECKER_CONFIG_ERROR */
        [567] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_IRIDIX_ERROR_PARAMETER */
        [568] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c24, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_IRIDIX_ERROR_INTERNAL */
        [569] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [570] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_BIST_SEQUENCER_TIMEOUT */
        [571] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_BIST_SEQUENCER_COLLISION */
        [572] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_CONFIG_CHECKER_CONFIG_ERROR */
        [573] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_ANTIFOG_HIST_CONFIG_CHECKER_CONFIG_ERROR */
        [574] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_DELAY_LINE_CHECKER_DELAY_LINE_ERROR */
        [575] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_REPEATING_LINE_WARNING */
        [576] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_REPEATING_LINE_ERROR */
        [577] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [578] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_BIST_SEQUENCER_TIMEOUT */
        [579] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_BIST_SEQUENCER_COLLISION */
        [580] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_DEMOSAIC_CONFIG_CHECKER_CONFIG_ERROR */
        [581] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PF_CORRECTION_CONFIG_CHECKER_CONFIG_ERROR */
        [582] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_COLOR_MATRIX_CONFIG_CHECKER_CONFIG_ERROR */
        [583] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CROP_CONFIG_CHECKER_CONFIG_ERROR */
        [584] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_CROP_FAULT_O */
        [585] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CNR_BIST_SEQUENCER_TIMEOUT */
        [586] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CNR_BIST_SEQUENCER_COLLISION */
        [587] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CNR_CONFIG_CHECKER_CONFIG_ERROR */
        [588] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [589] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_BIST_SEQUENCER_TIMEOUT */
        [590] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_BIST_SEQUENCER_COLLISION */
        [591] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_CONFIG_CHECKER_CONFIG_ERROR */
        [592] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_2_FAULT_O */
        [593] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_3_FAULT_O */
        [594] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_1_FAULT_O */
        [595] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c28, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CRC_CHECK_1_FAULT_CRC_MISMATCH */
        [596] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CRC_CHECK_2_FAULT_CRC_MISMATCH */
        [597] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CRC_CHECK_3_FAULT_CRC_MISMATCH */
        [598] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CRC_CHECK_A1_FAULT_CRC_MISMATCH */
        [599] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CRC_CHECK_A2_FAULT_CRC_MISMATCH */
        [600] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CRC_CHECK_A3_FAULT_CRC_MISMATCH */
        [601] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CROP_RCCB_CONFIG_CHECKER_CONFIG_ERROR */
        [602] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_SERIALIZER1_UNSUPPORTED_FORMAT */
        [603] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_SERIALIZER1_OUTPUT_OVERFLOW */
        [604] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_FIFO_IN_CRC1_FIFO_CRC_MISMATCH */
        [605] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_FIFO_IN_CRC1_CRC_FIFO_OVERFLOW */
        [606] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_SERIALIZER2_UNSUPPORTED_FORMAT */
        [607] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_SERIALIZER2_OUTPUT_OVERFLOW */
        [608] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_FIFO_IN_CRC2_FIFO_CRC_MISMATCH */
        [609] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_FIFO_IN_CRC2_CRC_FIFO_OVERFLOW */
        [610] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_SYNCHRONIZER_FRAMING */
        [611] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_COMBINER_FRAMING */
        [612] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_COMBINER_CONFIGURATION */
        [613] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_DESERIALIZER_UNSUPPORTED_FORMAT */
        [614] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_PC_FIFO_ERROR_DESERIALIZER_GEOMETRY */
        [615] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CROP_PC_FS_CONFIG_CHECKER_CONFIG_ERROR */
        [616] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_CROP_PC_DP_CONFIG_CHECKER_CONFIG_ERROR */
        [617] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_AEXP_CONFIG_CHECKER_CONFIG_ERROR */
        [618] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_AWB_CONFIG_CHECKER_CONFIG_ERROR */
        [619] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c2c, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_REPEATING_LINE_WARNING */
        [620] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_REPEATING_LINE_ERROR */
        [621] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RAW_FRONTEND_DELAY_LINE5_CHECK_DELAY_LINE_ERROR */
        [622] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_SINTER_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [623] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRIDIX_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [624] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_YUV_UV_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [625] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_UV_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [626] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_OUT_FORMAT_AB_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [627] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_INTERRUPTS_ERROR_INTERRUPT_DOUBLE */
        [628] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_WIDTH_BELOW_LIMIT */
        [629] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_WIDTH_ABOVE_LIMIT */
        [630] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_HEIGHT_BELOW_LIMIT */
        [631] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_HEIGHT_ABOVE_LIMIT */
        [632] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_HBLANK_BELOW_LIMIT */
        [633] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_HBLANK_ABOVE_LIMIT */
        [634] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_VBLANK_BELOW_LIMIT */
        [635] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_1_ERR_VBLANK_ABOVE_LIMIT */
        [636] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_1_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [637] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_1_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [638] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_1_ERROR_MANUAL_TRIGGER */
        [639] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_1_ERROR_INTERNAL_FAULT */
        [640] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_WIDTH_BELOW_LIMIT */
        [641] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_WIDTH_ABOVE_LIMIT */
        [642] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_HEIGHT_BELOW_LIMIT */
        [643] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_HEIGHT_ABOVE_LIMIT */
        [644] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_HBLANK_BELOW_LIMIT */
        [645] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_HBLANK_ABOVE_LIMIT */
        [646] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_VBLANK_BELOW_LIMIT */
        [647] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_2_ERR_VBLANK_ABOVE_LIMIT */
        [648] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_2_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [649] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_2_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [650] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_2_ERROR_MANUAL_TRIGGER */
        [651] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c30, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_2_ERROR_INTERNAL_FAULT */
        [652] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_WIDTH_BELOW_LIMIT */
        [653] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_WIDTH_ABOVE_LIMIT */
        [654] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_HEIGHT_BELOW_LIMIT */
        [655] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_HEIGHT_ABOVE_LIMIT */
        [656] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_HBLANK_BELOW_LIMIT */
        [657] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_HBLANK_ABOVE_LIMIT */
        [658] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_VBLANK_BELOW_LIMIT */
        [659] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_3_ERR_VBLANK_ABOVE_LIMIT */
        [660] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_3_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [661] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_3_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [662] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_3_ERROR_MANUAL_TRIGGER */
        [663] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_3_ERROR_INTERNAL_FAULT */
        [664] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_WIDTH_BELOW_LIMIT */
        [665] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_WIDTH_ABOVE_LIMIT */
        [666] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_HEIGHT_BELOW_LIMIT */
        [667] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_HEIGHT_ABOVE_LIMIT */
        [668] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_HBLANK_BELOW_LIMIT */
        [669] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_HBLANK_ABOVE_LIMIT */
        [670] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_VBLANK_BELOW_LIMIT */
        [671] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRM_CHECK_SEN_4_ERR_VBLANK_ABOVE_LIMIT */
        [672] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_4_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [673] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_4_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [674] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_4_ERROR_MANUAL_TRIGGER */
        [675] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_SENSOR_4_ERROR_INTERNAL_FAULT */
        [676] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_WIDTH_BELOW_LIMIT */
        [677] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_WIDTH_ABOVE_LIMIT */
        [678] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_HEIGHT_BELOW_LIMIT */
        [679] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_HEIGHT_ABOVE_LIMIT */
        [680] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_HBLANK_BELOW_LIMIT */
        [681] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_HBLANK_ABOVE_LIMIT */
        [682] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_VBLANK_BELOW_LIMIT */
        [683] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c34, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_ERR_VBLANK_ABOVE_LIMIT */
        [684] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [685] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [686] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_ERROR_MANUAL_TRIGGER */
        [687] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_ERROR_INTERNAL_FAULT */
        [688] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_WIDTH_BELOW_LIMIT */
        [689] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_WIDTH_ABOVE_LIMIT */
        [690] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_HEIGHT_BELOW_LIMIT */
        [691] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_HEIGHT_ABOVE_LIMIT */
        [692] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_HBLANK_BELOW_LIMIT */
        [693] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_HBLANK_ABOVE_LIMIT */
        [694] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_VBLANK_BELOW_LIMIT */
        [695] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_CROP_ERR_VBLANK_ABOVE_LIMIT */
        [696] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_CROP_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [697] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_CROP_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [698] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_CROP_ERROR_MANUAL_TRIGGER */
        [699] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_CROP_ERROR_INTERNAL_FAULT */
        [700] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2WIDTH_BELOW_LIMIT */
        [701] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2WIDTH_ABOVE_LIMIT */
        [702] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2_HEIGHT_BELOW_LIMIT */
        [703] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2_HEIGHT_ABOVE_LIMIT */
        [704] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2_HBLANK_BELOW_LIMIT */
        [705] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2_HBLANK_ABOVE_LIMIT */
        [706] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2_VBLANK_BELOW_LIMIT */
        [707] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_2_VBLANK_ABOVE_LIMIT */
        [708] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_2_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [709] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_2_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [710] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_2_ERROR_MANUAL_TRIGGER */
        [711] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_2_ERROR_INTERNAL_FAULT */
        [712] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_WIDTH_BELOW_LIMIT */
        [713] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_WIDTH_ABOVE_LIMIT */
        [714] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_HEIGHT_BELOW_LIMIT */
        [715] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c38, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_HEIGHT_ABOVE_LIMIT */
        [716] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_HBLANK_BELOW_LIMIT */
        [717] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_HBLANK_ABOVE_LIMIT */
        [718] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_VBLANK_BELOW_LIMIT */
        [719] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_3_VBLANK_ABOVE_LIMIT */
        [720] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_3_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [721] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_3_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [722] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_3_ERROR_MANUAL_TRIGGER */
        [723] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_3_ERROR_INTERNAL_FAULT */
        [724] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_WIDTH_BELOW_LIMIT */
        [725] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_WIDTH_ABOVE_LIMIT */
        [726] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_HEIGHT_BELOW_LIMIT */
        [727] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_HEIGHT_ABOVE_LIMIT */
        [728] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_HBLANK_BELOW_LIMIT */
        [729] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_HBLANK_ABOVE_LIMIT */
        [730] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_VBLANK_BELOW_LIMIT */
        [731] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_FRM_CHK_ISP_OUT_1_VBLANK_ABOVE_LIMIT */
        [732] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_1_ERROR_FIELD_DURING_ACTIVE_VIDEO */
        [733] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_1_ERROR_EXTRA_FIELD_DURING_VBLANKING */
        [734] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_1_ERROR_MANUAL_TRIGGER */
        [735] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_FRAME_CHECK_ISP_OUT_1_ERROR_INTERNAL_FAULT */
        [736] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE */
        [737] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_PCLK_TOP_CDMA_FAULT_H_RVALID */
        [738] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_VCLK2_TOP_FAULT_S_ADDRESS_RANGE */
        [739] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_VCLK2_TOP_FAULT_H_RVALID */
        [740] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_VCLK_TOP_FAULT_S_ADDRESS_RANGE */
        [741] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_VCLK_TOP_FAULT_H_RVALID */
        [742] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_FRONTEND_TOP_FAULT_S_ADDRESS_RANGE */
        [743] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_FRONTEND_TOP_FAULT_H_RVALID */
        [744] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_TOP_CDMA_FAULT_S_ADDRESS_RANGE */
        [745] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IC_SCONFIG_TOP_CDMA_FAULT_H_RVALID */
        [746] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_ARB_ACCESS_OOR_0 */
        [747] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c3c, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_METERING_ARB_ACCESS_OOR_1 */
        [748] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_ARB_HIST_ACCESS_OOR_0 */
        [749] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_ARB_HIST_ACCESS_OOR_1 */
        [750] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_ARB_HIST_ACCESS_OOR_2 */
        [751] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_ARB_HIST_ACCESS_OOR_3 */
        [752] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_ARB_HIST_ACCESS_OOR_4 */
        [753] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_AWREADYCHK */
        [754] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_WREADYCHK */
        [755] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_BVALIDCHK */
        [756] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_ARREADYCHK */
        [757] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_RVALIDCHK */
        [758] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_BIDCHK */
        [759] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_BRESPCHK */
        [760] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_RIDCHK */
        [761] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_RDATACHK */
        [762] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_RRESPCHK */
        [763] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WI_PARITY_ERROR_M_RLASTCHK */
        [764] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_AWREADYCHK */
        [765] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_WREADYCHK */
        [766] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_BVALIDCHK */
        [767] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_ARREADYCHK */
        [768] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_RVALIDCHK */
        [769] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_BIDCHK */
        [770] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_BRESPCHK */
        [771] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_RIDCHK */
        [772] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_RDATACHK */
        [773] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_RRESPCHK */
        [774] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_WO_PARITY_ERROR_M_RLASTCHK */
        [775] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c40, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RO_CDMA_AXI_ARADDR_ERROR_READYCHK */
        [776] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c44, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RO_CDMA_AXI_ARADDR_ERROR_VALIDCHK */
        [777] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c44, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RO_CDMA_AXI_RDATA_ERROR_READYCHK */
        [778] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c44, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_RO_CDMA_AXI_RDATA_ERROR_VALIDCHK */
        [779] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c44, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PCLK_TOP_APB_FAULT_S_ADDRESS_RANGE */
        [780] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PCLK_TOP_APB_FAULT_H_RVALID */
        [781] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_TOP_APB_FAULT_S_ADDRESS_RANGE */
        [782] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_TOP_APB_FAULT_H_RVALID */
        [783] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER1_UNSUPPORTED_FORMAT */
        [784] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER1_OUTPUT_OVERFLOW */
        [785] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC1_FIFO_CRC_MISMATCH */
        [786] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC1_CRC_FIFO_OVERFLOW */
        [787] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_BRESP */
        [788] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_AWMAXWAIT */
        [789] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_WMAXWAIT */
        [790] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_WXACT_OSTAND */
        [791] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_USER_INTFC */
        [792] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_FIFO_FULL */
        [793] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_FIFO_EMPTY */
        [794] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER1_FRAME_DROPPED */
        [795] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER1_INTERNAL */
        [796] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER1_POOL_OVERFLOW */
        [797] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER2_UNSUPPORTED_FORMAT */
        [798] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER2_OUTPUT_OVERFLOW */
        [799] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC2_FIFO_CRC_MISMATCH */
        [800] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC2_CRC_FIFO_OVERFLOW */
        [801] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_BRESP */
        [802] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_AWMAXWAIT */
        [803] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_WMAXWAIT */
        [804] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_WXACT_OSTAND */
        [805] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_USER_INTFC */
        [806] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_FIFO_FULL */
        [807] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_FIFO_EMPTY */
        [808] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER2_FRAME_DROPPED */
        [809] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER2_INTERNAL */
        [810] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER2_POOL_OVERFLOW */
        [811] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c90, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER3_UNSUPPORTED_FORMAT */
        [812] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER3_OUTPUT_OVERFLOW */
        [813] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC3_FIFO_CRC_MISMATCH */
        [814] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC3_CRC_FIFO_OVERFLOW */
        [815] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_BRESP */
        [816] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_AWMAXWAIT */
        [817] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_WMAXWAIT */
        [818] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_WXACT_OSTAND */
        [819] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_USER_INTFC */
        [820] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_FIFO_FULL */
        [821] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_FIFO_EMPTY */
        [822] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER3_FRAME_DROPPED */
        [823] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER3_INTERNAL */
        [824] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER3_POOL_OVERFLOW */
        [825] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER4_UNSUPPORTED_FORMAT */
        [826] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SERIALIZER4_OUTPUT_OVERFLOW */
        [827] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC4_FIFO_CRC_MISMATCH */
        [828] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_IN_CRC4_CRC_FIFO_OVERFLOW */
        [829] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_BRESP */
        [830] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_AWMAXWAIT */
        [831] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_WMAXWAIT */
        [832] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_WXACT_OSTAND */
        [833] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_USER_INTFC */
        [834] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_FIFO_FULL */
        [835] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_FIFO_EMPTY */
        [836] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_WRITER4_FRAME_DROPPED */
        [837] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER4_INTERNAL */
        [838] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FB_MANAGER4_POOL_OVERFLOW */
        [839] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER1_ARMAXWAIT */
        [840] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER1_RRESP */
        [841] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER1_RXNFR_OSTAND */
        [842] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER1_USER_INTFC */
        [843] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c94, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER1_FIFO_FULL */
        [844] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER1_FIFO_EMPTY */
        [845] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC1_FIFO_CRC_MISMATCH */
        [846] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC1_CRC_FIFO_OVERFLOW */
        [847] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER1_UNSUPPORTED_FORMAT */
        [848] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER1_GEOMETRY */
        [849] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER1_UNDERRUN */
        [850] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER2_ARMAXWAIT */
        [851] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER2_RRESP */
        [852] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER2_RXNFR_OSTAND */
        [853] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER2_USER_INTFC */
        [854] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER2_FIFO_FULL */
        [855] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER2_FIFO_EMPTY */
        [856] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC2_FIFO_CRC_MISMATCH */
        [857] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC2_CRC_FIFO_OVERFLOW */
        [858] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER2_UNSUPPORTED_FORMAT */
        [859] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER2_GEOMETRY */
        [860] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER2_UNDERRUN */
        [861] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER3_ARMAXWAIT */
        [862] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER3_RRESP */
        [863] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER3_RXNFR_OSTAND */
        [864] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER3_USER_INTFC */
        [865] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER3_FIFO_FULL */
        [866] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER3_FIFO_EMPTY */
        [867] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC3_FIFO_CRC_MISMATCH */
        [868] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC3_CRC_FIFO_OVERFLOW */
        [869] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER3_UNSUPPORTED_FORMAT */
        [870] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER3_GEOMETRY */
        [871] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER3_UNDERRUN */
        [872] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER4_ARMAXWAIT */
        [873] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER4_RRESP */
        [874] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER4_RXNFR_OSTAND */
        [875] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c98, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER4_USER_INTFC */
        [876] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER4_FIFO_FULL */
        [877] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_AXI_READER4_FIFO_EMPTY */
        [878] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC4_FIFO_CRC_MISMATCH */
        [879] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_FIFO_OUT_CRC4_CRC_FIFO_OVERFLOW */
        [880] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER4_UNSUPPORTED_FORMAT */
        [881] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER4_GEOMETRY */
        [882] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_DESERIALIZER4_UNDERRUN */
        [883] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SYNCHRONIZER_FRAMING */
        [884] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHED_IN_STATS_OVERRUN_0 */
        [885] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHED_IN_STATS_OVERRUN_1 */
        [886] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHED_IN_STATS_OVERRUN_2 */
        [887] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHED_IN_STATS_OVERRUN_3 */
        [888] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_CONFIG */
        [889] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_INTERNAL_ERROR */
        [890] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_READ_GEOMETRY_MISMATCH */
        [891] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_PQ_OVERFLOW */
        [892] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_PQ_UNDERFLOW */
        [893] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_PQ_INVALID_SLOT_MODE */
        [894] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCHEDULER_SLOT_ERROR */
        [895] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_ACCESS_0 */
        [896] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_ACCESS_1 */
        [897] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_ACCESS_2 */
        [898] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_ACCESS_3 */
        [899] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_ACCESS_4 */
        [900] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_INVALID_CMD_0 */
        [901] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_INVALID_CMD_1 */
        [902] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_INVALID_CMD_2 */
        [903] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_INVALID_CMD_3 */
        [904] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_INVALID_CMD_4 */
        [905] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_SCOREBOARD_BUFFER_COLLISION */
        [906] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_IRQ_MCFE_SCOREBOARD_CRC_MISMATCH_0 */
        [907] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01c9c, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_IRQ_MCFE_SCOREBOARD_CRC_MISMATCH_1 */
        [908] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_IRQ_MCFE_SCOREBOARD_CRC_MISMATCH_2 */
        [909] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_IRQ_MCFE_SCOREBOARD_CRC_MISMATCH_3 */
        [910] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MSK_IRQ_MCFE_SCOREBOARD_CRC_MISMATCH_4 */
        [911] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_BUFFER_CONFIG_BUFFER_ACCESS */
        [912] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_BUFFER_CONFIG_INTERNAL_FAULT */
        [913] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_BUFFER_CONFIG_CONFIG_CRC_MISMATCH */
        [914] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_ARMAXWAIT */
        [915] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_RRESP */
        [916] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_RXNFR_OSTAND */
        [917] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_USER_INTFC */
        [918] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_RFIFO_FULL */
        [919] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_RFIFO_EMPTY */
        [920] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_BRESP */
        [921] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_AWMAXWAIT */
        [922] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_WMAXWAIT */
        [923] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_WXACT_OSTAND */
        [924] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_WFIFO_FULL */
        [925] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_WFIFO_EMPTY */
        [926] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_READ_OVERFLOW */
        [927] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_AXI_OVERREAD */
        [928] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_AXI_OVERWRITE */
        [929] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_CONFIG_DMA_INTERNAL */
        [930] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_ACCESS_OOR_0 */
        [931] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_ACCESS_OOR_1 */
        [932] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_ACCESS_OOR_2 */
        [933] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_ACCESS_OOR_3 */
        [934] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_ACCESS_OOR_4 */
        [935] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCFE_ARBITER_BC_FIFO_OVERFLOW */
        [936] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER1_UNSUPPORTED_FORMAT */
        [937] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER1_OUTPUT_OVERFLOW */
        [938] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC1_FIFO_CRC_MISMATCH */
        [939] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca0, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC1_CRC_FIFO_OVERFLOW */
        [940] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_BRESP */
        [941] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_AWMAXWAIT */
        [942] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_WMAXWAIT */
        [943] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_WXACT_OSTAND */
        [944] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_USER_INTFC */
        [945] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_FIFO_FULL */
        [946] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_FIFO_EMPTY */
        [947] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER1_FRAME_DROPPED */
        [948] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER1_INTERNAL */
        [949] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER1_POOL_OVERFLOW */
        [950] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER2_UNSUPPORTED_FORMAT */
        [951] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER2_OUTPUT_OVERFLOW */
        [952] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC2_FIFO_CRC_MISMATCH */
        [953] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC2_CRC_FIFO_OVERFLOW */
        [954] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_BRESP */
        [955] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_AWMAXWAIT */
        [956] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_WMAXWAIT */
        [957] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_WXACT_OSTAND */
        [958] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_USER_INTFC */
        [959] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_FIFO_FULL */
        [960] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_FIFO_EMPTY */
        [961] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER2_FRAME_DROPPED */
        [962] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER2_INTERNAL */
        [963] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER2_POOL_OVERFLOW */
        [964] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER3_UNSUPPORTED_FORMAT */
        [965] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER3_OUTPUT_OVERFLOW */
        [966] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC3_FIFO_CRC_MISMATCH */
        [967] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC3_CRC_FIFO_OVERFLOW */
        [968] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_BRESP */
        [969] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_AWMAXWAIT */
        [970] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_WMAXWAIT */
        [971] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca4, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_WXACT_OSTAND */
        [972] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_USER_INTFC */
        [973] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_FIFO_FULL */
        [974] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_FIFO_EMPTY */
        [975] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER3_FRAME_DROPPED */
        [976] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER3_INTERNAL */
        [977] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER3_POOL_OVERFLOW */
        [978] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER4_UNSUPPORTED_FORMAT */
        [979] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SERIALIZER4_OUTPUT_OVERFLOW */
        [980] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC4_FIFO_CRC_MISMATCH */
        [981] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FIFO_IN_CRC4_CRC_FIFO_OVERFLOW */
        [982] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_BRESP */
        [983] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_AWMAXWAIT */
        [984] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_WMAXWAIT */
        [985] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_WXACT_OSTAND */
        [986] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_USER_INTFC */
        [987] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_FIFO_FULL */
        [988] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_FIFO_EMPTY */
        [989] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_AXI_WRITER4_FRAME_DROPPED */
        [990] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER4_INTERNAL */
        [991] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_FB_MANAGER4_POOL_OVERFLOW */
        [992] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_ACCESS_0 */
        [993] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_ACCESS_1 */
        [994] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_ACCESS_2 */
        [995] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_ACCESS_3 */
        [996] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_ACCESS_4 */
        [997] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_INVALID_CMD_0 */
        [998] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_INVALID_CMD_1 */
        [999] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_INVALID_CMD_2 */
        [1000] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_INVALID_CMD_3 */
        [1001] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_INVALID_CMD_4 */
        [1002] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_BUFFER_COLLISION */
        [1003] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ca8, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_CRC_MISMATCH_0 */
        [1004] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_CRC_MISMATCH_1 */
        [1005] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_CRC_MISMATCH_2 */
        [1006] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_CRC_MISMATCH_3 */
        [1007] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_SCOREBRD_CRC_MISMATCH_4 */
        [1008] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_BUFFER_CONFIG_BUFFER_ACCESS */
        [1009] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_BUFFER_CONFIG_INTERNAL_FAULT */
        [1010] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_BUFFER_CONFIG_CONFIG_CRC_MISMATCH */
        [1011] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_ACCESS_OOR_0 */
        [1012] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_ACCESS_OOR_1 */
        [1013] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_ACCESS_OOR_2 */
        [1014] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_ACCESS_OOR_3 */
        [1015] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_ACCESS_OOR_4 */
        [1016] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MCBE_ARBITER_BC_FIFO_OVERFLOW */
        [1017] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_STREAM_CROSSBAR_ERROR_INVALID_CONFIGURATION */
        [1018] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_VIDEO_TEST_GEN_CONFIG_CHECKER_CONFIG_ERROR */
        [1019] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RAW_BIST_SEQUENCER_TIMEOUT */
        [1020] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RAW_BIST_SEQUENCER_COLLISION */
        [1021] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RAW_CONFIG_CHECKER_CONFIG_ERROR */
        [1022] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RGB_BIST_SEQUENCER_TIMEOUT */
        [1023] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RGB_BIST_SEQUENCER_COLLISION */
        [1024] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RGB_CONFIG_CHECKER_CONFIG_ERROR */
        [1025] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RGB_REPEATING_LINE_WARNING */
        [1026] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RGB_REPEATING_LINE_ERROR */
        [1027] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCALER_RGB_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1028] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_FAULT_O */
        [1029] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_1_REPEAT_WARNING */
        [1030] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cac, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_1_REPEAT_ERROR */
        [1031] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_HIST_1_CONFIG_CHECKER_CONFIG_ERROR */
        [1032] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_FAULT_O */
        [1033] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_2_REPEAT_WARNING */
        [1034] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_2_REPEAT_ERROR */
        [1035] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_HIST_2_CONFIG_CHECKER_CONFIG_ERROR */
        [1036] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_FAULT_O */
        [1037] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_3_REPEAT_WARNING */
        [1038] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_3_REPEAT_ERROR */
        [1039] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_HIST_3_CONFIG_CHECKER_CONFIG_ERROR */
        [1040] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_FAULT_O */
        [1041] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_4_REPEAT_WARNING */
        [1042] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_SENSOR_4_REPEAT_ERROR */
        [1043] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_HIST_4_CONFIG_CHECKER_CONFIG_ERROR */
        [1044] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_FAULT_O */
        [1045] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_INPUT_FORMATTER_PARAMETER_ERROR */
        [1046] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_INPUT_FORMATTER_CONFIG_CHECKER_CONFIG_ERROR */
        [1047] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_STITCH_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1048] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_STITCH_BIST_SEQUENCER_TIMEOUT */
        [1049] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_STITCH_BIST_SEQUENCER_COLLISION */
        [1050] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_STITCH_CONFIG_CHECKER_CONFIG_ERROR */
        [1051] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH1_REPEATING_LINE_WARNING */
        [1052] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH1_REPEATING_LINE_ERROR */
        [1053] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH1_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1054] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH2_REPEATING_LINE_WARNING */
        [1055] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH2_REPEATING_LINE_ERROR */
        [1056] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH2_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1057] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH3_REPEATING_LINE_WARNING */
        [1058] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH3_REPEATING_LINE_ERROR */
        [1059] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FSTITCH3_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1060] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_ISP_REPEAT_WARNING */
        [1061] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRAME_ISP_REPEAT_ERROR */
        [1062] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb0, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_GAMMA_FE_CONFIG_CHECKER_CONFIG_ERROR */
        [1063] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_GAMMA_FESQ_CONFIG_CHECKER_CONFIG_ERROR */
        [1064] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1065] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_BIST_SEQUENCER_TIMEOUT */
        [1066] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_BIST_SEQUENCER_COLLISION */
        [1067] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_CONFIG_CHECKER_CONFIG_ERROR */
        [1068] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_EXP_FIFO_ERROR_SERIALIZER_UNSUPPORTED_FORMAT */
        [1069] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_EXP_FIFO_ERROR_SERIALIZER_OUTPUT_OVERFLOW */
        [1070] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_EXP_FIFO_ERROR_FIFO_IN_CRC_FIFO_CRC_MISMATCH */
        [1071] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_EXP_FIFO_ERROR_FIFO_IN_CRC_CRC_FIFO_OVERFLOW */
        [1072] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_EXP_FIFO_ERROR_DESERIALIZER_UNSUPPORTED_FORMAT */
        [1073] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_EXP_FIFO_ERROR_DESERIALIZER_GEOMETRY */
        [1074] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEFECT_PIXEL_CONFIG_CHECKER_CONFIG_ERROR */
        [1075] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SINTER_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1076] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SINTER_BIST_SEQUENCER_TIMEOUT */
        [1077] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SINTER_BIST_SEQUENCER_COLLISION */
        [1078] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SINTER_CONFIG_CHECKER_CONFIG_ERROR */
        [1079] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CA_CORRECTION_DELAY_LINE_CHECKER_DELAY_LINE_ERROR */
        [1080] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CA_CORRECTION_ERROR_RANGE */
        [1081] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CA_CORRECTION_ERROR_CACHE */
        [1082] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CA_CORRECTION_ERROR_ADDRESS */
        [1083] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CA_CORRECTION_CONFIG_CHECKER_CONFIG_ERROR */
        [1084] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_GAMMA_BESQ_CONFIG_CHECKER_CONFIG_ERROR */
        [1085] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_GAMMA_BE0_CONFIG_CHECKER_CONFIG_ERROR */
        [1086] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_GAMMA_BE1_CONFIG_CHECKER_CONFIG_ERROR */
        [1087] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WHITE_BALANCE_CONFIG_CHECKER_CONFIG_ERROR */
        [1088] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RSHADING_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1089] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RSHADING_BIST_SEQUENCER_TIMEOUT */
        [1090] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RSHADING_BIST_SEQUENCER_COLLISION */
        [1091] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RSHADING_CONFIG_CHECKER_CONFIG_ERROR */
        [1092] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_MESH_SHADING_CONFIG_CHECKER_CONFIG_ERROR */
        [1093] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_IRIDIX_ERROR_PARAMETER */
        [1094] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb4, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_IRIDIX_ERROR_INTERNAL */
        [1095] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1096] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_BIST_SEQUENCER_TIMEOUT */
        [1097] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_BIST_SEQUENCER_COLLISION */
        [1098] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_CONFIG_CHECKER_CONFIG_ERROR */
        [1099] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_ANTIFOG_HIST_CONFIG_CHECKER_CONFIG_ERROR */
        [1100] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_DELAY_LINE_CHECKER_DELAY_LINE_ERROR */
        [1101] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_REPEATING_LINE_WARNING */
        [1102] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_REPEATING_LINE_ERROR */
        [1103] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1104] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_BIST_SEQUENCER_TIMEOUT */
        [1105] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_BIST_SEQUENCER_COLLISION */
        [1106] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_DEMOSAIC_CONFIG_CHECKER_CONFIG_ERROR */
        [1107] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PF_CORRECTION_CONFIG_CHECKER_CONFIG_ERROR */
        [1108] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_COLOR_MATRIX_CONFIG_CHECKER_CONFIG_ERROR */
        [1109] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CROP_CONFIG_CHECKER_CONFIG_ERROR */
        [1110] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_FAULT_O */
        [1111] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CNR_BIST_SEQUENCER_TIMEOUT */
        [1112] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CNR_BIST_SEQUENCER_COLLISION */
        [1113] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CNR_CONFIG_CHECKER_CONFIG_ERROR */
        [1114] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_CRC_DATA_BIST_O_FAULT_CRC_MISMATCH */
        [1115] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_BIST_SEQUENCER_TIMEOUT */
        [1116] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_BIST_SEQUENCER_COLLISION */
        [1117] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_CONFIG_CHECKER_CONFIG_ERROR */
        [1118] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_FAULT_O */
        [1119] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_FAULT_O */
        [1120] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_FAULT_O */
        [1121] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cb8, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CRC_CHECK_1_FAULT_CRC_MISMATCH */
        [1122] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CRC_CHECK_2_FAULT_CRC_MISMATCH */
        [1123] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CRC_CHECK_3_FAULT_CRC_MISMATCH */
        [1124] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CRC_CHECK_A1_FAULT_CRC_MISMATCH */
        [1125] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CRC_CHECK_A2_FAULT_CRC_MISMATCH */
        [1126] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CRC_CHECK_A3_FAULT_CRC_MISMATCH */
        [1127] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CROP_RCCB_CONFIG_CHECKER_CONFIG_ERROR */
        [1128] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_SERIALIZER1_UNSUPPORTED_FORMAT */
        [1129] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_SERIALIZER1_OUTPUT_OVERFLOW */
        [1130] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_FIFO_IN_CRC1_FIFO_CRC_MISMATCH */
        [1131] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_FIFO_IN_CRC1_CRC_FIFO_OVERFLOW */
        [1132] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_SERIALIZER2_UNSUPPORTED_FORMAT */
        [1133] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_SERIALIZER2_OUTPUT_OVERFLOW */
        [1134] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_FIFO_IN_CRC2_FIFO_CRC_MISMATCH */
        [1135] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_FIFO_IN_CRC2_CRC_FIFO_OVERFLOW */
        [1136] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_SYNCHRONIZER_FRAMING */
        [1137] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_COMBINER_FRAMING */
        [1138] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_COMBINER_CONFIGURATION */
        [1139] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_DESERIALIZER_UNSUPPORTED_FORMAT */
        [1140] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_PC_FIFO_ERROR_DESERIALIZER_GEOMETRY */
        [1141] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CROP_PC_FS_CONFIG_CHECKER_CONFIG_ERROR */
        [1142] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_CROP_PC_DP_CONFIG_CHECKER_CONFIG_ERROR */
        [1143] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_AEXP_CONFIG_CHECKER_CONFIG_ERROR */
        [1144] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_AWB_CONFIG_CHECKER_CONFIG_ERROR */
        [1145] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cbc, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_REPEATING_LINE_WARNING */
        [1146] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_REPEATING_LINE_ERROR */
        [1147] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RAW_FRONTEND_DELAY_LINE5_CHECK_DELAY_LINE_ERROR */
        [1148] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SINTER_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1149] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_IRIDIX_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1150] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_YUV_UV_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1151] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_UV_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1152] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_OUT_FORMAT_AB_DELAY_LINE_CHECK_DELAY_LINE_ERROR */
        [1153] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_INTERRUPTS_ERROR_INTERRUPT_DOUBLE */
        [1154] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_WIDTH_BELOW_LIMIT */
        [1155] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_WIDTH_ABOVE_LIMIT */
        [1156] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_HEIGHT_BELOW_LIMIT */
        [1157] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_HEIGHT_ABOVE_LIMIT */
        [1158] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_HBLANK_BELOW_LIMIT */
        [1159] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_HBLANK_ABOVE_LIMIT */
        [1160] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_VBLANK_BELOW_LIMIT */
        [1161] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_VBLANK_ABOVE_LIMIT */
        [1162] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_FIELD_DURING_ACTIVE_VIDEO */
        [1163] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_EXTRA_FIELD_DURING_VBLANKING */
        [1164] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_MANUAL_TRIGGER */
        [1165] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_1_INTERNAL_FAULT */
        [1166] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_WIDTH_BELOW_LIMIT */
        [1167] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_WIDTH_ABOVE_LIMIT */
        [1168] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_HEIGHT_BELOW_LIMIT */
        [1169] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_HEIGHT_ABOVE_LIMIT */
        [1170] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_HBLANK_BELOW_LIMIT */
        [1171] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_HBLANK_ABOVE_LIMIT */
        [1172] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_VBLANK_BELOW_LIMIT */
        [1173] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_VBLANK_ABOVE_LIMIT */
        [1174] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_FIELD_DURING_ACTIVE_VIDEO */
        [1175] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_EXTRA_FIELD_DURING_VBLANKING */
        [1176] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_MANUAL_TRIGGER */
        [1177] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc0, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_2_INTERNAL_FAULT */
        [1178] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_WIDTH_BELOW_LIMIT */
        [1179] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_WIDTH_ABOVE_LIMIT */
        [1180] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_HEIGHT_BELOW_LIMIT */
        [1181] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_HEIGHT_ABOVE_LIMIT */
        [1182] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_HBLANK_BELOW_LIMIT */
        [1183] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_HBLANK_ABOVE_LIMIT */
        [1184] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_VBLANK_BELOW_LIMIT */
        [1185] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_VBLANK_ABOVE_LIMIT */
        [1186] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_FIELD_DURING_ACTIVE_VIDEO */
        [1187] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_EXTRA_FIELD_DURING_VBLANKING */
        [1188] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_MANUAL_TRIGGER */
        [1189] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_3_INTERNAL_FAULT */
        [1190] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_WIDTH_BELOW_LIMIT */
        [1191] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_WIDTH_ABOVE_LIMIT */
        [1192] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_HEIGHT_BELOW_LIMIT */
        [1193] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_HEIGHT_ABOVE_LIMIT */
        [1194] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_HBLANK_BELOW_LIMIT */
        [1195] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_HBLANK_ABOVE_LIMIT */
        [1196] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_VBLANK_BELOW_LIMIT */
        [1197] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_VBLANK_ABOVE_LIMIT */
        [1198] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_FIELD_DURING_ACTIVE_VIDEO */
        [1199] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_EXTRA_FIELD_DURING_VBLANKING */
        [1200] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_MANUAL_TRIGGER */
        [1201] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_SENSOR_4_INTERNAL_FAULT */
        [1202] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_WIDTH_BELOW_LIMIT */
        [1203] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_WIDTH_ABOVE_LIMIT */
        [1204] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_HEIGHT_BELOW_LIMIT */
        [1205] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_HEIGHT_ABOVE_LIMIT */
        [1206] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_HBLANK_BELOW_LIMIT */
        [1207] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_HBLANK_ABOVE_LIMIT */
        [1208] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_VBLANK_BELOW_LIMIT */
        [1209] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc4, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_VBLANK_ABOVE_LIMIT */
        [1210] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_FIELD_DURING_ACTIVE_VIDEO */
        [1211] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_EXTRA_FIELD_DURING_VBLANKING */
        [1212] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_MANUAL_TRIGGER */
        [1213] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_INTERNAL_FAULT */
        [1214] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_WIDTH_BELOW_LIMIT */
        [1215] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_WIDTH_ABOVE_LIMIT */
        [1216] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_HEIGHT_BELOW_LIMIT */
        [1217] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_HEIGHT_ABOVE_LIMIT */
        [1218] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_HBLANK_BELOW_LIMIT */
        [1219] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_HBLANK_ABOVE_LIMIT */
        [1220] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_VBLANK_BELOW_LIMIT */
        [1221] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_VBLANK_ABOVE_LIMIT */
        [1222] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_FIELD_DURING_ACTIVE_VIDEO */
        [1223] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_EXTRA_FIELD_DURING_VBLANKING */
        [1224] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_MANUAL_TRIGGER */
        [1225] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_CROP_INTERNAL_FAULT */
        [1226] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_WIDTH_BELOW_LIMIT */
        [1227] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_WIDTH_ABOVE_LIMIT */
        [1228] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_HEIGHT_BELOW_LIMIT */
        [1229] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_HEIGHT_ABOVE_LIMIT */
        [1230] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_HBLANK_BELOW_LIMIT */
        [1231] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_HBLANK_ABOVE_LIMIT */
        [1232] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_VBLANK_BELOW_LIMIT */
        [1233] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_VBLANK_ABOVE_LIMIT */
        [1234] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_FIELD_DURING_ACTIVE_VIDEO */
        [1235] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_EXTRA_FIELD_DURING_VBLANKING */
        [1236] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_MANUAL_TRIGGER */
        [1237] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_2_INTERNAL_FAULT */
        [1238] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_WIDTH_BELOW_LIMIT */
        [1239] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_WIDTH_ABOVE_LIMIT */
        [1240] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_HEIGHT_BELOW_LIMIT */
        [1241] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cc8, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_HEIGHT_ABOVE_LIMIT */
        [1242] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_HBLANK_BELOW_LIMIT */
        [1243] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_HBLANK_ABOVE_LIMIT */
        [1244] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_VBLANK_BELOW_LIMIT */
        [1245] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_VBLANK_ABOVE_LIMIT */
        [1246] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_FIELD_DURING_ACTIVE_VIDEO */
        [1247] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_EXTRA_FIELD_DURING_VBLANKING */
        [1248] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 6, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_MANUAL_TRIGGER */
        [1249] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 7, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_3_INTERNAL_FAULT */
        [1250] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 8, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_WIDTH_BELOW_LIMIT */
        [1251] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 9, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_WIDTH_ABOVE_LIMIT */
        [1252] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_HEIGHT_BELOW_LIMIT */
        [1253] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_HEIGHT_ABOVE_LIMIT */
        [1254] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_HBLANK_BELOW_LIMIT */
        [1255] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_HBLANK_ABOVE_LIMIT */
        [1256] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_VBLANK_BELOW_LIMIT */
        [1257] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_VBLANK_ABOVE_LIMIT */
        [1258] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_FIELD_DURING_ACTIVE_VIDEO */
        [1259] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_EXTRA_FIELD_DURING_VBLANKING */
        [1260] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_MANUAL_TRIGGER */
        [1261] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_FRM_CHK_ISP_OUT_1_INTERNAL_FAULT */
        [1262] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE */
        [1263] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_PCLK_TOP_CDMA_FAULT_H_RVALID */
        [1264] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_VCLK2_TOP_FAULT_S_ADDRESS_RANGE */
        [1265] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_VCLK2_TOP_FAULT_H_RVALID */
        [1266] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_VCLK_TOP_FAULT_S_ADDRESS_RANGE */
        [1267] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_VCLK_TOP_FAULT_H_RVALID */
        [1268] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_FRONTEND_TOP_FAULT_S_ADDRESS_RANGE */
        [1269] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_FRONTEND_TOP_FAULT_H_RVALID */
        [1270] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_TOP_CDMA_FAULT_S_ADDRESS_RANGE */
        [1271] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_SCONFIG_TOP_CDMA_FAULT_H_RVALID */
        [1272] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_ACCESS_OOR_0 */
        [1273] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01ccc, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_METERING_ACCESS_OOR_1 */
        [1274] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_HIST_ACCESS_OOR_0 */
        [1275] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_HIST_ACCESS_OOR_1 */
        [1276] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_HIST_ACCESS_OOR_2 */
        [1277] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_HIST_ACCESS_OOR_3 */
        [1278] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 4, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_HIST_ACCESS_OOR_4 */
        [1279] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 5, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_AWREADYCHK */
        [1280] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 10, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_WREADYCHK */
        [1281] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 11, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_BVALIDCHK */
        [1282] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 12, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_ARREADYCHK */
        [1283] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 13, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_RVALIDCHK */
        [1284] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 14, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_BIDCHK */
        [1285] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 15, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_BRESPCHK */
        [1286] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 16, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_RIDCHK */
        [1287] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 17, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_RDATACHK */
        [1288] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 18, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_RRESPCHK */
        [1289] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 19, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WI_PARITY_ERROR_M_RLASTCHK */
        [1290] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 20, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_AWREADYCHK */
        [1291] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 21, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_WREADYCHK */
        [1292] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 22, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_BVALIDCHK */
        [1293] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 23, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_ARREADYCHK */
        [1294] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 24, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_RVALIDCHK */
        [1295] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 25, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_BIDCHK */
        [1296] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 26, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_BRESPCHK */
        [1297] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 27, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_RIDCHK */
        [1298] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 28, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_RDATACHK */
        [1299] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 29, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_RRESPCHK */
        [1300] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 30, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_WO_PARITY_ERROR_M_RLASTCHK */
        [1301] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd0, .offset_bits = 31, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RO_CDMA_AXI_ARADDR_ERROR_READYCHK */
        [1302] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd4, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RO_CDMA_AXI_ARADDR_ERROR_VALIDCHK */
        [1303] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd4, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RO_CDMA_AXI_RDATA_ERROR_READYCHK */
        [1304] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd4, .offset_bits = 2, .extra_bits = 0},
        /* AID_REG_ID_ISP_FE_FAULTS_MASK_IRQ_RO_CDMA_AXI_RDATA_ERROR_VALIDCHK */
        [1305] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x01cd4, .offset_bits = 3, .extra_bits = 0},
        /* AID_REG_ID_ISP_SCALER_RAW_ENABLE_FLOW_CONTROL */
        [1306] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0e278, .offset_bits = 0, .extra_bits = 0},
        /* AID_REG_ID_ISP_FRAME_CHECK_ISP_FIELD_MODE */
        [1307] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0eb00, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FRAME_CHECK_ISP_CROP_FIELD_MODE */
        [1308] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0eb20, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FRAME_CHECK_ISP_OUT_1_FIELD_MODE */
        [1309] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0eb40, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FRAME_CHECK_ISP_OUT_2_FIELD_MODE */
        [1310] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0eb60, .offset_bits = 1, .extra_bits = 0},
        /* AID_REG_ID_ISP_FRAME_CHECK_ISP_OUT_3_FIELD_MODE */
        [1311] = {.mode = AID_REG_PERM_RW, .offset_bytes = 0x0eb80, .offset_bits = 1, .extra_bits = 0},
    };

    const uint32_t index = aid_reg_id_get_index( id );
    const bool valid = ( aid_check_reg_id( id ) == AID_SUCCESS ) ? true : false;
    return ( valid && !aid_reg_id_is_array( id ) ) ? &isp_arr_lut[index] : NULL;
}
aid_reg_arr_info_t const *aid_reg_io_get_reg_array( aid_reg_id_t const id )
{
    static const aid_reg_arr_info_t isp_reg_arr_lut[AID_REG_ARRAY_ID_MAX] = {
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_MODE */
        [0] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00430,
                        .offset_bits = 0,
                        .extra_bits = 3,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_EVENT */
        [1] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00450,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_DELAY */
        [2] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00460,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_VALID */
        [3] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x004a0,
                        .offset_bits = 0,
                        .extra_bits = 0,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_BASE */
        [4] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x004c0,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_SIZE */
        [5] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00500,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_READ_UNITS */
        [6] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00540,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS */
        [7] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00580,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_INPUTS */
        [8] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x005c0,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 4,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1 */
        [9] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00600,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 4,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2 */
        [10] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00640,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 4,
                .rows = 16,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_MODE */
        [11] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00680,
                        .offset_bits = 0,
                        .extra_bits = 1,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_MSB_ALIGN */
        [12] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00684,
                        .offset_bits = 0,
                        .extra_bits = 0,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_DATA_WIDTH */
        [13] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x0068c,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_STAT_VALID */
        [14] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x00690,
                        .offset_bits = 0,
                        .extra_bits = 0,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_STAT_BASE */
        [15] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x006a0,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_STAT_SIZE */
        [16] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x006b0,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_STAT_READ_UNITS */
        [17] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x006c0,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 4,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_WRITE_BUFFER1 */
        [18] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x006d0,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_MCFE_INPUT_WRITE_BUFFER2 */
        [19] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x006d4,
                        .offset_bits = 0,
                        .extra_bits = 7,
                    },
                .stride_bytes = 1,
                .cols = 1,
                .rows = 4,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_BUFFER_VALID */
        [20] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 0,
                        .extra_bits = 0,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_DATA_WIDTH */
        [21] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 8,
                        .extra_bits = 7,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_MSB_ALIGN */
        [22] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 16,
                        .extra_bits = 0,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_POOL_FLAG */
        [23] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 17,
                        .extra_bits = 0,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_CLONE_FLAG */
        [24] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 18,
                        .extra_bits = 0,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_INFINITE_FLAG */
        [25] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 19,
                        .extra_bits = 0,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG */
        [26] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01000,
                        .offset_bits = 20,
                        .extra_bits = 0,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_BASE_ADDRESS */
        [27] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01004,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_LINE_OFFSET */
        [28] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01008,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH */
        [29] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x0100c,
                        .offset_bits = 0,
                        .extra_bits = 12,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT */
        [30] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01010,
                        .offset_bits = 0,
                        .extra_bits = 12,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO */
        [31] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01014,
                        .offset_bits = 0,
                        .extra_bits = 12,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_STATUS */
        [32] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_RW,
                        .offset_bytes = 0x01018,
                        .offset_bits = 0,
                        .extra_bits = 3,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
        /* AID_REG_ID_ARRAY_ISP_FE_OUT_BUFFERS_BUFFER_CRC */
        [33] =
            {
                .reg =
                    {
                        .mode = AID_REG_PERM_R,
                        .offset_bytes = 0x0101c,
                        .offset_bits = 0,
                        .extra_bits = 31,
                    },
                .stride_bytes = 32,
                .cols = 1,
                .rows = 64,
            },
    };

    const uint32_t index = aid_reg_id_get_index( id );
    const bool valid = ( aid_check_reg_id( id ) == AID_SUCCESS ) ? true : false;
    return ( valid && aid_reg_id_is_array( id ) ) ? &isp_reg_arr_lut[index] : NULL;
}
aid_error_t aid_reg_io_array_to_reg( aid_reg_arr_info_t const *array, aid_reg_info_t *reg_out, uint32_t row,
                                     uint32_t col )
{
    aid_error_t res;

    if ( array == NULL ) {
        res = AID_ERR_INVALID_PARAMETER;
    } else if ( reg_out == NULL ) {
        res = AID_ERR_INVALID_PARAMETER;
    } else if ( array->rows == 0u ) {
        /* Array cannot have no rows. */
        res = AID_ERR_INVALID_PARAMETER;
    } else if ( row >= array->rows ) {
        res = AID_ERR_INVALID_PARAMETER;
    } else {
        res = AID_SUCCESS;
    }

    if ( ( res == AID_SUCCESS ) && ( array->cols > 1u ) ) {
        /* Only check columns for 2D arrays */
        if ( col >= array->cols ) {
            res = AID_ERR_INVALID_PARAMETER;
        }
    }

    if ( res == AID_SUCCESS ) {
        /* Since the arrays may not be contiguous in memory stride_bytes is used to calculate the index to the array
    location requested.  */
        const uint32_t total_byte_offset = calculate_byte_offset( array, row, col );

        /* The lowest 2 bits are masked to align on the 4byte boundary. We then take those lower 3 bytes and convert
         * them to bits to get the correct bit field start offset. */
        *reg_out = ( aid_reg_info_t ){
            .mode = array->reg.mode,
            .offset_bytes = total_byte_offset & 0xFFFFFFFCU,
            .offset_bits = array->reg.offset_bits + ( ( total_byte_offset & 0x3U ) << 3U ),
            .extra_bits = array->reg.extra_bits,
        };
    }
    return res;
}
