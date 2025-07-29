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

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

exm::testing::Config MfeConfig;

namespace exm
{
namespace ldr
{

ExMConfig myloader;

ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    switch (MfeConfig)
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

    (void)reg;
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

} // namespace ldr
} // namespace exm
