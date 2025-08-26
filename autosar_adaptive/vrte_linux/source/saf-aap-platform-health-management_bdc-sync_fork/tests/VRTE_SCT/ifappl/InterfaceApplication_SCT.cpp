//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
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
#include "MockPhmLogger.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_DataStructures.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfAppl.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_SupervisedEntityIfDaemon.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;

namespace tests
{
namespace componenttests
{

struct Data
{
    timers::NanoSecondType timestamp;
    uint32_t checkpointId;
    bool isDataLoss;
};

class SimulateSupervision : public supervision::ICheckpointSupervision
{
public:
    SimulateSupervision(std::vector<Data>& f_receivedData_r) :
        ICheckpointSupervision("SimulateSupervision"), receivedData_r(f_receivedData_r)
    {
    }

    void updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept (true) override
    {
        receivedData_r.push_back(
            {f_observable_r.getTimestamp(), f_observable_r.getId(), f_observable_r.getDataLossEvent()});
    }

    void updateData(const ifexm::ProcessState& f_processState_r) noexcept (true)
    {
        static_cast<void>(f_processState_r);
    }

    void evaluate(const timers::NanoSecondType f_syncTimestamp) override
    {
        static_cast<void>(f_syncTimestamp);
    }

    EStatus getStatus(void) const override
    {
        return EStatus::expired;
    }

    timers::NanoSecondType getTimestamp(void) const noexcept override
    {
        return (1 * 1000 * 1000);
    }

private:
    std::vector<Data>& receivedData_r;
};

/// @brief Interface Application (ifappl) Component Test
///
/// @page IfApplCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: InterfaceApplication_SCT
///      :id: TS_COMPONENT_INTERFACE-APPLICATION
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_IFAPPL,
///         SC_BOSCH_VRTE_SAF_IPC,
///         SC_BOSCH_VRTE_SAF_TIMERS,
///         DD_CHECKPOINT_TIMESTAMPS,
///         DD_OBSERVER_PATTERN_CHAIN,
///         DD_RING_BUFFERS,
///         DD_SYNC_TIMESTAMP
///
///      **Test Scope**
///
///          This component test is focusing on Interface Application (ifappl) component.
///          The data sharing between Application <-> Daemon is verified as it is described in sequence diagram(s):
///
///          - :ref:`seq-report-checkpoints`
///          - :ref:`seq-activate-supervised-entity-interface`
///          - :ref:`seq-read-supervised-entity-interface`
///          - :ref:`seq-icheckpointsupervision-inform` (Simulated Supervision for receiving updateData())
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
///          PhmLibrary is not used, Supervision is only simulated a imaginary supervision is subscribing to all
///          created checkpoints to confirm the receiving of data via updateData() method.
///
///      **Common configuration setup**
///
///        | 1 Shared memory (for each daemon and lib):
///        |   path: "/phm_ProcessName_InterfaceId_PrototypeName"
///        |   size: For ringbuffer with size 10
///        | 1 Supervised Entity Inteface (for each daemon and lib):
///        |   interface name: path name of shared memory
///        |   process: "Process1"
///        | 3 Checkpoints (all connected to interface daemon):
///        |   Name: "CP1", Id: 0
///        |   Name: "CP2", Id: 1
///        |   Name: "CP3", Id: 3000
///        | 1 Simulated supervision
///        |   Subscribed to all checkpoints
///
///      **Test cases**
///
///      .. doxygenpage:: IfApplCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class InterfaceApplication_SCT : public ::testing::Test
{
public:
    InterfaceApplication_SCT()
    {
    }
    void SetUp()
    {
        // Setup Daemon
        //   Setup Shared Memory
        uint32_t sharedDataSize{ifappl::SupervisedEntityIfDaemon::calculateSizeOfDataExchange(k_ringBufferSize)};
        sharedMemoryDaemon_p = std::unique_ptr<ipc::SharedMemory>(
            new ipc::SharedMemory("/phm_ProcessName_InterfaceId_PrototypeName", sharedDataSize));
        sharedMemoryDaemon_p->create();

        //   SupervisedEntity Daemon interface
        supervisedEntityInterfaceDaemon_p = std::make_unique<ifappl::SupervisedEntityIfDaemon>(
            static_cast<ifappl::SupervisedEntityHeader*>(InterfaceApplication_SCT::sharedMemoryDaemon_p->getPointer()),
            sharedMemoryDaemon_p->getPath());
        supervisedEntityInterfaceDaemon_p->setCheckpointBufferSize(InterfaceApplication_SCT::k_ringBufferSize);

        //   Setup Process
        ifexm::ProcessCfg processCfg1;
        processCfg1.processShortName = "Process1";
        processCfg1.processId = 1;
        refProcesses.emplace_back(processCfg1);
        for (auto& process : refProcesses)
        {
            process.attachObserver(*supervisedEntityInterfaceDaemon_p);
        }

        //   Setup Checkpoints
        checkpoints.emplace_back("CP1", 0);
        checkpoints.emplace_back("CP2", 1);
        checkpoints.emplace_back("CP3", 3000);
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
        uint32_t sharedDataSizeLib{
            ifappl::SupervisedEntityIfAppl::calculateSizeOfDataExchange(InterfaceApplication_SCT::k_ringBufferSize)};
        sharedMemoryLib_p =
            std::make_unique<ipc::SharedMemory>("/phm_ProcessName_InterfaceId_PrototypeName", sharedDataSizeLib);

        ASSERT_EQ(sharedMemoryLib_p->connectReadWrite(), true);
        supervisedEntityInterfaceLib_p = std::make_unique<ifappl::SupervisedEntityIfAppl>(
            static_cast<ifappl::SupervisedEntityHeader*>(sharedMemoryLib_p->getPointer()));
    }
    void TearDown()
    {
        sharedMemoryDaemon_p->destroy();
    }
    ~InterfaceApplication_SCT()
    {
    }

    const uint16_t k_ringBufferSize{10};
    std::unique_ptr<ipc::SharedMemory> sharedMemoryDaemon_p;
    std::unique_ptr<ifappl::SupervisedEntityIfDaemon> supervisedEntityInterfaceDaemon_p;
    ara::core::Vector<ifexm::ProcessState> refProcesses;
    ara::core::Vector<ifappl::CheckpointObserver> checkpoints;

    std::unique_ptr<ipc::SharedMemory> sharedMemoryLib_p;
    std::unique_ptr<ifappl::SupervisedEntityIfAppl> supervisedEntityInterfaceLib_p;
    std::unique_ptr<SimulateSupervision> simSupervision_p;
    std::vector<Data> receivedData;
};

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface inactive**
///
/// ========= =================================================== ===================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ===================================
///   Setup   | Use common setup                                  |
///     1     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 1                                  |
///           |   3. report id 3000                               |
///     2     | Check for new data                                | Nothing is received as interface
///           |                                                   | is inactive
///           |                                                   | (Activation is done with spawn
///           |                                                   | of process only theoretical case)
/// ========= =================================================== ===================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, InterfaceInactive_ReceiveNotPossible)
{
    // 1
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(1U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(3000U), true);

    // 2
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface active**
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 1                                  |
///           |   3. report id 3000                               |
///     2     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     3     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 1, 3000]
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: [false, false, false]
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, InterfaceActive_ReceivePossible)
{
    // 1
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(1U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(3000U), true);

    // 2
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 3
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 3);
    EXPECT_EQ(receivedData.at(0).checkpointId, 0);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
    EXPECT_EQ(receivedData.at(1).checkpointId, 1);
    EXPECT_LE(receivedData.at(1).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(1).isDataLoss, false);
    EXPECT_EQ(receivedData.at(2).checkpointId, 3000);
    EXPECT_LE(receivedData.at(2).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(2).isDataLoss, false);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface activate and deactivate in cycle**
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 1                                  |
///           |   3. report id 3000                               |
///     2     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     3     | Deactivate request Supervised Entity interface    |
///           |   Process1: off                                   |
///     4     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 1, 3000]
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

TEST_F(InterfaceApplication_SCT, InterfaceActiveDeactivate_ReceivePossible)
{
    // 1
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(1U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(3000U), true);

    // 2
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 3
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::off);
    refProcesses.at(0).pushData();

    // 4
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 3);
    EXPECT_EQ(receivedData.at(0).checkpointId, 0);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
    EXPECT_EQ(receivedData.at(1).checkpointId, 1);
    EXPECT_LE(receivedData.at(1).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(1).isDataLoss, false);
    EXPECT_EQ(receivedData.at(2).checkpointId, 3000);
    EXPECT_LE(receivedData.at(2).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(2).isDataLoss, false);
    receivedData.clear();

    // 5
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);

    // 6
    syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 0);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Interface activate, deactivate, activate in cycle**
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 1                                  |
///           |   3. report id 3000                               |
///     2     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     3     | Deactivate request Supervised Entity interface    |
///           |   Process1: off                                   |
///     4     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     5     | Check for new data                                | All 3 checkpoints are received
///           |                                                   | - Id: [0, 1, 3000]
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

