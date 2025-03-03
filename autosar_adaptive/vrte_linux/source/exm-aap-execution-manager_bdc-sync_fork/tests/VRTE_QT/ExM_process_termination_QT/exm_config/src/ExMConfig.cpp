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
#include "ldr/Instance.hpp"
#include "ldr/InstanceIf.hpp"
#include "ldr/Loader.hpp"

id_t appA_id;
id_t appB_id;
id_t appC_id;
id_t appD_id;
id_t appE_id;

namespace exm {
namespace ldr {

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    Instance* inst = nullptr;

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

    // Create application appA instance
    InstanceIf* appA = reg.getNewInstance();
    if ( nullptr == appA ) { return StdReturnType::GENERAL_ERROR; }
    appA->setTimeout(1500, 1500);
    if ( appA->init("appA", "./appA") < 0 ) { return StdReturnType::GENERAL_ERROR; }   
    appA->setOneShot();
    if ( appA->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    appA->reportsProcessState(false);
    if ( reg.registerInstance(appA) < 0 ) { return StdReturnType::GENERAL_ERROR; }
     // Retrieving dbid
     inst = reinterpret_cast<Instance*>(appA);
     appA_id = inst->get_dbid();

    // Create application appB instance
    InstanceIf* appB = reg.getNewInstance();
    if ( nullptr == appB ) { return StdReturnType::GENERAL_ERROR; }
    appB->setTimeout(1500, 1500);
    if ( appB->init("appB", "./appB") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    appB->setOneShot();
    appB->reportsProcessState(false);
    if ( appB->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(appB) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(appB);
    appB_id = inst->get_dbid();

    // Create application appC instance
    InstanceIf* appC = reg.getNewInstance();
    if ( nullptr == appC) { return StdReturnType::GENERAL_ERROR; }
    appC->setTimeout(1500, 1500);
    if ( appC->init("appC", "./appC") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    appC->setOneShot();
    appC->reportsProcessState(false);
    if ( appC->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(appC) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(appC);
    appC_id = inst->get_dbid();

    // Create application appD instance
    InstanceIf* appD = reg.getNewInstance();
    if ( nullptr == appD ) { return StdReturnType::GENERAL_ERROR; }
    appD->setTimeout(1500, 1500);
    if ( appD->init("appD", "./appD") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    appD->setOneShot();
    appD->reportsProcessState(true);
    appD->add_dependency(appC, Dependency::Type::TERMINATED);
    if ( appD->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(appD) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(appD);
    appD_id = inst->get_dbid();

    // Create application appE instance
    InstanceIf* appE = reg.getNewInstance();
    if ( nullptr == appE) { return StdReturnType::GENERAL_ERROR; }
    appE->setTimeout(1500, 1500);
    if ( appE->init("appE", "./appE") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    appE->setOneShot();
    appE->reportsProcessState(false);
    if ( appE->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(appE) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(appE);
    appE_id = inst->get_dbid();

    // Create application appF instance
    InstanceIf* appF = reg.getNewInstance();
    if ( nullptr == appF ) { return StdReturnType::GENERAL_ERROR; }
    appF->setTimeout(1500, 1500);
    if ( appF->init("appF", "./appF") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    appF->setOneShot();
    appF->reportsProcessState(true);
    if ( appF->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(appF) < 0 ) { return StdReturnType::GENERAL_ERROR; }
 

    // Create application StateManager instance
    InstanceIf* StateManager = reg.getNewInstance();
    if ( nullptr == StateManager ) { return StdReturnType::GENERAL_ERROR; }
    if ( StateManager->init("StateManager", "./StateManager") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    StateManager->reportsProcessState(true);
    StateManager->setRoleAsSM();
    if ( StateManager->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( StateManager->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(StateManager) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
    (void)sch_policy;
    // Priority of the EM
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
