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
struct errcode_struct l2_fchm_errcode_info_cpe[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, RSV, ex_err_in[1]*/
    {   4U,   4U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, ipi0_crc_line_err*/
    {   5U,   5U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, ipi1_crc_line_err*/
    {   6U,   6U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 7,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[0]*/
    {   7U,   7U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[1]*/
    {   8U,   8U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[2]*/
    {   9U,   9U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[3]*/
    {  10U,  10U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[4]*/
    {  11U,  11U,     (uint16_t)ModuleId_Mipirx0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[5]*/
    {  12U,  12U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[6]*/
    {  13U,  13U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[7]*/
    {  14U,  14U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[8]*/
    {  15U,  15U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[9]*/
    {  16U,  16U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[10]*/
    {  17U,  17U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[11]*/
    {  18U,  18U,     (uint16_t)ModuleId_Mipirx0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap, diag_  - faults[12]*/
    {  19U,  19U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_mission_int*/
    {  20U,  20U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_mission_int*/
    {  21U,  21U,        (uint16_t)ModuleId_Cim0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, isp_roi_mission_int*/
    {  22U,  22U,        (uint16_t)ModuleId_Cim0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, roi_mission_int*/
    {  23U,  23U,        (uint16_t)ModuleId_Cim0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, emb_mission_int*/
    {  34U,  34U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, emb_dcls_mission_int*/
    {  35U,  35U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, isp_roi_dcls_mission_int*/
    {  36U,  36U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, roi_dcls_mission_int*/
    {  37U,  37U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, raws_mem_crc_mission_int*/
    {  39U,  39U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, ipi_mem_crc_mission_int*/
    {  41U,  41U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_timestamp_parity_mission_int*/
    {  42U,  42U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_data_stuck_mission_int*/
    {  43U,  43U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_regparity_mission_int*/
    {  44U,  44U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_input_parity_mission_int*/
    {  45U,  45U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_herr_mission_int*/
    {  46U,  46U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_ipi_werr_mission_int*/
    {  47U,  47U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, cim_fifo_dma_0_mission_int*/
    {  49U,  49U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, yuv422to420_mem_crc_mission_int*/
    {  50U,  50U,        (uint16_t)ModuleId_Cim0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap, yuv422to420_mission_int*/
    {  51U,  51U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[0]*/
    {  52U,  52U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[1]*/
    {  53U,  53U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[2]*/
    {  54U,  54U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[3]*/
    {  55U,  55U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[4]*/
    {  56U,  56U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[5]*/
    {  57U,  57U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[6]*/
    {  58U,  58U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[7]*/
    {  59U,  59U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[8]*/
    {  60U,  60U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[9]*/
    {  61U,  61U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[10]*/
    {  62U,  62U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[11]*/
    {  63U,  63U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[12]*/
    {  64U,  64U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[13]*/
    {  65U,  65U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[14]*/
    {  66U,  66U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[15]*/
    {  67U,  67U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[16]*/
    {  68U,  68U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[17]*/
    {  69U,  69U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[18]*/
    {  70U,  70U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[19]*/
    {  71U,  71U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[20]*/
    {  72U,  72U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[21]*/
    {  73U,  73U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[22]*/
    {  74U,  74U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[23]*/
    {  75U,  75U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[24]*/
    {  76U,  76U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[25]*/
    {  77U,  77U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[26]*/
    {  78U,  78U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[27]*/
    {  79U,  79U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_wrap_fusa_bus[28]*/
    {  80U,  80U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_  - fault*/
    {  81U,  81U,        (uint16_t)ModuleId_Isp0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_isp_wrap_4096/u_isp_wrap_5696, isp_axi_chk_err*/
    {  82U,  82U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_wdma*/
    {  83U,  83U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_rdma*/
    {  84U,  84U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_lbuf*/
    {  85U,  85U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, latent_int_bl_lbuf*/
    {  86U,  86U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_wdma*/
    {  87U,  87U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_rdma*/
    {  88U,  88U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_lbuf*/
    {  89U,  89U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_bl_lbuf*/
    {  90U,  90U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_crc_dma*/
    {  91U,  91U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_crc_frame*/
    {  92U,  92U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_datain_parity*/
    {  93U,  93U,    (uint16_t)ModuleId_Pyramid0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_reg_parity*/
    {  94U,  94U,    (uint16_t)ModuleId_Pyramid0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pyramid_wrap, mission_int_dual_lock*/
    { 114U, 114U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_cpe_index = 80U;


/* Autogen:Define_Fault_Index  */
