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

#include "testhelper.hpp"

namespace exm {
namespace ldr {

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
    InstanceIf* test_app_FIFO_inst = reg.getNewInstance();
    if ( nullptr == test_app_FIFO_inst ) { return StdReturnType::GENERAL_ERROR; }
    test_app_FIFO_inst->setTimeout(500, 500);
    if ( test_app_FIFO_inst->init("test_app_FIFO", "./test_app_FIFO") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_app_FIFO_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != test_app_FIFO_inst->instattr.set_sched(
            TEST_APP_FIFO_POLICY, 
            TEST_APP_FIFO_PRIORITY
    ) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    test_app_FIFO_inst->setOneShot();
    test_app_FIFO_inst->reportsProcessState(true);
    if ( reg.registerInstance(test_app_FIFO_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    InstanceIf* test_app_RR_inst = reg.getNewInstance();
    if ( nullptr == test_app_RR_inst ) { return StdReturnType::GENERAL_ERROR; }
    test_app_RR_inst->setTimeout(500, 500);
    if ( test_app_RR_inst->init("test_app_RR", "./test_app_RR") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_app_RR_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != test_app_RR_inst->instattr.set_sched(
            TEST_APP_RR_POLICY, 
            TEST_APP_RR_PRIORITY
    ) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    test_app_RR_inst->setOneShot();
    test_app_RR_inst->reportsProcessState(true);
    if ( test_app_RR_inst->add_dependency(test_app_FIFO_inst, Dependency::Type::TERMINATED) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(test_app_RR_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
        
    InstanceIf* test_app_OTHER_inst = reg.getNewInstance();
    if ( nullptr == test_app_OTHER_inst ) { return StdReturnType::GENERAL_ERROR; }
    test_app_OTHER_inst->setTimeout(500, 500);
    if ( test_app_OTHER_inst->init("test_app_OTHER", "./test_app_OTHER") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_app_OTHER_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != test_app_OTHER_inst->instattr.set_sched(
            TEST_APP_OTHER_POLICY, 
            TEST_APP_OTHER_PRIORITY
    ) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    test_app_OTHER_inst->setOneShot();
    test_app_OTHER_inst->reportsProcessState(true);
    if ( test_app_OTHER_inst->add_dependency(test_app_RR_inst, Dependency::Type::TERMINATED) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(test_app_OTHER_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
        
    InstanceIf* test_app_NONE_inst = reg.getNewInstance();
    if ( nullptr == test_app_NONE_inst ) { return StdReturnType::GENERAL_ERROR; }
    test_app_NONE_inst->setTimeout(500, 500);
    if ( test_app_NONE_inst->init("test_app_NONE", "./test_app_NONE") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_app_NONE_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    test_app_NONE_inst->setOneShot();
    test_app_NONE_inst->reportsProcessState(true);
    if ( test_app_NONE_inst->add_dependency(test_app_OTHER_inst, Dependency::Type::TERMINATED) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(test_app_NONE_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    // Check the scheduling parameters of the ExM itself
    if(checkScheduling(EXM_POLICY,EXM_PRIORITY) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Scheduling policy of the EM
    sch_policy = EXM_POLICY;
    // Priority of the EM
    sch_param.sched_priority = EXM_PRIORITY;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::OK;
}

} /* namespace */
} /* namespace */
