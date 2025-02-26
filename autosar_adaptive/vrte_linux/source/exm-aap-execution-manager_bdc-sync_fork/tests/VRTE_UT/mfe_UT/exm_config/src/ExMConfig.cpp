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

#include "mfe/ManifestFrontEndConfig.hpp"
#include "log/Debug.hpp"

#include "../../ManifestFrontEnd_Alt_UT.hpp"

exm::testing::Config MfeConfig;

namespace exm
{
namespace ldr
{

ExMConfig configloader;
ILoaderControl& getLoaderControl() { return configloader; }

StdReturnType ExMConfig::start(ILoaderRegistrar& reg)
{
    switch (MfeConfig)
    {
        case exm::testing::Config::DoNothing:
            break;
        case exm::testing::Config::EmptyInstall:
            break;
        case exm::testing::Config::BasicInstall:
        {
            InstanceIf* pipe_instance = reg.getNewInstance();

            if (nullptr == pipe_instance)
            {
                DEBUG_ERROR("pipe: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (pipe_instance->init(
                    "pipe",          // name of the instance
                    "/usr/sbin/pipe" // path to the executable
                    )
                < 0)
            {
                DEBUG_ERROR("pipe: Could not init instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // "-d" will prevent the server to daemonize.
            if (pipe_instance->arguments.add_arg("-d") < 0)
            {
                DEBUG_ERROR("pipe: Could not add arguments\n");
                return StdReturnType::GENERAL_ERROR;
            }

            pipe_instance->reportsProcessState(true);
            if (reg.registerInstance(pipe_instance) < 0)
            {
                DEBUG_ERROR("pipe: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_Default_AppInfo:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();

            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->init("HelloInitInstance", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_OverrideInstance:
        {
            InstanceIf* HelloInitInstance1 = reg.getNewInstance();
            InstanceIf* HelloInitInstance2 = reg.getNewInstance();
            InstanceIf* HelloInitInstance3 = reg.getNewInstance();

            if (nullptr == HelloInitInstance1)
            {
                printf("HelloInit1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (nullptr == HelloInitInstance2)
            {
                printf("HelloInit2: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (nullptr == HelloInitInstance3)
            {
                printf("HelloInit3: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance1->init("HelloInitInstance1", "./HelloInit") < 0)
            {
                printf("HelloInit1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (HelloInitInstance2->init("HelloInitInstance2", "./HelloInit") < 0)
            {
                printf("HelloInit2: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (HelloInitInstance3->init("HelloInitInstance3", "./HelloInit") < 0)
            {
                printf("HelloInit3: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance1->reportsProcessState(true);
            HelloInitInstance2->reportsProcessState(true);
            HelloInitInstance3->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance1) < 0)
            {
                printf("HelloInitInstance1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (reg.registerInstance(HelloInitInstance2) < 0)
            {
                printf("HelloInitInstance2: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (reg.registerInstance(HelloInitInstance3) < 0)
            {
                printf("HelloInitInstance3: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_DuplicateInstanceName:
        {
            InstanceIf* HelloInitInstance1 = reg.getNewInstance();
            InstanceIf* HelloInitInstance2 = reg.getNewInstance();

            if (nullptr == HelloInitInstance1)
            {
                printf("HelloInit1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (nullptr == HelloInitInstance2)
            {
                printf("HelloInit2: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance1->init("HelloInitInstance", "./HelloInit") < 0)
            {
                printf("HelloInit1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (HelloInitInstance2->init("HelloInitInstance", "./HelloInit") < 0)
            {
                printf("HelloInit2: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance1->reportsProcessState(true);
            HelloInitInstance2->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance1) < 0)
            {
                printf("HelloInitInstance1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (reg.registerInstance(HelloInitInstance2) < 0)
            {
                printf("HelloInitInstance2: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall_SetOneShot:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();

            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->init("HelloInitInstance", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Setting appInfo isOneShot to true
            HelloInitInstance->setOneShot();

            HelloInitInstance->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall_SetNotReporting:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();

            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->init("HelloInitInstance", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance->reportsProcessState(false);

            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();
            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->init("HelloInitInstance", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Setting appInfo isOneShot to true
            HelloInitInstance->setOneShot();
            HelloInitInstance->reportsProcessState(false);

            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }

        break;
        case exm::testing::Config::AppInstall_SetAppRoleEarlyProcess:
        {
            InstanceIf* pipe_instance = reg.getNewInstance();
            if (nullptr == pipe_instance)
            {
                DEBUG_ERROR("pipe: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (pipe_instance->init("pipe", "/usr/sbin/pipe") < 0)
            {
                DEBUG_ERROR("pipe: Could not init instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
            // "-d" will prevent the server to daemonize.
            if (pipe_instance->arguments.add_arg("-d") < 0)
            {
                DEBUG_ERROR("pipe: Could not add arguments\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as EARLY_PROCESS
            pipe_instance->setRoleAsEarlyProcess();
            pipe_instance->reportsProcessState(true);
            if (reg.registerInstance(pipe_instance) < 0)
            {
                DEBUG_ERROR("pipe: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_SetAppRoleECUCFG:
        {
            InstanceIf* InstanceECUCFG = reg.getNewInstance();
            if (nullptr == InstanceECUCFG)
            {
                DEBUG_ERROR("InstanceECUCFG: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (InstanceECUCFG->init("InstanceECUCFG", "./HelloInit") < 0)
            {
                DEBUG_ERROR("InstanceECUCFG: Could not init instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as ECUCFG
            InstanceECUCFG->setRoleAsECUCFG();
            InstanceECUCFG->reportsProcessState(true);
            if (reg.registerInstance(InstanceECUCFG) < 0)
            {
                DEBUG_ERROR("InstanceECUCFG: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall_SetAppRolePHM:
        {
            InstanceIf* InstancePHM = reg.getNewInstance();
            if (nullptr == InstancePHM)
            {
                DEBUG_ERROR("InstancePHM: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (InstancePHM->init("InstancePHM", "./HelloInit") < 0)
            {
                DEBUG_ERROR("InstancePHM: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as PHM
            InstancePHM->setRoleAsPHM();
            InstancePHM->reportsProcessState(true);
            if (reg.registerInstance(InstancePHM) < 0)
            {
                DEBUG_ERROR("InstancePHM: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall_SetAppRoleSM:
        {
            InstanceIf* InstanceSM = reg.getNewInstance();
            if (nullptr == InstanceSM)
            {
                DEBUG_ERROR("InstanceSM: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (InstanceSM->init("InstanceSM", "./HelloInit") < 0)
            {
                DEBUG_ERROR("InstanceSM: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            InstanceSM->setRoleAsSM();
            InstanceSM->reportsProcessState(true);
            if (reg.registerInstance(InstanceSM) < 0)
            {
                DEBUG_ERROR("InstanceSM: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_SetAppRoleIntegration:
        {
            // Instance1 appRole SM
            InstanceIf* InstanceSM = reg.getNewInstance();
            if (nullptr == InstanceSM)
            {
                DEBUG_ERROR("InstanceSM: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (InstanceSM->init("InstanceSM", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            InstanceSM->setRoleAsSM();
            InstanceSM->reportsProcessState(true);
            if (reg.registerInstance(InstanceSM) < 0)
            {
                DEBUG_ERROR("InstanceSM: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance2 - appRole PHM
            InstanceIf* InstancePHM = reg.getNewInstance();
            if (nullptr == InstancePHM)
            {
                DEBUG_ERROR("InstancePHM: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (InstancePHM->init("InstancePHM", "./HelloInit") < 0)
            {
                DEBUG_ERROR("InstancePHM: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as PHM
            InstancePHM->setRoleAsPHM();
            InstancePHM->reportsProcessState(true);
            if (reg.registerInstance(InstancePHM) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Pipe InstanceIf appRole EARLY_PROCESS
            InstanceIf* pipe_instance = reg.getNewInstance();
            if (nullptr == pipe_instance)
            {
                DEBUG_ERROR("pipe: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (pipe_instance->init("pipe", "/usr/sbin/pipe") < 0)
            {
                DEBUG_ERROR("pipe: Could not init instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
            // "-d" will prevent the server to daemonize.
            if (pipe_instance->arguments.add_arg("-d") < 0)
            {
                DEBUG_ERROR("pipe: Could not add arguments\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as EARLY_PROCESS
            pipe_instance->setRoleAsEarlyProcess();
            pipe_instance->reportsProcessState(true);
            if (reg.registerInstance(pipe_instance) < 0)
            {
                DEBUG_ERROR("pipe: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall5_SetAppRoleSM:
        {
            // Instance_01
            InstanceIf* Instance_01 = reg.getNewInstance();
            if (nullptr == Instance_01)
            {
                DEBUG_ERROR("Instance_01: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_01->init("Instance_01", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_01: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_01->setRoleAsSM();
            Instance_01->reportsProcessState(true);
            if (reg.registerInstance(Instance_01) < 0)
            {
                DEBUG_ERROR("Instance_01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_02
            InstanceIf* Instance_02 = reg.getNewInstance();
            if (nullptr == Instance_02)
            {
                DEBUG_ERROR("Instance_02: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_02->init("Instance_02", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_02: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_02->setRoleAsSM();
            Instance_02->reportsProcessState(true);
            if (reg.registerInstance(Instance_02) < 0)
            {
                DEBUG_ERROR("Instance_02: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_03
            InstanceIf* Instance_03 = reg.getNewInstance();
            if (nullptr == Instance_03)
            {
                DEBUG_ERROR("Instance_03 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_03->init("Instance_03", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_03: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_03->setRoleAsSM();
            Instance_03->reportsProcessState(true);
            if (reg.registerInstance(Instance_03) < 0)
            {
                DEBUG_ERROR("Instance_03: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_04
            InstanceIf* Instance_04 = reg.getNewInstance();
            if (nullptr == Instance_04)
            {
                DEBUG_ERROR("Instance_04 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_04->init("Instance_04", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_04: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_04->setRoleAsSM();
            Instance_04->reportsProcessState(true);
            if (reg.registerInstance(Instance_04) < 0)
            {
                DEBUG_ERROR("Instance_04: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_05
            InstanceIf* Instance_05 = reg.getNewInstance();
            if (nullptr == Instance_05)
            {
                DEBUG_ERROR("Instance_05 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_05->init("Instance_05", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_05: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_05->setRoleAsSM();
            Instance_05->reportsProcessState(true);
            if (reg.registerInstance(Instance_05) < 0)
            {
                DEBUG_ERROR("Instance_05: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_06_GetAppRoleSM_05:
        {
            // Instance_06
            InstanceIf* Instance_06 = reg.getNewInstance();
            if (nullptr == Instance_06)
            {
                DEBUG_ERROR("Instance_06: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_06->init("Instance_06", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_01: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_06->setRoleAsSM();
            Instance_06->reportsProcessState(true);
            if (reg.registerInstance(Instance_06) < 0)
            {
                DEBUG_ERROR("Instance_01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_07
            InstanceIf* Instance_07 = reg.getNewInstance();
            if (nullptr == Instance_07)
            {
                DEBUG_ERROR("Instance_07: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_07->init("Instance_07", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_02: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_07->setRoleAsSM();
            Instance_07->reportsProcessState(true);
            if (reg.registerInstance(Instance_07) < 0)
            {
                DEBUG_ERROR("Instance_07: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_08
            InstanceIf* Instance_08 = reg.getNewInstance();
            if (nullptr == Instance_08)
            {
                DEBUG_ERROR("Instance_08 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_08->init("Instance_08", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_08: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_08->setRoleAsSM();
            Instance_08->reportsProcessState(true);
            if (reg.registerInstance(Instance_08) < 0)
            {
                DEBUG_ERROR("Instance_08: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_09
            InstanceIf* Instance_09 = reg.getNewInstance();
            if (nullptr == Instance_09)
            {
                DEBUG_ERROR("Instance_09 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_09->init("Instance_09", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_04: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_09->setRoleAsSM();
            Instance_09->reportsProcessState(true);
            if (reg.registerInstance(Instance_09) < 0)
            {
                DEBUG_ERROR("Instance_09: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_10
            InstanceIf* Instance_10 = reg.getNewInstance();
            if (nullptr == Instance_10)
            {
                DEBUG_ERROR("Instance_10 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_10->init("Instance_10", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_10: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_10->setRoleAsSM();
            Instance_10->reportsProcessState(true);
            if (reg.registerInstance(Instance_10) < 0)
            {
                DEBUG_ERROR("Instance_05: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }

            // Instance_11
            InstanceIf* Instance_11 = reg.getNewInstance();
            if (nullptr == Instance_11)
            {
                DEBUG_ERROR("Instance_11 Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (Instance_11->init("Instance_11", "./HelloInit") < 0)
            {
                DEBUG_ERROR("Instance_06: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM
            Instance_11->setRoleAsSM();
            Instance_11->reportsProcessState(true);
            if (reg.registerInstance(Instance_11) < 0)
            {
                DEBUG_ERROR("Instance_11: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall_SetMultipleAppRole:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();
            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (HelloInitInstance->init("HelloInitInstance", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting appRole as SM. PHM and EarlyProcess
            HelloInitInstance->setRoleAsSM();
            HelloInitInstance->setRoleAsPHM();
            HelloInitInstance->setRoleAsEarlyProcess();
            HelloInitInstance->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::AppInstall_SimpleDependencies:
        {
            // Test1: A needs B RUNNING
            {
                InstanceIf* appB = reg.getNewInstance();
                if (nullptr == appB)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appB->init("appB", "./appB") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                appB->reportsProcessState(true);
                if (reg.registerInstance(appB) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }

                InstanceIf* appA = reg.getNewInstance();
                if (nullptr == appA)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appA->init("appA", "./appA") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appA->add_dependency(appB, Dependency::Type::RUNNING) < 0)
                {
                    DEBUG_ERROR("Could not add dependency");
                    return StdReturnType::GENERAL_ERROR;
                }
                appA->reportsProcessState(true);
                if (reg.registerInstance(appA) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Test2: C needs D TERMINATED
            {
                InstanceIf* appD = reg.getNewInstance();
                if (nullptr == appD)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appD->init("appD", "./appD") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                appD->setOneShot();
                appD->reportsProcessState(true);
                if (reg.registerInstance(appD) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }

                InstanceIf* appC = reg.getNewInstance();
                if (nullptr == appC)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appC->init("appC", "./appC") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appC->add_dependency(appD, Dependency::Type::TERMINATED) < 0)
                {
                    DEBUG_ERROR("Could not add dependency");
                    return StdReturnType::GENERAL_ERROR;
                }
                appC->reportsProcessState(true);
                if (reg.registerInstance(appC) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Test3: E needs F TERMINATED, but F is not one-shot
            {
                InstanceIf* appF = reg.getNewInstance();
                if (nullptr == appF)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appF->init("appF", "./appF") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                appF->reportsProcessState(true);
                if (reg.registerInstance(appF) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }

                InstanceIf* appE = reg.getNewInstance();
                if (nullptr == appE)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appE->init("appE", "./appE") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appE->add_dependency(appF, Dependency::Type::TERMINATED) >= 0)
                {
                    DEBUG_ERROR("Could not add dependency");
                    return StdReturnType::GENERAL_ERROR;
                }
                appE->reportsProcessState(true);
                if (reg.registerInstance(appE) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        break;

        case exm::testing::Config::AppInstall_MFEdependenciesBoundary:
        {
            InstanceIf* resolvedApps[mfe::RESOLVER_MAX + 1];
            InstanceIf* dependentApps[mfe::DEPENDENCY_MAX + 1];
            InstanceIf* appA;

            // Register resolver of appA
            for (uint32_t i = 0; i < mfe::DEPENDENCY_MAX + 1; i++)
            {
                char name[100];
                sprintf(name, "resolver%u", i);
                dependentApps[i] = reg.getNewInstance();
                if (nullptr == dependentApps[i])
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (dependentApps[i]->init(name, "./some path") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                dependentApps[i]->setOneShot();
                dependentApps[i]->reportsProcessState(true);
                if (reg.registerInstance(dependentApps[i]) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Register A
            {
                appA = reg.getNewInstance();
                if (nullptr == appA)
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appA->init("appA", "./appA") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                for (uint32_t i = 0; i < mfe::DEPENDENCY_MAX; i++)
                {
                    if (appA->add_dependency(dependentApps[i], Dependency::Type::TERMINATED) < 0)
                    {
                        DEBUG_ERROR("Could not add dependency");
                        return StdReturnType::GENERAL_ERROR;
                    }
                }

                // try to add one more, this should fail
                if (appA->add_dependency(
                        dependentApps[mfe::DEPENDENCY_MAX], Dependency::Type::TERMINATED)
                    == 0)
                {
                    DEBUG_ERROR("Could not add dependency");
                    return StdReturnType::GENERAL_ERROR;
                }

                appA->reportsProcessState(true);
                if (reg.registerInstance(appA) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // Register
            for (uint32_t i = 0; i < mfe::RESOLVER_MAX; i++)
            {
                char name[100];
                sprintf(name, "dependency%u", i);
                resolvedApps[i] = reg.getNewInstance();
                if (nullptr == resolvedApps[i])
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (resolvedApps[i]->init(name, "./some path") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (resolvedApps[i]->add_dependency(appA, Dependency::Type::RUNNING) < 0)
                {
                    DEBUG_ERROR("Could not add dependency");
                    return StdReturnType::GENERAL_ERROR;
                }
                resolvedApps[i]->reportsProcessState(true);
                if (reg.registerInstance(resolvedApps[i]) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            // try to add one more, this should fail
            {
                char name[100];
                sprintf(name, "dependency%u", mfe::RESOLVER_MAX);
                resolvedApps[mfe::RESOLVER_MAX] = reg.getNewInstance();
                if (nullptr == resolvedApps[mfe::RESOLVER_MAX])
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (resolvedApps[mfe::RESOLVER_MAX]->init(name, "./some path") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (resolvedApps[mfe::RESOLVER_MAX]->add_dependency(appA, Dependency::Type::RUNNING)
                    == 0)
                {
                    DEBUG_ERROR("Could not add dependency");
                    return StdReturnType::GENERAL_ERROR;
                }
                resolvedApps[mfe::RESOLVER_MAX]->reportsProcessState(true);
                if (reg.registerInstance(resolvedApps[mfe::RESOLVER_MAX]) < 0)
                {
                    DEBUG_ERROR("Could not register instance \n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }
        }
        break;

        case exm::testing::Config::Instance_ValidExecutable:
        {
            InstanceIf* TestExe01 = reg.getNewInstance();
            if (nullptr == TestExe01)
            {
                DEBUG_ERROR("TestExe01: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestExe01->init("TestExe01", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestExe01: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestExe01->reportsProcessState(true);
            if (reg.registerInstance(TestExe01) < 0)
            {
                DEBUG_ERROR("TestExe01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_EmptyExeName:
        {
            InstanceIf* TestExe02 = reg.getNewInstance();
            if (nullptr == TestExe02)
            {
                DEBUG_ERROR("TestExe02: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestExe02->init("TestExe02", "") < 0)
            {
                DEBUG_ERROR("TestExe02: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestExe02->reportsProcessState(true);
            if (reg.registerInstance(TestExe02) < 0)
            {
                DEBUG_ERROR("TestExe02: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_InvalidPathCwd:
        {
            InstanceIf* TestPathCwd = reg.getNewInstance();
            if (nullptr == TestPathCwd)
            {
                DEBUG_ERROR("TestPathCwd: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestPathCwd->init("TestPathCwd", nullptr) < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestPathCwd->reportsProcessState(true);
            if (reg.registerInstance(TestPathCwd) < 0)
            {
                DEBUG_ERROR("TestPathCwd: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_ValidPath:
        {
            InstanceIf* TestPath01 = reg.getNewInstance();
            if (nullptr == TestPath01)
            {
                DEBUG_ERROR("TestPath01: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestPath01->init("TestPath01", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestPath01->reportsProcessState(true);
            if (reg.registerInstance(TestPath01) < 0)
            {
                DEBUG_ERROR("TestPath01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_EmptyPath:
        {
            InstanceIf* TestPath02 = reg.getNewInstance();
            if (nullptr == TestPath02)
            {
                DEBUG_ERROR("TestPath02: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestPath02->init("TestPath02", "") < 0)
            {
                DEBUG_ERROR("TestPath02: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestPath02->reportsProcessState(true);
            if (reg.registerInstance(TestPath02) < 0)
            {
                DEBUG_ERROR("TestPath02: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_WdSubfolder_01:
        {
            InstanceIf* TestWd01 = reg.getNewInstance();
            if (nullptr == TestWd01)
            {
                DEBUG_ERROR("TestWd01: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestWd01->init("TestWd01", "subfolder/HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestWd01->reportsProcessState(true);
            if (reg.registerInstance(TestWd01) < 0)
            {
                DEBUG_ERROR("TestPath01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_WdSubfolder_02:
        {
            InstanceIf* TestWd02 = reg.getNewInstance();
            if (nullptr == TestWd02)
            {
                DEBUG_ERROR("TestWd02: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestWd02->init("TestWd02", "/subfolder/HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestWd02->reportsProcessState(true);
            if (reg.registerInstance(TestWd02) < 0)
            {
                DEBUG_ERROR("TestPath01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_WdNoSlash:
        {
            InstanceIf* TestWd03 = reg.getNewInstance();
            if (nullptr == TestWd03)
            {
                DEBUG_ERROR("TestWd03: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestWd03->init("TestWd03", "HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestWd03->reportsProcessState(true);
            if (reg.registerInstance(TestWd03) < 0)
            {
                DEBUG_ERROR("TestPath01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_WdFalseSlash:
        {
            InstanceIf* TestWd04 = reg.getNewInstance();
            if (nullptr == TestWd04)
            {
                DEBUG_ERROR("TestWd04: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestWd04->init("TestWd04", "/HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestWd04->reportsProcessState(true);
            if (reg.registerInstance(TestWd04) < 0)
            {
                DEBUG_ERROR("TestPath01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_WdSmallBuffer:
        {
            InstanceIf* TestWd05 = reg.getNewInstance();
            if (nullptr == TestWd05)
            {
                DEBUG_ERROR("TestWd05: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestWd05->init("TestWd05", "subfolder/HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestWd05->reportsProcessState(true);
            if (reg.registerInstance(TestWd05) < 0)
            {
                DEBUG_ERROR("TestPath01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_NoArg:
        {
            InstanceIf* TestArg01 = reg.getNewInstance();
            if (nullptr == TestArg01)
            {
                DEBUG_ERROR("TestArg01: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg01->init("TestArg01", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestArg01: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            TestArg01->reportsProcessState(true);
            if (reg.registerInstance(TestArg01) < 0)
            {
                DEBUG_ERROR("TestArg01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_ArgEmpty:
        {
            InstanceIf* TestArg02 = reg.getNewInstance();
            if (nullptr == TestArg02)
            {
                DEBUG_ERROR("TestArg02: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg02->init("TestArg02", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg02->arguments.add_arg("") < 0)
            {
                DEBUG_ERROR("TestArg02: Added argument where not expected\n");
                return StdReturnType::GENERAL_ERROR;
            }

            TestArg02->reportsProcessState(true);
            if (reg.registerInstance(TestArg02) < 0)
            {
                DEBUG_ERROR("TestArg02: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_SingleArg:
        {
            InstanceIf* TestArg03 = reg.getNewInstance();
            if (nullptr == TestArg03)
            {
                DEBUG_ERROR("TestArg03: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg03->init("TestArg03", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg03->arguments.add_arg("somearg") < 0)
            {
                DEBUG_ERROR("TestArg03: Added argument where not expected\n");
                return StdReturnType::GENERAL_ERROR;
            }

            TestArg03->reportsProcessState(true);
            if (reg.registerInstance(TestArg03) < 0)
            {
                DEBUG_ERROR("TestArg03: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_ArgStrMaX:
        {
            InstanceIf* TestArg04 = reg.getNewInstance();
            if (nullptr == TestArg04)
            {
                DEBUG_ERROR("TestArg04: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg04->init("TestArg04", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            for (uint8_t i = 0; i < ldr::ARG_STR_MAX; i++)
                if (TestArg04->arguments.add_arg("somearg") < 0)
                {
                    DEBUG_ERROR("TestArg04: Added argument where not expected\n");
                    return StdReturnType::GENERAL_ERROR;
                }

            TestArg04->reportsProcessState(true);
            if (reg.registerInstance(TestArg04) < 0)
            {
                DEBUG_ERROR("TestArg04: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_ArgStrMaX_Plus1:
        {
            InstanceIf* TestArg05 = reg.getNewInstance();
            if (nullptr == TestArg05)
            {
                DEBUG_ERROR("TestArg05: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg05->init("TestArg05", "./HelloInit") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            for (uint8_t i = 0; i < ldr::ARG_STR_MAX; i++)
                if (TestArg05->arguments.add_arg("somearg") < 0)
                {
                    DEBUG_ERROR("TestArg05: Could not add parameter\n");
                    return StdReturnType::GENERAL_ERROR;
                }
            if (TestArg05->arguments.add_arg("somearg") < 0)
            {
                DEBUG_ERROR("TestArg05: Added argument where not expected\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestArg05->reportsProcessState(true);
            if (reg.registerInstance(TestArg05) < 0)
            {
                DEBUG_ERROR("TestArg05: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_ArgStrMaX_Minus1:
        {
            InstanceIf* TestArg06 = reg.getNewInstance();
            if (nullptr == TestArg06)
            {
                DEBUG_ERROR("TestArg06: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestArg06->init("TestArg06", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestArg06: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            for (uint8_t i = 0; i < ldr::ARG_STR_MAX - 1; i++)
                if (TestArg06->arguments.add_arg("somearg") < 0)
                {
                    DEBUG_ERROR("TestArg06: Added argument where not expected\n");
                    return StdReturnType::GENERAL_ERROR;
                }

            TestArg06->reportsProcessState(true);
            if (reg.registerInstance(TestArg06) < 0)
            {
                DEBUG_ERROR("TestArg06: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_NoEnv:
        {
            InstanceIf* TestEnv01 = reg.getNewInstance();
            if (nullptr == TestEnv01)
            {
                DEBUG_ERROR("TestEnv01: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestEnv01->init("TestEnv01", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestEnv01: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TestEnv01->reportsProcessState(true);
            if (reg.registerInstance(TestEnv01) < 0)
            {
                DEBUG_ERROR("TestEnv01: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_EnvStrMaX:
        {
            InstanceIf* TestEnv02 = reg.getNewInstance();

            if (nullptr == TestEnv02)
            {
                DEBUG_ERROR("TestEnv02: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (TestEnv02->init("TestEnv02", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestEnv02: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            // max is (ENV_STR_MAX-1) because the processid is always using one element
            for (uint32_t i = 0; i < ldr::ENV_STR_MAX-1; i++)
            {
                if (TestEnv02->envars.add_env("someenv") < 0)
                {
                    DEBUG_ERROR("TestEnv02: Could not add env variable\n");
                    return StdReturnType::GENERAL_ERROR;
                }
            }

            TestEnv02->reportsProcessState(true);

            if (reg.registerInstance(TestEnv02) < 0)
            {
                DEBUG_ERROR("TestEnv02: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_EnvStrMaX_Plus1:
        {
            InstanceIf* TestEnv03 = reg.getNewInstance();
            if (nullptr == TestEnv03)
            {
                DEBUG_ERROR("TestEnv03: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestEnv03->init("TestEnv03", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestEnv03: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            for (uint32_t i = 0; i < ldr::ENV_STR_MAX + 1; i++)
                if (TestEnv03->envars.add_env("someenv") < 0)
                {
                    DEBUG_ERROR("TestEnv03: Could not add env variable\n");
                    return StdReturnType::GENERAL_ERROR;
                }

            TestEnv03->reportsProcessState(true);
            if (reg.registerInstance(TestEnv03) < 0)
            {
                DEBUG_ERROR("TestEnv03: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_EnvStrMaX_Minus1:
        {
            InstanceIf* TestEnv04 = reg.getNewInstance();
            if (nullptr == TestEnv04)
            {
                DEBUG_ERROR("TestEnv04: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (TestEnv04->init("TestEnv04", "./HelloInit") < 0)
            {
                DEBUG_ERROR("TestEnv04: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            for (uint32_t i = 0; i < ldr::ENV_STR_MAX - 1; i++)
                if (TestEnv04->envars.add_env("someenv") < 0)
                {
                    DEBUG_ERROR("TestEnv04: Could not add env variable\n");
                    return StdReturnType::GENERAL_ERROR;
                }

            TestEnv04->reportsProcessState(true);
            if (reg.registerInstance(TestEnv04) < 0)
            {
                DEBUG_ERROR("TestEnv04: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_CPUMASK_ONE:
        {
            InstanceIf* CPUMASK_ONE = reg.getNewInstance();
            if (nullptr == CPUMASK_ONE)
            {
                DEBUG_ERROR("CPUMASK_ONE: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (CPUMASK_ONE->init("CPUMASK_ONE", "./HelloInit") < 0)
            {
                DEBUG_ERROR("CPUMASK_ONE: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TRY(CPUMASK_ONE->instattr.set_cpumask(1));
            CPUMASK_ONE->reportsProcessState(true);
            if (reg.registerInstance(CPUMASK_ONE) < 0)
            {
                DEBUG_ERROR("CPUMASK_ONE: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_CPUMASK_ZERO:
        {
            InstanceIf* CPUMASK_ZERO = reg.getNewInstance();
            if (nullptr == CPUMASK_ZERO)
            {
                DEBUG_ERROR("CPUMASK_ZERO: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (CPUMASK_ZERO->init("CPUMASK_ZERO", "./HelloInit") < 0)
            {
                DEBUG_ERROR("CPUMASK_ZERO: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            TRY(CPUMASK_ZERO->instattr.set_cpumask(0));
            CPUMASK_ZERO->reportsProcessState(true);
            DEBUG_ERROR("CPUMASK_ZERO: Setting CPU Mask to 0 should not have succeeded \n");
            return StdReturnType::OK;
        }
        break;
        case exm::testing::Config::Instance_SchedParam_RR_MIN:
        {
            InstanceIf* RRMIN = reg.getNewInstance();
            if (nullptr == RRMIN)
            {
                DEBUG_ERROR("RRMIN: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMIN->init("RRMIN", "./HelloInit") < 0)
            {
                DEBUG_ERROR("RRMIN: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMIN->instattr.set_sched(SCHED_RR, sched_get_priority_min(SCHED_RR))
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            RRMIN->reportsProcessState(true);
            if (reg.registerInstance(RRMIN) < 0)
            {
                DEBUG_ERROR("RRMIN: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_RR_MAX:
        {
            InstanceIf* RRMAX = reg.getNewInstance();
            if (nullptr == RRMAX)
            {
                DEBUG_ERROR("RRMAX: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMAX->init("RRMAX", "./HelloInit") < 0)
            {
                DEBUG_ERROR("RRMAX: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMAX->instattr.set_sched(SCHED_RR, sched_get_priority_max(SCHED_RR))
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            RRMAX->reportsProcessState(true);
            if (reg.registerInstance(RRMAX) < 0)
            {
                DEBUG_ERROR("RRMAX: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_RR_MAX_MINUS1:
        {
            InstanceIf* RRMAX_MINUS1 = reg.getNewInstance();
            if (nullptr == RRMAX_MINUS1)
            {
                DEBUG_ERROR("RRMAX_MINUS1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMAX_MINUS1->init("RRMAX_MINUS1", "./HelloInit") < 0)
            {
                DEBUG_ERROR("RRMAX_MINUS1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMAX_MINUS1->instattr.set_sched(SCHED_RR, sched_get_priority_max(SCHED_RR) - 1)
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            RRMAX_MINUS1->reportsProcessState(true);
            if (reg.registerInstance(RRMAX_MINUS1) < 0)
            {
                DEBUG_ERROR("RRMAX_MINUS1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_RR_MAX_PLUS1:
        {
            InstanceIf* RRMAX_PLUS1 = reg.getNewInstance();
            if (nullptr == RRMAX_PLUS1)
            {
                DEBUG_ERROR("RRMAX_PLUS1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMAX_PLUS1->init("RRMAX_PLUS1", "./HelloInit") < 0)
            {
                DEBUG_ERROR("RRMAX_PLUS1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (RRMAX_PLUS1->instattr.set_sched(SCHED_RR, sched_get_priority_max(SCHED_RR) + 1)
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            RRMAX_PLUS1->reportsProcessState(true);
            if (reg.registerInstance(RRMAX_PLUS1) < 0)
            {
                DEBUG_ERROR("RRMAX_PLUS1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_SchedParam_FIFO_MIN:
        {
            InstanceIf* FIFOMIN = reg.getNewInstance();
            if (nullptr == FIFOMIN)
            {
                DEBUG_ERROR("FIFOMIN: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMIN->init("FIFOMIN", "./HelloInit") < 0)
            {
                DEBUG_ERROR("FIFOMIN: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMIN->instattr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO))
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            FIFOMIN->reportsProcessState(true);
            if (reg.registerInstance(FIFOMIN) < 0)
            {
                DEBUG_ERROR("FIFOMIN: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_FIFO_MAX:
        {
            InstanceIf* FIFOMAX = reg.getNewInstance();
            if (nullptr == FIFOMAX)
            {
                DEBUG_ERROR("FIFOMAX: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMAX->init("FIFOMAX", "./HelloInit") < 0)
            {
                DEBUG_ERROR("FIFOMAX: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMAX->instattr.set_sched(SCHED_FIFO, sched_get_priority_max(SCHED_FIFO))
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            FIFOMAX->reportsProcessState(true);
            if (reg.registerInstance(FIFOMAX) < 0)
            {
                DEBUG_ERROR("FIFOMAX: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_FIFO_MAX_MINUS1:
        {
            InstanceIf* FIFOMAX_MINUS1 = reg.getNewInstance();
            if (nullptr == FIFOMAX_MINUS1)
            {
                DEBUG_ERROR("FIFOMAX_MINUS1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMAX_MINUS1->init("FIFOMAX_MINUS1", "./HelloInit") < 0)
            {
                DEBUG_ERROR("FIFOMAX_PLUS1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMAX_MINUS1->instattr.set_sched(
                    SCHED_FIFO, sched_get_priority_max(SCHED_FIFO) - 1)
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            FIFOMAX_MINUS1->reportsProcessState(true);
            if (reg.registerInstance(FIFOMAX_MINUS1) < 0)
            {
                DEBUG_ERROR("FIFOMAX_MINUS1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_FIFO_MAX_PLUS1:
        {
            InstanceIf* FIFOMAX_PLUS1 = reg.getNewInstance();
            if (nullptr == FIFOMAX_PLUS1)
            {
                DEBUG_ERROR("FIFOMAX_PLUS1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMAX_PLUS1->init("FIFOMAX_PLUS1", "./HelloInit") < 0)
            {
                DEBUG_ERROR("FIFOMAX_PLUS1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (FIFOMAX_PLUS1->instattr.set_sched(
                    SCHED_FIFO, sched_get_priority_max(SCHED_FIFO) + 1)
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            FIFOMAX_PLUS1->reportsProcessState(true);
            if (reg.registerInstance(FIFOMAX_PLUS1) < 0)
            {
                DEBUG_ERROR("FIFOMAX_PLUS1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;

        case exm::testing::Config::Instance_SchedParam_OTHER_MIN:
        {
            InstanceIf* OTHERMIN = reg.getNewInstance();
            if (nullptr == OTHERMIN)
            {
                DEBUG_ERROR("OTHERMIN: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMIN->init("OTHERMIN", "./HelloInit") < 0)
            {
                DEBUG_ERROR("OTHERMIN: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMIN->instattr.set_sched(SCHED_OTHER, sched_get_priority_min(SCHED_OTHER))
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            OTHERMIN->reportsProcessState(true);
            if (reg.registerInstance(OTHERMIN) < 0)
            {
                DEBUG_ERROR("OTHERMIN: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_OTHER_MAX:
        {
            InstanceIf* OTHERMAX = reg.getNewInstance();
            if (nullptr == OTHERMAX)
            {
                DEBUG_ERROR("OTHERMAX: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMAX->init("OTHERMAX", "./HelloInit") < 0)
            {
                DEBUG_ERROR("OTHERMAX: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMAX->instattr.set_sched(SCHED_OTHER, sched_get_priority_max(SCHED_OTHER))
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            OTHERMAX->reportsProcessState(true);
            if (reg.registerInstance(OTHERMAX) < 0)
            {
                DEBUG_ERROR("OTHERMAX: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }

        break;
        case exm::testing::Config::Instance_SchedParam_OTHER_MAX_MINUS1:
        {
            InstanceIf* OTHERMAX_MINUS1 = reg.getNewInstance();
            if (nullptr == OTHERMAX_MINUS1)
            {
                DEBUG_ERROR("OTHERMAX_MINUS1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMAX_MINUS1->init("OTHERMAX_MINUS1", "./HelloInit") < 0)
            {
                DEBUG_ERROR("OTHERMAX_MINUS1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMAX_MINUS1->instattr.set_sched(
                    SCHED_OTHER, sched_get_priority_max(SCHED_OTHER) - 1)
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            OTHERMAX_MINUS1->reportsProcessState(true);
            if (reg.registerInstance(OTHERMAX_MINUS1) < 0)
            {
                DEBUG_ERROR("OTHERMAX_MINUS1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_SchedParam_OTHER_MAX_PLUS1:
        {
            InstanceIf* OTHERMAX_PLUS1 = reg.getNewInstance();
            if (nullptr == OTHERMAX_PLUS1)
            {
                DEBUG_ERROR("OTHERMAX_PLUS1: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMAX_PLUS1->init("OTHERMAX_PLUS1", "./HelloInit") < 0)
            {
                DEBUG_ERROR("OTHERMAX_PLUS1: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (OTHERMAX_PLUS1->instattr.set_sched(
                    SCHED_OTHER, sched_get_priority_max(SCHED_OTHER) + 1)
                != StdReturnType::OK)
            {
                DEBUG_ERROR("Could not set scheduling parameters");
                return StdReturnType::GENERAL_ERROR;
            }
            OTHERMAX_PLUS1->reportsProcessState(true);
            if (reg.registerInstance(OTHERMAX_PLUS1) < 0)
            {
                DEBUG_ERROR("OTHERMAX_PLUS1: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_01_SetTimeout:
        {
            InstanceIf* SET_TIMEOUT = reg.getNewInstance();
            if (nullptr == SET_TIMEOUT)
            {
                DEBUG_ERROR("SET_TIMEOUT: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (SET_TIMEOUT->init("SET_TIMEOUT", "./HelloInit") < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting Start and Stop timeout to 100 and 200ms
            SET_TIMEOUT->setTimeout(100, 200);
            SET_TIMEOUT->reportsProcessState(true);
            if (reg.registerInstance(SET_TIMEOUT) < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_02_SetTimeoutMAX:
        {
            InstanceIf* SET_TIMEOUT_MAX = reg.getNewInstance();
            if (nullptr == SET_TIMEOUT_MAX)
            {
                DEBUG_ERROR("SET_TIMEOUT_MAX: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (SET_TIMEOUT_MAX->init("SET_TIMEOUT_MAX", "./HelloInit") < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_MAX: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting Start and Stop timeout to MAX values
            SET_TIMEOUT_MAX->setTimeout(UINT32_MAX, UINT32_MAX);
            SET_TIMEOUT_MAX->reportsProcessState(true);
            if (reg.registerInstance(SET_TIMEOUT_MAX) < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_MAX: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_03_SetTimeoutDefault:
        {
            InstanceIf* SET_TIMEOUT_DEFAULT = reg.getNewInstance();
            if (nullptr == SET_TIMEOUT_DEFAULT)
            {
                DEBUG_ERROR("SET_TIMEOUT_DEFAULT: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (SET_TIMEOUT_DEFAULT->init("SET_TIMEOUT_DEFAULT", "./HelloInit") < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_DEFAULT: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            SET_TIMEOUT_DEFAULT->reportsProcessState(true);
            if (reg.registerInstance(SET_TIMEOUT_DEFAULT) < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_DEFAULT: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_04_SetTimeoutZero:
        {
            InstanceIf* SET_TIMEOUT_ZERO = reg.getNewInstance();
            if (nullptr == SET_TIMEOUT_ZERO)
            {
                DEBUG_ERROR("SET_TIMEOUT_ZERO: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (SET_TIMEOUT_ZERO->init("SET_TIMEOUT_ZERO", "./HelloInit") < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_ZERO: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting Start and Stop timeout to zero
            SET_TIMEOUT_ZERO->setTimeout(0, 0);
            SET_TIMEOUT_ZERO->reportsProcessState(true);
            if (reg.registerInstance(SET_TIMEOUT_ZERO) < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_ZERO: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_04_SetTimeoutEqual:
        {
            InstanceIf* SET_TIMEOUT_EQUAL = reg.getNewInstance();
            if (nullptr == SET_TIMEOUT_EQUAL)
            {
                DEBUG_ERROR("SET_TIMEOUT_EQUAL: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }
            if (SET_TIMEOUT_EQUAL->init("SET_TIMEOUT_EQUAL", "./HelloInit") < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_EQUAL: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }
            // Setting Start and Stop timeout to 100ms
            SET_TIMEOUT_EQUAL->setTimeout(100, 100);
            SET_TIMEOUT_EQUAL->reportsProcessState(true);
            if (reg.registerInstance(SET_TIMEOUT_EQUAL) < 0)
            {
                DEBUG_ERROR("SET_TIMEOUT_EQUAL: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::AppInstall_GetFullListOfProcesses:
            InstanceIf* appList[mfe::MAX_INSTANCES];

            // Register all instances...
            for (uint32_t i = 0; i < mfe::MAX_INSTANCES; i++)
            {
                char name[100];
                sprintf(name, "Instance%u", i);
                appList[i] = reg.getNewInstance();
                if (nullptr == appList[i])
                {
                    DEBUG_ERROR("Could not get new instance!\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                if (appList[i]->init(name, "./some path") < 0)
                {
                    DEBUG_ERROR("Could not init instance\n");
                    return StdReturnType::GENERAL_ERROR;
                }
                //...but the last
                if (i < mfe::MAX_INSTANCES - 1)
                {
                    if (reg.registerInstance(appList[i]) < 0)
                    {
                        DEBUG_ERROR("Could not register instance \n");
                        return StdReturnType::GENERAL_ERROR;
                    }
                }
            }
            break;
        case exm::testing::Config::Instance_FolderAsExecutableName:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();

            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->init("HelloInitInstance", "./not/an/executable/") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        case exm::testing::Config::Instance_NoFoldersInPath:
        {
            InstanceIf* HelloInitInstance = reg.getNewInstance();

            if (nullptr == HelloInitInstance)
            {
                DEBUG_ERROR("HelloInit: Could not get new instance!\n");
                return StdReturnType::GENERAL_ERROR;
            }

            if (HelloInitInstance->init("HelloInitInstance", "no-folder-at-all") < 0)
            {
                DEBUG_ERROR("HelloInit: Could not init instance\n");
                return StdReturnType::GENERAL_ERROR;
            }

            HelloInitInstance->reportsProcessState(true);
            if (reg.registerInstance(HelloInitInstance) < 0)
            {
                DEBUG_ERROR("HelloInitInstance: Could not register instance \n");
                return StdReturnType::GENERAL_ERROR;
            }
        }
        break;
        default:
            break;
    }
    return StdReturnType::OK;
}
StdReturnType ExMConfig::join() { return StdReturnType::OK; }

StdReturnType ExMConfig::cancel() { return StdReturnType::OK; }

StdReturnType ExMConfig::get_em_sched(Integer& sch_policy, sched_param& sch_param)
{
    // Scheduling policy of the EM
    (void)sch_policy;
    // Priority of the EM
    (void)sch_param;
    // Don't change the scheduling parameters for the EM
    return StdReturnType::NOT_APPLICABLE;
}

} // namespace
} // namespace
