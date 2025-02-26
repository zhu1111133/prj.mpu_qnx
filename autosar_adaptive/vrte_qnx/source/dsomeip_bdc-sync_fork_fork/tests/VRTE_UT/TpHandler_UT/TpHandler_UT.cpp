#include "gtest/gtest.h"

#include "timer_thread_pool.h"

#define private public
#include "tp_handler.h"
#undef private

#include <tuple>

#ifdef _QNX_
#    include <dlfcn.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
timer_thread_pool m_tmr_thr_pool;

namespace testing
{
class TpHandlerTest : public ::testing::Test
{
public:
protected:
    std::shared_ptr<tp_handler> m_tp_handler;
    bool m_tp_message_received = false;

    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
        ara::log::log_message = "";
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
};

buffer_key_s set_buffer_key()
{
    std::shared_ptr<tp_handler> tp_handler_ptr = std::make_shared<tp_handler>();
    buffer_key_s tp_key;
    ip_endpoint_t src_endpoint{"192.168.1.10", 8000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    instance_id_t instance_id{0x13};
    byte_vector_t rx_segment{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                             0x00, 0x00, 0x00, 0x1C, // Length
                             0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                             0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                             0x00, 0x00, 0x00, 0x01, // Offset & More Segments Flag (More segments = true)
                             0x00, 0x01, 0x02, 0x03, // Payload
                             0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    tp_handler_ptr->set_buffer_key(rx_segment, src_endpoint, dst_endpoint, instance_id, tp_key);
    return tp_key;
}

///
/// @brief Tests the behavior of tp_handler::timer_cbk()
///        when the buffer is deleted when the timer expires and
///        the thread_ptr is not yet expired
///
/// Expected:
/// - buffer is deleted
/// - tp_key does not exist in the map
///
TEST_F(TpHandlerTest, TimerCbkTimerThreadNotExpired)
{
    buffer_key_s tp_key = set_buffer_key();

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    rx_buffer_ptr_t tp_base                  = m_tp_handler->m_tp_rx_buffer_map[tp_key];
    auto thread_ptr                          = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);
    tp_base->thread_ptr                      = thread_ptr;

    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 1);

    // Execute test
    m_tp_handler->timer_cbk(tp_key, tp_base);

    // Expect that tp_key does not exist
    rx_buffer_map_itr_t buffer_itr = m_tp_handler->m_tp_rx_buffer_map.find(tp_key);
    EXPECT_TRUE(buffer_itr == m_tp_handler->m_tp_rx_buffer_map.end());

    // Expect that buffer is deleted
    EXPECT_TRUE(m_tp_handler->m_tp_rx_buffer_map.empty());
}

///
/// @brief Tests the behavior of tp_handler::timer_cbk()
///        when the buffer is deleted when the timer expires and
///        the thread_ptr is expired
///
/// Expected:
/// - buffer is not deleted
///
TEST_F(TpHandlerTest, TimerCbkTimerThreadExpired)
{
    buffer_key_s tp_key = set_buffer_key();
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 0);

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    rx_buffer_ptr_t tp_base                  = m_tp_handler->m_tp_rx_buffer_map[tp_key];
    tp_base->thread_ptr.reset();

    // Execute test
    m_tp_handler->timer_cbk(tp_key, tp_base);

    // Expect that tp_key still exists
    rx_buffer_map_itr_t buffer_itr = m_tp_handler->m_tp_rx_buffer_map.find(tp_key);
    EXPECT_TRUE(buffer_itr != m_tp_handler->m_tp_rx_buffer_map.end());

    // Expect that buffer is not deleted
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 1);
}

class TpHandlerTestDuplicateSegment
    : public ::testing::TestWithParam<std::tuple<uint8_t, bool, bool, uint32_t, uint32_t>>
{
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
};

///
/// @brief Tests the behavior of tp_handler::is_duplicate_segment()
///
/// Expected:
/// - return value is correct based on the specified parameters
///
/// Call to target function is commented out because link error occurs.
/// Target function is an inline function and should be defined in header file
///
TEST_P(TpHandlerTestDuplicateSegment, IsDuplicateSegment)
{
    bool expected_result;
    bool has_unordered_offset;
    uint8_t test_idx;
    uint32_t next_offset;
    uint32_t expected_offset;

    std::tie(test_idx, expected_result, has_unordered_offset, next_offset, expected_offset) = GetParam();

    buffer_key_s tp_key                      = set_buffer_key();
    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    rx_buffer_ptr_t tp_base                  = m_tp_handler->m_tp_rx_buffer_map[tp_key];
    tp_base->next_offset                     = next_offset;
    if (has_unordered_offset)
    {
        tp_base->unordered_offsets.emplace(expected_offset);
    }

    bool actual_result = !expected_result;

    // Execute test
    // EXPECT_NO_THROW(actual_result = m_tp_handler->is_duplicate_segment(tp_base, expected_offset));

    EXPECT_EQ(expected_result, actual_result);
}

