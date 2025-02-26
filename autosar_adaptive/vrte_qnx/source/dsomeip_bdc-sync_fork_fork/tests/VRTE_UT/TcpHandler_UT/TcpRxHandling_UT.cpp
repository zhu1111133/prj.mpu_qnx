#include "gtest/gtest.h"

#define private public
#include "tcp_communicator.h"
#include "tcp_handler.h"
#undef private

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
class TcpPollCallbackTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        src     = std::make_pair("192.168.1.10", 6001);
        dst     = std::make_pair("192.168.1.20", 6002);
        tmp_dst = std::make_pair("", 0);

        m_tcp_handler                                 = std::make_shared<tcp_handler>();
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;

        // Add socket resource to map
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].socket       = 1;
        m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_CLIENT;
        m_tcp_handler->m_tcp_info_map[src].src_endpoint = src;
        m_tcp_handler->m_tcp_info_map[src].dst_endpoint = dst;

        // Set handler to be invoked when message is processed
        m_tcp_handler->set_msg_handler([this](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t> rx_msg, bool) {
            this->actual_rx_msg.push_back(rx_msg);
        });
    }

    void TearDown() override
    {
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;
        m_tcp_handler.reset();
    }

    ip_endpoint_t src;
    ip_endpoint_t dst;
    ip_endpoint_t tmp_dst;
    ara::core::Vector<ara::core::Vector<uint8_t>> actual_rx_msg;
    std::shared_ptr<tcp_handler> m_tcp_handler;

    const ara::core::Vector<uint8_t> packet1
        = {0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
           0x00, 0x00, 0x00, 0x28, // Length
           0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
           0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
           0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
           0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD};
    const ara::core::Vector<uint8_t> packet2 = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x20, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xFF, 0xEE, 0xDD, 0xCC, 0xFF, 0xEE, 0xDD, 0xCC, 0xFF, 0xEE, 0xDD, 0xCC,
        0xFF, 0xEE, 0xDD, 0xCC, 0xFF, 0xEE, 0xDD, 0xCC, 0xFF, 0xEE, 0xDD, 0xCC,
    };
};

///
/// @brief Tests the behavior of poll_cbk()
/// when socket type is TCP_CLIENT and a single packet is received
///
/// Expected:
/// - 1 SOMEIP message is received
/// - data of each message is correct
///
TEST_F(TcpPollCallbackTest, RxMessageSinglePacketTcpClient)
{
    const size_t expected_rx_msg_count = 1;
    ara::core::Vector<uint8_t> rx_message;

    // Add message to queue
    auto rx_entry = std::make_shared<tcp_rx_queue_entry_s>();
    rx_message.insert(rx_message.end(), packet1.begin(), packet1.end());
    rx_entry->data = rx_message;
    rx_entry->src  = dst;
    rx_entry->dst  = src;

    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (actual_rx_msg.size() < expected_rx_msg_count)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);
    EXPECT_EQ(actual_rx_msg[0], packet1);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when socket type is TCP_SERVER and a single packet is received
///
/// Expected:
/// - 1 SOMEIP message is received
/// - data of each message is correct
///
TEST_F(TcpPollCallbackTest, RxMessageSinglePacketTcpServer)
{
    const size_t expected_rx_msg_count = 1;
    ara::core::Vector<uint8_t> rx_message;

    // Update tcp map
    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst] = std::make_pair(1, false);

    // Add message to queue
    auto rx_entry = std::make_shared<tcp_rx_queue_entry_s>();
    rx_message.insert(rx_message.end(), packet1.begin(), packet1.end());
    rx_entry->data = rx_message;
    rx_entry->src  = dst;
    rx_entry->dst  = src;

    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (actual_rx_msg.size() < expected_rx_msg_count)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);
    EXPECT_EQ(actual_rx_msg[0], packet1);

    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst].second.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when multiple SOMEIP messages are received in 1 packet
///
/// Expected:
/// - 2 SOMEIP messages are received
/// - data of each message is correct
///
TEST_F(TcpPollCallbackTest, RxMessageProcessMultiplePackets)
{
    const size_t expected_rx_msg_count = 2;
    ara::core::Vector<uint8_t> rx_message;

    // Add message to queue
    auto rx_entry = std::make_shared<tcp_rx_queue_entry_s>();

    rx_message.insert(rx_message.end(), packet1.begin(), packet1.end());
    rx_message.insert(rx_message.end(), packet2.begin(), packet2.end());

    rx_entry->data = rx_message;
    rx_entry->src  = dst;
    rx_entry->dst  = src;

    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (actual_rx_msg.size() < expected_rx_msg_count)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);
    EXPECT_EQ(actual_rx_msg[0], packet1);
    EXPECT_EQ(actual_rx_msg[1], packet2);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when segmented SOMEIP messages are received in multiple packets
///
/// Expected:
/// - 1 SOMEIP message is received
/// - data of each message is correct
///
TEST_F(TcpPollCallbackTest, RxMessageProcessSegmentedPackets)
{
    const size_t expected_rx_msg_count = 1;

    size_t multiple = packet1.size() / 3;
    size_t start    = 0;
    size_t end      = multiple;

    for (uint16_t i = 0; i < 3; i++)
    {
        ara::core::Vector<uint8_t> segment;
        segment.insert(segment.end(), packet1.begin() + start, packet1.begin() + end);

        auto rx_entry  = std::make_shared<tcp_rx_queue_entry_s>();
        rx_entry->data = segment;
        rx_entry->src  = dst;
        rx_entry->dst  = src;

        m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);

        start = end;
        end += multiple;
    }

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (actual_rx_msg.size() < expected_rx_msg_count)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);
    EXPECT_EQ(actual_rx_msg[0], packet1);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when 1st packet contains a complete SOMEIP message
/// and the 1st segment of another SOMEIP message,
/// and 2nd packet contains the 2nd segment
///
/// Expected:
/// - 2 SOMEIP messages are received
/// - data of each message is correct
///
TEST_F(TcpPollCallbackTest, RxMessageProcessMultipleWithSegmentedPackets)
{
    const size_t expected_rx_msg_count = 2;

    ara::core::Vector<uint8_t> rx_message1;
    ara::core::Vector<uint8_t> rx_message2;

    rx_message1.insert(rx_message1.end(), packet1.begin(), packet1.end());
    rx_message1.insert(rx_message1.end(), packet2.begin(), packet2.begin() + 20);
    rx_message2.insert(rx_message2.end(), packet2.begin() + 20, packet2.end());

    auto rx_entry1  = std::make_shared<tcp_rx_queue_entry_s>();
    rx_entry1->data = rx_message1;
    rx_entry1->src  = dst;
    rx_entry1->dst  = src;
    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry1);

    auto rx_entry2  = std::make_shared<tcp_rx_queue_entry_s>();
    rx_entry2->data = rx_message2;
    rx_entry2->src  = dst;
    rx_entry2->dst  = src;
    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry2);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (actual_rx_msg.size() < expected_rx_msg_count)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);
    EXPECT_EQ(actual_rx_msg[0], packet1);
    EXPECT_EQ(actual_rx_msg[1], packet2);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when 1st packet contains the 1st segment SOMEIP message
/// and 2nd packet contains the 2nd segment,
/// and another SOMEIP message
///
/// Expected:
/// - 2 SOMEIP messages are received
/// - data of each message is correct
///
TEST_F(TcpPollCallbackTest, RxMessageProcessSegmentedWithMultiplePackets)
{
    const size_t expected_rx_msg_count = 2;

    ara::core::Vector<uint8_t> rx_message1;
    ara::core::Vector<uint8_t> rx_message2;

    rx_message1.insert(rx_message1.end(), packet1.begin(), packet1.begin() + 20);
    rx_message2.insert(rx_message2.end(), packet1.begin() + 20, packet1.end());
    rx_message2.insert(rx_message2.end(), packet2.begin(), packet2.end());

    auto rx_entry1  = std::make_shared<tcp_rx_queue_entry_s>();
    rx_entry1->data = rx_message1;
    rx_entry1->src  = dst;
    rx_entry1->dst  = src;
    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry1);

    auto rx_entry2  = std::make_shared<tcp_rx_queue_entry_s>();
    rx_entry2->data = rx_message2;
    rx_entry2->src  = dst;
    rx_entry2->dst  = src;
    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry2);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (actual_rx_msg.size() < expected_rx_msg_count)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);
    EXPECT_EQ(actual_rx_msg[0], packet1);
    EXPECT_EQ(actual_rx_msg[1], packet2);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when the received packet length is less than the SOMEIP header
