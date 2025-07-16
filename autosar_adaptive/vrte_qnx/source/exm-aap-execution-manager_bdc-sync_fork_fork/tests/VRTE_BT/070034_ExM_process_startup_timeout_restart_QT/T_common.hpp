//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      T_common.hpp
/// @brief     common processing implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Shota Inoue
//====================================================================================

#include <libgen.h>

int countByFile(const char* filename);
void countUpdateByFile(const char* filename, int value);

#define filenameA "/opt/vrte/tests/VRTE_BT/070034_ExM_process_startup_timeout_restart_QT/process_A.txt"
#define filenameB "/opt/vrte/tests/VRTE_BT/070034_ExM_process_startup_timeout_restart_QT/process_B.txt"
#define filenameC "/opt/vrte/tests/VRTE_BT/070034_ExM_process_startup_timeout_restart_QT/process_C.txt"
#define filenameD "/opt/vrte/tests/VRTE_BT/070034_ExM_process_startup_timeout_restart_QT/process_D.txt"