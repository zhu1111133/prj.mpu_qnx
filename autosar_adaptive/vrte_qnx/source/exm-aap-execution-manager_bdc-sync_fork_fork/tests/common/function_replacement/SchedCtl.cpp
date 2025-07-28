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

/// @file       SchedCtl.cpp
/// @brief      Replacements for APS functions
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Yohan Pistor

#include "SchedCtl.hpp"
#include "FunctionReplacement.hpp"
#include <sys/sched_aps.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement SchedCtl_data;
    int SchedCtl(int cmd, void* data, int length)
    {
        if (auto fn = SchedCtl_data.GetFn<decltype(SchedCtl)>("SchedCtl"))
        {
            return fn(cmd, data, length);
        }
        return -1;
    }
}

void FailSchedCtl(int callCount)
{
    SchedCtl_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
