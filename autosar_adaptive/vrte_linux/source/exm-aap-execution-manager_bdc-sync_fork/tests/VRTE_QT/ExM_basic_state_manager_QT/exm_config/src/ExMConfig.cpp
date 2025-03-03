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

    FuncGroupStateId fgsid_Running = reg.FuncGroupState_GetOrCreate("Running", fgid);
    if(fgsid_Running == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create SM instance
    InstanceIf* InstanceSM = reg.getNewInstance();
    if ( nullptr == InstanceSM ) { return StdReturnType::GENERAL_ERROR; }
    if ( InstanceSM->init("InstanceSM", "./demo_state_manager_integration") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InstanceSM->setRoleAsSM();
    InstanceSM->setTimeout(2000, 2000);
    if ( InstanceSM->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( InstanceSM->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InstanceSM->reportsProcessState(true);
    if ( reg.registerInstance(InstanceSM) < 0 ) { return StdReturnType::GENERAL_ERROR; }



    // Create dummy application instance
    InstanceIf* subfolder_app_inst = reg.getNewInstance();
    if ( nullptr == subfolder_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    subfolder_app_inst->setTimeout(2000, 2000);
    if ( subfolder_app_inst->init("subfolder_app", "subfolder/subfolder_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->arguments.add_arg("subfolder_app") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->arguments.add_arg("subfolderarg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->envars.add_env("key=subfolderenvvar") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != subfolder_app_inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    subfolder_app_inst->reportsProcessState(true);
    if ( reg.registerInstance(subfolder_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create one shot application instance
    InstanceIf* basic_oneshot = reg.getNewInstance();
    if ( nullptr == basic_oneshot ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_oneshot->init("basic_oneshot", "./basic_oneshot") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_oneshot->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    basic_oneshot->reportsProcessState(false);
    basic_oneshot->setOneShot();
    if ( reg.registerInstance(basic_oneshot) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create dummy application instance
    InstanceIf* basic_dummy = reg.getNewInstance();
    if ( nullptr == basic_dummy ) { return StdReturnType::GENERAL_ERROR; }
    basic_dummy->setTimeout(2000, 2000);
    if ( basic_dummy->init("basic_dummy", "./basic_dummy") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->arguments.add_arg("basic_dummy") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != basic_dummy->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->add_dependency(basic_oneshot, Dependency::Type::TERMINATED) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    basic_dummy->reportsProcessState(true);
    if ( reg.registerInstance(basic_dummy) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create dummy application instance
    InstanceIf* basic_dummy2 = reg.getNewInstance();
    if ( nullptr == basic_dummy2 ) { return StdReturnType::GENERAL_ERROR; }
    basic_dummy2->setTimeout(2000, 2000);
    if ( basic_dummy2->init("basic_dummy2", "./basic_dummy") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->arguments.add_arg("basic_dummy2") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != basic_dummy2->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->add_dependency(basic_oneshot, Dependency::Type::TERMINATED) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->add_dependency(basic_dummy, Dependency::Type::RUNNING) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    basic_dummy2->reportsProcessState(true);
    if ( reg.registerInstance(basic_dummy2) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create dummy application instance
    InstanceIf* basic_dummy3 = reg.getNewInstance();
    if ( nullptr == basic_dummy3 ) { return StdReturnType::GENERAL_ERROR; }
    basic_dummy3->setTimeout(2000, 2000);
    if ( basic_dummy3->init("basic_dummy3", "./basic_dummy") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->arguments.add_arg("basic_dummy3") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != basic_dummy3->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->add_dependency(basic_oneshot, Dependency::Type::TERMINATED) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->add_dependency(basic_dummy, Dependency::Type::RUNNING) < 0 ) { DEBUG_ERROR("Could not add dependency"); return StdReturnType::GENERAL_ERROR; }
    basic_dummy3->reportsProcessState(true);
    if ( reg.registerInstance(basic_dummy3) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
    // Scheduling policy of the EM --> Round-Robin
    sch_policy = SCHED_RR;
    // Priority of the EM --> '10'
    sch_param.sched_priority = 10;
    // Use the settings --> set return type as "OK"
    return StdReturnType::OK;
}


} /* namespace */
} /* namespace */
