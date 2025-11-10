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
struct errcode_struct l2_fchm_errcode_info_l2sram2[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, , fusa_ctrl_rsv_wr[1]*/
    { 133U, 133U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 134U, 134U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 135U, 135U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 136U, 136U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 137U, 137U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 138U, 138U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 139U, 139U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 140U, 140U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 141U, 141U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 142U, 142U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 143U, 143U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 144U, 144U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 145U, 145U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 146U, 146U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 147U, 147U,      (uint16_t)ModuleId_L2dma0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 148U, 148U,      (uint16_t)ModuleId_L2dma0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mem_dma_top_wrap, dma_intr_fusa[15:0]*/
    { 163U, 163U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_l2sram2_index = 18U;


/* Autogen:Define_Fault_Index  */
