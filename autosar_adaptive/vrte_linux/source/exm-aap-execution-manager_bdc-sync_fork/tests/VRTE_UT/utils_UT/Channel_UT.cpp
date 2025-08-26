//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Channel_UT.cpp
/// @brief     UTILS Test Cases for Channels
/// @copyright Robert Bosch GmbH  2019
/// @author    Christopher Serr
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "gtest/gtest.h"
#include "utils/Channel.hpp"
#include "mocks/Mock_IChannelMessage.hpp"
#include "TestMacros.hpp"
#include <unistd.h>
#include <fcntl.h>

namespace exm
{
namespace testing
{
/// @brief Fixture for Channel unit testing
///
/// @page Channel_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Channel_UT
///      :id: TS_UT_Channel
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///
///      **Test Scope**
///
///          This test is focusing on Channel class.
///
///      **Test Design**
///
///          Google test for Channel class.
///
///      **Test cases**
///
///      .. doxygenpage:: Channel_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Channel_UT
/// @brief
///
class Channel_UT : public ::testing::Test
{
public:
    /// @brief Component Under Test
    Channel sender;
    Channel receiver;
    /// \brief File descriptor to set up pipe for communication.
    int fds_1[2];
    /// \brief File descriptor to set up pipe for communication.
    int fds_2[2];

    Mock_IChannelMessage message;

    virtual void SetUp() override
    {
        int32_t rv = pipe(fds_1);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_1[0], F_SETFL, fcntl(fds_1[0], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_1[1], F_SETFL, fcntl(fds_1[1], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);
        rv = pipe(fds_2);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_2[0], F_SETFL, fcntl(fds_2[0], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);
        rv = fcntl(fds_2[1], F_SETFL, fcntl(fds_2[1], F_GETFL) | O_NONBLOCK);
        ASSERT_EQ(rv, 0);

        StdReturnType result = receiver.Init(fds_1[0], fds_2[1]);
        ASSERT_EQ(result, StdReturnType::OK);
        result = sender.Init(fds_2[0], fds_1[1], false);
        ASSERT_EQ(result, StdReturnType::OK);
    }

    virtual void TearDown() override
    {
        int32_t rv = close(fds_1[0]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_1[1]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_2[0]);
        EXPECT_EQ(rv, 0);
        rv = close(fds_2[1]);
        EXPECT_EQ(rv, 0);
    }
};

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Sending Null Messages Fails**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, SendingNullMessagesFails) { EXPECT_ERR(sender.SendMessage(nullptr)); }

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Sending Unprepared Message**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsSendingUnpreparedMessage)
{
    EXPECT_CALL(message, PrepareMessage())
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(sender.SendMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Sending To Closed Pipe Fails**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, SendingToClosedPipeFails)
{
    int fds_closed[2];
    ASSERT_EQ(pipe(fds_closed), 0);
    ASSERT_OK(sender.Init(fds_2[0], fds_closed[1]));
    ASSERT_EQ(close(fds_closed[0]), 0);
    ASSERT_EQ(close(fds_closed[1]), 0);

    const uint8_t buf[] = { 1, 2, 3, 4 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_ERR(sender.SendMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Sends Prepared Message**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, SendsPreparedMessage)
{
    const uint8_t buf[] = { 1, 2, 3, 4 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_OK(sender.SendMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reading Null Messages Fails**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, ReadingNullMessagesFails) { EXPECT_ERR(sender.ReadNextMessage(nullptr)); }

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Reading From Closed Pipe Fails**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, ReadingFromClosedPipeFails)
{
    int fds_closed[2];
    ASSERT_EQ(pipe(fds_closed), 0);
    ASSERT_OK(receiver.Init(fds_closed[0], fds_2[1]));
    ASSERT_EQ(close(fds_closed[0]), 0);
    ASSERT_EQ(close(fds_closed[1]), 0);

    uint8_t buf[] = { 0, 0, 0, 0 };
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_ERR(receiver.ReadNextMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails When Reading Too Little**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsWhenReadingTooLittle)
{
    const uint8_t sendBuf[] = { 1 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = { 0, 0, 0, 0 };
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_ERR(receiver.ReadNextMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails When Failing To Parse Header**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsWhenFailingToParseHeader)
{
    const uint8_t sendBuf[] = { 1, 2, 3, 4 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = { 0, 0, 0, 0 };
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_CALL(message, ParseHeader()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_ERR(receiver.ReadNextMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails When Reading Payload But Pipe Is Closed**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsWhenReadingPayloadButPipeIsClosed)
{
    struct Pipes
    {
        int fds[2];

        void CloseAll()
        {
            ASSERT_EQ(close(fds[0]), 0);
            ASSERT_EQ(close(fds[1]), 0);
        }
    };

    Pipes pipes;
    ASSERT_EQ(pipe(pipes.fds), 0);
    ASSERT_OK(sender.Init(fds_2[0], pipes.fds[1]));
    ASSERT_OK(receiver.Init(pipes.fds[0], fds_2[1]));

    const uint8_t sendBuf[] = { 1, 2, 3, 4 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = { 0, 0, 0, 0 };
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_CALL(message, ParseHeader()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetPayloadBuffer())
        .WillRepeatedly(::testing::DoAll(
            ::testing::InvokeWithoutArgs(&pipes, &Pipes::CloseAll), ::testing::Return(buf)));
    EXPECT_CALL(message, GetPayloadSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_ERR(receiver.ReadNextMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails When Reading Payload That Is Too Small**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsWhenReadingPayloadThatIsTooSmall)
{
    const uint8_t sendBuf[] = { 1, 2, 3, 4, 5, 6 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = { 0, 0, 0, 0 };
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_CALL(message, ParseHeader()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetPayloadBuffer()).WillOnce(::testing::Return(buf));
    EXPECT_CALL(message, GetPayloadSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_ERR(receiver.ReadNextMessage(&message));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successfully Sends And Receives Message**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, SuccessfullySendsAndReceveivesMessage)
{
    const uint8_t sendBuf[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = { 0, 0, 0, 0 };
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_CALL(message, ParseHeader()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetPayloadBuffer()).WillOnce(::testing::Return(buf));
    EXPECT_CALL(message, GetPayloadSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_OK(receiver.ReadNextMessage(&message));

    EXPECT_EQ(buf[0], 5);
    EXPECT_EQ(buf[1], 6);
    EXPECT_EQ(buf[2], 7);
    EXPECT_EQ(buf[3], 8);
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Waits For New Data**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, WaitsForNewData)
{
    const uint8_t sendBuf[] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    EXPECT_OK(receiver.WaitForNewData(0u));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails If Waiting Takes Too Long**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsIfWaitingTakesTooLong) { EXPECT_ERR(receiver.WaitForNewData(0u)); }

} // namespace testing
} // namespace exm
