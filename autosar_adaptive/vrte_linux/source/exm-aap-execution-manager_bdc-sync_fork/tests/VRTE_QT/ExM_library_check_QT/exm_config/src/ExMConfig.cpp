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

#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>

#include "ldr/Loader.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace ldr
{

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

void setNewLib(char* new_ld_lib)
{
    char cwd[1024];

    char * env = getenv("LD_LIBRARY_PATH");
    getcwd(cwd, 1024);

    sprintf(new_ld_lib, "LD_LIBRARY_PATH=%s:%s", env, cwd);
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    char new_ld_lib[1024];
    setNewLib(new_ld_lib);

    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if(fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);

    if(fgsid == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Create test application instance
    InstanceIf* lib_check_test_app_inst = reg.getNewInstance();
    if (nullptr == lib_check_test_app_inst)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    lib_check_test_app_inst->setTimeout(5000, 5000);
    if (lib_check_test_app_inst->init("lib_check_test_app", "./lib_check_test_app") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (lib_check_test_app_inst->AddToFunctionGroupState(fgid, fgsid) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (StdReturnType::OK != lib_check_test_app_inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1))
    {
        DEBUG_ERROR("Could not set scheduling attributes");
        return StdReturnType::GENERAL_ERROR;
    }
    lib_check_test_app_inst->setOneShot();
    lib_check_test_app_inst->reportsProcessState(true);
    if (lib_check_test_app_inst->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_library_check_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (reg.registerInstance(lib_check_test_app_inst) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Create one shot application instance
    InstanceIf* Standalone_app = reg.getNewInstance();
    if ( nullptr == Standalone_app ) { return StdReturnType::GENERAL_ERROR; }
    if ( Standalone_app->init("Standalone_app", "./Standalone_app") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( Standalone_app->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    Standalone_app->reportsProcessState(false);
    
    if (Standalone_app->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_library_check_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    Standalone_app->setOneShot();
    if ( reg.registerInstance(Standalone_app) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create one shot application instance
    InstanceIf* ExM_library_check_QT_inst = reg.getNewInstance();
    if ( nullptr == ExM_library_check_QT_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( ExM_library_check_QT_inst->init("ExM_library_check_QT", "./ExM_library_check_QT") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( ExM_library_check_QT_inst->AddToFunctionGroupState(fgid, fgsid) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    ExM_library_check_QT_inst->reportsProcessState(false);
    ExM_library_check_QT_inst->setOneShot();
    ExM_library_check_QT_inst->add_dependency(lib_check_test_app_inst, ldr::Dependency::Type::TERMINATED);
    ExM_library_check_QT_inst->add_dependency(Standalone_app, ldr::Dependency::Type::TERMINATED);
    if ( reg.registerInstance(ExM_library_check_QT_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
    (void)sch_policy;
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */