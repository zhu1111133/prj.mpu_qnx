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
/// @brief  Definition of dummy ExMConfig class used for LDR_EM_CT
//====================================================================================

#include "ExMConfig.hpp"
#include "ldr/Loader.hpp"

namespace exm
{
namespace ldr
{

ILoaderControl& getLoaderControl()
{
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
    sch_policy = SCHED_FIFO;
    sch_param.sched_priority = 1;
    log::Log(Severity::CT_DEBUG, "ExMConfig::get_em_sched successfully executed"); // log checking for LDR_EM_CT
    return StdReturnType::OK;
}

utils::ISecurityPolicy* ExMConfig::getISecurityPolicy()
{
    log::Log(Severity::CT_DEBUG, "ExMConfig::getISecurityPolicy successfully executed"); // log checking for LDR_EM_CT
    return nullptr;
}

} // namespace ldr
} // namespace exm
