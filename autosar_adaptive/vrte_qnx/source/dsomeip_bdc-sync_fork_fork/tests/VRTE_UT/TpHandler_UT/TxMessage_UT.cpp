#include "timer_thread_pool.h"

#include "gtest/gtest.h"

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

class ProcessTxTpMessageTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
        m_tp_handler->set_send_callback(
            [&](byte_vector_t&&, const ip_endpoint_t&, const ip_endpoint_t&, e_send_trigger, const service_instance_t) {
                segments_sent++;
            });
    }
    virtual void TearDown() override
    {
        segments_sent = 0;
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
    const uint32_t burst_size{1};
    const length_t segment_len{0x10};
    const length_t separation_time{100};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    uint8_t segments_sent{0};
    const byte_vector_t
        someip_tp_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x24, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
                      0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B};
};

///
/// @brief Tests sending TP message with multiple segments
///
/// Expected:
/// - segments sent is equal to expected count
/// - function does not throw an exception
///
TEST_F(ProcessTxTpMessageTest, MultipleSegments)
{
    const uint8_t expected_segments_sent{2};

    EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(
        service_instance, burst_size, segment_len, separation_time, src_endpoint, dst_endpoint, someip_tp_msg));

    EXPECT_EQ(expected_segments_sent, segments_sent);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of process_tx_tp_messag() when resize function fails        
///
/// Expected:
/// - throw std::bad_alloc exception if segment_length is greater than allocation limit 
///
TEST_F(ProcessTxTpMessageTest, ProcessTxTpMessageBadAlloc)
{
    const length_t segment_length{0x3E8};

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(m_tp_handler->process_tx_tp_message(service_instance, 
                                                     burst_size, 
                                                     segment_length, 
                                                     separation_time, 
                                                     src_endpoint,
                                                     dst_endpoint, 
                                                     someip_tp_msg), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(service_instance, 
                                                     burst_size, 
                                                     segment_length, 
                                                     separation_time, 
                                                     src_endpoint,
                                                     dst_endpoint, 
                                                     someip_tp_msg););
    
}
#endif // _QNX_

///
/// @brief Tests sending TP message when separation time is zero
///
/// Expected:
/// - segments sent is equal to expected count
/// - function does not throw an exception
///
TEST_F(ProcessTxTpMessageTest, ZeroSeparationTime)
{
    const length_t zero_separation_time{0};
    const uint8_t expected_segments_sent{2};

    EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(
        service_instance, burst_size, segment_len, zero_separation_time, src_endpoint, dst_endpoint, someip_tp_msg));

    EXPECT_EQ(expected_segments_sent, segments_sent);
}

///
/// @brief Tests sending TP message when burst size is greater than one
///
/// Expected:
/// - segments sent is equal to expected count
/// - function does not throw an exception
///
TEST_F(ProcessTxTpMessageTest, BurstSizeGreaterThanOne)
{
    // Test Parameters
    const uint32_t burst_size{3};
    const uint8_t payload_size{160};
    const uint8_t expected_segments_sent{10};

    // TP message to be sent
    byte_vector_t burst_someip_tp_msg{0x00,
                                      0x63,
                                      0x80,
                                      0x01, // Message ID (Service ID/Method ID)
                                      0x00,
                                      0x00,
                                      0x00,
                                      0xA8, // Length
                                      0x00,
                                      0x00,
                                      0x00,
                                      0x01, // Request ID (Client ID/Session ID)
                                      0x01,
                                      0x01,
                                      0x22,
                                      0x00}; // Protocol version, Interface version, Message Type, Return Code
    burst_someip_tp_msg.resize(burst_someip_tp_msg.size() + payload_size);

    EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(
        service_instance, burst_size, segment_len, separation_time, src_endpoint, dst_endpoint, burst_someip_tp_msg));

    EXPECT_EQ(expected_segments_sent, segments_sent);
}

///
/// @brief Tests sending TP message with invalid payload length
///
/// Expected:
/// - no segments are sent
/// - callback is not triggered and msg is discarded
///
TEST_F(ProcessTxTpMessageTest, InvalidPayloadLength)
{
    // TP Message
    byte_vector_t invalid_someip_tp_msg{0x00, 0x63,
                                        0x80, 0x01, // Message ID (Service ID/Method ID)
                                        0x00, 0x00,
                                        0x00, 0x1C, // Length
                                        0x00, 0x00,
                                        0x00, 0x01, // Request ID (Client ID/Session ID)
                                        0x01, 0x01,
                                        0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                                        0x00, 0x01,
                                        0x02, 0x03}; // Payload

    EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(
        service_instance, burst_size, segment_len, separation_time, src_endpoint, dst_endpoint, invalid_someip_tp_msg));

    EXPECT_EQ(0, segments_sent);
}

///
/// @brief Tests sending TP message when invalid callback value is set
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(ProcessTxTpMessageTest, InvalidCbk)
{
    {
        // nullptr callback
        m_tp_handler->set_send_callback(nullptr);

        EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(
            service_instance, burst_size, segment_len, separation_time, src_endpoint, dst_endpoint, someip_tp_msg));
        m_tp_handler.reset();
    }
    {
        // No callback set
        m_tp_handler = std::make_shared<tp_handler>();
        EXPECT_NO_THROW(m_tp_handler->process_tx_tp_message(
            service_instance, burst_size, segment_len, separation_time, src_endpoint, dst_endpoint, someip_tp_msg));
    }
}

class TpHandlerTestTxSegment : public ::testing::Test
{
public:
protected:
    std::shared_ptr<tp_handler> m_tp_handler;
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
/// @brief Tests setting Tx message segment sent when the segment length is less than the message size
///
/// Expected:
/// - function does not throw an exception
/// - contents of the updated tp_segment is correct
///
TEST_F(TpHandlerTestTxSegment, SetTxTpSegmentLengthIsLessThanMsgSize)
{
    // Test Parameters
    length_t segment_len{0x8};
    length_t start_idx(SOMEIP_HDR_FULL_LEN);
    length_t offset_value(0);
    bool is_last_segment{false};
    byte_vector_t tp_segment;
    byte_vector_t
        expected_segment{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Methods ID)
                         0x00, 0x00, 0x00, 0x14, // Length
                         0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                         0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                         0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag
                         0x00, 0x00, 0x00, 0x01, // Payload
                         0x00, 0x01, 0x02, 0x03};

    // TP Message
    byte_vector_t someip_tp_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                                0x00, 0x00, 0x00, 0x1C, // Length
                                0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                                0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                                0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                                0x00, 0x01, 0x02, 0x03, // Payload
                                0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    tp_segment.resize(SOMEIP_AND_TP_HDR_FULL_LEN + segment_len);
    memcpy(tp_segment.data(), someip_tp_msg.data(), SOMEIP_HDR_FULL_LEN);
    tp_segment[IDX_MESSAGE_TYPE] |= TP_FLAG;

    EXPECT_NO_THROW(
        m_tp_handler
            ->set_tx_tp_segment_data(tp_segment, someip_tp_msg, start_idx, offset_value, is_last_segment, segment_len));
    EXPECT_EQ(tp_segment, expected_segment);
}

///
/// @brief Tests setting Tx message segment sent when the segment length is greater than thes message size
///
/// Expected:
/// - function does not throw an exception
/// - contents of the updated tp_segment is correct
///
TEST_F(TpHandlerTestTxSegment, SetTxTpSegmentLengthIsGreaterThanMsgSize)
{
    // Test Parameters
    length_t segment_len{0x14};
    length_t start_idx(SOMEIP_HDR_FULL_LEN);
    length_t offset_value(0);
    bool is_last_segment{false};
    byte_vector_t tp_segment;
    byte_vector_t
        expected_segment{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Methods ID)
                         0x00, 0x00, 0x00, 0x20, // Length
                         0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                         0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                         0x00, 0x00, 0x00, 0x00, //
                         0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag
                         0x00, 0x01, 0x02, 0x03, // Payload
                         0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    // TP Message
    byte_vector_t someip_tp_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                                0x00, 0x00, 0x00, 0x24, // Length
                                0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                                0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                                0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                                0x00, 0x01, 0x02, 0x03, // Payload
                                0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    tp_segment.resize(SOMEIP_AND_TP_HDR_FULL_LEN + segment_len);
    memcpy(tp_segment.data(), someip_tp_msg.data(), SOMEIP_HDR_FULL_LEN);
    tp_segment[IDX_MESSAGE_TYPE] |= TP_FLAG;

    EXPECT_NO_THROW(
        m_tp_handler
            ->set_tx_tp_segment_data(tp_segment, someip_tp_msg, start_idx, offset_value, is_last_segment, segment_len));
    EXPECT_EQ(tp_segment, expected_segment);
}

///
/// @brief Tests setting Tx message segment sent when the segment length is equal to message size
///
/// Expected:
/// - function does not throw an exception
/// - contents of the updated tp_segment is correct
///
TEST_F(TpHandlerTestTxSegment, SetTxTpSegmentLengthIsEqualToMsgSize)
{
    // Test Parameters
    length_t segment_len{0x10};
    length_t start_idx(SOMEIP_HDR_FULL_LEN);
    length_t offset_value(0);
    bool is_last_segment{false};
    byte_vector_t tp_segment;
    byte_vector_t
        expected_segment{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Methods ID)
                         0x00, 0x00, 0x00, 0x1C, // Length
                         0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                         0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                         0x00, 0x00, 0x00, 0x00, //
                         0x00, 0x00, 0x00, 0x10, // Offset & More Segments Flag
                         0x00, 0x01, 0x02, 0x03, // Payload
                         0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B};

    // TP Message
    byte_vector_t
        someip_tp_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x20, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x00, 0x00, 0x10, // Offset & More Segments Flag (More segments = false : last segment)
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B};

    tp_segment.resize(SOMEIP_AND_TP_HDR_FULL_LEN + segment_len);
    memcpy(tp_segment.data(), someip_tp_msg.data(), SOMEIP_HDR_FULL_LEN);
    tp_segment[IDX_MESSAGE_TYPE] |= TP_FLAG;

    EXPECT_NO_THROW(
        m_tp_handler
            ->set_tx_tp_segment_data(tp_segment, someip_tp_msg, start_idx, offset_value, is_last_segment, segment_len));
    EXPECT_EQ(tp_segment, expected_segment);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
