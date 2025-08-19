//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      Channel_UT.cpp
/// @brief     UTILS Test Cases for Channels
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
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
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This test is focusing on Channel class.
///
///      **Test Design**
///
///         Google test for Channel class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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
TEST_F(Channel_UT, SendingNullMessagesFails)
{
    EXPECT_ERR(sender.SendMessage(nullptr));
}

/// @page Channel_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Sending Unprepared Message**
///
/// @endverbatim
/// @}
TEST_F(Channel_UT, FailsSendingUnpreparedMessage)
{
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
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

    const uint8_t buf[] = {1, 2, 3, 4};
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
    const uint8_t buf[] = {1, 2, 3, 4};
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
TEST_F(Channel_UT, ReadingNullMessagesFails)
{
    EXPECT_ERR(sender.ReadNextMessage(nullptr));
}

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

    uint8_t buf[] = {0, 0, 0, 0};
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
    const uint8_t sendBuf[] = {1};
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = {0, 0, 0, 0};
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
    const uint8_t sendBuf[] = {1, 2, 3, 4};
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = {0, 0, 0, 0};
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

    const uint8_t sendBuf[] = {1, 2, 3, 4};
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = {0, 0, 0, 0};
    EXPECT_CALL(message, GetHeaderBuffer()).WillRepeatedly(::testing::Return(buf));
    EXPECT_CALL(message, GetHeaderSize()).WillRepeatedly(::testing::Return(sizeof(buf)));
    EXPECT_CALL(message, ParseHeader()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetPayloadBuffer())
            .WillRepeatedly(::testing::DoAll(::testing::InvokeWithoutArgs(&pipes, &Pipes::CloseAll), ::testing::Return(buf)));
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
    const uint8_t sendBuf[] = {1, 2, 3, 4, 5, 6};
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = {0, 0, 0, 0};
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
    const uint8_t sendBuf[] = {1, 2, 3, 4, 5, 6, 7, 8};
    EXPECT_CALL(message, PrepareMessage()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(message, GetMessage()).WillRepeatedly(::testing::Return(sendBuf));
    EXPECT_CALL(message, GetMessageSize()).WillRepeatedly(::testing::Return(sizeof(sendBuf)));
    EXPECT_OK(sender.SendMessage(&message));

    uint8_t buf[] = {0, 0, 0, 0};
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
    const uint8_t sendBuf[] = {1, 2, 3, 4, 5, 6, 7, 8};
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
TEST_F(Channel_UT, FailsIfWaitingTakesTooLong)
{
    EXPECT_ERR(receiver.WaitForNewData(0u));
}

} // namespace testing
} // namespace exm
