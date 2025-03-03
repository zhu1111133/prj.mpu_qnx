//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ProcessStateTracker_UT.cpp
/// @brief     This unit test case is to verify the ProcessStateTracker implementation.
//=============================================================================

#include "MockProcessState.hpp"
#define private protected
#include "bosch/vrte/saf/supervision/ProcessStateTracker.hpp"
#undef private
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Eq;
using ::testing::Return;
using ::testing::Sequence;

namespace tests
{
namespace unittests
{

namespace processstatetracker_ut
{

// clang-format off
/// @brief Unit Test of class ProcessStateTracker
///
/// @page ProcessStateTrackerUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProcessStateTracker_UT
///     :id: TS_UT_PROCESSSTATETRACKER
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION
///     :tags:
///         no_test_req_based,
///         no_test_boundary,
///         test_equi_class,
///         test_interface,
///         test_fault_inj
///
///     **Test Scope**
///
///         Verify the functional behavior of ProcessStateTracker on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for ifexm::ProcessState class.
///
///      **Test Method Rationales**
///
///          As there are no dedicated requirements for this data structure, requirements based testing method is not
///          applicable. As the class mainly wraps the process states in some data structures, equivalence class testing is sufficient to test the public API.
///
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | Method                        | Test Method     | Details                                                  | Test case reference                                                                        |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | Constructor                   | Fault Injection | | Constructor only initializes members.                  |                                                                                            |
///        |                               | Equivalence,    | | Constructor is called with no arguments.               |                                                                                            |
///        |                               | Interface       | | - success                                              | | All test cases                                                                           |
///        |                               |                 | | - failure (pass through of exception)                  | | Absence of catch block is not tested. Only noexcept(false) specifier                     |
///        |                               |                 |                                                          | | is checked `VerifyPSTExceptionSpecifier`_                                                |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | setMarkProcessActiveAt        | Equivalence     | | successfully set the active marker                     | | `SettingProcessMarkerAffectsRelevantProcessStates`_                                      |
///        |                               | Interface       |                                                          |                                                                                            |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | isProcessStateRelevant        | Equivalence     | | - true: process state is relevant                      | | `SettingProcessMarkerAffectsRelevantProcessStates`_                                      |
///        |                               | Interface       | | - false: process state is not relevant                 | | `SettingProcessMarkerAffectsRelevantProcessStates`_                                      |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | setAllProcessesActive         | Equivalence,    | | Set all processes to active.                           | | `VerifySetAllProcessesActive`_                                                           |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | allProcessesActive            | Equivalence     | | Check if all processes are active.                     |                                                                                            |
///        |                               |                 | | - true: all processes are active                       | | `VerifySetAllProcessesActive`_                                                           |
///        |                               |                 | | - false: not all processes are active                  | | `VerifySetAllProcessesActive`_                                                           |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///        | generateProcessChangeEvent    | Equivalence     | | Generate a process change event.                       |                                                                                            |
///        |                               |                 | | - kNoChange                                            |                                                                                            |
///        |                               |                 | |   - empty process list                                 | | `NoChangeEvent_whenProcessStartsAndNoProcessesAreAttached`_                              |
///        |                               |                 | |   - Process states did not change                      | | `NoChangeEvent_whenProcessChangesFromInitToRunningAndActiveMarkerIsInit`_                |
///        |                               |                 | |   - EProcState is no active marker                     | | `ActivationEvent_whenProcessChangesFromInitToRunningAndActiveMarkerIsRunning`_           |
///        |                               |                 | |                                                        | | `NoChangeEvent_forNonConfiguredProcessStates`_                                           |
///        |                               |                 | |   - First of n processes gets active                   | | `ActivationAndDeactivationEvent_whenProcessesInitializesAndTerminates`_                  |
///        |                               |                 | |   - 2nd - last of n process gets terminated            | | `ActivationAndDeactivationEvent_whenProcessesInitializesAndTerminates`_                  |
///        |                               |                 | |   - Errorneous active marker has been set              | | `NoChangeEvent_whenProcessStartsAndActiveMarkerIsErrorneous`_                            |
///        |                               |                 | |   - Non configured FG state changes                    | | `NoChangeEvent_forNonConfiguredFGStates`_                                                |
///        |                               |                 | |   - Process crash (running -> off)                     | | `RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestarted`_                            |
///        |                               |                 | |   - Multiple Process crash (running -> off)            | | `RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestartedAndTheOthersRemainsRunning`_  |
///        |                               |                 | | - kActivation                                          | | `RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestarted`_                            |
///        |                               |                 | |   - Single process gets activated                      | | `ActivationEvent_whenProcessInitializes`_ , etc.                                         |
///        |                               |                 | |   - Multiple processes gets activated                  | | `ActivationAndDeactivationEvent_whenProcessesInitializesAndTerminates`_                  |
///        |                               |                 | | - kDeactivation                                        |                                                                                            |
///        |                               |                 | |   - Single process gets deactivated                    | | `DeactivationEvent_whenProcessTerminates`_                                               |
///        |                               |                 | |   - Multiple process gets deactivated                  | | `ActivationAndDeactivationEvent_whenProcessesInitializesAndTerminates`_                  |
///        |                               |                 | |   - Transition to non supervised fg state              | | `DeactivationEvent_WhenTransitionToNonSupervisedFGState`_                                |
///        |                               |                 | | - kRecoveredFromCrash                                  |                                                                                            |
///        |                               |                 | |   - Single process has been recovered from crash       | | `RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestarted`_                            |
///        |                               |                 | |   - Multiple processes has been recovered from crash   | | `RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestartedAndTheOthersRemainsRunning`_  |
///        +-------------------------------+-----------------+----------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
///     **Test cases**
///
///     .. doxygenpage:: ProcessStateTrackerUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

namespace fixture
{
class ProcessStateTracker_UT : public ::testing::Test
{
public:
    ProcessStateTracker_UT() :
        singleProcessTracker(activeFGStates, singleProcess), threeProcessTracker(activeFGStates, threeProcesses)
    {
    }

