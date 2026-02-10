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
struct errcode_struct l2_fchm_errcode_info_cam[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, u_cam_subsys_reg, ex_err_in[1]*/
    {  11U,  11U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mission_int*/
    {  15U,  15U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_csi2_diag_interrupt
*/
    {  16U,  16U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_dsi_diag_interrupt*/
    {  17U,  17U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[0]*/
    {  18U,  18U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[1]*/
    {  19U,  19U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[2]*/
    {  20U,  20U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[3]*/
    {  21U,  21U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[4]*/
    {  22U,  22U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[5]*/
    {  23U,  23U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[6]*/
    {  24U,  24U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, mipi_tx1_diag_faults[7]*/
    {  33U,  33U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_csi2_diag_interrupt
*/
    {  34U,  34U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_dsi_diag_interrupt*/
    {  35U,  35U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[0]*/
    {  36U,  36U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[1]*/
    {  37U,  37U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[2]*/
    {  38U,  38U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[3]*/
    {  39U,  39U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[4]*/
    {  40U,  40U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[5]*/
    {  41U,  41U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[6]*/
    {  42U,  42U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_faults[7]*/
    {  51U,  51U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_ipi_lockstep_err*/
    {  52U,  52U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_dpi_lockstep_err*/
    {  53U,  53U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_idi_lockstep_err*/
    {  54U,  54U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_rgb2yuv_lockstep_err*/
    {  55U,  55U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_ipi_lockstep_err*/
    {  56U,  56U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_dpi_lockstep_err*/
    {  57U,  57U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_idi_lockstep_err*/
    {  58U,  58U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_rgb2yuv_lockstep_err*/
    {  59U,  59U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_dpiwaddrparity*/
    {  60U,  60U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_dpiraddrparity*/
    {  61U,  61U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_genreadwaddrparity*/
    {  62U,  62U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_genreadraddrparity*/
    {  63U,  63U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_genpldwaddrparity*/
    {  64U,  64U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_genpldraddrparity*/
    {  65U,  65U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_idi_mem_raddr_parity*/
    {  66U,  66U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_ipi_mem_raddr_parity*/
    {  67U,  67U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_idi_mem_waddr_parity*/
    {  68U,  68U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_ipi_mem_waddr_parity*/
    {  69U,  69U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_csi2_apb_out_parity*/
    {  70U,  70U,    (uint16_t)ModuleId_Mipidsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_1, reg_mipi_tx1_dsi_apb_out_parity*/
    {  75U,  75U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_dpiwaddrparity*/
    {  76U,  76U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_dpiraddrparity*/
    {  77U,  77U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_genreadwaddrparity*/
    {  78U,  78U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_genreadraddrparity*/
    {  79U,  79U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_genpldwaddrparity*/
    {  80U,  80U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_genpldraddrparity*/
    {  81U,  81U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_idi_mem_raddr_parity*/
    {  82U,  82U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_ipi_mem_raddr_parity*/
    {  83U,  83U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_idi_mem_waddr_parity*/
    {  84U,  84U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_ipi_mem_waddr_parity*/
    {  85U,  85U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_csi2_apb_out_parity*/
    {  86U,  86U,    (uint16_t)ModuleId_Mipidsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_dsi_apb_out_parity*/
    { 108U, 108U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_frm_id_int_ap_regparity_err*/
    { 109U, 109U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_vc_filter_regparity_err*/
    { 110U, 110U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_frm_id_int_ap_regparity_err*/
    { 111U, 111U,  (uint16_t)ModuleId_Mipitxcsi1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_vc_filter_regparity_err*/
    { 112U, 112U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_rgb2yuv_dpiparity_err*/
    { 113U, 113U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_dpi2ipi_dpiparity_err*/
    { 114U, 114U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_dpi2ipi_ipiparity_err*/
    { 115U, 115U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_rgb2yuv_dpiparity_err*/
    { 116U, 116U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_dpi2ipi_dpiparity_err*/
    { 117U, 117U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx1_dpi2ipi_ipiparity_err*/
    { 118U, 118U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_repeate_frame_err*/
    { 119U, 119U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_mission_int*/
    { 120U, 120U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_confilict_err*/
    { 121U, 121U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_test_pattern_compare_result*/
    { 122U, 122U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_upscale_mission_err*/
    { 123U, 123U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_upscale_laten_err*/
    { 124U, 124U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_clut_mission_err*/
    { 125U, 125U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_clut_laten_err*/
    { 126U, 126U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_lbuf_compare_result*/
    { 127U, 127U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_fusadcls_fifo_ctrl_err*/
    { 128U, 128U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_fusadcls_datapack_err*/
    { 129U, 129U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_time_err*/
    { 130U, 130U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_dma_compare_result*/
    { 131U, 131U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_dcls_mux_ctrl_err*/
    { 132U, 132U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_repeate_frame_err*/
    { 133U, 133U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_mission_int*/
    { 134U, 134U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_confilict_err*/
    { 135U, 135U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_test_pattern_compare_result*/
    { 136U, 136U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_upscale_mission_err*/
    { 137U, 137U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_upscale_laten_err*/
    { 138U, 138U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_clut_mission_err*/
    { 139U, 139U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_clut_laten_err*/
    { 140U, 140U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_lbuf_compare_result*/
    { 141U, 141U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_fusadcls_fifo_ctrl_err*/
    { 142U, 142U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_fusadcls_datapack_err*/
    { 143U, 143U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_time_err*/
    { 144U, 144U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_dma_compare_result*/
    { 145U, 145U,        (uint16_t)ModuleId_Idu1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu1_dcls_mux_ctrl_err*/
    { 159U, 159U,       (uint16_t)ModuleId_Lpwm0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap, err_fusadcls_lpwm_core_wrap[0]*/
    { 160U, 160U,       (uint16_t)ModuleId_Lpwm1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap, err_fusadcls_lpwm_core_wrap[1]*/
    { 161U, 161U,       (uint16_t)ModuleId_Lpwm2,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap, err_fusadcls_lpwm_core_wrap[2]*/
    { 162U, 162U,       (uint16_t)ModuleId_Lpwm3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap, err_fusadcls_lpwm_core_wrap[3]*/
    { 163U, 163U,       (uint16_t)ModuleId_Lpwm0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap,  err_fusadcls_lpwm_apb_if[0]*/
    { 164U, 164U,       (uint16_t)ModuleId_Lpwm1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap,  err_fusadcls_lpwm_apb_if[1]*/
    { 165U, 165U,       (uint16_t)ModuleId_Lpwm2,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap,  err_fusadcls_lpwm_apb_if[2]*/
    { 166U, 166U,       (uint16_t)ModuleId_Lpwm3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap,  err_fusadcls_lpwm_apb_if[3]*/
    { 179U, 179U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx0_cdphy, parity_error*/
    { 180U, 180U,     (uint16_t)ModuleId_Mipirx1, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx1_cdphy, parity_error*/
    { 181U, 181U,     (uint16_t)ModuleId_Mipirx2, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx2_cdphy, parity_error*/
    { 182U, 182U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx3_cdphy, parity_error*/
    { 183U, 183U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx4_cdphy, parity_error*/
    { 184U, 184U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx5_cdphy, parity_error*/
    { 208U, 208U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*TBD*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_cam_index = 107U;


/* Autogen:Define_Fault_Index  */
