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

#include "LoggingMock.h"
#include "MockAlive.hpp"
#include "MockDeadline.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLogical.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLogger.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "xaap/exm/psc/ProcessStateClientErrorCodes.hpp"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SafeMatcherCast;

namespace xaap
{
namespace exm
{
namespace psc
{
// Global variables to trigger internal states of exm-state-client-stub
extern bool s_flagInitSuccessStateClient;
extern bool s_flagAnyProcessStateChanged;
extern bool s_flagQueuedPosixProcessesOverflow;
extern uint16_t s_indexNextChangedPosixProcess;
extern ara::core::Vector<ara::core::Result<xaap::exm::psc::PosixProcess>> s_resultsChangedProcess;

}  // namespace psc
}  // namespace exm
}  // namespace xaap

namespace tests
{
namespace componenttests
{

struct Data
{
    ifexm::ProcessState::EProcState eProcState;
    int16_t functionGroupState;
    timers::NanoSecondType timestamp;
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
        static_cast<void>(f_observable_r);
    }

    void updateData(const ifexm::ProcessState& f_observable_r) noexcept (true)
    {
        receivedData_r.push_back(
            {f_observable_r.getState(), f_observable_r.getFunctionGroupState(), f_observable_r.getTimestamp()});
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

/// @brief InterfaceEXM Component Test
///
/// @page InterfaceEXMCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: InterfaceEXM_SCT
///      :id: TS_COMPONENT_INTERFACEEXM
///      :status: accepted
///      :tests:
///          SC_BOSCH_VRTE_SAF_IFEXM,
///          DD_DATA_LOSS_EVENT,
///          DD_INTERFACE_EXM_OBSERVER_PATTERN
///
///      **Test Scope**
///
///          This component test is focusing on InterfaceEXM component.
///          The reading and forwarding of Process states are tested.
///
///          - :ref:`initialize-process-state-reader`.
///          - :ref:`distribute-process-state-information`.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Interface EXM (ifexm)
///
///          The following software components are mocked:
///
///          - Supervision
///          - Logging
///          - Timer
///          - exm-state-client-lib
///
///      **Test cases**
///
///      Common configuration setup:
///
///          | Process Configuration 1
///          |   Name: "TestProcess1"
///          |   Process id: 1
///          | Process Configuration 2
///          |   Name: "TestProcess2"
///          |   Process id: 2
///
///      .. doxygenpage:: InterfaceEXMCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class InterfaceEXM_SCT : public ::testing::Test
{
public:
    InterfaceEXM_SCT()
    {
        // Process configuration
        ifexm::ProcessCfg processCfg1, processCfg2;
        processCfg1.processShortName = "TestProcess1";
        processCfg1.processId = 1;
        processCfg2.processShortName = "TestProcess2";
        processCfg2.processId = 2;
        processState1_p = std::make_unique<ifexm::ProcessState>(processCfg1);
        processState2_p = std::make_unique<ifexm::ProcessState>(processCfg2);

        supervision_p = std::make_unique<SimulateSupervision>(receivedData);

        xaap::exm::psc::s_resultsChangedProcess.clear();
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~InterfaceEXM_SCT()
    {
    }

    void updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess> f_posixProcesses)
    {
        xaap::exm::psc::s_indexNextChangedPosixProcess = 0;
        xaap::exm::psc::s_resultsChangedProcess.clear();
        for (auto& posixProcess : f_posixProcesses)
        {
            xaap::exm::psc::s_resultsChangedProcess.emplace_back(posixProcess);
        }
        xaap::exm::psc::s_resultsChangedProcess.emplace_back(xaap::exm::psc::ProcessStateClientErrc::kNoPosixProcess);
    }

    timers::NanoSecondType& syncTimestamp{timers::mockReturnValueGetMonotonicSystemClock};

    std::unique_ptr<ifexm::ProcessState> processState1_p, processState2_p;
    ifexm::ProcessStateReader processStateReader;

    std::vector<Data> receivedData;
    std::unique_ptr<SimulateSupervision> supervision_p;
};

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify reading of Process States and Function Group States from EXM and forwarding to Supervision**
///
/// ========= ===================================================== ================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== ================================================
///   Setup   | Construct following processes and register them
///           | Process Id:1
///           | Process Id:2
///     1     | Trigger from EXM                                    | State:
///           | Process Id:1,State:idle,FunGrp:10,time=10000010     |  Process1: idle, Process2: running
///           | Process Id:2,State:running,FunGrp:20,time=10000020  | FunGrp:
///           | Process Id:3,State:idle,FunGrp:30,time=10000030     |  Process1: 10, Process2: 20
///           | Process Id:10,State:termd,FunGrp:100,time=10000040  | Timestamp:
///           | synctime=10000050                                   |  Process1: 10000010 ns, Process2: 10000020 ns
///           | Check Process states and received supervision       | Distribution is successful.
///           | status.                                             | Process 3 and Process 10 are ignored.
///     2     | Trigger from EXM                                    | State:
///           | Process Id:1,State:termg,FunGrp:15,time=20000010    |  Process1: terminating, Process2: terminated
///           | Process Id:2,State:termd,FunGrp:25,time=20000020    | FunGrp:
///           | Process Id:3,State:idle,FunGrp:30,time=20000030     |  Process1: 15, Process2: 25
///           | Process Id:10,State:termd,FunGrp:100,time=20000040  | Timestamp:
///           | synctime=20000050                                   |  Process1: 20000010 ns, Process2: 20000020 ns
///           | Check Process states and received supervision       | Distribution is successful.
///           | status.                                             | Process 3 and Process 10 are ignored.
/// ========= ===================================================== ================================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceEXM_SCT, VerifyDistributeProcessStateChanges)
{

    // Initialization of Process State Reader
    xaap::exm::psc::s_flagInitSuccessStateClient = true;
    ASSERT_EQ(processStateReader.init(), true);

    // Register Process States and attach observers
    ASSERT_EQ(processStateReader.registerProcessState(*processState1_p, 1), true);
    ASSERT_EQ(processStateReader.registerProcessState(*processState2_p, 2), true);
    processState1_p->attachObserver(*supervision_p);
    processState2_p->attachObserver(*supervision_p);

    // 1
    xaap::exm::psc::s_flagAnyProcessStateChanged = true;
    xaap::exm::psc::s_flagQueuedPosixProcessesOverflow = false;
    syncTimestamp = 10000050U;

    updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess>{
        (xaap::exm::psc::PosixProcess){1, xaap::exm::apl::ApplicationInstance::State::IDLE, 10, 10000010U, false},
        (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::RUNNING, 20, 10000020U, false},
        (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::IDLE, 30, 10000030U, false},
        (xaap::exm::psc::PosixProcess){10, xaap::exm::apl::ApplicationInstance::State::TERMINATED, 100, 10000040U,
                                       false}});

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    ASSERT_EQ(receivedData.size(), 2);
    ASSERT_EQ(receivedData.at(0).eProcState, ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(receivedData.at(0).functionGroupState, 10);
    ASSERT_EQ(receivedData.at(0).timestamp, 10000010U);
    ASSERT_EQ(receivedData.at(1).eProcState, ifexm::ProcessState::EProcState::running);
    ASSERT_EQ(receivedData.at(1).functionGroupState, 20);
    ASSERT_EQ(receivedData.at(1).timestamp, 10000020U);
    receivedData.clear();

    // 2
    syncTimestamp = 20000050U;

    updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess>{
        (xaap::exm::psc::PosixProcess){1, xaap::exm::apl::ApplicationInstance::State::TERMINATING, 15, 20000010U,
                                       false},
        (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::TERMINATED, 25, 20000020U, false},
        (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::IDLE, 30, 20000030U, false},
        (xaap::exm::psc::PosixProcess){10, xaap::exm::apl::ApplicationInstance::State::TERMINATED, 100, 20000040U,
                                       false}});

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    ASSERT_EQ(receivedData.size(), 2);
    ASSERT_EQ(receivedData.at(0).eProcState, ifexm::ProcessState::EProcState::sigterm);
    ASSERT_EQ(receivedData.at(0).functionGroupState, 15);
    ASSERT_EQ(receivedData.at(0).timestamp, 20000010U);
    ASSERT_EQ(receivedData.at(1).eProcState, ifexm::ProcessState::EProcState::off);
    ASSERT_EQ(receivedData.at(1).functionGroupState, 25);
    ASSERT_EQ(receivedData.at(1).timestamp, 20000020U);
    receivedData.clear();
}

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify initialization of Process State Reader**
///
/// ========= ================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================== =================================================
///     1     | Trigger failed initialization from EXM           | init() returns false
///     2     | Trigger successful initialization from EXM       | init() returns true
/// ========= ================================================== =================================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceEXM_SCT, VerifyProcessReaderInit)
{
    // 1
    xaap::exm::psc::s_flagInitSuccessStateClient = false;
    ASSERT_EQ(processStateReader.init(), false);

    // 2
    xaap::exm::psc::s_flagInitSuccessStateClient = true;
    ASSERT_EQ(processStateReader.init(), true);
}

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify reading of Process States and Function Group States from EXM and test failure reaction**
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Construct following processes and register them
///           | Process Id:1
///           | Process Id:2
///     1     | Trigger from EXM
///           | Process Id:1,State:idle,FunGrp:10,time=10000010
///           | Process Id:2,State:running,FunGrp:20,time=10000020
///           | Process Id:3,State:idle,FunGrp:30,time=10000030
///           | Process Id:10,State:termd,FunGrp:100,time=10000040
///           | synctime=10000050
///           | Process Queue Overflow
///           | Check Process states and Supervision status.         Distribution failed.
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceEXM_SCT, VerifyProcessReaderDataLossReaction)
{
    xaap::exm::psc::s_flagInitSuccessStateClient = true;
    ASSERT_EQ(processStateReader.init(), true);

    ASSERT_EQ(processStateReader.registerProcessState(*processState1_p, 1), true);
    ASSERT_EQ(processStateReader.registerProcessState(*processState2_p, 2), true);
    processState1_p->attachObserver(*supervision_p);
    processState2_p->attachObserver(*supervision_p);

    // 1
    xaap::exm::psc::s_flagAnyProcessStateChanged = true;
    xaap::exm::psc::s_flagQueuedPosixProcessesOverflow = true;
    syncTimestamp = 10000050U;

    updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess>{
        (xaap::exm::psc::PosixProcess){1, xaap::exm::apl::ApplicationInstance::State::RUNNING, 10, 10000010U, false},
        (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::RUNNING, 20, 10000020U, false},
        (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::IDLE, 30, 10000030U, false},
        (xaap::exm::psc::PosixProcess){10, xaap::exm::apl::ApplicationInstance::State::TERMINATED, 100, 10000040U,
                                       false}});

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), false);

    ASSERT_EQ(receivedData.size(), 0);
}

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify distribution of process state changes according to daemon cycle**
///
/// ========= ================================================== =============================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================== =============================================
///   Setup   | Register Process 1, Process 2                    |
///     1     | 1. Trigger Process 1, Process 2, Process 3 as    | Supervision received 0 data.
///           | changed processes from EXM.                      | Process state for Process 1 is updated.
///           | 2. Set syncTimestamp with value which is before  |
///           | Process 1 changed.                               |
///           | 3. Distribute changes                            |
///     2     | 1. Trigger Process 2, Process 3 as changed       | Supervision received 1 data which is for
///           | processes from EXM.                              | Process 1 from previous daemon cycle.
///           | 2. Set syncTimestamp with value which is before  | Process state for Process 2 is updated.
///           | Process 2 changed.                               |
///           | 3. Distribute changes                            |
///     3     | 1. Trigger Process 3 as changed process from     | Supervision received 1 data which is for
///           | EXM.                                             | Process 2 from previous daemon cycle.
///           | 2. Set syncTimestamp with value which is after   | Process 3 is not updated in Process State
///           | Process 3 changed.                               | and supervision because it is not
///           | 3. Distribute changes                            | registered.
/// ========= ================================================== =============================================
///
/// @endverbatim
/// @}

