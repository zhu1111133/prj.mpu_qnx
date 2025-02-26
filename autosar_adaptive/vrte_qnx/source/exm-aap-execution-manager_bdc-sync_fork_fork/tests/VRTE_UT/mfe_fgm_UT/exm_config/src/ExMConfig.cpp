//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   ExMConfig.cpp
/// @brief  Definition of class ExMConfig
//====================================================================================

#include <stdio.h>

#include "ExMConfig.hpp"

#include "../../MFE_FGM_UT.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"

namespace exm
{
namespace ldr
{

ldr::ExMConfig myloader;
ILoaderControl& getLoaderControl()
{
    return myloader;
}

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    switch (MfeConfig)
    {
        case exm::testing::Config::DoNothing:
        case exm::testing::Config::EmptyInstall:
            break;

        case exm::testing::Config::BasicInstall:
        {
            FuncGroupId funcId = FuncGroupId::INVALID;
            FuncGroupStateId funcStateId = FuncGroupStateId::INVALID;
            // Create FG "MachineFG" and populate it with the "Startup" state
            {

                if ((funcId = reg.FuncGroup_GetOrCreate("/FunctionGroups/MachineFG")) == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcStateId = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Startup", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            InstanceIf* HelloInitInstance = reg.getNewInstance();
            if (nullptr == HelloInitInstance)
            {
                return StdReturnType::GENERAL_ERROR;
            }
            if (HelloInitInstance->init("HelloInitInstance", "./HelloInit") < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->AddToFunctionGroupState(funcId, funcStateId) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::MachineFG:
        {
            // Create FG "MachineFG" and populate it with the "Startup", "Running", "Shutdown" and "Restart" states
            FuncGroupId funcId = FuncGroupId::INVALID;
            FuncGroupStateId funcGrpStateIdStartup = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdRunning = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdShutdown = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdRestart = FuncGroupStateId::INVALID;

            {
                funcId = reg.FuncGroup_GetOrCreate("/FunctionGroups/MachineFG");
                if (funcId == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdStartup = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Startup", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdRunning = reg.FuncGroupState_GetOrCreate("Running", funcId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdShutdown = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Shutdown", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdRestart = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Restart", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Create a "StateManager"
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("StateManager", "/usr/sbin/sm") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdStartup) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdRunning) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdShutdown) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdRestart) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Create a "RandomApp"
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("RandomApp", "/usr/sbin/RandomApp") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdRunning) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Create a "ShutDownManager"
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("ShutDownManager", "/usr/sbin/ShutDownManager") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdShutdown) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Create a "RestartManager"
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("RestartManager", "/usr/sbin/RestartManager") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdRestart) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        break;

        case exm::testing::Config::ExtraFGs:
        {
            // Create FG "MachineFG" and populate it with the "Startup", "Running", "Shutdown" and "Restart" states
            FuncGroupId funcId = FuncGroupId::INVALID;
            FuncGroupStateId funcGrpStateIdStartup = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdRunning = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdShutdown = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdRestart = FuncGroupStateId::INVALID;

            {
                if ((funcId = reg.FuncGroup_GetOrCreate("/FunctionGroups/MachineFG")) == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdStartup = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Startup", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdRunning = reg.FuncGroupState_GetOrCreate("Running", funcId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdShutdown = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Shutdown", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdRestart = reg.FuncGroupState_GetOrCreate("/FunctionGroups/MachineFG/Restart", funcId))
                    == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Create FG "CruiseControl" and populate it with states
            FuncGroupStateId funcGrpStateIdParking = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdCity = FuncGroupStateId::INVALID;
            FuncGroupStateId funcGrpStateIdHighway = FuncGroupStateId::INVALID;
            {
                if ((funcId = reg.FuncGroup_GetOrCreate("CruiseControl")) == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdParking = reg.FuncGroupState_GetOrCreate("Parking", funcId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdCity = reg.FuncGroupState_GetOrCreate("City", funcId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((funcGrpStateIdHighway = reg.FuncGroupState_GetOrCreate("Highway", funcId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Add some apps to FG
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("Perception", "/usr/sbin/perception") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdCity) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdHighway) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("HighwayControl", "/usr/sbin/highway_control") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdHighway) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("NearFieldNavigation", "/usr/sbin/near_field") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(funcId, funcGrpStateIdParking) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            // Create FG "Diagnostics" and populate it with states
            {
                if ((funcId = reg.FuncGroup_GetOrCreate("Diagnostics")) == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (reg.FuncGroupState_GetOrCreate("Workshop", funcId) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (reg.FuncGroupState_GetOrCreate("Idle", funcId) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (reg.FuncGroupState_GetOrCreate("Recording", funcId) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        break;

        case exm::testing::Config::ErrorCases:
        {
            // Create a FG and populate it with the "Startup", "Running", "Shutdown" and "Restart" and some more states
            FuncGroupId testId = FuncGroupId::INVALID;
            FuncGroupId funcIdCruise = FuncGroupId::INVALID;
            FuncGroupStateId stateId = FuncGroupStateId::INVALID;
            FuncGroupStateId stateIdParking = FuncGroupStateId::INVALID;
            {
                if ((testId = reg.FuncGroup_GetOrCreate("TestGroup")) == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                // Register as many states as allowed.
                char buffer[20] = {0};

                for (uint32_t i = 0; i < mfe::MAX_STATES_PER_FG; i++)
                {
                    int ret = sprintf(buffer, "FuncGroupState_%d\n", i);
                    if (ret < 0)
                    {
                        return StdReturnType::GENERAL_ERROR;
                    }
                    if (reg.FuncGroupState_GetOrCreate(buffer, testId) == FuncGroupStateId::INVALID)
                    {
                        return StdReturnType::GENERAL_ERROR;
                    }
                }
                // Next one should fail.
                if (reg.FuncGroupState_GetOrCreate("Too_much", testId) != FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                // Try repeatedly to get existing FuncGroup, should be ok.
                // Make sure the same instance is returned and not a new one.
                FuncGroupId testId2 = reg.FuncGroup_GetOrCreate("TestGroup");
                if (testId != testId2)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                // Try to get existing FuncGroupState, should be ok.
                FuncGroupStateId stateId2 = reg.FuncGroupState_GetOrCreate(buffer, testId);
                if (stateId2 != stateId)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                // Bad: try to add existing state to non-existing FG
                if (reg.FuncGroupState_GetOrCreate(buffer, FuncGroupId::INVALID) != FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                // Bad: try to add non-existing state to non-existing FG
                if (reg.FuncGroupState_GetOrCreate("Some State", testId2) != FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            // Add FG "CruiseControl"
            {
                if ((funcIdCruise = reg.FuncGroup_GetOrCreate("CruiseControl")) == FuncGroupId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((stateIdParking = reg.FuncGroupState_GetOrCreate("Parking", funcIdCruise)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            // Bad: Try to add instance to non-existing groups and states.
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("NearFieldNavigation", "/usr/sbin/near_field") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(testId, FuncGroupStateId::INVALID) >= 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->AddToFunctionGroupState(FuncGroupId::INVALID, FuncGroupStateId::INVALID) >= 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                instance->reportsProcessState(true);
                if (reg.registerInstance(instance) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            // Bad: Add instance to existing group, then try to add it to another.
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("SomeTestApp", "/usr/sbin/test") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if ((stateId = reg.FuncGroupState_GetOrCreate("FuncGroupState_0", testId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                // Shall succeed.
                if (instance->AddToFunctionGroupState(testId, stateId) < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                // Different FunctionGroup. Shall fail (currently).
                if (instance->AddToFunctionGroupState(funcIdCruise, stateIdParking) >= 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
            // Bad: Try to add application to more states than allowed.
            {
                InstanceIf* instance = reg.getNewInstance();
                if (nullptr == instance)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                if (instance->init("SomeTestApp", "/usr/sbin/test") < 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
                // Shall succeed.
                char buffer[20] = {0};
                int rv = -1;
                for (uint32_t i = 0; i < ldr::MAX_FG_STATES_PER_APPLICATION; i++)
                {
                    rv = sprintf(buffer, "FuncGroupState_%d\n", i);
                    if (rv < 0)
                    {
                        return StdReturnType::GENERAL_ERROR;
                    }
                    if ((stateId = reg.FuncGroupState_GetOrCreate(buffer, testId)) == FuncGroupStateId::INVALID)
                    {
                        return StdReturnType::GENERAL_ERROR;
                    }
                    if (instance->AddToFunctionGroupState(testId, stateId) < 0)
                    {
                        return StdReturnType::GENERAL_ERROR;
                    }
                }
                // One more should fail.
                if ((stateId = reg.FuncGroupState_GetOrCreate("FuncGroupState_XX", testId)) == FuncGroupStateId::INVALID)
                {
                    return StdReturnType::GENERAL_ERROR;
                }

                if (instance->AddToFunctionGroupState(testId, stateId) >= 0)
                {
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        break;

        default:
            break;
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
    (void)sch_policy;
    // Priority of the EM
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} // namespace ldr
} // namespace exm
