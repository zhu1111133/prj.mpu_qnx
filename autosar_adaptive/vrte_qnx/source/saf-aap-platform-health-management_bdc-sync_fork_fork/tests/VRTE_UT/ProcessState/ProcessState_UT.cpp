//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2022-2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include "MockAlive.hpp"
#include "MockCheckpointObserver.hpp"
#include "MockDeadline.hpp"
#include "MockGlobal.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLocal.hpp"
#include "MockLogical.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "bosch/vrte/saf/ifexm/ProcessState.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SafeMatcherCast;

namespace tests
{

namespace unittests
{
// clang-format off
/// @brief Unit Test of class ProcessState
///
/// @page ProcessStateUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProcessState_UT
///     :id: TS_UT_IFEXM-PROCESS-STATE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_IFEXM
///     :tags:
///         no_test_req_based,
///         test_equi_class,
///         test_boundary,
///         test_interface,
///         test_fault_inj
///
///     **Test Scope**
///
///         Verify the functional behavior of ProcessState on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class ProcessState.
///
///      **Test Method Rationales**
///
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | Method                     | Test Method     | Details                     | Test case reference                                       |
///        +============================+=================+=============================+===========================================================+
///        | Constructor                | Interface       | | - config min values       | | `VerifyProcessConstruction`_                            |
///        |                            |                 | | - config mid values       | | `VerifyProcessConstruction`_                            |
///        |                            |                 | | - config max values       | | `VerifyProcessConstruction`_                            |
///        |                            |                 | | - move constructed        | | `VerifyProcessConstruction`_                            |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | getConfigName()            | Interface,      | | Return configured name    | | `VerifyProcessConstruction`_                            |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | getProcessId()             | Interface,      | | Return configured id      | |                                                         |
///        |                            | Boundary        | | - min value (INT16_MIN)   | | `VerifyProcessConstruction`_                            |
///        |                            |                 | | - mid value               | | `VerifyProcessConstruction`_                            |
///        |                            |                 | | - max value (INT16_MAX)   | | `VerifyProcessConstruction`_                            |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | | setState()               | Interface,      | | - min value (enum 0)      | | `VerifyGetterSetter`_                                   |
///        | | getState()               | Boundary,       | | - mid value               | | `VerifyGetterSetter`_                                   |
///        |                            |                 | | - max value (enum 5)      | | `VerifyGetterSetter`_                                   |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | | setFunctionGroupState()  | Interface,      | | - min value (INT16_MIN)   | | `VerifyGetterSetter`_                                   |
///        | | getFunctionGroupState()  | Boundary,       | | - mid value               | | `VerifyGetterSetter`_                                   |
///        |                            |                 | | - max value (INT16_MAX)   | | `VerifyGetterSetter`_                                   |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | | setTimestamp()           | Interface,      | | - min value (UINT16_MIN)  | | `VerifyGetterSetter`_                                   |
///        | | getTimestamp()           | Boundary,       | | - mid value               | | `VerifyGetterSetter`_                                   |
///        |                            | Interface       | | - max value (UINT16_MAX)  | | `VerifyGetterSetter`_                                   |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | getProcessExecutionError() | Equivalence,    | | - min value (UINT32_MIN)  | | `VerifyGetterSetter`_                                   |
///        |                            | Boundary,       | | - mid value               | | `VerifyGetterSetter`_                                   |
///        |                            | Interface       | | - max value (UINT32_MAX)  | | `VerifyGetterSetter`_                                   |
///        |                            |                 | | - not define FG state     | | `VerifyProcessExecutionError_ForNonConfiguredFGState`_  |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///        | pushData()                 | Equivalence,    | | - no observers            | | `VerifyPushData`_                                       |
///        |                            | Interface,      | | - 1 observer              | | `VerifyPushData`_                                       |
///        |                            |                 | | - multiple observers      | | `VerifyPushData`_                                       |
///        +----------------------------+-----------------+-----------------------------+-----------------------------------------------------------+
///
///          As there are no dedicated requirements for this data structure, requirements based testing method is not
///          applicable.
///
///      **Test Configurations**
///
///      .. doxygenpage:: ProcessStateUnitTestConfig
///         :project: Platform_Health_Management
///
///     **Test cases**
///
///     .. doxygenpage:: ProcessStateUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class ProcessState_UT : public ::testing::Test
{
public:
    ProcessState_UT()
    {
    }
    void SetUp() override
    {
        // start_config_common
        processCfgMin.processShortName = "TestProcessMin";
        processCfgMin.processId = INT16_MIN;
        processCfgMin.configuredFunctionGroupStates.push_back(0);
        processCfgMin.processExecutionErrors.push_back(0);

        processCfgMid.processShortName = "TestProcessMid";
        processCfgMid.processId = 42;
        processCfgMid.configuredFunctionGroupStates.push_back(20);
        processCfgMid.processExecutionErrors.push_back(12);
        processCfgMid.configuredFunctionGroupStates.push_back(22);
        processCfgMid.processExecutionErrors.push_back(13);

        processCfgMax.processShortName = "TestProcessMax";
        processCfgMax.processId = INT16_MAX;
        processCfgMax.configuredFunctionGroupStates.push_back(INT16_MAX);
        processCfgMax.processExecutionErrors.push_back(UINT32_MAX);
        // end_config_common
    }

    /// @page ProcessStateUnitTestConfig
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///
    /// _`ProcessStateTestConfig`
    ///
    /// .. literalinclude:: ../ProcessState/ProcessState_UT.cpp
    ///    :language: cpp
    ///    :start-after: start_config_common
    ///    :end-before: end_config_common
    ///
    /// @endverbatim
    /// @}

    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockAlive_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockDeadline_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLogical_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockGlobal_p));
    }
    ~ProcessState_UT()
    {
    }

    ifexm::ProcessCfg processCfgMin;
    ifexm::ProcessCfg processCfgMid;
    ifexm::ProcessCfg processCfgMax;
};

