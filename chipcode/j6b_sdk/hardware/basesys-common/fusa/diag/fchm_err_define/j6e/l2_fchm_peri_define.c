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
     /* start_code~end_code~moduleid~level~if_selfcheck~selfcheck_core~partion~enable~fusa_mask_cnt*/
     {    1,    1,         (uint16_t)ModuleId_Fchm6,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//EX Fchm Error
     {    2,    2,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//EX Fchm Error
     {    3,    3,         (uint16_t)ModuleId_Emmc0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {    4,    4,         (uint16_t)ModuleId_Emmc0,  (uint8_t)CF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {    5,    5,         (uint16_t)ModuleId_Emmc0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {    6,    6,         (uint16_t)ModuleId_Emmc0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {    7,    7,         (uint16_t)ModuleId_Emmc0,  (uint8_t)CF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {    8,    8,         (uint16_t)ModuleId_Emmc0,  (uint8_t)CF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {    9,    9,         (uint16_t)ModuleId_Emmc0,  (uint8_t)CF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Disable,    4},//HW Fchm Error
     {   10,   10,         (uint16_t)ModuleId_Emmc0,    (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Enable,    5},//HW Fchm Error
     {   11,   11,         (uint16_t)ModuleId_Emmc0,    (uint8_t)CF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Enable,    6},//HW Fchm Error
     {   12,   12,         (uint16_t)ModuleId_Noc13,  (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   13,   13,         (uint16_t)ModuleId_Noc13,  (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   14,   14,    (uint16_t)ModuleId_Firewall26,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   15,   15,    (uint16_t)ModuleId_Firewall26,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   16,   16,    (uint16_t)ModuleId_Firewall26,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   17,   17,    (uint16_t)ModuleId_Firewall25,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   18,   18,    (uint16_t)ModuleId_Firewall25,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   19,   19,    (uint16_t)ModuleId_Firewall25,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   20,   20,    (uint16_t)ModuleId_Firewall26,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   21,   21,    (uint16_t)ModuleId_Firewall26,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   22,   22,    (uint16_t)ModuleId_Firewall26,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   23,   23,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   24,   24,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   25,   25,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   26,   26,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   27,   27,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   28,   28,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   29,   29,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   30,   30,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   31,   31,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   32,   32,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   33,   33,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   34,   34,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   35,   35,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   36,   36,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   37,   37,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   38,   38,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   39,   39,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   40,   40,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   41,   41,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   42,   42,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   43,   43,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   44,   44,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   45,   45,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   46,   46,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   47,   47,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   48,   48,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   49,   49,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   50,   50,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   51,   51,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   52,   52,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   53,   53,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   54,   54,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   55,   55,         (uint16_t)ModuleId_Cmm17,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   56,   56,    (uint16_t)ModuleId_IntRouter6,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   57,   57,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   58,   58,    (uint16_t)ModuleId_Firewall25,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   59,   59,    (uint16_t)ModuleId_Firewall25,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   60,   60,    (uint16_t)ModuleId_Firewall25,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   61,   61,    (uint16_t)ModuleId_Subsysreg1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   62,   62,         (uint16_t)ModuleId_Pdma1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   63,   63,         (uint16_t)ModuleId_Pdma1,  (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   64,   64,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   65,   65,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   66,   66,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   67,   67,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   68,   68,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   69,   69,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   70,   70,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   71,   71,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   72,   72,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   73,   73,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   74,   74,    (uint16_t)ModuleId_AcoreDiag0, (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//SW Fchm Error
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_peri_index = 74;
