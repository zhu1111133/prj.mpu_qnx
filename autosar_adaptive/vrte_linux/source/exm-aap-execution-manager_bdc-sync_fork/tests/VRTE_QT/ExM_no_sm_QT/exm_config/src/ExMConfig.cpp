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

namespace exm {
namespace ldr {

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if(fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

    if(fgsid == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create one shot application instance
    InstanceIf* no_sm_oneshot = reg.getNewInstance();
    if ( nullptr == no_sm_oneshot ) { return StdReturnType::GENERAL_ERROR; }
    if ( no_sm_oneshot->init("no_sm_oneshot", "./no_sm_oneshot") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( no_sm_oneshot->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    no_sm_oneshot->reportsProcessState(false);
    no_sm_oneshot->setOneShot();
    if ( reg.registerInstance(no_sm_oneshot) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create dummy application instance
    InstanceIf* no_sm_dummy = reg.getNewInstance();
    if ( nullptr == no_sm_dummy ) { return StdReturnType::GENERAL_ERROR; }
    no_sm_dummy->setTimeout(500, 500);
    if ( no_sm_dummy->init("no_sm_dummy", "./no_sm_dummy") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( no_sm_dummy->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( no_sm_dummy->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( no_sm_dummy->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    no_sm_dummy->reportsProcessState(true);
    if ( no_sm_dummy->add_dependency(no_sm_oneshot, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(no_sm_dummy) < 0 ) { return StdReturnType::GENERAL_ERROR; }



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
    // Scheduling policy of the EM
    (void) sch_policy;
    // Priority of the EM
    (void) sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
