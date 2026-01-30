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
struct errcode_struct l2_fchm_errcode_info_cpe_lite[] = {
    {   2U,   2U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*EX, NA, ex_err_in[1]*/
    {   3U,   3U,     (uint16_t)ModuleId_Stitch0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_stitch0_wrapper, fusa_bus_sth0[0]*/
    {   4U,   4U,     (uint16_t)ModuleId_Stitch0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_stitch0_wrapper, fusa_bus_sth0[1]*/
    {   5U,   5U,     (uint16_t)ModuleId_Stitch0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_stitch0_wrapper, fusa_bus_sth0[2]*/
    {   6U,   6U,     (uint16_t)ModuleId_Stitch0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_stitch0_wrapper, fusa_bus_sth0[3]*/
    {   7U,   7U,     (uint16_t)ModuleId_Stitch0,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_stitch0_wrapper, fusa_bus_sth0[4]*/
    {   8U,   8U,     (uint16_t)ModuleId_Stitch0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_stitch0_wrapper, fusa_bus_sth0[5]*/
    {   9U,   9U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[0]*/
    {  10U,  10U,    (uint16_t)ModuleId_Pyramid4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[1]*/
    {  11U,  11U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[2]*/
    {  12U,  12U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[3]*/
    {  13U,  13U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[4]*/
    {  14U,  14U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[5]*/
    {  15U,  15U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_pym0, fusa_bus_pym0[6]*/
    {  16U,  16U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[7]*/
    {  17U,  17U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[8]*/
    {  18U,  18U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[9]*/
    {  19U,  19U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[10]*/
    {  20U,  20U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[11]*/
    {  21U,  21U,    (uint16_t)ModuleId_Pyramid4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_pym0, fusa_bus_pym0[12]*/
    {  22U,  22U,        (uint16_t)ModuleId_Gdc0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_gdc0, fusa_bus_gdc0[0]*/
    {  23U,  23U,        (uint16_t)ModuleId_Gdc0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_gdc0, fusa_bus_gdc0[1]*/
    {  24U,  24U,        (uint16_t)ModuleId_Gdc1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_gdc1, fusa_bus_gdc1[0]*/
    {  25U,  25U,        (uint16_t)ModuleId_Gdc1, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_gdc1, fusa_bus_gdc1[1]*/
    {  26U,  26U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[0]*/
    {  27U,  27U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[1]*/
    {  28U,  28U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[2]*/
    {  29U,  29U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[3]*/
    {  30U,  30U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[4]*/
    {  34U,  34U,        (uint16_t)ModuleId_Cim4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[8]*/
    {  38U,  38U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[12]*/
    {  41U,  41U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[15]*/
    {  42U,  42U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[16]*/
    {  43U,  43U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[17]*/
    {  44U,  44U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[18]*/
    {  46U,  46U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[20]*/
    {  48U,  48U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[22]*/
    {  49U,  49U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[23]*/
    {  50U,  50U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[24]*/
    {  51U,  51U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[25]*/
    {  52U,  52U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[26]*/
    {  53U,  53U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[27]*/
    {  54U,  54U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[28]*/
    {  55U,  55U,        (uint16_t)ModuleId_Cim4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap0, fusa_ bus_cim0[29]*/
    {  56U,  56U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[0]*/
    {  57U,  57U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[1]*/
    {  58U,  58U,        (uint16_t)ModuleId_Cim5,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[2]*/
    {  59U,  59U,        (uint16_t)ModuleId_Cim5,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[3]*/
    {  60U,  60U,        (uint16_t)ModuleId_Cim5,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[4]*/
    {  64U,  64U,        (uint16_t)ModuleId_Cim5,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[8]*/
    {  68U,  68U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[12]*/
    {  71U,  71U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[15]*/
    {  72U,  72U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[16]*/
    {  73U,  73U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[17]*/
    {  74U,  74U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[18]*/
    {  76U,  76U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[20]*/
    {  78U,  78U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[22]*/
    {  79U,  79U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[23]*/
    {  80U,  80U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[24]*/
    {  81U,  81U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[25]*/
    {  82U,  82U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[26]*/
    {  83U,  83U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y,10,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[27]*/
    {  84U,  84U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[28]*/
    {  85U,  85U,        (uint16_t)ModuleId_Cim5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_cim_wrap1, fusa_ bus_cim1[29]*/
    {  87U,  87U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[1]*/
    {  88U,  88U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[2]*/
    {  89U,  89U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[3]*/
    {  90U,  90U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[4]*/
    {  91U,  91U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 7,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[5]*/
    {  92U,  92U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[6]*/
    {  93U,  93U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[7]*/
    {  94U,  94U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[8]*/
    {  95U,  95U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[9]*/
    {  96U,  96U,     (uint16_t)ModuleId_Mipirx4,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[10]*/
    {  97U,  97U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[11]*/
    {  98U,  98U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[12]*/
    {  99U,  99U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[13]*/
    { 100U, 100U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[14]*/
    { 101U, 101U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[15]*/
    { 102U, 102U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[16]*/
    { 103U, 103U,     (uint16_t)ModuleId_Mipirx4, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap0, fusa_bus_mipi_rx0[17]*/
    { 105U, 105U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[1]*/
    { 106U, 106U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[2]*/
    { 107U, 107U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[3]*/
    { 108U, 108U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[4]*/
    { 109U, 109U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 7,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[5]*/
    { 110U, 110U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[6]*/
    { 111U, 111U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[7]*/
    { 112U, 112U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[8]*/
    { 113U, 113U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[9]*/
    { 114U, 114U,     (uint16_t)ModuleId_Mipirx5,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[10]*/
    { 115U, 115U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[11]*/
    { 116U, 116U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[12]*/
    { 117U, 117U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[13]*/
    { 118U, 118U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 5,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[14]*/
    { 119U, 119U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[15]*/
    { 120U, 120U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 6,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[16]*/
    { 121U, 121U,     (uint16_t)ModuleId_Mipirx5, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)Y, 4,},  /*HW, u_mipi_rx_ctrl_wrap1, fusa_bus_mipi_rx1[17]*/
    { 191U, 191U,  (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)VM_0,(uint8_t)N, 4,},  /*SW, NA, NA*/
};
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_cpe_lite_index = 99U;


/* Autogen:Define_Fault_Index  */
