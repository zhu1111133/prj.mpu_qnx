//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/timeout_UT/timeout_UT.cpp
/// @brief     Unit test of timeout.cpp
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <chrono>

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "utilities/mock_chrono.hpp"
#define private public
#define SteadyClock steady_clockMock
#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/mock_timeoutmain.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/timeout.cpp"
#undef SteadyClock
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte::stm;

/// @defgroup CTimeout_Test CTimeout unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CTimeout_UT
///     :id: TS_UNIT_CTimeout_UT
///     :tags: test_boundary
///
///     Tests to start timeout behavior with timeoutMain thread under different scenarios.
///
/// @endverbatim
class CTimeout_UT : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        timeoutMain = std::make_shared<CTimeoutMain>("", "");
        StateManagementTest::SetUpTestCase();
    }
    static std::shared_ptr<CTimeoutMain> timeoutMain;
};

std::shared_ptr<CTimeoutMain> CTimeout_UT::timeoutMain;

TEST_F(CTimeout_UT, constructor)
{
    EXPECT_NO_THROW(CTimeout ctimeout("name", false));
}

TEST_F(CTimeout_UT, startWithoutCTimeoutMain)
{
    CTimeout ctimeout("name", false);
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillOnce(Return(nullptr));
    EXPECT_CALL(
        *g_mockCLogger,
        trace(_, _,
              ::testing::HasSubstr("mainthread for callback is not started yet (while starting timeout \"name\")")))
        .Times(1);
    ctimeout.start(std::chrono::milliseconds(0U), nullptr);
    EXPECT_FALSE(ctimeout.isRunning());
}

TEST_F(CTimeout_UT, startWithCTimeoutMain)
{
    CTimeout ctimeout("name", false);
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillRepeatedly(Return(timeoutMain));
    EXPECT_CALL(*g_mockCTimeoutMain, start(_, _)).Times(2);
    EXPECT_CALL(*g_mockCTimeoutMain, abort(_)).Times(2);
    ctimeout.start(std::chrono::milliseconds(0U), nullptr);
    EXPECT_TRUE(ctimeout.isRunning());
    // start second time, first will be aborted
    ctimeout.start(std::chrono::milliseconds(0U), nullptr);
    EXPECT_TRUE(ctimeout.isRunning());
}

TEST_F(CTimeout_UT, startWithCTimeoutMainAndLoggingButMissingAtAbort)
{
    CTimeout ctimeout("name");
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillOnce(Return(timeoutMain)).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_mockCTimeoutMain, start(_, _)).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Timeout started (timeout: 0 ms, name: \"name\")")))
        .Times(1);
    EXPECT_CALL(
        *g_mockCLogger,
        trace(_, _,
              ::testing::HasSubstr("mainthread for callback is not started yet (while aborting timeout \"name\")")))
        .Times(1);
    ctimeout.start(std::chrono::milliseconds(0U), nullptr);
    EXPECT_TRUE(ctimeout.isRunning());
    ctimeout.abort();
    EXPECT_FALSE(ctimeout.isRunning());
    // second abort changes nothing
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Timeout not started (name: \"name\")"))).Times(2);
    ctimeout.abort();
    EXPECT_FALSE(ctimeout.isRunning());
}

TEST_F(CTimeout_UT, startWithCTimeoutMainAndLogging)
{
    CTimeout ctimeout("name");
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillOnce(Return(timeoutMain)).WillOnce(Return(timeoutMain));
    EXPECT_CALL(*g_mockCTimeoutMain, start(_, _)).Times(1);
    EXPECT_CALL(*g_mockCTimeoutMain, abort(_)).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Timeout started (timeout: 0 ms, name: \"name\")")))
        .Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("Timeout aborted (name: \"name\")"))).Times(1);
    ctimeout.start(std::chrono::milliseconds(0U), nullptr);
}
