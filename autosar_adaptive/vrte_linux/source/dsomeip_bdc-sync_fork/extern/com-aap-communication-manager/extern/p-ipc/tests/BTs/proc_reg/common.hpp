/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "SharedBarrier.hpp"

#include <unistd.h>

static const char ProcA_Identifier[] = "MyProcA";
static const uid_t ProcA_Uid         = 42;
static const int ProcA_NodeId      = 0;

static const char ProcB_Identifier[] = "MyProcB";
static const uid_t ProcB_Uid         = 43;
static const int ProcB_NodeId      = 1;

SharedBarrier Barrier_3{"barrier_3_procs", 3};
