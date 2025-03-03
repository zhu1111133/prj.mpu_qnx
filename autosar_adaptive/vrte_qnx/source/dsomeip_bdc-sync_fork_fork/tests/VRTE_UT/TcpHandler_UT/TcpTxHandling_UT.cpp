#include "gtest/gtest.h"

#define private public
#include "tcp_communicator.h"
#include "tcp_handler.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class TcpSendMessageTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        src             = std::make_pair("192.168.1.10", 6001);
        dst             = std::make_pair("192.168.1.20", 6002);

        m_tcp_handler = std::make_shared<tcp_handler>();

        // Reinitialize tests variables
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;

        // Add socket resource to map
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].socket       = 1;
        m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_CLIENT;
        m_tcp_handler->m_tcp_info_map[src].src_endpoint = src;
        m_tcp_handler->m_tcp_info_map[src].dst_endpoint = dst;
    }

    void TearDown() override
    {
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;
        m_tcp_handler.reset();
    }

    ip_endpoint_t src;
    ip_endpoint_t dst;
    ara::core::Vector<ara::core::Vector<uint8_t>> actual_rx_msg;
    std::shared_ptr<tcp_handler> m_tcp_handler;
};

///
/// @brief Test sending of message using TCP_SERVER
///        socket type
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpSendMessageTest, SendMessageTcpServerSocket)
{
    bool result = false;

    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x28, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD
    };

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[dst] = std::make_pair(1, false);

    result = m_tcp_handler->send_message(std::move(tx_msg), src, dst);
    EXPECT_TRUE(result);
}

///
/// @brief Test sending of message using TCP_SERVER
///        socket type with no existing endpoints
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMessageTcpServerSocketNoEndpoint)
{
    bool result = false;

    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x28, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD
    };

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;

    result = m_tcp_handler->send_message(std::move(tx_msg), src, dst);
    EXPECT_FALSE(result);
}

///
/// @brief Test sending of message using TCP_CLIENT
///        socket type
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpSendMessageTest, SendMessageTcpClientSocket)
{
    bool result = false;

    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x28, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD
    };

    result = m_tcp_handler->send_message(std::move(tx_msg), src, dst);
    EXPECT_TRUE(result);
}

///
/// @brief Test sending of message using an UNKNOWN
///        socket type
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMessageUnknownSocket)
{
    bool result = false;

    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x28, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD
    };

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::UNKNOWN;

    result = m_tcp_handler->send_message(std::move(tx_msg), src, dst);
    EXPECT_FALSE(result);
}

///
/// @brief Test sending of message when socket is
///        uninitialized
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMessageUninitializedSocket)
{
    bool result = false;

    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x28, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xAA, 0xBB, 0xCC, 0xDD
    };

    m_tcp_handler->m_tcp_info_map.clear();

    result = m_tcp_handler->send_message(std::move(tx_msg), src, dst);
    EXPECT_FALSE(result);
}

///
/// @brief Test sending of magic cookie using TCP_SERVER
///        socket type
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpSendMessageTest, SendMagicCookieTcpServerSocketSuccess)
{
    bool result = false;

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[dst] = std::make_pair(1, false);

    result = m_tcp_handler->send_magic_cookie(src, dst);
    EXPECT_TRUE(result);
}

///
/// @brief Test failure of sending magic cookie using
///        TCP_SERVER socket type
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMagicCookieTcpServerSocketFail)
{
    bool result = false;

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;

    result = m_tcp_handler->send_magic_cookie(src, dst);
    EXPECT_FALSE(result);
}

///
/// @brief Test sending of magic cookie using TCP_CLIENT
///        socket type
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpSendMessageTest, SendMagicCookieTcpClientSocketSuccess)
{
    bool result = false;

    result = m_tcp_handler->send_magic_cookie(src, dst);
    EXPECT_TRUE(result);
}

///
/// @brief Test failure of sending magic cookie using 
///        TCP_CLIENT socket type
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMagicCookieTcpClientSocketFail)
{
    const ip_endpoint_t tmp_dst("192.168.0.2", 999);
    bool result = false;

    result = m_tcp_handler->send_magic_cookie(src, tmp_dst);
    EXPECT_FALSE(result);
}

///
/// @brief Test failure of sending magic cookie using when
///        socket is uinitialized
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMagicCookieUninitializedSocket)
{
    bool result = false;
    const ip_endpoint_t tmp_dst("192.168.0.2", 999);

    m_tcp_handler->m_tcp_info_map.clear();
    result = m_tcp_handler->send_magic_cookie(src, tmp_dst);
    EXPECT_FALSE(result);
}

///
/// @brief Tests the behavior of send_magic_cookie()
/// when using invalid socket type
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpSendMessageTest, SendMagicCookieInvalidType)
{
    bool result = false;
    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::UNKNOWN;
    result = m_tcp_handler->send_magic_cookie(src, dst);
    EXPECT_FALSE(result);
}  

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
