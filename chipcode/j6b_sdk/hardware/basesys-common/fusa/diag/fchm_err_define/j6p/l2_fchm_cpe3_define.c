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
struct errcode_struct l2_fchm_errcode_info_cpe3[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, N.A., ex_err_in[1]*/
    {   4U,   4U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, ipi0_crc_line_err*/
    {   5U,   5U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, ipi1_crc_line_err*/
    {   6U,   6U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, ipi2_crc_line_err*/
    {   7U,   7U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, ipi3_crc_line_err*/
    {   8U,   8U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 7,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[0]*/
    {   9U,   9U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[1]*/
    {  10U,  10U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[2]*/
    {  11U,  11U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[3]*/
    {  12U,  12U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[4]*/
    {  13U,  13U,     (uint16_t)ModuleId_Mipirx3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[5]*/
    {  14U,  14U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[6]*/
    {  15U,  15U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[7]*/
    {  16U,  16U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[8]*/
    {  17U,  17U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[9]*/
    {  18U,  18U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[10]*/
    {  19U,  19U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[11]*/
    {  20U,  20U,     (uint16_t)ModuleId_Mipirx3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_faults[12]*/
    {  21U,  21U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_mission_int*/
    {  22U,  22U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_mission_int*/
    {  23U,  23U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, isp_roi_mission_int*/
    {  24U,  24U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, roi_mission_int*/
    {  25U,  25U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, emb_mission_int*/
    {  26U,  26U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, dec_mission_int*/
    {  27U,  27U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, dpc_mission_int*/
    {  28U,  28U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, rgbir_mission_int*/
    {  29U,  29U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, raws_mission_int*/
    {  30U,  30U,        (uint16_t)ModuleId_Cim3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cpd_mission_int*/
    {  31U,  31U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cpd_dcls_mission_int*/
    {  32U,  32U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, dec_dcls_mission_int*/
    {  33U,  33U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, raws_dcls_mission_int*/
    {  34U,  34U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, rgbir_dcls_mission_int*/
    {  35U,  35U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, dpc_dcls_mission_int*/
    {  36U,  36U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, emb_dcls_mission_int*/
    {  37U,  37U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, isp_roi_dcls_mission_int*/
    {  38U,  38U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, roi_dcls_mission_int*/
    {  39U,  39U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, raws_mem_crc_mission_int*/
    {  40U,  40U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, rgbir_mem_crc_mission_int*/
    {  41U,  41U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, ipi_mem_crc_mission_int*/
    {  42U,  42U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, dpc_mem_crc_mission_int*/
    {  43U,  43U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_timestamp_parity_mission_int*/
    {  44U,  44U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap, cim_ipi_data_stuck_mission_int*/
    {  45U,  45U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap, cim_ipi_regparity_mission_int*/
    {  46U,  46U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_input_parity_mission_int*/
    {  47U,  47U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap, cim_ipi_herr_mission_int*/
    {  48U,  48U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap, cim_ipi_werr_mission_int*/
    {  49U,  49U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_fifo_dma_0_mission_int*/
    {  50U,  50U,        (uint16_t)ModuleId_Cim3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_fifo_dma_1_mission_int*/
    {  51U,  51U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[1:0]*/
    {  52U,  52U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[2]*/
    {  53U,  53U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[3]*/
    {  54U,  54U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[5:4]*/
    {  55U,  55U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[35:6]*/
    {  56U,  56U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[43:36]*/
    {  57U,  57U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[51:44]*/
    {  58U,  58U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[55:52]*/
    {  59U,  59U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[59:56]*/
    {  60U,  60U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[66]*/
    {  61U,  61U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[76:67]*/
    {  62U,  62U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[103:77]*/
    {  63U,  63U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[105:104]*/
    {  64U,  64U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, latent_err_pulse[108:106]*/
    {  65U,  65U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[1:0]*/
    {  66U,  66U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[2]*/
    {  67U,  67U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[3]*/
    {  68U,  68U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[5:4]*/
    {  69U,  69U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[35:6]*/
    {  70U,  70U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[43:36]*/
    {  71U,  71U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[51:44]*/
    {  72U,  72U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[55:52]*/
    {  73U,  73U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[65:56]*/
    {  74U,  74U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[66]*/
    {  75U,  75U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[76:67]*/
    {  76U,  76U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[103:77]*/
    {  77U,  77U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[105:104]*/
    {  78U,  78U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, mission_err_pulse[108:106]*/
    {  79U,  79U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_fault*/
    {  80U,  80U,        (uint16_t)ModuleId_Isp3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wim_axis_chk_err*/
    {  81U,  81U,        (uint16_t)ModuleId_Ynr3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[0]*/
    {  82U,  82U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[1]*/
    {  83U,  83U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[2]*/
    {  84U,  84U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[3]*/
    {  85U,  85U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[4]*/
    {  86U,  86U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[5]*/
    {  87U,  87U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[6]*/
    {  88U,  88U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[7]*/
    {  89U,  89U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[8]*/
    {  90U,  90U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[9]*/
    {  91U,  91U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[10]*/
    {  92U,  92U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[11]*/
    {  93U,  93U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[12]*/
    {  94U,  94U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[13]*/
    {  95U,  95U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[14]*/
    {  96U,  96U,        (uint16_t)ModuleId_Ynr3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_ynr_top, intr_o_fusa_int[15]*/
    {  97U,  97U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_wdma*/
    {  98U,  98U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_rdma*/
    {  99U,  99U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_lbuf*/
    { 100U, 100U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_bl_lbuf*/
    { 101U, 101U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_wdma*/
    { 102U, 102U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_rdma*/
    { 103U, 103U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_lbuf*/
    { 104U, 104U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_bl_lbuf*/
    { 105U, 105U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_crc_dma*/
    { 106U, 106U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_pyramid_wrap, mission_int_crc_frame*/
    { 107U, 107U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_datain_parity*/
    { 108U, 108U,    (uint16_t)ModuleId_Pyramid3,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_reg_parity*/
    { 109U, 109U,    (uint16_t)ModuleId_Pyramid3, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_dual_lock*/
    { 167U, 167U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_cpe3_index = 108U;


/* Autogen:Define_Fault_Index  */
