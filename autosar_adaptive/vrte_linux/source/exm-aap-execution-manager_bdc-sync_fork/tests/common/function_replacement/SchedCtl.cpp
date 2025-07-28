//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       SchedCtl.cpp
/// @brief      Replacements for APS functions
/// @copyright  Robert Bosch GmbH  2019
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
    int SchedCtl(int cmd, void *data, int length)
    {
        if (auto fn = SchedCtl_data.GetFn<decltype(SchedCtl)>("SchedCtl"))
        {
            return fn(cmd, data, length);
        }
        return -1;
    }
}

void FailSchedCtl(int callCount) { SchedCtl_data.FailsIn(callCount); }

} // namespace testing
} // namespace exm