///
/// Expected:
/// - No SOMEIP message is received
///
TEST_F(TcpPollCallbackTest, RxMessageSizeLessThanSomeipHeader)
{
    const size_t expected_rx_msg_count = 0;
    ara::core::Vector<uint8_t> rx_message;

    // Add message to queue
    auto rx_entry = std::make_shared<tcp_rx_queue_entry_s>();
    rx_message.insert(rx_message.end(), packet1.begin(), packet1.begin() + 12);
    rx_entry->data = rx_message;
    rx_entry->src  = dst;
    rx_entry->dst  = src;

    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (!m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when the received packet length is 8
/// (Include Message ID and Length only)
///
/// Expected:
/// - No SOMEIP message is received
///
TEST_F(TcpPollCallbackTest, RxMessageMsgIdAndLengthOnly)
{
    const size_t expected_rx_msg_count = 0;
    ara::core::Vector<uint8_t> rx_message;

    // Add message to queue
    auto rx_entry = std::make_shared<tcp_rx_queue_entry_s>();
    rx_message.insert(rx_message.end(), packet1.begin(), packet1.begin() + 8);
    rx_entry->data = rx_message;
    rx_entry->src  = dst;
    rx_entry->dst  = src;

    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (!m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of poll_cbk()
/// when the callback function is note set
///
/// Expected:
/// - msg_handler_invoked is equal to FALSE
/// - init_success is equal to TRUE
///
TEST_F(TcpPollCallbackTest, RxMessageMsgHandlerNotSet)
{
    const size_t expected_rx_msg_count = 0;
    ara::core::Vector<uint8_t> rx_message;

    // Add message to queue
    auto rx_entry = std::make_shared<tcp_rx_queue_entry_s>();
    rx_message.insert(rx_message.end(), packet1.begin(), packet1.end());
    rx_entry->data = rx_message;
    rx_entry->src  = dst;
    rx_entry->dst  = src;

    m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].push(rx_entry);
    m_tcp_handler->set_msg_handler(nullptr);

    // Execute poll_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->poll_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (!m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    EXPECT_EQ(actual_rx_msg.size(), expected_rx_msg_count);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Test that poll_cbk() will end normally when socket is not in
///        m_tcp_info_map
///
/// Expected:
/// - No exception is thrown when invoking poll_cbk()
///
TEST_F(TcpPollCallbackTest, PollCbkNoSocketInfo)
{
    m_tcp_handler->m_tcp_info_map.clear();
    EXPECT_NO_THROW(m_tcp_handler->poll_cbk(src.first, src.second, dst.first, dst.second));
}

class TcpReceiveCallbackTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        src     = std::make_pair("192.168.1.10", 6001);
        dst     = std::make_pair("192.168.1.20", 6002);
        tmp_dst = std::make_pair("", 0);

        m_tcp_handler                                 = std::make_shared<tcp_handler>();
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;

        // Add socket resource to map
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].socket       = 1;
        m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_CLIENT;
        m_tcp_handler->m_tcp_info_map[src].src_endpoint = src;
        m_tcp_handler->m_tcp_info_map[src].dst_endpoint = dst;

        // Set handler to be invoked when message is processed
        m_tcp_handler->set_msg_handler([this](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t> rx_msg, bool) {
            this->actual_rx_msg.push_back(rx_msg);
        });
    }

    void TearDown() override
    {
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;
        m_tcp_handler.reset();
    }

    ip_endpoint_t src;
    ip_endpoint_t dst;
    ip_endpoint_t tmp_dst;
    ara::core::Vector<ara::core::Vector<uint8_t>> actual_rx_msg;
    std::shared_ptr<tcp_handler> m_tcp_handler;

    ara::core::Vector<uint8_t> packet
        = {0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
           0x00, 0x00, 0x00, 0x08, // Length
           0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
           0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
           0x01, 0x02, 0x03, 0x04, 0x01, 0x02, 0x03, 0x04};
};

///
/// @brief Tests the behavior of receive_cbk()
/// when the socket type is TCP_CLIENT and received message's size is 0
///
/// Expected:
/// - m_tcp_info_map becomes empty
///
TEST_F(TcpReceiveCallbackTest, RxMessageTcpClientMsgSizeZero)
{
    m_tcp_handler->m_tcp_communicator->set_rx_stub([&]() {
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    });

    m_tcp_handler->receive_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second);
    EXPECT_TRUE(m_tcp_handler->m_tcp_info_map.empty());
}

