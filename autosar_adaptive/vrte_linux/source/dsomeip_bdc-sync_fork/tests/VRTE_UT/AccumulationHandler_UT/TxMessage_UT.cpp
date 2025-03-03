#include "log_stream.h"

#include "gtest/gtest.h"
#define private public
#include "accumulation_handler.h"
#include "thread_pool.h"
#include "timer_thread_impl.h"
#include "timer_thread_pool.h"
#undef private

#define D_ZERO_BYTE static_cast<uint8_t>(0x0)
#define D_ONE_BYTE static_cast<uint8_t>(0x1)
#define D_NINE_BYTES static_cast<uint8_t>(0x9)
#define D_TEN_BYTES static_cast<uint8_t>(0xA)
#define D_ELEVEN_BYTES static_cast<uint8_t>(0xB)

#define D_WO_THRESHOLD static_cast<uint16_t>(0x0)
#define D_W_THRESHOLD static_cast<uint16_t>(0xA)

#define D_WO_TIMEOUT static_cast<uint32_t>(0x0)
#define D_W_TIMEOUT static_cast<uint32_t>(0x1)

namespace ara
{
namespace com
{
namespace someip
{

// Initialize thread pool and timer thread pool instances used in accumulation_handler implementation
extern thread_pool m_thr_pool;
extern timer_thread_pool m_tmr_thr_pool;

namespace testing
{

class AccumulationSendBufferTest : public ::testing::TestWithParam<std::tuple<int, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x63, 0x13, 0x01};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
    }
    virtual void TearDown() override
    {
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    const byte_vector_t bytes{0x00, 0x63, 0x80, 0x01, 0x00, 0x0B, 0x00, 0x10};
};

///
/// @brief Tests the behavior of accumulation_handler::send_buffer()
///
/// Expected:
/// - Correct values are returned by the registered callback
///
TEST_P(AccumulationSendBufferTest, SendBuffer)
{
    // initialize parameters for getting the passed parameters
    bool handler_set{false}, msg_set{false}, handler_invoked{false};
    int idx;
    byte_vector_ptr_t msg;
    std::tie(idx, handler_set, msg_set) = GetParam();
    buffer_key_t key                    = std::make_tuple(src, dst, service_instance);
    std::tuple<byte_vector_t, ip_endpoint_t, ip_endpoint_t, e_send_trigger, service_instance_t> expected_values,
        actual_values;
    expected_values = std::make_tuple(bytes, src, dst, e_send_trigger::ACCUMULATION_CALLBACK, service_instance);

    if (handler_set)
    {
        m_accumulation_handler->set_send_callback(
            [&handler_invoked, &actual_values](byte_vector_t message,
                                               const ip_endpoint_t& src,
                                               const ip_endpoint_t& dst,
                                               e_send_trigger send_trigger,
                                               const service_instance_t service_instance) {
                actual_values   = std::make_tuple(message, src, dst, send_trigger, service_instance);
                handler_invoked = true;
            });
    }

    if (msg_set)
    {
        msg = std::make_shared<byte_vector_t>(bytes);
    }

    EXPECT_NO_THROW(m_accumulation_handler->send_buffer(key, msg));

    if ((handler_set) && (msg))
    {
        EXPECT_EQ(expected_values, actual_values);
        EXPECT_TRUE(msg->empty());
        EXPECT_TRUE(handler_invoked);
    }
    else
    {
        EXPECT_FALSE(handler_invoked);
    }
}

///
/// @brief Tests the behavior of accumulation_handler::send_buffer() when:
///
/// 1. handler is set + msg is not nullptr
/// 2. handler is set + msg is nullptr
/// 3. handler is not set + msg is nullptr
/// 4. handler is not set + msg is not nullptr
///
/// Test parameters:
/// - index           Index used for accessing the testcase_str for test type printing
/// - handler_set     True if handler is set, otherwise False
/// - invalid_ptr     True if buffer is nullptr, otherwise False
///
INSTANTIATE_TEST_SUITE_P(Send,
                         AccumulationSendBufferTest,
                         ::testing::Values(std::make_tuple(0, true, true),
                                           std::make_tuple(1, true, false),
                                           std::make_tuple(2, false, true),
                                           std::make_tuple(3, false, false)),
                         [](const ::testing::TestParamInfo<AccumulationSendBufferTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("ValidHandlerValidMsg");
                             testcase_str.push_back("ValidHandlerInvalidMsg");
                             testcase_str.push_back("InvalidHandlerValidMsg");
                             testcase_str.push_back("InvalidHandlerInvalidMsg");
                             return testcase_str[std::get<0>(info.param)];
                         });

class AccumulationStopTimerTest : public ::testing::TestWithParam<std::tuple<int, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x63, 0x13, 0x01};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
        m_timer_thread_impl    = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
        m_timer_thread_impl->register_stop_timer_stub([this]() { stop_called = true; });
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    bool stop_called{false};
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    std::shared_ptr<timer_thread_impl> m_timer_thread_impl;
};

