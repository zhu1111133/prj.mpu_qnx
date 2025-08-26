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

    // Create FG "CruiseControl" and populate it with states
    FuncGroupId fgid_CC = reg.FuncGroup_GetOrCreate("CruiseControl");

    if(fgid_CC == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsidParking = reg.FuncGroupState_GetOrCreate("Parking", fgid_CC);

    if(fgsidParking == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsidHighway = reg.FuncGroupState_GetOrCreate("Highway", fgid_CC);

    if(fgsidHighway == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;
    
    FuncGroupId fgid_Diag = reg.FuncGroup_GetOrCreate("Diagnostics");

    if(fgid_Diag == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsidWorkshop = reg.FuncGroupState_GetOrCreate("Workshop", fgid_Diag);

    if(fgsidWorkshop == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsidIdle = reg.FuncGroupState_GetOrCreate("Idle", fgid_Diag);

    if(fgsidIdle == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;


    // Create SM instance
    InstanceIf* InstanceSM = reg.getNewInstance();
    if ( nullptr == InstanceSM ) { return StdReturnType::GENERAL_ERROR; }
    if ( InstanceSM->init("InstanceSM", "./ExM_standalone_QT") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InstanceSM->setRoleAsSM();
    InstanceSM->setTimeout(2000, 2000);
    if ( InstanceSM->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( InstanceSM->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InstanceSM->reportsProcessState(true);
    if(InstanceSM->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_standalone_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(InstanceSM) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create dummy application instance
    InstanceIf* subfolder_app_inst = reg.getNewInstance();
    if ( nullptr == subfolder_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    subfolder_app_inst->setTimeout(2000, 2000);
    if ( subfolder_app_inst->init("subfolder_application", "subfolder/subfolder_application") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->arguments.add_arg("subfolder_application") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->arguments.add_arg("subfolderarg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_app_inst->envars.add_env("key=subfolderenvvar") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != subfolder_app_inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    subfolder_app_inst->reportsProcessState(true);
    if(subfolder_app_inst->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_standalone_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(subfolder_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create one shot application instance
    InstanceIf* basic_oneshot = reg.getNewInstance();
    if ( nullptr == basic_oneshot ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_oneshot->init("oneshot_application", "./oneshot_application") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_oneshot->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    basic_oneshot->reportsProcessState(false);
    basic_oneshot->setOneShot();
    if ( reg.registerInstance(basic_oneshot) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create dummy application instance
    InstanceIf* basic_dummy = reg.getNewInstance();
    if ( nullptr == basic_dummy ) { return StdReturnType::GENERAL_ERROR; }
    basic_dummy->setTimeout(2000, 2000);
    if ( basic_dummy->init("basic_application", "./basic_application") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->AddToFunctionGroupState(fgid_CC, fgsidHighway) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->AddToFunctionGroupState(fgid_CC, fgsidParking) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->arguments.add_arg("basic_application") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != basic_dummy->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    basic_dummy->reportsProcessState(true);
    if(basic_dummy->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_standalone_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(basic_dummy) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create dummy application instance
    InstanceIf* basic_dummy2 = reg.getNewInstance();
    if ( nullptr == basic_dummy2 ) { return StdReturnType::GENERAL_ERROR; }
    basic_dummy2->setTimeout(2000, 2000);
    if ( basic_dummy2->init("basic_application2", "./basic_application") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->AddToFunctionGroupState(fgid_Diag, fgsidIdle) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->arguments.add_arg("basic_application2") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy2->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != basic_dummy2->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    basic_dummy2->reportsProcessState(true);
    if(basic_dummy2->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Qstandalone_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(basic_dummy2) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create dummy application instance
    InstanceIf* basic_dummy3 = reg.getNewInstance();
    if ( nullptr == basic_dummy3 ) { return StdReturnType::GENERAL_ERROR; }
    basic_dummy3->setTimeout(2000, 2000);
    if ( basic_dummy3->init("basic_application3", "./basic_application") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->AddToFunctionGroupState(fgid_Diag, fgsidWorkshop) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->arguments.add_arg("basic_application3") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->arguments.add_arg("somearg") < 0 ) { DEBUG_ERROR("Could not add argument"); return StdReturnType::GENERAL_ERROR; }
    if ( basic_dummy3->envars.add_env("key=val") < 0 ) { DEBUG_ERROR("Could not add env variable"); return StdReturnType::GENERAL_ERROR; }
    if ( StdReturnType::OK != basic_dummy3->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1) ) { DEBUG_ERROR("Could not set scheduling attributes"); return StdReturnType::GENERAL_ERROR; }
    basic_dummy3->reportsProcessState(true);
    if(basic_dummy3->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_standalone_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(basic_dummy3) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create FG "DefaultFunctionGroup" and populate it with state "Default"
    {
        FuncGroupId fgid = reg.FuncGroup_GetOrCreate("DefaultFunctionGroup");

        if (fgid == FuncGroupId::INVALID)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate("Default", fgid);

        if(fgsid == FuncGroupStateId::INVALID)
        {
            return StdReturnType::GENERAL_ERROR;
        }
    }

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
