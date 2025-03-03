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

/// @file       SysConf.cpp
/// @brief      Replacements for sysconf and co.
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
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