///
/// @brief Tests the behavior of accumulation_handler::stop_timer()
///
/// Expected:
/// - Timer is stopped and timer key is erased from the map
///
TEST_P(AccumulationStopTimerTest, StopTimer)
{
    // initialize parameters for getting the passed parameters
    bool map_empty{false}, timer_expired{false};
    int idx;
    std::tie(idx, map_empty, timer_expired) = GetParam();
    buffer_key_t key                        = std::make_tuple(src, dst, service_instance);

    if (!map_empty)
    {
        std::weak_ptr<timer_thread_impl> timer_ptr;
        if (!timer_expired)
        {
            m_tmr_thr_pool.set_max_size(1);
        }
        timer_ptr                                = m_tmr_thr_pool.get_timer_thread();
        m_accumulation_handler->m_timer_map[key] = timer_ptr;
    }

    EXPECT_NO_THROW(m_accumulation_handler->stop_timer(key));

    if ((!map_empty) && (!timer_expired))
    {
        EXPECT_TRUE(stop_called);
    }
    else
    {
        EXPECT_FALSE(stop_called);
    }
    EXPECT_TRUE(m_accumulation_handler->m_timer_map.empty());
}

///
/// @brief Tests the behavior of accumulation_handler::stop_timer() when:
///
/// 1. map is empty + timer is expired
/// 2. map is empty + timer is not expired
/// 3. map is not empty + timer is expired
/// 4. map is not empty + timer is not expired
///
/// Test parameters:
/// - index           Index used for accessing the testcase_str for test type printing
/// - single_buffer   True if map is empty before sending a new msg, otherwise False
/// - timer_expired   True if timer is expired, otherwise False
///
INSTANTIATE_TEST_SUITE_P(Stop,
                         AccumulationStopTimerTest,
                         ::testing::Values(std::make_tuple(0, true, true),
                                           std::make_tuple(1, true, false),
                                           std::make_tuple(2, false, true),
                                           std::make_tuple(3, false, false)),
                         [](const ::testing::TestParamInfo<AccumulationStopTimerTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyMapExpiredTimer");
                             testcase_str.push_back("EmptyMapValidTimer");
                             testcase_str.push_back("UnemptyMapExpiredTimer");
                             testcase_str.push_back("UnemptyMapValidTimer");
                             return testcase_str[std::get<0>(info.param)];
                         });

class AccumulationBufferTimeoutTest : public ::testing::TestWithParam<std::tuple<int, bool, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x63, 0x13, 0x01};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
        m_timer_thread_impl    = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
        m_timer_thread_impl->register_stop_timer_stub([this]() { stop_called = true; });
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    bool stop_called{false};
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    std::shared_ptr<timer_thread_impl> m_timer_thread_impl;
    const byte_vector_t bytes{0x00, 0x63, 0x80, 0x01, 0x00, 0x0B, 0x00, 0x10};
};

