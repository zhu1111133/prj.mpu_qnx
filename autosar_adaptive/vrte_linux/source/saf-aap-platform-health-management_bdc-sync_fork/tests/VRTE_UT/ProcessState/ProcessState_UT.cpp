//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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
/// @brief Unit Test of class ProcessState
///
/// @page ProcessStateUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProcessState_UT
///     :id: TS_CLASS_IFEXM-PROCESS-STATE
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_IFEXM
///
///     **Test Scope**
///
///         Verify the functional behavior of ProcessState on a class level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class ProcessState.
///
///     **Test cases**
///
///     .. doxygenpage:: ProcessStateUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class ProcessState_UT : public ::testing::Test
{
public:
    ProcessState_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~ProcessState_UT()
    {
    }
};

/// @page ProcessStateUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Construction of ProcessState**
///
/// ========= =============================================================== ===========================
/// Test Step         Description                                                  Expected Result
/// ========= =============================================================== ===========================
///     1     | Construct processState1 using ProcessCfg1:                    | processState1 has:
///           | ProcessCfg1: Name: "TestProcess1", Id: 1                      | Name: "TestProcess1",
///                                                                           | Id: 1, FunGrp: 0
///                                                                           | State: idle
///                                                                           | Timestamp: UINT64_MAX
///                                                                           | Dataloss: false
///     2     | Construct processState2 using ProcessCfg2:                    | processState2 has:
///           | ProcessCfg1: Name: "TestProcess2", Id: 2                      | Name: "TestProcess2",
///                                                                           | Id: 2, FunGrp: 0
/// ========= =============================================================== ===========================
///
/// @endverbatim
/// @}

TEST_F(ProcessState_UT, VerifyProcessConstruction)
{
    // 1
    ifexm::ProcessCfg processCfg1;
    processCfg1.processShortName = "TestProcess1";
    processCfg1.processId = 1;
    ifexm::ProcessState processState1(processCfg1);

    ASSERT_STREQ(processState1.getConfigName().data(), "TestProcess1");
    ASSERT_EQ(processState1.getProcessId(), 1);
    ASSERT_EQ(processState1.getFunctionGroupState(), 0);
    ASSERT_EQ(processState1.getState(), ifexm::ProcessState::EProcState::idle);
    ASSERT_EQ(processState1.getTimestamp(), UINT64_MAX);

    // 2
    ifexm::ProcessCfg processCfg2;
    processCfg2.processShortName = "TestProcess2";
    processCfg2.processId = 2;
    ifexm::ProcessState processState2(processCfg2);

    ASSERT_STREQ(processState2.getConfigName().data(), "TestProcess2");
    ASSERT_EQ(processState2.getProcessId(), 2);
    ASSERT_EQ(processState2.getFunctionGroupState(), 0);
}

/// @page ProcessStateUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Getter/Setter for ProcessState**
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///   Setup   Construct processState1 using ProcessCfg1:
///           ProcessCfg1: Name: "TestProcess1", Id: 1
///    1      Set below states for processState1:                            getState() returns same
///            idle, starting, init, running, sigterm, off                   states
///    2      Set FunGrpId = INT16_MIN,40,INT16_MAX for processState1        getFunctionGroupState() =
///                                                                          INT16_MIN,40,INT16_MAX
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
    processState1.setFunctionGroupState(INT16_MIN);
    ASSERT_EQ(processState1.getFunctionGroupState(), INT16_MIN);
    processState1.setFunctionGroupState(40);
    ASSERT_EQ(processState1.getFunctionGroupState(), 40);
    processState1.setFunctionGroupState(INT16_MAX);
    ASSERT_EQ(processState1.getFunctionGroupState(), INT16_MAX);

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
/// **Test case: Verify PushData for ProcessState**
///
/// ========= ============================================================= ================================
/// Test Step         Description                                                 Expected Result
/// ========= ============================================================= ================================
///   Setup   Construct processState1 using ProcessCfg1:
///           ProcessCfg1: Name: "TestProcess1", Id: 1
///    1      Attach below observers for processState1 and call pushData():  updateData() of all attached
///            Alive, Deadline, Logical, Global                              observers are called.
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
    processState1.attachObserver(*supervision::s_mockAlive_p);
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
