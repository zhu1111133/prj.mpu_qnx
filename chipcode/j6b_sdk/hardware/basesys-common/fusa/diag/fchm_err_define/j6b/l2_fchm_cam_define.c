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
    {   7U,   7U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mission_int*/
    {   8U,   8U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_csi2_diag_interrupt*/
    {   9U,   9U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[0]*/
    {  10U,  10U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[1]*/
    {  11U,  11U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[2]*/
    {  12U,  12U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[3]*/
    {  13U,  13U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[4]*/
    {  14U,  14U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[5]*/
    {  15U,  15U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[6]*/
    {  16U,  16U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, mipi_tx0_diag_  - faults[7]*/
    {  18U,  18U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_dpi2idi_lockstep_err*/
    {  19U,  19U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_idi_mem_addr_odd_parity*/
    {  21U,  21U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_idi_mem_addr__evn_parity*/
    {  23U,  23U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_tx_wrap_0, reg_mipi_tx0_csi2_apb_out_parity*/
    {  28U,  28U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_frm_id_int_ap_regparity_err*/
    {  29U,  29U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, reg_mipi_tx0_vc_filter_regparity_err*/
    {  31U,  31U,  (uint16_t)ModuleId_Mipitxcsi0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_reg, mipi_tx0_dpi2idi_dpiparity_err*/
    {  32U,  32U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_repeate_frame_err*/
    {  33U,  33U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_fusadcls_yuv_conversion_err*/
    {  34U,  34U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_mission_int*/
    {  35U,  35U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_fusadcls_dither_yuv_err*/
    {  36U,  36U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_lbuf_compare_result*/
    {  37U,  37U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_fusadcls_fifo_ctrl_err*/
    {  38U,  38U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_fusadcls_datapack_err*/
    {  39U,  39U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_time_err*/
    {  40U,  40U,        (uint16_t)ModuleId_Idu0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_de, idu0_dma_compare_result*/
    {  51U,  51U,        (uint16_t)ModuleId_Gdc0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_gdc0, fusa_bus_gdc0[0]*/
    {  52U,  52U,        (uint16_t)ModuleId_Gdc0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_gdc0, fusa_bus_gdc0[1]*/
    {  53U,  53U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[0]*/
    {  54U,  54U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[1]*/
    {  55U,  55U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[2]*/
    {  56U,  56U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[3]*/
    {  57U,  57U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[4]*/
    {  58U,  58U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[5]*/
    {  62U,  62U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[9]*/
    {  63U,  63U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[10]*/
    {  64U,  64U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[11]*/
    {  65U,  65U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[12]*/
    {  68U,  68U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[15]*/
    {  69U,  69U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[16]*/
    {  70U,  70U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[17]*/
    {  71U,  71U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[18]*/
    {  73U,  73U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[20]*/
    {  75U,  75U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[22]*/
    {  76U,  76U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[23]*/
    {  77U,  77U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[24]*/
    {  78U,  78U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[25]*/
    {  79U,  79U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[26]*/
    {  80U,  80U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[27]*/
    {  81U,  81U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[28]*/
    {  82U,  82U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[29]*/
    {  83U,  83U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[30]*/
    {  84U,  84U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[31]*/
    {  86U,  86U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[1]*/
    {  87U,  87U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[2]*/
    {  88U,  88U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[3]*/
    {  89U,  89U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[4]*/
    {  90U,  90U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 7,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[5]*/
    {  91U,  91U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[6]*/
    {  92U,  92U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[7]*/
    {  93U,  93U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[8]*/
    {  94U,  94U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[9]*/
    {  95U,  95U,     (uint16_t)ModuleId_Mipirx4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[10]*/
    {  96U,  96U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[11]*/
    {  97U,  97U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[12]*/
    {  98U,  98U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[13]*/
    {  99U,  99U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[14]*/
    { 100U, 100U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[15]*/
    { 101U, 101U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[16]*/
    { 102U, 102U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[17]*/
    { 119U, 119U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[0]*/
    { 120U, 120U,    (uint16_t)ModuleId_Pyramid4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[1]*/
    { 121U, 121U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[2]*/
    { 122U, 122U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[3]*/
    { 123U, 123U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[4]*/
    { 124U, 124U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[5]*/
    { 125U, 125U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[6]*/
    { 126U, 126U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[7]*/
    { 127U, 127U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[8]*/
    { 128U, 128U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[9]*/
    { 129U, 129U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[10]*/
    { 130U, 130U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[11]*/
    { 131U, 131U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[12]*/
    { 144U, 144U,       (uint16_t)ModuleId_Lpwm0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap, err_fusadcls_lpwm_core_wrap[0]*/
    { 145U, 145U,       (uint16_t)ModuleId_Lpwm0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_lpwm_wrap,  err_fusadcls_lpwm_apb_if[0]*/
    { 157U, 157U,    (uint16_t)ModuleId_Litemmu2,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cam_lite_mmu_wrap, lock_step_interrupt_err*/
    { 158U, 158U,    (uint16_t)ModuleId_Litemmu2,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cam_lite_mmu_wrap, mission_int*/
    { 162U, 162U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_cam_index = 89U;


/* Autogen:Define_Fault_Index  */