    ~ProcessStateTracker_UT()
    {
    }

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(ifexm::s_mockProcessState_p));
    }

    struct UnsortedProcessSnapshot
    {
        const supervision::ProcessStateTracker::ProcessStateIdentifier identifier_p{nullptr};
        ifexm::ProcessState::EProcState state{ifexm::ProcessState::EProcState::off};
        // Timestamp is not required here as it is not needed as argument for the method.
    };

    ara::core::Vector<int16_t> activeFGStates{0, 1, 2};
    ara::core::Vector<ifexm::ProcessState*> singleProcess{ifexm::s_mockProcessState_p};
    supervision::ProcessStateTracker singleProcessTracker;

    ifexm::ProcessCfg s_mockProcessCfg1;
    ifexm::MockProcessState mockProcessState1{s_mockProcessCfg1};
    ifexm::MockProcessState mockProcessState2{s_mockProcessCfg1};
    ifexm::MockProcessState mockProcessState3{s_mockProcessCfg1};
    ara::core::Vector<ifexm::ProcessState*> threeProcesses{&mockProcessState1, &mockProcessState2, &mockProcessState3};
    supervision::ProcessStateTracker threeProcessTracker;
};

}  // namespace fixture

class ProcessStateTracker_WithPublicStaticUtilityMethods : public supervision::ProcessStateTracker
{
public:
    using ProcessStateTracker::allInState;
    using ProcessStateTracker::anyInState;
    using ProcessStateTracker::EProcessStateType;
};

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that allInState and anyInState returns false on an empty vector**
///
/// Tests the behavior of the static utility methods allInState and anyInState with empty process state vector.
///
/// @endverbatim
/// @}
// clang-format on
TEST(VerifyStaticUtilityMethods, EmptyProcessStateVector)
{
    ara::core::Vector<ProcessStateTracker_WithPublicStaticUtilityMethods::EProcessStateType> emptyVector{};
    ASSERT_FALSE(ProcessStateTracker_WithPublicStaticUtilityMethods::allInState(
        emptyVector, ProcessStateTracker_WithPublicStaticUtilityMethods::EProcessStateType::kActivated));
    ASSERT_FALSE(ProcessStateTracker_WithPublicStaticUtilityMethods::anyInState(
        emptyVector, ProcessStateTracker_WithPublicStaticUtilityMethods::EProcessStateType::kActivated));
}

using fixture::ProcessStateTracker_UT;

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If without any processes initialized, allProcessesActive() returns false**
///
/// _`NoProcessesActive_whenNoProcessesAreAttached`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, NoProcessesActive_whenNoProcessesAreAttached)
{
    auto zeroProcessTracker = supervision::ProcessStateTracker({}, {});
    ASSERT_FALSE(zeroProcessTracker.allProcessesActive());
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If without any processes initialized, no kActivation gets generated when a process is started**
///
/// _`NoChangeEvent_whenProcessStartsAndNoProcessesAreAttached`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, NoChangeEvent_whenProcessStartsAndNoProcessesAreAttached)
{
    auto zeroProcessTracker = supervision::ProcessStateTracker({}, {});
    const auto stateChange =
        zeroProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_THAT(stateChange.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If with one process initialized, kActivation gets generated when process is started**
///
/// _`ActivationEvent_whenProcessInitializes`
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                               Expected result
/// ========= ================================================================ ========================================
///   Setup   active for one process = Process1
///           active marker: init
///     1     Process1, init, 10ms                                             generateProcessChangeEvent(..)
///                                                                            returns kActivation at 10ms,
///                                                                            allProcessesActive() == true
/// ========= ================================================================ ========================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, ActivationEvent_whenProcessInitializes)
{
    // 1: Default active marker is "init".
    const auto stateChange =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});

    ASSERT_THAT(stateChange.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));
    ASSERT_THAT(stateChange.timestamp, Eq(10));
    ASSERT_TRUE(singleProcessTracker.allProcessesActive());
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If with one processes initialized, kDeactivation gets generated when process is terminated**
///
/// _`DeactivationEvent_whenProcessTerminates`
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                               Expected result
/// ========= ================================================================ ========================================
///   Setup     active for one process = Process1
///             active marker: init
///     1       Process1, init, 10ms                                            generateProcessChangeEvent(..)
///                                                                             returns kActivation
///     2       Process1, sigterm, 20ms                                         generateProcessChangeEvent(..)
///                                                                             returns kDeactivation at 20ms,
///                                                                             allProcessesActive() == false
/// ========= ================================================================ ========================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, DeactivationEvent_whenProcessTerminates)
{
    // 1
    const auto activation =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_THAT(activation.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));

    // 2
    const auto deactivation =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::sigterm, 0 /*fg state*/, 20 /*timestamp*/});
    ASSERT_THAT(deactivation.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kDeactivation));
    ASSERT_THAT(deactivation.timestamp, Eq(20));
    ASSERT_FALSE(singleProcessTracker.allProcessesActive());
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If with two processes initialized, kActivation gets generated when both process has been started and
/// deactivated when first process gets terminated**
///
/// _`ActivationAndDeactivationEvent_whenProcessesInitializesAndTerminates`
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                               Expected result
/// ========= ================================================================ ========================================
///   Setup     active for three processes = Process1, Process2, Process 3
///             active marker: init
///     1       Process1, init, 10ms                                            generateProcessChangeEvent(..)
///                                                                             returns kNoChange
///                                                                             allProcessesActive() == false
///     2       Process1, running, 15ms                                         generateProcessChangeEvent(..)
///                                                                             returns kNoChange
///     3       Process2, init, 16ms                                            generateProcessChangeEvent(..)
///                                                                             returns kNoChange
///     4       Process2, running, 18ms                                         generateProcessChangeEvent(..)
///                                                                             returns kNoChange
///     5       Process3, init, 20ms                                            generateProcessChangeEvent(..)
///                                                                             returns kActivation at 20ms,
///                                                                             allProcessesActive() == true
///     6       Process3, running, 22ms                                         generateProcessChangeEvent(..)
///                                                                             returns kNoChange
///     7       Process3, sigterm, 24ms                                         generateProcessChangeEvent(..)
///                                                                             returns kDeactivation at 24ms,
///                                                                             allProcessesActive() == false
///     8       Process2, sigterm, 26ms                                         generateProcessChangeEvent(..)
///                                                                             returns kNoChange
///                                                                             allProcessesActive() == false
///     9       Process1, sigterm, 28ms                                         generateProcessChangeEvent(..)
///                                                                             returns kNoChange
/// ========= ================================================================ ========================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, ActivationAndDeactivationEvent_whenProcessesInitializesAndTerminates)
{
    /// 1
    const auto process1Init =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState1, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_THAT(process1Init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
    ASSERT_FALSE(threeProcessTracker.allProcessesActive());

    // 2
    const auto process1Running =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState1, ifexm::ProcessState::EProcState::running, 0 /*fg state*/, 15 /*timestamp*/});
    ASSERT_THAT(process1Running.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    // 3
    const auto process2Init =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState2, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 16 /*timestamp*/});
    ASSERT_THAT(process2Init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    // 4
    const auto process2Running =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState2, ifexm::ProcessState::EProcState::running, 0 /*fg state*/, 18 /*timestamp*/});
    ASSERT_THAT(process2Running.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    // 5
    const auto process3Init =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState3, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 20 /*timestamp*/});
    ASSERT_THAT(process3Init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));
    ASSERT_THAT(process3Init.timestamp, Eq(20));
    ASSERT_TRUE(threeProcessTracker.allProcessesActive());

    // 6
    const auto process3Running =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState3, ifexm::ProcessState::EProcState::running, 0 /*fg state*/, 22 /*timestamp*/});
    ASSERT_THAT(process3Running.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    // 7
    const auto process3Sigterm =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState3, ifexm::ProcessState::EProcState::sigterm, 0 /*fg state*/, 24 /*timestamp*/});
    ASSERT_THAT(process3Sigterm.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kDeactivation));
    ASSERT_THAT(process3Sigterm.timestamp, Eq(24));
    ASSERT_FALSE(threeProcessTracker.allProcessesActive());

    // 8
    const auto process2Sigterm =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState2, ifexm::ProcessState::EProcState::sigterm, 0 /*fg state*/, 26 /*timestamp*/});
    ASSERT_THAT(process2Sigterm.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    // 9
    const auto process1Sigterm =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState1, ifexm::ProcessState::EProcState::sigterm, 0 /*fg state*/, 28 /*timestamp*/});
    ASSERT_THAT(process1Sigterm.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If active state marker is init, running gets ignored**
///
/// _`NoChangeEvent_whenProcessChangesFromInitToRunningAndActiveMarkerIsInit`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, NoChangeEvent_whenProcessChangesFromInitToRunningAndActiveMarkerIsInit)
{
    const auto init =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    const auto running =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::running, 0 /*fg state*/, 11 /*timestamp*/});

    ASSERT_THAT(init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));
    ASSERT_THAT(running.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If active state marker is running, init gets ignored**
///
/// _`ActivationEvent_whenProcessChangesFromInitToRunningAndActiveMarkerIsRunning`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, ActivationEvent_whenProcessChangesFromInitToRunningAndActiveMarkerIsRunning)
{
    singleProcessTracker.setMarkProcessActiveAt(ifexm::ProcessState::EProcState::running);

    const auto init =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_THAT(init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    const auto running =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::running, 0 /*fg state*/, 11 /*timestamp*/});
    ASSERT_THAT(running.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If switched to a non supervised fg state, deactivation change event gets generated**
///
/// _`DeactivationEvent_WhenTransitionToNonSupervisedFGState`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, DeactivationEvent_WhenTransitionToNonSupervisedFGState)
{
    const auto activation =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_THAT(activation.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));

    const auto deactivation =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 99 /*fg state*/, 11 /*timestamp*/});
    ASSERT_THAT(deactivation.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kDeactivation));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If active state marker is errorneous, no activation change event gets generated when process is started**
