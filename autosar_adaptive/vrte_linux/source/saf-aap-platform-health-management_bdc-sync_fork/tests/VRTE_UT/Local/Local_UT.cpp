//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#define private protected
#include "bosch/vrte/saf/supervision/Local.hpp"
#undef private

#include "MockAlive.hpp"
#include "MockDeadline.hpp"
#include "MockLogical.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of class Local
///
/// @page LocalUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Local_UT
///     :id: TS_CLASS_SUPERVISION-LOCAL
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT,
///         SWS_PHM_00202,
///         SWS_PHM_01136
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Local Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a qualification test level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for Local class.
///
///     **Test cases**
///
///     .. doxygenpage:: LocalUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class Local_UT : public ::testing::Test
{
public:
    Local_UT()
    {
    }
    void SetUp()
    {
        localSupervisionConfig.cfgName_p = "localSupervision0";
        localSupervisionConfig.checkpointEventBufferSize = 50;
        resetLocalSupervision();
    }
    void TearDown()
    {
    }
    ~Local_UT()
    {
    }

    void resetLocalSupervision(void)
    {
        localSupervision_p = std::make_unique<supervision::Local>(localSupervisionConfig);
        localSupervision_p->registerCheckpointSupervision(alive1);
        localSupervision_p->registerCheckpointSupervision(alive2);
        localSupervision_p->registerCheckpointSupervision(deadline);
        localSupervision_p->registerCheckpointSupervision(logical);
    }

    template <typename SupervisionType>
    void expectCheckpointSupervisionUpdate(supervision::Local& f_local_r, SupervisionType& f_supervision_r,
                                           supervision::ICheckpointSupervision::EStatus f_status,
                                           timers::NanoSecondType f_timestampNanoSec)
    {
        EXPECT_CALL(f_supervision_r, getStatus()).Times(1).WillOnce(Return(f_status));
        EXPECT_CALL(f_supervision_r, getTimestamp()).Times(1).WillOnce(Return(f_timestampNanoSec));
        f_local_r.updateData(f_supervision_r);
    }

    supervision::MockAlive alive1;
    supervision::MockAlive alive2;
    supervision::MockDeadline deadline;
    supervision::MockLogical logical;

    supervision::LocalSupervisionCfg localSupervisionConfig;
    std::unique_ptr<supervision::Local> localSupervision_p;
    test::LogCheck logCheck;
};

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test LocalSupervisionStatus enum values and type matches requirement definition**
///
/// ========= ===================================================================== =================================
/// Test Step         Description                                                   Expected Result
/// ========= ===================================================================== =================================
///     1     Check local supervision status enum type                              ara::phm::LocalSupervisionStatus
///     2     Check local supervision status enum underlying type                   std::uint32_t
///     3     Check local supervision status values                                 4 enum values, integers 0-4
///                                                                                 (excluding integer 3)
/// ========= ===================================================================== =================================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_01136_SupervisionStatusValues)
{
    // 1
    const auto status = localSupervision_p->getStatus();
    const bool hasCorrectType = std::is_same<decltype(status), const ara::phm::LocalSupervisionStatus>();
    ASSERT_TRUE(hasCorrectType);

    // 2
    constexpr bool hasCorrectUnderlyingType =
        std::is_same<std::underlying_type_t<ara::phm::LocalSupervisionStatus>, std::uint32_t>();
    ASSERT_TRUE(hasCorrectUnderlyingType);

    // 3
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::LocalSupervisionStatus::kOK) == 0);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::LocalSupervisionStatus::kFailed) == 1);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::LocalSupervisionStatus::kExpired) == 2);
    ASSERT_TRUE(static_cast<std::int32_t>(ara::phm::LocalSupervisionStatus::kDeactivated) == 4);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Deactivated -> Ok) via Checkpoint Supervisions**
///
/// ========= ============================================================ ================= ==============
/// Test Step Description                                                  getStatus()       getTimestamp()
/// ========= ============================================================ ================= ==============
///   Setup   Initialize local supervision for each step                   kDeactivated
///     1     Report attached Alive Supervision with status Ok (active)    kOK               event:1ms
///     2     Report attached Deadline Supervision with status Ok (active) kOK               event:3ms
///     3     Report attached Logical Supervision with status Ok (active)  kOK               event:5ms
/// ========= ============================================================ ================= ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00214_Deactivated_to_Ok)
{
    // 1
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 2
    resetLocalSupervision();
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (3 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(4 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (3 * 1000 * 1000));

    // 3
    resetLocalSupervision();
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (5 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (5 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify local supervision state transition (Deactivated -> Ok) for time sorted events**
///
/// ========= ========================================================================= ==================
/// Test Step Description                                                               status,timestamp
/// ========= ========================================================================= ==================
///  Setup    | Local supervision is configured with alive1, alive2, deadline, logical.
///           | Function group 1: alive1, deadline
///           | Function group 2: alive2, logical
///     1     | Initial state (both function groups are deactivated)                    kDeactivated
///     2     | Activate Function Group 1 (alive1 and deadline)                         kOk,
///           |                                                                         event:6ms
///     3     | Report alive1 (failed) and deadline (expired)                           kFailed, kExpired,
///           |                                                                         event:9ms
///     4     | Deactivate Function Group 1 and activate Function Group 2               kDeactivated, kOk,
///           |                                                                         event:12ms
///     5     | Report alive2 (failed) and logical (expired)                            kFailed, kExpired,
///           |                                                                         event:15ms
///     6     | Deactivate Function Group 2 and activate Function Group 1               kDeactivated, kOk,
///           |                                                                         event:18ms
/// ========= ========================================================================= ==================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00214_Deactivated_to_Ok_TimeSortedEvents)
{
    // 1
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (6 * 1000 * 1000));

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::expired, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (8 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__,
                        {{"WARNING", "FAILED", "Alive Supervision"}, {"WARNING", "EXPIRED", "Deadline Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (9 * 1000 * 1000));

    // 4
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (12 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (12 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (12 * 1000 * 1000));

    // 5
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::expired, (15 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::failed, (14 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(16 * 1000 * 1000);
    logCheck.expectLogs(__LINE__,
                        {{"WARNING", "FAILED", "Alive Supervision"}, {"WARNING", "EXPIRED", "Logical Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (15 * 1000 * 1000));

    // 6
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (17 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (18 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (17 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (18 * 1000 * 1000));

    logCheck.capture();
    localSupervision_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (18 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Ok -> Deactivated) via Checkpoint Supervisions**
///
/// ========= ============================================================ ================= ==============
/// Test Step Description                                                  getStatus()       getTimestamp()
/// ========= ============================================================ ================= ==============
///     1     Activate Local Supervision                                   kOK               event:1ms
///     2     Keep 1 Checkpoint Supervision active deactivate all other    KOk               event:1ms
///     3     Deactivate all contribution Alive, Deadline, Logical         kDeactivate       event:8ms
/// ========= ============================================================ ================= ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00204_SWS_PHM_00211_Ok_to_Deactivated)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (5 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (8 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (10 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (8 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Failed -> Deactivated) via Checkpoint Supervisions**
///
/// ========= ============================================================ ================= ==============
/// Test Step Description                                                  getStatus()       getTimestamp()
/// ========= ============================================================ ================= ==============
///     1     Activate Local Supervision and trigger transition to Failed  kFailed           event:1ms
///     2     Keep 1 Checkpoint Supervision failed deactivate all other    kFailed           event:1ms
///     3     Deactivate all contribution Alive, Deadline, Logical         kDeactivate       event:8ms
/// ========= ============================================================ ================= ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00204_SWS_PHM_00212_Failed_to_Deactivated)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED, due to failed Alive Supervision."}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (5 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (8 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (10 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (8 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Expired -> Deactivated) via Checkpoint Supervisions**
///
/// ========= ============================================================ ================= ==============
/// Test Step Description                                                  getStatus()       getTimestamp()
/// ========= ============================================================ ================= ==============
///     1     Activate Local Supervision and trigger transition to Expired kExpired          event:1ms
///     2     Keep 1 Checkpoint Supervision expired deactivate all other   kExpired          event:1ms
///     3     Deactivate all contribution Alive, Deadline, Logical         kDeactivate       event:8ms
/// ========= ============================================================ ================= ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00204_SWS_PHM_00215_Expired_to_Deactivated)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::expired, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::expired, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (5 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (8 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (10 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (8 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local status transition from OK -> Expired**
///
/// ========= ============================================================= =============== ====================
/// Test Step Description                                                   getStatus,      getSupervisionType()
///                                                                         getTimestamp
/// ========= ============================================================= =============== ====================
///   Setup   Initialize and activate local supervision for each step       kOK,
///                                                                         event:1ms
///     1     Report alive (expired), deadline (ok),      logical (ok)      kExpired,       Alive
///                                                                         event:3ms
///     2     Report alive (ok),      deadline (expired), logical (ok)      kExpired,       Deadline
///                                                                         event:7ms,10ms
///     3     Report alive (ok),      deadline (ok),      logical (expired) kExpired,       Logical
///                                                                         event:13ms,17ms
/// ========= ============================================================= =============== ====================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00206_Ok_to_Expired)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::expired, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (5 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getSupervisionType(), supervision::ICheckpointSupervision::EType::aliveSupervision);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (3 * 1000 * 1000));

    // 2
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (7 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(8 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (7 * 1000 * 1000));

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::expired, (10 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (11 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Deadline Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getSupervisionType(),
              supervision::ICheckpointSupervision::EType::deadlineSupervision);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (10 * 1000 * 1000));

    // 3
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (13 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(14 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (13 * 1000 * 1000));

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (15 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (16 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::expired, (17 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(18 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Logical Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getSupervisionType(), supervision::ICheckpointSupervision::EType::logicalSupervision);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (17 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local status transition from OK -> Failed**
///
/// ========= ================================================================ =========== ==============
/// Test Step Description                                                      getStatus() getTimestamp()
/// ========= ================================================================ =========== ==============
///   Setup   Initialize and activate local supervision for each step          kOK         event:1ms
///     1     Report alive1 (failed), alive2 (ok), deadline (ok), logical (ok) kFailed     event:3ms
/// ========= ================================================================ =========== ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00207_Ok_Failed)
{
    // Setup
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (5 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (3 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local status transition from Failed -> Failed**
///
/// ========= ================================================================ =========== ==============
/// Test Step Description                                                      getStatus() getTimestamp()
/// ========= ================================================================ =========== ==============
///     1     Report alive1 (failed), alive2 (ok), deadline (ok), logical (ok) kFailed     event:1ms
///     2     Again report alive1 (failed)                                     kFailed     event:1ms
/// ========= ================================================================ =========== ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, Verify_transition_Failed_to_Failed)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (1 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (2 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (4 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(5 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local transition from Failed -> OK**
///
/// ========= ===================================================================== =========== ==============
/// Test Step Description                                                           getStatus() getTimestamp()
/// ========= ===================================================================== =========== ==============
///     1     Report alive1 (ok),     alive2 (failed), deadline (ok), logical (ok)  kFailed     event:2ms
///     2     Report alive1 (failed)                                                kFailed     event:2ms
///     3     Report alive1 (ok),     alive2 (failed)                               kFailed     event:2ms
///     4     Report alive2 (ok) - No failing alive supervision left                kOK         event:10ms
/// ========= ===================================================================== =========== ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00209_Failed_to_Ok)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::failed, (2 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (4 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(5 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (2 * 1000 * 1000));

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (2 * 1000 * 1000));

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (8 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(9 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (2 * 1000 * 1000));

    // 4
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (10 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (10 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local transition from Failed -> Expired**
///
/// ========= =========================================================================== =========== ===============
/// Test Step Description                                                                 getStatus() getTimestamp()
/// ========= =========================================================================== =========== ===============
///   Setup   For all trigger kFailed via alive1 (failed)                                 kFailed     event:1ms
///     1     Report alive1 (ok), alive2 (expired), deadline (ok),      logical (ok)      kExpired    event:4ms
///     2     Report alive1 (ok), alive2 (ok),      deadline (expired), logical (ok)      kExpired    event:8ms,12ms
///     3     Report alive1 (ok), alive2 (expired), deadline (ok),      logical (expired) kExpired    event:15ms,20ms
/// ========= =========================================================================== =========== ===============
///
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00210_Failed_to_Expired)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (1 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::expired, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (5 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (4 * 1000 * 1000));

    // 2
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (8 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(9 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (8 * 1000 * 1000));

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (10 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (11 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::expired, (12 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (13 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(14 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED", "Deadline Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (12 * 1000 * 1000));

    // 3
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (15 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(16 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (15 * 1000 * 1000));

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (17 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (18 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (19 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::expired, (20 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(21 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}, {"WARNING", "EXPIRED", "Logical Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (20 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify local supervision during data loss events**
///
/// ========= ==================================================== ====================== ===============
/// Test Step Description                                           getStatus()           getTimestamp()
/// ========= ==================================================== ====================== ===============
///     1     Report alive1 51 times to local supervision           kExpired (DLT log)    data_loss:51ms
///     2     Report alive1 51 times to local supervision           kExpired (no DLT log) data_loss:110ms
/// ========= ==================================================== ====================== ===============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, VerifyDataLoss)
{
    // 1
    for (auto cycle{0U}; cycle < 51; cycle++)
    {
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                                  supervision::ICheckpointSupervision::EStatus::failed,
                                                                  ((1 + cycle) * 1000 * 1000));
    }

    logCheck.capture();
    localSupervision_p->evaluate(55 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data loss"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (51 * 1000 * 1000));

    // 2
    for (auto cycle{0U}; cycle < 51; cycle++)
    {
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                                  supervision::ICheckpointSupervision::EStatus::failed,
                                                                  ((60 + cycle) * 1000 * 1000));
    }

    logCheck.capture();
    localSupervision_p->evaluate(115 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (110 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Construction of checkpoint supervision**
///
/// ========= ========================================= ============= ================
/// Test Step Description                               getStatus()   getTimestamp()
/// ========= ========================================= ============= ================
///     1     Construct local supervision               kDeactivated  construction:0ms
/// ========= ========================================= ============= ================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, Test_construction)
{
    // 1
    supervision::LocalSupervisionCfg localSupervisionConfig;
    localSupervisionConfig.cfgName_p = "localSupervision0";
    supervision::Local localSupervision0(localSupervisionConfig);

    EXPECT_STREQ(localSupervision0.getConfigName(), "localSupervision0");
    ASSERT_EQ(localSupervision0.getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(localSupervision_p->getTimestamp(), 0);
}

class LocalCorruptData : public supervision::Local
{
public:
    LocalCorruptData(const supervision::LocalSupervisionCfg& f_localCfg_r) : Local(f_localCfg_r)
    {
    }

    void forceStatus(uint32_t f_state)
    {
        localStatus = static_cast<ara::phm::LocalSupervisionStatus>(f_state);
    }
};

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data corruption of localStatus (Default Switch case)**
///
/// ========= ======================================= ============= ==============
/// Test Step Description                             getStatus()   getTimestamp()
/// ========= ======================================= ============= ==============
///     1     Activate Local Supervision              Ok            event:1ms
///     2     Force data corruption of localStatus    Expired       data_loss:12ms
/// ========= ======================================= ============= ==============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, Verify_Data_Corruption)
{
    LocalCorruptData corruptedLocalSupervision(localSupervisionConfig);
    corruptedLocalSupervision.registerCheckpointSupervision(alive1);

    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        corruptedLocalSupervision, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    logCheck.capture();
    corruptedLocalSupervision.evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "OK"}});

    ASSERT_EQ(corruptedLocalSupervision.getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(corruptedLocalSupervision.getTimestamp(), (1 * 1000 * 1000));

    // 2
    corruptedLocalSupervision.forceStatus(42);  // Force Data Corruption
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        corruptedLocalSupervision, alive1, supervision::ICheckpointSupervision::EStatus::ok, (10 * 1000 * 1000));
    logCheck.capture();
    corruptedLocalSupervision.evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data corruption"}});

    ASSERT_EQ(corruptedLocalSupervision.getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(corruptedLocalSupervision.getTimestamp(), (12 * 1000 * 1000));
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

    return testResult;
}
