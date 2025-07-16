//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/string_view.h>
#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

#include "MockNotification.hpp"
#include "ara/phm/phmlib/SupervisedEntityImpl.h"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;

namespace tests
{
namespace componenttests
{

namespace
{
constexpr uint32_t kCpMinId = 0U;
constexpr uint32_t kCpMidId = 100U;
constexpr uint32_t KCpMaxId = UINT32_MAX;
const ara::core::String kIpcChannelName("phm_ProcessName_InterfaceId_PrototypeName");
}  // namespace

struct Data
{
    timers::NanoSecondType timestamp{0U};
    uint32_t checkpointId{0U};
    bool isDataLoss{false};
    ara::core::String refProcessName{""};
};

ara::core::Vector<int16_t> emptyFgStates{};
ara::core::Vector<ifexm::ProcessState*> emptyProcessStates{};
std::unique_ptr<supervision::CheckpointSupervisionCfg> getEmptySupervisionCfg()
{
    std::unique_ptr<supervision::CheckpointSupervisionCfg> supervisionCfg{
        std::make_unique<supervision::CheckpointSupervisionCfg>(emptyFgStates, emptyProcessStates)};
    supervisionCfg->cfgName_p = "SimulateSupervision";
    return supervisionCfg;
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Helper class: SimulateSupervision - used to simulate the supervision of checkpoints.***
///
/// _`SimulateSupervision`
///
/// @endverbatim
/// @}
class SimulateSupervision : public supervision::ICheckpointSupervision
{
public:
    SimulateSupervision(std::vector<Data>& f_receivedData_r) :
        ICheckpointSupervision(*(getEmptySupervisionCfg())), receivedData_r(f_receivedData_r)
    {
    }

    void updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept(true) override
    {
        receivedData_r.push_back({f_observable_r.getTimestamp(), f_observable_r.getId(),
                                  f_observable_r.getDataLossEvent(),
                                  ara::core::String(f_observable_r.getProcess()->getConfigName())});
    }

    void updateData(const ifexm::ProcessState& f_processState_r) noexcept(true)
    {
        static_cast<void>(f_processState_r);
    }

    void evaluate(const timers::NanoSecondType f_syncTimestamp) override
    {
        static_cast<void>(f_syncTimestamp);
    }

    EStatus getStatus(void) const noexcept(true) override
    {
        return EStatus::expired;
    }

    timers::NanoSecondType getTimestamp(void) const noexcept(true) override
    {
        return (1 * 1000 * 1000);
    }

private:
    std::vector<Data>& receivedData_r;
};

// clang-format off
/// @brief Interface Application (ifappl) Component Test
///
/// @page IfApplCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: InterfaceApplication_SCT
///      :id: TS_CT_INTERFACE-APPLICATION
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_IFAPPL,
///         DD_CHECKPOINT_TIMESTAMPS,
///         DD_OBSERVER_PATTERN_CHAIN,
///         DD_SUPERVISED_ENTITY_BUFFERS,
///         DD_SYNC_TIMESTAMP,
///         SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_fault_inj,
///         test_interface,
///         test_SWS_PHM_01228,
///         no_test_ASWS_HM_00460,
///         no_test_ASWS_HM_00461,
///         no_test_ASWS_HM_00295
///
///      **Test Scope**
///
///          This component test is focusing on Interface Application (ifappl) component.
///          The data sharing between Application <-> Daemon is verified as it is described in sequence diagram(s):
///
///          - :ref:`seq-report-checkpoints`
///          - :ref:`seq-activate-supervised-entity-interface`
///          - :ref:`seq-read-supervised-entity-interface`
///
///          The component test SetUp() for each test case is done according to sequence diagram:
///
///          - :ref:`seq-construct-supervised-entity-interface`
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Interface Application (ifappl)
///          - Interface Execution Manager (ifexm)
///          - Inter process communication (ipc)
///          - Timers
///
///          PhmLibrary is not used, a fake Supervision is used for subscribing to all
///          created checkpoints to confirm the receiving of data via updateData() method.
///
///      **Test Method Rationales**
///
///         The configuration variants (equivalence classes, boundary values) are tested in details in the corresponding
///         unit tests and binary tests. Therefore not repeated on component test level.
///
///             +----------------------------------+-----------------+--------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
///             | Functionality                    | Test Method     | Class / Details                                              | Test case reference                                                                                     |
///             +==================================+=================+==============================================================+=========================================================================================================+
///             | Report Checkpoints,              | Equivalence,    | | - Process not running [idle || starting || sigterm || off] | | `InterfaceInactive_ReceiveNotPossible`_                                                               |
///             | activate & read SE interface     | Interface,      | | - sync timestamp considered                                | | `SyncTimestamp`_                                                                                      |
///             |                                  | Boundary        | | - Undefined checkpoint reported                            | | `InterfaceActive_ReportOfUndefinedCheckpointGetsIgnored`_                                             |
///             |                                  | Fault Injection | |                                                            | |                                                                                                       |
///             |                                  |                 | | - Process running [init || running]                        | | `InterfaceActive_ReceivePossible`_                                                                    |
///             |                                  |                 | |                                                            | | `InterfaceActive_ReceivedTsEqualsSentTs`_                                                             |
///             |                                  |                 | |                                                            | |                                                                                                       |
///             |                                  |                 | | - Process no longer running                                | | `InterfaceActiveDeactivate_ReceiveNotPossible`_                                                       |
///             |                                  |                 | | - Process again running [init || running]                  | | `InterfaceActiveDeactivateActivate_ReceivePossible`_                                                  |
///             |                                  |                 | |                                                            | |                                                                                                       |
///             |                                  |                 | | - Buffer usage                                             | |                                                                                                       |
///             |                                  |                 | |   - Min [0]                                                | | `InterfaceActive_NoCheckpointsReported`_                                                              |
///             |                                  |                 | |   - Common [3]                                             | | `InterfaceActive_ReceivePossible`_ and others                                                         |
///             |                                  |                 | |   - Max [512]                                              | | `MaxBufferUsage`_                                                                                     |
///             |                                  |                 | |   - Overflow [>512]                                        | | `ExceedBufferSize`_ and `ExceedBufferSizeDeactivateActivate`_                                         |
///             |                                  |                 | |                                                            | |                                                                                                       |
///             |                                  |                 | | - Timestamp boundary                                       | | `InterfaceActive_ReceivePossible_TSBoundary`_                                                         |
///             |                                  |                 | |   - [0]: Failed to get monotonic clock                     | |                                                                                                       |
///             |                                  |                 | |   - [1..UINT64_MAX]: Valid                                 | |                                                                                                       |
///             +----------------------------------+-----------------+--------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
///             | Read Supervised Entity Interface | Fault Injection | | - Failed to remove element from IPC channel                | | Unit test: :ref:`VerifyErrorRemovingElementFromIpc<VerifyErrorReaction_ErrorRemovingElementFromIpc>`  |
///             |                                  |                 | | - Error reading from IPC                                   | | Unit test: :ref:`VerifyErrorReadingFromIpc<VerifyErrorReaction_ErrorReadingFromIpc>`                  |
///             |                                  |                 | | - Buffer overflow on IPC server                            | | `ExceedBufferSize`_                                                                                   |
///             |                                  |                 | |                                                            | | `ExceedBufferSizeDeactivateActivate`_                                                                 |
///             |                                  |                 | |                                                            | | Mentioned unit tests are part of :need: `TS_UT_SUPERVISED-ENTITY-IF-DAEMON`                           |
///             +----------------------------------+-----------------+--------------------------------------------------------------+---------------------------------------------------------------------------------------------------------+
///
///      | Interface tests:
///      | The :need:`SC_BOSCH_VRTE_SAF_IFAPPL` interfaces are tested as following.
///
///        +----------------------------------+------------------------------------------------------------------------------------+
///        | Interface                        | Test details                                                                       |
///        +----------------------------------+------------------------------------------------------------------------------------+
///        | Component: Timers                | | For example in `SyncTimestamp`_                                                  |
///        |                                  |                                                                                    |
///        +----------------------------------+------------------------------------------------------------------------------------+
///        | Component: Supervision           | | See `SimulateSupervision`_                                                       |
///        |                                  | | - Uses functionality of superclass supervision::ICheckpointSupervision           |
///        |                                  | | - Used in all tests                                                              |
///        +----------------------------------+------------------------------------------------------------------------------------+
///        | Component: Interface EXM         | | Refer to table above:                                                            |
///        |                                  | | - all tests listed in Report Checkpoints, activate & read SE interface           |
///        +----------------------------------+------------------------------------------------------------------------------------+
///
///         Requirement based tests:
///
///             +-----------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
///             | Requirement                                                     | Test details                                                                                     |
///             +-----------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
///             | All 'no_test' tagged requirements                               | Intentionally covered by qualification test only                                                 |
///             |                                                                 | (unit or binary test)                                                                            |
///             +-----------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
///             | :need:`SWS_PHM_01228`                                           | | `InterfaceActive_ReportOfUndefinedCheckpointGetsIgnored`_, see also table above.               |
///             +-----------------------------------------------------------------+--------------------------------------------------------------------------------------------------+
///             | :need:`SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047`      | | `InterfaceActive_ReceivedTsEqualsSentTs`_, see also table above                                |
///             +-----------------------------------------------------------------+--------------------------------------------------------------------------------------------------+

///
///      **Common configuration setup**
///
///         The same configuration is used in all tests, see SetUp() method. The configuration variants (equivalence classes, boundary values) are tested in details on unit level. 
///
///         | 1 Shared memory (for each daemon and lib):
///         |   path: "/phm_ProcessName_InterfaceId_PrototypeName"
///         | 1 Supervised Entity Interface (for each daemon and lib):
///         |   interface name: path name of shared memory
///         |   3 processes
///         | 3 Checkpoints (all connected to interface daemon)
///         | 1 Simulated supervision
///         |   Subscribed to all checkpoints
///
///         Following parameters are tested regarding boundary values:
///
///             +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///             | Parameter type                   | Type            | Class / Details                             | Values                                                                                    |
///             +==================================+=================+=============================================+===========================================================================================+
///             | Process ids                      | Valid           | [INT16_MIN..INT16_MAX]                      | | Name: "ProcessMin", Id: INT16_MIN                                                       |
///             |                                  |                 |                                             | | Name: "ProcessMid", Id: 100                                                             |
///             |                                  |                 |                                             | | Name: "ProcessMax", Id: INT16_MAX                                                       |
///             |                                  |                 |                                             | | Used for example in `InterfaceActive_ReceivePossible`_                                  |
///             +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///             | Checkpoint ids                   | Valid           | [0..UINT32_MAX]                             | | Name: "CPMin", Id: 0                                                                    |
///             |                                  |                 |                                             | | Name: "CPMid", Id: 100                                                                  |
///             |                                  |                 |                                             | | Name: "CPMax", Id: UINT32_MAX                                                           |
///             |                                  |                 |                                             | | Used for example in `InterfaceActive_ReceivePossible`_                                  |
///             +----------------------------------+-----------------+---------------------------------------------+-------------------------------------------------------------------------------------------+
///
///      **Test cases**
///
///      .. doxygenpage:: IfApplCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class InterfaceApplication_SCT : public ::testing::Test
{
public:
    InterfaceApplication_SCT()
    {
    }
    void SetUp() override
    {
        // Setup Daemon
        //   Setup Shared Memory
        ipcServerDaemon_p = std::make_unique<ifappl::CheckpointIpcServer>();
        ASSERT_TRUE(ipcServerDaemon_p->init(kIpcChannelName));

        //   SupervisedEntity Daemon interface
        supervisedEntityInterfaceDaemon_p =
            std::make_unique<ifappl::SupervisedEntityIfDaemon>(*ipcServerDaemon_p, kIpcChannelName.c_str());

        //   Setup Process
        ifexm::ProcessCfg processCfg1;
        processCfg1.processShortName = "ProcessMin";
        processCfg1.processId = INT16_MIN;
        refProcesses.emplace_back(processCfg1);
        ifexm::ProcessCfg processCfg2;
        processCfg2.processShortName = "ProcessMid";
        processCfg2.processId = 0;
        refProcesses.emplace_back(processCfg2);
        ifexm::ProcessCfg processCfg3;
        processCfg3.processShortName = "ProcessMax";
        processCfg3.processId = INT16_MAX;
        refProcesses.emplace_back(processCfg3);

        for (auto& process : refProcesses)
        {
            process.attachObserver(*supervisedEntityInterfaceDaemon_p);
        }

        //   Setup Checkpoints
        checkpoints.emplace_back("CPMin", kCpMinId, &refProcesses.at(0));
        checkpoints.emplace_back("CPMid", kCpMidId, &refProcesses.at(1));
        checkpoints.emplace_back("CPMax", KCpMaxId, &refProcesses.at(2));
        for (auto& checkpoint : checkpoints)
        {
            supervisedEntityInterfaceDaemon_p->attachCheckpoint(checkpoint);
        }

        //   Simulated Supervision
        simSupervision_p = std::make_unique<SimulateSupervision>(receivedData);
        for (auto& checkpoint : checkpoints)
        {
            checkpoint.attachObserver(*simSupervision_p);
        }
        receivedData.clear();

        // Setup Library
        ipcClientLib_p = std::make_unique<ara::phm::SupervisedEntityImpl::CheckpointIpcClient>();
        ASSERT_TRUE(ipcClientLib_p->init(kIpcChannelName));
    }

    void verifyCheckpoints(bool isDataLoss = false)
    {
        auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
        supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
        ASSERT_EQ(receivedData.size(), 3);
        EXPECT_EQ(receivedData.at(0).checkpointId, kCpMinId);
        EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
        EXPECT_EQ(receivedData.at(0).isDataLoss, isDataLoss);
        EXPECT_STREQ(receivedData.at(0).refProcessName.c_str(), "ProcessMin");

        EXPECT_EQ(receivedData.at(1).checkpointId, kCpMidId);
        EXPECT_LE(receivedData.at(1).timestamp, syncTimestamp);
        EXPECT_EQ(receivedData.at(1).isDataLoss, isDataLoss);
        EXPECT_STREQ(receivedData.at(1).refProcessName.c_str(), "ProcessMid");

        EXPECT_EQ(receivedData.at(2).checkpointId, KCpMaxId);
        EXPECT_LE(receivedData.at(2).timestamp, syncTimestamp);
        EXPECT_EQ(receivedData.at(2).isDataLoss, isDataLoss);
        EXPECT_STREQ(receivedData.at(2).refProcessName.c_str(), "ProcessMax");
        receivedData.clear();
    }

    void fillBuffer()
    {
        for (uint32_t report{0U}; report < (ifappl::k_maxCheckpointBufferElements); report++)
        {
            ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
        }
    }

    void overflowBuffer()
    {
        fillBuffer();
        ASSERT_FALSE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
        ASSERT_TRUE(ipcServerDaemon_p->hasOverflow());
    }

    std::unique_ptr<ifappl::CheckpointIpcServer> ipcServerDaemon_p;
    std::unique_ptr<ifappl::SupervisedEntityIfDaemon> supervisedEntityInterfaceDaemon_p;
    ara::core::Vector<ifexm::ProcessState> refProcesses;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;

    std::unique_ptr<ara::phm::SupervisedEntityImpl::CheckpointIpcClient> ipcClientLib_p;
    std::unique_ptr<SimulateSupervision> simSupervision_p;
    std::vector<Data> receivedData;
};

class InterfaceApplication_Parameterized_SCT
    : public ::testing::WithParamInterface<bosch::vrte::saf::ifexm::ProcessState::EProcState>,
      public InterfaceApplication_SCT
{
};

class InterfaceApplication_Parameterized_SCT_ProcessNotActive : public InterfaceApplication_Parameterized_SCT
{
};
class InterfaceApplication_Parameterized_SCT_ProcessActive : public InterfaceApplication_Parameterized_SCT
{
};

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface inactive**
///
/// _`InterfaceInactive_ReceiveNotPossible`
///
/// ========= =================================================== ===================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ===================================
///   Setup   | Use common setup                                  |
///     1     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: idle (default value)            |
///           |   RUN2: Process1: starting                        |
///           |   RUN3: Process1: sigterm                         |
///           |   RUN4: Process1: off                             |
///     2     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 100                                |
///           |   3. report id UINT32_MAX                         |
///     3     | Check for new data                                | Nothing is received as interface
///           |                                                   | is inactive
///           |                                                   | (Activation is done with spawn
///           |                                                   | of process only theoretical case)
/// ========= =================================================== ===================================
///
/// @endverbatim
/// @}

TEST_P(InterfaceApplication_Parameterized_SCT_ProcessNotActive, InterfaceInactive_ReceiveNotPossible)
{
    // 1
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 2
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMidId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), KCpMaxId));

