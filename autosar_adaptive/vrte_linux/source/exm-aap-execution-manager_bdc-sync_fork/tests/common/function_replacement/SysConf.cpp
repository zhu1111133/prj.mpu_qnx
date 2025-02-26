//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       SysConf.cpp
/// @brief      Replacements for sysconf and co.
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#include "SysConf.hpp"
#include "FunctionReplacement.hpp"
#include <unistd.h>

namespace exm
{
namespace testing
{

extern "C"
{
    FunctionReplacement sysconf_data;
    std::atomic_long sysconf_ret_val;

    long int sysconf(int name)
    {
        if (auto fn = sysconf_data.GetFn<decltype(sysconf)>("sysconf"))
        {
            return fn(name);
        }
        return sysconf_ret_val.load();
    }

}

void FailSysConfIn(int callCount, long int returnValue)
{
    sysconf_ret_val.store(returnValue);
    sysconf_data.FailsIn(callCount);
}

} // namespace testing
} // namespace exm
