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
struct errcode_struct l2_fchm_errcode_info_mp2_sys[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, , fusa_ctrl_rsv_wr[1]*/
    {   5U,   5U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cluster_mp2, CLUSTERIFPFAULTR[9:0]*/
    {   8U,   8U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cluster_mp2, CLUSTERIFPFAULTR[9:0]*/
    {   9U,   9U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cluster_mp2, CLUSTERIFPFAULTR[9:0]*/
    {  11U,  11U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cluster_mp2, CLUSTERIFPFAULTR[9:0]*/
    {  12U,  12U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cluster_mp2, CLUSTERIFPFAULTR[9:0]*/
    {  15U,  15U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERIFPFAULTP[9:0]*/
    {  18U,  18U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERIFPFAULTP[9:0]*/
    {  19U,  19U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERIFPFAULTP[9:0]*/
    {  21U,  21U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERIFPFAULTP[9:0]*/
    {  22U,  22U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERIFPFAULTP[9:0]*/
    {  23U,  23U,     (uint16_t)ModuleId_A78ae17, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERRCECP0R_pulse*/
    {  24U,  24U,     (uint16_t)ModuleId_A78ae16, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERRCECP0P_pulse*/
    {  25U,  25U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  26U,  26U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  27U,  27U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  28U,  28U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  29U,  29U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  30U,  30U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  31U,  31U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  32U,  32U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  33U,  33U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  34U,  34U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  35U,  35U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  36U,  36U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  37U,  37U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  38U,  38U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  39U,  39U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  40U,  40U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  41U,  41U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  42U,  42U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  43U,  43U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  44U,  44U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTR[21:2]*/
    {  45U,  45U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  46U,  46U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  47U,  47U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  48U,  48U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  49U,  49U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  50U,  50U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  51U,  51U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  52U,  52U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  53U,  53U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  54U,  54U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  55U,  55U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  56U,  56U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  57U,  57U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  58U,  58U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  59U,  59U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  60U,  60U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  61U,  61U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  62U,  62U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  63U,  63U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  64U,  64U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  65U,  65U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  66U,  66U,      (uint16_t)ModuleId_Dsuae4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , CLUSTERDCLSFAULTP[21:0]*/
    {  83U,  83U,     (uint16_t)ModuleId_A78ae17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERROFCP0R_vld*/
    {  84U,  84U,     (uint16_t)ModuleId_A78ae16,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERROFCP0P_vld*/
    {  89U,  89U,     (uint16_t)ModuleId_A78ae17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERRDECP0R_vld*/
    {  90U,  90U,     (uint16_t)ModuleId_A78ae16,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERRDECP0P_vld*/
    {  91U,  91U,     (uint16_t)ModuleId_A78ae17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERRUECP0R_vld*/
    {  92U,  92U,     (uint16_t)ModuleId_A78ae16,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , COREERRUECP0P_vld*/
    { 118U, 118U,       (uint16_t)ModuleId_Wwdt5,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, wwdt_g[0]_u_wwdt, wdt_sys_rst_n[0]*/
    { 119U, 119U,       (uint16_t)ModuleId_Wwdt6,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, wwdt_g[1]_u_wwdt, wdt_sys_rst_n[1]*/
    { 641U, 641U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, N.A., */
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_mp2_sys_index = 64U;


/* Autogen:Define_Fault_Index  */
