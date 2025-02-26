//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

/// @brief Unit Test of CheckpointObserver class
///
/// @page CheckpointObserverUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CheckpointObserver_UT
///      :id: TS_CLASS_CHECKPOINT-OBSERVER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_IFAPPL
///
///      **Test Scope**
///
///          This unit test case is to verify functional behavior of CheckpointObserver class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for CheckpointObserver class.
///
///      **Test cases**
///
///      .. doxygenpage:: CheckpointObserverUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}

class CheckpointObserver_UT : public ::testing::Test
{
public:
    CheckpointObserver_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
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
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Construct with min value                          | | ConfigName="CheckpointWithMinValues"   |
/// |          | ("CheckpointWithMinValues", 0, 1)                 | | ID=0                                   |
/// |          |                                                   | | DataLossEvent=FALSE                    |
/// |          |                                                   | | Timestamp=0                            |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Construct with mid range value                    | | ConfigName="CheckpointWithMidValues"   |
/// |          | ("CheckpointWithMidValues", 69420, 5)             | | ID=69420                               |
/// |          |                                                   | | DataLossEvent=FALSE                    |
/// |          |                                                   | | Timestamp=0                            |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Construct with max value                          | | ConfigName="CheckpointWithMidValues"   |
/// |          | ("CheckpointWithMaxValues", UINT32_MAX, 100)      | | ID=UINT32_MAX                          |
/// |          |                                                   | | DataLossEvent=FALSE                    |
/// |          |                                                   | | Timestamp=0                            |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, VerifyConstruction)
{
    // 1. Construct with min values
    ifappl::CheckpointObserver checkpointMin("CheckpointWithMinValues", 0);
    EXPECT_STREQ(checkpointMin.getConfigName(), "CheckpointWithMinValues");
    EXPECT_EQ(checkpointMin.getId(), 0);
    EXPECT_EQ(checkpointMin.getDataLossEvent(), false);
    EXPECT_EQ(checkpointMin.getTimestamp(), 0);

    // 2. Construct with mid values
    ifappl::CheckpointObserver checkpointMid("CheckpointWithMidValues", 69420);
    EXPECT_STREQ(checkpointMid.getConfigName(), "CheckpointWithMidValues");
    EXPECT_EQ(checkpointMid.getId(), 69420);
    EXPECT_EQ(checkpointMid.getDataLossEvent(), false);
    EXPECT_EQ(checkpointMid.getTimestamp(), 0);

    // 3. Construct with max values
    ifappl::CheckpointObserver checkpointMax("CheckpointWithMaxValues", UINT32_MAX);
    EXPECT_STREQ(checkpointMax.getConfigName(), "CheckpointWithMaxValues");
    EXPECT_EQ(checkpointMax.getId(), UINT32_MAX);
    EXPECT_EQ(checkpointMax.getDataLossEvent(), false);
    EXPECT_EQ(checkpointMax.getTimestamp(), 0);
}

/// @page CheckpointObserverUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify push of data to observer**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Create a checkpoint observer with maximum number  |                                          |
/// |          | of attachable supervision objects as 3            |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Try to push data without an attached Observer     | | Dataloss=TRUE                          |
/// |          |                                                   | | Timestamp=0                            |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Attach 3 observer to the checkpoint               |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Push minimum value of timestamp (0)               | | Dataloss=TRUE                          |
/// |          |                                                   | | Timestamp=0                            |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  5       | Push mid range value of timestamp (UINT64_MAX / 3)| | Dataloss=FALSE                         |
/// |          |                                                   | | Timestamp=UINT64_MAX / 3               |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  6       | Push max value of timestamp (UINT64_MAX)          | | Dataloss=FALSE                         |
/// |          |                                                   | | Timestamp=UINT64_MAX                   |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  7       | Set data loss event as TRUE                       | | Dataloss=TRUE                          |
/// |          |                                                   | | Timestamp=0                            |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(CheckpointObserver_UT, VerifyPushOfData)
{
    // 1. Try to push data without an attached Observer

    ifappl::CheckpointObserver checkpoint1("Checkpoint1", 0);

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

    ifappl::CheckpointObserver checkpoint2("Checkpoint2", 0);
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

    ifappl::CheckpointObserver checkpoint3("Checkpoint3", 0);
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

    ifappl::CheckpointObserver checkpoint4("Checkpoint4", 0);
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

    // 5. Push data loss

    ifappl::CheckpointObserver checkpoint5("Checkpoint5", 0);
    checkpoint5.attachObserver(*supervision::s_mockAlive_p);
    checkpoint5.attachObserver(*supervision::s_mockDeadline_p);
    checkpoint5.attachObserver(*supervision::s_mockLogical_p);

    EXPECT_CALL(*supervision::s_mockAlive_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockDeadline_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    EXPECT_CALL(*supervision::s_mockLogical_p,
                updateData(SafeMatcherCast<const bosch::vrte::saf::ifappl::CheckpointObserver&>(_)))
        .Times(1);
    checkpoint5.setDataLossEvent(true);
    checkpoint5.pushData(0);
    EXPECT_EQ(checkpoint5.getDataLossEvent(), true);
    EXPECT_EQ(checkpoint5.getTimestamp(), 0);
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
