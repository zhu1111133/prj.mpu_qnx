// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by DENSO Corporation. All rights reserved.
// 
//  This file is property of DENSO Corporation. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      T_common.hpp
/// @brief     common processing implementation
/// @copyright DENSO Corporation 2023
/// @author    Junya Sakamoto
//=============================================================================

#include <libgen.h>

int create_txt(const char* filename);
bool fileExists(const std::string& filename);
int get_priority();

#define filenameA   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_A_running.txt"
#define filenameB   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_B_running.txt"
#define filenameC   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_C_running.txt"
#define filenameD   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_D_running.txt"
#define filenameE   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_E_running.txt"
#define filenameF   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_F_running.txt"
#define filenameG   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_G_running.txt"
#define filenameH   "/opt/vrte/tests/VRTE_QT/070081_ExM_scheduling_priority_QT/process_H_running.txt"