///
/// _`NoChangeEvent_whenProcessStartsAndActiveMarkerIsErrorneous`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, NoChangeEvent_whenProcessStartsAndActiveMarkerIsErrorneous)
{
    singleProcessTracker.setMarkProcessActiveAt(ifexm::ProcessState::EProcState::off);
    const auto init =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 10 /*timestamp*/, 0 /*fg state*/});

    ASSERT_FALSE(singleProcessTracker.allProcessesActive());
    ASSERT_THAT(init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    const auto running =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::running, 15 /*timestamp*/, 0 /*fg state*/});

    ASSERT_FALSE(singleProcessTracker.allProcessesActive());
    ASSERT_THAT(running.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If process state is not configured, no activation change event gets generated when process is initialied**
///
/// _`NoChangeEvent_forNonConfiguredProcessStates`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, NoChangeEvent_forNonConfiguredProcessStates)
{
    ifexm::ProcessCfg mockProcessCfg;
    ifexm::MockProcessState mockProcessState(mockProcessCfg);

    const auto event =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});

    ASSERT_FALSE(singleProcessTracker.allProcessesActive());
    ASSERT_THAT(event.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If function group state id is not configured, no activation change event gets generated when process is initialized**
///
/// _`NoChangeEvent_forNonConfiguredFGStates`
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, NoChangeEvent_forNonConfiguredFGStates)
{
    const auto event =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 100 /*fg state*/, 10 /*timestamp*/});

    ASSERT_FALSE(singleProcessTracker.allProcessesActive());
    ASSERT_THAT(event.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If a crashed process has been restarted, kRecoveredFromCrash change event gets generated**
///
/// _`RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestarted`
///
/// ========= ================================================================ ========================================
/// Test Step         Description                                               Evaluation
/// ========= ================================================================ ========================================
///   Setup     active for one process = Process1
///             active marker: init
///     1       Process update:
///             Process1, init, 10ms                                           allProcessesActive() == true
///     2       Process crash:                                                 allProcessesActive() == false,
///             Process1, off, 15ms                                            EProcessChangeType::kNoChange
///     3       Process restart:                                               allProcessesActive() == true,
///             Process1, init, 20ms                                           EProcessChangeType::kRecoveredFromCrash
/// ========= ================================================================ ========================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestarted)
{
    // 1
    (void)singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
        ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_TRUE(singleProcessTracker.allProcessesActive());

    // 2
    // receiving "off" state without a prior "sigterm", i.e. process crashed unexpectedly
    // in that case supervisions shall expire and not be deactivated. So the "off" state is not published in any way to
    // the supervision. However the process is not considered as active any longer regarding the ProcessStateTracker
    // itself.
    const auto event =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::off, 0 /*fg state*/, 15 /*timestamp*/});
    ASSERT_FALSE(singleProcessTracker.allProcessesActive());
    ASSERT_THAT(event.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    // 3
    // restart process leads to EProcessChangeType::kRecoveredFromCrash
    const auto event2 =
        singleProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 20 /*timestamp*/});
    ASSERT_TRUE(singleProcessTracker.allProcessesActive());
    ASSERT_THAT(event2.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kRecoveredFromCrash));
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: If a crashed process has been restarted, while the other remains running, kRecoveredFromCrash change
/// event gets generated**
///
/// _`RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestartedAndTheOthersRemainsRunning`
///
/// ========= ================================================================ =====================================================
/// Test Step         Description                                               Result of generateProcessChangeEvent(..)
/// ========= ================================================================ =====================================================
///   Setup     active for two processes = Process1, Process2, Process 3
///             active marker: init
///     1       Process1, init, 10ms                                           kNoChange
///     2       Process2, init, 16ms                                           kNoChange
///     3       Process3, init, 18ms                                           kActivation at 18ms, AllProcessActive = True
///     4       Process3, off, 20ms                                            kNoChange, AllProcessActive = False
///     5       Process3, init, 30ms                                           kRecoveredFromCrash at 30ms, AllProcessActive = True
/// ========= ================================================================ =====================================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, RecoveredFromCrashEvent_whenCrashedProcessHasBeenRestartedAndTheOthersRemainsRunning)
{
    /// 1
    const auto process1Init =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState1, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/});
    ASSERT_THAT(process1Init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    /// 2
    const auto process2Init =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState2, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 16 /*timestamp*/});
    ASSERT_THAT(process2Init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));

    /// 3
    const auto process3Init =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState3, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 18 /*timestamp*/});
    ASSERT_THAT(process3Init.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kActivation));
    ASSERT_THAT(process3Init.timestamp, Eq(18));
    ASSERT_TRUE(threeProcessTracker.allProcessesActive());

    /// 4
    const auto process3Off =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState3, ifexm::ProcessState::EProcState::off, 0 /*fg state*/, 20 /*timestamp*/});
    ASSERT_THAT(process3Off.changeType, Eq(supervision::ProcessStateTracker::EProcessChangeType::kNoChange));
    ASSERT_FALSE(threeProcessTracker.allProcessesActive());

    /// 5
    const auto process3RecoveredFromCrash =
        threeProcessTracker.generateProcessChangeEvent((supervision::ProcessStateTracker::ProcessStateSnapshot){
            &mockProcessState3, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 30 /*timestamp*/});
    ASSERT_THAT(process3RecoveredFromCrash.changeType,
                Eq(supervision::ProcessStateTracker::EProcessChangeType::kRecoveredFromCrash));
    ASSERT_THAT(process3RecoveredFromCrash.timestamp, Eq(30));
    ASSERT_TRUE(threeProcessTracker.allProcessesActive());
}

