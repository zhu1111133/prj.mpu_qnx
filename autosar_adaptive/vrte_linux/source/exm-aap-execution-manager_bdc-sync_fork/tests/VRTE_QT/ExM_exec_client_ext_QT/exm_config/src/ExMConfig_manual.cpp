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
#include "TestConfig.hpp"


namespace exm {
namespace ldr {

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    // Create Function Group MachineState with STARTUP
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate(FuncGroup::MachineFG);

    if(fgid == FuncGroupId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid_Startup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid_Startup == FuncGroupStateId::INVALID)
        return StdReturnType::GENERAL_ERROR;

    // Process A
    InstanceIf* process_A_inst = reg.getNewInstance();
    if ( nullptr == process_A_inst ) { return StdReturnType::GENERAL_ERROR; }
    process_A_inst->setTimeout(500, 500);
    if ( process_A_inst->init(ProcessA_Name, "./process_test_app_A") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_A_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    process_A_inst->setOneShot();
    process_A_inst->reportsProcessState(true);
    if(process_A_inst->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_exec_client_ext_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if ( reg.registerInstance(process_A_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    // Process B
    InstanceIf* process_B_inst = reg.getNewInstance();
    if ( nullptr == process_B_inst ) { return StdReturnType::GENERAL_ERROR; }
    process_B_inst->setTimeout(500, 500);
    if ( process_B_inst->init(ProcessB_Name, "./process_test_app_B") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_B_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_B_inst->add_dependency(process_A_inst, Dependency::Type::TERMINATED)) { return StdReturnType::GENERAL_ERROR; }
    if(process_B_inst->envars.add_env("LD_LIBRARY_PATH=/_test_bin_qnx_x86_64/VRTE_QT/ExM_exec_client_ext_QT:$LD_LIBRARY_PATH") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    
    process_B_inst->setOneShot();
    process_B_inst->reportsProcessState(true);
    if ( reg.registerInstance(process_B_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

    return StdReturnType::OK;
}

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    (void) sch_policy;
    (void) sch_param;
    // Use the settings --> set return type as "OK"
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
