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
/// @brief  Definition of class MyLoader
//=============================================================================

#include "ExMConfig.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace ldr
{

ExMConfig myloader;
ILoaderControl& getLoaderControl() { return myloader; }

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if (fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

    if (fgsid == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create one shot application instance
    InstanceIf* no_sm_oneshot = reg.getNewInstance();
    if (nullptr == no_sm_oneshot)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (no_sm_oneshot->init("no_sm_oneshot_on_utility", "/bin/on") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (no_sm_oneshot->arguments.add_arg("-p") < 0)
    {
        DEBUG_ERROR("Could not add argument");
        return StdReturnType::GENERAL_ERROR;
    }
    if (no_sm_oneshot->arguments.add_arg("5") < 0)
    {
        DEBUG_ERROR("Could not add argument");
        return StdReturnType::GENERAL_ERROR;
    }
    if (no_sm_oneshot->arguments.add_arg(
            "/_test_bin_qnx_x86_64/VRTE_QT/ExM_on_utility_QT/no_sm_oneshot_on_utility")
        < 0)
    {
        DEBUG_ERROR("Could not add argument");
        return StdReturnType::GENERAL_ERROR;
    }
    if (no_sm_oneshot->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    no_sm_oneshot->reportsProcessState(true);
    no_sm_oneshot->setOneShot();
    if (reg.registerInstance(no_sm_oneshot) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::join() { return StdReturnType::OK; }

StdReturnType ExMConfig::cancel() { return StdReturnType::OK; }

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Scheduling policy of the EM
    (void)sch_policy;
    // Priority of the EM
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
