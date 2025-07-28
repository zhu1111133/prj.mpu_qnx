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

id_t App_EnterTimeout_id;
id_t App_ExitTimeout_id;
id_t App_ChangeToRunningError_id;
id_t App_ChangeToTerminatingError_id;
id_t App_UnexpectedTermination_id;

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

    // Create Function Groups and states
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if(fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;
    
    FuncGroupStateId fgsid_Startup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid_Startup == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid_Running = reg.FuncGroupState_GetOrCreate("Running", fgid);
    if(fgsid_Running == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupId fgEnterTimeout = reg.FuncGroup_GetOrCreate("fgEnterTimeout");

    if(fgEnterTimeout == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;
    
    FuncGroupStateId fgs_EnterTimeout = reg.FuncGroupState_GetOrCreate("On", fgEnterTimeout);
    if(fgs_EnterTimeout == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupId fgExitTimeout = reg.FuncGroup_GetOrCreate("fgExitTimeout");

    if(fgExitTimeout == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgs_ExitTimeout = reg.FuncGroupState_GetOrCreate("On", fgExitTimeout);
    if(fgs_ExitTimeout == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupId fgChangeToRunningError = reg.FuncGroup_GetOrCreate("fgChangeToRunningError");

    if(fgChangeToRunningError == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgs_ChangeToRunningError = reg.FuncGroupState_GetOrCreate("On", fgChangeToRunningError);
    if(fgs_ChangeToRunningError == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupId fgChangeToTerminatingError = reg.FuncGroup_GetOrCreate("fgChangeToTerminatingError");

    if(fgChangeToTerminatingError == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgs_ChangeToTerminatingError = reg.FuncGroupState_GetOrCreate("On", fgChangeToTerminatingError);
    if(fgs_ChangeToTerminatingError == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupId fgUnexpectedTermination = reg.FuncGroup_GetOrCreate("fgUnexpectedTermination");

    if(fgUnexpectedTermination == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgs_UnexpectedTermination = reg.FuncGroupState_GetOrCreate("On", fgUnexpectedTermination);
    if(fgs_UnexpectedTermination == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create application App_ChangeToRunningError instance
    InstanceIf* App_ChangeToRunningError = reg.getNewInstance();
    if ( nullptr == App_ChangeToRunningError ) { return StdReturnType::GENERAL_ERROR; }
    App_ChangeToRunningError->setTimeout(1500, 1500);
    if ( App_ChangeToRunningError->init("App_ChangeToRunningError", "./App_ChangeToRunningError") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_ChangeToRunningError->reportsProcessState(true);
    if (App_ChangeToRunningError->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( App_ChangeToRunningError->AddToFunctionGroupState(fgChangeToRunningError, fgs_ChangeToRunningError) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(App_ChangeToRunningError) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(App_ChangeToRunningError);
    App_ChangeToRunningError_id = inst->get_dbid();

    // Create application App_ChangeToTerminatingError instance
    InstanceIf* App_ChangeToTerminatingError = reg.getNewInstance();
    if ( nullptr == App_ChangeToTerminatingError ) { return StdReturnType::GENERAL_ERROR; }
    App_ChangeToTerminatingError->setTimeout(1500, 1500);
    if ( App_ChangeToTerminatingError->init("App_ChangeToTerminatingError", "./App_ChangeToTerminatingError") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_ChangeToTerminatingError->reportsProcessState(true);
    if (App_ChangeToTerminatingError->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( App_ChangeToTerminatingError->AddToFunctionGroupState(fgChangeToTerminatingError, fgs_ChangeToTerminatingError) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(App_ChangeToTerminatingError) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(App_ChangeToTerminatingError);
    App_ChangeToTerminatingError_id = inst->get_dbid();


    // Create application App_EnterTimeout instance
    InstanceIf* App_EnterTimeout = reg.getNewInstance();
    if ( nullptr == App_EnterTimeout ) { return StdReturnType::GENERAL_ERROR; }
    App_EnterTimeout->setTimeout(5, 1500);
    if ( App_EnterTimeout->init("App_EnterTimeout", "./App_EnterTimeout") < 0 ) { return StdReturnType::GENERAL_ERROR; }   
    App_EnterTimeout->setOneShot();
    if ( App_EnterTimeout->AddToFunctionGroupState(fgEnterTimeout, fgs_EnterTimeout) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_EnterTimeout->reportsProcessState(true);
    if (App_EnterTimeout->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( reg.registerInstance(App_EnterTimeout) < 0 ) { return StdReturnType::GENERAL_ERROR; }
     // Retrieving dbidl
     inst = reinterpret_cast<Instance*>(App_EnterTimeout);
     App_EnterTimeout_id = inst->get_dbid();

    // Create application App_ExitTimeout instance
    InstanceIf* App_ExitTimeout = reg.getNewInstance();
    if ( nullptr == App_ExitTimeout ) { return StdReturnType::GENERAL_ERROR; }
    App_ExitTimeout->setTimeout(1500, 5);
    if ( App_ExitTimeout->init("App_ExitTimeout", "./App_ExitTimeout") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_ExitTimeout->reportsProcessState(true);
    if (App_ExitTimeout->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( App_ExitTimeout->AddToFunctionGroupState(fgExitTimeout, fgs_ExitTimeout) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(App_ExitTimeout) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(App_ExitTimeout);
    App_ExitTimeout_id = inst->get_dbid();   
    
    // Create application App_UnexpectedTermination instance
    InstanceIf* App_UnexpectedTermination = reg.getNewInstance();
    if ( nullptr == App_UnexpectedTermination ) { return StdReturnType::GENERAL_ERROR; }
    App_UnexpectedTermination->setTimeout(1500, 1500);
    if ( App_UnexpectedTermination->init("App_UnexpectedTermination", "./App_UnexpectedTermination") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_UnexpectedTermination->setOneShot();
    App_UnexpectedTermination->reportsProcessState(true);
    if (App_UnexpectedTermination->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( App_UnexpectedTermination->AddToFunctionGroupState(fgUnexpectedTermination, fgs_UnexpectedTermination) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(App_UnexpectedTermination) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    // Retrieving dbid
    inst = reinterpret_cast<Instance*>(App_UnexpectedTermination);
    App_UnexpectedTermination_id = inst->get_dbid();

    // Create application App_Completion instance
    InstanceIf* App_Completion = reg.getNewInstance();
    if ( nullptr == App_Completion ) { return StdReturnType::GENERAL_ERROR; }
    App_Completion->setTimeout(1500, 1500);
    if ( App_Completion->init("App_Completion", "./App_Completion") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_Completion->setOneShot();
    App_Completion->reportsProcessState(true);
    if (App_Completion->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    if ( App_Completion->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(App_Completion) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create application App_StateManager instance
    InstanceIf* App_StateManager = reg.getNewInstance();
    if ( nullptr == App_StateManager ) { return StdReturnType::GENERAL_ERROR; }
    if ( App_StateManager->init("App_StateManager", "./App_StateManager") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    App_StateManager->reportsProcessState(true);
    if (App_StateManager->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_internal_error_reporting_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    App_StateManager->setRoleAsSM();
    if ( App_StateManager->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( App_StateManager->AddToFunctionGroupState(fgid, fgsid_Running) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(App_StateManager) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