    // 3
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

INSTANTIATE_TEST_CASE_P(
    InactiveProcessStates, InterfaceApplication_Parameterized_SCT_ProcessNotActive,
    ::testing::Values(bosch::vrte::saf::ifexm::ProcessState::EProcState::idle,
                      bosch::vrte::saf::ifexm::ProcessState::EProcState::starting,
                      bosch::vrte::saf::ifexm::ProcessState::EProcState::sigterm,
                      bosch::vrte::saf::ifexm::ProcessState::EProcState::off),
    [](const ::testing::TestParamInfo<InterfaceApplication_Parameterized_SCT_ProcessNotActive::ParamType>& info)
    {
        const std::string name = "ProcessState" + std::to_string(static_cast<int>(info.param));
        return name;
    });

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface active**
///
/// _`InterfaceActive_ReceivePossible`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: initializing                    |
///           |   RUN2: Process1: running                         |
///     2     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 100                                |
///           |   3. report id UINT32_MAX                         |
///     3     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 100, UINT32_MAX]
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: [false, false, false]
///           |                                                   | - Processes: ["ProcessMin",
///           |                                                   |   "ProcessMid", "ProcessMax"]
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_P(InterfaceApplication_Parameterized_SCT_ProcessActive, InterfaceActive_ReceivePossible)
{
    // 1
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 2
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMidId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), KCpMaxId));

    // 3
    verifyCheckpoints();
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Received timestamp equals sent timestamp**
///
/// _`InterfaceActive_ReceivedTsEqualsSentTs`
///
/// :need:`SWS_SAF_PHM_TRANSFER_OF_REPORTED_CHECKPOINTS_00047`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: initializing                    |
///           |   RUN2: Process1: running                         |
///     2     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0 at 1000 ns                       |
///           |   2. report id 100 at 5000 ns                     |
///           |   3. report id UINT32_MAX at 10000 ns             |
///     3     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 100, UINT32_MAX]
///           |                                                   | - timestamp: [1000, 5000, 10000]
///           |                                                   | - Processes: ["ProcessMin",
///           |                                                   |   "ProcessMid", "ProcessMax"]
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_P(InterfaceApplication_Parameterized_SCT_ProcessActive, InterfaceActive_ReceivedTsEqualsSentTs)
{
    // 1
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 2
    const timers::NanoSecondType kTsMin = 1000;
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(kTsMin, kCpMinId));
    const timers::NanoSecondType kTsMid = 5000;
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(kTsMid, kCpMidId));
    const timers::NanoSecondType kTsMax = 10000;
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(kTsMax, KCpMaxId));

    // 3
    const timers::NanoSecondType kTsSync = 100000;
    supervisedEntityInterfaceDaemon_p->checkForNewData(kTsSync);
    ASSERT_EQ(receivedData.size(), 3);
    EXPECT_EQ(receivedData.at(0).checkpointId, kCpMinId);
    EXPECT_EQ(receivedData.at(0).timestamp, kTsMin);
    EXPECT_STREQ(receivedData.at(0).refProcessName.c_str(), "ProcessMin");
    EXPECT_EQ(receivedData.at(1).checkpointId, kCpMidId);
    EXPECT_EQ(receivedData.at(1).timestamp, kTsMid);
    EXPECT_STREQ(receivedData.at(1).refProcessName.c_str(), "ProcessMid");
    EXPECT_EQ(receivedData.at(2).checkpointId, KCpMaxId);
    EXPECT_EQ(receivedData.at(2).timestamp, kTsMax);
    EXPECT_STREQ(receivedData.at(2).refProcessName.c_str(), "ProcessMax");
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface active, but no checkpoints reported**
///
/// _`InterfaceActive_NoCheckpointsReported`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: initializing                    |
///           |   RUN2: Process1: running                         |
///     2     | Check for new data without reporting any          | No checkpoints received,
///           | checkpoints previously                            | received data is empty
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}
TEST_P(InterfaceApplication_Parameterized_SCT_ProcessActive, InterfaceActive_NoCheckpointsReported)
{
    // 1
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 2
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - test of boundary timestamps**
///
/// _`InterfaceActive_ReceivePossible_TSBoundary`
///
/// ========= ====================================================== ====================================
/// Test Step Description                                            Expected Result
/// ========= ====================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface         |
///           | by setting process to initializing                   |
///     2     | Successful report of 2 checkpoints via library:      |
///           |   1. report id 0 with timestamp 0                    |
///           |   2. report id UINT32_MAX with timestamp UINT64_MAX  |
///     3     | Check for new data                                   | All 2 checkpoints are received
///           |                                                      | - Id: [0, UINT32_MAX]
///           |                                                      | - timestamp [0, UINT64_MAX]
///           |                                                      | - data loss: [true, false]
///           |                                                      | - Processes: ["ProcessMin",
///           |                                                      |   "ProcessMax"]
///           |                                                      |
///           |                                                      | Note: For first cp data loss flag
///           |                                                      | is set as timestamp is 0
/// ========= ====================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(InterfaceApplication_SCT, InterfaceActive_ReceivePossible_TSBoundary)
{
    // 1
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 2
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(0, kCpMinId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(1, kCpMidId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(UINT64_MAX, KCpMaxId));

    // 3
    supervisedEntityInterfaceDaemon_p->checkForNewData(UINT64_MAX);

    // 4
    ASSERT_EQ(receivedData.size(), 3);

    EXPECT_EQ(receivedData.at(0).checkpointId, kCpMinId);
    EXPECT_EQ(receivedData.at(0).timestamp, 0);
    // When checkpoint is sent with timestamp 0, monotonic clock retrieval failed.
    // Therefore data loss is expected
    EXPECT_EQ(receivedData.at(0).isDataLoss, true);
    EXPECT_STREQ(receivedData.at(0).refProcessName.c_str(), "ProcessMin");

    EXPECT_EQ(receivedData.at(1).checkpointId, kCpMidId);
    EXPECT_EQ(receivedData.at(1).timestamp, 1);
    EXPECT_EQ(receivedData.at(1).isDataLoss, false);
    EXPECT_STREQ(receivedData.at(1).refProcessName.c_str(), "ProcessMid");

    EXPECT_EQ(receivedData.at(2).checkpointId, KCpMaxId);
    EXPECT_EQ(receivedData.at(2).timestamp, UINT64_MAX);
    EXPECT_EQ(receivedData.at(2).isDataLoss, false);
    EXPECT_STREQ(receivedData.at(2).refProcessName.c_str(), "ProcessMax");
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - undefined checkpoint reported**
///
/// _`InterfaceActive_ReportOfUndefinedCheckpointGetsIgnored`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           | by setting process to initializing                |
///     2     | Successful report of 1 unknown checkpoint:        |
///           |   1. report id 666                                |
///     3     | Check for new data                                | Unknown checkpoint is not received
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, InterfaceActive_ReportOfUndefinedCheckpointGetsIgnored)
{
    // 1
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 2
    constexpr uint32_t kUnknownCpId = 666;
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kUnknownCpId));

    // 3
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

INSTANTIATE_TEST_CASE_P(
    ActiveProcessStates, InterfaceApplication_Parameterized_SCT_ProcessActive,
    ::testing::Values(bosch::vrte::saf::ifexm::ProcessState::EProcState::init,
                      bosch::vrte::saf::ifexm::ProcessState::EProcState::running),
    [](const ::testing::TestParamInfo<InterfaceApplication_Parameterized_SCT_ProcessActive::ParamType>& info)
    {
        const std::string name = "ProcessState" + std::to_string(static_cast<int>(info.param));
        return name;
    });

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface activate and deactivate in cycle**
///
/// _`InterfaceActiveDeactivate_ReceiveNotPossible`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: initializing                    |
///           |   RUN2: Process1: running                         |
///     2     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 100                                |
///           |   3. report id UINT32_MAX                         |
///     3     | Deactivate request Supervised Entity interface    |
///           |   Process1: off                                   |
///     4     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 100, UINT32_MAX]
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: [false, false, false]
///     5     | Successful report of 1 checkpoints via library:   | (Not possible only theory)
///           |   1. report id 0                                  |
///     6     | Check for new data                                | Nothing is received as interface
///           |                                                   | is inactive
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_P(InterfaceApplication_Parameterized_SCT_ProcessActive, InterfaceActiveDeactivate_ReceiveNotPossible)
{
    // 1
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 2
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMidId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), KCpMaxId));

    // 3
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::off);
    refProcesses.at(0).pushData();

    // 4
    verifyCheckpoints();

    // 5
    ASSERT_EQ(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId), true);

    // 6
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface activate, deactivate, activate in cycle**
///
/// _`InterfaceActiveDeactivateActivate_ReceivePossible`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: initializing                    |
///           |   RUN2: Process1: running                         |
///     2     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 100                                |
///           |   3. report id UINT32_MAX                         |
///     3     | Deactivate request Supervised Entity interface    |
///           |   Process1: off                                   |
///     4     | Activate request Supervised Entity interface      |
///           |   RUN1: Process1: initializing                    |
///           |   RUN2: Process1: running                         |
///     5     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 100, UINT32_MAX]
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: [false, false, false]
///     6     | Successful report of 1 checkpoints via library:   |
///           |   1. report id 0                                  |
///     7     | Check for new data                                | 1 checkpoints are received
///           |                                                   | - Id: 0
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: false
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_P(InterfaceApplication_Parameterized_SCT_ProcessActive, InterfaceActiveDeactivateActivate_ReceivePossible)
{
    // 1
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 2
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMidId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), KCpMaxId));

    // 3
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::off);
    refProcesses.at(0).pushData();

    // 4
    refProcesses.at(0).setState(GetParam());
    refProcesses.at(0).pushData();

    // 5
    verifyCheckpoints();

    // 6
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));

    // 7
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 1);
    EXPECT_EQ(receivedData.at(0).checkpointId, kCpMinId);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Verify that synchronization timestamp is considered**
