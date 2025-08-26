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
/// @file   MyLoader.cpp
/// @brief  Definition of class MyLoader
//=============================================================================

#include "ExMConfig.hpp"
#include "ldr/Loader.hpp"

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

namespace exm {
namespace ldr {

MyLoader myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType MyLoader::start(ILoaderRegistrar& reg)
{
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);
    if(fgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    FuncGroupId Myfgid = reg.FuncGroup_GetOrCreate("MyFunctionGroup");
    if(Myfgid == FuncGroupId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId Myfgsid1 = reg.FuncGroupState_GetOrCreate("State1", Myfgid);
    if(Myfgsid1 == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    FuncGroupStateId Myfgsid2 = reg.FuncGroupState_GetOrCreate("State2", Myfgid);
    if(Myfgsid2 == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }


    InstanceIf* InstanceSM = reg.getNewInstance();
    if ( nullptr == InstanceSM ) { return StdReturnType::GENERAL_ERROR; }
    if ( InstanceSM->init("InstanceSM", "./StateManager") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    InstanceSM->reportsProcessState(true);
    InstanceSM->setRoleAsSM();
    if ( InstanceSM->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(InstanceSM) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create instance Process_A
    InstanceIf* Process_A = reg.getNewInstance();
    if (nullptr == Process_A){ return StdReturnType::GENERAL_ERROR; }
    if (Process_A->init("Process_A", "./Process_A") < 0){ return StdReturnType::GENERAL_ERROR; }
    if (Process_A->AddToFunctionGroupState( Myfgid, Myfgsid1) < 0){ return StdReturnType::GENERAL_ERROR; }
    if (Process_A->AddToFunctionGroupState( Myfgid,Myfgsid2) < 0){ return StdReturnType::GENERAL_ERROR; }
    Process_A->setTimeout(4000, 2000);
    Process_A->reportsProcessState(true);
    if (reg.registerInstance(Process_A) < 0){ return StdReturnType::GENERAL_ERROR; }

    //Create instance Process_B
    InstanceIf* Process_B = reg.getNewInstance();
    if (nullptr == Process_B){ return StdReturnType::GENERAL_ERROR; }
    if (Process_B->init("Process_B", "./Process_B") < 0){ return StdReturnType::GENERAL_ERROR; }
    if (Process_B->AddToFunctionGroupState( Myfgid,Myfgsid1) < 0){ return StdReturnType::GENERAL_ERROR; }
    Process_B->setTimeout(4000, 2000);
    Process_B->setOneShot();
    Process_B->reportsProcessState(true);
    if (reg.registerInstance(Process_B) < 0){ return StdReturnType::GENERAL_ERROR; }

    //Create instance Process_C
    InstanceIf* Process_C = reg.getNewInstance();
    if (nullptr == Process_C){ return StdReturnType::GENERAL_ERROR; }
    if (Process_C->init("Process_C", "./Process_C") < 0){ return StdReturnType::GENERAL_ERROR; }
    if (Process_C->AddToFunctionGroupState( Myfgid,Myfgsid2) < 0){ return StdReturnType::GENERAL_ERROR; }
    Process_C->setTimeout(4000, 2000);
    Process_C->reportsProcessState(true);
    if (reg.registerInstance(Process_C) < 0){ return StdReturnType::GENERAL_ERROR; }  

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
