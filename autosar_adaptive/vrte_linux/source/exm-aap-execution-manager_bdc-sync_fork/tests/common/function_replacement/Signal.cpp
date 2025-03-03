//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       Signal.cpp
/// @brief      Replacements for kill
/// @copyright  Robert Bosch GmbH  2019
/// @author     Daniel Unger

#include "Signal.hpp"
#include "FunctionReplacement.hpp"
#include <signal.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement kill_data;

    int kill(pid_t __pid, int __signum)
    {
        if (auto fn = kill_data.GetFn<decltype(kill)>(
                "kill"))
        {
            return fn(__pid, __signum);
        }
        return -1;
    }
}

void FailKillIn(int callCount) { kill_data.FailsIn(callCount); }

} // namespace testing
} // namespace exm