TEST_F(InterfaceApplication_SCT, InterfaceActiveDeactivateActivate_ReceivePossible)
{
    // 1
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(1U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(3000U), true);

    // 2
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 3
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::off);
    refProcesses.at(0).pushData();

    // 4
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 5
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 3);
    EXPECT_EQ(receivedData.at(0).checkpointId, 0);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
    EXPECT_EQ(receivedData.at(1).checkpointId, 1);
    EXPECT_LE(receivedData.at(1).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(1).isDataLoss, false);
    EXPECT_EQ(receivedData.at(2).checkpointId, 3000);
    EXPECT_LE(receivedData.at(2).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(2).isDataLoss, false);
    receivedData.clear();

    // 6
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);

    // 7
    syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 1);
    EXPECT_EQ(receivedData.at(0).checkpointId, 0);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
    receivedData.clear();
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Synchronization timestamp**
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup
///     1     | Successful report of 3 checkpoints via library:   |
///           |   1. report id 0                                  |
///           |   2. report id 1                                  |
///           |   3. set syncTimestamp                            |
///           |   4. sleep for 10ms                               |
///           |   5. report id 3000                               |
///     2     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     3     | Check for new data with manipulated syncTimestamp | 2 checkpoints are received
///           |                                                   | - Id: [0, 1]
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: [false, false]
///     4     | Check for new data                                | 1 checkpoints are received
///           |                                                   | - Id: 3000
///           |                                                   | - timestamp: <= sync timestamp
///           |                                                   | - data loss: false
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, SyncTimestamp)
{
    // 1
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(1U), true);
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    usleep((10 * 1000));
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(3000U), true);

    // 2
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 3
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 2);
    EXPECT_EQ(receivedData.at(0).checkpointId, 0);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
    EXPECT_EQ(receivedData.at(1).checkpointId, 1);
    EXPECT_LE(receivedData.at(1).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(1).isDataLoss, false);
    receivedData.clear();

    // 4
    syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 1);
    EXPECT_EQ(receivedData.at(0).checkpointId, 3000);
    EXPECT_LE(receivedData.at(0).timestamp, syncTimestamp);
    EXPECT_EQ(receivedData.at(0).isDataLoss, false);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Maximum Buffer usage**
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup                                  |
///     1     | Successful report of max buffer size -1           |
///           | checkpoints via library:                          |
///           |   Repeatedly report id 0                          |
///     2     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     3     | Check for new data                                | max buffer size -1 checkpoints
///           |                                                   | are received
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, MaxBufferUsage)
{
    // 1
    for (uint32_t report{0U}; report < (k_ringBufferSize - 1U); report++)
    {
        ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    }

    // 2
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 3
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 9);
}

/// @page IfApplCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Supervised Entity Interface - Exceed Buffer size**
///
/// ========= =================================================== ====================================
/// Test Step Description                                         Expected Result
/// ========= =================================================== ====================================
///   Setup   | Use common setup                                  |
///     1     | Successful report of max buffer size              | Overflow marker will be over-
///           | checkpoints via library:                          | written
///           |   Repeatedly report id 0                          |
///     2     | Activate request Supervised Entity interface      |
///           |   Process1: initializing                          |
///     3     | Check for new data                                | All 3 configured checkpoints
///           |                                                   | are reporting data loss.
///     4     | Try to report further checkpoints after overflow  | Reporting fails
///           | was detected by daemon                            |
/// ========= =================================================== ====================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceApplication_SCT, ExceedBufferSize)
{
    // 1
    for (uint32_t report{0U}; report < k_ringBufferSize; report++)
    {
        ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), true);
    }

    // 2
    refProcesses.at(0).setState(ifexm::ProcessState::EProcState::init);
    refProcesses.at(0).pushData();

    // 3
    auto syncTimestamp = timers::OsClock::getMonotonicSystemClock();
    supervisedEntityInterfaceDaemon_p->checkForNewData(syncTimestamp);
    ASSERT_EQ(receivedData.size(), 3);
    EXPECT_EQ(receivedData.at(0).checkpointId, 0);
    EXPECT_EQ(receivedData.at(0).isDataLoss, true);
    EXPECT_EQ(receivedData.at(1).checkpointId, 1);
    EXPECT_EQ(receivedData.at(1).isDataLoss, true);
    EXPECT_EQ(receivedData.at(2).checkpointId, 3000);
    EXPECT_EQ(receivedData.at(2).isDataLoss, true);

    // 4
    ASSERT_EQ(supervisedEntityInterfaceLib_p->reportCheckpoint(0U), false);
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