///
/// @brief Tests the behavior of accumulation_handler::buffer_timeout()
///
/// Expected:
/// - No exception is thrown
/// - Message is sent
/// - Timer is stopped
///
TEST_P(AccumulationBufferTimeoutTest, BufferTimeout)
{
    // initialize parameters for getting the passed parameters
    bool map_empty{false}, buffer_valid{false}, buffer_empty{false}, expected_handler_invoked{false},
        actual_handler_invoked{false};
    int idx;
    std::tie(idx, map_empty, buffer_valid, buffer_empty) = GetParam();
    buffer_key_t key                                     = std::make_tuple(src, dst, service_instance);
    byte_vector_ptr_t buffer;

    std::weak_ptr<timer_thread_impl> timer_ptr;
    m_tmr_thr_pool.set_max_size(2);
    timer_ptr                                = m_tmr_thr_pool.get_timer_thread();
    m_accumulation_handler->m_timer_map[key] = timer_ptr;

    if (!map_empty)
    {
        if (buffer_valid)
        {
            buffer = std::make_shared<byte_vector_t>();
            if (!buffer_empty)
            {
                m_accumulation_handler->set_send_callback(
                    [&actual_handler_invoked](byte_vector_t,
                                              const ip_endpoint_t&,
                                              const ip_endpoint_t&,
                                              e_send_trigger,
                                              const service_instance_t) { actual_handler_invoked = true; });
                buffer                   = std::make_shared<byte_vector_t>(bytes);
                expected_handler_invoked = true;
            }
        }
        m_accumulation_handler->m_buffer_map[key] = buffer;
    }

    EXPECT_NO_THROW(m_accumulation_handler->buffer_timeout(key));
    EXPECT_EQ(expected_handler_invoked, actual_handler_invoked);
    EXPECT_TRUE(stop_called);
}

///
/// @brief Tests the behavior of accumulation_handler::buffer_timeout() when:
///
/// 1. map is empty + buffer is null + buffer size is empty
/// 2. map is not empty + buffer is null + buffer size is empty
/// 3. map is not empty + buffer is not null + buffer size is empty
/// 4. map is not empty + buffer is not null + buffer size is not empty
///
/// Test parameters:
/// - index           Index used for accessing the testcase_str for test type printing
/// - single_buffer   True if map is empty before sending a new msg, otherwise False
/// - valid_buffer    True if buffer is initialized, otherwise False
/// - empty_buffer    True if buffer has no contents, otherwise False
///
INSTANTIATE_TEST_SUITE_P(Timeout,
                         AccumulationBufferTimeoutTest,
                         ::testing::Values(std::make_tuple(0, true, false, true),
                                           std::make_tuple(1, false, false, true),
                                           std::make_tuple(2, false, true, true),
                                           std::make_tuple(3, false, true, false)),
                         [](const ::testing::TestParamInfo<AccumulationBufferTimeoutTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyMap");
                             testcase_str.push_back("UnemptyMapNullptrBuffer");
                             testcase_str.push_back("UnemptyMapEmptyBuffer");
                             testcase_str.push_back("UnemptyMapValidBuffer");
                             return testcase_str[std::get<0>(info.param)];
                         });

class AccumulationStartTimerTest : public ::testing::TestWithParam<std::tuple<int, size_t, uint32_t, bool>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x63, 0x13, 0x01};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
        m_timer_thread_impl    = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);

        m_timer_thread_impl->register_set_timer_stub([this](uint32_t value) { actual_timeout = value; });
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    std::shared_ptr<timer_thread_impl> m_timer_thread_impl;
    uint32_t actual_timeout{D_ONE_MS};
    const byte_vector_t bytes{0x00, 0x63, 0x80, 0x01, 0x00, 0x0B, 0x00, 0x10};
};

///
/// @brief Tests the behavior of accumulation_handler::start_timer()
///
/// Expected:
/// - No exception is thrown
/// - Timer is started correctly
///
TEST_P(AccumulationStartTimerTest, StartTimer)
{
    // initialize parameters for getting the passed parameters
    bool map_empty{false}, actual_timer_started{false}, expected_timer_started{false};
    int idx;
    size_t pool_size;
    uint32_t expected_timeout;
    std::tie(idx, pool_size, expected_timeout, map_empty) = GetParam();
    buffer_key_t key                                      = std::make_tuple(src, dst, service_instance);
    byte_vector_ptr_t buffer;

    if (!map_empty)
    {
        std::weak_ptr<timer_thread_impl> timer_ptr;
        m_tmr_thr_pool.set_max_size(pool_size);
        if (pool_size > 0)
        {
            expected_timer_started = true;
        }
        timer_ptr                                = m_tmr_thr_pool.get_timer_thread();
        m_accumulation_handler->m_timer_map[key] = timer_ptr;
        {
            std::lock_guard<std::mutex> lock(m_accumulation_handler->m_timer_mutex);
            if (!timer_ptr.expired())
            {
                m_accumulation_handler->m_timer_map[key].lock()->set_timer(std::chrono::milliseconds(expected_timeout));
            }
        }
    }
    EXPECT_NO_THROW(actual_timer_started = m_accumulation_handler->start_timer(key, expected_timeout));
    EXPECT_EQ(expected_timer_started, actual_timer_started);
    EXPECT_EQ(expected_timeout, actual_timeout);
}

///
/// @brief Tests the behavior of accumulation_handler::start_timer() when:
///
/// 1. no timer available + default timeout time + map is empty
/// 2. have timer available + default timeout time + map is empty
/// 3. no timer available + default timeout time + map is not empty
/// 4. have timer available + 20 ms timeout time + map is not empty
/// 5. have timer available + 10 ms timeout time + map is not empty
/// 6. have timer available + default timeout time + map is not empty
///
/// Test parameters:
/// - index           Index used for accessing the testcase_str for test type printing
/// - pool_size       Available threads in the timer thread pool
/// - timeout         Timeout set to trigger sending of buffer
/// - single_buffer   True if map is empty before sending a new msg, otherwise False
///
INSTANTIATE_TEST_SUITE_P(Timer,
                         AccumulationStartTimerTest,
                         ::testing::Values(std::make_tuple(0, 0, D_ONE_MS, true),
                                           std::make_tuple(1, 1, D_ONE_MS, true),
                                           std::make_tuple(2, 0, D_ONE_MS, false),
                                           std::make_tuple(3, 1, D_TWENTY_MS, false),
                                           std::make_tuple(4, 1, D_TEN_MS, false),
                                           std::make_tuple(5, 1, D_ONE_MS, false)),
                         [](const ::testing::TestParamInfo<AccumulationStartTimerTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyMapNoTimer");
                             testcase_str.push_back("EmptyMapTimerAvailable");
                             testcase_str.push_back("UnemptyMapTimerExpired");
                             testcase_str.push_back("UnemptyMapTimerRunningAndNotRestarted");
                             testcase_str.push_back("UnemptyMapTimerRunningAndRestarted");
                             testcase_str.push_back("UnemptyMapTimerNotRunningAndStarted");
                             return testcase_str[std::get<0>(info.param)];
                         });

class AccumulationProcessAccumalationTest
    : public ::testing::TestWithParam<
          std::tuple<uint8_t, uint8_t, uint8_t, uint8_t, uint8_t, uint16_t, uint32_t, bool, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        src              = std::make_pair("192.168.1.10", 6001);
        dst              = std::make_pair("192.168.1.20", 6002);
        service_instance = service_instance_t{0x63, 0x13, 0x01};
        key              = std::make_tuple(src, dst, service_instance);
        m_tmr_thr_pool.set_max_size(2);
        m_accumulation_handler = std::make_shared<accumulation_handler>();
        m_accumulation_handler->set_send_callback(
            [this](byte_vector_t, const ip_endpoint_t&, const ip_endpoint_t&, e_send_trigger, const service_instance_t) {
                actual_send_call++;
            });
        m_timer_thread_impl = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
        m_timer_thread_impl->register_stop_timer_stub([this]() { actual_stop_call++; });
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler->m_buffer_map.clear();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    buffer_key_t key;
    uint8_t actual_stop_call{0}, actual_send_call{0};
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    std::shared_ptr<timer_thread_impl> m_timer_thread_impl;
    const byte_vector_t buffer{0x01};
    const byte_vector_t bigger_bytes{0x00, 0x01, 0x02, 0x03, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xA};
    const byte_vector_t equal_bytes{0x00, 0x01, 0x02, 0x03, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9};
};

