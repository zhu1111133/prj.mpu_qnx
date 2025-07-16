#include "protocol_handler.h"

#include "gtest/gtest.h"
#include <chrono>

namespace ara
{
namespace com
{
namespace someip
{
int freeaddrinfo_seterrno;
int setsockopt_seterrno;

namespace testing
{
class ProtocolHandlerTest : public ::testing::Test
{
protected:
    std::shared_ptr<protocol_handler> m_protocol_handler = std::make_shared<protocol_handler>();
    virtual void SetUp() override
    {
        freeaddrinfo_seterrno = 0;
        setsockopt_seterrno   = 0;
        errno                 = 0;
        reset_bind_poll_state();
    }

    void reset_bind_poll_state()
    {
        const int socket_fd{143}; // special value will (re)set bind_poll_state = 0;
        ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
        // timeout pre-expired, no need to retry, we just reset bind_poll_state.
        socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(0), std::chrono::milliseconds(10)};
        socket_op_poll_t timeout_polling = timeout_polling_s;
        bool is_multicast{false};
        int return_value{-1};
        return_value = m_protocol_handler->bind_socket(socket_fd,
                                                       endpoint_info.first,
                                                       endpoint_info.second,
                                                       timeout_polling,
                                                       is_multicast);
        EXPECT_EQ(-2, return_value);
    }

    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests that the return value of accept_socket is not equal to -1 on success
///
/// Expected:
/// - peer_fd is not equal to -1
///
TEST_F(ProtocolHandlerTest, AcceptSocketSuccess)
{
    // Test Parameters
    int fd{1}; // values > 0 will return success in accept() stub
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    // Call accept_socket
    int peer_fd = m_protocol_handler->accept_socket(fd, addr);

    EXPECT_NE(-1, peer_fd);
}

///
/// @brief Tests that the return value of accept_socket is equal to -1 on failure
///
/// Expected:
/// - peer_fd is equal to -1
///
TEST_F(ProtocolHandlerTest, AcceptSocketFail)
{
    // Test Parameters
    int fd{-1}; // values < 0 will return failure in accept() stub
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    // Call accept_socket
    int peer_fd = m_protocol_handler->accept_socket(fd, addr);

    EXPECT_EQ(-1, peer_fd);
}

///
/// @brief Tests that strerror_r() raises an error if accept() stub returns an invalid error number
///
/// Expected:
/// - peer_fd is equal to -1
///
TEST_F(ProtocolHandlerTest, AcceptSocketFailWithInvalidErrno)
{
    // Test Parameters
    int fd{0}; // values == 0 will return an invalid error number in accept() stub
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));

    // Call accept_socket
    int peer_fd = m_protocol_handler->accept_socket(fd, addr);

    EXPECT_EQ(-1, peer_fd);
}

///
/// @brief Tests that the return value of close_socket is equal to 0 when using a file descriptor with a value of -1
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, CloseSocketUnusedFileDescriptor)
{
    // Test Parameters
    const int socket_fd{-1}; // fd with value of -1 will return 0 since it is detected that no sockets are to be closed
    int return_value{0};

    // Attempt to close socket
    return_value = m_protocol_handler->close_socket(socket_fd);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of close_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, CloseSocketSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // fd with value > 0 will return success in close() stub
    int return_value{0};

    // Attempt to close socket
    return_value = m_protocol_handler->close_socket(socket_fd);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of close_socket is not equal to 0 on failure
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, CloseSocketFail)
{
    // Test Parameters
    const int socket_fd{0}; // fd with value <= 0 and not equal to -1 will return failure in close() stub
    int return_value{0};

    // Attempt to close socket
    return_value = m_protocol_handler->close_socket(socket_fd);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that the return value of listento_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, ListenToSocketSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // fd with value > 0 will return success in listen() stub
    int return_value{0};

    // Attempt to listen to socket
    return_value = m_protocol_handler->listento_socket(socket_fd);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of listento_socket is not equal to 0 on failure
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, ListenToSocketFail)
{
    // Test Parameters
    const int socket_fd{-1}; // fd with value < 0 will return failure in listen() stub
    int return_value{0};

    // Attempt to listen to socket
    return_value = m_protocol_handler->listento_socket(socket_fd);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that strerror_r() raises an error if listen() stub returns an invalid error number
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, ListenToSocketFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0}; // fd with value == 0 will return an invalid error number in listen() stub
    int return_value{0};

