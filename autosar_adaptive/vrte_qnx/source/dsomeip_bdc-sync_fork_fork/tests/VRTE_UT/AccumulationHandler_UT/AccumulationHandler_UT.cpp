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

thread_pool m_thr_pool;
timer_thread_pool m_tmr_thr_pool;

namespace testing
{
class AccumulationHandlerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        src              = std::make_pair("192.168.1.10", 6001);
        dst              = std::make_pair("192.168.1.20", 6002);
        service_instance = service_instance_t{0x63, 0x13, 0x01};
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
    }

    ip_endpoint_t src;
    ip_endpoint_t dst;
    service_instance_t service_instance;
};

///
/// @brief Tests the behavior of init() and stop()
/// when thread pool size is not initialized
///
/// Expected:
/// - No exception will be thrown by init() and stop() functions
///
TEST_F(AccumulationHandlerTest, InitStopNoThreadInPool)
{
    std::shared_ptr<accumulation_handler> accu_handler = std::make_shared<accumulation_handler>();
    EXPECT_NO_THROW(accu_handler->init());
    EXPECT_NO_THROW(accu_handler->stop());
}

///
/// @brief Tests the behavior of init()
/// when checking not expired and expired instance of accumulation_handler
///
/// Expected:
/// - No exception will be thrown by init() function
///
TEST_F(AccumulationHandlerTest, InitExpiredInstance)
{
    m_thr_pool.set_max_size(2);

    // Test instance not expired behavior
    {
        std::shared_ptr<accumulation_handler> accu_handler_1 = std::make_shared<accumulation_handler>();
        accu_handler_1->m_stop_loop                          = true;
        EXPECT_NO_THROW(accu_handler_1->init());
    }
    // Test instance expired behavior
    {
        std::shared_ptr<accumulation_handler> accu_handler_2 = std::make_shared<accumulation_handler>();
        auto l_thread_impl                                   = std::make_shared<thread_impl>(thread_state::E_IN_USE);
        l_thread_impl->reset_instance_stub([&accu_handler_2]() { accu_handler_2.reset(); });
        EXPECT_NO_THROW(accu_handler_2->init());
    }
}

///
/// @brief Tests the behavior of stop()
/// when multiple timers are registered in the container
///
/// Expected:
/// - No exception will be thrown by stop() function
///
TEST_F(AccumulationHandlerTest, StopRegisterMultiTimerInstance)
{
    const uint32_t timer_value{5};
    buffer_key_t key_1, key_2;
    key_1 = std::make_tuple(dst, src, service_instance);
    key_2 = std::make_tuple(src, dst, service_instance);

    m_thr_pool.set_max_size(2);
    m_tmr_thr_pool.set_max_size(2);
    std::shared_ptr<accumulation_handler> accu_handler = std::make_shared<accumulation_handler>();

    // Add timers to be released in stop()
    accu_handler->start_timer(key_1, timer_value);
    accu_handler->start_timer(key_2, timer_value);
    EXPECT_NO_THROW(accu_handler->stop());
}

///
/// @brief Tests the behavior of stop()
/// when timer registered is already expired
///
/// Expected:
/// - No exception will be thrown by stop() function
/// - Stub for stop_timer() is not invoked
///
TEST_F(AccumulationHandlerTest, StopTimerRegisteredExpired)
{
    bool stop_called{false};
    std::weak_ptr<timer_thread_impl> timer_ptr;
    buffer_key_t key = std::make_tuple(src, dst, service_instance);
    m_thr_pool.set_max_size(1);

    std::shared_ptr<accumulation_handler> accu_handler = std::make_shared<accumulation_handler>();
    auto l_timer_thread_impl                           = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    l_timer_thread_impl->register_stop_timer_stub([&stop_called]() { stop_called = true; });

    // Add expired timer to be released in stop()
    accu_handler->m_timer_map[key] = timer_ptr;

    EXPECT_NO_THROW(accu_handler->stop());
    EXPECT_FALSE(stop_called);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara