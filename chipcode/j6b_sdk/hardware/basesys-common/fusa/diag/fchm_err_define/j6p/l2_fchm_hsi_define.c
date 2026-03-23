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
struct errcode_struct l2_fchm_errcode_info_hsi[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, NA, fusa_ctrl_rsv_wr[1]*/
    {  11U,  11U,       (uint16_t)ModuleId_Pcie0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pciectrl_x4_pcie_iip_device, cfg_safety_corr */
    {  12U,  12U,       (uint16_t)ModuleId_Pcie0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , cfg_safety_uncorr*/
    {  30U,  30U,       (uint16_t)ModuleId_Pcie0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , ptm_req_response_timeout_src_pulse*/
    {  47U,  47U,       (uint16_t)ModuleId_Pcie0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , mission_int */
    {  57U,  57U,       (uint16_t)ModuleId_Pcie1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pciectrl_x2_pcie_iip_device, cfg_safety_corr */
    {  58U,  58U,       (uint16_t)ModuleId_Pcie1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , cfg_safety_uncorr*/
    {  76U,  76U,       (uint16_t)ModuleId_Pcie1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , ptm_req_response_timeout_src_pulse*/
    {  93U,  93U,       (uint16_t)ModuleId_Pcie1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , mission_int */
    { 103U, 103U,       (uint16_t)ModuleId_Gmac1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_u_eth_gmacx2, sbd_sfty_ce_intr_o*/
    { 104U, 104U,       (uint16_t)ModuleId_Gmac1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ue_intr_o*/
    { 105U, 105U,       (uint16_t)ModuleId_Gmac2, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ce_intr_o*/
    { 106U, 106U,       (uint16_t)ModuleId_Gmac2, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ue_intr_o*/
    { 119U, 119U,       (uint16_t)ModuleId_Xpcs3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, u_SGMII_DWC_xpcs, sfty_ue_intr*/
    { 120U, 120U,       (uint16_t)ModuleId_Xpcs4, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, , sfty_ue_intr*/
    { 121U, 121U,       (uint16_t)ModuleId_Xpcs5, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, , sfty_ue_intr*/
    { 122U, 122U,       (uint16_t)ModuleId_Xpcs2, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, , sfty_ue_intr*/
    { 123U, 123U,       (uint16_t)ModuleId_Xpcs0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, , sfty_ue_intr*/
    { 124U, 124U,       (uint16_t)ModuleId_Xpcs1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*HW, , sfty_ue_intr*/
    { 125U, 125U,       (uint16_t)ModuleId_Gmac3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_eth_mac_top_pwr_wrap, sbd_sfty_ce_intr_o*/
    { 126U, 126U,       (uint16_t)ModuleId_Gmac3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ue_intr_o*/
    { 129U, 129U,      (uint16_t)ModuleId_Xgmac0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ce_intr_o*/
    { 130U, 130U,      (uint16_t)ModuleId_Xgmac0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ue_intr_o*/
    { 131U, 131U,      (uint16_t)ModuleId_Xgmac1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ce_intr_o*/
    { 132U, 132U,      (uint16_t)ModuleId_Xgmac1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, , sbd_sfty_ue_intr_o*/
    { 319U, 319U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_hsi_index = 26U;


/* Autogen:Define_Fault_Index  */
