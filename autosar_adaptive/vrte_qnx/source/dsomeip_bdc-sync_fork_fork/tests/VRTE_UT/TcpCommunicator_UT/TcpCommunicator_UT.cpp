#include "tcp_communicator.h"

#include "gtest/gtest.h"
#include <thread>
#include <tuple>

void set_socket_recv_handler(std::function<void(void)> recv_handler);
void set_socket_send_handler(std::function<void(void)> send_handler);

#ifdef _QNX_
#    include <dlfcn.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
enum class e_errno_flag : uint8_t
{
    E_OK_EIO        = 0x01, // Tx/Rx successful but EIO errno is returned
    E_SLOW_LINK_UP  = 0x02, // Tx/Rx successful, during slow link up
    E_MAX_RETRY_EIO = 0x03, // Tx/Rx failed EIO errno is returned, max retries for Tx/Rx reached
    E_STOPPED_EIO   = 0x04, // Tx/Rx failed EIO errno is returned, but exited the loop because of stop
    E_NOT_OK_EBADF  = 0x05, // Tx/Rx failed EBADF errno is returned
    E_NOT_OK_EAGAIN = 0x06  // Tx/Rx failed EAGAIN errno is returned
};

class TcpCommunicatorSendTest
    : public ::testing::TestWithParam<std::tuple<int, ara::core::Vector<uint8_t>, bool, int, int>>
{
protected:
    std::shared_ptr<tcp_communicator> m_tcp_communicator = std::make_shared<tcp_communicator>();
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

class TcpCommunicatorReceiveTest
    : public ::testing::TestWithParam<std::tuple<int, uint8_t, ara::core::Vector<uint8_t>, int, int>>
{
protected:
    std::shared_ptr<tcp_communicator> m_tcp_communicator = std::make_shared<tcp_communicator>();
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

class TcpCommunicatorReceiveTestResizeFail : public ::testing::Test
{
protected:
    std::shared_ptr<tcp_communicator> m_tcp_communicator = std::make_shared<tcp_communicator>();
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/**
 * \test Tests the behavior of send_message()
 *
 * Expected:
 * - Return values are correct
 */
TEST_P(TcpCommunicatorSendTest, SendMessage)
{
    // initialize parameters for getting the passed parameters
    ara::core::Vector<uint8_t> tx_msg;
    int fd, expected_errno, param_count;
    bool expected_return{false}, actual_return{false};
    std::tie(fd, tx_msg, expected_return, expected_errno, param_count) = GetParam();

    // initialize test parameters for send_message
    const ara::core::String addr = "127.0.0.1";
    const int port               = 7000;
    errno                        = 0; // initialize errno, to detect if any error will occur in send() stub

    if (tx_msg[0] == (uint8_t)e_errno_flag::E_STOPPED_EIO)
    {
        set_socket_send_handler([this]() { m_tcp_communicator->stop(); });
        actual_return = m_tcp_communicator->send_message(std::move(tx_msg), addr, port, fd);
    }
    else
    {
        actual_return = m_tcp_communicator->send_message(std::move(tx_msg), addr, port, fd);
    }

    EXPECT_EQ(expected_return, actual_return);
    EXPECT_EQ(expected_errno, errno);
}

/**
 * \test Tests the behavior of receive_message()
 *
 * Expected:
 * - Return values are correct
 */
TEST_P(TcpCommunicatorReceiveTest, ReceiveMessage)
{
    // initialize parameters for getting the passed parameters
    uint8_t buffer;
    int fd, expected_errno, param_count;
    ara::core::Vector<uint8_t> expected_rx_msg;
    std::tie(fd, buffer, expected_rx_msg, expected_errno, param_count) = GetParam();
    // initialize actual_rx_msg to use the e_errno_flag
    ara::core::Vector<uint8_t> actual_rx_msg{buffer};

    // actual_rx_msg is resized to expected_rx_msg to match the length
    actual_rx_msg.resize(expected_rx_msg.size());

    // initialize test parameters for receive_message
    const ara::core::String addr = "127.0.0.1";
    const int port               = 7000;
    ip_endpoint_t endpoint       = std::make_pair(addr, port);
    errno                        = 0; // initialize errno, to detect if any error will occur in recvfrom() stub

    if (buffer == (uint8_t)e_errno_flag::E_STOPPED_EIO)
    {
        set_socket_recv_handler([this]() { m_tcp_communicator->stop(); });
        m_tcp_communicator->receive_message(actual_rx_msg, fd, endpoint);
    }
    else
    {
        m_tcp_communicator->receive_message(actual_rx_msg, fd, endpoint);
    }

    EXPECT_EQ(expected_rx_msg, actual_rx_msg);
    EXPECT_EQ(expected_errno, errno);
}

#ifdef _QNX_
/**
 * \test Tests the behavior of receive_message() when resize() function fails
 * 
 * Expected:
 * - Throw std::bad_alloc exception if success is greater than allocation limit
 */
TEST_F(TcpCommunicatorReceiveTestResizeFail, ReceiveMessageBadAlloc)
{
    int fd = 100;
    ara::core::Vector<uint8_t> rx_message;
    const ara::core::String addr = "127.0.0.1";
    const int port               = 7000;
    ip_endpoint_t endpoint       = std::make_pair(addr, port);

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 65607;
    }
    EXPECT_THROW(m_tcp_communicator->receive_message(rx_message, fd, endpoint), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(m_tcp_communicator->receive_message(rx_message, fd, endpoint));
    
}
#endif // _QNX_

/**
 * \test Tests the behavior of send_message() when transmission is successful and:
 *
 * 1. errno is 0
 * 2. errno is EIO
 * 3. errno is changed from EIO to 0 (simulation of slow link up)
 *
 * Test parameters:
 * - fd                 Socket file descriptor
 * - tx_data            Data to be sent
 * - expected_return    Expected return value
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 *
 */
INSTANTIATE_TEST_SUITE_P(
    NormalCase,
    TcpCommunicatorSendTest,
    ::testing::Values(
        // Tests normal successful transmission
        std::make_tuple(1, ara::core::Vector<uint8_t>{65}, true, 0, 0),
        // Tests successful transmission with EIO errno return
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_OK_EIO}, true, EIO, 1),
        // Tests successful transmission when errno is changed from EIO to zero during slow link up
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_SLOW_LINK_UP}, true, 0, 2)),
    [](const ::testing::TestParamInfo<TcpCommunicatorSendTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithoutErrno");
        testcase_str.push_back("WithEioErrno");
        testcase_str.push_back("SlowLinkUp");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of send_message() when transmission failed and:
 *
 * 1. errno is EBADF
 * 2. errno is EAGAIN
 * 3. errno is EIO and max retry is reached
 * 4. errno is EIO and stop() is invoked
 *
 * Test parameters:
 * - fd                 Socket file descriptor
 * - tx_data            Data to be sent
 * - expected_return    Expected return value
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 *
 */
INSTANTIATE_TEST_SUITE_P(
    ErrorCase,
    TcpCommunicatorSendTest,
    ::testing::Values(
        // Tests failed transmission with EBADF return
        std::make_tuple(-1, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_NOT_OK_EBADF}, false, EBADF, 0),
        // Tests failed transmission with EAGAIN return
        std::make_tuple(11, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_NOT_OK_EAGAIN}, false, EAGAIN, 1),
        // Tests failed transmission with EIO return when MAX_RETRY is reached
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_MAX_RETRY_EIO}, false, EIO, 2),
        // Tests failed transmission with EIO return when stop flag is called in tcp_communicator
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_STOPPED_EIO}, false, EIO, 3)),
    [](const ::testing::TestParamInfo<TcpCommunicatorSendTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithEbadfErrno");
        testcase_str.push_back("WithEagainErrno");
        testcase_str.push_back("WithEioErrnoMaxRetryReached");
        testcase_str.push_back("WithEioErrnoUponStopCall");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of receive_message() when reception is successful and:
 *
 * 1. errno is 0
 * 2. errno is EIO
 * 3. errno is changed from EIO to 0 (simulation of slow link up)
 * 4. errno is EAFNOSUPPORT
 *
 * Test parameters:
 * - fd                 Socket file descriptor
 * - buffer             Buffer for received message
 * - expected_rx_msg    Expected content of received message
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 *
 */
INSTANTIATE_TEST_SUITE_P(
    NormalCase,
    TcpCommunicatorReceiveTest,
    ::testing::Values(
        // Tests normal successful reception
        std::make_tuple(
            1,
            0,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            0,
            0),
        // Tests successful reception with EIO errno return
        std::make_tuple(
            99,
            (uint8_t)e_errno_flag::E_OK_EIO,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            EIO,
            1),
        // Tests successful transmission when errno is changed from EIO to zero during slow link up
        std::make_tuple(
            99,
            (uint8_t)e_errno_flag::E_SLOW_LINK_UP,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            0,
            2),
        // Tests successful reception but inet_ntop fails
        std::make_tuple(
            2,
            0,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            EAFNOSUPPORT,
            3)),
    [](const ::testing::TestParamInfo<TcpCommunicatorReceiveTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithoutErrno");
        testcase_str.push_back("WithEioErrno");
        testcase_str.push_back("SlowLinkUp");
        testcase_str.push_back("WithEafnosupportErrno");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of receive_message() when reception failed and:
 *
 * 1. errno is EBADF
 * 2. errno is EAGAIN
 * 3. errno is EIO and max retry is reached
 * 4. errno is EIO and stop() is invoked
 *
 * Test parameters:
 * - fd                 Socket file descriptor
 * - buffer             Buffer for received message
 * - expected_rx_msg    Expected content of received message
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 *
 */
INSTANTIATE_TEST_SUITE_P(
    ErrorCase,
    TcpCommunicatorReceiveTest,
    ::testing::Values(
        // Tests failed reception with EBADF errno return
        std::make_tuple(-1, (uint8_t)e_errno_flag::E_NOT_OK_EBADF, ara::core::Vector<uint8_t>{}, EBADF, 0),
        // Tests failed reception with EAGAIN return
        std::make_tuple(11, (uint8_t)e_errno_flag::E_NOT_OK_EAGAIN, ara::core::Vector<uint8_t>{}, EAGAIN, 1),
        // Tests failed reception with EIO return when MAX_RETRY is reached
        std::make_tuple(99, (uint8_t)e_errno_flag::E_MAX_RETRY_EIO, ara::core::Vector<uint8_t>{}, EIO, 2),
        // Tests failed reception with EIO errno return
        std::make_tuple(99, (uint8_t)e_errno_flag::E_STOPPED_EIO, ara::core::Vector<uint8_t>{}, EIO, 3)),
    [](const ::testing::TestParamInfo<TcpCommunicatorReceiveTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithEbadfErrno");
        testcase_str.push_back("WithEagainErrno");
        testcase_str.push_back("WithEioErrnoMaxRetryReached");
        testcase_str.push_back("WithEioErrnoUponStopCall");
        return testcase_str[std::get<4>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
