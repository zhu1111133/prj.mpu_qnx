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
#include "testconfig.hpp"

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

    FuncGroupStateId fgsid_Startup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid_Startup == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create test application instance
    InstanceIf* em_scheduling_test_app_inst = reg.getNewInstance();
    if ( nullptr == em_scheduling_test_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    em_scheduling_test_app_inst->setTimeout(500, 500);
    if ( em_scheduling_test_app_inst->init("em_scheduling_test_app", "./em_scheduling_test_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( em_scheduling_test_app_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != em_scheduling_test_app_inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    em_scheduling_test_app_inst->setOneShot();
    if ( reg.registerInstance(em_scheduling_test_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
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
    // Scheduling policy of the EM --> set in "testconfig.hpp"
    sch_policy = EM_POLICY;
    // Priority of the EM --> set in "testconfig.hpp"
    sch_param.sched_priority = EM_PRIORITY;

    // Use the settings --> set return type as "OK"
    return StdReturnType::OK;
}

} /* namespace */
} /* namespace */
