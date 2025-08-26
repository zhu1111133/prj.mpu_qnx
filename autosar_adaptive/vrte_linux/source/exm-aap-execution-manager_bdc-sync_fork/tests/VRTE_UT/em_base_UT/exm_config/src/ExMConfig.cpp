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
/// @brief  Definition of class ExMConfig
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

exm::testing::Config MfeConfig;

namespace exm {
namespace ldr {

ExMConfig myloader;

ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    switch(MfeConfig)
    {
        case exm::testing::Config::StartReturnsOK:
        {
            return StdReturnType::OK;
        }
        case exm::testing::Config::StartReturnsError:
        default:
        {
            return StdReturnType::FATAL_ERROR;
        }
        break;
    }

   (void) reg;
   return StdReturnType::FATAL_ERROR;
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
    sch_policy = SCHED_FIFO;
    sch_param.sched_priority = 10;

    return StdReturnType::OK;
}

} /* namespace */
} /* namespace */
