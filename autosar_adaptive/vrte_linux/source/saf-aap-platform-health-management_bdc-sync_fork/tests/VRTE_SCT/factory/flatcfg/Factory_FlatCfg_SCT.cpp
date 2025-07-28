//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

#include "MockNotification.hpp"
#include "bosch/vrte/saf/factory/FlatCfgFactory.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/recovery/Notification.hpp"
#include "bosch/vrte/saf/supervision/Global.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "bosch/vrte/saf/supervision/Local.hpp"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "libcpp/MockNewDeleteOperators.hpp"

using namespace bosch::vrte::saf;

using ::testing::_;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::HasSubstr;
using ::testing::Matcher;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SizeIs;

namespace tests
{
namespace componenttests
{

/// @brief Factory FlatCfg Component Test
///
/// @page FactoryFlatCfgCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Factory_FlatCfg_SCT
///      :id: TS_COMPONENT_FACTORY_FLATCFG
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_FACTORY,
///         DD_DEADLINE_CONFIG_LOAD
///
///      **Test Scope**
///
///          This component test is focusing on Factory component.
///          The construction of object from configuration files is tested.
///
///          - :ref:`seq-construct-workers`.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Factory
///          - Interface Application (ifappl)
///          - Interface Execution Manager (ifexm)
///          - Inter process communication (ipc)
///          - Logging
///          - Timers
///
///          .. warning::
///
///             Due to the current test limitation the following design decisions are not validated.
///
///             - DD_CHECKPOINT_ACROSS_SE
///             - DD_FACTORY_SAFE_STATE
///
///      **Test cases**
///
///      .. doxygenpage:: FactoryFlatCfgCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Factory_FlatCfg_SCT : public ::testing::Test
{
public:
    Factory_FlatCfg_SCT()
    {
    }
    void SetUp()
    {
        flagTestReadiness = false;

        flatCfgPhm_p = new flatcfg::FlatCfg(flatbuffers::vrte::PHM{});
        if (flatCfgPhm_p == nullptr)
        {
            std::cout << "ERROR: Access to PHM FlatCfg failed." << std::endl;
        }
        else
        {
            ara::core::Result<ara::core::Vector<ara::core::String>> listSwClustersPhm =
                flatCfgPhm_p->getSwClusterList();
            if (!listSwClustersPhm)
            {
                std::cout << "ERROR: Getting the list of PHM SW Clusters failed with error: "
                          << static_cast<ara::core::String>(listSwClustersPhm.Error().Message()) << std::endl;
            }
            else if (listSwClustersPhm.Value().empty())
            {
                std::cout << "ERROR: No SW Cluster is found in PHM." << std::endl;
            }
            else
            {
                flagTestReadiness = true;
            }
        }
    }
    void TearDown()
    {
        processStates.clear();
        for (auto& interfaceIpc : supervisedEntityIfIpcs)
        {
            interfaceIpc.destroy();
        }
        supervisedEntityIfIpcs.clear();
        supervisedEntityInterfaces.clear();
        checkpoints.clear();
        aliveSupervision.clear();
        logicalSupervision.clear();
        deadlineSupervision.clear();
        localSupervision.clear();
        globalSupervision.clear();
        notification.clear();

        if (flatCfgPhm_p != nullptr)
        {
            delete flatCfgPhm_p;
        }
    }
    ~Factory_FlatCfg_SCT()
    {
    }

    factory::MachineConfigFactory::SupervisionBufferConfig defaultBufferConfig{};
    flatcfg::FlatCfg* flatCfgPhm_p;
    bool flagTestReadiness;
    ifexm::ProcessStateReader processStateReader;
    ara::core::Vector<ifexm::ProcessState> processStates;
    ara::core::Vector<ipc::SharedMemory> supervisedEntityIfIpcs;
    ara::core::Vector<ifappl::SupervisedEntityIfDaemon> supervisedEntityInterfaces;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;
    ara::core::Vector<supervision::Alive> aliveSupervision;
    ara::core::Vector<supervision::Logical> logicalSupervision;
    ara::core::Vector<supervision::Deadline> deadlineSupervision;
    ara::core::Vector<supervision::Local> localSupervision;
    ara::core::Vector<supervision::Global> globalSupervision;
    ara::core::Vector<recovery::Notification> notification;

    bool isInVector(ara::core::String f_processName, ara::core::Vector<ifexm::ProcessState>& f_procStates_r)
    {
        bool found{false};
        for (auto& procState : f_procStates_r)
        {
            const ara::core::String procNameRead(procState.getConfigName());
            if (strcmp(f_processName.c_str(), procNameRead.c_str()) == 0)
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_interfaceName, ara::core::Vector<ipc::SharedMemory>& f_sharedMemories_r)
    {
        bool found{false};
        for (auto& sharedMemory : f_sharedMemories_r)
        {
            if (strcmp(f_interfaceName.c_str(), sharedMemory.getPath()) == 0)
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_interfaceName,
                    ara::core::Vector<ifappl::SupervisedEntityIfDaemon>& f_interfaces_r)
    {
        bool found{false};
        for (auto& interface : f_interfaces_r)
        {
            if (f_interfaceName == interface.getInterfaceName())
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_checkpointName, uint32_t f_id,
                    ara::core::Vector<ifappl::CheckpointObserver>& f_checkpoints_r)
    {
        bool found{false};
        for (auto& checkpoint : f_checkpoints_r)
        {
            ara::core::String name{checkpoint.getConfigName()};
            if ((name.find(f_checkpointName) != ara::core::String::npos) && (f_id == checkpoint.getId()))
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_aliveName, ara::core::Vector<supervision::Alive>& f_aliveArray_r)
    {
        bool found{false};
        for (uint16_t index{0U}; index < f_aliveArray_r.size(); index++)
        {
            if (strcmp(f_aliveName.c_str(), f_aliveArray_r[index].getConfigName()) == 0)
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_deadlineName, ara::core::Vector<supervision::Deadline>& f_deadlineArray_r)
    {
        bool found{false};
        for (uint16_t index{0U}; index < f_deadlineArray_r.size(); index++)
        {
            if (strcmp(f_deadlineName.c_str(), f_deadlineArray_r[index].getConfigName()) == 0)
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_localSupName, ara::core::Vector<supervision::Local>& f_localSupArray_r)
    {
        bool found{false};
        for (uint16_t index{0U}; index < f_localSupArray_r.size(); index++)
        {
            if (strcmp(f_localSupName.c_str(), f_localSupArray_r[index].getConfigName()) == 0)
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_globalName, ara::core::Vector<supervision::Global>& f_globals_r)
    {
        bool found{false};
        for (auto& global : f_globals_r)
        {
            if (strcmp(f_globalName.c_str(), global.getConfigName()) == 0)
            {
                found = true;
                break;
            }
        }
        return found;
    }

    bool isInVector(ara::core::String f_interfaceName, ara::core::Vector<recovery::Notification>& f_notification_r)
    {
        bool found{false};
        for (auto& recoveryNotification : f_notification_r)
        {
            ara::core::String nameRecovery = recoveryNotification.getConfigName();
            if (nameRecovery.find(f_interfaceName) != std::string::npos)
            {
                found = true;
                break;
            }
        }
        return found;
    }
};

/// @page FactoryFlatCfgCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creation of objects from configuration for software cluster 1**
/// Refer to 'VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/' configurations
///
/// ========= =========================== ============================================================================
/// Test Step Description                                       Expected objects
/// ========= =========================== ============================================================================
///     1     | Verification of FlatCfg   | FlatCfg for "CT_InterfaceSupervisionRecovery" is read
///           | access                    | successfully.
///           |                           | flagTestReadiness = True
///           |                           | flagInitSuccess = True
///     2     | Construction of           | 5 processes:
///           | Process States            | "phm_se5ConsecutiveSrcError"
///           |                           | "phm_se3Normal"
///           |                           | "phm_se2Timeout"
///           |                           | "phm_se4Timeout"
///           |                           | "phm_se0Normal"
///     3     | Construction of           | 10 shared memories:
///           | SupervisedEntity          | "/phm_phm_se0Normal_299653193_Prototype0"
///           | SharedMemories            | "/phm_phm_se0Normal_299653193_Prototype1"
///           |                           | "/phm_phm_se2Timeout_2929566317_Prototype0"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype0"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype1"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype2"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype3"
///           |                           | "/phm_phm_se4Timeout_3308987544_Prototype0"
///           |                           | "/phm_phm_se5ConsecutiveSrcError_138645095_Prototype0"
///           |                           | "/phm_phm_se5ConsecutiveSrcError_138645095_Prototype1"
///     4     | Construction of           | 10 SupervisedEntity Interfaces:
///           | SupervisedEntity          | "/phm_phm_se0Normal_299653193_Prototype0"
///           | Interfaces                | "/phm_phm_se0Normal_299653193_Prototype1"
///           |                           | "/phm_phm_se2Timeout_2929566317_Prototype0"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype0"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype1"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype2"
///           |                           | "/phm_phm_se3Normal_2504145653_Prototype3"
///           |                           | "/phm_phm_se4Timeout_3308987544_Prototype0"
///           |                           | "/phm_phm_se5ConsecutiveSrcError_138645095_Prototype0"
///           |                           | "/phm_phm_se5ConsecutiveSrcError_138645095_Prototype1"
///     5     | Construction of           | 20 Supervision Checkpoints (Name, Id):
///           | SupervisionCheckpoints    | "SupervisionCheckpoint_se0_Initial_Prototype0", 0
///           |                           | "SupervisionCheckpoint_se0_Final_Prototype0",   1
///           |                           | "SupervisionCheckpoint_se0_Infinity_MaxDeadline_Initial_Prototype1", 2
///           |                           | "SupervisionCheckpoint_se0_Infinity_MaxDeadline_Final_Prototype1", 3
///           |                           | "SupervisionCheckpoint_se2_Initial", 0
///           |                           | "SupervisionCheckpoint_se2_Final",   1
///           |                           | "SupervisionCheckpoint_SE3_CP_Initial_Prototype0", 0
///           |                           | "SupervisionCheckpoint_SE3_CP_Final_Prototype0",   1
///           |                           | "SupervisionCheckpoint_SE3_CP_Initial_Prototype1", 0
///           |                           | "SupervisionCheckpoint_SE3_CP_Final_Prototype1",   1
///           |                           | "SupervisionCheckpoint_SE3_CP_Initial_Prototype2", 0
///           |                           | "SupervisionCheckpoint_SE3_CP_Final_Prototype2",   1
///           |                           | "SupervisionCheckpoint_SE3_CP_Initial_Prototype3", 0
///           |                           | "SupervisionCheckpoint_SE3_CP_Final_Prototype3",   1
///           |                           | "SupervisionCheckpoint_se4_Initial", 0
///           |                           | "SupervisionCheckpoint_se4_Final",   1
///           |                           | "SupervisionCheckpoint_se5_Initial_Prototype0", 0
///           |                           | "SupervisionCheckpoint_se5_Final_Prototype0",   1
///           |                           | "SupervisionCheckpoint_se5_Infinity_MaxDeadline_Initial_Prototype1", 2
///           |                           | "SupervisionCheckpoint_se5_Infinity_MaxDeadline_Final_Prototype1", 3
///           |                           | "SupervisionCheckpoint_se5_Initial_Prototype0_Logical", 4
///           |                           | "SupervisionCheckpoint_se5_Final_Prototype0_Logical", 5
///     6     | Construction of Alive     | 3 Alive Supervisions:
///           | Supervisions              | "AliveSupervision_se0"
///           |                           | "AliveSupervision_se2"
///           |                           | "AliveSupervision_se3"
///     7     | Construction of Logical   | 3 Logical Supervisions:
///           | Supervisions              | "LogicalSupervision_se0"
///           |                           | "LogicalSupervision_se3"
///           |                           | "LogicalSupervision_se5"
///     8     | Construction of Deadline  | 10 Deadline Supervisions:
///           | Supervisions              | "DeadlineSupervision_se0_Infinity_MaxDeadline_Prototype1"
///           |                           | "DeadlineSupervision_se0_Prototype0"
///           |                           | "DeadlineSupervision_se2"
///           |                           | "DeadlineSupervision_se3_Prototype0"
///           |                           | "DeadlineSupervision_se3_Prototype1"
///           |                           | "DeadlineSupervision_se3_Prototype2"
///           |                           | "DeadlineSupervision_se3_Prototype3"
///           |                           | "DeadlineSupervision_se4_Prototype0"
///           |                           | "DeadlineSupervision_se5_Infinity_MaxDeadline_Prototype1"
///           |                           | "DeadlineSupervision_se5_Prototype0"
///     9     | Construction of Local     | 5 Local Supervisions:
///           | Supervisions              | "LocalSupervision_se0"
///           |                           | "localSupervision_se2"
///           |                           | "localSupervision_se3"
///           |                           | "localSupervision_se4"
///           |                           | "localSupervision_se5"
///    10     | Construction of Global    | 6 Global Supervisions:
///           | Supervisions              | "globalSupervision_0"
///           |                           | "globalSupervision_1"
///           |                           | "globalSupervision_2"
///           |                           | "globalSupervision_3"
///           |                           | "globalSupervision_4"
///           |                           | "globalSupervision_5"
///    11     | Construction of Recovery  | 3 Recovery notification:
///           | Notification              | "RecoveryNotification_1"
///           |                           | "RecoveryNotification_2"
///           |                           | "RecoveryNotification_3"
/// ========= =========================== ============================================================================
///
/// @endverbatim
/// @}

TEST_F(Factory_FlatCfg_SCT, ComponentTest1SwCluster1)
{
    // 1. Verify if FlatCfg binary is read successfully
    ASSERT_EQ(flagTestReadiness, true);
    std::unique_ptr<factory::FlatCfgFactory> flatCfgFactory1 =
        std::unique_ptr<factory::FlatCfgFactory>(new factory::FlatCfgFactory(defaultBufferConfig));
    bool flagInitSuccess = flatCfgFactory1->init(*flatCfgPhm_p, "CT_InterfaceSupervisionRecovery");
    ASSERT_EQ(flagInitSuccess, true);

    // 2. Construction of Process States
    bool flagProcStateSuccess = flatCfgFactory1->createProcessStates(processStates, processStateReader);

    ASSERT_EQ(flagProcStateSuccess, true);
    ASSERT_EQ(processStates.size(), 5);

    ASSERT_EQ(isInVector("phm_se5ConsecutiveSrcError", processStates), true);
    ASSERT_EQ(isInVector("phm_se3Normal", processStates), true);
    ASSERT_EQ(isInVector("phm_se2Timeout", processStates), true);
    ASSERT_EQ(isInVector("phm_se4Timeout", processStates), true);
    ASSERT_EQ(isInVector("phm_se0Normal", processStates), true);

    // 3. Construction of Supervised Entity Shared Memories
    bool flagSupIpcSuccess = flatCfgFactory1->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs);

    ASSERT_EQ(flagSupIpcSuccess, true);
    ASSERT_EQ(supervisedEntityIfIpcs.size(), 10);

    ASSERT_EQ(isInVector("/phm_phm_se0Normal_435781680_Prototype0", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se0Normal_1678160493_Prototype1", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se2Timeout_2773433533_Prototype0", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_968361052_Prototype0", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_1119114091_Prototype1", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_2244249535_Prototype2", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_1635459503_Prototype3", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se4Timeout_2802593232_Prototype0", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se5ConsecutiveSrcError_379990708_Prototype0", supervisedEntityIfIpcs), true);
    ASSERT_EQ(isInVector("/phm_phm_se5ConsecutiveSrcError_3153836943_Prototype1", supervisedEntityIfIpcs), true);

    // 4. Construction of Supervised Entity Interfaces
    bool flagSupIfSuccess =
        flatCfgFactory1->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates);

    ASSERT_EQ(flagSupIfSuccess, true);
    ASSERT_EQ(supervisedEntityInterfaces.size(), 10);

    ASSERT_EQ(isInVector("/phm_phm_se0Normal_435781680_Prototype0", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se0Normal_1678160493_Prototype1", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se2Timeout_2773433533_Prototype0", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_968361052_Prototype0", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_1119114091_Prototype1", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_2244249535_Prototype2", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se3Normal_1635459503_Prototype3", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se4Timeout_2802593232_Prototype0", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se5ConsecutiveSrcError_379990708_Prototype0", supervisedEntityInterfaces), true);
    ASSERT_EQ(isInVector("/phm_phm_se5ConsecutiveSrcError_3153836943_Prototype1", supervisedEntityInterfaces), true);

    // 5. Construction of Supervision Checkpoints
    bool flagSupCheckpointsSuccess =
        flatCfgFactory1->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces);

    ASSERT_EQ(flagSupCheckpointsSuccess, true);
    ASSERT_EQ(checkpoints.size(), 22);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se0_Initial_Prototype0", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se0_Final_Prototype0", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se0_Infinity_MaxDeadline_Initial_Prototype1", 2, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se0_Infinity_MaxDeadline_Final_Prototype1", 3, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se2_Initial", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se2_Final", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Initial_Prototype0", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Final_Prototype0", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Initial_Prototype1", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Final_Prototype1", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Initial_Prototype2", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Final_Prototype2", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Initial_Prototype3", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_SE3_CP_Final_Prototype3", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se4_Initial", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se4_Final", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se5_Initial_Prototype0", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se5_Final_Prototype0", 1, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se5_Infinity_MaxDeadline_Initial_Prototype1", 2, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se5_Infinity_MaxDeadline_Final_Prototype1", 3, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se5_Initial_Prototype0_Logical", 4, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se5_Final_Prototype0_Logical", 5, checkpoints), true);

    // 6. Construction of Alive Supervisions
    bool flagAliveSuccess = flatCfgFactory1->createAliveSupervisions(aliveSupervision, checkpoints, processStates);

    ASSERT_EQ(flagAliveSuccess, true);
    ASSERT_EQ(aliveSupervision.size(), 3);
    ASSERT_EQ(isInVector("AliveSupervision_se0", aliveSupervision), true);
    ASSERT_EQ(isInVector("AliveSupervision_se2", aliveSupervision), true);
    ASSERT_EQ(isInVector("AliveSupervision_se3", aliveSupervision), true);

    // 7. Construction of Logical Supervisions
    const uint16_t numLogicalSupervisions{3};
    bool flagLogicalSuccess =
        flatCfgFactory1->createLogicalSupervisions(logicalSupervision, checkpoints, processStates);

    ASSERT_EQ(flagLogicalSuccess, true);
    ASSERT_EQ(logicalSupervision.size(), numLogicalSupervisions);

    // 8. Construction of Deadline Supervisions
    uint16_t numDeadlineSupervisions{14};
    bool flagDeadlineSuccess =
        flatCfgFactory1->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates);

    ASSERT_EQ(flagDeadlineSuccess, true);
    ASSERT_EQ(deadlineSupervision.size(), numDeadlineSupervisions);
    ASSERT_EQ(isInVector("DeadlineSupervision_se0_Infinity_MaxDeadline_Prototype1", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se0_Prototype0", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se2", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se3_Prototype0", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se3_Prototype1", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se3_Prototype2", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se3_Prototype3", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se4_Prototype0", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se5_Infinity_MaxDeadline_Prototype1", deadlineSupervision), true);
    ASSERT_EQ(isInVector("DeadlineSupervision_se5_Prototype0", deadlineSupervision), true);

    // 9. Construction of Local Supervisions
    uint16_t numLocalSupervisions{10};
    bool flagLocalSuccess = flatCfgFactory1->createLocalSupervisions(localSupervision, aliveSupervision,
                                                                     deadlineSupervision, logicalSupervision);

    ASSERT_EQ(flagLocalSuccess, true);
    ASSERT_EQ(localSupervision.size(), numLocalSupervisions);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se0Normal_435781680_Prototype0", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se0Normal_1678160493_Prototype1", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se2Timeout_2773433533_Prototype0", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se3Normal_968361052_Prototype0", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se3Normal_1119114091_Prototype1", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se3Normal_2244249535_Prototype2", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se3Normal_1635459503_Prototype3", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se4Timeout_2802593232_Prototype0", localSupervision), true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se5ConsecutiveSrcError_379990708_Prototype0", localSupervision),
              true);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se5ConsecutiveSrcError_3153836943_Prototype1", localSupervision),
              true);

