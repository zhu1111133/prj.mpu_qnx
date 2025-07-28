//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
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


namespace exm {
namespace ldr {

int scheduling_policy;
int scheduling_priority;

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if (fgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if (fgsid == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    // Prepare the scheduling parameters of the ExM which shall be passed as arguments to the test application instance
    char scheduling_policy_buffer [50];
    sprintf(scheduling_policy_buffer, "%d", scheduling_policy);
    char scheduling_priority_buffer [50];
    sprintf(scheduling_priority_buffer, "%d", scheduling_priority);

    // Create test application instance
    InstanceIf* em_NO_scheduling_test_app_inst = reg.getNewInstance();
    if ( nullptr == em_NO_scheduling_test_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( em_NO_scheduling_test_app_inst->init("em_NO_scheduling_test_app", "./em_NO_scheduling_test_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != em_NO_scheduling_test_app_inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    if ( em_NO_scheduling_test_app_inst->arguments.add_arg(scheduling_policy_buffer) < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( em_NO_scheduling_test_app_inst->arguments.add_arg(scheduling_priority_buffer) < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    em_NO_scheduling_test_app_inst->setOneShot();
    em_NO_scheduling_test_app_inst->reportsProcessState(false);
    if ( em_NO_scheduling_test_app_inst->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(em_NO_scheduling_test_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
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
    // Do not set any scheduling parameters
    (void)sch_policy;
    (void)sch_param;

    // Retrieve the current ExM scheduling parameters
    sched_param em_sched_param;
    scheduling_policy = sched_getscheduler(0);
    sched_getparam(0, &em_sched_param);
    scheduling_priority = em_sched_param.sched_priority;

    // Do not change the scheduling of ExM --> set return type as "NOT_APPLICABLE"
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
