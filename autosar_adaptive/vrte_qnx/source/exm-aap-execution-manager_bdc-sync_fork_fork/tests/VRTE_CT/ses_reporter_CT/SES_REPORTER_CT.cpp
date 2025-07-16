//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      SES_REPORTER_CT.cpp
/// @brief     Component test for the ISesReporter.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Yuki Yasui
//==============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "utils/TimeoutServer.hpp"
#include "SesReporter.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include <iostream>

namespace exm
{
namespace testing
{

class SesReporter_CT : public ::testing::Test
{

public:
    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }

    /*! \brief SesReporter_CT Test Constructor
     *
     */
    SesReporter_CT()
    {}
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        StdReturnType rv = StdReturnType::OK;

        rv = timeoutServer.cancel();
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = timeoutServer.Join();
        ASSERT_EQ(rv, StdReturnType::OK);
        
        int retVal = system(std::string("rm /tmp/reportCheckpoint_call_count_*").c_str());
        (void)retVal;
    }

    ses::SesReporter sesReporter{};

    static constexpr uint32_t MAXTIMEOUTS = exm::utils::PROCESS_MAX + 1U;
    static constexpr uint32_t POLLING_MS = exm::utils::DEFAULT_POLLING_TIME;
    utils::TimeoutServer<MAXTIMEOUTS> timeoutServer{POLLING_MS};
};

TEST_F(SesReporter_CT, StartSesReporter_basic)
{
    uint32_t time =  400U;
    struct stat buffer;
    auto result = timeoutServer.Start(time,&sesReporter);
    ASSERT_EQ(result, StdReturnType::OK);

    sleep(10);

    // get number of calls per 10 second when not enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_0").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_10").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_20").c_str(), &buffer), 0);

    sesReporter.enableNotification();

    sleep(1);

    // get number of calls per second when enabled
    ASSERT_EQ(stat(std::string("/tmp/reportCheckpoint_call_count_0").c_str(), &buffer), 0);

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_EQ(stat(std::string("/tmp/reportCheckpoint_call_count_10").c_str(), &buffer), 0);

    sesReporter.disableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_20").c_str(), &buffer), 0);
}

TEST_F(SesReporter_CT, enableNotification_twice)
{
    uint32_t time =  400U;
    struct stat buffer;
    auto result = timeoutServer.Start(time,&sesReporter);
    ASSERT_EQ(result, StdReturnType::OK);

    sleep(15);

    // get number of calls per 15 second when not enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_0").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_10").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_20").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_30").c_str(), &buffer), 0);

    sesReporter.enableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_EQ(stat(std::string("/tmp/reportCheckpoint_call_count_10").c_str(), &buffer), 0);

    sesReporter.enableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_EQ(stat(std::string("/tmp/reportCheckpoint_call_count_20").c_str(), &buffer), 0);

    sesReporter.disableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_30").c_str(), &buffer), 0);
}

TEST_F(SesReporter_CT, disableNotification_twice)
{
    uint32_t time =  400U;
    struct stat buffer;
    auto result = timeoutServer.Start(time,&sesReporter);
    ASSERT_EQ(result, StdReturnType::OK);

    sleep(15);

    // get number of calls per 15 second when not enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_0").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_10").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_20").c_str(), &buffer), 0);
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_30").c_str(), &buffer), 0);

    sesReporter.enableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_EQ(stat(std::string("/tmp/reportCheckpoint_call_count_10").c_str(), &buffer), 0);

    sesReporter.disableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_20").c_str(), &buffer), 0);

    sesReporter.disableNotification();

    sleep(6);

    // get number of calls per 6 second when enabled
    ASSERT_NE(stat(std::string("/tmp/reportCheckpoint_call_count_30").c_str(), &buffer), 0);
}

} // namespace testing
} // namespace exm
