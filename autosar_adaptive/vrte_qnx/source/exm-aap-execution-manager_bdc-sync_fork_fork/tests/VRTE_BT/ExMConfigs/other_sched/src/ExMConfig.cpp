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
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class ExMConfig
//====================================================================================

#include "ExMConfig.hpp"

#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"

namespace exm
{
namespace ldr
{

/// @brief Create an ExMConfig object
ExMConfig myloader;

/// @brief Function for loader control
/// @return returns the loader object
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    (void)reg;
    return StdReturnType::OK;
}

StdReturnType ExMConfig::join()
{
    return StdReturnType::OK;
}

StdReturnType ExMConfig::cancel()
{
    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
#ifdef __QNX__
    sch_policy = SCHED_OTHER;
    sch_param.sched_priority = 1;
#else // Linux
    sch_policy = SCHED_OTHER;
    sch_param.sched_priority = 0;
#endif

    return StdReturnType::OK;
}

utils::ISecurityPolicy* ExMConfig::getISecurityPolicy()
{
    return nullptr;
}

} // namespace ldr
} // namespace exm
  // Not covered: Global objects cause these uncoverable branches.