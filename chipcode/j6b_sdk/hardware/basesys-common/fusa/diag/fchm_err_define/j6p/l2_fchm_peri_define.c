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
struct errcode_struct l2_fchm_errcode_info_peri[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, u_peri_sys_reg, fusa_ctrl_rsv_wr[1]*/
    {  27U,  27U,       (uint16_t)ModuleId_Emmc0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_emmc_host_chip_wrap_0, sdemmc0_asf_int_nonfatal*/
    {  28U,  28U,       (uint16_t)ModuleId_Emmc0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_emmc_host_chip_wrap_0, sdemmc0_asf_int_fatal*/
    {  40U,  40U,       (uint16_t)ModuleId_Mdma2, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma0, latent_err_ch1*/
    {  42U,  42U,       (uint16_t)ModuleId_Mdma2, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma0, latent_err_ch2*/
    {  44U,  44U,       (uint16_t)ModuleId_Mdma2, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma0, latent_err_ch3*/
    {  46U,  46U,       (uint16_t)ModuleId_Mdma2, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma0, latent_err_ch4*/
    {  49U,  49U,       (uint16_t)ModuleId_Mdma3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma1, latent_err_ch1*/
    {  51U,  51U,       (uint16_t)ModuleId_Mdma3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma1, latent_err_ch2*/
    {  53U,  53U,       (uint16_t)ModuleId_Mdma3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma1, latent_err_ch3*/
    {  55U,  55U,       (uint16_t)ModuleId_Mdma3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mdma1, latent_err_ch4*/
    {  92U,  92U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_peri_index = 12U;


/* Autogen:Define_Fault_Index  */
