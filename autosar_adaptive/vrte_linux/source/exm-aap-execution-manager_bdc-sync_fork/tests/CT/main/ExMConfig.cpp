//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class empty
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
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
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType ExMConfig::join()
{
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType ExMConfig::cancel()
{
    return StdReturnType::GENERAL_ERROR;
}


StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    (void) sch_policy;
    (void) sch_param;
    return StdReturnType::GENERAL_ERROR;
}

utils::ISecurityPolicy* ExMConfig::getISecurityPolicy()
{
    return nullptr;
}

} /* namespace */
} /* namespace */
