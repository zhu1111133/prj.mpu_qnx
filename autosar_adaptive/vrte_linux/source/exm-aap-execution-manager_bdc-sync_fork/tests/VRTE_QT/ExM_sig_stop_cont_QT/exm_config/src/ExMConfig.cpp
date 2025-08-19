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

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "ExMConfig.hpp"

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


    InstanceIf* SigStopAppA = reg.getNewInstance();
    if ( nullptr == SigStopAppA ) { return StdReturnType::GENERAL_ERROR; }
    if ( SigStopAppA->init("SigStopAppA", "./SigStopAppA") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( SigStopAppA->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    SigStopAppA->setTimeout(500, 500);
    SigStopAppA->reportsProcessState(true);
    SigStopAppA->setOneShot();
    if ( reg.registerInstance(SigStopAppA) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    InstanceIf* SigStopAppB = reg.getNewInstance();
    if ( nullptr == SigStopAppB ) { return StdReturnType::GENERAL_ERROR; }
    if ( SigStopAppB->init("SigStopAppB", "./SigStopAppB") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( SigStopAppB->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( SigStopAppB->add_dependency(SigStopAppA, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    SigStopAppB->setTimeout(500, 500);
    SigStopAppB->reportsProcessState(true);
    SigStopAppB->setOneShot();
    if ( reg.registerInstance(SigStopAppB) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