///
/// @brief Tests the behavior of accumulation_handler::process_accumulation()
///
/// Expected:
/// - No exception is thrown
/// - Buffer is cleared
/// - Buffer actual send count will match the expected send count
///
TEST_P(AccumulationProcessAccumalationTest, ProcessAccumulation)
{
    // initialize parameters for getting the passed parameters
    bool single_buffer{false}, invalid_ptr{false}, pool_initialized{false};
    uint8_t idx, trigger{D_UDP_TRIGGER_NEVER}, msg_size{0}, expected_stop_call{0}, expected_send_call{0};
    uint16_t threshold{10};
    uint32_t timeout{0};

    std::tie(idx,
             trigger,
             msg_size,
             expected_stop_call,
             expected_send_call,
             threshold,
             timeout,
             single_buffer,
             invalid_ptr,
             pool_initialized)
        = GetParam();

    byte_vector_t new_msg(msg_size, 0x1);
    byte_vector_ptr_t msg;
    byte_vector_ptr_t initial_buffer         = std::make_shared<byte_vector_t>(buffer);
    m_accumulation_handler->m_timer_map[key] = m_tmr_thr_pool.get_timer_thread();

    if (!single_buffer)
    {
        m_accumulation_handler->m_buffer_map[key] = initial_buffer;
    }

    if (!invalid_ptr)
    {
        msg = std::make_shared<byte_vector_t>(new_msg);
    }

    if (!pool_initialized)
    {
        m_accumulation_handler->m_timer_map.clear();
        m_tmr_thr_pool.reset_pool_size();
    }

    EXPECT_NO_THROW(
        m_accumulation_handler->process_accumulation(service_instance, src, dst, msg, threshold, trigger, timeout));
    if (timeout > 0)
    {
        while (expected_stop_call != actual_stop_call)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(timeout));
        }
    }
    EXPECT_EQ(expected_stop_call, actual_stop_call);
    EXPECT_EQ(expected_send_call, actual_send_call);
    if ((!invalid_ptr) && (msg_size > 0))
    {
        EXPECT_TRUE(m_accumulation_handler->m_buffer_map[key]->empty());
    }
}

///
/// @brief Tests the behavior of accumulation_handler::process_accumulation() when:
///
/// 1. msg is invalid
/// 2. msg is empty
/// 3. first buffer in the map + buffer size > threshold
/// 4. first buffer in the map + buffer size == threshold
/// 5. first buffer in the map + buffer size < threshold + trigger ALWAYS
/// 6. first buffer in the map + buffer size < threshold + trigger NEVER + timeout = 0
/// 7. first buffer in the map + buffer size < threshold + trigger NEVER + timeout > 0
/// 8. first buffer in the map + buffer size < threshold + no timer
/// 9. new msg with existing buffer in the map + total buffer size > threshold
/// 10. new msg with existing buffer in the map + total buffer size == threshold
/// 11. new msg with existing buffer in the map + total buffer size < threshold + trigger ALWAYS
/// 12. new msg with existing buffer in the map + total buffer size < threshold + trigger NEVER + timeout = 0
/// 13. new msg with existing buffer in the map + total buffer size < threshold + trigger NEVER + timeout > 0
/// 14. new msg with existing buffer in the map + total buffer size < threshold + no timer
///
/// Test parameters:
/// - index              Index used for accessing the testcase_str for test type printing
/// - trigger            Accumulation trigger type
/// - msg_size           Size of new msg to be accumulated
/// - stop_call_count    Number of times stop_buffer is called
/// - send_call_count    Number of times send_buffer is called
/// - threshold          Maximum buffer size to be sent in one packet
/// - timeout            Timeout set to trigger sending of buffer
/// - single_buffer      True if map is empty before sending a new msg, otherwise False
/// - invalid_ptr        True if buffer is nullptr, otherwise False
/// - pool_initialized   True if timer thread pool is initialized, otherwise False
///
INSTANTIATE_TEST_SUITE_P(
    TxMessage,
    AccumulationProcessAccumalationTest,
    ::testing::Values(
        std::make_tuple(0, D_UDP_TRIGGER_NEVER, D_ZERO_BYTE, 0, 0, D_WO_THRESHOLD, D_WO_TIMEOUT, true, true, false),
        std::make_tuple(1, D_UDP_TRIGGER_NEVER, D_ZERO_BYTE, 0, 0, D_WO_THRESHOLD, D_WO_TIMEOUT, true, false, false),
        std::make_tuple(2, D_UDP_TRIGGER_NEVER, D_ELEVEN_BYTES, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, true, false, true),
        std::make_tuple(3, D_UDP_TRIGGER_NEVER, D_TEN_BYTES, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, true, false, true),
        std::make_tuple(4, D_UDP_TRIGGER_ALWAYS, D_ONE_BYTE, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, true, false, true),
        std::make_tuple(5, D_UDP_TRIGGER_NEVER, D_ONE_BYTE, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, true, false, true),
        std::make_tuple(6, D_UDP_TRIGGER_NEVER, D_ONE_BYTE, 1, 1, D_W_THRESHOLD, D_W_TIMEOUT, true, false, true),
        std::make_tuple(7, D_UDP_TRIGGER_NEVER, D_ONE_BYTE, 0, 1, D_W_THRESHOLD, D_W_TIMEOUT, true, false, false),
        std::make_tuple(8, D_UDP_TRIGGER_NEVER, D_ELEVEN_BYTES, 1, 2, D_W_THRESHOLD, D_WO_TIMEOUT, false, false, true),
        std::make_tuple(9, D_UDP_TRIGGER_NEVER, D_NINE_BYTES, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, false, false, true),
        std::make_tuple(10, D_UDP_TRIGGER_ALWAYS, D_ONE_BYTE, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, false, false, true),
        std::make_tuple(11, D_UDP_TRIGGER_NEVER, D_ONE_BYTE, 1, 1, D_W_THRESHOLD, D_WO_TIMEOUT, false, false, true),
        std::make_tuple(12, D_UDP_TRIGGER_NEVER, D_ONE_BYTE, 1, 1, D_W_THRESHOLD, D_W_TIMEOUT, false, false, true),
        std::make_tuple(13, D_UDP_TRIGGER_NEVER, D_ONE_BYTE, 0, 1, D_W_THRESHOLD, D_W_TIMEOUT, false, false, false)),
    [](const ::testing::TestParamInfo<AccumulationProcessAccumalationTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("InvalidMsg");
        testcase_str.push_back("EmptyMsg");
        testcase_str.push_back("SingleMsgGreaterThanThreshold");
        testcase_str.push_back("SingleMsgEqualToThreshold");
        testcase_str.push_back("SingleMsgLessThanThresholdTriggerAlways");
        testcase_str.push_back("SingleMsgLessThanThresholdTriggerNeverZeroTimeout");
        testcase_str.push_back("SingleMsgLessThanThresholdTriggerNeverNonZeroTimeout");
        testcase_str.push_back("SingleMsgLessThanThresholdNoTimer");
        testcase_str.push_back("MultipleMsgGreaterThanThreshold");
        testcase_str.push_back("MultipleMsgEqualToThreshold");
        testcase_str.push_back("MultipleMsgLessThanThresholdTriggerAlways");
        testcase_str.push_back("MultipleMsgLessThanThresholdTriggerNeverZeroTimeout");
        testcase_str.push_back("MultipleMsgLessThanThresholdTriggerNeverNonZeroTimeout");
        testcase_str.push_back("MultipleMsgLessThanThresholdNoTimer");
        return testcase_str[std::get<0>(info.param)];
    });