///
/// @brief Tests the behavior of tp_handler::is_duplicate_segment() when:
///
/// 1. next offset is less than expected offset + expected offset not found in the list
/// 2. next offset is greater than expected offset + expected offset is found in the list
/// 3. next offset is greater than expected offset + expected offset is not found in the list
/// 4. next offset is less than expected offset + expected offset is not found in the list
///
INSTANTIATE_TEST_SUITE_P(DISABLED_Receive,
                        TpHandlerTestDuplicateSegment,
                        ::testing::Values(std::make_tuple(0, true, true, 8, 16),
                                          std::make_tuple(1, true, false, 16, 8),
                                          std::make_tuple(2, true, true, 16, 8),
                                          std::make_tuple(3, false, false, 8, 16)),
                        [](const ::testing::TestParamInfo<TpHandlerTestDuplicateSegment::ParamType>& info) {
                            std::vector<std::string> testcase_str;
                            testcase_str.push_back("UnsortedSegment");
                            testcase_str.push_back("UnorderedOffsetIsEmpty");
                            testcase_str.push_back("ExistingSegment");
                            testcase_str.push_back("NotExistingSegment");
                            return testcase_str[std::get<0>(info.param)];
                        });

///
/// @brief Tests the behavior of tp_handler::is_duplicate_segment()
///        when the buffer is nullptr
///
/// Expected:
/// - no exception is thrown
///
/// This test case is disabled.
/// Reason: This test case will throw an exception
///         In the current implementation, tp_base pointer
///         is accessed without null checking
///
TEST_F(TpHandlerTest, DISABLED_IsDuplicateSegmentBufferIsNullptr)
{
    bool is_duplicate{true};
    rx_buffer_ptr_t tp_base = nullptr;
    // const length_t expected_offset{8};
    // EXPECT_NO_THROW(is_duplicate = m_tp_handler->is_duplicate_segment(tp_base, expected_offset));
    ASSERT_FALSE(is_duplicate);
}

class TpHandlerTestMessageComplete
    : public ::testing::TestWithParam<std::tuple<uint8_t, bool, bool, bool, uint32_t, uint32_t, uint32_t>>
{
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
};

///
/// @brief Tests the behavior of tp_handler::is_message_complete()
///
/// Expected:
/// - return value is correct based on the specified parameters
///
/// Call to target function is commented out because link error occurs.
/// Target function is an inline function and should be defined in header file
///
TEST_P(TpHandlerTestMessageComplete, IsMessageComplete)
{
    bool expected_result;
    bool is_last_segment;
    bool has_unordered_offset;
    uint8_t test_idx;
    uint32_t total_rx_len;
    uint32_t segment_len;
    uint32_t next_offset;

    std::tie(test_idx, expected_result, is_last_segment, has_unordered_offset, segment_len, total_rx_len, next_offset)
        = GetParam();

    buffer_key_s tp_key                      = set_buffer_key();
    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    rx_buffer_ptr_t tp_base                  = m_tp_handler->m_tp_rx_buffer_map[tp_key];
    tp_base->segment_len                     = segment_len;
    tp_base->total_rx_len                    = total_rx_len;
    tp_base->next_offset                     = next_offset;
    tp_base->is_last_segment_rcvd            = is_last_segment;
    if (has_unordered_offset)
    {
        tp_base->unordered_offsets.emplace(tp_base->next_offset);
    }

    bool actual_result = !expected_result;

    // Execute test
    // EXPECT_NO_THROW(actual_result = m_tp_handler->is_message_complete(tp_base));

    EXPECT_EQ(expected_result, actual_result);
}

///
/// @brief Tests the behavior of tp_handler::is_message_complete() when:
///
/// 1. total payload len is less than last offset + total payload len is less than next offset
///    + unordered offsets is empty + last segment is received
/// 2. total payload len is greater than last offset + total payload len is greater than next offset
///    + unordered offsets is empty + last segment is received
/// 3. total payload len is greater than last offset + total payload len is equal than next offset
///    + unordered offsets is empty + last segment is received
/// 4. total payload len is greater than last offset + total payload len is less than next offset
///    + unordered offsets is not empty + last segment is received
/// 5. total payload len is greater than last offset + total payload len is less than next offset
///    + unordered offsets is empty + last segment is not received
/// 6. total payload len is greater than last offset + total payload len is less than next offset
///    + unordered offsets is empty + last segment is not received
///
INSTANTIATE_TEST_SUITE_P(DISABLED_Receive,
                        TpHandlerTestMessageComplete,
                        ::testing::Values(std::make_tuple(0, false, true, false, 70, 40, 100),
                                          std::make_tuple(1, false, true, false, 5, 25, 5),
                                          std::make_tuple(2, true, true, false, 8, 50, 34),
                                          std::make_tuple(3, false, true, true, 8, 40, 24),
                                          std::make_tuple(4, false, false, true, 8, 40, 24),
                                          std::make_tuple(5, true, true, false, 8, 40, 24)),
                        [](const ::testing::TestParamInfo<TpHandlerTestMessageComplete::ParamType>& info) {
                            std::vector<std::string> testcase_str;
                            testcase_str.push_back("PayloadLenLessThanLastOffset");
                            testcase_str.push_back("PayloadLenGreaterThanNextOffset");
                            testcase_str.push_back("PayloadLenEqualToNextOffset");
                            testcase_str.push_back("UnorderedOffsetNotEmpty");
                            testcase_str.push_back("LastSegmentNotReceived");
                            testcase_str.push_back("MessageIsComplete");
                            return testcase_str[std::get<0>(info.param)];
                        });

///
/// @brief Tests the behavior of tp_handler::is_message_complete()
///        when the tp_base is nullptr
///
/// Expected:
/// - no exception is thrown
///
/// This test case is disabled.
/// Reason: This test case will throw an exception
///         In the current implementation, tp_base pointer
///         is accessed without null checking
///
TEST_F(TpHandlerTest, DISABLED_IsMessageCompleteTpBaseIsNullptr)
{
    bool is_complete{true};
    rx_buffer_ptr_t tp_base = nullptr;

    // Execute test
    // EXPECT_NO_THROW(is_complete = m_tp_handler->is_message_complete(tp_base));
    ASSERT_FALSE(is_complete);
}
///
/// @brief Tests the behavior of tp_handler::is_within_reorder_range
/// when tp_base parameter is a nullptr
///
/// Expected:
/// - return value is false
/// - no exception will occur
///
/// Call to target function is commented out because link error occurs.
/// Target function is an inline function and should be defined in header file
///
TEST_F(TpHandlerTest, DISABLED_IsWithinReorderRangeTpBaseIsNullptr)
{
    const bool expected_result = false;
    // const length_t rx_offset   = 0;
    bool actual_result         = true;
    rx_buffer_ptr_t tp_base    = nullptr;

    // EXPECT_NO_THROW(actual_result = m_tp_handler->is_within_reorder_range(tp_base, rx_offset));

    EXPECT_EQ(expected_result, actual_result);
}

class TpHandlerTestReorder : public ::testing::TestWithParam<std::tuple<uint8_t, bool, uint32_t, uint32_t, uint32_t>>
{
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
};

///
/// @brief Tests the behavior of tp_handler::is_within_reorder_range()
///
/// Expected:
/// - return value is correct based on the specified parameters
///
/// Call to target function is commented out because link error occurs.
/// Target function is an inline function and should be defined in header file
///
TEST_P(TpHandlerTestReorder, IsWithinReorderRange)
{
    bool expected_result;
    uint32_t rx_offset;
    uint32_t segment_len;
    uint32_t next_offset;
    uint8_t test_idx;
    std::tie(test_idx, expected_result, rx_offset, segment_len, next_offset) = GetParam();

    bool actual_result = !expected_result;
    rx_buffer_ptr_t tp_base;

    tp_base              = std::make_shared<buffer_value_s>();
    tp_base->segment_len = segment_len;
    tp_base->next_offset = next_offset;

    // actual_result = m_tp_handler->is_within_reorder_range(tp_base, rx_offset);

    EXPECT_EQ(expected_result, actual_result);
}

///
/// @brief Tests the behavior of tp_handler::is_within_reorder_range() when:
///
/// 1. offset is less than the next offset
/// 2. offset is equal to next offset
/// 3. offset is greater than the next offset
/// 4. offset is equal to max reorder
/// 5. offset is greater than max reorder
///
INSTANTIATE_TEST_SUITE_P(DISABLED_Receive,
                        TpHandlerTestReorder,
                        ::testing::Values(std::make_tuple(0, false, 0, 16, 16),
                                          std::make_tuple(1, true, 16, 16, 16),
                                          std::make_tuple(2, true, 32, 16, 16),
                                          std::make_tuple(3, true, 64, 16, 16),
                                          std::make_tuple(4, false, 80, 16, 16)),
                        [](const ::testing::TestParamInfo<TpHandlerTestReorder::ParamType>& info) {
                            std::vector<std::string> testcase_str;
                            testcase_str.push_back("OffsetIsLessThanNextOffset");
                            testcase_str.push_back("OffsetIsEqualsNextOffset");
                            testcase_str.push_back("OffsetIsGreaterThanNextOffset");
                            testcase_str.push_back("OffsetEqualsMaxReorder");
                            testcase_str.push_back("OffsetGreaterThanMaxReorder");
                            return testcase_str[std::get<0>(info.param)];
                        });

class TpHandlerTestHeader : public ::testing::TestWithParam<std::tuple<uint8_t, bool, bool, uint32_t>>
{
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
};

///
/// @brief Tests the behavior of tp_handler::has_valid_header()
///
/// Expected:
/// - return value is correct based on the specified parameters
///
TEST_P(TpHandlerTestHeader, HasValidHeader)
{
    bool expected_result;
    bool more_flag;
    length_t length;
    uint8_t test_idx;
    std::tie(test_idx, expected_result, more_flag, length) = GetParam();
    bool actual_result                                     = !expected_result;

    actual_result = m_tp_handler->has_valid_header(more_flag, length);

    EXPECT_EQ(expected_result, actual_result);
}

///
/// @brief Tests the behavior of tp_handler::has_valid_header() when:
///
/// 1. length is less than minimum size
/// 2. length is equal to the minimum size
/// 3. more segment flag is false and length is not divisible by 16
/// 4. more segment flag is false and length is divisible by 16
/// 5. more segment flag is true and length is not divisible by 16
/// 6. more segment flag is true and length is divisible by 16
///
INSTANTIATE_TEST_SUITE_P(Receive,
                        TpHandlerTestHeader,
                        ::testing::Values(std::make_tuple(0, false, false, (SOMEIP_AND_TP_HDR_LEN - 1)),
                                          std::make_tuple(1, false, false, SOMEIP_AND_TP_HDR_LEN),
                                          std::make_tuple(2, true, false, (SOMEIP_AND_TP_HDR_LEN + 15)),
                                          std::make_tuple(3, true, false, (SOMEIP_AND_TP_HDR_LEN + 16)),
                                          std::make_tuple(4, false, true, (SOMEIP_AND_TP_HDR_LEN + 15)),
                                          std::make_tuple(5, true, true, (SOMEIP_AND_TP_HDR_LEN + 16))),
                        [](const ::testing::TestParamInfo<TpHandlerTestHeader::ParamType>& info) {
                            std::vector<std::string> testcase_str;
                            testcase_str.push_back("LessThanMinimumSize");
                            testcase_str.push_back("EqualMinimumSize");
                            testcase_str.push_back("LastSegmentLengthNotDivisibleBy16");
                            testcase_str.push_back("LastSegmentLengthDivisibleBy16");
                            testcase_str.push_back("MoreSegmentsLengthNotDivisibleBy16");
                            testcase_str.push_back("MoreSegmentsLengthDivisibleBy16");
                            return testcase_str[std::get<0>(info.param)];
                        });

///
/// @brief Tests the behavior of tp_handler::del_rx_tp_buffer
/// when key exists in the map
///
/// Expected:
/// - m_tp_rx_buffer_map is empty after invoking del_rx_tp_buffer
///
TEST_F(TpHandlerTest, DelRxTpBufferKeyExists)
{
    buffer_key_s tp_key = set_buffer_key();
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 0);

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 1);

    m_tp_handler->del_rx_tp_buffer(tp_key);
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 0);
}

///
/// @brief Tests the behavior of tp_handler::del_rx_tp_buffer
/// when key does not exist in the map
///
/// Expected:
/// - m_tp_rx_buffer_map is not changed after invoking del_rx_tp_buffer
///
TEST_F(TpHandlerTest, DelRxTpBufferKeyDoesNotExist)
{
    buffer_key_s tp_key = set_buffer_key();
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 0);

    m_tp_handler->m_tp_rx_buffer_map[tp_key] = std::make_shared<buffer_value_s>();
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 1);

    tp_key.instance_id = 0x0001;
    m_tp_handler->del_rx_tp_buffer(tp_key);
    EXPECT_EQ(m_tp_handler->m_tp_rx_buffer_map.size(), 1);
}

class TpHandlerTestRxBuffer : public ::testing::Test
{
protected:
    std::shared_ptr<tp_handler> m_tp_handler;
    byte_vector_t segment;
    buffer_key_s tp_key;
    rx_buffer_ptr_t tp_base;

    virtual void SetUp() override
    {
        segment = {0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                   0x00, 0x00, 0x00, 0x1C, // Length
                   0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                   0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                   0x00, 0x00, 0x00, 0x01, // Offset = 64 & More Segments Flag (More segments = true)
                   0x00, 0x01, 0x02, 0x03, // Payload
                   0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

        tp_key  = set_buffer_key();
        tp_base = std::make_shared<buffer_value_s>();

        m_tp_handler                             = std::make_shared<tp_handler>();
        m_tp_handler->m_tp_rx_buffer_map[tp_key] = tp_base;
    }

    virtual void TearDown() override
    {
        tp_base.reset();
        m_tp_handler->m_tp_rx_buffer_map.clear();
        m_tp_handler.reset();
    }
};

///
/// @brief Tests the behavior of tp_handler::update_rx_buffer
/// when tp_base parameter is nullptr
///
/// Expected:
/// - no exception will occur
/// - update_rx_buffer() will return false
///
/// This test case is disabled.
/// Reason: Segmentation fault occurs when this test case is executed.
///          Null checking should be added before accessing any value of tp_base
///
TEST_F(TpHandlerTestRxBuffer, DISABLED_UpdateRxBufferTpBaseIsNullptr)
{
    bool result{true};
    tp_base.reset();
    EXPECT_NO_THROW(result = m_tp_handler->update_rx_buffer(tp_base, segment));
    EXPECT_FALSE(result);

}

///
/// @brief Tests the behavior of tp_handler::update_rx_buffer
/// when offset is outside reassembly range
///
/// Expected:
/// - update_rx_buffer() will return false
/// - tp_base->buffer is not updated
/// - tp_base->total_rx_len is not updated
///
TEST_F(TpHandlerTestRxBuffer, UpdateRxBufferOutsideReorderRange)
{
    // Update TP offset
    segment[19] = 0x41;

    EXPECT_FALSE(m_tp_handler->update_rx_buffer(tp_base, segment));

    EXPECT_EQ(tp_base->buffer.capacity(), 0);
    EXPECT_EQ(tp_base->total_rx_len, 0);
}

///
/// @brief Tests the behavior of tp_handler::update_rx_buffer
/// when received segment is not a duplicate
///
/// Expected:
/// - update_rx_buffer() will return true
/// - tp_base->buffer is updated
/// - tp_base->total_rx_len is updated
///
TEST_F(TpHandlerTestRxBuffer, UpdateRxBufferNewSegment)
{
    // Set Max Rx buffer size
    m_tp_handler->m_max_buffer_size = 100;
    byte_vector_t return_message{0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x1C, //
                                 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x00, //
                                 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, //
                                 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    EXPECT_EQ(tp_base->buffer.size(), 0);
    EXPECT_TRUE(m_tp_handler->update_rx_buffer(tp_base, segment));
    EXPECT_EQ(tp_base->buffer.capacity(), m_tp_handler->m_max_buffer_size);
    EXPECT_EQ(tp_base->buffer.size(), 32);
    EXPECT_EQ(tp_base->total_rx_len, 32);
    EXPECT_EQ(return_message, tp_base->buffer);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of update_rx_buffer() when resize() function fails
///
/// Expected:
/// - update_rx_buffer() will return false if buf_offset + payload_len is greater than allocation limit
///
TEST_F(TpHandlerTestRxBuffer, UpdateRxBufferBadAlloc)
{
    byte_vector_t message(420);
    tp_base->buffer.resize(300);
    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 500;
    }
    EXPECT_FALSE(m_tp_handler->update_rx_buffer(tp_base, message));
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_TRUE(m_tp_handler->update_rx_buffer(tp_base, message));

}
#endif // _QNX_

///
/// @brief Tests the behavior of tp_handler::update_rx_buffer
/// when duplicate segment is received and cancel overlapped flag is true
///
/// Expected:
/// - update_rx_buffer() will return false
/// - tp_base->buffer is not updated
/// - tp_base->total_rx_len is not updated
///
TEST_F(TpHandlerTestRxBuffer, UpdateRxBufferCancelDuplicate)
{
    byte_vector_t payload(16, 1);
    byte_vector_t actual_payload(16, 0);

    // Set TP configuration
    m_tp_handler->m_cancel_overlapped_data = true;

    // Initialize TP buffer
    tp_base->buffer.resize(48); // size of SOMEIP header and 2 segments with length =16
    memcpy(tp_base->buffer.data(), segment.data(), 16);
    memcpy(tp_base->buffer.data() + 16, payload.data(), 16);

    // Initialize TP parameters
    tp_base->total_rx_len = 32;
    tp_base->next_offset  = 0;
    tp_base->unordered_offsets.emplace(0);

    EXPECT_FALSE(m_tp_handler->update_rx_buffer(tp_base, segment));

    // Copy payload from buffer
    memcpy(actual_payload.data(), tp_base->buffer.data() + 16, 16);

    EXPECT_EQ(tp_base->buffer.capacity(), 48);
    EXPECT_EQ(tp_base->buffer.size(), 48);
    EXPECT_EQ(tp_base->total_rx_len, 32);
    EXPECT_EQ(actual_payload, payload);
}

///
/// @brief Tests the behavior of tp_handler::update_rx_buffer
/// when duplicate segment is received and cancel overlapped flag is false
///
/// Expected:
/// - update_rx_buffer() will return true
/// - tp_base->buffer is updated
/// - tp_base->total_rx_len is not updated
///
TEST_F(TpHandlerTestRxBuffer, UpdateRxBufferOverwriteDuplicate)
{
    byte_vector_t payload(16, 1);
    byte_vector_t actual_payload(16, 0);
    byte_vector_t expected_payload(16, 0);

    // Set TP configuration
    m_tp_handler->m_cancel_overlapped_data = false;

    // Initialize TP buffer
    tp_base->buffer.resize(32); // size of SOMEIP header and 2 segments with length =16
    memcpy(tp_base->buffer.data(), segment.data(), 16);
    memcpy(tp_base->buffer.data() + 16, payload.data(), 16);

    // Initialize TP parameters
    tp_base->total_rx_len = 32;
    tp_base->next_offset  = 0;
    tp_base->unordered_offsets.emplace(0);

    EXPECT_TRUE(m_tp_handler->update_rx_buffer(tp_base, segment));

    // Copy payload from buffer
    memcpy(actual_payload.data(), tp_base->buffer.data() + 16, 16);
    memcpy(expected_payload.data(), segment.data() + 20, 16);

    EXPECT_EQ(tp_base->buffer.capacity(), 32);
    EXPECT_EQ(tp_base->buffer.size(), 32);
    EXPECT_EQ(tp_base->total_rx_len, 32);
    EXPECT_EQ(actual_payload, expected_payload);
}

///
/// @brief Tests update_rx_buffer() when rx buffer is already initialized (size != 0)
///
/// Expected:
/// - No exception will be thrown by update_rx_buffer()
/// - update_rx_buffer() will return true
/// - Rx Buffer is updated based on payload values of message segment
///
TEST_F(TpHandlerTestRxBuffer, UpdateRxBufferInitializedByteVector)
{
    byte_vector_t return_message{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, //
                                 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, //
                                 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, //
                                 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    bool result{false};
    tp_base->buffer = ara::core::Vector<uint8_t>(32, 0x00);
    EXPECT_NO_THROW(result = m_tp_handler->update_rx_buffer(tp_base, segment));
    EXPECT_TRUE(result);
    EXPECT_EQ(return_message, tp_base->buffer);
}

///
/// @brief Tests the behavior of tp_handler::update_rx_next_offset
/// when tp_base parameter is nullptr
///
/// Expected:
/// - no exception will occur
///
/// This test case is disabled.
/// Reason: Segmentation fault occurs when this test case is executed.
///          Null checking should be added before accessing any value of tp_base
///
TEST_F(TpHandlerTest, DISABLED_UpdateRxNextOffsetTpBaseIsNullptr)
{
    rx_buffer_ptr_t tp_base = nullptr;
    EXPECT_NO_THROW(m_tp_handler->update_rx_next_offset(tp_base, 0));
}

///
/// @brief Tests the behavior of tp_handler::update_rx_next_offset
/// when received segment's offset is same as next expected offset
///
/// Expected:
/// - next_offset is updated based on segment length
/// - unordered_offsets is not updated
///
TEST_F(TpHandlerTest, UpdateRxNextOffsetExpectedOffset)
{
    const length_t rx_offset = 0;
    rx_buffer_ptr_t tp_base  = std::make_shared<buffer_value_s>();
    tp_base->next_offset     = 0;
    tp_base->segment_len     = 16;

    m_tp_handler->update_rx_next_offset(tp_base, rx_offset);

    EXPECT_EQ(tp_base->next_offset, 16);
    EXPECT_TRUE(tp_base->unordered_offsets.empty());
}

///
/// @brief Tests the behavior of tp_handler::update_rx_next_offset
/// when received segment's offset is same as next expected offset
/// and was already received previously
///
/// Expected:
/// - next_offset is updated based on segment length
/// - unordered_offsets is not updated
///
TEST_F(TpHandlerTest, UpdateRxNextOffsetExpectedOffsetAlreadyReceived)
{
    const length_t rx_offset = 32;
    rx_buffer_ptr_t tp_base  = std::make_shared<buffer_value_s>();
    tp_base->next_offset     = 32;
    tp_base->segment_len     = 16;
    tp_base->unordered_offsets.emplace(48);

    m_tp_handler->update_rx_next_offset(tp_base, rx_offset);

    EXPECT_EQ(tp_base->next_offset, 64);
    EXPECT_TRUE(tp_base->unordered_offsets.empty());
}

///
/// @brief Tests the behavior of tp_handler::update_rx_next_offset
/// when received segment's offset is not the same as next expected offset
/// but still within the reordered range
///
/// Expected:
/// - next_offset is updated based on segment length
/// - unordered_offsets is not updated
///
TEST_F(TpHandlerTest, UpdateRxNextOffsetAdvancedOffset)
{
    const length_t rx_offset = 16;
    rx_buffer_ptr_t tp_base  = std::make_shared<buffer_value_s>();
    tp_base->next_offset     = 0;
    tp_base->segment_len     = 16;

    m_tp_handler->update_rx_next_offset(tp_base, rx_offset);

    EXPECT_EQ(tp_base->next_offset, 0);
    EXPECT_FALSE(tp_base->unordered_offsets.empty());
    EXPECT_TRUE(tp_base->unordered_offsets.find(rx_offset) != tp_base->unordered_offsets.end());
}

///
/// @brief Tests the behavior of tp_handler::set_uint_value
/// when buffer is empty
///
/// Expected:
/// - buffer is not updated
/// - no exception is thrown
///
/// This test case is disabled.
/// Reason: Segmentation fault occurs when this case is executed.
/// Elements are accessed even if buffer is empty.
///
TEST_F(TpHandlerTest, DISABLED_SetUintValueEmptyBuffer)
{
    byte_vector_t buffer;
    const uint32_t offset = 0;
    const uint32_t value  = 0x01020304;

    EXPECT_NO_THROW(m_tp_handler->set_uint_value(buffer, offset, value));

    EXPECT_EQ(buffer.size(), 0);
}

///
/// @brief Tests the behavior of tp_handler::set_uint_value
/// when buffer is not empty but offset exceeds buffer size
///
/// Expected:
/// - buffer is not updated
/// - no exception is thrown
///
/// This test case is disabled.
/// Reason: Segmentation fault occurs when this case is executed.
/// Elements are accessed even if offset is beyond buffer's size.
///
TEST_F(TpHandlerTest, DISABLED_SetUintValueInvalidOffset)
{
    byte_vector_t buffer(4, 0);
    const uint32_t offset = 2;
    const uint32_t value  = 0x01020304;

    EXPECT_NO_THROW(m_tp_handler->set_uint_value(buffer, offset, value));

    EXPECT_EQ(buffer[0], 0);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
}

///
/// @brief Tests the behavior of tp_handler::set_uint_value
/// when buffer is not empty and offset within buffer size
///
/// Expected:
/// - buffer is updated
/// - no exception is thrown
///
TEST_F(TpHandlerTest, SetUintValueValid)
{
    byte_vector_t buffer(4, 0);
    const uint32_t offset = 0;
    const uint32_t value  = 0x01020304;

    EXPECT_NO_THROW(m_tp_handler->set_uint_value(buffer, offset, value));

    EXPECT_EQ(buffer[0], 1);
    EXPECT_EQ(buffer[1], 2);
    EXPECT_EQ(buffer[2], 3);
    EXPECT_EQ(buffer[3], 4);
}

///
/// @brief Tests setting TP config
///
/// Expected:
/// - function does not throw an exception
/// - max_rx_buffer_size is set correctly
/// - tp_wait_time is set correctly
/// - cancel_overlapped_data is false
///
TEST_F(TpHandlerTest, SetTpConfigValidValue)
{
    // Test Parameters
    const length_t max_rx_buffer_size{1};
    const length_t tp_wait_time{180000};
    uint64_t expected_max_rx_buffer_size{static_cast<uint64_t>(max_rx_buffer_size) * SIZEOF_MB_IN_BYTES};

    EXPECT_NO_THROW(m_tp_handler->set_tp_config(max_rx_buffer_size, false, tp_wait_time));
    EXPECT_EQ(m_tp_handler->m_max_buffer_size, expected_max_rx_buffer_size);
    EXPECT_FALSE(m_tp_handler->m_cancel_overlapped_data);
    EXPECT_EQ(m_tp_handler->m_tp_wait_time, tp_wait_time);
}

///
/// @brief Tests for getting the tp offset in a received tp segment
///
/// Expected:
/// - message offset is equal to expected msg offset
///
/// Call to target function is commented out because link error occurs.
/// Target function is an inline function and should be defined in header file
///
TEST_F(TpHandlerTest, GetRxTpOffsetValidSegment)
{
    // Test Parameters
    // uint32_t expected_msg_offset{0x100};
    byte_vector_t
        someip_tp_segment{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                          0x00, 0x00, 0x00, 0x1C, // Length
                          0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                          0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                          0x00, 0x00, 0x01, 0x01, // Offset & More Segments Flag (More segments = true)
                          0x00, 0x01, 0x02, 0x03, // Payload
                          0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    //uint32_t msg_offset = m_tp_handler->get_rx_tp_offset(someip_tp_segment);
    //EXPECT_EQ(msg_offset, expected_msg_offset);
}

///
/// @brief Tests for getting the tp offset in a received tp segment
///
/// Expected:
/// - function does not throw an exception
/// 
/// This test case is disabled.
/// Reason: Segmentation fault occurs when this case is executed.
/// Elements are accessed even if offset is beyond buffer's size.
/// 
/// Call to target function is commented out because link error occurs.
/// Target function is an inline function and should be defined in header file
///
TEST_F(TpHandlerTest, DISABLED_GetRxTpOffsetEmptySegment)
{
    // Test Parameters
    byte_vector_t someip_tp_segment{};

    //EXPECT_NO_THROW(m_tp_handler->get_rx_tp_offset(someip_tp_segment));
}

///
/// @brief Tests the behavior of LogStream operator<< overload for buffer_key_s
///
/// Expected:
/// - logged message is correct based on the values of tp_key
/// - no exception is thrown
///
TEST_F(TpHandlerTest, LogStreamOperatorBufferKey)
{
    buffer_key_s tp_key;
    tp_key.msg_id    = 0x00638001;
    tp_key.client_id = 0x037f;
    const ara::core::String expected_log_message{"message id:6520833client id:895"};

    ara::log::LogStream log_stream;

    // Execute overloaded operator directly
    // Message will be stored in ara::log::log_message based on stubs
    EXPECT_NO_THROW(log_stream << tp_key);

    EXPECT_EQ(expected_log_message, ara::log::log_message);
}

class TpHandlerTestStopTimer : public ::testing::TestWithParam<std::tuple<uint8_t, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
        m_tmr_thr_pool.m_timer_thread_pool.clear();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
};

///
/// @brief Tests the behavior of tp_handler::stop_rx_tp_timer()
///
/// Expected:
/// - return value is correct based on the specified parameters
/// - no exception is thrown
///
TEST_P(TpHandlerTestStopTimer, StopRxTpTimer)
{
    m_tmr_thr_pool.set_max_size(1);
    bool expected_result, is_thread_ptr_expired;
    uint8_t test_idx;

    std::tie(test_idx, expected_result, is_thread_ptr_expired) = GetParam();
    auto thread_ptr   = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    auto thread_state = thread_state::E_AVAILABLE;

    rx_buffer_ptr_t tp_base = std::make_shared<buffer_value_s>();

    if (!is_thread_ptr_expired)
    {
        thread_state        = thread_state::E_IN_USE;
        tp_base->thread_ptr = thread_ptr;
    }

    {
        std::lock_guard<std::mutex> lock(m_tmr_thr_pool.m_timer_thread_pool_mutex);
        m_tmr_thr_pool.m_timer_thread_pool.emplace(m_tmr_thr_pool.m_timer_thread_pool.end(),
                                                   std::make_shared<timer_thread_impl>(thread_state));
    }

    // Execute test
    EXPECT_NO_THROW(m_tp_handler->stop_rx_tp_timer(tp_base));
    auto timer_thread = m_tmr_thr_pool.get_timer_thread();
    EXPECT_EQ(expected_result, timer_thread.expired());
}

///
/// @brief Tests the behavior of tp_handler::stop_rx_tp_timer() when:
///
/// 1. p_tp_base is not nullptr + thread_ptr expired
/// 2. p_tp_base is not nullptr + thread_ptr not expired
///
INSTANTIATE_TEST_SUITE_P(StopRxTpTimer,
                        TpHandlerTestStopTimer,
                        ::testing::Values(std::make_tuple(0, false, true), std::make_tuple(1, true, false)),
                        [](const ::testing::TestParamInfo<TpHandlerTestStopTimer::ParamType>& info) {
                            std::vector<std::string> testcase_str;
                            testcase_str.push_back("ThreadPtrExpired");
                            testcase_str.push_back("ThreadPtrNotExpired");
                            return testcase_str[std::get<0>(info.param)];
                        });

///
/// @brief Tests the behavior of tp_handler::stop_rx_tp_timer()
///        when the tp_base is nullptr/uninitialized
///
/// Expected:
/// - no exception is thrown
///
TEST_F(TpHandlerTest, StopRxTpTimerTpBaseIsNullptr)
{
    rx_buffer_ptr_t uninitialized_ptr, null_ptr{nullptr};
    // Test function when ptr is uninitialized
    EXPECT_NO_THROW(m_tp_handler->stop_rx_tp_timer(uninitialized_ptr));

    // Test function when ptr is null
    EXPECT_NO_THROW(m_tp_handler->stop_rx_tp_timer(null_ptr));
}

class TpHandlerTestStop : public ::testing::TestWithParam<std::tuple<uint8_t, bool, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        m_tp_handler = std::make_shared<tp_handler>();
        m_tmr_thr_pool.m_timer_thread_pool.clear();
    }
    virtual void TearDown() override
    {
        m_tp_handler.reset();
    }
    std::shared_ptr<tp_handler> m_tp_handler;
};

///
/// @brief Tests the behavior of tp_handler::stop()
///
/// Expected:
/// - return value is correct based on the specified parameters
/// - no exception is thrown
///
TEST_P(TpHandlerTestStop, StopTpHandler)
{
    m_tmr_thr_pool.set_max_size(1);
    bool expected_result, is_buffer_empty, is_thread_ptr_expired;
    uint8_t test_idx;

    std::tie(test_idx, expected_result, is_buffer_empty, is_thread_ptr_expired) = GetParam();

    auto thread_ptr   = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    auto thread_state = thread_state::E_AVAILABLE;
    std::weak_ptr<timer_thread_impl> timer_thread;

    rx_buffer_ptr_t tp_base = std::make_shared<buffer_value_s>();

    if (!is_buffer_empty)
    {
        buffer_key_s tp_key = set_buffer_key();
        if (!is_thread_ptr_expired)
        {
            thread_state        = thread_state::E_IN_USE;
            tp_base->thread_ptr = thread_ptr;
        }
        m_tp_handler->m_tp_rx_buffer_map[tp_key] = tp_base;
    }

    {
        std::lock_guard<std::mutex> lock(m_tmr_thr_pool.m_timer_thread_pool_mutex);
        m_tmr_thr_pool.m_timer_thread_pool.emplace(m_tmr_thr_pool.m_timer_thread_pool.end(),
                                                   std::make_shared<timer_thread_impl>(thread_state));
    }

    // Execute test
    EXPECT_NO_THROW(m_tp_handler->stop());
    if (!is_buffer_empty)
    {
        timer_thread = m_tmr_thr_pool.get_timer_thread();
        EXPECT_EQ(expected_result, timer_thread.expired());
    }
    EXPECT_TRUE(m_tp_handler->m_tp_rx_buffer_map.empty());
}

///
/// @brief Tests the behavior of tp_handler::stop() when:
///
/// 1. m_tp_rx_buffer_map is empty
/// 2. m_tp_rx_buffer_map + thread_ptr expired
/// 3. m_tp_rx_buffer_map + thread_ptr not expired
///
INSTANTIATE_TEST_SUITE_P(
    Stop,
    TpHandlerTestStop,
    ::testing::Values(std::make_tuple(0, false, true, true),
                      std::make_tuple(1, false, false, true),
                      std::make_tuple(2, true, false, false)),
    [](const ::testing::TestParamInfo<TpHandlerTestStop::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("MapIsEmpty");
        testcase_str.push_back("ThreadPtrExpired");
        testcase_str.push_back("ThreadPtrNotExpired");
        return testcase_str[std::get<0>(info.param)];
    });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