    // 10. Construction of Global Supervisions
    bool flagGlobalSuccess =
        flatCfgFactory1->createGlobalSupervisions(globalSupervision, localSupervision, processStates);

    ASSERT_EQ(flagGlobalSuccess, true);
    ASSERT_EQ(globalSupervision.size(), 6);
    ASSERT_EQ(isInVector("GlobalSupervision_0", globalSupervision), true);
    ASSERT_EQ(isInVector("GlobalSupervision_1", globalSupervision), true);
    ASSERT_EQ(isInVector("GlobalSupervision_2", globalSupervision), true);
    ASSERT_EQ(isInVector("GlobalSupervision_3", globalSupervision), true);
    ASSERT_EQ(isInVector("GlobalSupervision_4", globalSupervision), true);
    ASSERT_EQ(isInVector("GlobalSupervision_5", globalSupervision), true);

    // 11. Construction of Recovery Notification
    bool flagNotificationSuccess = flatCfgFactory1->createRecoveryNotifications(notification, globalSupervision);

    ASSERT_EQ(flagNotificationSuccess, true);
    ASSERT_EQ(notification.size(), 4);
    ASSERT_EQ(isInVector("RecoveryNotification_1", notification), true);
    ASSERT_EQ(isInVector("RecoveryNotification_2", notification), true);
    ASSERT_EQ(isInVector("RecoveryNotification_3", notification), true);
    ASSERT_EQ(isInVector("", notification), true);  // dummy notification has empty name
}

