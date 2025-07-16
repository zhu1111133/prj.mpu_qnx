//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       RLimit.cpp
/// @brief      Replacements for posix rlimit API
/// @copyright  Robert Bosch GmbH  2020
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
    int setrlimit(int resource, const struct rlimit* rlp )
    {
        if (auto fn = setrlimit_data.GetFn<decltype(setrlimit)>("setrlimit"))
        {
            return fn(resource, rlp);
        }
        return -1;
    }

    FunctionReplacement getrlimit_data;
    int getrlimit(int resource, struct rlimit* rlp )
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
