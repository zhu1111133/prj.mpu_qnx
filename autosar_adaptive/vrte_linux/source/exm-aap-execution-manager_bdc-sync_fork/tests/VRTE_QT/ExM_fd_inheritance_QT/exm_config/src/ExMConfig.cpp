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

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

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
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if(fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid_Startup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid_Startup == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    InstanceIf* AppA = reg.getNewInstance();
    if ( nullptr == AppA ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->init("AppA", "./FdAppA_NotReporting") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    //AppA->set_qnx_secpol_type("supertype"); Story 395292: config of the qnx kernel with some secpol types
    AppA->reportsProcessState(false);
    AppA->setOneShot();
    if ( reg.registerInstance(AppA) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppB = reg.getNewInstance();
    if ( nullptr == AppB ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->init("AppB", "./FdAppB_Reporting") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->add_dependency(AppA, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    //AppB->set_qnx_secpol_type("supertype"); Story 395292: config of the qnx kernel with some secpol types
    AppB->reportsProcessState(true);
    AppB->setOneShot();
    if ( reg.registerInstance(AppB) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppC = reg.getNewInstance();
    if ( nullptr == AppC ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->init("AppC", "./FdAppB_ReportingSM") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->add_dependency(AppB, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    //AppC->set_qnx_secpol_type("supertype"); Story 395292: config of the qnx kernel with some secpol types
    AppC->reportsProcessState(true);
    AppC->setRoleAsSM();
    AppC->setOneShot();
    if ( reg.registerInstance(AppC) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