/// @page FactoryFlatCfgCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creation of objects for software cluster 2**
/// Refer to 'VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/' configurations
///
/// ========= ========================================= =============================================================
/// Test Step Description                                       Expected objects
/// ========= ========================================= =============================================================
///     1     | Verification of FlatCfg access          | FlatCfg for "CT_InterfaceSupervision" is read successfully.
///           |                                         | flagTestReadiness = True
///           |                                         | flagInitSuccess = True
///     2     | Construction of Process States          | 1 process:
///           |                                         | "phm_se6Normal"
///     3     | Construction of SupervisedEntity        | 1 shared memory:
///           | SharedMemories                          | "/phm_phm_se6Normal_2969477353_Prototype0"
///     4     | Construction of SupervisedEntity        | 1 SupervisedEntity Interface:
///           | Interfaces                              | "/phm_phm_se6Normal_2969477353_Prototype0"
///     5     | Construction of SupervisionCheckpoints  | 2 Supervision Checkpoints (Name, Id):
///           |                                         | "SupervisionCheckpoint_se6_Initial_T2", 0
///           |                                         | "SupervisionCheckpoint_se6_Final_T2",   1
///     6     | Construction of Alive Supervisions      | 1 Alive Supervision:
///           |                                         | "AliveSupervision_se6"
///     7     | Construction of Logical Supervisions    | 1 Logical Supervision:
///           |                                         | "LogicalSupervision_se6_T2"
///     8     | Construction of Deadline Supervisions   | 1 Deadline Supervision:
///           |                                         | "DeadlineSupervision_se6_Prototype0_T2"
///     9     | Construction of Local Supervisions      | 1 Local Supervision:
///           |                                         | "LocalSupervision_se6_T2"
///    10     | Construction of Global Supervisions     | 1 Global Supervision:
///           |                                         | "GlobalSupervision_0_T2"
///    11     | Construction of Recovery Notification   | 0 Recovery notification
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_FlatCfg_SCT, ComponentTest2SwCluster2)
{
    // 1. Verify if FlatCfg binary is read successfully
    ASSERT_EQ(flagTestReadiness, true);
    std::unique_ptr<factory::FlatCfgFactory> flatCfgFactory2 =
        std::unique_ptr<factory::FlatCfgFactory>(new factory::FlatCfgFactory(defaultBufferConfig));
    bool flagInitSuccess = flatCfgFactory2->init(*flatCfgPhm_p, "CT_InterfaceSupervision");
    ASSERT_EQ(flagInitSuccess, true);

    // 2. Construction of Process States
    bool flagProcStateSuccess = flatCfgFactory2->createProcessStates(processStates, processStateReader);

    ASSERT_EQ(flagProcStateSuccess, true);
    ASSERT_EQ(processStates.size(), 1);
    ASSERT_EQ(isInVector("phm_se6Normal", processStates), true);

    // 3. Construction of Supervised Entity Shared Memories
    bool flagSupIpcSuccess = flatCfgFactory2->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs);

    ASSERT_EQ(flagSupIpcSuccess, true);
    ASSERT_EQ(supervisedEntityIfIpcs.size(), 1);
    ASSERT_EQ(isInVector("/phm_phm_se6Normal_206595354_Prototype0", supervisedEntityIfIpcs), true);

    // 4. Construction of Supervised Entity Interfaces
    bool flagSupIfSuccess =
        flatCfgFactory2->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates);

    ASSERT_EQ(flagSupIfSuccess, true);
    ASSERT_EQ(supervisedEntityInterfaces.size(), 1);
    ASSERT_EQ(isInVector("/phm_phm_se6Normal_206595354_Prototype0", supervisedEntityInterfaces), true);

    // 5. Construction of Supervision Checkpoints
    bool flagSupCheckpointsSuccess =
        flatCfgFactory2->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces);

    ASSERT_EQ(flagSupCheckpointsSuccess, true);
    ASSERT_EQ(checkpoints.size(), 2);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se6_Initial_T2", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se6_Final_T2", 1, checkpoints), true);

    // 6. Construction of Alive Supervisions
    bool flagAliveSuccess = flatCfgFactory2->createAliveSupervisions(aliveSupervision, checkpoints, processStates);

    ASSERT_EQ(flagAliveSuccess, true);
    ASSERT_EQ(aliveSupervision.size(), 1);
    ASSERT_EQ(isInVector("AliveSupervision_se6", aliveSupervision), true);

    // 7. Construction of Logical Supervisions
    bool flagLogicalSuccess =
        flatCfgFactory2->createLogicalSupervisions(logicalSupervision, checkpoints, processStates);

    ASSERT_EQ(flagLogicalSuccess, true);
    ASSERT_EQ(logicalSupervision.size(), 1);

    // 8. Construction of Deadline Supervisions
    bool flagDeadlineSuccess =
        flatCfgFactory2->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates);

    ASSERT_EQ(flagDeadlineSuccess, true);
    ASSERT_EQ(deadlineSupervision.size(), 1);
    ASSERT_EQ(isInVector("DeadlineSupervision_se6_Prototype0_T2", deadlineSupervision), true);

    // 9. Construction of Local Supervisions
    bool flagLocalSuccess = flatCfgFactory2->createLocalSupervisions(localSupervision, aliveSupervision,
                                                                     deadlineSupervision, logicalSupervision);

    ASSERT_EQ(flagLocalSuccess, true);
    ASSERT_EQ(localSupervision.size(), 1);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se6Normal_206595354_Prototype0", localSupervision), true);

    // 10. Construction of Global Supervisions
    bool flagGlobalSuccess =
        flatCfgFactory2->createGlobalSupervisions(globalSupervision, localSupervision, processStates);

    ASSERT_EQ(flagGlobalSuccess, true);
    ASSERT_EQ(globalSupervision.size(), 1);
    ASSERT_EQ(isInVector("GlobalSupervision_0_T2", globalSupervision), true);

    // 11. Construction of Recovery Notification
    bool flagNotificationSuccess = flatCfgFactory2->createRecoveryNotifications(notification, globalSupervision);

    ASSERT_EQ(flagNotificationSuccess, true);
    ASSERT_EQ(notification.size(), 0);
}

