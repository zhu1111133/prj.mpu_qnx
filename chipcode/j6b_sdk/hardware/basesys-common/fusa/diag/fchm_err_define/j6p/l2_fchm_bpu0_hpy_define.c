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
struct errcode_struct l2_fchm_errcode_info_bpu0_hpy[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, NA, fusa_ctrl_rsv_rw*/
    {   3U,   3U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_timer64_fusa_err_dcls*/
    {   4U,   4U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_timer64_fusa_err_dcls*/
    {   6U,   6U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_apm_ecc2*/
    {   7U,   7U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_apm_ecc1*/
    {   8U,   8U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_apm_dcls*/
    {   9U,   9U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_apm_prty*/
    {  10U,  10U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_spu_ecc2*/
    {  11U,  11U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_spu_ecc1*/
    {  12U,  12U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_spu_dcls*/
    {  13U,  13U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_spu_prty*/
    {  14U,  14U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_spinlock_dcls*/
    {  15U,  15U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_spinlock_prty*/
    {  16U,  16U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_cfg_prty*/
    {  17U,  17U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[0]*/
    {  18U,  18U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[1]*/
    {  19U,  19U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[2]*/
    {  20U,  20U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[3]*/
    {  21U,  21U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[4]*/
    {  22U,  22U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[5]*/
    {  23U,  23U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[6]*/
    {  24U,  24U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_spu_stl_fusaerr[7]*/
    {  25U,  25U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[0]*/
    {  26U,  26U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[1]*/
    {  27U,  27U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[2]*/
    {  28U,  28U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[3]*/
    {  29U,  29U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[4]*/
    {  30U,  30U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[5]*/
    {  31U,  31U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[6]*/
    {  32U,  32U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_apm_stl_fusaerr[7]*/
    {  33U,  33U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_protocol[0]*/
    {  34U,  34U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_protocol[1]*/
    {  35U,  35U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_protocol[2]*/
    {  36U,  36U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_protocol[3]*/
    {  37U,  37U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_ready[0]*/
    {  38U,  38U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_ready[1]*/
    {  39U,  39U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_ready[2]*/
    {  40U,  40U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_ready[3]*/
    {  41U,  41U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatother[0]*/
    {  42U,  42U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatother[1]*/
    {  43U,  43U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatother[2]*/
    {  44U,  44U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatother[3]*/
    {  45U,  45U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatdata[0]*/
    {  46U,  46U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatdata[1]*/
    {  47U,  47U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatdata[2]*/
    {  48U,  48U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_fatdata[3]*/
    {  49U,  49U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_cordata[0]*/
    {  50U,  50U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_cordata[1]*/
    {  51U,  51U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_cordata[2]*/
    {  52U,  52U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_spu_fusa_err_cordata[3]*/
    {  53U,  53U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_wm0_prty*/
    {  54U,  54U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_rm0_ecc2*/
    {  55U,  55U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_rm0_ecc1*/
    {  56U,  56U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_rm0_prty*/
    {  57U,  57U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_b2s_dcls*/
    {  58U,  58U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_x2p64_dcls*/
    {  59U,  59U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_x2p32_dcls*/
    {  60U,  60U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_protocol*/
    {  61U,  61U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_ready*/
    {  62U,  62U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_fatother*/
    {  63U,  63U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_fatdata*/
    {  64U,  64U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_cordata*/
    {  65U,  65U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_protocol*/
    {  66U,  66U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_ready*/
    {  67U,  67U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_fatother*/
    {  68U,  68U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_fatdata*/
    {  69U,  69U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_cordata*/
    {  70U,  70U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_protocol*/
    {  71U,  71U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_ready*/
    {  72U,  72U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_fatother*/
    {  73U,  73U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_fatdata*/
    {  74U,  74U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_cordata*/
    {  75U,  75U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_protocol*/
    {  76U,  76U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_ready*/
    {  77U,  77U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_fatother*/
    {  78U,  78U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_fatdata*/
    {  79U,  79U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_cordata*/
    {  80U,  80U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_protocol*/
    {  81U,  81U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_ready*/
    {  82U,  82U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_fatother*/
    {  83U,  83U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_fatdata*/
    {  84U,  84U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_cordata*/
    {  85U,  85U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_wm0_awaddr_routing*/
    {  86U,  86U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_rm0_araddr_routing*/
    {  87U,  87U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_awaddr_routing*/
    {  88U,  88U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_awaddr_routing*/
    {  89U,  89U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_awaddr_routing*/
    {  90U,  90U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_awaddr_routing*/
    {  91U,  91U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_awaddr_routing*/
    {  92U,  92U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s5_araddr_routing*/
    {  93U,  93U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s4_araddr_routing*/
    {  94U,  94U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s3_araddr_routing*/
    {  95U,  95U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s2_araddr_routing*/
    {  96U,  96U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_fusa_err_s1_araddr_routing*/
    {  97U,  97U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, sysreg_fusa_err_cfg_prty*/
    {  98U,  98U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, sysctrl_fusa_err_cfg_prty*/
    {  99U,  99U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, ipc_fusa_err_dcls*/
    { 100U, 100U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, sysreg_except_top_fusa_err_cfg_parity*/
    { 127U, 127U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_exception[4]*/
    { 128U, 128U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_exception[5]*/
    { 129U, 129U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_exception[6]*/
    { 130U, 130U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, apm_exception[7]*/
    { 131U, 131U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[0]*/
    { 132U, 132U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[1]*/
    { 133U, 133U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[2]*/
    { 134U, 134U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[3]*/
    { 135U, 135U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[4]*/
    { 136U, 136U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[5]*/
    { 137U, 137U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[6]*/
    { 138U, 138U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[7]*/
    { 139U, 139U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[8]*/
    { 140U, 140U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[9]*/
    { 141U, 141U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[10]*/
    { 142U, 142U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[11]*/
    { 143U, 143U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[12]*/
    { 144U, 144U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[13]*/
    { 145U, 145U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[14]*/
    { 146U, 146U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[15]*/
    { 147U, 147U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[16]*/
    { 148U, 148U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[17]*/
    { 149U, 149U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[18]*/
    { 150U, 150U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[19]*/
    { 151U, 151U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[20]*/
    { 152U, 152U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[21]*/
    { 153U, 153U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[22]*/
    { 154U, 154U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[23]*/
    { 155U, 155U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[24]*/
    { 156U, 156U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[25]*/
    { 157U, 157U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[26]*/
    { 158U, 158U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[27]*/
    { 159U, 159U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[28]*/
    { 160U, 160U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[29]*/
    { 161U, 161U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_bpu_sysreg, topnoc_exception[30]*/
    { 163U, 163U,        (uint16_t)ModuleId_Bpu0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_bpu0_hpy_index = 134U;


/* Autogen:Define_Fault_Index  */
