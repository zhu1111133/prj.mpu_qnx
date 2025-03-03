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

#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

#include "ldr/Loader.hpp"
#include "ExMConfig.hpp"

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

    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

    if(fgsid == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    /* AppA and AppB are both non reporting.
     * AppA has RUNNING dependency on AppB.
     * This test makes sure the RUNNING dependency handling still works with non reporting apps
     */

    InstanceIf* AppA = reg.getNewInstance();
    InstanceIf* AppB = reg.getNewInstance();

    if ( nullptr == AppB ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->init("AppB", "./AppB") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppB->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppB->setTimeout(0, 5);
    AppB->reportsProcessState(false);

    if ( nullptr == AppA ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->init("AppA", "./AppA") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA->add_dependency(AppB, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppA->setTimeout(0, 5);
    AppA->reportsProcessState(false);

    if ( reg.registerInstance(AppA) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(AppB) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    /* create a non reporting and self terminating AppC.
     * AppD depends on the termination of AppC.
     * This test makes sure the TERMINATION dependency handling still works with non reporting apps
     */

    InstanceIf* AppC = reg.getNewInstance();
    if ( nullptr == AppC ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->init("AppC", "./AppC") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppC->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppC->setTimeout(0, 5);
    AppC->reportsProcessState(false);
    AppC->setOneShot();
    if ( reg.registerInstance(AppC) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* AppD = reg.getNewInstance();
    if ( nullptr == AppD ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppD->init("AppD", "./AppD") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppD->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppD->add_dependency(AppC, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppD->setTimeout(0, 5);
    AppD->reportsProcessState(false);
    AppD->setOneShot();
    if ( reg.registerInstance(AppD) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    InstanceIf* AppDummy = reg.getNewInstance();
    if ( nullptr == AppDummy ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppDummy->init("app_dummy", "./NonReportingDependency_completion") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppDummy->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppDummy->add_dependency(AppD, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppDummy->add_dependency(AppA, Dependency::Type::RUNNING) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppDummy->reportsProcessState(true);
    AppDummy->setOneShot();
    if (AppDummy->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_non_reporting_dependency_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( reg.registerInstance(AppDummy) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
    (void) sch_policy;
    // Priority of the EM
    (void) sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
