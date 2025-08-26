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
/// @brief  Definition of class empty
//====================================================================================

#include "ExMConfig.hpp"

#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include <unistd.h>

#include "ldr/Loader.hpp"

namespace exm
{
namespace ldr
{

/// @brief Function for loader control
/// @return returns the loader object
ILoaderControl& getLoaderControl()
{
    /// @brief Create an ExMConfig object
    /* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
    static ExMConfig myloader;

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
    (void)sch_policy;
    (void)sch_param;
    return StdReturnType::NOT_APPLICABLE;
}

utils::ISecurityPolicy* ExMConfig::getISecurityPolicy()
{
    return nullptr;
}

} // namespace ldr
} // namespace exm
  // Not covered: Global objects cause these uncoverable branches.