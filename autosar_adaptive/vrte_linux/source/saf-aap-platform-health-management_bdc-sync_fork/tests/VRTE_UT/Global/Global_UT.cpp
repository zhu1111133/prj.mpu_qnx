//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <ara/core/core_error_domain.h>
#include <ara/core/vector.h>

#include <type_traits>

// This hack is unfortunately needed to cover the data corruption switch/case block
#define private public
#include "bosch/vrte/saf/supervision/Global.hpp"
#undef private

#include "MockFunctionGroup.hpp"
#include "MockISafetyLogger.hpp"  // remove once recovery component is migrated to PhmLogger
#include "MockLocal.hpp"
#include "MockNotification.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "MockRecoveryActionImpl.hpp"
#include "bosch/vrte/saf/factory/StaticConfig.hpp"
#include "bosch/vrte/saf/recovery/supervision/recoveryaction_skeleton.h"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;

/// @brief Unit Test of class Global
///
/// @page GlobalUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Global_UT
///     :id: TS_CLASS_SUPERVISION-GLOBAL
///     :status: accepted
///     :tests:
///        SC_BOSCH_VRTE_SAF_SUPERVISION,
///        DD_DATA_LOSS_EVENT,
///        DD_SUPERVISION_GLOBAL_EXPIRATION_TIMER_FUNC_GROUP_CHANGES,
///        DD_SUPERVISION_GLOBAL_HISTORY_BUFFER_OVERFLOW,
///        DD_SUPERVISION_GLOBAL_STOPPED_INTERNAL_ERROR_SUPERVISION_TYPE,
///        SWS_PHM_00216,
///        SWS_PHM_01137
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Global Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a binary test level.
///
///         Please not that Software Requirements are only linked for simplification of an change impact analysis
///         In the reports for PHM they will not be counted as fully proving the requirement, this is expected
///         on binary level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for class Global.
///
///     **Test cases**
///
///     .. doxygenpage:: GlobalUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Global_UT : public ::testing::Test
{
public:
    Global_UT()
    {
    }
    void SetUp()
    {
        ara::core::Vector<int16_t> refFunctionGroupStateIds{10, 42, 99};
        ara::core::Vector<timers::NanoSecondType> tolerances{0, 100 * 1000 * 1000, 50 * 1000 * 1000};
        supervision::GlobalSupervisionCfg globalSupervisionConfig(refFunctionGroupStateIds, tolerances);
        globalSupervisionConfig.cfgName_p = "Global Supervision 1";
        globalSupervisionConfig.localEventBufferSize = globalBufferSize;

        globalSupervision0_p = std::make_unique<supervision::Global>(globalSupervisionConfig);

        globalSupervision0_p->registerLocalSupervision(localSupervision0);
        globalSupervision0_p->registerLocalSupervision(localSupervision1);
        globalSupervision0_p->registerLocalSupervision(localSupervision2);

        globalSupervision0_p->registerRecoveryNotification(recoveryNotification0);
        globalSupervision0_p->registerRecoveryNotification(recoveryNotification1);

        timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;
        ON_CALL(*supervision::s_mockLocal_p, getTimestamp())
            .WillByDefault(Return(::testing::ByRef(timers::mockReturnValueGetMonotonicSystemClock)));
    }
    void TearDown()
    {
    }
    ~Global_UT()
    {
    }

    static constexpr std::uint16_t globalBufferSize{10};

    supervision::MockLocal localSupervision0;
    supervision::MockLocal localSupervision1;
    supervision::MockLocal localSupervision2;

    recovery::MockNotification recoveryNotification0;
    recovery::MockNotification recoveryNotification1;

    std::unique_ptr<supervision::Global> globalSupervision0_p;
    test::LogCheck logCheck;
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Initialize as Deactivated (SWS_PHM_00218)**
///
/// ========= ================================== ========================
/// Test Step         Description                Expected Result
/// ========= ================================== ========================
///     1     Construct and check initial status Status kDeactivated
/// ========= ================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00218_Initialize_kDeactivated)
{
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> Deactivated**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///     1     Construct and check initial status                                    Status kDeactivated
///     2     Local Supervision 0: Report status Deactivated                        Status kDeactivated
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, DEACTIVATED_to_DEACTIVATED)
{
    // 1
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillOnce(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp());
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(100 * 1000 * 1000);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> OK (SWS_PHM_00220)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///     1     Construct and check initial status                                    Status kDeactivated
///     2     Local Supervision 0: Report status Ok                                 Status kOK
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00220_DEACTIVATED_to_OK)
{
    // 1
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillOnce(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp());

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test GlobalSupervisionStatus enum values and type matches requirement definition**
///
/// ========= ===================================================================== =================================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== =================================
///     1     Check global supervision status enum type                             ara::phm::GlobalSupervisionStatus
///     2     Check global supervision status enum underlying type                  std::uint32_t
///     3     Check global supervision status values                                5 enum values, integers 0-4
/// ========= ===================================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00216_SupervisionStatusValues)
{
    // 1
    const auto status = globalSupervision0_p->getStatus();
    const bool hasCorrectType = std::is_same<decltype(status), const ara::phm::GlobalSupervisionStatus>();
    ASSERT_TRUE(hasCorrectType);

    // 2
    constexpr bool hasCorrectUnderlyingType =
        std::is_same<std::underlying_type_t<ara::phm::GlobalSupervisionStatus>, std::uint32_t>();
    ASSERT_TRUE(hasCorrectUnderlyingType);

    // 3
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kOK) == 0);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kFailed) == 1);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kExpired) == 2);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kStopped) == 3);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::GlobalSupervisionStatus::kDeactivated) == 4);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Deactivated (SWS_PHM_00222)**
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///     1     Local Supervision 0: Report status Ok                                  Status kOK
///     2     Local Supervision 1: Report status Deactivated (0: Ok, 2: Deactivated) Status kOK
///     3     Local Supervision 0: Report status Deactivated (all Deactivated)       Status kDeactivated
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_OK_to_DEACTIVATED)
{
    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(3);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> Deactivated (SWS_PHM_00222)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///     1     Local Supervision 0: Report status Failed                             Status kFailed
///     2     Local Supervision 0-2: Report status Deactivated                      Status kDeactivated
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_FAILED_to_DEACTIVATED)
{
    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(2);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Deactivated (SWS_PHM_00222)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 0-2: Report status Deactivated                      Status kDeactivated
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_EXPIRED_to_DEACTIVATED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));

    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(2);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Deactivated (SWS_PHM_00222)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kStopped
///     2     Local Supervision 0-2: Report status Deactivated                      Status kDeactivated
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00222_STOPPED_to_DEACTIVATED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(2);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Failed (SWS_PHM_00223)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 1: Report status Failed                             Status kFailed
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00223_OK_to_FAILED)
{
    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(2);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Expired (SWS_PHM_00224)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 1: Report status Expired                            Status kExpired
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00224_OK_to_EXPIRED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(2);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillOnce(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from OK -> Stopped (SWS_PHM_00225)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 1: Report status Expired                            Status kStopped
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00225_OK_to_STOPPED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(2);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> OK (SWS_PHM_00227)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervisions: 0: Ok, 1: Failed                                  Status kFailed
///     3     Local Supervisions: 2: Failed  1: Ok                                  Status kFailed
///     4     Local Supervision 2: Report status Ok (0 and 1 still OK)              Status kOK
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00227_FAILED_to_OK)
{
    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(6);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK))       // local 0 update
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));  // local 1 update

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed))  // local 2 update
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));     // local 1 update

    globalSupervision0_p->updateData(localSupervision2);
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 4
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));  // local 2 update

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision2);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> Expired (SWS_PHM_00228)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 0: Report status Failed                             Status kFailed
///     3     Local Supervision 0: Report status Expired                            Status kExpired
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00228_FAILED_to_EXPIRED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(3);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Failed -> Stopped (SWS_PHM_00229)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Ok                                 Status kOK
///     2     Local Supervision 0: Report status Failed                             Status kFailed
///     3     Local Supervision 0: Report status Expired                            Status kStopped
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00229_FAILED_to_STOPPED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(3);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Stopped via evaluate (SWS_PHM_00231)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 10ms)           Status kExpired
///     2     Lapse 50ms (timestamp 60ms)                                           Status kExpired
///     3     Lapse 50ms (timestamp 110ms)                                          Status kStopped
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00231_EXPIRED_to_STOPPED_via_evaluate)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp())
        .Times(1)
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock += 50 * 1000 * 1000;

    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    timers::mockReturnValueGetMonotonicSystemClock += 50 * 1000 * 1000;
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->evaluate(110 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Stopped via update (SWS_PHM_00231)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 1: Report status Expired 50ms lapsed                Status kExpired
///     3     Local Supervision 2: Report status Expired 50ms lapsed                Status kStopped
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00231_EXPIRED_to_STOPPED_via_update)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock += 50 * 1000 * 1000;

    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock));

    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    timers::mockReturnValueGetMonotonicSystemClock += 50 * 1000 * 1000;

    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock));

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision2);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Ok**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 1&2: Report status OK                               Status kExpired
///     3     Local Supervision 0: Report status Deactivated (all other OK)         Status kOK
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, EXPIRED_to_OK)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::logicalSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(4);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK))
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->updateData(localSupervision2);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Ok in case the expiration timer would have expired at the syncTimestamp**
/// This test case shall ensure that the timestamp from local supervision update is used for debouncing
/// while processing events from the history buffer.
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired (timestamp 1ms)
///     2     Evaluation with sync timestamp 1ms                                    Status kExpired
///     3     Local Supervision 1: Report status OK (timestamp 98ms)
///     4     Local Supervision 0: Report status OK (timestamp 99ms)
///     5     Evaluation with sync timestamp 110ms                                  Status kOK
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, EXPIRED_to_OK_before_syncTimestamp)
{
    // Sync timestamp is past the 100ms debouncing time
    timers::mockReturnValueGetMonotonicSystemClock = 110 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(1 * 1000 * 1000));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::logicalSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp())
        .Times(3)
        .WillOnce(Return(1 * 1000 * 1000))    // local 0 update EXPIRED
        .WillOnce(Return(98 * 1000 * 1000))   // local 1 update OK
        .WillOnce(Return(99 * 1000 * 1000));  // local 0 update OK

    // 1 & 2
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(1 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3 & 4 & 5
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK))
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Expired -> Failed (SWS_PHM_00234)**
///
/// ========= ===================================================================== ========================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                            Status kExpired
///     2     Local Supervision 1: Report status Failed      (0: Expired, 2: Ok)    Status kExpired
///     3     Local Supervision 0: Report status Deactivated (1: Failed, 2: Ok)     Status kFailed
/// ========= ===================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00234_EXPIRED_to_FAILED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::logicalSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(3);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Ok (SWS_PHM_00235)**
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///   Setup   Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                             Status kStopped
///     2     Local Supervision 2: Report status Ok                                  Status kStopped
///     3     Local Supervision 1: Report status Expired     (0: Expired, 2: Ok)     Status kStopped
///     4     Local Supervision 0: Report status Deactivated (1: Expired, 2: Ok)     Status kStopped
///     5     Local Supervision 1: Report status Deactivated (0: Deactivated, 2: Ok) Status kOk
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00235_STOPPED_to_OK)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::logicalSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(5);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    globalSupervision0_p->updateData(localSupervision2);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 4
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));

    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 5
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Stopped -> Failed (SWS_PHM_00236)**
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///   Setup   Setup Function Group State 10 (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                             Status kStopped
///     2     Local Supervision 1: Report status Failed                              Status kStopped
///     3     Local Supervision 2: Report status OK                                  Status kStopped
///     4     Local Supervision 0: Report status Deactivated (1: Failed, 2: Ok)      Status kFailed
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00236_STOPPED_to_FAILED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::logicalSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(4);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    globalSupervision0_p->updateData(localSupervision1);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    globalSupervision0_p->updateData(localSupervision2);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);

    // 4
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus())
        .WillOnce(Return(ara::phm::LocalSupervisionStatus::kDeactivated));

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> Failed (SWS_PHM_00237)**
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///     1     Construct and check initial status                                     Status kDeactivated
///     2     Local Supervision 0: Report status Failed                              Status kFailed
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00237_DEACTIVATED_to_FAILED)
{
    // 1
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::logicalSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(1);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kFailed);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> Expired (SWS_PHM_00238)**
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Construct and check initial status                                     Status kDeactivated
///     2     Local Supervision 0: Report status Expired                             Status kExpired
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00238_DEACTIVATED_to_EXPIRED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(1);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transition from Deactivated -> STOPPED (SWS_PHM_00239)**
///
/// ========= ====================================================================== ========================
/// Test Step         Description                                                    Expected Result
/// ========= ====================================================================== ========================
///   Setup   Setup Function Group State 10 (0ms debouncing)
///     1     Construct and check initial status                                     Status kDeactivated
///     2     Local Supervision 0: Report status Expired                             Status kStopped
/// ========= ====================================================================== ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, ReqBasedTest_SWS_PHM_00239_DEACTIVATED_to_STOPPED)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(1);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Transitions to Stopped due to invalid clock**
///
/// ========= ======================================================================= ========================
/// Test Step         Description                                                     Expected Result
/// ========= ======================================================================= ========================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Local Supervision 0: Report status Expired                              Status kExpired
///     2     Force clock error                                                       Status kStopped
/// ========= ======================================================================= ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, Transition_to_STOPPED_ClockError)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(1);

    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    timers::mockReturnValueGetMonotonicSystemClock = 0;  // Force Clock Error
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Default debouncing for unknown Function Group State**
///
/// ========= ======================================================================= ========================
/// Test Step         Description                                                     Expected Result
/// ========= ======================================================================= ========================
///   Setup   Setup Unknown Function Group State 123                                  (0ms debouncing)
///     1     Local Supervision 0: Report status Expired                              Status kStopped
/// ========= ======================================================================= ========================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, Default_Debouncing_Unknown_FunctionGroupState)
{
    timers::mockReturnValueGetMonotonicSystemClock = 10 * 1000 * 1000;

    const int unknownFGState = 123;
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(unknownFGState));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp())
        .WillOnce(Return(timers::mockReturnValueGetMonotonicSystemClock - 1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(1);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

class GlobalCorruptData : public supervision::Global
{
public:
    GlobalCorruptData(const supervision::GlobalSupervisionCfg& f_globalCfg_r) : Global(f_globalCfg_r)
    {
    }

    void forceStatus(uint32_t f_state)
    {
        globalStatus = static_cast<ara::phm::GlobalSupervisionStatus>(f_state);
    }
};

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of globalStatus (Default Switch case)**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///     1     Construct and check initial status                 Status kDeactivated
///     2     Force data corruption of globalStatus              Status Stopped
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, Verify_Data_Corruption)
{
    ara::core::Vector<int16_t> refFunctionGroupStateIds{10, 42};
    ara::core::Vector<timers::NanoSecondType> tolerances{0, 100 * 1000 * 1000};
    supervision::GlobalSupervisionCfg globalSupervisionConfig(refFunctionGroupStateIds, tolerances);
    globalSupervisionConfig.cfgName_p = "Global Supervision 1";

    // 1
    GlobalCorruptData corruptedGlobalSupervision(globalSupervisionConfig);
    corruptedGlobalSupervision.registerLocalSupervision(localSupervision0);
    corruptedGlobalSupervision.registerRecoveryNotification(recoveryNotification0);

    ASSERT_EQ(corruptedGlobalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kDeactivated);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::aliveSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).Times(1);

    corruptedGlobalSupervision.forceStatus(42);  // Force Data Corruption
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(1);
    logCheck.capture();
    corruptedGlobalSupervision.updateData(localSupervision0);
    corruptedGlobalSupervision.evaluate(100 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "STOPPED"}});

    ASSERT_EQ(corruptedGlobalSupervision.getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision evaluates multiple local supervision events
/// correctly within the same evaluate() call**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     local supervision 0: Report status expired          Status Expired
///     2     local supervision 1: Report status failed           Status Expired
///     3     local supervision 0: Report status ok               Status Failed
///     4     local supervision 1: Report status ok               Status OK
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_MultipleLocalSupervisionUpdates)
{
    // Setup
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp())
        .WillOnce(Return(1))
        .WillOnce(Return(2))
        .WillOnce(Return(3))
        .WillOnce(Return(4));

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    globalSupervision0_p->updateData(localSupervision0);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    globalSupervision0_p->updateData(localSupervision1);

    // 3
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    globalSupervision0_p->updateData(localSupervision0);

    // 4
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    globalSupervision0_p->updateData(localSupervision1);

    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    // EXPIRED -> EXPIRED -> FAILED -> OK
    logCheck.expectLogs(__LINE__, {{"EXPIRED"}, {"FAILED"}, {"OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reorders local supervision updates
/// according to their timestamp**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///     1     local supervision 0: Report status Ok
///           (timestamp 100ns)
///     2     local supervision 0: Report status Failed
///           (timestamp 99ns)                                    Status OK
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_MultipleLocalSupervisionUpdates_AccordingToTimestampOrder)
{
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(100));

    globalSupervision0_p->updateData(localSupervision0);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kFailed));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(99));
    globalSupervision0_p->updateData(localSupervision0);

    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"FAILED"}, {"OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision updates expiration tolerance on FG
/// state changes according to the timestamp order or events**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///           (timestamp 1ns)
///     1     local supervision 0: Report status Expired          Status Expired
///           (timestamp 2ns)
///     2     local supervision 0: Report status OK
///           (timestamp 3ns                                      Status OK
///     3     Setup Function Group State 10 (no debouncing)
///           (timestamp 4ns)
///     4     local supervision 0: Report status Expired
///           (timestamp 5ns)                                     Status Stopped
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_UpdatedExpirationTolerance)
{
    int timestamp = 0;

    // Setup
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(localSupervision0);

    // 2
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(localSupervision0);

    // 3
    // FG state has expiration tolerance of 0
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    // 4
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(localSupervision0);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);

    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"EXPIRED"}, {"OK"}, {"STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reevaluates the current expiration
/// time if in state Expired whenever the expiration timeout changes due to FG state change.
/// Moves to stopped if timeout expired according to new expiration timeout.**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///           (timestamp 1ns)
///     1     local supervision 0: Report status Expired          Status Expired
///           (timestamp 2ns)
///     2     Setup Function Group State 10 (no debouncing)       Status Stopped
///           (timestamp 3ns)
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_ReevaluateExpirationTime_TimeExpired)
{
    int timestamp = 0;

    // Setup
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    // FG state has expiration tolerance of 0
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(10));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(++timestamp));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"STOPPED"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Global Supervision reevaluates the current expiration
/// time if in state Expired whenever the expiration timeout changes due to FG state change.
/// Does not move to Stopped if timeout not expired according to new expiration timeout.**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///           (timestamp 1ms)
///     1     local supervision 0: Report status Expired          Status Expired
///           (timestamp 2ms)
///     2     Setup Function Group State 99 (50ms debouncing)     Status Expired
///           (timestamp 51ms)
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_ReevaluateExpirationTime_TimeNotExpired)
{
    // Setup
    constexpr static std::uint64_t nsPerMs = 1000000;
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(1 * nsPerMs));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));

    // 1
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillOnce(Return(ara::phm::LocalSupervisionStatus::kExpired));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillOnce(Return(2 * nsPerMs));
    globalSupervision0_p->updateData(localSupervision0);
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);

    // 2
    // FG state 99 has expiration tolerance of 50ms
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(99));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(51 * nsPerMs));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kExpired);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED in case of data loss
/// that is caused by a local supervision update**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///   Setup   Setup Function Group State 42 (100ms debouncing)
///     1     Report as many local supervision updates
///           (State OK) to cause a buffer overflow                Status Stopped
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_InCaseOfDataLoss_CausedByLocalSupervisionUpdate)
{
    // Setup
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillOnce(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillOnce(Return(1));
    globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillRepeatedly(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillRepeatedly(Return(2));

    // 1
    // cause history buffer overflow (note the FGstate event which is already in the buffer)
    for (std::uint16_t i = 0; i < globalBufferSize; i++)
    {
        globalSupervision0_p->updateData(localSupervision0);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "history buffer overflow"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED in case of data loss
/// that is caused by a FG state change**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///     1     Report as many FG State updates to cause a buffer
///           overflow                                            Status Stopped
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_InCaseOfDataLoss_CausedByFGStateChange)
{
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillRepeatedly(Return(42));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillRepeatedly(Return(1));

    // 1
    // cause history buffer overflow
    for (std::uint16_t i = 0; i < globalBufferSize + 1; i++)
    {
        globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "history buffer overflow"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED in case of data loss
/// that is caused by an unknown FG state change**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///     1     Report as many unknown FG State updates to cause
///           a buffer overflow                                   Status Stopped
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_InCaseOfDataLoss_CausedByUnknownFGStateChange)
{
    const int unknownFGState = 123;
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getFunctionGroupState()).WillRepeatedly(Return(unknownFGState));
    EXPECT_CALL(*ifexm::s_mockProcessState_p, getTimestamp()).WillRepeatedly(Return(1));

    // 1
    // cause history buffer overflow
    for (std::uint16_t i = 0; i < globalBufferSize + 1; i++)
    {
        globalSupervision0_p->updateData(*ifexm::s_mockProcessState_p);
    }

    EXPECT_CALL(*recovery::s_mockNotification_p, send(_)).Times(2);
    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "history buffer overflow"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision does not experience data loss if the history
///   buffer is completely full (but not overflown)**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///     1     Report exactly as many local supervision updates
///           as is configured for history buffer size              No data loss
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_InCaseOfNoDataLoss)
{
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillRepeatedly(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillRepeatedly(Return(1));

    // 1
    for (std::uint16_t i = 0; i < globalBufferSize; i++)
    {
        globalSupervision0_p->updateData(localSupervision0);
    }

    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"OK"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kOK);
}

/// @page GlobalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Global Supervision switches to STOPPED state in case of data corruption**
///
/// ========= ================================================== ===================
/// Test Step Description                                        Expected Result
/// ========= ================================================== ===================
///    Setup  Set internal global status to a invalid status
///     1     Report any local supervision update                 Switch to STOPPED,
///                                                               Default
///                                                               supervision type
///                                                               type is using in
///                                                               recovery
///                                                               notification
/// ========= ================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Global_UT, GlobalSupervisionEvaluation_SwitchToStopped_InCaseOfDataCorruption)
{
    // Setup
    globalSupervision0_p->globalStatus = static_cast<ara::phm::GlobalSupervisionStatus>(99);
    EXPECT_CALL(*supervision::s_mockLocal_p, getSupervisionType())
        .WillRepeatedly(Return(supervision::ICheckpointSupervision::EType::deadlineSupervision));
    EXPECT_CALL(*supervision::s_mockLocal_p, getStatus()).WillRepeatedly(Return(ara::phm::LocalSupervisionStatus::kOK));
    EXPECT_CALL(*supervision::s_mockLocal_p, getTimestamp()).WillRepeatedly(Return(1));

    globalSupervision0_p->updateData(localSupervision0);

    // 1
    EXPECT_CALL(*recovery::s_mockNotification_p, send(_))
        .Times(2)
        .WillRepeatedly(::testing::Invoke([](const auto errorInfo) {
            ASSERT_EQ(errorInfo.failedSupervisionType,
                      static_cast<int>(supervision::ICheckpointSupervision::EType::aliveSupervision));
        }));
    logCheck.capture();
    globalSupervision0_p->evaluate(timers::mockReturnValueGetMonotonicSystemClock);
    logCheck.expectLogs(__LINE__, {{"STOPPED", "data corruption"}});

    ASSERT_EQ(globalSupervision0_p->getStatus(), ara::phm::GlobalSupervisionStatus::kStopped);
}

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    int testResult = RUN_ALL_TESTS();

    delete supervision::s_mockLocal_p;
    delete recovery::s_mockNotification_p;
    delete recovery::supervision::skeleton::s_mockRecoveryActionSkeleton_p;
    delete ara::phm::s_mockRecoveryActionInstance_p;
    delete ara::phm::s_mockRecoveryActionImpl_p;
    delete ifexm::s_mockProcessState_p;

    return testResult;
}
