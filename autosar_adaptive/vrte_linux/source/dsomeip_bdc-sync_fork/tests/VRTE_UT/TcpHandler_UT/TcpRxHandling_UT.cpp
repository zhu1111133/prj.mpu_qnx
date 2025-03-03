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

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
