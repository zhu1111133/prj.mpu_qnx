//===============================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------
// Copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================

#define private protected
#include "bosch/vrte/saf/supervision/Local.hpp"
#undef private

#include "MockAlive.hpp"
#include "MockDeadline.hpp"
#include "MockGlobal.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockLogical.hpp"
#include "MockOsClock.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"
#include "bosch/vrte/saf/test/LogCheck.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace bosch::vrte::saf;
using ::testing::_;
using ::testing::Eq;
using ::testing::Exactly;
using ::testing::Matcher;
using ::testing::Return;

namespace tests
{
namespace unittests
{

// clang-format off
/// @brief Unit Test of class Local
///
/// @page LocalUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Local_UT
///     :id: TS_UT_SUPERVISION-LOCAL
///     :status: accepted
///     :tests:
///         SC_BOSCH_VRTE_SAF_SUPERVISION,
///         DD_DATA_LOSS_EVENT,
///         SWS_PHM_00202,
///         SWS_PHM_01136
///     :tags:
///         test_equi_class,
///         test_boundary,
///         test_req_based,
///         test_interface,
///         test_SWS_PHM_00204,
///         test_SWS_PHM_00206,
///         test_SWS_PHM_00207,
///         test_SWS_PHM_00209,
///         test_SWS_PHM_00210,
///         test_SWS_PHM_00211,
///         test_SWS_PHM_00212,
///         test_SWS_PHM_00214,
///         test_SWS_PHM_00215,
///         test_SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030
///
///     **Test Scope**
///
///         Verify the functional behavior (health monitoring requirements) of Local Supervision on a class level.
///         The Unit Test cannot assure that the health monitoring requirements are fully functional
///         (target, real time measurements), this needs to be done on a qualification test level.
///
///     **Test Design**
///
///         Google test with mocked interfaces for Alive, Deadline, Logical and Global supervision.
///
///         The Local Supervision is configured with the following struct: :cpp:class:`bosch::vrte::saf::supervision::LocalSupervisionCfg`.
///         Additionally, different Elementary Supervisions can be registered to the Local Supervision using: 
///         :cpp:func:`bosch::vrte::saf::supervision::Local::registerCheckpointSupervision`.
///
///         The configuration of Local Supervision consists of the following equivalence classes:
///
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         |Parameter            | Type         | Class                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | checkpointBufferSize| Valid        | [0 <= UINT16_MAX]                | | 0: `VerifyDataLoss_WithBoundaryBufferSizes`_                  |
///         |                     |              |                                  | | mid: `VerifyCheckpointBufferDataLoss_Deactivated_to_Expired`_ |
///         |                     |              |                                  | | UINT16_MAX: `VerifyDataLoss_WithBoundaryBufferSizes`_         |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | cfgName_p           | Valid        | [Any string]                     | `ConfigurationName_IsCorrectlyCopied`_                          |
///         |                     +--------------+----------------------------------+-----------------------------------------------------------------+
///         |                     | Invalid      | [nullptr]                        | Non-null value is ensured by tooling                            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | registered          | Valid        | [At least one of Alive,          | `ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`_                     |
///         | Elementary          |              | Deadline, Logical]               | Note: Alive, Deadline, Logical are treated in a generalized way,|
///         |                     |              |                                  | there is no way in testing further combinations.                |
///         | Supervisions        +--------------+----------------------------------+-----------------------------------------------------------------+
///         |                     | Invalid      | [No supervision registered]      | `VerifyLocal_WithoutElementarySupervisions`_                    |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///         The core logic of the Local supervision can be modeled as a state transition table.
///         The state transition table is based on the detailed design of the :ref:`Local Supervision state machine<supervision-state-machine-overview>`:
///
///         .. uml:: local-supervision-state-machine.puml
///
///         Each transition is covered by at least one test.
///
///         +-------------+------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         | State       | Input                              | Action                              | Target State |  TestCase                                                          |
///         +=============+====================================+=====================================+==============+====================================================================+
///         | Deactivated | None                               | None                                | Deactivated  | `VerifyNoop_InAllStates`_                                          |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | Data Loss                          | Notify Global,                      | Expired      | `VerifyCheckpointBufferDataLoss_Deactivated_to_Expired`_,          |
///         |             |                                    | timestamp=lastSyncTimestamp         |              | `VerifyDataLoss_FromDifferentLocalSupervisionStates`_              |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | Notify Global,                      | Ok           | `ReqBasedTest_SWS_PHM_00214_Deactivated_to_Ok`_                    |
///         |             |                                    | timestamp=1st OK timestamp          |              | `ReqBasedTest_SWS_PHM_00214_TimeSortedEvents`_                     |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | Notify Global,                      | Failed       | `ReqBasedTest_SWS_PHM_00210_Failed_to_Expired`_                    |
///         |             |                                    | timestamp=1st Failed timestamp      |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 Expired]                     | Notify Global,                      | Expired      | `ReqBasedTest_SWS_PHM_00204_SWS_PHM_00215_Expired_to_Deactivated`_ |
///         |             |                                    | timestamp=1st Expired timestamp     |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [All Deactivated]                  | None                                | Deactivated  | `Verify_Deactivated_to_Deactivated`_                               |
///         |             |                                    |                                     |              |                                                                    |
///         +-------------+------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         | Ok          | None                               | None                                | Ok           | `VerifyNoop_InAllStates`_                                          |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | Data Loss                          | Notify Global,                      | Expired      | `VerifyDataLoss_FromDifferentLocalSupervisionStates`_              |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | None                                | Ok           | `ReqBasedTest_SWS_PHM_00204_SWS_PHM_00211_Ok_to_Deactivated`_      |
///         |             |                                    |                                     |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | Notify Global,                      | Failed       | `ReqBasedTest_SWS_PHM_00207_Ok_Failed`_                            |
///         |             |                                    | timestamp=1st Failed timestamp      |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 Expired]                     | Notify Global,                      | Expired      | `ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`_                        |
///         |             |                                    | timestamp=1st Expired timestamp     |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [All Deactivated]                  | Notify Global,                      | Deactivated  | `ReqBasedTest_SWS_PHM_00204_SWS_PHM_00211_Ok_to_Deactivated`_      |
///         |             |                                    | timestamp=last Deactivated timestamp|              |                                                                    |
///         +-------------+------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         | Failed      | None                               | None                                | Failed       | `VerifyNoop_InAllStates`_                                          |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | Data Loss                          | Notify Global,                      | Expired      | `VerifyDataLoss_FromDifferentLocalSupervisionStates`_              |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 OK && 0 Failed && 0 Expired] | Notify Global,                      | Ok           | `ReqBasedTest_SWS_PHM_00209_Failed_to_Ok`_                         |
///         |             |                                    | timestamp=1st OK timestamp          |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 Failed && 0 Expired]         | None                                | Failed       | `Verify_transition_Failed_to_Failed`_                              |
///         |             |                                    |                                     |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [>= 1 Expired]                     | Notify Global,                      | Expired      | `ReqBasedTest_SWS_PHM_00210_Failed_to_Expired`_                    |
///         |             |                                    | timestamp=1st Expired timestamp     |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [All Deactivated]                  | Notify Global,                      | Deactivated  | `ReqBasedTest_SWS_PHM_00204_SWS_PHM_00212_Failed_to_Deactivated`_  |
///         |             |                                    | timestamp=last Deactivated timestamp|              |                                                                    |
///         +-------------+------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         | Expired     | None                               | None                                | Expired      | `VerifyNoop_InAllStates`_                                          |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | Data Loss                          | Notify Global,                      | Expired      | `VerifyDataLoss_FromDifferentLocalSupervisionStates`_              |
///         |             |                                    | timestamp=lastSyncTimestamp         |              |                                                                    |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [any OK | any Failed | any Expired]| None                                | Expired      | `ReqBasedTest_SWS_PHM_00204_SWS_PHM_00215_Expired_to_Deactivated`_ |
///         |             +------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///         |             | [All Deactivated]                  | Notify Global,                      | Deactivated  | `ReqBasedTest_SWS_PHM_00204_SWS_PHM_00215_Expired_to_Deactivated`_ |
///         |             |                                    | timestamp=last Deactivated timestamp|              |                                                                    |
///         +-------------+------------------------------------+-------------------------------------+--------------+--------------------------------------------------------------------+
///
///     Equivalence classes for interface have been tested in the following test cases:
///
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | Interface                                                                                           | Equivalence Class                   | Test Case                                     |
///         +=====================================================================================================+=====================================+===============================================+
///         | `Local(bosch::vrte::saf::supervision::Local&&)`                                                     | Input:local[Any]                    | `VerifyDefaultMoveConstructor`_               |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | `Local(const bosch::vrte::saf::supervision::LocalSupervisionCfg)`                                   | Input:cfg=[Any]                     | `ConfigurationName_IsCorrectlyCopied`_        |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Local::~Local`                                            | No input or output                  | Implicitly called in every test,              |
///         |                                                                                                     |                                     | default destructor has no observable behavior |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Local::registerCheckpointSupervision()`                   | Input:supervision=[Any]             | Supervisions registered for every test, see   |
///         |                                                                                                     |                                     | `Local_UT::SetUp`                             |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | `bosch::vrte::saf::supervision::Local::updateData(const bosch::vrte::saf::supervision::Alive&)`     | Input:supervision=[Any]             | `ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`_   |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | `bosch::vrte::saf::supervision::Local::updateData(const bosch::vrte::saf::supervision::Deadline&)`  | Input:supervision=[Any]             | `ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`_   |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | `bosch::vrte::saf::supervision::Local::updateData(const bosch::vrte::saf::supervision::Logical&)`   | Input:supervision=[Any]             | `ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`_   |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Local::evaluate`                                          | Input:timestamp=[0...UINT64_MAX]    | `VerifyEvaluation_WithDifferentTimestamps`_   |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Local::getStatus`                                         | | Output:status=[kOk]               | `VerifyNoop_InAllStates`_                     |
///         |                                                                                                     | | Output:status=[kFailed]           |                                               |
///         |                                                                                                     | | Output:status=[kExpired]          |                                               |
///         |                                                                                                     | | Output:status=[kDeactivated]      |                                               |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Local::getSupervisionType`                                | | Output:type=[aliveSupervision]    | `ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`_   |
///         |                                                                                                     | | Output:type=[deadlineSupervision] |                                               |
///         |                                                                                                     | | Output:type=[logicalSupervision]  |                                               |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///         | :cpp:func:`bosch::vrte::saf::supervision::Local::getTimestamp`                                      | Output:timestamp=[0...UINT64_MAX]   | `VerifyNoop_InAllStates`_                     |
///         +-----------------------------------------------------------------------------------------------------+-------------------------------------+-----------------------------------------------+
///
///     **Test cases**
///
///     .. doxygenpage:: LocalUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

constexpr uint32_t execErrorMin{0U};
constexpr uint32_t execErrorMid1{100U};
constexpr uint32_t execErrorMid2{200U};
constexpr uint32_t execErrorMid3{300U};
constexpr uint32_t execErrorMax{UINT32_MAX};

class Local_UT : public ::testing::Test
{
public:
    Local_UT()
    {
    }
    void SetUp() override
    {
        localSupervisionConfig.cfgName_p = "localSupervision0";
        localSupervisionConfig.checkpointEventBufferSize = 50;
        resetLocalSupervision();
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockAlive_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockDeadline_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockICheckpointSupervision_p));
    }
    ~Local_UT()
    {
    }

