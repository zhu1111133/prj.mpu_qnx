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
    FuncGroupId fgFG0Id = reg.FuncGroup_GetOrCreate("FG0");
    if(fgFG0Id == FuncGroupId::INVALID) {return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId machineStateStartupId = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, machineStateId);
    if(machineStateStartupId == FuncGroupStateId::INVALID){ return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId fgState1Id = reg.FuncGroupState_GetOrCreate("FGSTATE1", fgFG0Id);
    if(fgState1Id == FuncGroupStateId::INVALID){ return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId fgState2Id = reg.FuncGroupState_GetOrCreate("FGSTATE2", fgFG0Id);
    if(fgState2Id == FuncGroupStateId::INVALID){ return StdReturnType::GENERAL_ERROR; }

    FuncGroupStateId fgState3Id = reg.FuncGroupState_GetOrCreate("FGSTATE3", fgFG0Id);
    if(fgState3Id == FuncGroupStateId::INVALID){ return StdReturnType::GENERAL_ERROR; }


    InstanceIf* AppA = reg.getNewInstance();
    if ( nullptr == AppA ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->init("exm_AppA1", "./exm_AppA1") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->AddToFunctionGroupState(fgFG0Id, fgState1Id) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppA->setTimeout(2000, 2000);
    if(AppA->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_check_processdependency_error_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    AppA->setOneShot();
    AppA->reportsProcessState(true);
    if ( reg.registerInstance(AppA) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    
    InstanceIf* AppB = reg.getNewInstance();
    if ( nullptr == AppB ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->init("exm_AppBO", "./exm_AppBO") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->AddToFunctionGroupState(fgFG0Id, fgState1Id) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->AddToFunctionGroupState(fgFG0Id, fgState2Id) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB->setTimeout(4000, 4000);
    AppB->add_dependency(AppA,Dependency::Type::TERMINATED);
    AppB->reportsProcessState(true);
    if(AppB->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_check_processdependency_error_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(AppB) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppC = reg.getNewInstance();
    if ( nullptr == AppC ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->init("exm_AppC1", "./exm_AppC1") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->AddToFunctionGroupState(fgFG0Id, fgState3Id) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppC->setTimeout(2000, 2000);
     if(AppC->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_check_processdependency_error_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    AppC->reportsProcessState(true);
    if ( reg.registerInstance(AppC) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create SM instance
    InstanceIf* AppSM = reg.getNewInstance();
    if ( nullptr == AppSM ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppSM->init("state-manager", "./exm_SM1") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppSM->setRoleAsSM();
    AppSM->setTimeout(2000, 2000);
    if ( AppSM->AddToFunctionGroupState(machineStateId, machineStateStartupId) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppSM->reportsProcessState(true);
    if(AppSM->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_check_processdependency_error_QT:$LD_LIBRARY_PATH") < 0)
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