///
/// _`SyncTimestamp`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     2     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 100                                |
///           |   3. set syncTimestamp                            |
///           |   4. sleep for 10ms                               |
///           |   5. report id UINT32_MAX                         |
///     3     | Check for new data with manipulated syncTimestamp | 2 checkpoints are received
///           |                                                   | - Id: [0, 100]
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: [false, false]
///     4     | Check for new data                                | 1 checkpoints are received
///           |                                                   | - Id: UINT32_MAX
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: false
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, SyncTimestamp)
{
    // 1
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 2
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMidId));
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    usleep((10 * 1000));
    ASSERT_TRUE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), KCpMaxId));

    // 3
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 2);
    EXPECT_EQ(receivedData.at(0).checkpointId, kCpMinId);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
    EXPECT_EQ(receivedData.at(1).checkpointId, kCpMidId);
    EXPECT_LE(receivedData.at(1).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(1).isDataLoss, false);
    receivedData.clear();

    // 4
    syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 1);
    EXPECT_EQ(receivedData.at(0).checkpointId, KCpMaxId);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Maximum Buffer usage**
///
/// _`MaxBufferUsage`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup                                  |
///     1     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     2     | Successful report of max buffer size              |
///           | checkpoints via library:                          |
///           |   Repeatedly report id 0                          |
///     3     | Check for new data                                | max buffer size checkpoints
///           |                                                   | are received
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, MaxBufferUsage)
{
    // 1
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 2
    fillBuffer();

    // 3
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), ifappl::k_maxCheckpointBufferElements);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Exceed Buffer size**
///
/// _`ExceedBufferSize`
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup                                  |
///     1     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     2     | Successful report of max buffer size + 1          | Overflow marker will be set
///           | checkpoints via library:                          |
///           |   Repeatedly report id 0                          |
///     3     | Check for new data                                | All 3 configured checkpoints
///           |                                                   | are reporting data loss.
///     4     | Try to report another checkpoint after overflow   | Reporting fails
///           | was detected by daemon                            |
///     5     | Check for new data                                | No checkpoint received
///           |                                                   |
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, ExceedBufferSize)
{
    // 1
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 2
    overflowBuffer();

    // 3
    verifyCheckpoints(true);

    // 4
    ASSERT_FALSE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));

    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Exceed Buffer size Deactivate Activate**
///
/// _`ExceedBufferSizeDeactivateActivate`
///
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup                                  |
///     1     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     2     | Successful report of max buffer size + 1          | Overflow marker will be set
///           | checkpoints via library:                          |
///           |   Repeatedly report id 0                          |
///     3     | Check for new data                                | All 3 configured checkpoints
///           |                                                   | are reporting data loss.
///     4     | Deactivate request Supervised Entity interface    |
///           |   Process1: off                                   |
///     5     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     6     | Check for new data                                | All 3 configured checkpoints
///           |                                                   | are still reporting data loss.
///     7     | Failed to report of 1 checkpoints via library:    |
///           |   1. report id 0                                  |
///     8     | Check for new data                                | Received data is empty
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}
TEST_F(InterfaceApplication_SCT, ExceedBufferSizeDeactivateActivate)
{
    // 1
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 2
    overflowBuffer();

    // 3
    verifyCheckpoints(true);

    // 4
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::off);
    refProcesses.at(0).pushData();

    // 5
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 6
    verifyCheckpoints(true);

    // 7
    ASSERT_FALSE(ipcClientLib_p->sendEmplace(timers::OsClock::getMonotonicSystemClock(), kCpMinId));

    // 8
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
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
