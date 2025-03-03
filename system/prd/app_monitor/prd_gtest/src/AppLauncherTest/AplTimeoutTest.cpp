#include "prd_gtest_context.hpp"
#include "apl/Timeout.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "gtest/gtest.h"

namespace prd
{
namespace testing
{
using ::testing::DoAll;

TEST(AplTimeoutTest, InitializeFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock),
            ::testing::Return(false)));

    apl::Timeout timeout;
    timeout.set_report_flag(false);

    ASSERT_NE(timeout.initialize(server_mock), true);
}

TEST(AplTimeoutTest, StartStartingFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = true;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::Return(false));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);
    ASSERT_NE(
        timeout.start_starting_app_timeout(10, notif_mock, static_cast<void*>(&x)), true);
}

TEST(AplTimeoutTest, StartStoppingFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = true;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::Return(false));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);
    ASSERT_NE(
        timeout.start_stopping_app_timeout(10, notif_mock, static_cast<void*>(&x)), true);
}

TEST(AplTimeoutTest, CancelFails)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = true;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, cancel())
        .Times(1)
        .WillRepeatedly(::testing::Return(false));

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);
    timeout.start_starting_app_timeout(10, notif_mock, static_cast<void*>(&x));

    ASSERT_NE(timeout.cancel(), true);
}

TEST(AplTimeoutTest, InitializeStartStartingAndCancelReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = true;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, cancel()).Times(1);

    apl::Timeout timeout;

    timeout.initialize(server_mock);
    timeout.set_report_flag(is_reportig);

    // re-call it to chekc that get_new() won't be called
    ASSERT_EQ(timeout.initialize(server_mock), true);

    ////// start starting and cancel ///////////////////
    timeout.start_starting_app_timeout(10, notif_mock, static_cast<void*>(&x));

    timeout.cancel();
}

TEST(AplTimeoutTest, InitializeStartStartingAndCancelNonReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = false;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull())).Times(0);
    EXPECT_CALL(timeout_mock, cancel()).Times(0);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);

    // re-call it to chekc that get_new() won't be called
    ASSERT_EQ(timeout.initialize(server_mock), true);

    ASSERT_EQ(
        timeout.start_starting_app_timeout(10, notif_mock, static_cast<void*>(&x)), true);

    ASSERT_EQ(timeout.cancel(), true);
}

TEST(AplTimeoutTest, initializeUtilsTimeoutStartFailed)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start)
        .WillOnce(Return(true));

    Mock_ITimeoutNotificator notif_mock;
    int x = 1;

    apl::Timeout timeout;
    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(true);

    ASSERT_EQ(
        timeout.start_starting_app_timeout(10, notif_mock, static_cast<void*>(&x)), true);
}

TEST(AplTimeoutTest, InitializeStartStoppingAndCancelReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = true;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);

    // re-call it to chekc that get_new() won't be called
    ASSERT_EQ(timeout.initialize(server_mock), true);

    ////// start starting and cancel ///////////////////
    timeout.start_stopping_app_timeout(10, notif_mock, static_cast<void*>(&x));

    timeout.cancel();
}

TEST(AplTimeoutTest, InitializeStartStoppingAndCancelNonReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = false;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, cancel()).Times(1);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);

    // re-call it to chekc that get_new() won't be called
    ASSERT_EQ(timeout.initialize(server_mock), true);

    timeout.start_stopping_app_timeout(10, notif_mock, static_cast<void*>(&x));

    timeout.cancel();
}

TEST(AplTimeoutTest, InitializeStartStoppingAndExpireReportingProcess)
{
    Mock_ITimeoutServer server_mock;
    Mock_ITimeout timeout_mock;
    Mock_ITimeoutNotificator notif_mock;
    int x = 1;
    bool is_reportig = true;

    EXPECT_CALL(server_mock, get_new(::testing::NotNull()))
        .Times(1)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<0>(&timeout_mock), ::testing::Return(true)));

    EXPECT_CALL(timeout_mock, start(::testing::Ne(0U), ::testing::_, ::testing::NotNull())).Times(1);
    EXPECT_CALL(timeout_mock, cancel()).Times(0);

    apl::Timeout timeout;

    ASSERT_EQ(timeout.initialize(server_mock), true);
    timeout.set_report_flag(is_reportig);

    // re-call it to chekc that get_new() won't be called
    ASSERT_EQ(timeout.initialize(server_mock), true);

    // start starting and cancel ///////////////////
    timeout.start_stopping_app_timeout(10, notif_mock, static_cast<void*>(&x));

    timeout.timeout_expired();

    ASSERT_EQ(timeout.cancel(), true);
}
}
}