/// @page FactoryFlatCfgCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Creation of objects for software cluster 3**
/// Refer to 'VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/' configurations
///
/// ========= ========================================= =============================================================
/// Test Step Description                                       Expected objects
/// ========= ========================================= =============================================================
///     1     | Verification of FlatCfg access          | FlatCfg for "CT_Interface" is read successfully.
///           |                                         | flagTestReadiness = True
///           |                                         | flagInitSuccess = True
///     2     | Construction of Process States          | 1 process:
///           |                                         | "phm_se7Normal"
///     3     | Construction of SupervisedEntity        | 1 shared memory:
///           | SharedMemories                          | "/phm_phm_se7Normal_3258221228_Prototype0"
///     4     | Construction of SupervisedEntity        | 1 SupervisedEntity Interface:
///           | Interfaces                              | "/phm_phm_se7Normal_3258221228_Prototype0"
///     5     | Construction of SupervisionCheckpoints  | 2 Supervision Checkpoints (Name, Id):
///           |                                         | "SupervisionCheckpoint_se7_Initial_T3", 0
///           |                                         | "SupervisionCheckpoint_se7_Final_T3",   1
///     6     | Construction of Alive Supervisions      | 0 Alive Supervisions
///     7     | Construction of Logical Supervisions    | 0 Logical Supervisions
///     8     | Construction of Deadline Supervisions   | 0 Deadline Supervisions
///     9     | Construction of Local Supervisions      | 0 Local Supervisions
///    10     | Construction of Global Supervisions     | 0 Global Supervisions
///    11     | Construction of Recovery Notification   | 0 Recovery notification
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_FlatCfg_SCT, ComponentTest3SwCluster3)
{
    // 1. Verify if FlatCfg binary is read successfully
    ASSERT_EQ(flagTestReadiness, true);
    std::unique_ptr<factory::FlatCfgFactory> flatCfgFactory3 =
        std::unique_ptr<factory::FlatCfgFactory>(new factory::FlatCfgFactory(defaultBufferConfig));
    bool flagInitSuccess = flatCfgFactory3->init(*flatCfgPhm_p, "CT_Interface");
    ASSERT_EQ(flagInitSuccess, true);

    // 2. Construction of Process States
    bool flagProcStateSuccess = flatCfgFactory3->createProcessStates(processStates, processStateReader);

    ASSERT_EQ(flagProcStateSuccess, true);
    ASSERT_EQ(processStates.size(), 1);
    ASSERT_EQ(isInVector("phm_se7Normal", processStates), true);

    // 3. Construction of Supervised Entity Shared Memories
    bool flagSupIpcSuccess = flatCfgFactory3->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs);

    ASSERT_EQ(flagSupIpcSuccess, true);
    ASSERT_EQ(supervisedEntityIfIpcs.size(), 1);
    ASSERT_EQ(isInVector("/phm_phm_se7Normal_945513164_Prototype0", supervisedEntityIfIpcs), true);

    // 4. Construction of Supervised Entity Interfaces
    bool flagSupIfSuccess =
        flatCfgFactory3->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates);

    ASSERT_EQ(flagSupIfSuccess, true);
    ASSERT_EQ(supervisedEntityInterfaces.size(), 1);
    ASSERT_EQ(isInVector("/phm_phm_se7Normal_945513164_Prototype0", supervisedEntityInterfaces), true);

    // 5. Construction of Supervision Checkpoints
    bool flagSupCheckpointsSuccess =
        flatCfgFactory3->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces);

    ASSERT_EQ(flagSupCheckpointsSuccess, true);
    ASSERT_EQ(checkpoints.size(), 2);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se7_Initial_T3", 0, checkpoints), true);
    ASSERT_EQ(isInVector("SupervisionCheckpoint_se7_Final_T3", 1, checkpoints), true);

    // 6. Construction of Alive Supervisions
    bool flagAliveSuccess = flatCfgFactory3->createAliveSupervisions(aliveSupervision, checkpoints, processStates);

    ASSERT_EQ(flagAliveSuccess, true);

    // 7. Construction of Logical Supervisions
    bool flagLogicalSuccess =
        flatCfgFactory3->createLogicalSupervisions(logicalSupervision, checkpoints, processStates);

    ASSERT_EQ(flagLogicalSuccess, true);
    ASSERT_EQ(logicalSupervision.size(), 0);

    // 8. Construction of Deadline Supervisions
    bool flagDeadlineSuccess =
        flatCfgFactory3->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates);

    ASSERT_EQ(flagDeadlineSuccess, true);
    ASSERT_EQ(deadlineSupervision.size(), 0);

    // 9. Construction of Local Supervisions
    bool flagLocalSuccess = flatCfgFactory3->createLocalSupervisions(localSupervision, aliveSupervision,
                                                                     deadlineSupervision, logicalSupervision);

    ASSERT_EQ(flagLocalSuccess, true);
    ASSERT_EQ(localSupervision.size(), 1);
    ASSERT_EQ(isInVector("LocalSupervision_of_phm_phm_se7Normal_945513164_Prototype0", localSupervision), true);

    // 10. Construction of Global Supervisions
    bool flagGlobalSuccess =
        flatCfgFactory3->createGlobalSupervisions(globalSupervision, localSupervision, processStates);

    ASSERT_EQ(flagGlobalSuccess, true);
    ASSERT_EQ(globalSupervision.size(), 1);

    // 11. Construction of Recovery Notification
    bool flagNotificationSuccess = flatCfgFactory3->createRecoveryNotifications(notification, globalSupervision);

    ASSERT_EQ(flagNotificationSuccess, true);
    ASSERT_EQ(notification.size(), 0);
}

