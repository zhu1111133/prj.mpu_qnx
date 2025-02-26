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
/// @author    Shota Inoue
//=============================================================================

#include <libgen.h>

int countByFile(const char* filename);
void countUpdateByFile(const char* filename, int value);

#define filenameA   "/opt/vrte/tests/VRTE_QT/070034_ExM_process_startup_timeout_restart_QT/process_A.txt"
#define filenameB   "/opt/vrte/tests/VRTE_QT/070034_ExM_process_startup_timeout_restart_QT/process_B.txt"
#define filenameC   "/opt/vrte/tests/VRTE_QT/070034_ExM_process_startup_timeout_restart_QT/process_C.txt"
#define filenameD   "/opt/vrte/tests/VRTE_QT/070034_ExM_process_startup_timeout_restart_QT/process_D.txt"