///
/// @brief Tests the behavior of receive_cbk()
/// when the socket type is TCP_SERVER and received message's size is 0
///
/// Expected:
/// - m_tcp_info_map is still empty
/// - connection_update_handler is invoked with correct parameters
///
TEST_F(TcpReceiveCallbackTest, RxMessageTcpServerMsgSizeZero)
{
    ip_endpoint_t actual_src;
    ip_endpoint_t actual_dst;
    bool actual_status = true;

    m_tcp_handler->m_tcp_communicator->set_rx_stub([&]() {
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    });

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst] = std::make_pair(0, false);

    m_tcp_handler->set_connection_update_handler(
        [&actual_src, &actual_dst, &actual_status](ip_endpoint_t src, ip_endpoint_t dst, bool connected) {
            actual_src    = src;
            actual_dst    = dst;
            actual_status = connected;
        });

    m_tcp_handler->receive_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second);

    EXPECT_TRUE(m_tcp_handler->m_tcp_info_map.empty());
    EXPECT_EQ(actual_src, src);
    EXPECT_EQ(actual_dst, tmp_dst);
    EXPECT_FALSE(actual_status);
}

///
/// @brief Tests the behavior of receive_cbk()
/// when the socket type is TCP_CLIENT and received message's size is not 0
///
/// Expected:
/// - message is added to queue
///
TEST_F(TcpReceiveCallbackTest, RxMessageTcpClientSinglePacket)
{
    // Set tcp_communicator's buffer
    m_tcp_handler->m_tcp_communicator->rx_enabled = true;

    // Execute receive_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->receive_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    EXPECT_EQ(m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].front()->data, packet);

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

#ifdef _QNX_
///
/// @brief Tests the behavior of receive_cbk() when the rx_message creation fails
///
/// Expected:
/// - throw std::bad_alloc exception if MAX_BUFFER_LEN is greater than allocation limit
///
TEST_F(TcpReceiveCallbackTest, ReceiveCallbackTcpClientBadAlloc)
{
    // Set tcp_communicator's buffer
    m_tcp_handler->m_tcp_communicator->rx_enabled = true;
    // Create thread to stop receive_cbk()
    std::thread stop([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();
    });
    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(m_tcp_handler->receive_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(m_tcp_handler->receive_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second););
    stop.join();
}

///
/// @brief Tests the behavior of receive_cbk() when rx_message creation fails
///
/// Expected:
/// - throw std::bad_alloc exception if MAX_BUFFER_LEN is greater than allocation limit
///
TEST_F(TcpReceiveCallbackTest, ReceiveCallbackTcpServerBadAlloc)
{
    // Set tcp_communicator's buffer
    m_tcp_handler->m_tcp_communicator->rx_enabled = true;

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst] = std::make_pair(0, false);

    m_tcp_handler->set_connection_update_handler([](ip_endpoint_t, ip_endpoint_t, bool) {});

    // Execute receive_cbk on a separate thread
    std::thread rx_thread([this]() {
        auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
        // Set an allocation limit
        if (MAX_ALLOC_PTR != nullptr)
        {
            *MAX_ALLOC_PTR = 900;
        }
        EXPECT_THROW(m_tcp_handler->receive_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second), std::bad_alloc);
        // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
        if (MAX_ALLOC_PTR != nullptr)
        {
            *MAX_ALLOC_PTR = 0;
        }
        EXPECT_NO_THROW(m_tcp_handler->receive_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second););
    });

    while (m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    EXPECT_EQ(m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].front()->data, packet);

    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst].second.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}
#endif // _QNX_

