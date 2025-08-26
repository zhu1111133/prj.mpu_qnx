//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include <unistd.h>

#include <csignal>
#include <iostream>
#include <vector>

#include "MockAlive.hpp"
#include "MockDeadline.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLogical.hpp"
#include "MockOsClock.hpp"
#include "MockTimeConversion.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "bosch/vrte/saf/ifexm/ProcessStateReader.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "exm/psc/common.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;

namespace exm
{
namespace psc
{
// Global variables to trigger internal states of exm-state-client-mock-lib-sct
extern bool s_flagInitSuccessStateClient;
extern uint16_t s_indexNextChangedPosixProcess;
extern ara::core::Vector<ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>> s_resultsChangedProcess;

}  // namespace psc
}  // namespace exm

namespace tests
{
namespace componenttests
{

struct Data
{
    int16_t procId{0};
    ifexm::ProcessState::EProcState eProcState{ifexm::ProcessState::EProcState::idle};
    int16_t functionGroupState{0};
    timers::NanoSecondType timestamp{0U};
    ifexm::ProcessCfg::ProcessExecutionError executionError{};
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

class SimulateSupervision : public supervision::ICheckpointSupervision
{
public:
    SimulateSupervision(std::vector<Data>& f_receivedData_r) :
        ICheckpointSupervision(*(getEmptySupervisionCfg())), receivedData_r(f_receivedData_r)
    {
    }

    void updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept(true) override
    {
        static_cast<void>(f_observable_r);
    }

    void updateData(const ifexm::ProcessState& f_observable_r) noexcept(true)
    {
        receivedData_r.push_back({f_observable_r.getProcessId(), f_observable_r.getState(),
                                  f_observable_r.getFunctionGroupState(), f_observable_r.getTimestamp(),
                                  f_observable_r.getProcessExecutionError()});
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
/// @brief InterfaceEXM Component Test
///
/// @page InterfaceEXMCompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: InterfaceEXM_SCT
///      :id: TS_CT_INTERFACEEXM
///      :status: accepted
///      :tests:
///         SC_BOSCH_VRTE_SAF_IFEXM,
///         DD_DATA_LOSS_EVENT,
///         DD_INTERFACE_EXM_OBSERVER_PATTERN
///      :tags:
///         test_equi_class,
///         test_boundary,
///         no_test_req_based,
///         test_interface,
///         test_fault_inj,
///         no_test_ASWS_HM_00098,
///         no_test_ASWS_HM_00083,
///         no_test_SWS_PHM_00240,
///         no_test_SWS_PHM_00241,
///         no_test_SWS_PHM_00244,
///         no_test_SWS_PHM_00242,
///         no_test_SWS_PHM_00243,
///         no_test_SWS_PHM_00204,
///         no_test_SWS_PHM_00211,
///         no_test_SWS_PHM_00212,
///         no_test_SWS_PHM_00214,
///         no_test_SWS_PHM_00215,
///         no_test_SWS_PHM_00220,
///         no_test_SWS_PHM_00222,
///         no_test_SWS_PHM_00237,
///         no_test_SWS_PHM_00238,
///         no_test_SWS_PHM_00239,
///         no_test_TPS_MANI_03513,
///         no_test_TPS_MANI_03514,
///         no_test_SWS_SAF_PHM_DAEMON_EXM_INIT_FAILED_00036,
///         no_test_SWS_SAF_PHM_DAEMON_EXM_PROCESS_STATE_ERROR_00037,
///         no_test_SWS_SAF_PHM_DAEMON_EXM_ASR_LOOKUP_00038,
///         no_test_SWS_SAF_PHM_SUPERVISION_AUTOSTART_EXM_SUPERVISION_00042
///
///      **Test Scope**
///
///          This component test is focusing on InterfaceEXM component.
///          The reading and forwarding of Process states are tested.
///
///          - :ref:`initialize-process-state-reader`.
///          - :ref:`distribute-process-state-information`.
///          - :ref:`distribute-exm-activation`.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///
///          - Interface EXM (ifexm)
///          - Common
///
///          The following software components are mocked:
///
///          - Supervision (for output verification)
///          - Logging (for output verification)
///          - Timer (for test controlability)
///          - Package: exm-state-client-lib (for input simulation)
///
///      **Test Method Rationales**
///
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------+
///        | Functionality                    | Test Method     | Details                                     | Test reference                                      |
///        +==================================+=================+=============================================+=====================================================+
///        | Initialization                   | Equivalence,    | | Initialize IPC with EXM                   |                                                     |
///        |                                  | Fault Injection,| | - success                                 | | `VerifyProcessReaderInit`_                        |
///        |                                  | Interface       | | - Error: init failed                      | | `VerifyProcessReaderInit`_                        |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------+
///        | Distribute Process information   | Equivalence,    | | - Process state changes                   | |                                                   |
///        | (all within sync timestamp)      | Fault Injection,| |   - No changes                            | | `NoStateChanges`_                                 |
///        |                                  | Interface,      | |   - 1 change                              | |                                                   |
///        |                                  | Boundary        | |     - not relevant (Id)                   | | `OneChangeNotRelevant`_                           |
///        |                                  |                 | |     - all relevant                        | | `OneChangeAllRelevant`_                           |
///        |                                  |                 | |   - mulitple changes (10)                 | |                                                   |
///        |                                  |                 | |     - none relevant (Id)                  | | `MultipleChangesNotRelevant`_                     |
///        |                                  |                 | |     - some relevant (Id)                  | | `MultipleChangesSomeRelevant`_                    |
///        |                                  |                 | |     - all relevant (Id)                   | | `MultipleChangesAllRelevant`_                     |
///        |                                  |                 | |       - values: min, mid, max             | | `MultipleChangesBoundary`_                        |
///        |                                  |                 | | - Error: Get next change failed           | | `ErrorReadingProcessStates`_                      |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------+
///        | Distribute Process information   | Equivalence,    | | - Process state changes                   | |                                                   |
///        | (stop reading - sync timestamp)  | Interface       | |   - read nothing (data > sync time)       | | `MultipleChangesSyncTimestamp`_                   |
///        |                                  |                 | |   - stop reading (some data > sync time)  | | `MultipleChangesSyncTimestamp`_                   |
///        |                                  |                 | |   - read remaining (2nd cycle)            | | `MultipleChangesSyncTimestamp`_                   |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------+
///        | Distribute EXM activation        | Equivalence,    | | - EXM activation                          | |                                                   |
///        |                                  | Interface,      | |   - no registered exm processes           | | `DistributeExmActivationBoundary`_                |
///        |                                  | Boundary        | |   - 1 registered exm process              | | `DistributeExmActivationBoundary`_                |
///        |                                  |                 | |   - multiple registeres exm processes     | | `DistributeExmActivationBoundary`_                |
///        |                                  |                 | |     - min (0), mid, max (UINT64_MAX)      | | `DistributeExmActivationBoundary`_                |
///        |                                  |                 | |       timestamp                           | |                                                   |
///        +----------------------------------+-----------------+---------------------------------------------+-----------------------------------------------------+
///
///      .. note::
///         None of the test cases is requirements based as the component only fulfills parts of the requirement.
///         The following information is only forwarded to enable determination of supervision mode, process start / termination, execution error id:
///         
///            - Process state (e.g. running)
///            - Function group state id (for which process is e.g. running)
///            - Execution error (dependent on process function group state)
///            - Timestamp (of event occurence)
///
///      Interface based testing:
///
///        +--------------------------------------+-------------------------------------------------+
///        | Interface                            | Test details                                    |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Common                    | Indirectly used in all test cases               |
///        |                                      | | - Forward data (Observer, Observable)         |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Logging                   | Indirectly proven by binary tests, as they set  |
///        |                                      | log expectations (positive and/or negative).    |
///        +--------------------------------------+-------------------------------------------------+
///        | Component: Timers                    | Mocked for test controlability (input)          |
///        +--------------------------------------+-------------------------------------------------+
///        | Package: exm-processstate-client-lib | Stubbed for test controlability (input)         |
///        +--------------------------------------+-------------------------------------------------+
///
///      **Test Configurations**
///
///      .. doxygenpage:: InterfaceEXMCompTestConfig
///         :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: InterfaceEXMCompTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class InterfaceEXM_SCT : public ::testing::Test
{
public:
    InterfaceEXM_SCT()
    {
    }

    void SetUp() override
    {
        exm::psc::s_flagInitSuccessStateClient = true;
        ASSERT_EQ(processStateReader.init(), true);

        // start_config
        ifexm::ProcessCfg processCfgMin;
        processCfgMin.processShortName = "TestProcessMin";
        processCfgMin.processId = 0;
        processCfgMin.configuredFunctionGroupStates.assign({0, 10});
        processCfgMin.processExecutionErrors.assign({0, 0});
        defaultProcessStates.emplace_back(processCfgMin);

        ifexm::ProcessCfg processCfg1;
        processCfg1.processShortName = "TestProcess1";
        processCfg1.processId = 1;
        processCfg1.configuredFunctionGroupStates.assign({10, 20, 30});
        processCfg1.processExecutionErrors.assign({10, 11, 12});
        defaultProcessStates.emplace_back(processCfg1);

        ifexm::ProcessCfg processCfg2;
        processCfg2.processShortName = "TestProcess2";
        processCfg2.processId = 2;
        processCfg2.configuredFunctionGroupStates.assign({10, 20, 30});
        processCfg2.processExecutionErrors.assign({20, 21, 22});
        defaultProcessStates.emplace_back(processCfg2);

        ifexm::ProcessCfg processCfg3;
        processCfg3.processShortName = "TestProcess3";
        processCfg3.processId = 3;
        processCfg3.configuredFunctionGroupStates.assign({10, 20, 30});
        processCfg3.processExecutionErrors.assign({30, 31, 32});
        defaultProcessStates.emplace_back(processCfg3);

        ifexm::ProcessCfg processCfg4;
        processCfg4.processShortName = "TestProcess4";
        processCfg4.processId = 4;
        processCfg4.configuredFunctionGroupStates.assign({10, 20, 30});
        processCfg4.processExecutionErrors.assign({40, 41, 42});
        defaultProcessStates.emplace_back(processCfg4);

        ifexm::ProcessCfg processCfgMid;
        processCfgMid.processShortName = "TestProcessMid";
        processCfgMid.processId = 5;
        processCfgMid.configuredFunctionGroupStates.assign({10, 20, 30});
        processCfgMid.processExecutionErrors.assign({100, 200, 300});
        defaultProcessStates.emplace_back(processCfgMid);

        ifexm::ProcessCfg processCfgMax;
        processCfgMax.processShortName = "TestProcessMax";
        processCfgMax.processId = INT16_MAX;
        processCfgMax.configuredFunctionGroupStates.assign({INT16_MAX});
        processCfgMax.processExecutionErrors.assign({UINT32_MAX});
        defaultProcessStates.emplace_back(processCfgMax);

        supervision_p = std::make_unique<SimulateSupervision>(receivedData);
        for (auto& defaultProcessState : defaultProcessStates)
        {
            defaultProcessState.attachObserver(*supervision_p);
            ASSERT_EQ(processStateReader.registerProcessState(defaultProcessState, defaultProcessState.getProcessId()),
                      true);
        }
        // end_config

        exm::psc::s_indexNextChangedPosixProcess = 0;
        exm::psc::s_resultsChangedProcess.clear();
    }

    /// @page InterfaceEXMCompTestConfig
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///
    /// _`DefaultConfiguration`
    ///
    /// .. literalinclude:: ../ifexm/InterfaceEXM_SCT.cpp
    ///    :language: cpp
    ///    :start-after: start_config
    ///    :end-before: end_config
    ///
    /// @endverbatim
    /// @}

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(timers::s_mockTimeConversion_p));
    }
    ~InterfaceEXM_SCT()
    {
    }

    std::vector<ifexm::ProcessState> defaultProcessStates;
    ifexm::ProcessStateReader processStateReader;

    std::vector<Data> receivedData;
    std::unique_ptr<SimulateSupervision> supervision_p;
};

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyProcessReaderInit`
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
    exm::psc::s_flagInitSuccessStateClient = false;
    ASSERT_EQ(processStateReader.init(), false);

    // 2
    exm::psc::s_flagInitSuccessStateClient = true;
    ASSERT_EQ(processStateReader.init(), true);
}

struct ReceiveDataChunk
{
    timers::NanoSecondType timestamp;
    std::vector<Data> data;
};

class InterfaceEXM_Param_In_Outs : public ::testing::WithParamInterface<
                                       std::tuple<std::vector<exm::psc::PosixProcess>, std::vector<ReceiveDataChunk>>>,
                                   public InterfaceEXM_SCT
{
};

TEST_P(InterfaceEXM_Param_In_Outs, Distribute)
{
    std::vector<exm::psc::PosixProcess> receiveStates = std::get<0>(GetParam());
    std::vector<ReceiveDataChunk> receiveDataChunks = std::get<1>(GetParam());
    std::vector<ifexm::ProcessState> processStates;

    for (auto& receiveState : receiveStates)
    {
        ara::core::Optional<exm::psc::PosixProcess> state = receiveState;
        exm::psc::s_resultsChangedProcess.emplace_back(state);
    }
    exm::psc::s_resultsChangedProcess.emplace_back(ara::core::nullopt);

    for (auto& receiveDataChunk : receiveDataChunks)
    {
        ASSERT_EQ(processStateReader.distributeChanges(receiveDataChunk.timestamp), true);

        ASSERT_EQ(receivedData.size(), receiveDataChunk.data.size());
        size_t index{0};
        for (auto& data : receiveDataChunk.data)
        {
            ASSERT_EQ(receivedData.at(index).procId, data.procId);
            ASSERT_EQ(receivedData.at(index).eProcState, data.eProcState);
            ASSERT_EQ(receivedData.at(index).functionGroupState, data.functionGroupState);
            ASSERT_EQ(receivedData.at(index).timestamp, data.timestamp);
            ASSERT_EQ(receivedData.at(index).executionError, data.executionError);
            index++;
        }
        receivedData.clear();
    }
}

// clang-format off
/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`NoStateChanges`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Keep Process states unchanged                                   |
///     2     | Call distributeChanges() with:                                  | No state changes are received.
///           | - Sync timestamp: 10000020ns                                    |
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    NoStateChanges,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{},
            std::vector<ReceiveDataChunk> {
                {
                    10000020U,
                    std::vector<Data>{}
                }
            }
        )));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`OneChangeNotRelevant`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes:                                |
///           | - Process Id: 42, State: idle, FunGrp: 0, Time: 10000010ns      |
///     2     | Call distributeChanges() with:                                  | No state changes are received.
///           | - Sync timestamp: 10000020ns                                    |
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    OneChangeNotRelevant,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{
                {42, exm::apl::State::IDLE, 0, {0, 10000010U}}
            },
            std::vector<ReceiveDataChunk> {
                {
                    10000020U,
                    std::vector<Data>{}
                }
            }
        )));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`OneChangeAllRelevant`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes:                                |
///           | - Process Id: 5, State: idle, FunGrp: 10, Time: 10000010ns      |
///     2     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: 10000020ns                                    | - Process Id: 5, State: idle, 
///           |                                                                     FunGrp: 10, Time: 10000010ns,
///           |                                                                     (Execution Error: 100)
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    OneChangeAllRelevant,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{
                {5, exm::apl::State::IDLE, 10, {0, 10000010U}}
            },
            std::vector<ReceiveDataChunk> {
                {
                    10000020U,
                    std::vector<Data>{
                        {5, ifexm::ProcessState::EProcState::idle, 10, 10000010U, 100}
                    }
                }
            }
        )));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MultipleChangesNotRelevant`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes: (ID 6-16)                      |
///           | - Process Id: 6, State: idle, FunGrp: 10, Time: 10000010ns      |
///           | - Process Id: 7, State: idle, FunGrp: 10, Time: 10000020ns      |
///           | - Process Id: 8, State: idle, FunGrp: 10, Time: 10000030ns      |
///           | - ... Id + 1, Time + 10ns till ...                              |
///           | - Process Id: 16, State: idle, FunGrp: 10, Time: 10000110ns     |
///     2     | Call distributeChanges() with:                                  | No state changes are received.
///           | - Sync timestamp: 20000000ns                                    | 
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    MultipleChangesNotRelevant,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{
                {6, exm::apl::State::IDLE, 0, {0, 10000010U}},
                {7, exm::apl::State::IDLE, 0, {0, 10000020U}},
                {8, exm::apl::State::IDLE, 0, {0, 10000030U}},
                {9, exm::apl::State::IDLE, 0, {0, 10000040U}},
                {10, exm::apl::State::IDLE, 0, {0, 10000050U}},
                {11, exm::apl::State::IDLE, 0, {0, 10000060U}},
                {12, exm::apl::State::IDLE, 0, {0, 10000070U}},
                {13, exm::apl::State::IDLE, 0, {0, 10000080U}},
                {14, exm::apl::State::IDLE, 0, {0, 10000090U}},
                {15, exm::apl::State::IDLE, 0, {0, 10000100U}},
                {16, exm::apl::State::IDLE, 0, {0, 10000110U}},
            },
            std::vector<ReceiveDataChunk> {
                {
                    20000000U,
                    std::vector<Data>{}
                }
            }
        )));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MultipleChangesSomeRelevant`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes: (ID 0-10)                      |
///           | - Process Id: 0, State: idle, FunGrp: 10, Time: 10000010ns      |
///           | - Process Id: 1, State: idle, FunGrp: 10, Time: 10000020ns      |
///           | - Process Id: 2, State: idle, FunGrp: 10, Time: 10000030ns      |
///           | - ... Id + 1, Time + 10ns till ...                              |
///           | - Process Id: 10, State: idle, FunGrp: 10, Time: 10000110ns     |
///     2     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: 20000000ns                                    | - Process Id: 0, State: idle, 
///           |                                                                     FunGrp: 10, Time: 10000010ns,
///           |                                                                     (Execution Error: 0)
///           |                                                                 | - ... Id + 1, Time + 10ns till ...
///           |                                                                 | - Process Id: 5, State: idle, 
///           |                                                                     FunGrp: 10, Time: 10000060ns,
///           |                                                                     (Execution Error: 100)
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    MultipleChangesSomeRelevant,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{
                {0, exm::apl::State::IDLE, 10, {0, 10000010U}},
                {1, exm::apl::State::IDLE, 10, {0, 10000020U}},
                {2, exm::apl::State::IDLE, 10, {0, 10000030U}},
                {3, exm::apl::State::IDLE, 10, {0, 10000040U}},
                {4, exm::apl::State::IDLE, 10, {0, 10000050U}},
                {5, exm::apl::State::IDLE, 10, {0, 10000060U}},
                {6, exm::apl::State::IDLE, 10, {0, 10000070U}},
                {7, exm::apl::State::IDLE, 10, {0, 10000080U}},
                {8, exm::apl::State::IDLE, 10, {0, 10000090U}},
                {9, exm::apl::State::IDLE, 10, {0, 10000100U}},
                {10, exm::apl::State::IDLE, 10, {0, 10000110U}},
            },
            std::vector<ReceiveDataChunk> {
                {
                    20000000U,
                    std::vector<Data>{
                        {0, ifexm::ProcessState::EProcState::idle, 10, 10000010U, 0},
                        {1, ifexm::ProcessState::EProcState::idle, 10, 10000020U, 10},
                        {2, ifexm::ProcessState::EProcState::idle, 10, 10000030U, 20},
                        {3, ifexm::ProcessState::EProcState::idle, 10, 10000040U, 30},
                        {4, ifexm::ProcessState::EProcState::idle, 10, 10000050U, 40},
                        {5, ifexm::ProcessState::EProcState::idle, 10, 10000060U, 100}
                    }
                }
            }
        )));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MultipleChangesAllRelevant`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes:                                |
///           | - Process Id: 0, State: idle, FunGrp: 10, Time: 10000010ns      |
///           | - ... State: next enum, Time + 10ns till ...                    |
///           | - Process Id: 0, State: TERMINATED, FunGrp: 10, Time: 10000060  |
///           | - Process Id: 5, State: idle, FunGrp: 10, Time: 10000070ns      |
///           | - ... State: next enum, Time + 10ns till ...                    |
///           | - Process Id: 5, State: TERMINATED, FunGrp: 10, Time: 10000120  |
///     2     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: 20000000ns                                    | - Process Id: 0, State: idle, 
///           |                                                                     FunGrp: 10, Time: 10000010ns,
///           |                                                                     (Execution Error: 0)
///           |                                                                 | - ... State: next enum, 
///           |                                                                         Time + 10ns till ...
///           |                                                                 | - Process Id: 0, State: OFF, 
///           |                                                                     FunGrp: 10, Time: 10000060ns,
///           |                                                                     (Execution Error: 0)
///           |                                                                 | - Process Id: 5, State: idle, 
///           |                                                                     FunGrp: 10, Time: 10000070ns,
///           |                                                                     (Execution Error: 100)
///           |                                                                 | - ... State: next enum, 
///           |                                                                         Time + 10ns till ...
///           |                                                                 | - Process Id: 0, State: OFF, 
///           |                                                                     FunGrp: 10, Time: 10000120ns,
///           |                                                                     (Execution Error: 100)
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    MultipleChangesAllRelevant,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{
                {0, exm::apl::State::IDLE, 10, {0, 10000010U}},
                {0, exm::apl::State::STARTING, 10, {0, 10000020U}},
                {0, exm::apl::State::INITIALIZING, 10, {0, 10000030U}},
                {0, exm::apl::State::RUNNING, 10, {0, 10000040U}},
                {0, exm::apl::State::TERMINATING, 10, {0, 10000050U}},
                {0, exm::apl::State::TERMINATED, 10, {0, 10000060U}},
                {5, exm::apl::State::IDLE, 10, {0, 10000070U}},
                {5, exm::apl::State::STARTING, 10, {0, 10000080U}},
                {5, exm::apl::State::INITIALIZING, 10, {0, 10000090U}},
                {5, exm::apl::State::RUNNING, 10, {0, 10000100U}},
                {5, exm::apl::State::TERMINATING, 10, {0, 10000110U}},
                {5, exm::apl::State::TERMINATED, 10, {0, 10000120U}},
            },
            std::vector<ReceiveDataChunk> {
                {
                    20000000U,
                    std::vector<Data>{
                        {0, ifexm::ProcessState::EProcState::idle, 10, 10000010U, 0},
                        {0, ifexm::ProcessState::EProcState::starting, 10, 10000020U, 0},
                        {0, ifexm::ProcessState::EProcState::init, 10, 10000030U, 0},
                        {0, ifexm::ProcessState::EProcState::running, 10, 10000040U, 0},
                        {0, ifexm::ProcessState::EProcState::sigterm, 10, 10000050U, 0},
                        {0, ifexm::ProcessState::EProcState::off, 10, 10000060U, 0},
                        {5, ifexm::ProcessState::EProcState::idle, 10, 10000070U, 100},
                        {5, ifexm::ProcessState::EProcState::starting, 10, 10000080U, 100},
                        {5, ifexm::ProcessState::EProcState::init, 10, 10000090U, 100},
                        {5, ifexm::ProcessState::EProcState::running, 10, 10000100U, 100},
                        {5, ifexm::ProcessState::EProcState::sigterm, 10, 10000110U, 100},
                        {5, ifexm::ProcessState::EProcState::off, 10, 10000120U, 100},
                    }
                }
            }
        )));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MultipleChangesBoundary`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes: (ID 0-10)                      |
///           | - Process Id: 0, State: idle, FunGrp: 00, Time: 0ns             |
///           | - Process Id: 5, State: running, FunGrp: 10, Time: 10000000ns   |
///           | - Process Id: INT16_MAX, State: TERMINATED, FunGrp: INT16_MAX,  |
///               Time: UINT64_MAXns                                            |
///           | - Process Id: INT16_MAX, State: TERMINATED, FunGrp: INT16_MAX,  |
///               Time: UINT64_MAX+1ns                                          |
///           | - Process Id: INT16_MAX, State: TERMINATED, FunGrp: INT16_MAX,  |
///               Time: timespec max                                            |
///     2     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: 0ns                                           | - Process Id: 0,
///           |                                                                 |   State: idle, 
///           |                                                                 |   FunGrp: 0, 
///           |                                                                 |   Time: 0ns,
///           |                                                                 |   (Execution Error: 0)
///     3     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: UINT64_MAXns                                  | - Process Id: 5, 
///           |                                                                 |   State: running,
///           |                                                                 |   FunGrp: 10, 
///           |                                                                 |   Time: 10000000ns,
///           |                                                                 |   (Execution Error: 100)
///           |                                                                 | - Process Id: INT16_MAX, 
///           |                                                                 |   State: off,
///           |                                                                 |   FunGrp: INT16_MAX,
///           |                                                                 |   Time: UINT64_MAXns,
///           |                                                                 |   (Execution Error: UINT32_MAX)
///           |                                                                 | - Process Id: INT16_MAX, 
///           |                                                                 |   State: off,
///           |                                                                 |   FunGrp: INT16_MAX,
///           |                                                                 |   Time: 0ns (treated as data loss)
///           |                                                                 |   (Execution Error: UINT32_MAX)
///           |                                                                 | - Process Id: INT16_MAX, 
///           |                                                                 |   State: off,
///           |                                                                 |   FunGrp: INT16_MAX,
///           |                                                                 |   Time: 0ns (treated as data loss)
///           |                                                                 |   (Execution Error: UINT32_MAX)
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    MultipleChangesBoundary,
    InterfaceEXM_Param_In_Outs,
    ::testing::Values(
        std::make_tuple(
            std::vector<exm::psc::PosixProcess>{
                {0, exm::apl::State::IDLE, 0, {0, 0U}},
                {5, exm::apl::State::RUNNING, 10, {0, 10000000U}},
                {INT16_MAX, exm::apl::State::TERMINATED, INT16_MAX, {18446744073, 709551615U}},
                {INT16_MAX, exm::apl::State::TERMINATED, INT16_MAX, {18446744073, 709551616U}},
                {INT16_MAX, exm::apl::State::TERMINATED, INT16_MAX, {INT64_MAX,   999999999U}}
            },
            std::vector<ReceiveDataChunk> {
                {
                    0,
                    std::vector<Data>{
                        {0, ifexm::ProcessState::EProcState::idle, 0, 0U, 0}
                    }
                },
                {
                    UINT64_MAX,
                    std::vector<Data>{
                        {5, ifexm::ProcessState::EProcState::running, 10, 10000000U, 100},
                        {INT16_MAX, ifexm::ProcessState::EProcState::off, INT16_MAX, UINT64_MAX, UINT32_MAX},
                        {INT16_MAX, ifexm::ProcessState::EProcState::off, INT16_MAX, 0, UINT32_MAX},
                        {INT16_MAX, ifexm::ProcessState::EProcState::off, INT16_MAX, 0, UINT32_MAX},
                    }
                }
            }
        )));
// clang-format on

/// @brief Fixture for parameterized tests, providing different error codes
class InterfaceEXM_Parameterized_UT : public ::testing::WithParamInterface<exm::psc::ProcessStateClientErrc>,
                                      public InterfaceEXM_SCT
{
};

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`ErrorReadingProcessStates`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Setup and initialize `DefaultConfiguration`_
///    1      | Make GetNextChangedPosixProcess return different
///           | errors injected via test parameter:
///   Run 1   | kGeneralError                                        distributeChanges fails,
///           |                                                      supervision receives no data
///   Run 2   | kCommunicationError                                  distributeChanges fails,
///           |                                                      supervision receives no data
///   Run 3   | kPosixProcessOverflow                                distributeChanges fails,
///           |                                                      supervision receives no data
///   Run 4   | kNoOsInteraction                                     distributeChanges fails,
///           |                                                      supervision receives no data
///   Run 5   | kNoStateManagement                                   distributeChanges fails,
///           |                                                      supervision receives no data
///   Run 6   | kNoExmConfiguration                                  distributeChanges fails,
///           |                                                      supervision receives no data
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
TEST_P(InterfaceEXM_Parameterized_UT, VerifyProcessReader_ErrorReadingProcessStates)
{
    // 1
    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> posixProcess =
        ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromError(GetParam());
    exm::psc::s_resultsChangedProcess.emplace_back(posixProcess);
    exm::psc::s_resultsChangedProcess.emplace_back(ara::core::nullopt);

    ASSERT_EQ(processStateReader.distributeChanges(10000050U), false);
    ASSERT_EQ(receivedData.size(), 0);
}

INSTANTIATE_TEST_CASE_P(ProcessStateReaderErrors, InterfaceEXM_Parameterized_UT,
                        ::testing::Values(exm::psc::ProcessStateClientErrc::kGeneralError,
                                          exm::psc::ProcessStateClientErrc::kCommunicationError,
                                          exm::psc::ProcessStateClientErrc::kPosixProcessOverflow,
                                          exm::psc::ProcessStateClientErrc::kNoOsInteraction,
                                          exm::psc::ProcessStateClientErrc::kNoStateManagement,
                                          exm::psc::ProcessStateClientErrc::kNoExmConfiguration),
                        [](const ::testing::TestParamInfo<InterfaceEXM_Parameterized_UT::ParamType>& info)
                        {
                            const std::string name = "ErrorCode" + std::to_string(static_cast<int>(info.param));
                            return name;
                        });

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`MultipleChangesSyncTimestamp`
///
/// ========= ================================================================= =======================================
/// Test Step Description                                                       Expected Result
/// ========= ================================================================= =======================================
///   Setup   | Setup and initialize `DefaultConfiguration`_                    |
///     1     | Simulate Process states changes: (ID 0-10)                      |
///           | - Process Id: 0, State: idle, FunGrp: 10, Time: 10000010ns      |
///           | - Process Id: 1, State: idle, FunGrp: 10, Time: 10000020ns      |
///           | - Process Id: 2, State: idle, FunGrp: 10, Time: 10000030ns      |
///           | - ... Id + 1, Time + 10ns till ...                              |
///           | - Process Id: 5, State: idle, FunGrp: 10, Time: 10000110ns      |
///     2     | Call distributeChanges() with:                                  | No state changes are received.
///           | - Sync timestamp: 10000000ns                                    |
///     3     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: 10000020ns                                    | - Process Id: 0,
///           |                                                                 |   State: idle,
///           |                                                                 |   FunGrp: 10,
///           |                                                                 |   Time: 10000010ns,
///           |                                                                 |   (Execution Error: 0)
///           |                                                                 | - Process Id: 1,
///           |                                                                 |   State: idle,
///           |                                                                 |   FunGrp: 10,
///           |                                                                 |   Time: 10000020ns,
///           |                                                                 |   (Execution Error: 100)
///     4     | Call distributeChanges() with:                                  | Receive following state changes:
///           | - Sync timestamp: 20000000ns                                    | - Process Id: 2,
///           |                                                                 |   State: idle,
///           |                                                                 |   FunGrp: 10,
///           |                                                                 |   Time: 10000030ns,
///           |                                                                 |   (Execution Error: 100)
///           |                                                                 | - ... Id + 1, Time + 10ns till ...
///           |                                                                 | - Process Id: 5,
///           |                                                                 |   State: idle,
///           |                                                                 |   FunGrp: 10,
///           |                                                                 |   Time: 10000060ns,
///           |                                                                 |   (Execution Error: 100)
/// ========= ================================================================= =======================================
///
/// @endverbatim
/// @}
INSTANTIATE_TEST_SUITE_P(
    MultipleChangesSyncTimestamp, InterfaceEXM_Param_In_Outs,
    ::testing::Values(std::make_tuple(
        std::vector<exm::psc::PosixProcess>{{0, exm::apl::State::IDLE, 10, {0, 10000010U}},
                                            {1, exm::apl::State::IDLE, 10, {0, 10000020U}},
                                            {2, exm::apl::State::IDLE, 10, {0, 10000030U}},
                                            {3, exm::apl::State::IDLE, 10, {0, 10000040U}},
                                            {4, exm::apl::State::IDLE, 10, {0, 10000050U}},
                                            {5, exm::apl::State::IDLE, 10, {0, 10000060U}}},
        std::vector<ReceiveDataChunk>{
            {10000000U, std::vector<Data>{}},
            {10000020U, std::vector<Data>{{0, ifexm::ProcessState::EProcState::idle, 10, 10000010U, 0},
                                          {1, ifexm::ProcessState::EProcState::idle, 10, 10000020U, 10}}},
            {20000000U, std::vector<Data>{{2, ifexm::ProcessState::EProcState::idle, 10, 10000030U, 20},
                                          {3, ifexm::ProcessState::EProcState::idle, 10, 10000040U, 30},
                                          {4, ifexm::ProcessState::EProcState::idle, 10, 10000050U, 40},
                                          {5, ifexm::ProcessState::EProcState::idle, 10, 10000060U, 100}}}})));

/// @page InterfaceEXMCompTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`DistributeExmActivationBoundary`
///
/// ========= ===================================================== =================================================
/// Test Step Description                                                       Expected Result
/// ========= ===================================================== =================================================
///   Setup   | Setup and initialize `DefaultConfiguration`_
///           | Extend with EXM processes:
///           | - Name: "TestExmProcess1"
///           |   Id: 40,
///           |   FunctionGroups: 10, 20, 30
///           | - Name: "TestExmProcess2"
///           |   Id: 41,
///           |   FunctionGroups: 10, 20, 30
///   RUN1    | For each of the following sets execute RUN2:
///           | Create and register a number of EXM processes:
///           | - 0
///           | - 1
///           | - 3
///           | Commmon config:
///           | - Name: "TestExmProcess" + num exm proc
///           | - Id: 40 + num exm proc
///           | - FunctionGroups: 10, 20, 30
///   RUN2    | For each of the following sets run the step 1:
///           | - Sync timestamp: 0ns
///           | - Sync timestamp: 1ns
///           | - Sync timestamp: 10000000ns
///           | - Sync timestamp: UINT64_MAX-1ns
///           | - Sync timestamp: UINT64_MAXns
///     1     | Call distributeExmActivation() with:                | RUN1:
///           | - Sync timestamp: <sync timestamp>ns                | - num exm 0: No state changes are received.
///           |                                                     | - num exm 1: 1 state change is received.
///           |                                                     |   Process Id: 40,
///           |                                                     |   State: running,
///           |                                                     |   FunGrp: 10,
///           |                                                     |   Time: <sync timestamp>ns,
///           |                                                     |   (Execution Error: 0)
///           |                                                     | - num exm 3: 3 state changes are received.
///           |                                                     |   Process Id: [40|41|42],
///           |                                                     |   State: running,
///           |                                                     |   FunGrp: 10,
///           |                                                     |   Time: <sync timestamp>ns,
///           |                                                     |   (Execution Error: 0)
/// ========= ===================================================== =================================================
///
/// @endverbatim
/// @}
class InterfaceEXM_Param_NumProc_Timestamp
    : public ::testing::WithParamInterface<std::tuple<uint16_t, timers::NanoSecondType>>,
      public InterfaceEXM_SCT
{
};

INSTANTIATE_TEST_SUITE_P(DistributeExmActivationBoundary, InterfaceEXM_Param_NumProc_Timestamp,
                         ::testing::Combine(::testing::Values(0, 1, 3),
                                            ::testing::Values(0U, 1U, 10000000U, UINT64_MAX - 1, UINT64_MAX)),
                         [](const ::testing::TestParamInfo<InterfaceEXM_Param_NumProc_Timestamp::ParamType>& info)
                         {
                             std::string name = "numExmProcesses" + std::to_string(std::get<0>(info.param));
                             name += "_SyncTimestamp" + std::to_string(std::get<1>(info.param));
                             return name;
                         });

TEST_P(InterfaceEXM_Param_NumProc_Timestamp, DistributeExmActivation)
{
    uint16_t numExmProcesses = std::get<0>(GetParam());
    timers::NanoSecondType syncTimestamp = std::get<1>(GetParam());

    std::vector<ifexm::ProcessState> exmProcesses;
    exmProcesses.reserve(numExmProcesses);

    for (uint16_t index = 0; index < numExmProcesses; index++)
    {
        ifexm::ProcessCfg exmProcCfg;
        exmProcCfg.processShortName = "TestExmProcess" + std::to_string(index);
        exmProcCfg.processId = static_cast<int16_t>(40 + index);
        exmProcCfg.configuredFunctionGroupStates = {10, 20, 30};
        exmProcCfg.processExecutionErrors = {0, 0, 0};
        exmProcesses.emplace_back(exmProcCfg);
        exmProcesses.back().setFunctionGroupState(exmProcCfg.configuredFunctionGroupStates.at(0));
        exmProcesses.back().attachObserver(*supervision_p);
        processStateReader.registerExmProcessState(exmProcesses.back());
    }

    // 1
    std::vector<Data> expectData;
    for (int16_t index = 0; index < numExmProcesses; index++)
    {
        expectData.push_back(
            {static_cast<int16_t>(40 + index), ifexm::ProcessState::EProcState::running, 10, syncTimestamp, 0});
    }

    processStateReader.distributeExmActivation(syncTimestamp);

    ASSERT_EQ(receivedData.size(), expectData.size());
    size_t index{0};
    for (auto& data : expectData)
    {
        ASSERT_EQ(receivedData.at(index).procId, data.procId);
        ASSERT_EQ(receivedData.at(index).eProcState, data.eProcState);
        ASSERT_EQ(receivedData.at(index).functionGroupState, data.functionGroupState);
        ASSERT_EQ(receivedData.at(index).timestamp, data.timestamp);
        ASSERT_EQ(receivedData.at(index).executionError, data.executionError);
        index++;
    }
    receivedData.clear();
}

}  // namespace componenttests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int result = RUN_ALL_TESTS();

    delete timers::s_mockTimeConversion_p;

    return result;
}