enum class EProcessStateRelevant : std::uint8_t
{
    kDefault = 0U,
    kInitNotRelevant = 1U,
    KNothingIsRelevant = 2U
};

/// @brief Checks the given process tracker for its relevant process states
/// @param processTracker the process tracker to check
/// @param relevantProcessStates the process states which are relevant for the given process tracker
void assertRelevantProcessStates(const supervision::ProcessStateTracker& processTracker,
                                 EProcessStateRelevant relevantProcessStates = EProcessStateRelevant::kDefault)
{
    // checks if init, running and sigterm are relevant
    ASSERT_FALSE(processTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::idle));
    ASSERT_FALSE(processTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::starting));
    ASSERT_EQ(processTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::init),
              relevantProcessStates == EProcessStateRelevant::kDefault);
    ASSERT_EQ(processTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::running),
              relevantProcessStates != EProcessStateRelevant::KNothingIsRelevant);
    ASSERT_EQ(processTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::sigterm),
              relevantProcessStates != EProcessStateRelevant::KNothingIsRelevant);
    ASSERT_EQ(processTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::off),
              relevantProcessStates != EProcessStateRelevant::KNothingIsRelevant);
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that setting the process marker affects the relevant process states**
///
/// _`SettingProcessMarkerAffectsRelevantProcessStates`
///
/// ========= ================================================================ ============================================
/// Test Step         Description                                               Evaluation of relevant process states
/// ========= ================================================================ ============================================
///     1       Default initialized process tracker                            init, running, sigterm and off are relevant
///     2       call to setMarkProcessActiveAt(init)                           init, running, sigterm and off are relevant
///     3       call to setMarkProcessActiveAt(running)                        running, sigterm and off are relevant
///     4       call to setMarkProcessActiveAt() with other values             No process states are relevant
/// ========= ================================================================ ============================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, SettingProcessMarkerAffectsRelevantProcessStates)
{
    // 1: default case: checks if init, running, sigterm and off are relevant
    assertRelevantProcessStates(singleProcessTracker);

    // 2: checks if init, running, sigterm and off are relevant
    singleProcessTracker.setMarkProcessActiveAt(ifexm::ProcessState::EProcState::init);
    assertRelevantProcessStates(singleProcessTracker);

    // 3: checks if running, sigterm and off are relevant
    singleProcessTracker.setMarkProcessActiveAt(ifexm::ProcessState::EProcState::running);
    assertRelevantProcessStates(singleProcessTracker, EProcessStateRelevant::kInitNotRelevant);

    // 4: checks if no process state is relevant
    std::vector<ifexm::ProcessState::EProcState> irrelevantStates{
        ifexm::ProcessState::EProcState::idle, ifexm::ProcessState::EProcState::starting,
        ifexm::ProcessState::EProcState::sigterm, ifexm::ProcessState::EProcState::off};
    for (const auto& state : irrelevantStates)
    {
        singleProcessTracker.setMarkProcessActiveAt(state);
        assertRelevantProcessStates(singleProcessTracker, EProcessStateRelevant::KNothingIsRelevant);
    }
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify all processes are initially not active and are active after setting them to active**
///
/// _`VerifySetAllProcessesActive`
///
/// ========= ================================================================ ============================================
/// Test Step         Description                                               Expected result of allProcessesActive
/// ========= ================================================================ ============================================
///     1       default initialized multiprocess ProcessStateTracker object     false
///     2       call setAllProcessesActive()                                    true
/// ========= ================================================================ ============================================
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, VerifySetAllProcessesActive)
{
    // 1
    ASSERT_FALSE(threeProcessTracker.allProcessesActive());

    // 2
    threeProcessTracker.setAllProcessesActive();
    ASSERT_TRUE(threeProcessTracker.allProcessesActive());
}