///
/// @brief Tests the behavior of receive_cbk()
/// when the socket type is TCP_SERVER and received message's size is not 0
///
/// Expected:
/// - message is added to queue
///
TEST_F(TcpReceiveCallbackTest, RxMessageTcpServerSinglePacket)
{
    // Set tcp_communicator's buffer
    m_tcp_handler->m_tcp_communicator->rx_enabled = true;

    m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst] = std::make_pair(0, false);

    m_tcp_handler->set_connection_update_handler([](ip_endpoint_t, ip_endpoint_t, bool) {});

    // Execute receive_cbk on a separate thread
    std::thread rx_thread([this]() {
        this->m_tcp_handler->receive_cbk(this->src.first, this->src.second, this->tmp_dst.first, this->tmp_dst.second);
    });

    while (m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].empty())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    EXPECT_EQ(m_tcp_handler->m_tcp_info_map[src].msg_queue[tmp_dst].front()->data, packet);

    m_tcp_handler->m_tcp_info_map[src].fds[tmp_dst].second.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].start_process[tmp_dst].notify_one();

    rx_thread.join();
}

///
/// @brief Tests the behavior of receive_cbk()
/// when map is empty
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(TcpReceiveCallbackTest, ReceiveCbkEmptyMap)
{
    m_tcp_handler->m_tcp_info_map.clear();
    EXPECT_NO_THROW(m_tcp_handler->process_rx_msg(src, dst));
}

///
/// @brief Tests the behavior of receive_cbk()
/// when using invalid socket type
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(TcpReceiveCallbackTest, ReceiveCbkInvalidType)
{
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::UNKNOWN;
    EXPECT_NO_THROW(m_tcp_handler->process_rx_msg(src, dst));
}

class TcpReceiveTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_tcp_handler = std::make_shared<tcp_handler>();
        src           = std::make_pair("192.168.1.10", 6001);
        dst           = std::make_pair("192.168.1.20", 6002);
        // Set handler to be invoked when message is processed
        m_tcp_handler->set_msg_handler([this](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t> rx_msg, bool) {
            this->actual_rx_msg.push_back(rx_msg);
        });
    }

    virtual void TearDown() override
    {
        if (!m_thr_pool.is_empty())
        {
            m_thr_pool.stop();
        }
        m_thr_pool.reset_pool_size();
        m_tcp_handler.reset();
    }

    std::shared_ptr<tcp_handler> m_tcp_handler;
    ip_endpoint_t src;
    ip_endpoint_t dst;
    ara::core::Vector<ara::core::Vector<uint8_t>> actual_rx_msg;
};

///
/// @brief Tests the behavior of process_segmented_packet()
/// when segmented_val container is empty
///
/// Expected:
/// - No exception will be thrown
/// - result is equal to false
///
TEST_F(TcpReceiveTest, ProcessSegmentedPacketEmptyContainer)
{
    bool result    = true;
    auto rx_entry  = std::make_shared<tcp_rx_queue_entry_s>();
    rx_entry->data = {10, 20, 30};
    rx_entry->src  = src;
    rx_entry->dst  = dst;
    m_tcp_handler->m_tcp_info_map.emplace(std::piecewise_construct,
                                          std::make_tuple(src),
                                          std::make_tuple(1, e_socket_type::TCP_SERVER));
    EXPECT_NO_THROW(result = m_tcp_handler->process_segmented_packet(src, dst, rx_entry));

    EXPECT_EQ(false, result);
}

///
/// @brief Tests the behavior of process_segmented_packet()
/// when segmented_val container is not empty but rx_entry is nullptr
///
/// Expected:
/// - No exception will be thrown
/// - result is equal to false
///
TEST_F(TcpReceiveTest, ProcessSegmentedPacketRxEntryNullptr)
{
    bool result                       = true;
    tcp_rx_queue_entry_ptr_t rx_entry = nullptr;
    m_tcp_handler->m_tcp_info_map.emplace(std::piecewise_construct,
                                          std::make_tuple(src),
                                          std::make_tuple(1, e_socket_type::TCP_SERVER));
    m_tcp_handler->m_tcp_info_map[src].segmented_val[dst] = std::make_pair(rx_entry, 10);
    EXPECT_NO_THROW(result = m_tcp_handler->process_segmented_packet(src, dst, rx_entry));

    EXPECT_EQ(false, result);
}

///
/// @brief Tests the behavior of start_rx_thread()
/// when tcp_handler object is expired
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(TcpReceiveTest, StartRxThreadUdpHandlerExpired)
{
    m_thr_pool.set_max_size(2);
    EXPECT_NO_THROW(m_tcp_handler->start_rx_thread(src, dst));
    m_tcp_handler.reset();
}

