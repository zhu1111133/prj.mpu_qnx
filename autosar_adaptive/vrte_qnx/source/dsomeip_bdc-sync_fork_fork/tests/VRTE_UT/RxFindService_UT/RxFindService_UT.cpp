#include "gtest/gtest.h"

#define private public
#include "rx_find_service.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
timer_thread_pool m_tmr_thr_pool;
bool m_release_invoked;

namespace testing
{
class RxFindServiceTest : public ::testing::Test
{
public:
    std::shared_ptr<rx_find_service> rx_find_service_ptr{nullptr};

protected:
    virtual void SetUp() override
    {
        rx_find_service_ptr = std::make_shared<rx_find_service>();
    }
    virtual void TearDown() override
    {
        rx_find_service_ptr.reset();
        rx_find_service_ptr = nullptr;
    }
};

class RxFindServiceTimerTest : public ::testing::Test
{
public:
    std::shared_ptr<rx_find_service> rx_find_service_ptr{nullptr};
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};

protected:
    virtual void SetUp() override
    {
        rx_find_service_ptr = std::make_shared<rx_find_service>(service_id, instance_id, major_ver, minor_ver);
        m_release_invoked   = false;
    }
    virtual void TearDown() override
    {
        if (!m_tmr_thr_pool.is_empty())
        {
            m_tmr_thr_pool.stop();
        }

        while (!m_tmr_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        m_tmr_thr_pool.reset_pool_size();

        rx_find_service_ptr.reset();
        rx_find_service_ptr = nullptr;
    }
};

///
/// @brief Tests that the service_id can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - Retrieved initial value is 0
/// - rx_find_service_ptr->get_service_id() is equal to service_id
///
TEST_F(RxFindServiceTest, SetGetServiceIdValue)
{
    const service_id_t service_id{0x0063};
    const uint16_t expected_initial_value{0};

    // Check if initial value is set and correct
    EXPECT_EQ(expected_initial_value, rx_find_service_ptr->get_service_id());

    rx_find_service_ptr->set_service_id(service_id);

    EXPECT_EQ(rx_find_service_ptr->get_service_id(), service_id);
}

///
/// @brief Tests that the instance_id can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - Retrieved initial value is 0
/// - rx_find_service_ptr->get_instance_id() is equal to instance_id
///
TEST_F(RxFindServiceTest, SetGetInstanceIdValue)
{
    const instance_id_t instance_id{0x0013};
    const uint16_t expected_initial_value{0};

    // Check if initial value is set and correct
    EXPECT_EQ(expected_initial_value, rx_find_service_ptr->get_instance_id());

    rx_find_service_ptr->set_instance_id(instance_id);

    EXPECT_EQ(rx_find_service_ptr->get_instance_id(), instance_id);
}

///
/// @brief Tests that the major_version can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - Retrieved initial value is 0
/// - rx_find_service_ptr->get_major_ver() is equal to major_ver
///
TEST_F(RxFindServiceTest, SetGetMajorVersionValue)
{
    const major_version_t major_ver{0x01};
    const uint16_t expected_initial_value{0};

    // Check if initial value is set and correct
    EXPECT_EQ(expected_initial_value, rx_find_service_ptr->get_major_ver());

    rx_find_service_ptr->set_major_ver(major_ver);

    EXPECT_EQ(rx_find_service_ptr->get_major_ver(), major_ver);
}

///
/// @brief Tests that the minor_version can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - Retrieved initial value is 0
/// - rx_find_service_ptr->get_minor_ver() is equal to minor_ver
///
TEST_F(RxFindServiceTest, SetGetMinorVersionValue)
{
    const minor_version_t minor_ver{0x01};
    const uint16_t expected_initial_value{0};

    // Check if initial value is set and correct
    EXPECT_EQ(expected_initial_value, rx_find_service_ptr->get_minor_ver());

    rx_find_service_ptr->set_minor_ver(minor_ver);

    EXPECT_EQ(rx_find_service_ptr->get_minor_ver(), minor_ver);
}

///
/// @brief Tests that the vector of offer services can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - rx_find_service_ptr->get_offer_service_list() is equal to tx_offer_list
///
TEST_F(RxFindServiceTest, SetGetOfferServiceList)
{
    std::shared_ptr<tx_offer_service> sample_ptr;
    tx_offer_list_t tx_offer_list(5, sample_ptr);

    // Confirm that list is empty before setting content
    EXPECT_TRUE(rx_find_service_ptr->get_offer_service_list().empty());

    rx_find_service_ptr->set_offer_service_list(tx_offer_list);

    EXPECT_EQ(rx_find_service_ptr->get_offer_service_list(), tx_offer_list);
}

///
/// @brief Tests that send offer service cbk set is not invoked when no timer thread is available
/// when service_id is valid value
///
/// Expected:
/// - No exception is thrown when start_response_timer is executed
/// - Callback set is not invoked
/// - No timer thread instance is running
///
TEST_F(RxFindServiceTimerTest, NoTimerAvailable)
{
    const delay_t response_delay{100};
    const ip_endpoint_t src_endpoint = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8001);
    bool is_cbk_invoked{false};