TEST_F(InterfaceEXM_SCT, VerifyDistributeCycleSynchronization)
{
    xaap::exm::psc::s_flagInitSuccessStateClient = true;
    ASSERT_EQ(processStateReader.init(), true);

    ASSERT_EQ(processStateReader.registerProcessState(*processState1_p, 1), true);
    ASSERT_EQ(processStateReader.registerProcessState(*processState2_p, 2), true);
    processState1_p->attachObserver(*supervision_p);
    processState2_p->attachObserver(*supervision_p);

    // 1
    xaap::exm::psc::s_flagAnyProcessStateChanged = true;
    xaap::exm::psc::s_flagQueuedPosixProcessesOverflow = false;
    syncTimestamp = 10000009U;

    updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess>{
        (xaap::exm::psc::PosixProcess){1, xaap::exm::apl::ApplicationInstance::State::RUNNING, 10, 10000010U, false},
        (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::INITIALIZING, 20, 10000020U,
                                       false},
        (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::IDLE, 30, 10000030U, false}});

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    ASSERT_EQ(receivedData.size(), 0);

    ASSERT_EQ(processState1_p->getFunctionGroupState(), 10);
    ASSERT_EQ(processState1_p->getState(), ifexm::ProcessState::EProcState::running);
    ASSERT_EQ(processState1_p->getTimestamp(), 10000010U);
    ASSERT_EQ(processState2_p->getFunctionGroupState(), 0);
    ASSERT_EQ(processState2_p->getState(), ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState2_p->getTimestamp(), UINT64_MAX);

    // 2
    syncTimestamp = 10000019U;
    // Process 1 is read by PHM in previous daemon cycle. Push next changed processes for upcoming daemon cycle.
    updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess>{
        (xaap::exm::psc::PosixProcess){2, xaap::exm::apl::ApplicationInstance::State::INITIALIZING, 20, 10000020U,
                                       false},
        (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::IDLE, 30, 10000030U, false}});

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    ASSERT_EQ(receivedData.size(), 1);
    ASSERT_EQ(receivedData.at(0).eProcState, ifexm::ProcessState::EProcState::running);
    ASSERT_EQ(receivedData.at(0).functionGroupState, 10);
    ASSERT_EQ(receivedData.at(0).timestamp, 10000010U);
    receivedData.clear();

    ASSERT_EQ(processState1_p->getFunctionGroupState(), 10);
    ASSERT_EQ(processState1_p->getState(), ifexm::ProcessState::EProcState::running);
    ASSERT_EQ(processState1_p->getTimestamp(), 10000010U);
    ASSERT_EQ(processState2_p->getFunctionGroupState(), 20);
    ASSERT_EQ(processState2_p->getState(), ifexm::ProcessState::EProcState::init);
    ASSERT_EQ(processState2_p->getTimestamp(), 10000020U);

    // 3
    syncTimestamp = 10000031U;
    // Process 2 is read by PHM in previous daemon cycle. Push next changed processes for upcoming daemon cycle.
    updateChangedPosixProcess(ara::core::Vector<xaap::exm::psc::PosixProcess>{
        (xaap::exm::psc::PosixProcess){3, xaap::exm::apl::ApplicationInstance::State::IDLE, 30, 10000030U, false}});

    ASSERT_EQ(processStateReader.distributeChanges(syncTimestamp), true);

    ASSERT_EQ(receivedData.size(), 1);
    ASSERT_EQ(receivedData.at(0).eProcState, ifexm::ProcessState::EProcState::init);
    ASSERT_EQ(receivedData.at(0).functionGroupState, 20);
    ASSERT_EQ(receivedData.at(0).timestamp, 10000020U);
    receivedData.clear();

    ASSERT_EQ(processState1_p->getFunctionGroupState(), 10);
    ASSERT_EQ(processState1_p->getState(), ifexm::ProcessState::EProcState::running);
    ASSERT_EQ(processState1_p->getTimestamp(), 10000010U);
    ASSERT_EQ(processState2_p->getFunctionGroupState(), 20);
    ASSERT_EQ(processState2_p->getState(), ifexm::ProcessState::EProcState::init);
    ASSERT_EQ(processState2_p->getTimestamp(), 10000020U);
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