/// @page FactoryFlatCfgCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify load invalid SwCluster name**
/// Refer to 'VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/' configurations
///
/// ========= ========================================= =============================================================
/// Test Step Description                                       Expected objects
/// ========= ========================================= =============================================================
///     1     | Invalid load of swcluster               | failure, Error log is obtained
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_FlatCfg_SCT, FailLoadingSWC)
{
    // 1. Invalid load of software cluster.
    flatcfg::FlatCfg* flatCfgPhm = new flatcfg::FlatCfg(flatbuffers::vrte::PHM{});
    ara::core::Result<ara::core::Vector<ara::core::String>> listSwClustersPhm = flatCfgPhm->getSwClusterList();
    ara::core::Result<std::shared_ptr<void>> result = flatCfgPhm->load("rh");
    EXPECT_EQ(result.Error().Value(), static_cast<std::int32_t>(flatcfg::FlatCfgErrorCode::kInvalidSWCLName));

    std::unique_ptr<factory::FlatCfgFactory> flatCfgFactory =
        std::unique_ptr<factory::FlatCfgFactory>(new factory::FlatCfgFactory(defaultBufferConfig));

    bool flagInit = flatCfgFactory->init(*flatCfgPhm, "C_Interface");
    EXPECT_EQ(flagInit, false);
    flagInit = flatCfgFactory->init(*flatCfgPhm, "UT_Interface");
    EXPECT_EQ(flagInit, false);
}