class AccumulationQueueForAccumulationTest : public ::testing::TestWithParam<std::tuple<int, bool>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x63, 0x13, 0x01};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    const byte_vector_t bytes{0x00, 0x63, 0x80, 0x01, 0x00, 0x0B, 0x00, 0x10};
};

///
/// @brief Tests the behavior of accumulation_handler::queue_for_accumulation()
///
/// Expected:
/// - No exception is thrown
/// - Message is added in the queue
///
TEST_P(AccumulationQueueForAccumulationTest, Queue)
{
    // initialize parameters for getting the passed parameters
    bool queue_empty{false};
    int idx;
    std::tie(idx, queue_empty)          = GetParam();
    m_accumulation_handler->m_stop_loop = true;

    udp_msg_data_s buffer_info(service_instance, src, dst, bytes, D_W_THRESHOLD, D_UDP_TRIGGER_NEVER, D_WO_TIMEOUT);

    if (!queue_empty)
    {
        m_accumulation_handler->m_msg_queue.push(buffer_info);
    }
    auto expected_size = m_accumulation_handler->m_msg_queue.size() + 1;

    EXPECT_NO_THROW(m_accumulation_handler->queue_for_accumulation(
        service_instance, src, dst, bytes, D_W_THRESHOLD, D_UDP_TRIGGER_NEVER, D_WO_TIMEOUT));
    EXPECT_EQ(expected_size, m_accumulation_handler->m_msg_queue.size());
}

