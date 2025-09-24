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
     /* start_code~end_code~moduleid~level~if_selfcheck~selfcheck_core~partion~enable~fusa_mask_cnt*/
     {    1,    1,         (uint16_t)ModuleId_Fchm7,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//EX Fchm Error
     {    2,    2,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)Y, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//EX Fchm Error
     {    3,    3,         (uint16_t)ModuleId_Pcie0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {    4,    4,         (uint16_t)ModuleId_Pcie0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {    5,    5,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {    6,    6,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {    7,    7,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {    8,    8,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {    9,    9,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   10,   10,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   11,   11,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   12,   12,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   13,   13,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   14,   14,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   15,   15,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   16,   16,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   17,   17,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   18,   18,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   19,   19,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   20,   20,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   21,   21,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   22,   22,         (uint16_t)ModuleId_Pcie0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   23,   23,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   24,   24,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   25,   25,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   26,   26,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   27,   27,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   28,   28,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   29,   29,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   30,   30,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   31,   31,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   32,   32,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   33,   33,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   34,   34,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   35,   35,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   36,   36,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   37,   37,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   38,   38,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   39,   39,         (uint16_t)ModuleId_Pcie0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   40,   40,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   41,   41,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   42,   42,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   43,   43,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   44,   44,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   45,   45,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   46,   46,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   47,   47,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   48,   48,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   49,   49,         (uint16_t)ModuleId_Pcie1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   50,   50,         (uint16_t)ModuleId_Pcie1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   51,   51,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   52,   52,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   53,   53,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   54,   54,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   55,   55,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   56,   56,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   57,   57,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   58,   58,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   59,   59,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   60,   60,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   61,   61,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   62,   62,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   63,   63,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   64,   64,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   65,   65,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   66,   66,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   67,   67,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   68,   68,         (uint16_t)ModuleId_Pcie1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   69,   69,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   70,   70,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   71,   71,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   72,   72,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   73,   73,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   74,   74,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   75,   75,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   76,   76,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   77,   77,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   78,   78,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   79,   79,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   80,   80,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   81,   81,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   82,   82,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   83,   83,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   84,   84,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   85,   85,         (uint16_t)ModuleId_Pcie1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   86,   86,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   87,   87,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   88,   88,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   89,   89,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   90,   90,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   91,   91,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   92,   92,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   93,   93,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   94,   94,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {   95,   95,         (uint16_t)ModuleId_Gmac1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   96,   96,         (uint16_t)ModuleId_Gmac1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   97,   97,         (uint16_t)ModuleId_Gmac2,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   98,   98,         (uint16_t)ModuleId_Gmac2,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {   99,   99,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  100,  100,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  101,  101,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  102,  102,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  103,  103,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  104,  104,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  105,  105,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  106,  106,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  107,  107,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  108,  108,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  109,  109,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  110,  110,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  111,  111,         (uint16_t)ModuleId_Xpcs0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  112,  112,         (uint16_t)ModuleId_Xpcs1,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  113,  113,   (uint16_t)ModuleId_Subsysreg31,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  114,  114,   (uint16_t)ModuleId_Subsysreg14,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  115,  115,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  116,  116,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  117,  117,   (uint16_t)ModuleId_Subsysreg16,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  118,  118,   (uint16_t)ModuleId_Subsysreg16,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  119,  119,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  120,  120,    (uint16_t)ModuleId_IntRouter2,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  121,  121,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  122,  122,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  123,  123,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  124,  124,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  125,  125,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  126,  126,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  127,  127,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  128,  128,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  129,  129,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  130,  130,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  131,  131,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  132,  132,    (uint16_t)ModuleId_Firewall12,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  133,  133,         (uint16_t)ModuleId_Smmu2,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  134,  134,         (uint16_t)ModuleId_Smmu2,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  135,  135,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  136,  136,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  137,  137,          (uint16_t)ModuleId_Noc6,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  138,  138,          (uint16_t)ModuleId_Noc6,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  139,  139,          (uint16_t)ModuleId_Noc6,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  140,  140,          (uint16_t)ModuleId_Noc6,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  141,  141,          (uint16_t)ModuleId_Noc6,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  142,  142,          (uint16_t)ModuleId_Noc6,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  143,  143,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  144,  144,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  145,  145,         (uint16_t)ModuleId_Smmu2,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  146,  146,         (uint16_t)ModuleId_Smmu2,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  147,  147,         (uint16_t)ModuleId_Smmu2,     (uint8_t)CF, (uint8_t)N, (uint8_t)Rcore, (uint8_t)ACORE_VM0,  Disable,    4},//HW Fchm Error
     {  148,  148,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  149,  149,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  150,  150,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  151,  151,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  152,  152,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  153,  153,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  154,  154,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  155,  155,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  156,  156,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  157,  157,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  158,  158,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  159,  159,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  160,  160,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  161,  161,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  162,  162,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  163,  163,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  164,  164,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  165,  165,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  166,  166,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  167,  167,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  168,  168,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  169,  169,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  170,  170,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  171,  171,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  172,  172,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  173,  173,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  174,  174,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  175,  175,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  176,  176,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  177,  177,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  178,  178,          (uint16_t)ModuleId_Cmm9,     (uint8_t)CF, (uint8_t)Y, (uint8_t)Rcore, (uint8_t)ACORE_VM0,   Enable,    4},//HW Fchm Error
     {  179,  179,    (uint16_t)ModuleId_AcoreDiag0,    (uint8_t)NCF, (uint8_t)N, (uint8_t)Acore, (uint8_t)ACORE_VM0,  Disable,    4},//SW Fchm Error
};

//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
uint16_t l2_fchm_hsi_index = 179;