/// @page ProcessStateUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyProcessConstruction`
///
/// ========= =============================================================== ==================================
/// Test Step         Description                                                  Expected Result
/// ========= =============================================================== ==================================
///     1     | Construct processState1 with:                                 |
///           | - processCfgMin `ProcessStateTestConfig`_                     |
///           | Invoke getConfigName()                                        | Name: "TestProcessMin"
///           | Invoke getProcessId()                                         | Id: INT16_MIN
///           | Invoke getFunctionGroupState()                                | FunGrp: 0 (init val)
///           | Invoke getState()                                             | State: idle (init state)
///           | Invoke getTimestamp()                                         | Timestamp: UINT64_MAX (init val)
///     2     | Construct processState2 with:                                 |
///           | - processCfgMid `ProcessStateTestConfig`_                     |
///           | Invoke getConfigName()                                        | Name: "TestProcessMid"
///           | Invoke getProcessId()                                         | Id: 42
///           | Invoke getFunctionGroupState()                                | FunGrp: 0 (init val)
///           | Invoke getState()                                             | State: idle (init state)
///           | Invoke getTimestamp()                                         | Timestamp: UINT64_MAX (init val)
///     3     | Construct processState3 with:                                 |
///           | - processCfgMax `ProcessStateTestConfig`_                     |
///           | Invoke getConfigName()                                        | Name: "TestProcessMax"
///           | Invoke getProcessId()                                         | Id: INT16_MAX
///           | Invoke getFunctionGroupState()                                | FunGrp: 0 (init val)
///           | Invoke getState()                                             | State: idle (init state)
///           | Invoke getTimestamp()                                         | Timestamp: UINT64_MAX (init val)
///     4     | Move construct processState4 with:                            |
///           | - processState2                                               |
///           | Invoke getConfigName()                                        | Name: "TestProcessMax"
///           | Invoke getProcessId()                                         | Id: INT16_MAX
///           | Invoke getFunctionGroupState()                                | FunGrp: 0 (init val)
///           | Invoke getState()                                             | State: idle (init state)
///           | Invoke getTimestamp()                                         | Timestamp: UINT64_MAX (init val)
///           | Invoke setFunctionGroupState(20)                              |
///           | Invoke getProcessExecutionError()                             | ProcessExecutionError: 12
/// ========= =============================================================== ==================================
///
/// @endverbatim
/// @}

TEST_F(ProcessState_UT, VerifyProcessConstruction)
{
    // 1
    ifexm::ProcessState processState1(processCfgMin);
    ASSERT_STREQ(processState1.getConfigName().data(), processCfgMin.processShortName.data());
    ASSERT_EQ(processState1.getProcessId(), processCfgMin.processId);
    ASSERT_EQ(processState1.getFunctionGroupState(), 0);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState1.getTimestamp(), UINT64_MAX);

    // 2
    ifexm::ProcessState processState2(processCfgMid);
    ASSERT_STREQ(processState2.getConfigName().data(), processCfgMid.processShortName.data());
    ASSERT_EQ(processState2.getProcessId(), processCfgMid.processId);
    ASSERT_EQ(processState2.getFunctionGroupState(), 0);
    ASSERT_EQ(processState2.getState(), ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState2.getTimestamp(), UINT64_MAX);

    // 3
    ifexm::ProcessState processState3(processCfgMax);
    ASSERT_STREQ(processState3.getConfigName().data(), processCfgMax.processShortName.data());
    ASSERT_EQ(processState3.getProcessId(), processCfgMax.processId);
    ASSERT_EQ(processState3.getFunctionGroupState(), 0);
    ASSERT_EQ(processState3.getState(), ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState3.getTimestamp(), UINT64_MAX);

    // 4
    ifexm::ProcessState processState4(std::move(processState2));
    ASSERT_STREQ(processState4.getConfigName().data(), processCfgMid.processShortName.data());
    ASSERT_EQ(processState4.getProcessId(), processCfgMid.processId);
    ASSERT_EQ(processState4.getFunctionGroupState(), 0);
    ASSERT_EQ(processState4.getState(), ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState4.getTimestamp(), UINT64_MAX);
    processState4.setFunctionGroupState(processCfgMid.configuredFunctionGroupStates.at(0));
    ASSERT_EQ(processState4.getProcessExecutionError(), 12);
}

/// @page ProcessStateUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyProcessExecutionError_ForNonConfiguredFGState`
///
/// ========= =============================================================== ===========================
/// Test Step         Description                                             getProcessExecutionError()
/// ========= =============================================================== ===========================
///   Setup   | Construct processState1 using ProcessCfg1:                    |
///           | FGStates: {10}, ProcessExecutionErrors: {50}                  |
///     1     | Set ProcessState to configured FG state 10                    |
///           | and retrieve the ProcessExecutionError                        | 50
///     2     | Set ProcessState to a FG state that was not originally        |
///           | configured and retrieve the ProcessExecutionError             | 0
/// ========= =============================================================== ===========================
///
/// @endverbatim
/// @}
TEST_F(ProcessState_UT, VerifyProcessExecutionError_ForNonConfiguredFGState)
{
    // Setup
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    processCfg1.configuredFunctionGroupStates.push_back(10);
    processCfg1.processExecutionErrors.push_back(50);
    ifexm::ProcessState processState1(processCfg1);

    // 1
    processState1.setFunctionGroupState(10);
    ASSERT_EQ(processState1.getProcessExecutionError(), 50);
    // 2
    processState1.setFunctionGroupState(99);
    ASSERT_EQ(processState1.getProcessExecutionError(), 0);
}

/// @page ProcessStateUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyGetterSetter`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///   Setup   Construct processState1 using ProcessCfg1:
///           ProcessCfg1: Name: "TestProcess1", Id: 1
///           FunctionGroupStates: 0, INT16_MIN, 40, INT16_MAX
///           ProcessExecutionErrors: 0, 1, 99, UINT32_MAX
///    1      Set below states for processState1:                            getState() returns same
///            idle, starting, init, running, sigterm, off                   states
///    2      Set FunGrpId = INT16_MIN,40,INT16_MAX for processState1        getFunctionGroupState() =
///           and retrieve the associated ProcessExecutionError              0, INT16_MIN,40,INT16_MAX
///                                                                          getProcessExecutionError() =
///                                                                          0, 1, 99, UINT32_MAX
///    3      Set timestamp = 0,123456,UINT64_MAX for processState1          getTimestamp() = 0,123456,
///                                                                          UINT64_MAX
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}