    void resetLocalSupervision()
    {
        localSupervision_p = std::make_unique<supervision::Local>(localSupervisionConfig);
        attachSupervisions(*localSupervision_p);
    }

    void attachSupervisions(supervision::Local& f_local_p)
    {
        f_local_p.registerCheckpointSupervision(alive1);
        f_local_p.registerCheckpointSupervision(alive2);
        f_local_p.registerCheckpointSupervision(deadline);
        f_local_p.registerCheckpointSupervision(logical);
        f_local_p.attachObserver(global);
    }

    template <typename SupervisionType>
    void expectCheckpointSupervisionUpdate(supervision::Local& f_local_r, SupervisionType& f_supervision_r,
                                           supervision::ICheckpointSupervision::EStatus f_status,
                                           timers::NanoSecondType f_timestampNanoSec,
                                           ifexm::ProcessCfg::ProcessExecutionError f_execError = execErrorMid1)
    {
        EXPECT_CALL(f_supervision_r, getStatus()).Times(1).WillOnce(Return(f_status));
        EXPECT_CALL(f_supervision_r, getTimestamp()).Times(1).WillOnce(Return(f_timestampNanoSec));
        EXPECT_CALL(*supervision::s_mockICheckpointSupervision_p, getProcessExecutionError())
            .Times(1)
            .WillOnce(Return(f_execError));
        f_local_r.updateData(f_supervision_r);
    }

