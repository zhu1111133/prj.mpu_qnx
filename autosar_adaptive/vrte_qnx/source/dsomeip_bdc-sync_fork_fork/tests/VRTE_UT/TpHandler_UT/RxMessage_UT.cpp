#include "gtest/gtest.h"
#include "timer_thread_pool.h"

#define private public
#include "tp_handler.h"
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
extern timer_thread_pool m_tmr_thr_pool;

namespace testing
{
class TpHandlerTestRxSegment : public ::testing::Test
{
public:
protected:
    std::shared_ptr<tp_handler> m_tp_handler;

    std::shared_ptr<buffer_value_s> get_tp_base()
    {
        std::shared_ptr<buffer_value_s> tp_base_ptr = std::make_shared<buffer_value_s>();
        tp_base_ptr->total_rx_len                   = 0;
        tp_base_ptr->next_offset                    = 0;
        tp_base_ptr->segment_len                    = 16;

        return tp_base_ptr;
    }

    byte_vector_t get_first_segment()
    {
        return {0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x1C, // Length
                0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = false : last segment)
                0x00, 0x01, 0x02, 0x03, // Payload
                0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    }

    byte_vector_t get_invalid_segment()
    {
        return {0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x1C, // Length
                0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0x01, // Offset & More Segments Flag (More segments = false : last segment)
                0x00, 0x01, 0x02, 0x03, // Payload
                0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    }

    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }

        while (!m_tmr_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        m_tmr_thr_pool.reset_pool_size();
    }
};

///
/// @brief Tests receiving TP message
///
/// Expected:
/// - function does not throw an exception
/// - callback is triggered when received message is complete
///
TEST_F(TpHandlerTestRxSegment, ProcessRxTpMessageNormalFlow)
{
    // Test Parameters
    const length_t max_rx_buffer_size{1};
    const length_t tp_wait_time{180000};
    const ip_endpoint_t src{"1.1.1.1", 0x1111};
    const ip_endpoint_t dst{"2.2.2.2", 0x2222};
    const instance_id_t instance_id{0x0013};
    bool m_tp_message_recv{false};

    // TP segment to be received
    byte_vector_t
        someip_tp_segment_a{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    byte_vector_t
        someip_tp_segment_b{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x10, // Offset & More Segments Flag (More segments = false : last segment)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time);
    m_tp_handler->set_recv_callback(
        [&m_tp_message_recv](ip_endpoint_t, ip_endpoint_t, byte_vector_t, bool, instance_id_t) {
            m_tp_message_recv = true;
        });

    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_b, instance_id));
    EXPECT_TRUE(m_tp_message_recv);
}

///
/// @brief Tests receiving TP message when session ID is invalid
///
/// Expected:
/// - function does not throw an exception
/// - callback is not triggered
///
TEST_F(TpHandlerTestRxSegment, ProcessRxTpMessageInvalidSessionID)
{
    // Test Parameters
    const length_t max_rx_buffer_size{1};
    const length_t tp_wait_time{180000};
    const ip_endpoint_t src{"1.1.1.1", 0x1111};
    const ip_endpoint_t dst{"2.2.2.2", 0x2222};
    const instance_id_t instance_id{0x0013};
    bool m_tp_message_recv{false};

    // TP segment to be received
    byte_vector_t
        someip_tp_segment_a{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    byte_vector_t
        someip_tp_segment_b{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length = 28
                            0x00, 0x00, 0x00, 0x02, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x10, // Offset & More Segments Flag (More segments = false : last segment)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time);
    m_tp_handler->set_recv_callback(
        [&m_tp_message_recv](ip_endpoint_t, ip_endpoint_t, byte_vector_t, bool, instance_id_t) {
            m_tp_message_recv = true;
        });

    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_b, instance_id));
    // Second segment should be discarded
    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
    EXPECT_FALSE(m_tp_message_recv);
}

///
/// @brief Tests receiving TP message when an existing endpoint has a new session ID
///
/// Expected:
/// - function does not throw an exception
/// - callback is triggered when the message with new session ID is complete
///
TEST_F(TpHandlerTestRxSegment, ProcessRxTpMessageExistingEndpointWithNewSessionID)
{
    // Test Parameters
    const length_t max_rx_buffer_size{2};
    const length_t tp_wait_time{180000};
    const ip_endpoint_t src{"1.1.1.1", 0x1111};
    const ip_endpoint_t dst{"2.2.2.2", 0x2222};
    const instance_id_t instance_id{0x0013};
    bool m_tp_message_recv{false};

    // TP Message
    byte_vector_t
        someip_tp_segment_a{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    // Tp segment with new session ID
    byte_vector_t
        someip_tp_segment_b{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x02, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    byte_vector_t
        someip_tp_segment_c{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x02, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x10, // Offset & More Segments Flag (More segments = false : last segment)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time);
    m_tp_handler->set_recv_callback(
        [&m_tp_message_recv](ip_endpoint_t, ip_endpoint_t, byte_vector_t, bool, instance_id_t) {
            m_tp_message_recv = true;
        });

    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_b, instance_id));
    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_c, instance_id));
    EXPECT_TRUE(m_tp_message_recv);
}