TEST_F(ProcessState_UT, VerifyGetterSetter)
{
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    processCfg1.configuredFunctionGroupStates = {0, INT16_MIN, 40, INT16_MAX};
    processCfg1.processExecutionErrors = {0, 1, 99, UINT32_MAX};
    ifexm::ProcessState processState1(processCfg1);

    // 1
    processState1.setState(ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::idle);
    processState1.setState(ifexm::ProcessState::EProcState::starting);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::starting);
    processState1.setState(ifexm::ProcessState::EProcState::init);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::init);
    processState1.setState(ifexm::ProcessState::EProcState::running);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::running);
    processState1.setState(ifexm::ProcessState::EProcState::sigterm);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::sigterm);
    processState1.setState(ifexm::ProcessState::EProcState::off);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::off);

    // 2
    ASSERT_EQ(processState1.getFunctionGroupState(), 0);
    ASSERT_EQ(processState1.getProcessExecutionError(), 0);
    processState1.setFunctionGroupState(INT16_MIN);
    ASSERT_EQ(processState1.getFunctionGroupState(), INT16_MIN);
    ASSERT_EQ(processState1.getProcessExecutionError(), 1);
    processState1.setFunctionGroupState(40);
    ASSERT_EQ(processState1.getFunctionGroupState(), 40);
    ASSERT_EQ(processState1.getProcessExecutionError(), 99);
    processState1.setFunctionGroupState(INT16_MAX);
    ASSERT_EQ(processState1.getFunctionGroupState(), INT16_MAX);
    ASSERT_EQ(processState1.getProcessExecutionError(), UINT32_MAX);

    // 3
    ASSERT_EQ(processState1.getTimestamp(), UINT64_MAX);
    processState1.setTimestamp(0U);
    ASSERT_EQ(processState1.getTimestamp(), 0U);
    processState1.setTimestamp(123456U);
    ASSERT_EQ(processState1.getTimestamp(), 123456U);
    processState1.setTimestamp(UINT64_MAX);
    ASSERT_EQ(processState1.getTimestamp(), UINT64_MAX);
}

/// @page ProcessStateUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// _`VerifyPushData`
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///   Setup   Construct processState1 using ProcessCfg1:
///           ProcessCfg1: Name: "TestProcess1", Id: 1
///    1      Invoke pushData() for processState1                           No updateData() call
///    2      Invoke pushData() for processState1 with:                     updateData() for each attached
///           - 1 Alive Supervision attached as Observer                    observers (1) is called
///    3      Invoke pushData() for processState1 with:                     updateData() for each attached
///           - 1 Alive Supervision attached as Observer                    observers (4) is called
///           - 1 Deadline Supervision attached as Observer
///           - 1 Logical Supervision attached as Observer
///           - 1 Global Supervision attached as Observer
/// ========= ============================================================= ================================
///
/// @endverbatim
/// @}

TEST_F(ProcessState_UT, VerifyPushData)
{
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    ifexm::ProcessState processState1(processCfg1);

    // 1
    processState1.pushData();

    // 2
    processState1.attachObserver(*supervision::s_mockAlive_p);
    EXPECT_CALL(*supervision::s_mockAlive_p, updateData(SafeMatcherCast<const ifexm::ProcessState&>(_))).Times(1);
    processState1.pushData();

    // 3
    processState1.attachObserver(*supervision::s_mockDeadline_p);
    processState1.attachObserver(*supervision::s_mockLogical_p);
    processState1.attachObserver(*supervision::s_mockGlobal_p);
    EXPECT_CALL(*supervision::s_mockAlive_p, updateData(SafeMatcherCast<const ifexm::ProcessState&>(_))).Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p, updateData(SafeMatcherCast<const ifexm::ProcessState&>(_))).Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p, updateData(SafeMatcherCast<const ifexm::ProcessState&>(_))).Times(1);
    EXPECT_CALL(*supervision::s_mockGlobal_p, updateData(SafeMatcherCast<const ifexm::ProcessState&>(_))).Times(1);
    processState1.pushData();
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete supervision::s_mockAlive_p;
    delete supervision::s_mockDeadline_p;
    delete supervision::s_mockLogical_p;
    delete supervision::s_mockGlobal_p;

    return testResult;
}