    // Attempt to listen to socket
    return_value = m_protocol_handler->listento_socket(socket_fd);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that the return value of connect_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, ConnectSocketSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // fd with value > 0 will return success in connect() stub
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    int return_value{0};

    // Attempt to connect socket
    return_value = m_protocol_handler->connect_socket(socket_fd,
                                                      endpoint_info.first,
                                                      endpoint_info.second,
                                                      timeout_polling);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of connect_socket is not equal to 0 on failure
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, ConnectSocketFail)
{
    // Test Parameters
    const int socket_fd{-1}; // fd with value < 0 will return failure in connect() stub
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    int return_value{0};

    // Attempt to connect socket
    return_value = m_protocol_handler->connect_socket(socket_fd,
                                                      endpoint_info.first,
                                                      endpoint_info.second,
                                                      timeout_polling);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that strerror_r() raises an error if connect() stub returns an invalid error number
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, ConnectSocketFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0}; // fd with value == 0 will return an invalid error number in connect() stub
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    int return_value{0};

    // Attempt to connect socket
    return_value = m_protocol_handler->connect_socket(socket_fd,
                                                      endpoint_info.first,
                                                      endpoint_info.second,
                                                      timeout_polling);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that the return value of shutdown_socket is equal to -1 when file descriptor is less than or equal to zero
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, ShutdownSocketInvalidFileDescriptor)
{
    // Test Parameters
    const int socket_fd{0}; // fd with value <= 0 will return failure in shutdown() stub
    int return_value{0};

    // Attempt to shutdown_socket socket
    return_value = m_protocol_handler->shutdown_socket(socket_fd);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that the return value of shutdown_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, ShutdownSocketSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // fd with value > 0 and < 11 will return success in shutdown() stub
    int return_value{0};

    // Attempt to shutdown_socket socket
    return_value = m_protocol_handler->shutdown_socket(socket_fd);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of shutdown_socket is equal to -1 on failure
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, ShutdownSocketFail)
{
    // Test Parameters
    const int socket_fd{11}; // fd with value > 10 will return failure in shutdown() stub for branch coverage
    int return_value{0};

    // Attempt to shutdown_socket socket
    return_value = m_protocol_handler->shutdown_socket(socket_fd);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that the return value of create_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, CreateSocketSuccess)
{
    // Test Parameters
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    bool is_tcp{true}; // a TCP socket will return success in socket() stub
    int return_value{-1};

    // Attempt to create_socket socket
    return_value = m_protocol_handler->create_socket(endpoint_info.first, endpoint_info.second, is_tcp);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of create_socket is equal to -1 on failure
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, CreateSocketFail)
{
    // Test Parameters
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    bool is_tcp{false}; // a UDP socket will return failure in socket() stub
    int return_value{0};

    // Attempt to create_socket socket
    return_value = m_protocol_handler->create_socket(endpoint_info.first, endpoint_info.second, is_tcp);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that the return value of create_socket is equal to -1 when getaddrinfo sets a null pointer
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, CreateSocketGetAddrInfoFail)
{
    // Test Parameters
    ip_endpoint_t endpoint_info{"192.168.1.10", 0};
    bool is_tcp{true}; // a TCP socket will return success in socket() stub
    int return_value{0};

    // Attempt to create_socket socket
    return_value = m_protocol_handler->create_socket(endpoint_info.first, endpoint_info.second, is_tcp);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that strerror_r() raises an error if freeaddrinfo() stub returns an invalid error number
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, CreateSocketFailWithInvalidErrno)
{
    // Test Parameters
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    bool is_tcp{false}; // a UDP socket will return failure in socket() stub
    int return_value{0};
    freeaddrinfo_seterrno = 1234; // errno with value != 0 will return an invalid error number in freeaddrinfo() stub

    // Attempt to create_socket socket
    return_value = m_protocol_handler->create_socket(endpoint_info.first, endpoint_info.second, is_tcp);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests successful polling mechanism for bind_socket
///
/// Expected:
/// - return_value is equal to 0 because bind finally returns after 0 after several errors.
///
TEST_F(ProtocolHandlerTest, BindSocketPollingSuccess)
{
    // Test Parameters
    const int socket_fd{42}; // special value will trigger several error returns and finally success in bind.
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(200), std::chrono::milliseconds(20)};
    socket_op_poll_t timeout_polling = timeout_polling_s;
    bool is_multicast{false};
    int return_value{-1};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);
    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests unsuccessful polling mechanism for bind_socket
