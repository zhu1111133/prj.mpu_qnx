/*
 * Horizon Robotics
 *
 *  Copyright (C) 2023 Horizon Robotics Inc.
 *  All rights reserved.
 *  Author: zhe01.zhang<zhe01.zhang@horizon.auto>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 */
#include "../diag_fchm_error_define.h"
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_04
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS], ## violation reason SYSSW_V_9.3_01
//coverity[misra_c_2012_rule_9_4_violation:SUPPRESS], ## violation reason SYSSW_V_9.4_01
struct errcode_struct l2_fchm_errcode_info_media_bot[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, u_sys_reg, fusa_ctrl_rsv_wr[1]*/
    { 209U, 209U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_l2dma_scheduler_top, wrc_err*/
    { 210U, 210U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , crc_mismatch_err*/
    { 211U, 211U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , mission_int*/
    { 212U, 212U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , int_parity_err*/
    { 259U, 259U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_media_bot_index = 6U;


/* Autogen:Define_Fault_Index  */