///
/// @brief Tests the behavior of continue_processing()
/// when map is empty
///
/// Expected:
/// - No exception will be thrown
/// - is_socket_active is equal to FALSE
///
TEST_F(TcpReceiveTest, ContinueProcessingEmptyMap)
{
    bool is_socket_active{true};
    EXPECT_NO_THROW(is_socket_active = m_tcp_handler->continue_processing(src, dst, e_socket_type::TCP_SERVER));
    EXPECT_FALSE(is_socket_active);
}

///
/// @brief Tests the behavior of continue_processing()
/// when fds container is empty
///
/// Expected:
/// - No exception will be thrown
/// - is_socket_active is equal to FALSE
///
TEST_F(TcpReceiveTest, ContinueProcessingEmptyFds)
{
    EXPECT_NO_THROW(m_tcp_handler->start_rx_thread(src, dst));
    bool is_socket_active{true};
    m_tcp_handler->m_tcp_info_map.emplace(std::piecewise_construct,
                                          std::make_tuple(src),
                                          std::make_tuple(1, e_socket_type::TCP_SERVER));
    EXPECT_NO_THROW(is_socket_active = m_tcp_handler->continue_processing(src, dst, e_socket_type::TCP_SERVER));
    EXPECT_FALSE(is_socket_active);
}

///
/// @brief Tests the behavior of continue_processing()
/// when using invalid socket type
///
/// Expected:
/// - No exception will be thrown
/// - is_socket_active is equal to FALSE
///
TEST_F(TcpReceiveTest, ContinueProcessingInvalidType)
{
    EXPECT_NO_THROW(m_tcp_handler->start_rx_thread(src, dst));
    bool is_socket_active{true};
    m_tcp_handler->m_tcp_info_map.emplace(std::piecewise_construct,
                                          std::make_tuple(src),
                                          std::make_tuple(1, e_socket_type::TCP_SERVER));
    EXPECT_NO_THROW(is_socket_active = m_tcp_handler->continue_processing(src, dst, e_socket_type::UNKNOWN));
    EXPECT_FALSE(is_socket_active);
}

///
/// @brief Tests the behavior of process_rx_msg()
/// when map is empty
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(TcpReceiveTest, ProcessRxMsgEmptyMap)
{
    EXPECT_NO_THROW(m_tcp_handler->process_rx_msg(src, dst));
}