///
/// Expected:
/// - return_value is equal to error count
///
TEST_F(ProtocolHandlerTest, BindSocketPollingFail)
{
    // Test Parameters
    const int socket_fd{43}; // special value will trigger several error returns and finally fail returning the max
                             // value reached of bind_poll_state variable from bind stub.
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(200), std::chrono::milliseconds(20)};
    socket_op_poll_t timeout_polling = timeout_polling_s;
    bool is_multicast{false};
    int return_value{-1};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);
    // Max value == error count reached by bind_poll_state after errors.
    EXPECT_EQ(5, return_value);
    // errno value is the last in the error array from the bind() stub.
    EXPECT_EQ(errno, ENOTSOCK);
}

///
/// @brief Tests that the return value of bind_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, BindSocketUnicastSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // a value > 0 will result into success for bind() stub
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(200), std::chrono::milliseconds(50)};
    socket_op_poll_t timeout_polling = timeout_polling_s;
    bool is_multicast{false};
    int return_value{-1};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of bind_socket is less than 0 on failure
///
/// Expected:
/// - return_value is less than 0
///
TEST_F(ProtocolHandlerTest, BindSocketUnicastFail)
{
    // Test Parameters
    const int socket_fd{-1}; // a value < 0 will result into failure for bind() stub
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    bool is_multicast{false};
    int return_value{0};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);

    EXPECT_LT(return_value, 0);
}

///
/// @brief Tests that strerror_r() raises an error if bind() stub returns an invalid error number
///
/// Expected:
/// - return_value is less than 0
///
TEST_F(ProtocolHandlerTest, BindSocketUnicastFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{-2}; // a value == -2 will return an invalid error number in bind() stub
    ip_endpoint_t endpoint_info{"192.168.1.10", 8001};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    bool is_multicast{false};
    int return_value{0};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);

    EXPECT_LT(return_value, 0);
}

///
/// @brief Tests that the return value of bind_socket for multicast address is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, BindSocketMulticastSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // a value > 0 will result into success for bind() stub
    ip_endpoint_t endpoint_info{"224.244.224.241", 30490};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    bool is_multicast{true};
    int return_value{-1};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of bind_socket for multicast address is equal to -1 on failure
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, BindSocketMulticastFail)
{
    // Test Parameters
    const int socket_fd{0}; // a value >= 0 will result into success for bind() stub but a value of 0 will result into
                            // failure for setsockopt() stub
    ip_endpoint_t endpoint_info{"224.244.224.241", 30490};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    bool is_multicast{true};
    int return_value{0};

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, BindSocketMulticastFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0}; // a value >= 0 will result into success for bind() stub but a value of 0 will result into
                            // failure for setsockopt() stub
    ip_endpoint_t endpoint_info{"224.244.224.241", 30490};
    socket_op_poll_t timeout_polling{std::chrono::steady_clock::now() + std::chrono::milliseconds(200),
                                     std::chrono::milliseconds(50)};
    bool is_multicast{true};
    int return_value{0};
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub

    // Attempt to bind_socket socket
    return_value = m_protocol_handler->bind_socket(socket_fd,
                                                   endpoint_info.first,
                                                   endpoint_info.second,
                                                   timeout_polling,
                                                   is_multicast);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that the return value of reset_socket when setsockopt fails is equal to -1
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, ResetSocketSetSockOptFail)
{
    // Test Parameters
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt stub()
    int return_value{0};

    // Attempt to reset_socket socket
    return_value = m_protocol_handler->reset_socket(socket_fd);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - return_value is equal to -1
///
TEST_F(ProtocolHandlerTest, ResetSocketSetSockOptFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt stub()
    int return_value{0};
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub

    // Attempt to reset_socket socket
    return_value = m_protocol_handler->reset_socket(socket_fd);

    EXPECT_EQ(-1, return_value);
}

///
/// @brief Tests that the return value of reset_socket is equal to 0 on success
///
/// Expected:
/// - return_value is equal to 0
///
TEST_F(ProtocolHandlerTest, ResetSocketSuccess)
{
    // Test Parameters
    const int socket_fd{1}; // a value > 0 will result into success for close() stub
    int return_value{-1};

    // Attempt to reset_socket socket
    return_value = m_protocol_handler->reset_socket(socket_fd);

    EXPECT_EQ(0, return_value);
}

///
/// @brief Tests that the return value of reset_socket is not equal to 0 on failure
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, ResetSocketFail)
{
    // Test Parameters
    const int socket_fd{11}; // a value > 10 will result into failure for close() stub for branch coverage
    int return_value{0};

    // Attempt to reset_socket socket
    return_value = m_protocol_handler->reset_socket(socket_fd);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - return_value is not equal to 0
///
TEST_F(ProtocolHandlerTest, ResetSocketFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0};     // values == 0 will return an invalid error number in setsockopt() stub
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub
    int return_value{0};

    // Attempt to reset_socket socket
    return_value = m_protocol_handler->reset_socket(socket_fd);

    EXPECT_NE(0, return_value);
}

