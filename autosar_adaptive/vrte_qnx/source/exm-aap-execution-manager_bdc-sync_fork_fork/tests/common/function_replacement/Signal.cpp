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

/// @file       Signal.cpp
/// @brief      Replacements for kill
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Daniel Unger

#include "Signal.hpp"
#include "FunctionReplacement.hpp"
#include <signal.h>

namespace exm
{
namespace testing
{

int g_killResult = -1;

extern "C"
{
    FunctionReplacement kill_data;

    int kill(pid_t __pid, int __signum)
    {
        if (auto fn = kill_data.GetFn<decltype(kill)>("kill"))
        {
            return fn(__pid, __signum);
        }
        return g_killResult;
    }

    FunctionReplacement sigaction_data;

    int sigaction(int signum, const struct sigaction* act, struct sigaction* oldact)
    {
        if (auto fn = sigaction_data.GetFn<decltype(sigaction)>("sigaction"))
        {
            return fn(signum, act, oldact);
        }
        return -1;
    }
}

void FailKillIn(int callCount)
{
    g_killResult = -1;
    kill_data.FailsIn(callCount);
}

void SuccessKillIn(int callCount)
{
    g_killResult = 0;
    kill_data.FailsIn(callCount);
}

void FailSigactionIn(int callCount)
{
    sigaction_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