/// @page FactoryFlatCfgCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction of Process states and Supervisions fails due to insufficient heap memory**
/// Refer to 'VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/' configurations
///
/// ========= ========================================= =============================================================
/// Test Step Description                                       Expected objects
/// ========= ========================================= =============================================================
///     1     | Setup and initialize flat config        | FlatCfg for "CT_InterfaceSupervisionRecovery"
///           | factory                                 | is read successfully.
///     2     | Construct process states and            | Throws std::bad_alloc
///           | supervisions while mocking new operator |
///           | to simulate insufficient memory         |
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_FlatCfg_SCT, VerifySupervisions_InCaseOfInsufficientMemory)
{
    // 1. Construct flat config factory.
    std::unique_ptr<factory::FlatCfgFactory> flatCfgFactory4 =
        std::unique_ptr<factory::FlatCfgFactory>(new factory::FlatCfgFactory(defaultBufferConfig));
    ASSERT_TRUE(flatCfgFactory4->init(*flatCfgPhm_p, "CT_InterfaceSupervisionRecovery"));

    // 2. Construct process states and supervision with new operator mock
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifexm::ProcessState) * 5;
    ASSERT_FALSE(flatCfgFactory4->createProcessStates(processStates, processStateReader));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ipc::SharedMemory) * 10;
    ASSERT_FALSE(flatCfgFactory4->createSupervisedEntityIfIpcs(supervisedEntityIfIpcs));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::CheckpointObserver) * 22;
    ASSERT_FALSE(flatCfgFactory4->createSupervisionCheckpoints(checkpoints, supervisedEntityInterfaces));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Alive) * 3;
    ASSERT_FALSE(flatCfgFactory4->createAliveSupervisions(aliveSupervision, checkpoints, processStates));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Local) * 10;
    ASSERT_FALSE(flatCfgFactory4->createLocalSupervisions(localSupervision, aliveSupervision, deadlineSupervision,
                                                          logicalSupervision));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Global) * 6;
    ASSERT_FALSE(flatCfgFactory4->createGlobalSupervisions(globalSupervision, localSupervision, processStates));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Logical) * 3;
    ASSERT_FALSE(flatCfgFactory4->createLogicalSupervisions(logicalSupervision, checkpoints, processStates));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(supervision::Deadline) * 14;
    ASSERT_FALSE(flatCfgFactory4->createDeadlineSupervisions(deadlineSupervision, checkpoints, processStates));
    s_mockNewfailNewOperation = false;

    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(recovery::Notification) * 4;
    ASSERT_FALSE(flatCfgFactory4->createRecoveryNotifications(notification, globalSupervision));
    s_mockNewfailNewOperation = false;

    supervisedEntityIfIpcs.clear();
    for (uint8_t index{0U}; index < 10; index++)
    {
        supervisedEntityIfIpcs.emplace_back("Dummy_port", 100);
    }
    s_mockNewfailNewOperation = true;
    s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
    s_mockNewSizeOfElementInWhichAllocationToFail = sizeof(ifappl::SupervisedEntityIfDaemon) * 10;
    ASSERT_FALSE(
        flatCfgFactory4->createSupervisedEntityIf(supervisedEntityInterfaces, supervisedEntityIfIpcs, processStates));
    s_mockNewfailNewOperation = false;
}