    rx_find_service_ptr->set_send_offer_service_cbk([&](service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major_ver,
                                                        minor_version_t minor_ver,
                                                        const ip_endpoint_t& src_endpoint) { is_cbk_invoked = true; });

    // Start the response timer for the endpoint with the specified delay
    // Confirm that no exception is thrown and running timer count is correct
    EXPECT_NO_THROW(rx_find_service_ptr->start_response_timer(response_delay, src_endpoint));
    EXPECT_EQ(0, rx_find_service_ptr->get_running_timers_count());

    // Callback shout not be invoked
    EXPECT_FALSE(is_cbk_invoked);
}

///
/// @brief Tests that send offer service cbk set is invoked when timer thread is available
/// and time set is reached
///
/// Expected:
/// - No exception is thrown when start_response_timer is executed
/// - 1 timer thread instance is running
/// - Callback set is invoked
/// - Expected delay is set in timer thread instance
/// - Received service_id from callback is 0x0063
/// - Received instance_id from callback is 0x0013
/// - Received major_ver from callback is 0x01
/// - Received minor_ver from callback is 0x01
/// - Received src_endpoint from callback is ("192.168.1.10", 0x8001)
///
TEST_F(RxFindServiceTimerTest, TimedOutTimerSet)
{
    m_tmr_thr_pool.set_max_size(1);

    const delay_t response_delay{100};
    const std::chrono::milliseconds expected_delay = std::chrono::milliseconds(response_delay);
    const ip_endpoint_t src_endpoint               = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8001);
    bool is_cbk_invoked{false};

    service_id_t ret_service_id{0};
    instance_id_t ret_instance_id{0};
    major_version_t ret_major_ver{0};
    minor_version_t ret_minor_ver{0};
    ip_endpoint_t ret_src_endpoint;

    rx_find_service_ptr->set_send_offer_service_cbk([&](service_id_t service_id,
                                                        instance_id_t instance_id,
                                                        major_version_t major_ver,
                                                        minor_version_t minor_ver,
                                                        const ip_endpoint_t& src_endpoint) {
        is_cbk_invoked   = true;
        ret_service_id   = service_id;
        ret_instance_id  = instance_id;
        ret_major_ver    = major_ver;
        ret_minor_ver    = minor_ver;
        ret_src_endpoint = src_endpoint;
    });

    // Start the response timer for the endpoint with the specified delay
    // Confirm that no exception is thrown and running timer count is correct
    EXPECT_NO_THROW(rx_find_service_ptr->start_response_timer(response_delay, src_endpoint));
    EXPECT_EQ(1, rx_find_service_ptr->get_running_timers_count());

    // Check if the interval received by timer thread class is correct
    ASSERT_FALSE(m_tmr_thr_pool.m_timer_thread_pool.empty());
    EXPECT_EQ(m_tmr_thr_pool.m_timer_thread_pool[0]->m_interval,
              std::chrono::duration_cast<std::chrono::microseconds>(expected_delay));

    // Wait until the timer finishes the execution before asserting the result
    while (m_tmr_thr_pool.m_timer_thread_pool[0]->m_running)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Check if the callback is invoked and
    // member variables are set based on the provided values in the constructor
    EXPECT_TRUE(is_cbk_invoked);
    EXPECT_EQ(rx_find_service_ptr->get_service_id(), ret_service_id);
    EXPECT_EQ(rx_find_service_ptr->get_instance_id(), ret_instance_id);
    EXPECT_EQ(rx_find_service_ptr->get_major_ver(), ret_major_ver);
    EXPECT_EQ(rx_find_service_ptr->get_minor_ver(), ret_minor_ver);
    EXPECT_EQ(src_endpoint, ret_src_endpoint);

    // Check that running timer count is correct after timer has finished its execution
    EXPECT_EQ(0, rx_find_service_ptr->get_running_timers_count());
}