///
/// @brief Tests that set_socket_timeout succeeds if fd is >= 1
///
/// Expected:
/// - errno is equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketTimeoutSuccess)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{1}; // a value >= 1 will result into success for setsockopt() stub

    m_protocol_handler->set_socket_timeout(socket_fd);

    EXPECT_EQ(0, errno);
}

///
/// @brief Tests that set_socket_timeout fails if fd is == -1
///
/// Expected:
/// - errno is not equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketTimeoutFail)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt() stub

    m_protocol_handler->set_socket_timeout(socket_fd);

    EXPECT_NE(0, errno);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - errno is equal to 1234
///
TEST_F(ProtocolHandlerTest, SetSocketTimeoutFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0};     // values == 0 will return an invalid error number in setsockopt() stub
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub

    m_protocol_handler->set_socket_timeout(socket_fd);

    EXPECT_EQ(1234, errno);
}

///
/// @brief Tests that set_socket_timeout succeeds if fd is >= 1
///
/// Expected:
/// - errno is equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketRxBufferSizeSuccess)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{1}; // a value >= 1 will result into success for setsockopt() stub
    int buf_len{1024};

    m_protocol_handler->set_socket_rx_buffer_size(socket_fd, buf_len);

    EXPECT_EQ(0, errno);
}

///
/// @brief Tests that set_socket_timeout fails if fd is == -1
///
/// Expected:
/// - errno is not equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketRxBufferSizeFail)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt() stub
    int buf_len{1024};

    m_protocol_handler->set_socket_rx_buffer_size(socket_fd, buf_len);

    EXPECT_NE(0, errno);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - errno is equal to 1234
///
TEST_F(ProtocolHandlerTest, SetSocketRxBufferSizeFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0}; // values == 0 will return an invalid error number in setsockopt() stub
    int buf_len{1024};

    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub
    m_protocol_handler->set_socket_rx_buffer_size(socket_fd, buf_len);

    EXPECT_EQ(1234, errno);
}

///
/// @brief Tests that set_socket_timeout succeeds if fd is >= 1
///
/// Expected:
/// - errno is equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketMulticastIfSuccess)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{1}; // a value >= 1 will result into success for setsockopt() stub
    bool multicast_loop{true};
    ara::core::String multicast_addr{"224.255.255.255"};

    m_protocol_handler->set_socket_multicast_if(socket_fd, multicast_addr, multicast_loop);

    EXPECT_EQ(0, errno);
}

///
/// @brief Tests that set_socket_timeout fails if fd is == -1
///
/// Expected:
/// - errno is not equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketMulticastIfFail)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt() stub
    ara::core::String multicast_addr{"224.255.255.255"};
    bool multicast_loop{true};

    m_protocol_handler->set_socket_multicast_if(socket_fd, multicast_addr, multicast_loop);

    EXPECT_NE(0, errno);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - errno is equal to 1234
///
TEST_F(ProtocolHandlerTest, SetSocketMulticastIfFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0}; // values == 0 will return an invalid error number in setsockopt() stub
    ara::core::String multicast_addr{"224.255.255.255"};
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub
    bool multicast_loop{true};

    m_protocol_handler->set_socket_multicast_if(socket_fd, multicast_addr, multicast_loop);

    EXPECT_EQ(1234, errno);
}

///
/// @brief Tests that set_socket_ipv4_ttl succeeds if fd is >= 1
///
/// Expected:
/// - errno is equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketIpv4TtlSuccess)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{1}; // a value >= 1 will result into success for setsockopt() stub
    const uint8_t ip_ttl{5};

    m_protocol_handler->set_socket_ipv4_ttl(socket_fd, ip_ttl);
    EXPECT_EQ(0, errno);
}

