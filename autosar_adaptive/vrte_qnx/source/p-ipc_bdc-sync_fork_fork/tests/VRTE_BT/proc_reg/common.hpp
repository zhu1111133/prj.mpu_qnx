//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "SharedBarrier.hpp"

#include <unistd.h>

static const char ProcA_Identifier[] = "MyProcA";
static const uid_t ProcA_Uid         = 42;
static const int ProcA_NodeId      = 0;

static const char ProcB_Identifier[] = "MyProcB";
static const uid_t ProcB_Uid         = 43;
static const int ProcB_NodeId      = 1;

SharedBarrier Barrier_3{"barrier_3_procs", 3};