    struct GlobalNotification
    {
        ara::phm::LocalSupervisionStatus status;
        timers::NanoSecondType timestamp;
    };
    void expectGlobalNotification(ara::core::Vector<GlobalNotification> expectation)
    {
        ::testing::Sequence s;
        for (const auto& globalNotification : expectation)
        {
            EXPECT_CALL(global, updateData(::testing::SafeMatcherCast<const supervision::Local&>(_)))
                .InSequence(s)
                .WillOnce(::testing::Invoke([=](const supervision::Local& local) {
                    EXPECT_THAT(local.getStatus(), Eq(globalNotification.status));
                    EXPECT_THAT(local.getTimestamp(), Eq(globalNotification.timestamp));
                }));
        }
    }

    supervision::MockAlive alive1;
    supervision::MockAlive alive2;
    supervision::MockDeadline deadline;
    supervision::MockLogical logical;
    supervision::MockGlobal global;

    supervision::LocalSupervisionCfg localSupervisionConfig;
    std::unique_ptr<supervision::Local> localSupervision_p;
    test::LogCheck logCheck;
};

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test retrieval of LocalSupervision config name**
///
/// _`ConfigurationName_IsCorrectlyCopied`
///
/// ========= ===================================================================== ===================
/// Test Step         Description                                                   Expected value of
///                                                                                 getConfigName()
/// ========= ===================================================================== ===================
///     1     Retrieve local supervision config name (i.e. "")                      Empty string
///     2     Retrieve local supervision config name (i.e. "A")                     "A"
///     1     Retrieve local supervision config name (i.e. 1024 times "A")          1024 times "A"
/// ========= ===================================================================== ===================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ConfigurationName_IsCorrectlyCopied)
{
    supervision::LocalSupervisionCfg localSupervisionConfig;
    localSupervisionConfig.cfgName_p = "";
    const supervision::Local local1(localSupervisionConfig);
    ASSERT_THAT(local1.getConfigName(), ::testing::StrEq(""));

    localSupervisionConfig.cfgName_p = "A";
    const supervision::Local local2(localSupervisionConfig);
    ASSERT_THAT(local2.getConfigName(), ::testing::StrEq("A"));

    std::string longString(1024, 'A');
    localSupervisionConfig.cfgName_p = longString.c_str();
    const supervision::Local local3(localSupervisionConfig);
    ASSERT_THAT(local3.getConfigName(), ::testing::StrEq(longString.c_str()));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Construction of Local via defaulted move constructor**
///
/// _`VerifyDefaultMoveConstructor`
///
/// ========= ===================================================================== ==============================
/// Test Step         Description                                                   Expectation
/// ========= ===================================================================== ==============================
///     1     Construct a local supervision local1
///     2     Move local supervision local1 to status kOK
///     3     Construct another local supervision object local2 using the move
///           constructor with local1
///     4     Verify local2 has the same state as local1 did at the time of         | Successful equality check of
///           the move construction                                                 | - getConfigName()
///                                                                                 | - getTimestamp()
///                                                                                 | - getStatus()
///                                                                                 | - getSupervisionType()
///                                                                                 | for local2 and local1
/// ========= ===================================================================== ==============================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, VerifyDefaultMoveConstructor)
{
    // #1
    supervision::Local local1(localSupervisionConfig);
    attachSupervisions(local1);

    // #2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        local1, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (1 * 1000 * 1000)}});
    local1.evaluate(2 * 1000 * 1000);

    // #3
    ASSERT_THAT(local1.getConfigName(), ::testing::StrEq("localSupervision0"));
    ASSERT_THAT(local1.getTimestamp(), Eq(1 * 1000 * 1000));
    ASSERT_THAT(local1.getStatus(), Eq(ara::phm::LocalSupervisionStatus::kOK));
    ASSERT_THAT(local1.getSupervisionType(), Eq(supervision::ICheckpointSupervision::EType::aliveSupervision));
    supervision::Local local2(std::move(local1));

    // #4
    ASSERT_THAT(local2.getConfigName(), ::testing::StrEq("localSupervision0"));
    ASSERT_THAT(local2.getTimestamp(), Eq(1 * 1000 * 1000));
    ASSERT_THAT(local2.getStatus(), Eq(ara::phm::LocalSupervisionStatus::kOK));
    ASSERT_THAT(local2.getSupervisionType(), Eq(supervision::ICheckpointSupervision::EType::aliveSupervision));
}

class LocalEvaluationWithMinAndMaxTimestamp : public Local_UT,
                                              public ::testing::WithParamInterface<timers::NanoSecondType>
{
};

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify evaluate(timestamp) with different timestamp values**
///
/// _`VerifyEvaluation_WithDifferentTimestamps`
///
/// ========= ================================================================== ==================================
/// Test Step         Description                                                Expectation
/// ========= ================================================================== ==================================
///     1     Push Alive Supervision update with OK state to local supervision
///           with parameterized timestamp value
///     2     Evaluate local supervision using parameterized timestamp value     Notification to Global supervision
///           as syncTimestamp                                                   with parameterized timestamp,
///                                                                              local supervision status changes
///                                                                              to Ok
///            | Run 1: timestamp=0
///            | Run 2: timestamp=1
///            | Run 3: timestamp=UINT64_MAX
/// ========= ================================================================== ==================================
///
/// @endverbatim
/// @}
TEST_P(LocalEvaluationWithMinAndMaxTimestamp, VerifyEvaluation_WithDifferentTimestamps)
{
    // #1
    const timers::NanoSecondType timestamp = GetParam();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (timestamp));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (timestamp)}});

    // #2
    localSupervision_p->evaluate(timestamp);
    ASSERT_THAT(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_THAT(localSupervision_p->getTimestamp(), Eq(timestamp));
}