///
/// @brief Tests that set_socket_ipv4_ttl fails if fd is == -1
///
/// Expected:
/// - errno is not equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketIpv4TtlFail)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt() stub
    const uint8_t ip_ttl{5};

    m_protocol_handler->set_socket_ipv4_ttl(socket_fd, ip_ttl);
    EXPECT_NE(0, errno);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - errno is equal to 1234
///
TEST_F(ProtocolHandlerTest, SetSocketIpv4TtlFailWithInvalidErrno)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{0}; // values == 0 will return an invalid error number in setsockopt() stub
    const uint8_t ip_ttl{5};
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub

    m_protocol_handler->set_socket_ipv4_ttl(socket_fd, ip_ttl);
    EXPECT_EQ(1234, errno);
}

///
/// @brief Tests that set_socket_ipv4_multicast_ttl succeeds if fd is >= 1
///
/// Expected:
/// - errno is equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketIpv4MulticastTtlSuccess)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{1}; // a value >= 1 will result into success for setsockopt() stub
    const uint8_t ip_ttl{5};

    m_protocol_handler->set_socket_ipv4_multicast_ttl(socket_fd, ip_ttl);
    EXPECT_EQ(0, errno);
}

///
/// @brief Tests that set_socket_ipv4_multicast_ttl fails if fd is == -1
///
/// Expected:
/// - errno is not equal to 0
///
TEST_F(ProtocolHandlerTest, SetSocketIpv4MulticastTtlFail)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{-1}; // a value == -1 will result into failure for setsockopt() stub
    const uint8_t ip_ttl{5};

    m_protocol_handler->set_socket_ipv4_multicast_ttl(socket_fd, ip_ttl);
    EXPECT_NE(0, errno);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - errno is equal to 1234
///
TEST_F(ProtocolHandlerTest, SetSocketIpv4MulticastTtlFailWithInvalidErrno)
{
    // Test Parameters
    const int socket_fd{0}; // values == 0 will return an invalid error number in setsockopt() stub
    const uint8_t ip_ttl{5};
    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub

    m_protocol_handler->set_socket_ipv4_multicast_ttl(socket_fd, ip_ttl);
    EXPECT_EQ(1234, errno);
}

/// @addtogroup ProtocolHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProtocolHandler
///     :id: TS_UT_ProtocolHandler_SetSocketVlanPrioritySuccess
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests that set_socket_vlan_priority succeeds when socket fd >= 1
///
///     **Expected Result:**
///
///     - errno is equal to 0
///
/// @endverbatim
TEST_F(ProtocolHandlerTest, SetSocketVlanPrioritySuccess)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{1}; // a value >= 1 will result into success for setsockopt() stub
#ifdef _QNX_
    unsigned char priority{0};
#else
    int priority{0};
#endif

    m_protocol_handler->set_socket_vlan_priority(socket_fd, priority);
    EXPECT_EQ(0, errno);
}

/// @addtogroup ProtocolHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProtocolHandler
///     :id: TS_UT_ProtocolHandler_SetSocketVlanPriorityFail
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests that set_socket_vlan_priority succeeds when socket fd < 1
///
///     **Expected Result:**
///
///     - errno is not equal to 0
///
/// @endverbatim
TEST_F(ProtocolHandlerTest, SetSocketVlanPriorityFail)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{-1}; // a value < 1 will result into failure for setsockopt() stub
#ifdef _QNX_
    unsigned char priority{0};
#else
    int priority{0};
#endif

    m_protocol_handler->set_socket_vlan_priority(socket_fd, priority);
    EXPECT_NE(0, errno);
}

///
/// @brief Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
/// Expected:
/// - errno is equal to 1234
///
TEST_F(ProtocolHandlerTest, SetSocketVlanPriorityFailWithInvalidErrno)
{
    // Test Parameters
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{0}; // values == 0 will return an invalid error number in setsockopt() stub
#ifdef _QNX_
    unsigned char priority{0};
#else
    int priority{0};
#endif

    setsockopt_seterrno = 1234; // The value of this variable is set to errno in the stub

    m_protocol_handler->set_socket_vlan_priority(socket_fd, priority);

    EXPECT_EQ(1234, errno);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
