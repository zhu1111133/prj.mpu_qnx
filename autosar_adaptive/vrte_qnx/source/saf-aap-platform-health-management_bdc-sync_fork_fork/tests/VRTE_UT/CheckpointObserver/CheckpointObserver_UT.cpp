//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define MOCKCHECKPOINT_REDIRECT_GUARD  // Block redirection to mock object
#include "MockAlive.hpp"
#include "MockDeadline.hpp"
#include "MockICheckpointSupervision.hpp"
#include "MockISupervision.hpp"
#include "MockLogical.hpp"
#include "MockPhmLoggerToCout.hpp"
#include "MockProcessState.hpp"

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
/// @brief Unit Test of CheckpointObserver class
///
/// @page CheckpointObserverUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CheckpointObserver_UT
///      :id: TS_UT_CHECKPOINT-OBSERVER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///      :tags:
///         test_boundary,
///         no_test_req_based,
///         test_fault_inj,
///         test_interface,
///         test_equi_class
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of CheckpointObserver class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for CheckpointObserver class.
///
///      **Test Method Rationales**
///
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | Function                | Test Method     | Equivalence classes / boundaries    | Test case reference                                            |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | CheckpointObserver(     | Interface,      | | - Successful construction         | |                                                              |
///        | f_checkpointCfgName_p,  | Equivalence,    | |   - checkpointId:[0, UINT32_MAX]  | | - `CheckpointObserverConstruction`_                          |
///        | f_checkpointId,         | Boundary,       | |     - min: 0                      | |                                                              |
///        | f_processState_p)       | Fault Inj.      | |     - mid: 69420                  | |                                                              |
///        |                         |                 | |     - max: UINT32_MAX             | |                                                              |
///        |                         |                 | | - Failed construction             | | - `VerifyRethrowOfBadAlloc`_                                 |
///        |                         |                 | |   - throw std::bad_alloc          | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | CheckpointObserver(&&)  | Interface       | | - Successful move                 | | - `CheckpointObserverMoveConstruction`_                      |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | ~CheckpointObserver     | Interface       | | - default destruction,            | | /                                                            |
///        |                         |                 | |   no observable behavior          | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | uint32_t getId()        | Interface,      | | - returns value: [0, UINT32_MAX]  | | - `CheckpointObserverConstruction`_                          |
///        |                         | Boundary        | |   - min: 0                        | |                                                              |
///        |                         |                 | |   - max: UINT32_MAX               | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | NanoSecondType          | Interface,      | | - returns value [0, UINT64_MAX]   | | - `VerifyPushOfData`_                                        |
///        | getTimestamp()          | Boundary        | |   - min: 0                        | |                                                              |
///        |                         |                 | |   - max: UINT64_MAX               | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | pushData(f_timestamp)   | Interface,      | | - observers: [0, UINT64_MAX]      | | - `VerifyNumberOfObservers`_                                 |
///        |                         | Equivalence,    | |   - 0 observer                    | |                                                              |
///        |                         | Boundary        | |   - 1 observer                    | |                                                              |
///        |                         |                 | |   - 65535 observer                | |                                                              |
///        |                         |                 | | (Testing UINT64_MAX is not        | |                                                              |
///        |                         |                 | | possible due to available memory) | |                                                              |
///        |                         |                 | | - timestamp: [0, UINT64_MAX]      | |                                                              |
///        |                         |                 | |   - min: 0                        | | - `VerifyPushOfData`_                                        |
///        |                         |                 | |   - mid: UINT64_MAX/3             | | - `VerifyPushOfData`_                                        |
///        |                         |                 | |   - max: UINT64_MAX               | | - `VerifyPushOfData`_                                        |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | setDataLossEvent        | Interface,      | | - set true (data loss)            | | - `VerifyPushOfData`_                                        |
///        | (f_isDataLossEvent)     | Equivalence     | | - set false (no data loss)        | | - `VerifyPushOfData`_                                        |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | bool getDataLossEvent() | Interface,      | | - returns true (data loss)        | | - `VerifyPushOfData`_                                        |
///        |                         | Equivalence     | | - returns false (no data loss)    | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | const char*             | Interface       | | - returns config name set during  | | - `CheckpointObserverConstruction`_                          |
///        | getConfigName()         |                 | |   construction                    | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | const ProcessState*     | Interface       | | - returns ProcessState set during | | - `CheckpointObserverConstruction`_                          |
///        | getProcess()            |                 | |   construction                    | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | attachObserver          | Interface       | | - attach new observer             | | - `VerifyAttachDetachObserver`_                              |
///        | (f_observer_r)          |                 | |                                   | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///        | detachObserver          | Interface,      | | - detach previously attached      | | - `VerifyAttachDetachObserver`_                              |
///        | (f_observer_r)          | Equivalence     | |   observer                        | |                                                              |
///        |                         |                 | | - try detaching unattached        | | - `VerifyAttachDetachObserver`_                              |
///        |                         |                 | |   observer                        | |                                                              |
///        +-------------------------+-----------------+-------------------------------------+----------------------------------------------------------------+
///
///          As there are no dedicated requirements for this data structure, requirements based testing method is not
///          applicable.
///
///      **Test cases**
///
///      .. doxygenpage:: CheckpointObserverUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
// clang-format on

class CheckpointObserver_UT : public ::testing::Test
{
public:
    CheckpointObserver_UT()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockAlive_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockDeadline_p));
        ASSERT_TRUE(::testing::Mock::VerifyAndClearExpectations(supervision::s_mockLogical_p));
    }
    ~CheckpointObserver_UT()
    {
    }
};

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the construction of CheckpointObserver class**
///
/// _`CheckpointObserverConstruction`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Construct with min value                          | | ConfigName="CheckpointWithMinValues"   |
/// |          | ("CheckpointWithMinValues", 0,                    | | ID=0                                   |
/// |          | ProcessState ptr)                                 | | DataLossEvent=FALSE                    |
/// |          |                                                   | | Timestamp=0                            |
/// |          | Invoke public getter functions to verify the set  | | ProcessState same as provided          |
/// |          | values                                            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Construct with mid range value                    | | ConfigName="CheckpointWithMidValues"   |
/// |          | ("CheckpointWithMidValues", 69420, 5,             | | ID=69420                               |
/// |          | ProcessState ptr)                                 | | DataLossEvent=FALSE                    |
/// |          |                                                   | | Timestamp=0                            |
/// |          | Invoke public getter functions to verify the set  | | ProcessState same as provided          |
/// |          | values                                            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Construct with max value                          | | ConfigName="CheckpointWithMaxValues"   |
/// |          | ("CheckpointWithMaxValues", UINT32_MAX, 100,      | | ID=UINT32_MAX                          |
/// |          | ProcessState ptr)                                 | | DataLossEvent=FALSE                    |
/// |          |                                                   | | Timestamp=0                            |
/// |          | Invoke public getter functions to verify the set  | | ProcessState same as provided          |
/// |          | values                                            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, CheckpointObserverConstruction)
{
    // 1. Construct with min values
    ifappl::CheckpointObserver checkpointMin("CheckpointWithMinValues", 0, ifexm::s_mockProcessState_p);
    EXPECT_STREQ(checkpointMin.getConfigName(), "CheckpointWithMinValues");
    EXPECT_EQ(checkpointMin.getId(), 0);
    EXPECT_EQ(checkpointMin.getDataLossEvent(), false);
    EXPECT_EQ(checkpointMin.getTimestamp(), 0);
    EXPECT_EQ(checkpointMin.getProcess(), ifexm::s_mockProcessState_p);

    // 2. Construct with mid values
    ifappl::CheckpointObserver checkpointMid("CheckpointWithMidValues", 69420, ifexm::s_mockProcessState_p);
    EXPECT_STREQ(checkpointMid.getConfigName(), "CheckpointWithMidValues");
    EXPECT_EQ(checkpointMid.getId(), 69420);
    EXPECT_EQ(checkpointMid.getDataLossEvent(), false);
    EXPECT_EQ(checkpointMid.getTimestamp(), 0);
    EXPECT_EQ(checkpointMid.getProcess(), ifexm::s_mockProcessState_p);

    // 3. Construct with max values
    ifappl::CheckpointObserver checkpointMax("CheckpointWithMaxValues", UINT32_MAX, ifexm::s_mockProcessState_p);
    EXPECT_STREQ(checkpointMax.getConfigName(), "CheckpointWithMaxValues");
    EXPECT_EQ(checkpointMax.getId(), UINT32_MAX);
    EXPECT_EQ(checkpointMax.getDataLossEvent(), false);
    EXPECT_EQ(checkpointMax.getTimestamp(), 0);
    EXPECT_EQ(checkpointMax.getProcess(), ifexm::s_mockProcessState_p);
}

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the move construction of CheckpointObserver class**
///
/// _`CheckpointObserverMoveConstruction`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | | Construct a checkpoint observer with settings   | /                                        |
/// |          | | ConfigName="Checkpoint"                         |                                          |
/// |          | | ID=12345                                        |                                          |
/// |          | | DataLossEvent=TRUE                              |                                          |
/// |          | | Timestamp=99999                                 |                                          |
/// |          | | ProcessState same as provided                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Register an observer and push an update           | Observer is notified once                |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Construct a new checkpoint instance               | Values of new instance are the same as   |
/// |          | using the move constructor, providing the         | assigned in step 1.                      |
/// |          | previous checkpoint instance.                     |                                          |
/// |          | Verify the values of the new instance using       |                                          |
/// |          | public getter functions.                          |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Push data on the new checkpoint instance          | Observer is notified once                |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, CheckpointObserverMoveConstruction)
{
    ifappl::CheckpointObserver checkpoint("Checkpoint", 12345, ifexm::s_mockProcessState_p);
    checkpoint.setDataLossEvent(true);
    checkpoint.attachObserver(*supervision::s_mockAlive_p);
    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    checkpoint.pushData(99999);

    ifappl::CheckpointObserver newCheckpoint(std::move(checkpoint));
    EXPECT_EQ(newCheckpoint.getId(), 12345);
    EXPECT_EQ(newCheckpoint.getDataLossEvent(), true);
    EXPECT_EQ(newCheckpoint.getTimestamp(), 99999);
    EXPECT_EQ(newCheckpoint.getProcess(), ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    newCheckpoint.pushData(11111);
    EXPECT_EQ(newCheckpoint.getTimestamp(), 11111);
}

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that constructor rethrows any thrown exceptions**
///
/// _`VerifyRethrowOfBadAlloc`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Check the exception specifier of the constructor  | CheckpointObserver constructor is        |
/// |          |                                                   | noexcept. Exceptions of dependent        |
/// |          |                                                   | classes will be thrown to the user       |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, VerifyRethrowOfBadAlloc)
{
    EXPECT_FALSE((std::is_nothrow_constructible<ifappl::CheckpointObserver, const char* const, const uint32_t,
                                                const ifexm::ProcessState*>::value));
}
class CheckpointObserver_UT_ParamObserverCount : public ::testing::TestWithParam<std::uint32_t>
{
};

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that any number of observers [0..UINT64_MAX] can be registered**
///
/// _`VerifyNumberOfObservers`
///
/// +----------+------------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                   |    Expected Result                       |
/// +==========+======================================================+==========================================+
/// |  Setup   | Construct a CheckpointObserver object                | No notification to observer              |
/// +----------+------------------------------------------------------+------------------------------------------+
/// |  1       | Invoke pushData() without any attached observer      | No notification to observer              |
/// +----------+------------------------------------------------------+------------------------------------------+
/// |  2       | Invoke pushData() with 1 attached observer           | 1 observer notified                      |
/// +----------+------------------------------------------------------+------------------------------------------+
/// |  3       | Invoke pushData() with UINT16_MAX attached observers | All UINT16_MAX observer notified         |
/// +----------+------------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_P(CheckpointObserver_UT_ParamObserverCount, VerifyNumberOfObservers)
{
    const auto numberOfObservers = GetParam();
    ifappl::CheckpointObserver checkpoint("Checkpoint", 0, ifexm::s_mockProcessState_p);
    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(numberOfObservers);
    for (std::uint32_t i = 0; i < numberOfObservers; i++)
    {
        checkpoint.attachObserver(*supervision::s_mockAlive_p);
    }

    checkpoint.pushData(1);
}

INSTANTIATE_TEST_CASE_P(ParameterizedNumberOfObservers, CheckpointObserver_UT_ParamObserverCount,
                        ::testing::Values(0, 1, UINT16_MAX),
                        [](const ::testing::TestParamInfo<CheckpointObserver_UT_ParamObserverCount::ParamType>& info)
                        {
                            const std::string name{std::to_string(info.param) + "Observers"};
                            return name;
                        });

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify push of data to observer**
///
/// _`VerifyPushOfData`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a checkpoint observer                      |                                          |
/// |          |                                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Try to push data without an attached Observer     | No observable behavior                   |
/// |          |                                                   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Attach 3 observer to the checkpoint               |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Push minimum value of timestamp (0).              | | Dataloss=TRUE                          |
/// |          | Invoke getTimestamp() and getDataLossEvent()      | | Timestamp=0                            |
/// |          |                                                   | | All observers received the update      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Push mid range value of timestamp (UINT64_MAX/3). | | Dataloss=FALSE                         |
/// |          | Invoke getTimestamp() and getDataLossEvent()      | | Timestamp=UINT64_MAX / 3               |
/// |          |                                                   | | All observers received the update      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  6       | Push max value of timestamp (UINT64_MAX).         | | Dataloss=FALSE                         |
/// |          | Invoke getTimestamp() and getDataLossEvent().     | | Timestamp=UINT64_MAX                   |
/// |          |                                                   | | All observers received the update      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  7       | Set data loss event as TRUE and push timestamp 1  | | Dataloss=TRUE                          |
/// |          | Invoke getTimestamp() and getDataLossEvent().     | | Timestamp=1                            |
/// |          |                                                   | | All observers received the update      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  8       | Reset the data loss flag to FALSE and push        | | Dataloss=FALSE                         |
/// |          | again timestamp 1.                                | | Timestamp=1                            |
/// |          | Invoke getTimestamp() and getDataLossEvent().     | | All observers received the update      |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, VerifyPushOfData)
{
    // 1. Try to push data without an attached Observer

    ifappl::CheckpointObserver checkpoint1("Checkpoint1", 0, ifexm::s_mockProcessState_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(0);
    EXPECT_CALL(*supervision::s_mockDeadline_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(0);
    EXPECT_CALL(*supervision::s_mockLogical_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(0);
    checkpoint1.pushData(0);
    EXPECT_EQ(checkpoint1.getDataLossEvent(), true);
    EXPECT_EQ(checkpoint1.getTimestamp(), 0);

    // 2. Push minimum value of timestamp

    ifappl::CheckpointObserver checkpoint2("Checkpoint2", 0, ifexm::s_mockProcessState_p);
    checkpoint2.attachObserver(*supervision::s_mockAlive_p);
    checkpoint2.attachObserver(*supervision::s_mockDeadline_p);
    checkpoint2.attachObserver(*supervision::s_mockLogical_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    checkpoint2.pushData(0);
    EXPECT_EQ(checkpoint2.getDataLossEvent(), true);
    EXPECT_EQ(checkpoint2.getTimestamp(), 0);

    // 3. Push mid value of timestamp

    ifappl::CheckpointObserver checkpoint3("Checkpoint3", 0, ifexm::s_mockProcessState_p);
    checkpoint3.attachObserver(*supervision::s_mockAlive_p);
    checkpoint3.attachObserver(*supervision::s_mockDeadline_p);
    checkpoint3.attachObserver(*supervision::s_mockLogical_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    checkpoint3.pushData(UINT64_MAX / 3);
    EXPECT_EQ(checkpoint3.getDataLossEvent(), false);
    EXPECT_EQ(checkpoint3.getTimestamp(), UINT64_MAX / 3);

    // 4. Push max value of timestamp

    ifappl::CheckpointObserver checkpoint4("Checkpoint4", 0, ifexm::s_mockProcessState_p);
    checkpoint4.attachObserver(*supervision::s_mockAlive_p);
    checkpoint4.attachObserver(*supervision::s_mockDeadline_p);
    checkpoint4.attachObserver(*supervision::s_mockLogical_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    checkpoint4.pushData(UINT64_MAX);
    EXPECT_EQ(checkpoint4.getDataLossEvent(), false);
    EXPECT_EQ(checkpoint4.getTimestamp(), UINT64_MAX);

    // 5. Push data loss set to true and false

    ifappl::CheckpointObserver checkpoint5("Checkpoint5", 0, ifexm::s_mockProcessState_p);
    checkpoint5.attachObserver(*supervision::s_mockAlive_p);
    checkpoint5.attachObserver(*supervision::s_mockDeadline_p);
    checkpoint5.attachObserver(*supervision::s_mockLogical_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(2);
    EXPECT_CALL(*supervision::s_mockDeadline_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(2);
    EXPECT_CALL(*supervision::s_mockLogical_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(2);
    checkpoint5.setDataLossEvent(true);
    checkpoint5.pushData(1);
    EXPECT_EQ(checkpoint5.getDataLossEvent(), true);
    EXPECT_EQ(checkpoint5.getTimestamp(), 1);
    checkpoint5.setDataLossEvent(false);
    checkpoint5.pushData(1);
    EXPECT_EQ(checkpoint5.getDataLossEvent(), false);
    EXPECT_EQ(checkpoint5.getTimestamp(), 1);
}

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify observer can be attached and detached**
///
/// _`VerifyAttachDetachObserver`
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a checkpoint observer                      |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Attach observer and push data                     | The observer is notified once            |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Detach the observer and push data                 | The observer no longer notified          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Detach the observer again and push data           | The observer still not notified and no   |
/// |          |                                                   | error is observed                        |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, VerifyAttachDetachObserver)
{
    ifappl::CheckpointObserver checkpoint("Checkpoint1", 0, ifexm::s_mockProcessState_p);

    // attach observer once
    checkpoint.attachObserver(*supervision::s_mockAlive_p);
    // observer is notified once
    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    checkpoint.pushData(1);

    // detach observer
    checkpoint.detachObserver(*supervision::s_mockAlive_p);
    // observer no longer notified
    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(0);
    checkpoint.pushData(1);

    // detach observer again
    checkpoint.detachObserver(*supervision::s_mockAlive_p);
    // observer no longer notified
    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(0);
    checkpoint.pushData(1);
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

    return testResult;
}