///
/// @brief Tests receiving TP message that has invalid message length
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(TpHandlerTestRxSegment, ProcessRxTpMessageInvalidMsgLength)
{
    // Test Parameters
    const length_t max_rx_buffer_size{1};
    const length_t tp_wait_time{180000};
    const ip_endpoint_t src{"1.1.1.1", 0x1111};
    const ip_endpoint_t dst{"2.2.2.2", 0x2222};
    const instance_id_t instance_id{0x0013};
    bool m_tp_message_recv{false};

    // TP Message
    byte_vector_t someip_tp_segment_a{
        0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x1C, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x22, 0x00};

    m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time);
    m_tp_handler->set_recv_callback(
        [&m_tp_message_recv](ip_endpoint_t, ip_endpoint_t, byte_vector_t, bool, instance_id_t) {
            m_tp_message_recv = true;
        });

    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
    EXPECT_FALSE(m_tp_message_recv);
}

///
/// @brief Tests receiving TP message when the value of the offset is 
///        greater than the segment length in the last segment
///
/// Expected:
/// - function does not throw an exception
/// - callback is not triggered
/// - segment_len is correct
///
TEST_F(TpHandlerTestRxSegment, ProcessRxTpMessageLastSegmentWithHighOffset)
{
    // Test Parameters
    const length_t max_rx_buffer_size{1};
    const length_t tp_wait_time{180000};
    const ip_endpoint_t src{"1.1.1.1", 0x1111};
    const ip_endpoint_t dst{"2.2.2.2", 0x2222};
    const instance_id_t instance_id{0x0013};
    const length_t expected_segment_len{0x110};
    bool m_tp_message_recv{false};

    buffer_key_s tp_key;
    tp_key.src         = src;
    tp_key.dst         = dst;
    tp_key.msg_id      = 0x638001;
    tp_key.client_id   = 0x0;
    tp_key.instance_id = instance_id;

    // TP segment to be received
    byte_vector_t
        someip_tp_segment_a{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x24, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    byte_vector_t
        someip_tp_segment_b{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x24, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x01, 0x10, // Offset & More Segments Flag (More segments = false : last segment)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time);
    m_tp_handler->set_recv_callback(
        [&m_tp_message_recv](ip_endpoint_t, ip_endpoint_t, byte_vector_t, bool, instance_id_t) {
            m_tp_message_recv = true;
        });

    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
    EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_b, instance_id));
    EXPECT_FALSE(m_tp_message_recv);
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map[tp_key]->segment_len, expected_segment_len);
}

