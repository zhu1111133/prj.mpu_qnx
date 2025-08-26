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

/// @file       RLimit.cpp
/// @brief      Replacements for posix rlimit API
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Yohan Pistor

#include "RLimit.hpp"
#include "FunctionReplacement.hpp"
#include <sys/resource.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement setrlimit_data;
    int setrlimit(int resource, const struct rlimit* rlp)
    {
        if (auto fn = setrlimit_data.GetFn<decltype(setrlimit)>("setrlimit"))
        {
            return fn(resource, rlp);
        }
        return -1;
    }

    FunctionReplacement getrlimit_data;
    int getrlimit(int resource, struct rlimit* rlp)
    {
        if (auto fn = getrlimit_data.GetFn<decltype(getrlimit)>("getrlimit"))
        {
            return fn(resource, rlp);
        }
        return -1;
    }
}
void FailSetRlimitIn(int callCount)
{
    setrlimit_data.FailsIn(callCount);
}

void FailGetRlimitIn(int callCount)
{
    getrlimit_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
