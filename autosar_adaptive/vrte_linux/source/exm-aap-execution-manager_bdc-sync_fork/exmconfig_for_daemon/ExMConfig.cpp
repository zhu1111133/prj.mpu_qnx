// ==============================================================================
//  this file contains a generic solution to the EXM, in order that the 
//  EXM daemon can be started without errors.
// ==============================================================================
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class empty
//=============================================================================

#include "ExMConfig.hpp"

#include "utils/c/stdlib.hpp"       //wrapper to prevent direct inclusion of libc headers
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"

namespace exm {
namespace ldr {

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
    (void) reg;
    return StdReturnType::OK;            // Added by PT: original value GENERAL_ERROR
}

StdReturnType ExMConfig::join()
{
    return StdReturnType::OK;            // Added by PT: original value GENERAL_ERROR
}

StdReturnType ExMConfig::cancel()
{
    return StdReturnType::OK;            // Added by PT: original value GENERAL_ERROR
}


StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    sch_policy = SCHED_RR;            // Added by PT: original value (void) sch_policy
    sch_param.sched_priority = 1;        // Added by PT: original value (void) sch_param

    return StdReturnType::OK;            // Added by PT: original value GENERAL_ERROR
}

utils::ISecurityPolicy* ExMConfig::getISecurityPolicy()
{
    return nullptr;
}

} /* namespace */
} /* namespace */ // Not covered: Global objects cause these uncoverable branches.