///
/// @brief Tests that no exception is thrown when timer id specified is invalid
///
/// Expected:
/// - No exception is thrown when on_expiry_response_timer is executed
///
TEST_F(RxFindServiceTimerTest, TimerIdNotInMap)
{
    const ip_endpoint_t src_endpoint = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8001);
    const uint8_t timer_id{0x1};
    const uint8_t invalid_timer_id{0x5};
    std::weak_ptr<timer_thread_impl> timer_ptr;

    rx_find_service_ptr->m_timer_ptr_map.emplace(timer_id, timer_ptr);

    EXPECT_NO_THROW(rx_find_service_ptr->on_expiry_response_timer(src_endpoint, invalid_timer_id));
    EXPECT_FALSE(rx_find_service_ptr->m_timer_ptr_map.empty());
}

///
/// @brief Tests that no exception is thrown when
/// timer id specified is valid but timer is already expired
///
/// Expected:
/// - No exception is thrown when on_expiry_response_timer is executed
///
TEST_F(RxFindServiceTimerTest, TimerAlreadyExpired)
{
    const ip_endpoint_t src_endpoint = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8001);
    const uint8_t timer_id{0x1};
    std::weak_ptr<timer_thread_impl> timer_ptr;

    rx_find_service_ptr->m_timer_ptr_map.emplace(timer_id, timer_ptr);

    EXPECT_NO_THROW(rx_find_service_ptr->on_expiry_response_timer(src_endpoint, timer_id));
    EXPECT_TRUE(rx_find_service_ptr->m_timer_ptr_map.empty());
}

///
/// @brief Tests that no exception is thrown when
/// timer id is still active during class destruction
///
/// Expected:
/// - No exception is thrown during class destruction
/// - stop_timer is called
/// - release_timer_thread is called
///
TEST_F(RxFindServiceTimerTest, InvokeDestructorActiveTimer)
{
    const ip_endpoint_t src_endpoint = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8001);
    const uint8_t timer_id{0x1};
    m_tmr_thr_pool.set_max_size(1);
    auto timer_ptr = m_tmr_thr_pool.get_timer_thread();

    timer_ptr.lock()->m_running = true;

    rx_find_service_ptr->m_timer_ptr_map.emplace(timer_id, timer_ptr);

    EXPECT_NO_THROW(rx_find_service_ptr.reset());
    EXPECT_TRUE(timer_ptr.lock()->m_stop);
    EXPECT_TRUE(m_release_invoked);
}

///
/// @brief Tests that no exception is thrown when
/// timer id is valid but timer is already expired during class destruction
///
/// Expected:
/// - No exception is thrown during class destruction
/// - release_timer_thread is not called
///
TEST_F(RxFindServiceTimerTest, InvokeDestructorExpiredTimer)
{
    const ip_endpoint_t src_endpoint = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8001);
    const uint8_t timer_id{0x1};
    std::weak_ptr<timer_thread_impl> timer_ptr;

    rx_find_service_ptr->m_timer_ptr_map.emplace(timer_id, timer_ptr);

    EXPECT_NO_THROW(rx_find_service_ptr.reset());
    EXPECT_FALSE(m_release_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