///
/// @brief Tests the behavior of process_rx_msg when receiving partial SOMEIP headers/messages
///
///  tags: test_equi_class
///
/// Expected:
/// - partial headers and messages are stored
/// - stored partial headers and messages are prepended to their continuations
/// - notification of SOMEIP handler is done only when messages are complete
/// - the two SOMEIP messages are correctly processed
///
TEST_F(TcpReceiveTest, ProcessRxMsgFullMsg)
{
    ara::core::Vector<ara::core::Vector<uint8_t>> segments;
    // clang-format off
    
    // Start of first SOME/IP message
    segments.push_back({0x00, 0x64, 0x00, 0x01}); // Message ID (Service ID/Method ID))
    segments.push_back({0x00, 0x00}); // First two bytes of Length
    segments.push_back({0x00, 0x28,   // Last two bytes of Length
                        0x00, 0x04, 0x00, 0x05}); // Request ID (Client ID/Session ID)
    segments.push_back({0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
    // Start of second SOME/IP message
                        0x01, 0x63, 0x00}); // First three bytes of Message ID (Service ID/Method ID))
    segments.push_back({0x02,               // Last byte of MessageId
                        0x00, 0x00, 0x00, 0x27, // Length
                        0x00, 0x04, 0x00, 0x06, // Request ID (Client ID/Session ID)
                        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
                        0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC});
    // clang-format on

    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_CLIENT;
    auto tcp_info_map_src                          = m_tcp_handler->m_tcp_info_map.find(src);
    EXPECT_NE(tcp_info_map_src, m_tcp_handler->m_tcp_info_map.end());

    ara::core::Vector<uint8_t> whole_message;
    for (auto segment : segments)
    {
        // Add segment to rx queue
        auto rx_entry  = std::make_shared<tcp_rx_queue_entry_s>();
        rx_entry->data = segment;
        rx_entry->src  = src;
        rx_entry->dst  = dst;
        tcp_info_map_src->second.msg_queue[dst].push(rx_entry);
    }

    tcp_info_map_src->second.stop_loop.store(false, std::memory_order_release);
    tcp_info_map_src->second.start_process[dst].notify_one();

    //
    // 1. First "transmission" containing only the MessageId
    //

    m_tcp_handler->process_rx_msg(src, dst);

    auto src_dst = std::make_pair(src, dst);

    auto& incomplete_headers = m_tcp_handler->m_incomplete_rx_headers;
    auto incomplete          = incomplete_headers.find(src_dst);
    EXPECT_NE(incomplete, incomplete_headers.end());
    EXPECT_EQ(incomplete->second, segments[0]);

    //
    // 2. Second "transmission" with with first two "Length" field bytes, but still not enough to retrieve the "Length"
    //

    m_tcp_handler->process_rx_msg(src, dst);

    auto first_two_seg = segments[0];
    first_two_seg.insert(first_two_seg.end(), segments[1].begin(), segments[1].end());

    incomplete = incomplete_headers.find(src_dst);
    EXPECT_NE(incomplete, incomplete_headers.end());
    // Expect partial header is extended with first two "Length" field bytes
    EXPECT_EQ(incomplete->second, first_two_seg);

    //
    // 3. Third "transmission" with the last two bytes of "Length" and the
    // "RequestId" part of the SOME/IP header, 4 bytes of header still missing
    //

    m_tcp_handler->process_rx_msg(src, dst);

    // Partial header has been removed and added to rx_entry
    incomplete = incomplete_headers.find(src_dst);
    EXPECT_EQ(incomplete, incomplete_headers.end());

    auto first_three_seg = first_two_seg;
    first_three_seg.insert(first_three_seg.end(), segments[2].begin(), segments[2].end());

    ara::core::Vector<uint8_t> first_message = first_three_seg;
    first_message.insert(first_message.end(),
                         segments[3].begin(),
                         std::next(segments[3].begin(), segments[3].size() - 3));

    // Message id + Length + Request id should be in segmented_val now.
    auto segmented_val = tcp_info_map_src->second.segmented_val.find(dst);
    EXPECT_NE(segmented_val, tcp_info_map_src->second.segmented_val.end());
    EXPECT_EQ(segmented_val->second.second, static_cast<unsigned int>(first_message.size() - first_three_seg.size()));
    EXPECT_EQ(segmented_val->second.first->data, first_three_seg);

    //
    // 4. Fourth "transmission" with the remainder of the message and three bytes of the beginning of the next SOMEIP
    // message
    //

    m_tcp_handler->process_rx_msg(src, dst);

    ara::core::Vector<uint8_t> first_three_bytes_of_second_message(std::next(segments[3].begin(),
                                                                             segments[3].size() - 3),
                                                                   std::next(segments[3].begin(), segments[3].size()));
    // Partial header of the second message should be present.
    incomplete = incomplete_headers.find(src_dst);
    EXPECT_NE(incomplete, incomplete_headers.end());
    EXPECT_EQ(incomplete->second, first_three_bytes_of_second_message);
    // segmented_val should be erased because it was processed by someip_handler
    segmented_val = tcp_info_map_src->second.segmented_val.find(dst);
    EXPECT_EQ(segmented_val, tcp_info_map_src->second.segmented_val.end());
    // Since someip_handler has been notified and we've set our custom handler, check that first message was appended.
    EXPECT_EQ(actual_rx_msg.size(), 1);
    EXPECT_EQ(actual_rx_msg[0], first_message);

    //
    // 5. Fifth "transmission" with the remainder of the second message
    //

    m_tcp_handler->process_rx_msg(src, dst);

    // Partial header of the second message should be erased.
    incomplete = incomplete_headers.find(src_dst);
    EXPECT_EQ(incomplete, incomplete_headers.end());

    // segmented_val should remain absent
    segmented_val = tcp_info_map_src->second.segmented_val.find(dst);
    EXPECT_EQ(segmented_val, tcp_info_map_src->second.segmented_val.end());

    ara::core::Vector<uint8_t> second_message = first_three_bytes_of_second_message;
    second_message.insert(second_message.end(), segments[4].begin(), segments[4].end());

    // Check that second message was appended
    EXPECT_EQ(actual_rx_msg.size(), 2);
    EXPECT_EQ(actual_rx_msg[1], second_message);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
