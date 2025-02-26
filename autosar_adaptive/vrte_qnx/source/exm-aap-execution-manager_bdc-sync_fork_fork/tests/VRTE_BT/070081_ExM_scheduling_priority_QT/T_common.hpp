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
/// @author    Junya Sakamoto
//====================================================================================

#include <libgen.h>

int create_txt(const char* filename);
bool fileExists(const std::string& filename);
int get_priority();

#define filenameA "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_A_running.txt"
#define filenameB "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_B_running.txt"
#define filenameC "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_C_running.txt"
#define filenameD "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_D_running.txt"
#define filenameE "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_E_running.txt"
#define filenameF "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_F_running.txt"
#define filenameG "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_G_running.txt"
#define filenameH "/opt/vrte/tests/VRTE_BT/070081_ExM_scheduling_priority_QT/process_H_running.txt"