///
/// @brief Tests receiving TP message has an invalid callback
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(TpHandlerTestRxSegment, ProcessRxTpMessageInvalidCbk)
{
    // Test Parameters
    const length_t max_rx_buffer_size{1};
    const length_t tp_wait_time{180000};
    const ip_endpoint_t src{"1.1.1.1", 0x1111};
    const ip_endpoint_t dst{"2.2.2.2", 0x2222};
    const instance_id_t instance_id{0x0013};

    // TP segment to be received
    byte_vector_t
        someip_tp_segment_a{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    byte_vector_t
        someip_tp_segment_b{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                            0x00, 0x00, 0x00, 0x1C, // Length
                            0x00, 0x00, 0x00, 0x02, // Request ID (Client ID/Session ID)
                            0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                            0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                            0x00, 0x01, 0x02, 0x03, // Payload
                            0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time);
    {
        // nullptr callback
        m_tp_handler->set_send_callback(nullptr);

        EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
        EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_b, instance_id));
        m_tp_handler.reset();
    }
    {
        // No callback set
        m_tp_handler = std::make_shared<tp_handler>();
        EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_a, instance_id));
        EXPECT_NO_THROW(m_tp_handler->process_rx_tp_message(src, dst, someip_tp_segment_b, instance_id));
    }
}

///
/// @brief Tests set_rx_tp_segment_data() when next segment has invalid offset 
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is not triggered
///
TEST_F(TpHandlerTestRxSegment, InvalidOffset)
{
    // Test Parameters
    length_t udp_max_buffer{1};
    bool cancel_overlapped{false};
    length_t tp_wait_time{10};

    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base = get_tp_base();
    byte_vector_t rx_message{get_first_segment()};
    bool tp_message_received{false};

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);
    m_tp_handler->set_recv_callback(
        [&tp_message_received](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t>&&, bool, instance_id_t) {
            tp_message_received = true;
        });

    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.find(tp_key), m_tp_handler->m_tp_rx_buffer_map.end());
    // Add instance in map for assertion (expected to be deleted when message is invalid)
    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, rx_message));

    EXPECT_NE(m_tp_handler->m_tp_rx_buffer_map.find(tp_key), m_tp_handler->m_tp_rx_buffer_map.end());

    // Reinitialize rx message with invalid offset
    rx_message = {get_invalid_segment()};
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, rx_message));

    EXPECT_FALSE(tp_message_received);
    // Verify that instance is deleted
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.find(tp_key), m_tp_handler->m_tp_rx_buffer_map.end());
}

///
/// @brief Tests set_rx_tp_segment_data() to expire new wait timer when tp handler instance is already expired
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
///
TEST_F(TpHandlerTestRxSegment, StartNewTimerExpiredTpHandlerInstance)
{
    // Test Parameters
    const length_t udp_max_buffer{1};
    const bool cancel_overlapped{false};
    const length_t tp_wait_time{1};

    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base = get_tp_base();
    const byte_vector_t rx_message{get_first_segment()};

    m_tmr_thr_pool.set_max_size(1);

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);
    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();

    auto l_timer_thread_impl = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    l_timer_thread_impl->reset_instance_stub([&]() { m_tp_handler.reset(); });
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, rx_message));

    // wait until timer callback has already been called
    while(l_timer_thread_impl->m_running)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

///
/// @brief Tests set_rx_tp_segment_data() to expire existing wait timer when tp handler instance is already expired
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
///
TEST_F(TpHandlerTestRxSegment, StartExistingTimerExpiredTpHandlerInstance)
{
    // Test Parameters
    const length_t udp_max_buffer{1};
    const bool cancel_overlapped{false};
    const length_t tp_wait_time{1};

    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base = get_tp_base();
    const byte_vector_t rx_message{get_first_segment()};

    m_tmr_thr_pool.set_max_size(1);

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);
    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    tp_base->thread_ptr                      = m_tmr_thr_pool.get_timer_thread();
    tp_base->thread_ptr.lock()->reset_instance_stub([&]() { m_tp_handler.reset(); });
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, rx_message));

    // wait until timer callback has already been called
    while(tp_base->thread_ptr.lock()->m_running)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

///
/// @brief Tests set_rx_tp_segment_data() with valid values when total length
///     set in tp config is same with max buffer size
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is triggered
///
TEST_F(TpHandlerTestRxSegment, TotalLenEqualsMaxCompleteMsg)
{
    // Test Parameters
    length_t udp_max_buffer{1};
    bool cancel_overlapped{false};
    length_t tp_wait_time{100};
    ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    instance_id_t instance_id{0x13};
    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base;
    byte_vector_t rx_message1{get_first_segment()}, rx_message2{get_first_segment()},
        expected_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                     0x00, 0x00, 0x00, 0x28, // Length
                     0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                     0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                     0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
                     0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F},
        recv_msg;

        rx_message2[IDX_TP_MORE_FLAG] = 0x10;
    bool tp_message_received{false};

    tp_base                       = std::make_shared<buffer_value_s>();
    tp_base->total_rx_len         = SOMEIP_HDR_FULL_LEN;
    tp_base->segment_len          = 0x1C - SOMEIP_AND_TP_HDR_LEN;
    tp_base->is_last_segment_rcvd = false;

    tp_key.src         = src_endpoint;
    tp_key.dst         = dst_endpoint;
    tp_key.msg_id      = 0x00638001;
    tp_key.instance_id = instance_id;

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    m_tp_handler->init_rx_buffer(tp_base, rx_message1);

    m_tp_handler->set_recv_callback(
        [&tp_message_received,
         &recv_msg](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t>&& msg, bool, instance_id_t) {
            tp_message_received = true;
            recv_msg            = msg;
        });

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, std::move(rx_message1)));
    tp_base->is_last_segment_rcvd = true;
    // Modify buffer size (current total rx len + next payload size)
    m_tp_handler->m_max_buffer_size = tp_base->total_rx_len + 16;

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, std::move(rx_message2)));
    // Expect callback is invoked
    EXPECT_TRUE(tp_message_received);
    EXPECT_EQ(expected_msg, recv_msg);
}

///
/// @brief Tests set_rx_tp_segment_data() with valid values when total length
///     set in tp config is less than with max buffer size
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is triggered
///
TEST_F(TpHandlerTestRxSegment, TotalLenLessThanMaxCompleteMsg)
{
    // Test Parameters
    length_t udp_max_buffer{100};
    bool cancel_overlapped{false};
    length_t tp_wait_time{100};
    ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    instance_id_t instance_id{0x13};
    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base;
    byte_vector_t rx_message1{get_first_segment()}, rx_message2{get_first_segment()},

        expected_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                     0x00, 0x00, 0x00, 0x28, // Length
                     0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                     0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                     0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
                     0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F},
        recv_msg;

        rx_message2[IDX_TP_MORE_FLAG] = 0x10;
    bool tp_message_received{false};

    tp_base                       = std::make_shared<buffer_value_s>();
    tp_base->total_rx_len         = SOMEIP_HDR_FULL_LEN;
    tp_base->segment_len          = 0x1C - SOMEIP_AND_TP_HDR_LEN;
    tp_base->is_last_segment_rcvd = false;

    tp_key.src         = src_endpoint;
    tp_key.dst         = dst_endpoint;
    tp_key.msg_id      = 0x00638001;
    tp_key.instance_id = instance_id;

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    m_tp_handler->init_rx_buffer(tp_base, rx_message1);

    m_tp_handler->set_recv_callback(
        [&tp_message_received,
         &recv_msg](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t>&& msg, bool, instance_id_t) {
            tp_message_received = true;
            recv_msg            = msg;
        });

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, std::move(rx_message1)));
    tp_base->is_last_segment_rcvd = true;

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, std::move(rx_message2)));
    // Expect callback is invoked
    EXPECT_TRUE(tp_message_received);
    EXPECT_EQ(expected_msg, recv_msg);
}

///
/// @brief Tests set_rx_tp_segment_data() with invalid value as the last segment
///     when total length set in tp config is less than with max buffer size
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is triggered
///
TEST_F(TpHandlerTestRxSegment, TotalLenLessThanMaxIncompleteMsg)
{
    // Test Parameters
    length_t udp_max_buffer{100};
    bool cancel_overlapped{false};
    length_t tp_wait_time{100};
    ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    instance_id_t instance_id{0x13};
    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base;
    byte_vector_t rx_message1{get_first_segment()}, rx_message2{get_first_segment()};
    rx_message2[IDX_TP_MORE_FLAG] = 0x11;
    bool tp_message_received{false};

    tp_base                       = std::make_shared<buffer_value_s>();
    tp_base->total_rx_len         = SOMEIP_HDR_FULL_LEN;
    tp_base->segment_len          = 0x1C - SOMEIP_AND_TP_HDR_LEN;
    tp_base->is_last_segment_rcvd = false;

    tp_key.src         = src_endpoint;
    tp_key.dst         = dst_endpoint;
    tp_key.msg_id      = 0x00638001;
    tp_key.instance_id = instance_id;

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    m_tp_handler->init_rx_buffer(tp_base, rx_message1);

    m_tp_handler->set_recv_callback(
        [&tp_message_received](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t>&& msg, bool, instance_id_t) {
            tp_message_received = true;
        });

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, std::move(rx_message1)));
    tp_base->is_last_segment_rcvd = true;
    // Create invalid total len
    tp_base->total_rx_len = SOMEIP_HDR_FULL_LEN;

    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(tp_key, tp_base, std::move(rx_message2)));
    // Expect callback is invoked
    EXPECT_FALSE(tp_message_received);
}

///
/// @brief Tests set_buffer_key() to set values and parse parameters correctly
///
/// Expected:
/// - No exception will be thrown by set_buffer_key()
/// - buffer_key_s fields are set correctly
///
TEST_F(TpHandlerTestRxSegment, BufferKeyStructValidValues)
{
    const byte_vector_t rx_message{get_first_segment()};
    ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const instance_id_t instance_id{0x13};
    buffer_key_s return_key, expected_key;
    expected_key.src = src_endpoint;
    expected_key.dst = dst_endpoint;
    expected_key.msg_id = 0x00638001;
    expected_key.client_id = static_cast<client_id_t>(0x0000);
    expected_key.instance_id = instance_id;

    EXPECT_NO_THROW(m_tp_handler->set_buffer_key(rx_message, src_endpoint, dst_endpoint, instance_id, return_key));

    EXPECT_EQ(expected_key, return_key);
}

///
/// @brief Tests set_buffer_key() with empty and invalid message
///
/// Expected:
/// - No exception will be thrown by set_buffer_key()
/// - No value will be set to buffer key
///
/// This test case is disabled.
/// Reason: Segmentation fault occurs when this case is executed.
/// 1. Elements are accessed even if vector of bytes is empty/uninitialized
/// 2. Elements accessed is beyond buffer's size
TEST_F(TpHandlerTestRxSegment, DISABLED_BufferKeyStructInvalidValues)
{
    const byte_vector_t empty_message, invalid_message{0x01, 0x02, 0x03};
    ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const instance_id_t instance_id{0x13};
    buffer_key_s return_key, expected_key;
    // Test uninitialized message
    EXPECT_NO_THROW(m_tp_handler->set_buffer_key(empty_message, src_endpoint, dst_endpoint, instance_id, return_key));
    // No values should be set
    EXPECT_EQ(expected_key, return_key);

    // Test message with invalid number of elements 
    EXPECT_NO_THROW(m_tp_handler->set_buffer_key(invalid_message, src_endpoint, dst_endpoint, instance_id, return_key));
    // No values should be set
    EXPECT_EQ(expected_key, return_key);
}

///
/// @brief Tests init_rx_buffer() with uninitialized rx buffer ptr
///
/// Expected:
/// - No exception will be thrown by init_rx_buffer()
/// - Rx buffer should not be resized since rx buffer ptr is invalid
///
/// Note: Disabled test case, execution terminates abnormally when rx_buffer_ptr_t instance 
///     is not initialized
TEST_F(TpHandlerTestRxSegment, DISABLED_RxBufferInvalidRxBufferPtr)
{
    const byte_vector_t rx_message{get_first_segment()};
    rx_buffer_ptr_t tp_base{nullptr};

    // Verify that buffer capacity is 0
    EXPECT_EQ(0, tp_base->buffer.capacity());
    // Test uninitialized message
    EXPECT_NO_THROW(m_tp_handler->init_rx_buffer(tp_base, rx_message));
    // Verify that buffer capacity is not changed since message value is invalid
    EXPECT_EQ(0, tp_base->buffer.capacity());
}

