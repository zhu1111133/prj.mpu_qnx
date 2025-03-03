#include "gtest/gtest.h"

#define private public
#include "accumulation_handler.h"
#include "thread_pool.h"
#include "timer_thread_impl.h"
#include "timer_thread_pool.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{

extern thread_pool m_thr_pool;
extern timer_thread_pool m_tmr_thr_pool;

namespace testing
{
class AccumulationHandlerTestRx : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_accumulation_handler = std::make_shared<accumulation_handler>();
    }
    virtual void TearDown() override
    {
        if (!m_thr_pool.is_empty())
        {
            m_thr_pool.stop();
        }

        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }

        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        m_thr_pool.reset_pool_size();
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }

    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    byte_vector_t buffer{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                         0x00, 0x00, 0x00, 0x10, // Length
                         0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                         0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                         0x00, 0x01, 0x02, 0x03, // Payload
                         0x04, 0x05, 0x06, 0x07};
};

///
/// @brief Tests the behavior of  get_someip_header_len()
/// when retrieving the length field of a SOME/IP message using zero offset value
///
/// Expected:
/// - Return is equal to expected_length
///
TEST_F(AccumulationHandlerTestRx, GetSomeipHeaderLenZeroOffset)
{
    // Test Parameters
    const length_t expected_length{0x10};
    const uint32_t offset{0};

    EXPECT_EQ(m_accumulation_handler->get_someip_header_len(buffer, offset), expected_length);
}

///
/// @brief Tests the behavior of parse_accumulated_data()
/// when message is valid
///
/// Expected:
/// - Segmented messages are retrieved
/// - Returned messages are same with expected messages
///
TEST_F(AccumulationHandlerTestRx, ParseAccumulatedDataValidMsg)
{
    // Test Parameters
    // Create byte vectors with 4 accumulated messages
    byte_vector_t msgs(begin(buffer), end(buffer));
    msgs.insert(msgs.end(), buffer.data(), buffer.data() + buffer.size());
    msgs.insert(msgs.end(), buffer.data(), buffer.data() + buffer.size());
    msgs.insert(msgs.end(), buffer.data(), buffer.data() + buffer.size());

    std::list<byte_vector_t> expected_msgs{buffer, buffer, buffer, buffer};
    std::list<byte_vector_t> return_msgs = m_accumulation_handler->parse_accumulated_data(msgs);

    EXPECT_EQ(expected_msgs, return_msgs);
}

///
/// @brief Tests the behavior of parse_accumulated_data()
/// when message is empty
///
/// Expected:
/// - No segmented message will be retrieved
///
TEST_F(AccumulationHandlerTestRx, ParseAccumulatedDataEmptyVectorMsg)
{
    // Test Parameters
    const size_t msg_list_size{0};
    byte_vector_t buffer;

    EXPECT_EQ(m_accumulation_handler->parse_accumulated_data(buffer).size(), msg_list_size);
}

///
/// @brief Tests the behavior of parse_accumulated_data()
/// when message contains invalid length
///
/// Expected:
/// - No segmented message will be retrieved
///
TEST_F(AccumulationHandlerTestRx, ParseAccumulatedDataInvalidMsgLen)
{
    // Test Parameters
    size_t msg_list_size{0};
    byte_vector_t
        invalid_len_buffer{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                           0x00, 0x0B, 0x00, 0x10, // Length
                           0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                           0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                           0x00, 0x01, 0x02, 0x03, // Payload
                           0x04, 0x05, 0x06, 0x07};

    EXPECT_EQ(m_accumulation_handler->parse_accumulated_data(invalid_len_buffer).size(), msg_list_size);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