/// @page FactoryFlatCfgCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify loading of machine configuration**
/// Refer to 'VRTE_SCT/factory/flatcfg/model_{ARA_VERSION}/' configurations
///
/// ========= ========================================= =============================================================
/// Test Step Description                                       Expected objects
/// ========= ========================================= =============================================================
///     1    | Initialize machine config factory       | Successfully initialized
///     2    | Retrieve PhmConfig settings             | All values match the values defined in ARXML
///          |                                         | Default value expected for `bufferSizeSupervisedEntity`
///     3    | Retrieve the watchdog settings          | All values match the values defined in ARXML
/// ========= ========================================= =============================================================
///
/// @endverbatim
/// @}
TEST_F(Factory_FlatCfg_SCT, LoadingMachineConfiguration)
{
    // 1
    factory::MachineConfigFactory machineConfigFactory;
    ASSERT_TRUE(machineConfigFactory.init());

    // 2
    const auto bufferConfig = machineConfigFactory.getSupervisionBufferConfig();
    ASSERT_THAT(bufferConfig.bufferSizeAliveSupervision, Eq(100));
    ASSERT_THAT(bufferConfig.bufferSizeDeadlineSupervision, Eq(101));
    ASSERT_THAT(bufferConfig.bufferSizeLogicalSupervision, Eq(102));
    ASSERT_THAT(bufferConfig.bufferSizeLocalSupervision, Eq(103));
    ASSERT_THAT(bufferConfig.bufferSizeGlobalSupervision, Eq(104));
    ASSERT_THAT(bufferConfig.bufferSizeSupervisedEntity,
                Eq(factory::StaticConfig::k_DefaultSupervisedEntityBufferElements));
    ASSERT_THAT(machineConfigFactory.getCycleTimeInNs(), Eq(50 * 1000000 /*ns per ms*/));
    ASSERT_THAT(machineConfigFactory.isPhmShutdownEnabled(), Eq(true));

    // 3
    const auto watchdogs = machineConfigFactory.getDeviceConfigurations();
    ASSERT_TRUE(watchdogs.has_value());
    ASSERT_THAT(*watchdogs, SizeIs(1));
    ASSERT_THAT((*watchdogs)[0].fileName, Eq("/dev/watchdog"));
    ASSERT_THAT((*watchdogs)[0].timeoutMax, Eq(123));
    ASSERT_THAT((*watchdogs)[0].canBeDeactivated, Eq(true));
    ASSERT_THAT((*watchdogs)[0].needsMagicClose, Eq(true));
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    return result;
}