INSTANTIATE_TEST_CASE_P(EvaluateWithMinAndMaxTimestamp, LocalEvaluationWithMinAndMaxTimestamp,
                        ::testing::Values(0, 1, std::numeric_limits<timers::NanoSecondType>::max()),
                        [](const ::testing::TestParamInfo<LocalEvaluationWithMinAndMaxTimestamp::ParamType>& info) {
                            const std::string name =
                                "EvaluateTimestamp_" + std::to_string(static_cast<timers::NanoSecondType>(info.param));
                            return name;
                        });

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test LocalSupervisionStatus enum values and type matches requirement definition**
///
/// | _`ReqBasedTest_SWS_PHM_01136_SupervisionStatusValues`
/// | :need:`SWS_PHM_01136`
///
/// ========= ===================================================== =================================
/// Test Step Description                                           Expected Result
/// ========= ===================================================== =================================
///     1     Check local supervision status enum type              ara::phm::LocalSupervisionStatus
///     2     Check local supervision status enum underlying type   std::uint32_t
///     3     Check local supervision status values                 4 enum values, integers 0-4
///                                                                 (excluding integer 3)
/// ========= ===================================================== =================================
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
/// | _`ReqBasedTest_SWS_PHM_00214_Deactivated_to_Ok`
/// | :need:`SWS_PHM_00214`
///
/// ========= ============================================================ ================= =================
/// Test Step Description                                                  Expected value    Expected value
///                                                                        of getStatus()    of getTimestamp()
/// ========= ============================================================ ================= =================
///   Setup   Initialize local supervision for each step                   kDeactivated
///     1     Report attached Alive Supervision with status Ok (active)    kOK               event:1ms
///     2     Report attached Deadline Supervision with status Ok (active) kOK               event:3ms
///     3     Report attached Logical Supervision with status Ok (active)  kOK               event:5ms
/// ========= ============================================================ ================= =================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00214_Deactivated_to_Ok)
{
    // 1
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    // 2
    resetLocalSupervision();
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (3 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (3 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(4 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    // 3
    resetLocalSupervision();
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (5 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (5 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the storting by timestamp for elementary supervision updates**
///
/// | _`ReqBasedTest_SWS_PHM_00214_TimeSortedEvents`
/// | :need:`SWS_PHM_00214`
///
/// ========= ============================================================= =======================================
/// Test Step Description                                                   Expectation
/// ========= ============================================================= =======================================
///  Setup    | Local supervision is configured with
///           | alive1, alive2, deadline, logical.
///           | Function group 1: alive1, deadline
///           | Function group 2: alive2, logical
///     1     | Initial state (both function groups are deactivated)        Status is kDeactivated
///     2     | Activate Function Group 1 (alive1 and deadline)             Status is kOk
///     3     | Report deadline (expired) and alive1 (failed)               Events are sorted by timestamp,
///           | in reverse order (first event has later timestamp)          Status moves to kFailed first,
///           |                                                             then kExpired
///     4     | Deactivate Function Group 1 and activate Function Group 2,  Events are sorted by timestamp,
///           | Supervision updates reported unordered by timestamp         Status moves to kDeactivated, then kOk
///     5     | Report logical (expired) alive2 (failed)                    Events are sorted by timestamp,
///           | in reverse order (first event has later timestamp)          Status moves to kFailed first,
///           |                                                             then kExpired
///     6     | Deactivate Function Group 2 and activate Function Group 1   Events are sorted by timestamp,
///           | Supervision updates reported unordered by timestamp         Status moves to kDeactivated, then kOk
/// ========= ============================================================= =======================================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00214_TimeSortedEvents)
{
    // 1
    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (6 * 1000 * 1000)}});
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::expired, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (8 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (8 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kExpired, (9 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__,
                        {{"WARNING", "FAILED", "Alive Supervision"}, {"WARNING", "EXPIRED", "Deadline Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);

    // 4
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (12 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (12 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kDeactivated, (11 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kOK, (12 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(13 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    // 5
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::expired, (15 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::failed, (14 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (14 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kExpired, (15 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(16 * 1000 * 1000);
    logCheck.expectLogs(__LINE__,
                        {{"WARNING", "FAILED", "Alive Supervision"}, {"WARNING", "EXPIRED", "Logical Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);

    // 6
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (17 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (18 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (17 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (18 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kDeactivated, (17 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kOK, (18 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(19 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}, {"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Ok -> Deactivated) via Checkpoint Supervisions**
///
/// | _`ReqBasedTest_SWS_PHM_00204_SWS_PHM_00211_Ok_to_Deactivated`
/// | :need:`SWS_PHM_00204`
/// | :need:`SWS_PHM_00211`
///
/// ========= ============================================================ ================= =================
/// Test Step Description                                                  Expected value    Expected value
///                                                                        of getStatus()    of getTimestamp()
/// ========= ============================================================ ================= =================
///     1     Activate Local Supervision                                   kOK               event:1ms
///     2     Keep 1 Checkpoint Supervision active deactivate all other    KOk               event:1ms
///     3     Deactivate all contribution Alive, Deadline, Logical         kDeactivate       event:8ms
/// ========= ============================================================ ================= =================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00204_SWS_PHM_00211_Ok_to_Deactivated)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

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
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kDeactivated, (8 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (8 * 1000 * 1000));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision Deactivated -> Deactivated transition**
///
/// _`Verify_Deactivated_to_Deactivated`
///
/// ========= ============================================================ =====================
/// Test Step Description                                                  Expectation
/// ========= ============================================================ =====================
///     1     Report Alive Supervision deactivated                         status=kDeactivated
///     2     Evaluate Local Supervision                                   status=kDeactivated,
///                                                                        no notification to
///                                                                        global supervision
/// ========= ============================================================ =====================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, Verify_Deactivated_to_Deactivated)
{
    ASSERT_THAT(localSupervision_p->getStatus(), Eq(ara::phm::LocalSupervisionStatus::kDeactivated));

    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (1 * 1000 * 1000));

    logCheck.capture();
    localSupervision_p->evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_THAT(localSupervision_p->getStatus(), Eq(ara::phm::LocalSupervisionStatus::kDeactivated));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Failed -> Deactivated) via Checkpoint Supervisions**
///
/// | _`ReqBasedTest_SWS_PHM_00204_SWS_PHM_00212_Failed_to_Deactivated`
/// | :need:`SWS_PHM_00204`
/// | :need:`SWS_PHM_00212`
///
/// ========= ============================================================ ================= =================
/// Test Step Description                                                  Expected value    Expected value
///                                                                        of getStatus()    of getTimestamp()
/// ========= ============================================================ ================= =================
///     1     Activate Local Supervision and trigger transition to Failed  kFailed           event:1ms
///     2     Keep 1 Checkpoint Supervision failed deactivate all other    kFailed           event:1ms
///     3     Deactivate all contribution Alive, Deadline, Logical         kDeactivate       event:8ms
/// ========= ============================================================ ================= =================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00204_SWS_PHM_00212_Failed_to_Deactivated)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (1 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED, due to failed Alive Supervision."}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);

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

    // 3
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::deactivated, (8 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::deactivated, (9 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::deactivated, (10 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::deactivated, (11 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kDeactivated, (8 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Local Supervision activation (Expired -> Deactivated) via Checkpoint Supervisions**
///
/// | _`ReqBasedTest_SWS_PHM_00204_SWS_PHM_00215_Expired_to_Deactivated`
/// | :need:`SWS_PHM_00204`
/// | :need:`SWS_PHM_00215`
///
/// ========= ============================================================ ====================== =================
/// Test Step Description                                                  Expected value         Expected value
///                                                                        of getStatus()         of getTimestamp()
/// ========= ============================================================ ====================== =================
///     1     Activate Local Supervision and trigger transition to Expired kExpired,              event:1ms
///            (execErrorMin:0)                                            execError:execErrorMin
///     2     Keep 1 Checkpoint Supervision expired deactivate all other   kExpired               event:1ms
///     3     Deactivate all contribution Alive, Deadline, Logical         kDeactivate            event:8ms
/// ========= ============================================================ ====================== =================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00204_SWS_PHM_00215_Expired_to_Deactivated)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::expired,
                                                              (1 * 1000 * 1000), execErrorMin);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMin);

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
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kDeactivated, (8 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"DEBUG", "DEACTIVATED"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kDeactivated);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local status transition from OK -> Expired**
///
/// | _`ReqBasedTest_SWS_PHM_00206_Ok_to_Expired`
/// | :need:`SWS_PHM_00206`
///
/// ========= =============================================== ======================= ====================
/// Test Step Description                                     Expected value          Expected value
///                                                           of getStatus(),         getSupervisionType()
///                                                           getTimestamp()
/// ========= =============================================== ======================= ====================
///   Setup   | Initialize and activate local supervision     kOK,
///           | for each step                                 event:1ms
///     1     | Report alive (expired) (execErrorMid1:100)    kExpired,               Alive
///           |        deadline (ok) (execErrorMid2:200)      event:3ms,
///           |        logical (ok) (execErrorMid3:300)       execError:execErrorMid1
///     2     | Report alive (ok) (execErrorMid1:100)         kExpired,               Deadline
///           |        deadline (expired) (execErrorMid2:200) event:7ms,10ms,
///           |        logical (ok) (execErrorMid3:300)       execError:execErrorMid2
///     3     | Report alive (ok) (execErrorMid1:100)         kExpired,               Logical
///           |        deadline (ok) (execErrorMid2:200)      event:13ms,17ms,
///           |        logical (expired) (execErrorMid3:300)  execError:execErrorMid3
/// ========= =============================================== ======================= ====================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00206_Ok_to_Expired)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (1 * 1000 * 1000), execErrorMid1);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
    ASSERT_EQ(localSupervision_p->getTimestamp(), (1 * 1000 * 1000));
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::expired,
                                                              (3 * 1000 * 1000), execErrorMid1);
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(*localSupervision_p, deadline,
                                                                 supervision::ICheckpointSupervision::EStatus::ok,
                                                                 (4 * 1000 * 1000), execErrorMid2);
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(*localSupervision_p, logical,
                                                                supervision::ICheckpointSupervision::EStatus::ok,
                                                                (5 * 1000 * 1000), execErrorMid3);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, (3 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(6 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getSupervisionType(), supervision::ICheckpointSupervision::EType::aliveSupervision);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMid1);

    // 2
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (7 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (7 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(8 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (9 * 1000 * 1000), execErrorMid1);
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(*localSupervision_p, deadline,
                                                                 supervision::ICheckpointSupervision::EStatus::expired,
                                                                 (10 * 1000 * 1000), execErrorMid2);
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(*localSupervision_p, logical,
                                                                supervision::ICheckpointSupervision::EStatus::ok,
                                                                (11 * 1000 * 1000), execErrorMid3);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, (10 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(12 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Deadline Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getSupervisionType(),
              supervision::ICheckpointSupervision::EType::deadlineSupervision);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMid2);

    // 3
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (13 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (13 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(14 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (15 * 1000 * 1000), execErrorMid1);
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(*localSupervision_p, deadline,
                                                                 supervision::ICheckpointSupervision::EStatus::ok,
                                                                 (16 * 1000 * 1000), execErrorMid2);
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(*localSupervision_p, logical,
                                                                supervision::ICheckpointSupervision::EStatus::expired,
                                                                (17 * 1000 * 1000), execErrorMid3);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, (17 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(18 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "Logical Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getSupervisionType(), supervision::ICheckpointSupervision::EType::logicalSupervision);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMid3);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local status transition from OK -> Failed**
///
/// | _`ReqBasedTest_SWS_PHM_00207_Ok_Failed`
/// | :need:`SWS_PHM_00207`
///
/// ========= ================================================================ ============== =================
/// Test Step Description                                                      Expected value Expected value
///                                                                            of getStatus() of getTimestamp()
/// ========= ================================================================ ============== =================
///   Setup   Initialize and activate local supervision for each step          kOK            event:1ms
///     1     Report alive1 (failed), alive2 (ok), deadline (ok), logical (ok) kFailed        event:3ms
/// ========= ================================================================ ============== =================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00207_Ok_Failed)
{
    // Setup
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, (1 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);

    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (3 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive2, supervision::ICheckpointSupervision::EStatus::ok, (4 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(
        *localSupervision_p, deadline, supervision::ICheckpointSupervision::EStatus::ok, (5 * 1000 * 1000));
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(
        *localSupervision_p, logical, supervision::ICheckpointSupervision::EStatus::ok, (6 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (3 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local status transition from Failed -> Failed**
///
/// _`Verify_transition_Failed_to_Failed`
///
/// ========= ================================================================ ============== =================
/// Test Step Description                                                      Expected value Expected value
///                                                                            of getStatus() of getTimestamp()
/// ========= ================================================================ ============== =================
///     1     Report alive1 (failed), alive2 (ok), deadline (ok), logical (ok) kFailed        event:1ms
///     2     Again report alive1 (failed)                                     kFailed        event:1ms
/// ========= ================================================================ ============== =================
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
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(5 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);

    // 2
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (6 * 1000 * 1000));
    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local transition from Failed -> OK**
///
/// | _`ReqBasedTest_SWS_PHM_00209_Failed_to_Ok`
/// | :need:`SWS_PHM_00209`
///
/// ========= ===================================================================== ============== =================
/// Test Step Description                                                           Expected value Expected value
///                                                                                 of getStatus() of getTimestamp()
/// ========= ===================================================================== ============== =================
///     1     Report alive1 (ok),     alive2 (failed), deadline (ok), logical (ok)  kFailed        event:2ms
///     2     Report alive1 (failed)                                                kFailed        event:2ms
///     3     Report alive1 (ok),     alive2 (failed)                               kFailed        event:2ms
///     4     Report alive2 (ok) - No failing alive supervision left                kOK            event:10ms
/// ========= ===================================================================== ============== =================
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
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (1 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kFailed, (2 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(5 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);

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
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (10 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(11 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kOK);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test local transition from Failed -> Expired**
///
/// | _`ReqBasedTest_SWS_PHM_00210_Failed_to_Expired`
/// | :need:`SWS_PHM_00210`
///
/// ========= ================================================ ======================= =================
/// Test Step Description                                      Expected value          Expected value
///                                                            of getStatus()          of getTimestamp()
/// ========= ================================================ ======================= =================
///   Setup   | For all trigger kFailed via alive1 (failed)    kFailed,                event:1ms
///           |                                                execError:default
///     1     | Report alive1 (ok) (execErrorMid1:100)         kExpired,               event:4ms
///           |       alive2 (expired) (execErrorMid2:200)     execError:execErrorMid2
///           |       deadline (ok) (execErrorMid3:300)
///           |       logical (ok) (execErrorMax:U32_MAX)
///     2     | Report alive1 (ok) (execErrorMid1:100)         kExpired,               event:8ms,12ms
///           |       alive2 (ok) (execErrorMid2:200)          execError:execErrorMid3
///           |       deadline (expired) (execErrorMid3:300)
///           |       logical (ok) (execErrorMax:U32_MAX)
///     3     | Report alive1 (ok) (execErrorMid1:100)         kExpired,               event:15ms,20ms
///           |       alive2 (ok) (execErrorMid2:200)          execError:execErrorMax
///           |       deadline (ok) (execErrorMid3:300)
///           |       logical (expired) (execErrorMax:U32_MAX)
/// ========= ================================================ ======================= =================
///
///
/// @endverbatim
/// @}
TEST_F(Local_UT, ReqBasedTest_SWS_PHM_00210_Failed_to_Expired)
{
    // 1
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::failed,
                                                              (1 * 1000 * 1000), execErrorMid1);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (1 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(2 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (3 * 1000 * 1000), execErrorMid1);
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive2,
                                                              supervision::ICheckpointSupervision::EStatus::expired,
                                                              (4 * 1000 * 1000), execErrorMid2);
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(*localSupervision_p, deadline,
                                                                 supervision::ICheckpointSupervision::EStatus::ok,
                                                                 (5 * 1000 * 1000), execErrorMid3);
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(*localSupervision_p, logical,
                                                                supervision::ICheckpointSupervision::EStatus::ok,
                                                                (6 * 1000 * 1000), execErrorMax);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (3 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kExpired, (4 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(7 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMid2);

    // 2
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::failed,
                                                              (8 * 1000 * 1000), execErrorMid1);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (8 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(9 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (10 * 1000 * 1000), execErrorMid1);
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive2,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (11 * 1000 * 1000), execErrorMid2);
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(*localSupervision_p, deadline,
                                                                 supervision::ICheckpointSupervision::EStatus::expired,
                                                                 (12 * 1000 * 1000), execErrorMid3);
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(*localSupervision_p, logical,
                                                                supervision::ICheckpointSupervision::EStatus::ok,
                                                                (13 * 1000 * 1000), execErrorMax);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (10 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kExpired, (12 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(14 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED", "Deadline Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMid3);

    // 3
    resetLocalSupervision();
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::failed,
                                                              (15 * 1000 * 1000), execErrorMid1);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kFailed, (15 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(16 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "FAILED", "Alive Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kFailed);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (17 * 1000 * 1000), execErrorMid1);
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive2,
                                                              supervision::ICheckpointSupervision::EStatus::ok,
                                                              (18 * 1000 * 1000), execErrorMid2);
    expectCheckpointSupervisionUpdate<supervision::MockDeadline>(*localSupervision_p, deadline,
                                                                 supervision::ICheckpointSupervision::EStatus::ok,
                                                                 (19 * 1000 * 1000), execErrorMid3);
    expectCheckpointSupervisionUpdate<supervision::MockLogical>(*localSupervision_p, logical,
                                                                supervision::ICheckpointSupervision::EStatus::expired,
                                                                (20 * 1000 * 1000), execErrorMax);
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kOK, (17 * 1000 * 1000)},
                              {ara::phm::LocalSupervisionStatus::kExpired, (20 * 1000 * 1000)}});

    logCheck.capture();
    localSupervision_p->evaluate(21 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}, {"WARNING", "EXPIRED", "Logical Supervision"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), execErrorMax);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify local supervision during data loss events**
///
/// | _`VerifyCheckpointBufferDataLoss_Deactivated_to_Expired`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`
///
/// ========= ==================================================== ====================== =================
/// Test Step Description                                          Expected value         Expected value
///                                                                of getStatus()         of getTimestamp()
/// ========= ==================================================== ====================== =================
///     1     Report alive1 51 times to local supervision          kExpired (DLT log),    data_loss:51ms
///                                                                execError:default
///     2     Report alive1 51 times to local supervision          kExpired (no DLT log)  data_loss:110ms
/// ========= ==================================================== ====================== =================
///
/// @endverbatim
/// @}
TEST_F(Local_UT, VerifyCheckpointBufferDataLoss_Deactivated_to_Expired)
{
    timers::NanoSecondType syncTimeBeforeDataLoss = 1 * 1000 * 1000;
    localSupervision_p->evaluate(syncTimeBeforeDataLoss);

    // 1
    for (auto cycle{0U}; cycle < 51; cycle++)
    {
        // first data loss at 51 ms
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                                  supervision::ICheckpointSupervision::EStatus::failed,
                                                                  ((1 + cycle) * 1000 * 1000));
    }
    // second data loss at 52ms
    expectCheckpointSupervisionUpdate<supervision::MockAlive>(
        *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::failed, (52 * 1000 * 1000));
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, (syncTimeBeforeDataLoss)}});

    logCheck.capture();
    localSupervision_p->evaluate(55 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED", "data loss"}});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    // 2
    for (auto cycle{0U}; cycle < 51; cycle++)
    {
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(*localSupervision_p, alive1,
                                                                  supervision::ICheckpointSupervision::EStatus::failed,
                                                                  ((60 + cycle) * 1000 * 1000));
        // No further notification to global as we are already in Expired state
    }

    logCheck.capture();
    localSupervision_p->evaluate(115 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_EQ(localSupervision_p->getStatus(), ara::phm::LocalSupervisionStatus::kExpired);
    ASSERT_EQ(localSupervision_p->getTimestamp(), 55 * 1000 * 1000);
}

class LocalWithDifferentBufferSizes : public Local_UT, public ::testing::WithParamInterface<std::uint16_t>
{
protected:
    /// @brief Creates a local supervision, configured with the given bufferSize
    /// @param[in] bufferSize Size of history buffer
    /// @return local supervision
    std::unique_ptr<supervision::Local> createLocalWithBufferSize(std::uint16_t f_bufferSize)
    {
        supervision::LocalSupervisionCfg cfg{};
        cfg.checkpointEventBufferSize = f_bufferSize;
        cfg.cfgName_p = "LocalSupervision";
        std::unique_ptr<supervision::Local> local = std::make_unique<supervision::Local>(cfg);
        attachSupervisions(*local);
        return local;
    }
};

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss with minimal and maximal history buffer size**
///
/// | _`VerifyDataLoss_WithBoundaryBufferSizes`
/// | :need:`SWS_SAF_PHM_CONFIGURABLE_LOCAL_SUPERVISION_BUFFER_00030`
///
/// ========= ======================================================== ========================
/// Test Run  Description                                              Expected value
///                                                                    of getStatus()
/// ========= ======================================================== ========================
///  Run 1    Report alive1 Ok one time to local supervision           kExpired, timestamp=last
///           (BufferSize = 0)                                         reported status,
///                                                                    execError:default
///  Run 2    Report alive1 Ok UINT16_MAX+1 times to local supervision kExpired, timestamp=last
///           (BufferSize = UINT16_MAX)                                reported status,
///                                                                    execError:default
/// ========= ======================================================== ========================
///
/// @endverbatim
/// @}
TEST_P(LocalWithDifferentBufferSizes, VerifyDataLoss_WithBoundaryBufferSizes)
{
    const timers::NanoSecondType lastSyncTimestamp = 1 * 1000 * 1000;
    const auto bufferSize = GetParam();
    auto local = createLocalWithBufferSize(bufferSize);
    local->evaluate(lastSyncTimestamp);

    timers::NanoSecondType timestamp = lastSyncTimestamp;
    for (int i = 0; i < bufferSize + 1; i++)
    {
        timestamp += 1;
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(
            *local, alive1, supervision::ICheckpointSupervision::EStatus::ok, timestamp);
    }
    expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, lastSyncTimestamp}});
    ASSERT_EQ(local->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);

    logCheck.capture();
    local->evaluate(timestamp);
    logCheck.expectLogs(__LINE__, {{"WARNING", "EXPIRED"}});
}

INSTANTIATE_TEST_CASE_P(BufferSizeBoundaryTests, LocalWithDifferentBufferSizes,
                        ::testing::Values(0, std::numeric_limits<std::uint16_t>::max()),
                        [](const ::testing::TestParamInfo<LocalWithDifferentBufferSizes::ParamType>& info) {
                            const std::string name = "BufferSize_" + std::to_string(static_cast<int>(info.param));
                            return name;
                        });

class LocalWithDifferentStartingState : public Local_UT,
                                        public ::testing::WithParamInterface<ara::phm::LocalSupervisionStatus>
{
protected:
    /// @brief Convert between from LocalSupervisionStatus to ICheckpointSupervision::EStatus
    /// @param[in] status The ICheckpointSupervision::EStatus
    /// @return The equivalent LocalSupervisionStatus
    supervision::ICheckpointSupervision::EStatus convertStatus(ara::phm::LocalSupervisionStatus status)
    {
        return static_cast<supervision::ICheckpointSupervision::EStatus>(status);
    }

    /// @brief Move given local supervision to a specific state
    /// @param[in] local The local supervision
    /// @param[in] state The target state
    /// @return Local supervision in provided state
    timers::NanoSecondType moveToState(supervision::Local& local, ara::phm::LocalSupervisionStatus state)
    {
        timers::NanoSecondType timestamp = 1;
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(local, alive1, convertStatus(state), timestamp);
        if (state != ara::phm::LocalSupervisionStatus::kDeactivated)
        {
            expectGlobalNotification({{state, timestamp}});
        }
        local.evaluate(timestamp);
        EXPECT_THAT(local.getStatus(), Eq(state));
        return timestamp;
    }
};

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify data loss for different Local Supervision states**
///
/// _`VerifyDataLoss_FromDifferentLocalSupervisionStates`
///
/// ========= ===================================================== ========================
/// Test Run  Description                                           Expected value of
///                                                                 getStatus()
/// ========= ===================================================== ========================
///  Run 1    Trigger Data Loss from state kDeactivated             kExpired, timestamp=last
///                                                                 reported status,
///                                                                 execError:default
///  Run 2    Trigger Data Loss from state kOk                      kExpired, timestamp=last
///                                                                 reported status,
///                                                                 execError:default
///  Run 3    Trigger Data Loss from state kFailed                  kExpired, timestamp=last
///                                                                 reported status,
///                                                                 execError:default
///  Run 4    Trigger Data Loss from state kExpired                 kExpired (no update to
///                                                                 global supervision)
/// ========= ===================================================== ========================
///
/// @endverbatim
/// @}
TEST_P(LocalWithDifferentStartingState, VerifyDataLoss_FromDifferentLocalSupervisionStates)
{
    const auto startingState = GetParam();
    const auto lastSyncTimestamp = moveToState(*localSupervision_p, startingState);
    const auto bufferSize = localSupervisionConfig.checkpointEventBufferSize;

    timers::NanoSecondType timestamp = 1 * 1000 * 1000;
    for (int i = 0; i < bufferSize + 1; i++)
    {
        timestamp += 1;
        expectCheckpointSupervisionUpdate<supervision::MockAlive>(
            *localSupervision_p, alive1, supervision::ICheckpointSupervision::EStatus::ok, timestamp);
    }
    if (localSupervision_p->getStatus() != ara::phm::LocalSupervisionStatus::kExpired)
    {
        expectGlobalNotification({{ara::phm::LocalSupervisionStatus::kExpired, lastSyncTimestamp}});
        ASSERT_EQ(localSupervision_p->getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);
    }

    localSupervision_p->evaluate(timestamp);
    ASSERT_THAT(localSupervision_p->getStatus(), Eq(ara::phm::LocalSupervisionStatus::kExpired));
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify local supervision evaluations without any supervision updates**
///
/// _`VerifyNoop_InAllStates`
///
/// ========= ===================================================== =======================
/// Test Run  Description                                           Expectation
/// ========= ===================================================== =======================
///           Invoke evaluate() for two cycles without any           No change in status
///           supervision updates                                    or event timestamp
///  Run 1    local status=Deactivated
///  Run 2    local status=Ok
///  Run 3    local status=Failed
///  Run 4    local status=Expired
/// ========= ===================================================== =======================
///
/// @endverbatim
/// @}
TEST_P(LocalWithDifferentStartingState, VerifyNoop_InAllStates)
{
    const auto startingState = GetParam();
    moveToState(*localSupervision_p, startingState);

    const auto originalStatus = localSupervision_p->getStatus();
    const auto originalTimestamp = localSupervision_p->getTimestamp();

    logCheck.capture();
    localSupervision_p->evaluate(1 * 1000 * 1000);
    localSupervision_p->evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_THAT(localSupervision_p->getStatus(), Eq(originalStatus));
    ASSERT_THAT(localSupervision_p->getTimestamp(), Eq(originalTimestamp));
}

INSTANTIATE_TEST_CASE_P(ParameterizedStateTests, LocalWithDifferentStartingState,
                        ::testing::Values(ara::phm::LocalSupervisionStatus::kDeactivated,
                                          ara::phm::LocalSupervisionStatus::kOK,
                                          ara::phm::LocalSupervisionStatus::kFailed,
                                          ara::phm::LocalSupervisionStatus::kExpired),
                        [](const ::testing::TestParamInfo<LocalWithDifferentStartingState::ParamType>& info) {
                            const std::string name = "State_" + std::to_string(static_cast<int>(info.param));
                            return name;
                        });

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify Construction of checkpoint supervision**
///
/// _`Test_construction`
///
/// ========= ========================================= =============== =================
/// Test Step Description                               Expected value  Expected value
///                                                     of getStatus()  of getTimestamp()
/// ========= ========================================= =============== =================
///     1     Construct local supervision               kDeactivated    construction:0ms
/// ========= ========================================= =============== =================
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
/// _`Verify_Data_Corruption`
///
/// ========= ======================================= ================= =================
/// Test Step Description                             Expected value    Expected value
///                                                   of getStatus()    of getTimestamp()
/// ========= ======================================= ================= =================
///     1     Activate Local Supervision              Ok                event:1ms
///     2     Force data corruption of localStatus    Expired,          data_loss:2ms
///                                                   execError:default (last sync
///                                                                     timestamp)
/// ========= ======================================= ================= =================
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
    logCheck.expectLogs(__LINE__, {{"INFO", "OK"}});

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
    ASSERT_EQ(corruptedLocalSupervision.getTimestamp(), (2 * 1000 * 1000));
    ASSERT_EQ(corruptedLocalSupervision.getProcessExecutionError(), ifexm::ProcessCfg::kDefaultProcessExecutionError);
}

/// @page LocalUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: A local supervision without registered elementary supervisions
/// will stay in deactivated**
///
/// _`VerifyLocal_WithoutElementarySupervisions`
///
/// ========= ======================================= ===============
/// Test Step Description                             Expected value
///                                                   of getStatus()
/// ========= ======================================= ===============
///     1     Create Local Supervision without
///           any elementary supervisions             Deactivated
///     2     Evaluate local supervision              Deactivated
/// ========= ======================================= ===============
///
/// @endverbatim
/// @}
TEST_F(Local_UT, VerifyLocal_WithoutElementarySupervisions)
{
    supervision::Local localSupervision(localSupervisionConfig);
    ASSERT_THAT(localSupervision.getStatus(), Eq(ara::phm::LocalSupervisionStatus::kDeactivated));

    logCheck.capture();
    localSupervision.evaluate(10 * 1000 * 1000);
    logCheck.expectLogs(__LINE__, {});

    ASSERT_THAT(localSupervision.getStatus(), Eq(ara::phm::LocalSupervisionStatus::kDeactivated));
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
    delete supervision::s_mockICheckpointSupervision_p;

    return testResult;
}