// clang-format off
/// @page ProcessStateTrackerUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify throw specification for public methods**
///
/// _`VerifyPSTExceptionSpecifier`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                            Expected Result of noexcept(..)
/// ========= ============================================================= ================================
///    1      Check noexcept specification for ProcessStateTracker()        false
///    2      Check noexcept specification for setMarkProcessActiveAt()     true
///    3      Check noexcept specification for isProcessStateRelevant()     true
///    4      Check noexcept specification for setAllProcessesActive()      true
///    5      Check noexcept specification for generateProcessChangeEvent() true
///    6      Check noexcept specification for allProcessesActive()         true
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}
// clang-format on
TEST_F(ProcessStateTracker_UT, VerifyExceptionSpecifier)
{
    static_assert(std::is_nothrow_constructible<supervision::ProcessStateTracker>::value == false,
                  "ProcessStateTracker constructor is not noexcept(false)");

    EXPECT_EQ(noexcept(singleProcessTracker.setMarkProcessActiveAt(ifexm::ProcessState::EProcState::running)), true);
    EXPECT_EQ(noexcept(singleProcessTracker.isProcessStateRelevant(ifexm::ProcessState::EProcState::off)), true);
    EXPECT_EQ(noexcept(singleProcessTracker.setAllProcessesActive()), true);
    supervision::ProcessStateTracker::ProcessStateSnapshot snapshot{
        ifexm::s_mockProcessState_p, ifexm::ProcessState::EProcState::init, 0 /*fg state*/, 10 /*timestamp*/};
    EXPECT_EQ(noexcept(singleProcessTracker.generateProcessChangeEvent(snapshot)), true);
    EXPECT_EQ(noexcept(singleProcessTracker.allProcessesActive()), true);
}

}  // namespace processstatetracker_ut
}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();
    delete ifexm::s_mockProcessState_p;

    return testResult;
}
