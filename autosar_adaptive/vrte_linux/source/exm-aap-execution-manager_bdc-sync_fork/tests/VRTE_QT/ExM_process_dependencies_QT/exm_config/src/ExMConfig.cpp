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

#include "ldr/Loader.hpp"

namespace exm {
namespace ldr {

MyLoader myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType MyLoader::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId machineStateId = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if(machineStateId == FuncGroupId::INVALID) {return StdReturnType::GENERAL_ERROR; }

    // Create Function Group FG0
    FuncGroupId fg0Id = reg.FuncGroup_GetOrCreate("FG0");
    if(fg0Id == FuncGroupId::INVALID) {return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId machineStateStartupId = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, machineStateId);
    if(machineStateStartupId == FuncGroupStateId::INVALID){ return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId fg0OnId = reg.FuncGroupState_GetOrCreate("ON", fg0Id);
    if(fg0OnId == FuncGroupStateId::INVALID){ return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppD = reg.getNewInstance();
    if ( nullptr == AppD ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppD->init("exm_AppD0", "./exm_AppD0") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppD->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppD->setTimeout(2000, 2000);
    if(AppD->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    AppD->setOneShot();
    AppD->reportsProcessState(true);
    if ( reg.registerInstance(AppD) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppC = reg.getNewInstance();
    if ( nullptr == AppC ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->init("exm_AppC0", "./exm_AppC0") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppC->setTimeout(2000, 2000);
    AppC->add_dependency(AppD,Dependency::Type::TERMINATED);
    AppC->reportsProcessState(true);
    if(AppC->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(AppC) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppB0 = reg.getNewInstance();
    if ( nullptr == AppB0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB0->init("exm_AppB0", "./exm_AppB0") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB0->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB0->add_dependency(AppC, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB0->setTimeout(2000, 2000);
    if(AppB0->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    AppB0->reportsProcessState(true);
    if ( reg.registerInstance(AppB0) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppB1 = reg.getNewInstance();
    if ( nullptr == AppB1 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB1->init("exm_AppB1", "./exm_AppB1") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB1->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB1->add_dependency(AppC, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB1->setTimeout(2000, 2000);
    AppB1->reportsProcessState(true);
    if(AppB1->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(AppB1) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppB2 = reg.getNewInstance();
    if ( nullptr == AppB2 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB2->init("exm_AppB2", "./exm_AppB2") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB2->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB2->add_dependency(AppC, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB2->setTimeout(2000, 2000);
    AppB2->reportsProcessState(true);
    if(AppB2->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(AppB2) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppB3 = reg.getNewInstance();
    if ( nullptr == AppB3 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB3->init("exm_AppB3", "./exm_AppB3") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB3->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB3->add_dependency(AppC, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB3->setTimeout(2000, 2000);
    AppB3->reportsProcessState(true);
    if(AppB3->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(AppB3) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppB4 = reg.getNewInstance();
    if ( nullptr == AppB4 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB4->init("exm_AppB4", "./exm_AppB4") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB4->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB4->add_dependency(AppC, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB4->setTimeout(2000, 2000);
    AppB4->reportsProcessState(true);
    if(AppB4->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }    
    if ( reg.registerInstance(AppB4) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppA = reg.getNewInstance();
    if ( nullptr == AppA ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->init("exm_AppA0", "./exm_AppA0") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->AddToFunctionGroupState(fg0Id, fg0OnId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->add_dependency(AppB0, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->add_dependency(AppB1, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->add_dependency(AppB2, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->add_dependency(AppB3, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->add_dependency(AppB4, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppA->setTimeout(2000, 2000);
    AppA->reportsProcessState(true);
    if(AppA->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(AppA) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create SM instance
    InstanceIf* AppSM = reg.getNewInstance();
    if ( nullptr == AppSM ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppSM->init("state-manager", "./exm_SM") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppSM->setRoleAsSM();
    AppSM->setTimeout(2000, 2000);
    if ( AppSM->AddToFunctionGroupState(machineStateId, machineStateStartupId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppSM->reportsProcessState(true);
    if(AppSM->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_Q/ExM_process_dependencies_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }    
    if ( reg.registerInstance(AppSM) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    return StdReturnType::OK;
}

StdReturnType MyLoader::join()
{
    return StdReturnType::OK;
}

StdReturnType MyLoader::cancel()
{
    return StdReturnType::OK;
}

StdReturnType MyLoader::get_em_sched(Integer& sch_policy, sched_param& sch_param)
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
