//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// hint: To take coverage, we need to create a stub for std::abort and remove noreturn
#undef PIPC_USE_ARA_DEPS

// stub for std::abort()
static void abort()
{
}

namespace std
{
using ::abort;
} // namespace std

#define abort abort_delete
#include <cstdlib>
#undef abort

// remove noreturn
#define noreturn
#include "pipc/psx/Psx.hpp"
#undef noreturn

using namespace pipc;
void CallPsxAbort()
{
    psx::abort();
}
