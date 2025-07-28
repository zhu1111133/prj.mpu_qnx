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
    if(fgsid_Startup == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }
    
    // This is the way the applications are installed:
    // ========================================================
    // /tests
    //   |
    //      /ExM_cwd_QT
    //          |
    //              .exmd
    //              .root_app
    //              .root_app_absoluteCWDpath
    //              /subfolder_1
    //                  |
    //                      .subfolder_1_app
    //                      /subsubfolder_2
    //                          |
    //                              .subsubfolder_2_app
    // ========================================================

    InstanceIf* root_app_inst = reg.getNewInstance();
    if ( nullptr == root_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( root_app_inst->init("root_app", "./root_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( root_app_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    root_app_inst->reportsProcessState(true);
    root_app_inst->setOneShot();
    if ( reg.registerInstance(root_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* root_app_absoluteCWDpath_inst = reg.getNewInstance();
    if ( nullptr == root_app_absoluteCWDpath_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( root_app_absoluteCWDpath_inst->init("root_app_absoluteCWDpath", "/_test_bin_qnx_x86_64/VRTE_QT/ExM_cwd_QT/root_app_absoluteCWDpath") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( root_app_absoluteCWDpath_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    root_app_absoluteCWDpath_inst->reportsProcessState(true);
    root_app_absoluteCWDpath_inst->setOneShot();
    if ( reg.registerInstance(root_app_absoluteCWDpath_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    InstanceIf* subfolder_1_app_inst = reg.getNewInstance();
    if ( nullptr == subfolder_1_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_1_app_inst->init("subfolder_1_app", "subfolder_1/subfolder_1_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( subfolder_1_app_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    subfolder_1_app_inst->reportsProcessState(true);
    subfolder_1_app_inst->setOneShot();
    if ( reg.registerInstance(subfolder_1_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Instance in a sub-sub-directory
    InstanceIf* subsubfolder_2_app_inst = reg.getNewInstance();
    if ( nullptr == subsubfolder_2_app_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( subsubfolder_2_app_inst->init("subsubfolder_app", "subfolder_1/subsubfolder_2/subsubfolder_2_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( subsubfolder_2_app_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    subsubfolder_2_app_inst->reportsProcessState(true);
    subsubfolder_2_app_inst->setOneShot();
    if ( reg.registerInstance(subsubfolder_2_app_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Create SM instance
    InstanceIf* test_complete_app = reg.getNewInstance();
    if (nullptr == test_complete_app){    return StdReturnType::GENERAL_ERROR;}
    if (test_complete_app->init("test_complete_app", "./sub_dir_integration_test") < 0) { return StdReturnType::GENERAL_ERROR;}
    test_complete_app->setTimeout(500, 500);
    if (test_complete_app->AddToFunctionGroupState( fgid, fgsid_Startup) < 0) { return StdReturnType::GENERAL_ERROR; }
    test_complete_app->reportsProcessState(true);

    if ( test_complete_app->add_dependency(root_app_inst, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_complete_app->add_dependency(root_app_absoluteCWDpath_inst, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_complete_app->add_dependency(subfolder_1_app_inst, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( test_complete_app->add_dependency(subsubfolder_2_app_inst, Dependency::Type::TERMINATED) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if (reg.registerInstance(test_complete_app) < 0){ return StdReturnType::GENERAL_ERROR; }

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
