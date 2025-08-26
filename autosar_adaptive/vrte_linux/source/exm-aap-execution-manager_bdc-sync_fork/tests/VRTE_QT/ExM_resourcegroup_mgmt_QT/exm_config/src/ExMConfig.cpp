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
#include "testconfig.hpp"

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

    if(fgid == FuncGroupId::INVALID) return StdReturnType::GENERAL_ERROR;

    FuncGroupStateId fgsid_Startup = reg.FuncGroupState_GetOrCreate(FuncGroupState::STARTUP, fgid);
    if(fgsid_Startup == FuncGroupStateId::INVALID) { return StdReturnType::GENERAL_ERROR; }

    if(StdReturnType::OK != reg.ResourceGroup_SetWindowSize(100))
    {
        DEBUG_ERROR("Setting WindowSize failed.");
        return StdReturnType::GENERAL_ERROR;
    }

    ResourceGroupId rgid_machine = reg.ResourceGroup_GetOrCreate("MachineResourceGroup");
    if(rgid_machine == ResourceGroupId::INVALID) 
    {
        DEBUG_ERROR("Gettting MachineResourceGroup failed.");
        return StdReturnType::GENERAL_ERROR;
    }

    // Creating MAX_RESOURCE_GROUP-1 , default MachineResourceGroup is already created
    char ResGrpName[utils::MAX_RESOURCE_GROUP][utils::RESOURCE_GROUP_NAME_SIZE];

    ResourceGroupId rgid[utils::MAX_RESOURCE_GROUP];

    // index 0 will for MachineResourceGroup
    for (uint32_t i = 1; i < utils::MAX_RESOURCE_GROUP ; i++)
    {
        memset(ResGrpName, 0, sizeof(ResGrpName[i]));
        sprintf(ResGrpName[i], "AppPartition%d", i);

        rgid[i] = reg.ResourceGroup_GetOrCreate(ResGrpName[i]);
        if(rgid[i]== ResourceGroupId::INVALID)
        {
            DEBUG_ERROR_F("Creating partition %s failed.", ResGrpName[i]);
            return StdReturnType::GENERAL_ERROR;
        }

        if (StdReturnType::OK != reg.ResourceGroup_SetBudget(rgid[i], AppPartition_minBudget, AppPartition_maxBudget))
        {
            DEBUG_ERROR_F("Setting budget for %s failed.", ResGrpName[i]);
            return StdReturnType::GENERAL_ERROR;
        }

    }
    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Process A assigned to MachineResourceGroup
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    InstanceIf* process_A_inst = reg.getNewInstance();
    if ( nullptr == process_A_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_A_inst->init("ProcessA_Name", "./rgroup_mgmt_processA") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_A_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if(  process_A_inst->SetResourceGroup(rgid_machine) != StdReturnType::OK ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_A_inst->arguments.add_arg(MachineResourceGroup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    process_A_inst->setOneShot();
    process_A_inst->setTimeout(1000, 1000);
    process_A_inst->reportsProcessState(true);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Process B assigned to AppPartition0
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    InstanceIf* process_B_inst = reg.getNewInstance();
    if ( nullptr == process_B_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_B_inst->init("ProcessB_Name", "./rgroup_mgmt_processB") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_B_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if(  process_B_inst->SetResourceGroup(rgid[1]) != StdReturnType::OK ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_B_inst->arguments.add_arg(ResGrpName[1]) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_B_inst->add_dependency(process_A_inst, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    process_B_inst->setOneShot();
    process_B_inst->setTimeout(1000, 1000);
    process_B_inst->reportsProcessState(true);

    //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Process C assigned to AppPartition1
    /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    InstanceIf* process_C_inst = reg.getNewInstance();
    if ( nullptr == process_C_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_C_inst->init("ProcessC_Name", "./rgroup_mgmt_processC") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_C_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_C_inst->SetResourceGroup(rgid[2]) != StdReturnType::OK ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_C_inst->arguments.add_arg(ResGrpName[2]) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_C_inst->add_dependency(process_B_inst, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    process_C_inst->setOneShot();
    process_C_inst->reportsProcessState(true);
    process_C_inst->setTimeout(1000, 1000);

    InstanceIf* process_D_inst = reg.getNewInstance();
    if ( nullptr == process_D_inst ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_D_inst->init("ProcessD_Name", "./rgroup_mgmt_processD") < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( process_D_inst->AddToFunctionGroupState(fgid, fgsid_Startup) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    //Not assigning to any resource partition, it will be same as ExM partition
    if ( process_D_inst->add_dependency(process_C_inst, exm::ldr::Dependency::Type::TERMINATED) < 0) { return StdReturnType::GENERAL_ERROR; }
    process_D_inst->setOneShot();
    process_D_inst->reportsProcessState(true);
    process_D_inst->setTimeout(1000, 1000);

    if ( reg.registerInstance(process_A_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(process_B_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(process_C_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }
    if ( reg.registerInstance(process_D_inst) < 0 ) { return StdReturnType::GENERAL_ERROR; }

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
    (void) sch_policy;
    (void) sch_param;
    // Use the settings --> set return type as "OK"
    return StdReturnType::NOT_APPLICABLE;
}

} /* namespace */
} /* namespace */
