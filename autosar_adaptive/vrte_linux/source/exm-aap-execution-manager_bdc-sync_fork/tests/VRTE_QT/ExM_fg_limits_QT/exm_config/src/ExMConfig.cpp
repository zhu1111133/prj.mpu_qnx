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
#include <sys/types.h>
#include <stdlib.h>
#include <unistd.h>

#include "log/Debug.hpp"
#include "ldr/Loader.hpp"

#include "TestSettings.hpp"

namespace exm
{
namespace ldr
{

ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

void setNewLib(char* new_ld_lib){
    char cwd[1024];

    char * env = getenv("LD_LIBRARY_PATH");
    getcwd(cwd, 1024);

    sprintf(new_ld_lib, "LD_LIBRARY_PATH=%s:%s", cwd, env);

}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    char new_ld_lib[1024];
    setNewLib(new_ld_lib);

    printf("%s", new_ld_lib);

    // 1. getenv("LD_LIB_PATH");
    // 2. get cwd
    // 3. sprintf into new_ld_lib, format="%s:%s"

    // Create Function Group MachineState with STARTUP and "Running" states
    FuncGroupId fgidMachineState = reg.FuncGroup_GetOrCreate(
            FuncGroup::MachineFG);
    if (fgidMachineState == FuncGroupId::INVALID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    FuncGroupStateId fgsidStartup = reg.FuncGroupState_GetOrCreate(
            FuncGroupState::STARTUP, fgidMachineState);
    if (fgsidStartup == FuncGroupStateId::INVALID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    FuncGroupStateId fgsidRunning = reg.FuncGroupState_GetOrCreate("Running",
            fgidMachineState);
    if (fgsidRunning == FuncGroupStateId::INVALID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // Create SM instance
    InstanceIf* InstanceSM = reg.getNewInstance();
    if (nullptr == InstanceSM)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (InstanceSM->init("InstanceSM", "./fg_limits") < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    InstanceSM->envars.add_env(new_ld_lib);
    InstanceSM->setTimeout(50000, 50000);
    InstanceSM->setRoleAsSM();
    if (InstanceSM->AddToFunctionGroupState(fgidMachineState, fgsidStartup) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    if (InstanceSM->AddToFunctionGroupState(fgidMachineState, fgsidRunning) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    InstanceSM->reportsProcessState(true);
    if (reg.registerInstance(InstanceSM) < 0)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    {
        //Create state names beforehand
        char fgStateName[utils::MAX_FUNC_GROUP_STATE_PER_FG][32] =
        { 0 };
        for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP_STATE_PER_FG; i++)
        {
            sprintf(fgStateName[i], "fgState_%d", i);
        }

        //Create a large amount of Instances to assign to groups.
        InstanceIf* instanceArray[utils::PROCESS_MAX - 1];
        char appName[utils::PROCESS_MAX - 1][32] =
        { 0 };
        for (uint32_t i = 0; i < utils::PROCESS_MAX - 1; i++)
        {
            sprintf(appName[i], "app_%d", i);
            instanceArray[i] = reg.getNewInstance();
            if (nullptr == instanceArray[i])
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (i % 2 == 0)
            {
                if (instanceArray[i]->init(appName[i], "./periodic_reporting")
                        < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instanceArray[i]->setTimeout(50000, 50000);
            }
            else
            {
                if (instanceArray[i]->init(appName[i],
                        "./one_shot_not_reporting") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                instanceArray[i]->setOneShot();
            }
            instanceArray[i]->envars.add_env(new_ld_lib);
        }

        // Create many dummy FGs and populate with many states. Most will remain empty.
        char fgName[utils::MAX_FUNC_GROUP - 1][32] =
        { 0 };
        FuncGroupId fgid[utils::MAX_FUNC_GROUP - 1];
        FuncGroupStateId fgsid[utils::MAX_FUNC_GROUP_STATE_PER_FG];
        for (uint32_t i = 0; i < utils::MAX_FUNC_GROUP - 1; i++)
        {
            sprintf(fgName[i], "fgName_%d", i);
            fgid[i] = reg.FuncGroup_GetOrCreate(fgName[i]);
            if (fgid[i] == FuncGroupId::INVALID)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            for (uint32_t j = 0; j < utils::MAX_FUNC_GROUP_STATE_PER_FG; j++)
            {
                fgsid[j] = reg.FuncGroupState_GetOrCreate(fgStateName[j],
                        fgid[i]);
                if (fgsid[j] == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        //Add processes to states according to testing scheme

        for (uint32_t i = 0; i < testing::MAX_FG_STATES_TESTED; i++)
        {
            for (uint32_t j = 0; j < (testing::INCREMENT * (i + 1)); j++)
            {
                DEBUG_INFO_F("Adding app %s to state %s of group %s.", appName[j], fgStateName[i], fgName[0]);
                if (instanceArray[j]->AddToFunctionGroupState(fgid[0], fgsid[i])
                        < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        for (uint32_t k = 0; k < testing::MAX_FG_TESTED; k++)
        {
            uint32_t currentAppIdLimit = testing::PROCESSES_IN_FIRST_FG
                    + (k) * testing::MAX_FG_STATES_TESTED;
            for (uint32_t i = 0; i < testing::MAX_FG_STATES_TESTED; i++)
            {

                for (uint32_t j = currentAppIdLimit;
                        j < (i + currentAppIdLimit); j++)
                {
                    DEBUG_INFO_F("Adding app %s to state %s of group %s.", appName[j], fgStateName[i], fgName[k+1]);
                    if (instanceArray[j]->AddToFunctionGroupState(fgid[k + 1],
                            fgsid[i]) < 0)
                    {
                        return StdReturnType::GENERAL_ERROR;
                    }
                }
            }
        }
        //Register all applications:
        for (uint32_t i = 0; i < utils::PROCESS_MAX - 1; i++)
        {

            if (i % 2 == 0)
            {
                instanceArray[i]->reportsProcessState(true);
            }
            else
            {
                instanceArray[i]->reportsProcessState(false);
            }
            if (reg.registerInstance(instanceArray[i]) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }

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
