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
/// @file   ExMConfig.cpp
/// @brief  Definition of class ExMConfig
//====================================================================================

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ExMConfig.hpp"
#include "ldr/Loader.hpp"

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
    (void)reg;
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
    (void)sch_policy;
    (void)sch_param;
    return StdReturnType::GENERAL_ERROR;
}

} // namespace ldr
} // namespace exm