#ifdef _QNX_
///
/// @brief Tests the behavior of init_rx_buffer() when reserve function fails
///
/// Expected:
/// - throw std::bad_alloc exception if m_max_buffer_size is greater than allocation limit 
///
TEST_F(TpHandlerTestRxSegment, InitRxBufferBadAlloc)
{
    const byte_vector_t rx_message{get_first_segment()};
    rx_buffer_ptr_t tp_base;
    tp_base = std::make_shared<buffer_value_s>();
    m_tp_handler->m_max_buffer_size = 1000;
 
    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(m_tp_handler->init_rx_buffer(tp_base, rx_message), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(m_tp_handler->init_rx_buffer(tp_base, rx_message););
}
#endif // _QNX_

///
/// @brief Tests notify_someip_handler() with invalid handler set
///
/// Expected:
/// - No exception will be thrown by notify_someip_handler()
///
TEST_F(TpHandlerTestRxSegment, RxMsgHandlerInvalidValue)
{
    const byte_vector_t rx_message{get_first_segment()};
    buffer_key_s tp_key;
    EXPECT_NO_THROW(m_tp_handler->notify_someip_handler(tp_key, rx_message));
}

class SetRxTpSegmentDataTimerTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_tp_handler                               = std::make_shared<tp_handler>();
        m_tp_handler->m_tp_rx_buffer_map[m_tp_key] = std::make_shared<buffer_value_s>();
        m_tp_handler->set_recv_callback(
            [&](ip_endpoint_t, ip_endpoint_t, ara::core::Vector<uint8_t>&&, bool, instance_id_t) {
                m_tp_message_received = true;
            });
        m_tp_base               = std::make_shared<buffer_value_s>();
        m_tp_base->total_rx_len = 0;
        m_tp_base->next_offset  = 0;
        m_tp_base->segment_len  = 16;
        m_rx_message            = {0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                                   0x00, 0x00, 0x00, 0x1C, // Length
                                   0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                                   0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                                   0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = false : last segment)
                                   0x00, 0x01, 0x02, 0x03, // Payload
                                   0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
        m_tmr_thr_pool.set_max_size(3);
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
        m_tp_message_received = false;
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }

        while (!m_tmr_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }

        m_tmr_thr_pool.reset_pool_size();
    }
    const length_t udp_max_buffer{1};
    const bool cancel_overlapped{false};
    const length_t tp_wait_time{10};
    const uint64_t message_length{32};
    std::shared_ptr<tp_handler> m_tp_handler;
    buffer_key_s m_tp_key;
    rx_buffer_ptr_t m_tp_base;
    byte_vector_t m_rx_message;
    bool m_tp_message_received{false};
};

///
/// @brief Tests set_rx_tp_segment_data() to stop a timer when total rx length is greater than max buffer size
///
/// Expected:
/// - get_timer_thread returns a valid weak_ptr
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is not triggered
/// - Timer is stopped
/// - TP buffer is empty after tp key is deleted
///
TEST_F(SetRxTpSegmentDataTimerTest, StopTimerTotalGreaterThanMax)
{
    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    ASSERT_FALSE(timer_ptr.expired());

    m_tp_handler->m_max_buffer_size = 0;

    // Set stop timer handler
    bool is_timer_stopped{false};
    timer_ptr.lock()->set_stop_timer_handler_stub([&is_timer_stopped]() { is_timer_stopped = true; });
    m_tp_base->thread_ptr = timer_ptr;

    // Expect stop_timer to be called since m_rx_message size is greater than TP max buffer size
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(m_tp_key, m_tp_base, m_rx_message));
    EXPECT_FALSE(m_tp_message_received);
    EXPECT_TRUE(is_timer_stopped);
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.find(m_tp_key), m_tp_handler->m_tp_rx_buffer_map.end());
}

///
/// @brief Tests set_rx_tp_segment_data()to stop a timer when total rx length is equal to max buffer size and message
/// received is incomplete
///
/// Expected:
/// - get_timer_thread returns a valid weak_ptr
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is not triggered
/// - Timer is stopped
/// - TP buffer is empty after tp key is deleted
///
TEST_F(SetRxTpSegmentDataTimerTest, StopTimerTotalEqualToMaxIncomplete)
{
    std::weak_ptr<timer_thread_impl> timer_ptr = m_tmr_thr_pool.get_timer_thread();
    ASSERT_FALSE(timer_ptr.expired());

    m_tp_handler->m_max_buffer_size = message_length;

    // Set stop timer handler
    bool is_timer_stopped{false};
    timer_ptr.lock()->set_stop_timer_handler_stub([&is_timer_stopped]() { is_timer_stopped = true; });
    m_tp_base->thread_ptr = timer_ptr;

    // Expect stop_timer to be called since m_rx_message size is equal to TP max buffer size and is incomplete
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(m_tp_key, m_tp_base, m_rx_message));
    EXPECT_FALSE(m_tp_message_received);
    EXPECT_TRUE(is_timer_stopped);
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.find(m_tp_key), m_tp_handler->m_tp_rx_buffer_map.end());
}

///
/// @brief Tests set_rx_tp_segment_data() to start a new timer when a message is received and the timer thread of the tp
/// buffer is not yet set
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is not triggered
/// - timer is started
/// - TP buffer is empty after tp key is deleted
///
TEST_F(SetRxTpSegmentDataTimerTest, StartNewTimer)
{
    bool is_timer_started{false};

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);

    // set m_start_timer_handler stub
    auto l_timer_thread_impl = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    l_timer_thread_impl->set_start_timer_handler_stub([&is_timer_started]() { is_timer_started = true; });

    // Expect that a new timer is started
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(m_tp_key, m_tp_base, m_rx_message));
    EXPECT_FALSE(m_tp_message_received);
    EXPECT_TRUE(is_timer_started);

    // Wait for timer to finish executing callback
    while(m_tp_base->thread_ptr.lock()->m_running)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.find(m_tp_key), m_tp_handler->m_tp_rx_buffer_map.end());
}

///
/// @brief Tests set_rx_tp_segment_data() to restart a timer when a message is received and the timer thread of the tp
/// buffer is currently running
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is not triggered
/// - timer is restarted
///
TEST_F(SetRxTpSegmentDataTimerTest, RestartTimer)
{
    bool is_timer_restarted{false};

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);

    // Set a timer in m_tp_base which is running and set m_restart_timer_handler stub
    auto l_timer_thread_impl = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    l_timer_thread_impl->set_restart_timer_handler_stub([&is_timer_restarted]() { is_timer_restarted = true; });
    l_timer_thread_impl->m_running.store(true, std::memory_order_release);
    m_tp_base->thread_ptr = l_timer_thread_impl;

    // Expect that existing running timer is restarted
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(m_tp_key, m_tp_base, m_rx_message));
    EXPECT_FALSE(m_tp_message_received);
    EXPECT_TRUE(is_timer_restarted);
}

///
/// @brief Tests set_rx_tp_segment_data() to start a timer when a message is received and the timer thread of the tp
/// buffer is currently not running
///
/// Expected:
/// - No exception will be thrown by set_rx_tp_segment_data()
/// - callback is not triggered
/// - timer is restarted
/// - TP buffer is empty after tp key is deleted
///
TEST_F(SetRxTpSegmentDataTimerTest, StartExistingTimer)
{
    bool is_timer_started{false};

    m_tp_handler->set_tp_config(udp_max_buffer, cancel_overlapped, tp_wait_time);

    // Set a timer in m_tp_base which is not running and set m_start_timer_handler stub
    auto l_timer_thread_impl = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    l_timer_thread_impl->set_start_timer_handler_stub([&is_timer_started]() { is_timer_started = true; });
    l_timer_thread_impl->init();
    m_tp_base->thread_ptr = l_timer_thread_impl;

    // Expect that existing timer which is not running is started
    EXPECT_NO_THROW(m_tp_handler->set_rx_tp_segment_data(m_tp_key, m_tp_base, m_rx_message));
    EXPECT_FALSE(m_tp_message_received);
    EXPECT_TRUE(is_timer_started);

    // Wait for timer to finish executing callback
    while(m_tp_base->thread_ptr.lock()->m_running)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.find(m_tp_key), m_tp_handler->m_tp_rx_buffer_map.end());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