///
/// @brief Tests the behavior of accumulation_handler::queue_for_accumulation() when:
///
/// 1. m_msg_queue is empty
/// 2. m_msg_queue is not empty
///
/// Test parameters:
/// - index         Index used for accessing the testcase_str for test type printing
/// - queue_empty   True if m_msg_queue is empty before queuing, otherwise False
///
INSTANTIATE_TEST_SUITE_P(Timeout,
                         AccumulationQueueForAccumulationTest,
                         ::testing::Values(std::make_tuple(0, true), std::make_tuple(1, false)),
                         [](const ::testing::TestParamInfo<AccumulationQueueForAccumulationTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyQueue");
                             testcase_str.push_back("UnemptyQueue");
                             return testcase_str[std::get<0>(info.param)];
                         });

class AccumulationSendThreadTest : public ::testing::TestWithParam<std::tuple<int, bool, bool>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x63, 0x13, 0x01};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    const byte_vector_t empty_bytes{};
};

///
/// @brief Tests the behavior of accumulation_handler::accumulation_send_thread()
///
/// Expected:
/// - No exception is thrown
/// - Message queue is empty
///
TEST_P(AccumulationSendThreadTest, Queue)
{
    // initialize parameters for getting the passed parameters
    bool queue_empty{false}, stop_loop{false};
    int idx;
    std::tie(idx, queue_empty, stop_loop) = GetParam();
    m_accumulation_handler->m_stop_loop   = stop_loop;

    udp_msg_data_s buffer_info(service_instance, src, dst, empty_bytes, D_W_THRESHOLD, D_UDP_TRIGGER_NEVER, D_WO_TIMEOUT);
    std::thread insert_queue([this, &buffer_info, &queue_empty]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        if (!queue_empty)
        {
            m_accumulation_handler->m_msg_queue.push(buffer_info);
            m_accumulation_handler->m_send_cv.notify_one();

            while (!m_accumulation_handler->m_msg_queue.empty())
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }
            // set the stop_loop to true to stop processing
            m_accumulation_handler->m_stop_loop = true;
            m_accumulation_handler->m_send_cv.notify_one();
        }
    });

    EXPECT_NO_THROW(m_accumulation_handler->accumulation_send_thread());
    // buffer_info will only be popped from m_msg_queue when stop_loop is set to false
    EXPECT_TRUE(m_accumulation_handler->m_msg_queue.empty());
    insert_queue.join();
}

///
/// @brief Tests the behavior of accumulation_handler::accumulation_send_thread() when:
///
/// 1. m_msg_queue is empty + stop_loop is true
/// 2. m_msg_queue is not empty + stop_loop is false
///
/// Test parameters:
/// - index         Index used for accessing the testcase_str for test type printing
/// - queue_empty   True if m_msg_queue is empty before queuing, otherwise False
/// - stop_loop     True if send thread should stop processing, otherwise False
///
INSTANTIATE_TEST_SUITE_P(Timeout,
                         AccumulationSendThreadTest,
                         ::testing::Values(std::make_tuple(0, true, true), std::make_tuple(1, false, false)),
                         [](const ::testing::TestParamInfo<AccumulationSendThreadTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("EmptyQueueStopProcessing");
                             testcase_str.push_back("UnemptyQueueContinueProcessing");
                             return testcase_str[std::get<0>(info.param)];
                         });

class AccumulationLogStreamTest : public ::testing::TestWithParam<std::tuple<uint8_t, std::string>>
{
protected:
    virtual void SetUp() override
    {
        src                    = std::make_pair("192.168.1.10", 6001);
        dst                    = std::make_pair("192.168.1.20", 6002);
        service_instance       = service_instance_t{0x1, 0x1, 0x1};
        m_accumulation_handler = std::make_shared<accumulation_handler>();
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }
        while ((!m_thr_pool.is_empty()) || (!m_tmr_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        m_tmr_thr_pool.reset_pool_size();
        m_accumulation_handler.reset();
    }
    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
    std::shared_ptr<accumulation_handler> m_accumulation_handler;
    const byte_vector_t empty_bytes{};
};

///
/// @brief Tests the behavior of operator<<
///
/// Expected:
/// - printed values are equal to expected values
///
TEST_F(AccumulationLogStreamTest, LogStream)
{
    std::string expected_log
        = "service: 0x1 instance: 0x1 major: 0x1 src: 192.168.1.10 : 6001 dst: 192.168.1.20 : 6002 ";
    buffer_key_t key = std::make_tuple(src, dst, service_instance);
    ara::log::Logger logger;
    ara::log::LogStream stream(ara::log::LogLevel::kOff, logger);
    stream << key;
    EXPECT_EQ(expected_log, stream.str);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara