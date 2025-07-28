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

    InstanceIf* AppA_NotReporting = reg.getNewInstance();
    if ( nullptr == AppA_NotReporting ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA_NotReporting->init("AppA_NotReporting", "./AppA_NotReporting") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( AppA_NotReporting->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    AppA_NotReporting->reportsProcessState(false);
    AppA_NotReporting->setOneShot();
    if ( reg.registerInstance(AppA_NotReporting) < 0 ) { return StdReturnType::GENERAL_ERROR; }


    // Create r2111 test application instance for C wrapper
    InstanceIf* r2111_exclt_test_app_CWrapper_Inst = reg.getNewInstance();
    if (nullptr == r2111_exclt_test_app_CWrapper_Inst)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    r2111_exclt_test_app_CWrapper_Inst->setTimeout(500, 500);
    if (r2111_exclt_test_app_CWrapper_Inst->init("r2111_exclt_test_app_CWrapper", "./r2111_exclt_test_app_CWrapper") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (r2111_exclt_test_app_CWrapper_Inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (StdReturnType::OK != r2111_exclt_test_app_CWrapper_Inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1))
    {
        DEBUG_ERROR("Could not set scheduling attributes");
        return StdReturnType::GENERAL_ERROR;
    }
    r2111_exclt_test_app_CWrapper_Inst->setOneShot();
    if (r2111_exclt_test_app_CWrapper_Inst->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_exec_client_r2111_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    r2111_exclt_test_app_CWrapper_Inst->reportsProcessState(true);
    if (reg.registerInstance(r2111_exclt_test_app_CWrapper_Inst) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Create r2111 test application instance for reporting testapp
    InstanceIf* r2111_execution_client_test_app_inst = reg.getNewInstance();
    if (nullptr == r2111_execution_client_test_app_inst)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    r2111_execution_client_test_app_inst->setTimeout(500, 500);
    if (r2111_execution_client_test_app_inst->init("r2111_execution_client_test_app", "./r2111_execution_client_test_app") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (r2111_execution_client_test_app_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (r2111_execution_client_test_app_inst->add_dependency(r2111_exclt_test_app_CWrapper_Inst, Dependency::Type::TERMINATED)) 
    { 
        return StdReturnType::GENERAL_ERROR;
    }
    if (r2111_execution_client_test_app_inst->add_dependency(AppA_NotReporting, Dependency::Type::TERMINATED)) 
    { 
        return StdReturnType::GENERAL_ERROR;
    }
    if (StdReturnType::OK != r2111_execution_client_test_app_inst->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) + 1))
    {
        DEBUG_ERROR("Could not set scheduling attributes");
        return StdReturnType::GENERAL_ERROR;
    }
    r2111_execution_client_test_app_inst->setOneShot();
    if (r2111_execution_client_test_app_inst->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_exec_client_r2111_QT:/proc/boot:/lib:/usr/lib:/lib/dll/pci:/opt/vrte/usr/lib") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    };
    r2111_execution_client_test_app_inst->reportsProcessState(true);
    if (reg.registerInstance(r2111_execution_client_test_app_inst) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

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
