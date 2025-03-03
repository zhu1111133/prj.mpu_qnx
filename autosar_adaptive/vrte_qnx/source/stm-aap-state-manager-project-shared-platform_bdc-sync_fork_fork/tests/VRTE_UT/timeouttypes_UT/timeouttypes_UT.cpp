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
/// @file      tests/VRTE_UT/timeouttypes_UT/timeouttypes_UT.cpp
/// @brief     Unit test of timeouttypes.cpp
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
#include "bosch/vrte/stm/mock_timeoutmain.hpp"
#include "bosch/vrte/stm/timeouttypes.cpp"
#undef SteadyClock
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;

using namespace bosch::vrte::stm;

/// @defgroup CTimeoutCallback_Test CTimeoutCallback unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CTimeoutCallback_UT
///     :id: TS_UNIT_CTimeoutCallback_UT
///     :tags: test_boundary
///
///     Tests assignment of TimeoutCallback.
///
/// @endverbatim
class CTimeoutCallback_UT : public StateManagementTest
{
public:
    static bool called;
    static void function()
    {
        called = true;
    }
};

bool CTimeoutCallback_UT::called = false;

TEST_F(CTimeoutCallback_UT, constructors)
{
    CTimeoutCallback cb1("name", function, true);
    EXPECT_EQ(0, strcmp(cb1.getName().c_str(), "name"));
    called = false;
    cb1.getCallBack()();
    EXPECT_TRUE(called);
    EXPECT_TRUE(cb1.doLogging());
    CTimeoutCallback cb2(cb1);
    EXPECT_EQ(0, strcmp(cb2.getName().c_str(), "name"));
    called = false;
    cb2.getCallBack()();
    EXPECT_TRUE(called);
    EXPECT_TRUE(cb2.doLogging());
    CTimeoutCallback cb3(std::move(cb1));
    EXPECT_EQ(0, strcmp(cb3.getName().c_str(), "name"));
    called = false;
    cb3.getCallBack()();
    EXPECT_TRUE(called);
    EXPECT_TRUE(cb3.doLogging());
}

TEST_F(CTimeoutCallback_UT, assignment_operators)
{
    CTimeoutCallback cb1("name", function, true);
    CTimeoutCallback cb2("", nullptr, false);
    cb2 = cb1;
    EXPECT_EQ(0, strcmp(cb2.getName().c_str(), "name"));
    called = false;
    cb2.getCallBack()();
    EXPECT_TRUE(called);
    EXPECT_TRUE(cb2.doLogging());
    CTimeoutCallback cb3("", nullptr, false);
    cb3 = std::move(cb1);
    EXPECT_EQ(0, strcmp(cb3.getName().c_str(), "name"));
    called = false;
    cb3.getCallBack()();
    EXPECT_TRUE(called);
    EXPECT_TRUE(cb3.doLogging());
}

/// @defgroup CTimeoutHandle_Test CTimeoutHandle unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CTimeoutHandle_UT
///     :id: TS_UNIT_CTimeoutHandle_UT
///     :tags: test_boundary
///
///     Tests assignment operator on timeout handles.
///
/// @endverbatim
class CTimeoutHandle_UT : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*g_MockChronoPtr, now()).WillRepeatedly(Return(0U));
    }
    static void SetUpTestCase()
    {
        timeoutMain = std::make_shared<CTimeoutMain>("", "");
        StateManagementTest::SetUpTestCase();
    }
    static std::shared_ptr<CTimeoutMain> timeoutMain;
};

std::shared_ptr<CTimeoutMain> CTimeoutHandle_UT::timeoutMain;

TEST_F(CTimeoutHandle_UT, constructorNoTimeoutMain)
{
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillOnce(Return(nullptr));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, ::testing::HasSubstr("mainthread for callback is not startted yet")))
        .Times(1);
    CTimeoutHandle h1(std::chrono::milliseconds(0U));
}

TEST_F(CTimeoutHandle_UT, constructorWithTimeoutMain)
{
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillRepeatedly(Return(timeoutMain));
    EXPECT_CALL(*g_mockCTimeoutMain, getUniqueKey()).WillRepeatedly(Return(0x1234U));
    CTimeoutHandle h1(std::chrono::milliseconds(0U));
    EXPECT_EQ(0x1234U, h1.m_unique_key);
    CTimeoutHandle h2(std::chrono::milliseconds(10U));
    EXPECT_EQ(std::chrono::milliseconds(10U), h2.getAbsTimePoint() - h1.getAbsTimePoint());
    CTimeoutHandle h3(h1);
    EXPECT_EQ(0x1234U, h3.m_unique_key);
    EXPECT_EQ(h1.getAbsTimePoint(), h3.getAbsTimePoint());
    CTimeoutHandle h4(std::move(h3));
    EXPECT_EQ(0x1234U, h4.m_unique_key);
    EXPECT_EQ(h1.getAbsTimePoint(), h4.getAbsTimePoint());
}

TEST_F(CTimeoutHandle_UT, assignment_operators)
{
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillRepeatedly(Return(timeoutMain));
    EXPECT_CALL(*g_mockCTimeoutMain, getUniqueKey()).WillRepeatedly(Return(0x234U));
    CTimeoutHandle h1(std::chrono::milliseconds(0U));
    CTimeoutHandle h2;
    h2 = h1;
    EXPECT_EQ(h1.m_unique_key, h2.m_unique_key);
    EXPECT_EQ(h1.getAbsTimePoint(), h2.getAbsTimePoint());
    CTimeoutHandle h3 = std::move(h2);
    EXPECT_EQ(h1.m_unique_key, h3.m_unique_key);
    EXPECT_EQ(h1.getAbsTimePoint(), h3.getAbsTimePoint());
}

TEST_F(CTimeoutHandle_UT, assignment_operatorsDifferentTime)
{
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillRepeatedly(Return(timeoutMain));
    EXPECT_CALL(*g_mockCTimeoutMain, getUniqueKey()).WillRepeatedly(Return(0x234U));
    CTimeoutHandle h1(std::chrono::milliseconds(0U));
    CTimeoutHandle h2(std::chrono::milliseconds(10U));
    EXPECT_TRUE(h1 < h2);
    EXPECT_TRUE(h1 <= h2);
    EXPECT_TRUE(h1 <= h1);
    EXPECT_TRUE(h1 != h2);
    EXPECT_TRUE(h1 == h1);
    EXPECT_TRUE(h2 > h1);
    EXPECT_TRUE(h2 >= h1);
}

TEST_F(CTimeoutHandle_UT, assignment_operatorsDifferentUnique)
{
    EXPECT_CALL(*g_mockCTimeoutMain, getSingleton()).WillOnce(Return(timeoutMain));
    EXPECT_CALL(*g_mockCTimeoutMain, getUniqueKey()).WillOnce(Return(0x234U));
    CTimeoutHandle h1(std::chrono::milliseconds(0U));
    CTimeoutHandle h2(h1);
    ++h2.m_unique_key;
    EXPECT_TRUE(h1 < h2);
    EXPECT_TRUE(h1 <= h2);
    EXPECT_TRUE(h1 <= h1);
    EXPECT_TRUE(h1 != h2);
    EXPECT_TRUE(h1 == h1);
    EXPECT_TRUE(h2 > h1);
    EXPECT_TRUE(h2 >= h1);
}
