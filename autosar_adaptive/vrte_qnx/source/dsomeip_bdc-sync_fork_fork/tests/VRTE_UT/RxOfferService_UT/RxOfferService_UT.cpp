#include "gtest/gtest.h"

#define private public
#include "rx_offer_service.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
timer_thread_pool m_tmr_thr_pool;

namespace testing
{
class RxOfferServiceTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        rx_offer_service_ptr = std::make_shared<rx_offer_service>();
    }
    virtual void TearDown() override
    {
        rx_offer_service_ptr.reset();
        rx_offer_service_ptr = nullptr;
    }

    std::shared_ptr<rx_offer_service> rx_offer_service_ptr{nullptr};
};

class RxOfferServiceTimerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        rx_offer_service_ptr = std::make_shared<rx_offer_service>(service_id, instance_id, major_ver, minor_ver);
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

        rx_offer_service_ptr.reset();
        rx_offer_service_ptr = nullptr;
    }

    std::shared_ptr<rx_offer_service> rx_offer_service_ptr{nullptr};
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};
};

///
/// @brief Tests constructor of rx_offer_service when valid values are passed
///
/// Expected:
/// - l_rx_offer_service_ptr->get_service_id() is equal to service_id(0x0063)
/// - l_rx_offer_service_ptr->get_instance_id() is equal to instance_id(0x8001)
/// - l_rx_offer_service_ptr->get_major_ver() is equal to major(0x01)
/// - l_rx_offer_service_ptr->get_minor_ver() is equal to minor(0x00000001)
/// - l_rx_offer_service_ptr->get_offer_ttl is equal to init_offer_ttl(0)
/// - l_rx_offer_service_ptr->get_offer_state is equal to offer_service_state::NOT_READY
///
TEST_F(RxOfferServiceTest, RxOfferServiceConstructorWithValidValues)
{
    // Initialize parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const uint32_t init_offer_ttl{0};

    // Use local pointer for this test
    std::shared_ptr<rx_offer_service> l_rx_offer_service_ptr = nullptr;

    // Execute test
    l_rx_offer_service_ptr = std::make_shared<rx_offer_service>(service_id, instance_id, major, minor);

    EXPECT_EQ(l_rx_offer_service_ptr->get_service_id(), service_id);
    EXPECT_EQ(l_rx_offer_service_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(l_rx_offer_service_ptr->get_major_ver(), major);
    EXPECT_EQ(l_rx_offer_service_ptr->get_minor_ver(), minor);
    EXPECT_EQ(l_rx_offer_service_ptr->get_offer_ttl(), init_offer_ttl);
    EXPECT_EQ(l_rx_offer_service_ptr->get_offer_state(), offer_service_state::NOT_READY);
}

///
/// @brief Tests that the service_id can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to 0
/// - rx_offer_service_ptr->get_service_id() is equal to service_id
///
TEST_F(RxOfferServiceTest, SetGetServiceIdValid)
{
    const service_id_t service_id{0x0063};
    const service_id_t default_service_id{0};

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_service_id(), default_service_id);

    rx_offer_service_ptr->set_service_id(service_id);

    EXPECT_EQ(rx_offer_service_ptr->get_service_id(), service_id);
}

///
/// @brief Tests that the instance_id can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to 0
/// - rx_offer_service_ptr->get_instance_id() is equal to instance_id
///
TEST_F(RxOfferServiceTest, SetGetInstanceId)
{
    const instance_id_t instance_id{0x8002};
    const instance_id_t default_instance_id{0};

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_instance_id(), default_instance_id);

    rx_offer_service_ptr->set_instance_id(instance_id);

    EXPECT_EQ(rx_offer_service_ptr->get_instance_id(), instance_id);
}

///
/// @brief Tests that the major_ver can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to 0
/// - rx_offer_service_ptr->get_major_ver() is equal to major_ver
///
TEST_F(RxOfferServiceTest, SetGetMajorVer)
{
    const major_version_t major_ver{0x01};
    const major_version_t default_major_ver{0};

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_major_ver(), default_major_ver);

    rx_offer_service_ptr->set_major_ver(major_ver);

    EXPECT_EQ(rx_offer_service_ptr->get_major_ver(), major_ver);
}

///
/// @brief Tests that the minor_ver can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to 0
/// - rx_offer_service_ptr->get_minor_ver() is equal to minor_ver
///
TEST_F(RxOfferServiceTest, SetGetMinorVer)
{
    const minor_version_t minor_ver{0x00000001};
    const minor_version_t default_minor_ver{0};

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_minor_ver(), default_minor_ver);

    rx_offer_service_ptr->set_minor_ver(minor_ver);

    EXPECT_EQ(rx_offer_service_ptr->get_minor_ver(), minor_ver);
}

///
/// @brief Tests that the offer_ttl can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to 0
/// - rx_offer_service_ptr->get_offer_ttl() is equal to offer_ttl
///
TEST_F(RxOfferServiceTest, SetGetOfferTtl)
{
    const uint32_t offer_ttl{0x00000002};
    const uint32_t default_offer_ttl{0};

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_offer_ttl(), default_offer_ttl);

    rx_offer_service_ptr->set_offer_ttl(offer_ttl);

    EXPECT_EQ(rx_offer_service_ptr->get_offer_ttl(), offer_ttl);
}

///
/// @brief Tests that the server_endpoint can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to the default value of type
///   defined in the std::pair<ara::core::String, port_t> = ("", 0)
/// - rx_offer_service_ptr->get_server_endpoint() is equal to server_endpoint
///
TEST_F(RxOfferServiceTest, SetGetServerEndpoint)
{
    const ip_endpoint_t server_endpoint("TEST", 0x8002);
    const ip_endpoint_t default_server_endpoint("", 0);

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_server_endpoint(), default_server_endpoint);

    rx_offer_service_ptr->set_server_endpoint(server_endpoint);

    EXPECT_EQ(rx_offer_service_ptr->get_server_endpoint(), server_endpoint);
}

///
/// @brief Tests that the offer_state can be set and retrieved successfully
/// using the provided getter/setter
///
/// Expected:
/// - retrieved initial value equals to offer_service_state::NOT_READY
/// - rx_offer_service_ptr->get_offer_state() is equal to offer_state
///
TEST_F(RxOfferServiceTest, SetGetOfferState)
{
    const offer_service_state offer_state         = offer_service_state::READY;
    const offer_service_state default_offer_state = offer_service_state::NOT_READY;

    // Check initial value
    EXPECT_EQ(rx_offer_service_ptr->get_offer_state(), default_offer_state);

    rx_offer_service_ptr->set_offer_state(offer_state);

    EXPECT_EQ(rx_offer_service_ptr->get_offer_state(), offer_state);
}

///
/// @brief Tests that the Ipv4 Options can be set and 
/// retrieved successfully using the provided getter/setter
///
/// Expected:
/// - retrieved initial value is empty
/// - rx_offer_service_ptr->get_ipv4_options() 
///   is equal to expected_options
///
TEST_F(RxOfferServiceTest, SetGetIpv4Options)
{
    option_arr_t expected_options;
    option_ptr_t option = std::make_shared<option_impl>();
    option->set_type(option_type::IPv4_ENDPOINT);
    option->set_discardable_flag(true);
    option->set_length(1125);

    // Check initial value
    EXPECT_TRUE(rx_offer_service_ptr->get_ipv4_options().empty());

    expected_options.emplace_back(option);

    rx_offer_service_ptr->set_ipv4_options(expected_options);

    for (auto exp : rx_offer_service_ptr->get_ipv4_options())
    {
        EXPECT_EQ(exp->get_type(), option->get_type());
        EXPECT_EQ(exp->get_discardable_flag(), option->get_discardable_flag());
        EXPECT_EQ(exp->get_length(), option->get_length());
    }

}

///
/// @brief Tests that the EventGroupList can be set and
/// retrieved successfully using the provided getter/setter
///
/// Expected:
/// - retrieved initial value is empty
/// - rx_offer_service_ptr->get_eventgroup_list()
///   is equal to eventgroup_list
///
TEST_F(RxOfferServiceTest, SetGetEventGroupList)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list{0x0001, 0x0002};

    // Check initial value
    EXPECT_TRUE(rx_offer_service_ptr->get_eventgroup_list().empty());

    rx_offer_service_ptr->set_eventgroup_list(eventgroup_list);

    EXPECT_EQ(rx_offer_service_ptr->get_eventgroup_list(), eventgroup_list);
}

///
/// @brief Tests that response_callback is not invoked when no timer thread
/// is available when service_id is valid value
///
/// Expected:
/// - no exception is thrown when start_response_timer is executed
/// - callback set is not invoked
/// - no timer thread instance is running
TEST_F(RxOfferServiceTimerTest, RequestResponseNoTimerAvailable)
{
    const delay_t response_delay{100};
    bool is_invoked{false};

    rx_offer_service_ptr->set_response_callback(
        [&](service_id_t, instance_id_t, major_version_t) { is_invoked = true; });

    EXPECT_NO_THROW(rx_offer_service_ptr->start_response_timer(response_delay));
    EXPECT_FALSE(is_invoked);
    // Check if timer thread still created even if no callback is set
    EXPECT_TRUE(rx_offer_service_ptr->m_response_timers.empty());
}

///
/// @brief Tests that no exception is thrown when timer id is invalid
///
/// Expected:
/// - no exception is thrown when on_expiry_response_timer is executed
/// - callback set is invoked
TEST_F(RxOfferServiceTimerTest, RequestResponseTimerIdNotInMap)
{
    bool is_invoked{false};
    uint8_t invalid_timer_id{0x5};

    rx_offer_service_ptr->set_response_callback(
        [&](service_id_t, instance_id_t, major_version_t) { is_invoked = true; });

    EXPECT_NO_THROW(rx_offer_service_ptr->on_expiry_response_timer(invalid_timer_id));
    EXPECT_TRUE(is_invoked);
}

///
/// @brief Tests that response_callback set is invoked when timer thread is available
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
///
TEST_F(RxOfferServiceTimerTest, RequestResponseTimedOutTimerSet)
{
    m_tmr_thr_pool.set_max_size(1);

    const delay_t response_delay{100};
    const std::chrono::milliseconds expected_delay = std::chrono::milliseconds(response_delay);
    bool is_invoked{false};

    service_id_t ret_service_id{0};
    instance_id_t ret_instance_id{0};
    major_version_t ret_major_ver{0};

    rx_offer_service_ptr->set_response_callback(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major_ver) {
            is_invoked      = true;
            ret_service_id  = service_id;
            ret_instance_id = instance_id;
            ret_major_ver   = major_ver;
        });

    EXPECT_NO_THROW(rx_offer_service_ptr->start_response_timer(response_delay));
    EXPECT_EQ(1, rx_offer_service_ptr->m_response_timers.size());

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
    EXPECT_TRUE(is_invoked);
    EXPECT_EQ(rx_offer_service_ptr->get_service_id(), ret_service_id);
    EXPECT_EQ(rx_offer_service_ptr->get_instance_id(), ret_instance_id);
    EXPECT_EQ(rx_offer_service_ptr->get_major_ver(), ret_major_ver);

    // Check that running timer count is correct after timer has finished its execution
    EXPECT_EQ(0, rx_offer_service_ptr->m_response_timers.size());
}

///
/// @brief Tests that ~rx_offer_service() executes correctly when
///        rx_offer_service_ptr->m_response_timers are empty
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_pool::release_timer_thread is not invoked
///
TEST_F(RxOfferServiceTimerTest, InvokeDestructorNoResponseTimers)
{
    m_tmr_thr_pool.m_release_invoked = false;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr.reset());

    // Check if timer_thread_pool::release_timer_thread is invoked
    EXPECT_FALSE(m_tmr_thr_pool.m_release_invoked);
}

///
/// @brief Tests that ~rx_offer_service() executes correctly when
///        rx_offer_service_ptr->m_response_timers are active
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_impl::stop_timer is invoked
/// - timer_thread_pool::release_timer_thread is invoked
///
TEST_F(RxOfferServiceTimerTest, InvokeDestructorActiveResponseTimer)
{
    m_tmr_thr_pool.set_max_size(1);

    // Set test parameters
    uint8_t timer_id{1};
    std::weak_ptr<timer_thread_impl> ret_ptr = m_tmr_thr_pool.get_timer_thread();
    rx_offer_service_ptr->m_response_timers[timer_id] = ret_ptr;

    m_tmr_thr_pool.m_timer_thread_pool[0]->m_stop_invoked = false;
    m_tmr_thr_pool.m_release_invoked = false;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr.reset());

    // Check if timer_thread_impl::stop_timer is invoked
    // and timer_thread_pool::release_timer_thread is invoked
    EXPECT_TRUE(m_tmr_thr_pool.m_timer_thread_pool[0]->m_stop_invoked);
    EXPECT_TRUE(m_tmr_thr_pool.m_release_invoked);
}

///
/// @brief Tests that ~rx_offer_service() executes correctly when
///        rx_offer_service_ptr->m_response_timers are expired
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_pool::release_timer_thread is not invoked
///
TEST_F(RxOfferServiceTimerTest, InvokeDestructorExpiredResponseTimer)
{
    // Set test parameters
    uint8_t timer_id{1};
    std::weak_ptr<timer_thread_impl> ret_ptr;
    rx_offer_service_ptr->m_response_timers[timer_id] = ret_ptr;

    m_tmr_thr_pool.m_release_invoked = false;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr.reset());

    // Check if timer_thread_pool::release_timer_thread is invoked
    EXPECT_FALSE(m_tmr_thr_pool.m_release_invoked);
}

///
/// @brief Tests that on_expiry_response_timer() when timer is expired
///
/// Expected:
/// - No exception is thrown
/// - Callback is invoked
/// - m_response_timer map is empty
///
TEST_F(RxOfferServiceTimerTest, OnExpiryResponseTimerAfterExpiry)
{
    // Set thread max size
    m_tmr_thr_pool.set_max_size(1);

    // Set assertion variables
    bool is_invoked{false};
    uint8_t timer_id{1};

    // Set test parameters
    std::weak_ptr<timer_thread_impl> ret_ptr;
    rx_offer_service_ptr->m_response_timers[timer_id] = ret_ptr;

    // Set offer ttl expire callback
    rx_offer_service_ptr->set_response_callback(
        [&](service_id_t, instance_id_t, major_version_t) { is_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->on_expiry_response_timer(timer_id));

    // Check if callback set is invoked
    EXPECT_TRUE(is_invoked);
    // Check if map is empty
    EXPECT_TRUE(rx_offer_service_ptr->m_response_timers.empty());
}

///
/// @brief Tests that that no exception is thrown when
/// timer id specified is valid but timer is already expired
///
/// Expected:
/// - No exception is thrown when on_expiry_response_timer is executed
///
TEST_F(RxOfferServiceTimerTest, OnExpiryResponseTimerAlreadyExpired)
{
    const uint8_t timer_id{0x1};
    std::weak_ptr<timer_thread_impl> timer_ptr;

    rx_offer_service_ptr->m_response_timers.emplace(timer_id, timer_ptr);

    EXPECT_NO_THROW(rx_offer_service_ptr->on_expiry_response_timer(timer_id));
    EXPECT_TRUE(rx_offer_service_ptr->m_response_timers.empty());
}

///
/// @brief Tests that start_offer_ttl_timer() executes correctly
///
/// Expected:
/// - No exception is thrown
/// - Callback set is invoked
/// - Expected delay is set in timer thread instance
/// - Callback upon timer expired is called
/// - Received service_id from callback is 0x0063
/// - Received instance_id from callback is 0x0013
/// - Received major_ver from callback is 0x01
/// - Received minor_ver from callback is 0x01
///
TEST_F(RxOfferServiceTimerTest, StartOfferTtlTimer)
{
    // Set thread max size
    m_tmr_thr_pool.set_max_size(1);

    // Set assertion variables
    const std::chrono::seconds expected_delay = std::chrono::seconds(1);
    bool is_invoked{false};
    service_id_t ret_service_id{0};
    instance_id_t ret_instance_id{0};
    major_version_t ret_major_ver{0};
    minor_version_t ret_minor_ver{0};

    // Set test variables
    rx_offer_service_ptr->m_offer_ttl   = 0x1;
    rx_offer_service_ptr->m_timer_ptr   = m_tmr_thr_pool.get_timer_thread();
    rx_offer_service_ptr->m_offer_state = offer_service_state::READY;

    // Set offer ttl expire callback
    rx_offer_service_ptr->set_offer_ttl_expire_callback(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver) {
            is_invoked      = true;
            ret_service_id  = service_id;
            ret_instance_id = instance_id;
            ret_major_ver   = major_ver;
            ret_minor_ver   = minor_ver;
        });

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->start_offer_ttl_timer());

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
    EXPECT_EQ(rx_offer_service_ptr->get_service_id(), ret_service_id);
    EXPECT_EQ(rx_offer_service_ptr->get_instance_id(), ret_instance_id);
    EXPECT_EQ(rx_offer_service_ptr->get_major_ver(), ret_major_ver);
    EXPECT_EQ(rx_offer_service_ptr->get_minor_ver(), ret_minor_ver);

    // Confirm that the timer has been reset
    EXPECT_TRUE(rx_offer_service_ptr->m_timer_ptr.expired());
}

///
/// @brief Tests that offer ttl timer does not start when m_offer_ttl
///        is equal to 0xFFFFFF
///
/// Expected:
/// - No exception is thrown
/// - Callback set is not invoked
///
TEST_F(RxOfferServiceTimerTest, StartOfferTtlTimerTtlEqualToMax)
{
    // Set thread max size
    m_tmr_thr_pool.set_max_size(1);

    // Set assertion variables
    bool is_invoked{false};

    // Set offer ttl value to 0xFFFFFF
    rx_offer_service_ptr->m_offer_ttl   = 0xFFFFFF;
    rx_offer_service_ptr->m_offer_state = offer_service_state::READY;

    // Set offer ttl expire callback
    rx_offer_service_ptr->set_offer_ttl_expire_callback(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { is_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->start_offer_ttl_timer());

    // Confirm that no timer is created and callback is not invoked
    EXPECT_TRUE(rx_offer_service_ptr->m_timer_ptr.expired());
    EXPECT_FALSE(is_invoked);
}

///
/// @brief Tests that start_offer_ttl_timer() executes correctly when m_timer_ptr
///        is expired
///
/// Expected:
/// - No exception is thrown
/// - Callback set is invoked
/// - Expected delay is set in timer thread instance
/// - Callback upon timer expired is called
/// - Received service_id from callback is 0x0063
/// - Received instance_id from callback is 0x0013
/// - Received major_ver from callback is 0x01
/// - Received minor_ver from callback is 0x01
///
TEST_F(RxOfferServiceTimerTest, StartOfferTtlTimerExpiredTimer)
{
    // Set thread max size
    m_tmr_thr_pool.set_max_size(1);

    // Set assertion variables
    const std::chrono::seconds expected_delay = std::chrono::seconds(1);
    bool is_invoked{false};
    service_id_t ret_service_id{0};
    instance_id_t ret_instance_id{0};
    major_version_t ret_major_ver{0};
    minor_version_t ret_minor_ver{0};
    std::mutex wait_mutex;

    // Set offer ttl value
    rx_offer_service_ptr->m_offer_ttl   = 0x1;
    rx_offer_service_ptr->m_offer_state = offer_service_state::READY;


    // Set offer ttl expire callback
    rx_offer_service_ptr->set_offer_ttl_expire_callback(
        [&](service_id_t service_id, instance_id_t instance_id, major_version_t major_ver, minor_version_t minor_ver) {
            std::lock_guard<std::mutex> w_lock(wait_mutex);
            is_invoked      = true;
            ret_service_id  = service_id;
            ret_instance_id = instance_id;
            ret_major_ver   = major_ver;
            ret_minor_ver   = minor_ver;
        });

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->start_offer_ttl_timer());

    // Check if the interval received by timer thread class is correct
    EXPECT_FALSE(rx_offer_service_ptr->m_timer_ptr.expired());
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
    EXPECT_EQ(rx_offer_service_ptr->get_service_id(), ret_service_id);
    EXPECT_EQ(rx_offer_service_ptr->get_instance_id(), ret_instance_id);
    EXPECT_EQ(rx_offer_service_ptr->get_major_ver(), ret_major_ver);
    EXPECT_EQ(rx_offer_service_ptr->get_minor_ver(), ret_minor_ver);

    // Confirm that the timer has been reset
    EXPECT_TRUE(rx_offer_service_ptr->m_timer_ptr.expired());
}

///
/// @brief Tests that start_offer_ttl_timer() executes correctly when no timer is available
///
/// Expected:
/// - No exception is thrown
/// - Callback set is not invoked
///
TEST_F(RxOfferServiceTimerTest, StartOfferTtlTimerNoAvailableTimer)
{
    // Set offer ttl value
    rx_offer_service_ptr->m_offer_ttl = 0x1;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->start_offer_ttl_timer());

    // Check if timer ptr is expired
    EXPECT_TRUE(rx_offer_service_ptr->m_timer_ptr.expired());
}

///
/// @brief Tests that start_offer_ttl_timer() executes correctly when m_timer_ptr
///        is already running
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_impl::restart_timer is invoked
///
TEST_F(RxOfferServiceTimerTest, StartOfferTtlTimerTimerIsRunning)
{
    // Set thread max size
    m_tmr_thr_pool.set_max_size(1);

    // Set test variables
    rx_offer_service_ptr->m_offer_ttl = 0x1;
    rx_offer_service_ptr->m_timer_ptr = m_tmr_thr_pool.get_timer_thread();

    rx_offer_service_ptr->m_timer_ptr.lock()->m_running = true;
    rx_offer_service_ptr->m_timer_ptr.lock()->m_restart = false;
    rx_offer_service_ptr->m_timer_ptr.lock()->m_restart_invoked = false;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->start_offer_ttl_timer());

    // Check if timer_thread_impl::restart_timer is invoked
    EXPECT_TRUE(rx_offer_service_ptr->m_timer_ptr.lock()->m_restart_invoked);
}

///
/// @brief Tests that stop_offer_ttl_timer() executes correctly when
/// timer is not yet expired
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_pool::stop_timer is invoked
/// - Execution of stop_offer_ttl_timer() breaks m_timer_ptr link
///
TEST_F(RxOfferServiceTimerTest, StopTimerNotExpired)
{
    // Set thread max size
    m_tmr_thr_pool.set_max_size(1);

    // Set test variables
    rx_offer_service_ptr->m_timer_ptr = m_tmr_thr_pool.get_timer_thread();

    rx_offer_service_ptr->m_timer_ptr.lock()->m_running = true;
    rx_offer_service_ptr->m_timer_ptr.lock()->m_stop = false;
    rx_offer_service_ptr->m_timer_ptr.lock()->m_stop_invoked = false;
    auto ptr = rx_offer_service_ptr->m_timer_ptr.lock();

    EXPECT_FALSE(rx_offer_service_ptr->m_timer_ptr.expired());
    EXPECT_NO_THROW(rx_offer_service_ptr->stop_offer_ttl_timer());
    EXPECT_TRUE(rx_offer_service_ptr->m_timer_ptr.expired());

    // Check if timer_thread_impl::stop_timer is invoked
    EXPECT_TRUE(ptr->m_stop_invoked);
}

///
/// @brief Tests that stop_offer_ttl_timer() executes correctly when
/// timer is already expired
///
/// Expected:
/// - No exception is thrown
///
TEST_F(RxOfferServiceTimerTest, StopTimerExpired)
{
    // Execute tests
    EXPECT_NO_THROW(rx_offer_service_ptr->stop_offer_ttl_timer());
}

///
/// @brief Tests that set_offer_ttl_expire_callback() when timer is expired
///
/// Expected:
/// - No exception is thrown
/// - Callback is invoked
///
TEST_F(RxOfferServiceTimerTest, OnExpiryOfferTtlTimerAfterExpiry)
{
    // Set assertion variables
    bool is_invoked{false};

    // Set test parameters
    rx_offer_service_ptr->m_offer_state = offer_service_state::READY;

    // Set offer ttl expire callback
    rx_offer_service_ptr->set_offer_ttl_expire_callback(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { is_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->on_expiry_offer_ttl_timer());

    // Check if callback set is invoked
    EXPECT_TRUE(is_invoked);
}

///
/// @brief Tests that on_expiry_offer_ttl_timer() executes correctly when m_offer_state
///        is NOT_READY
///
/// Expected:
/// - No exception is thrown
/// - Callback set is not invoked
///
TEST_F(RxOfferServiceTimerTest, OnExpiryOfferTtlTimerStateNotReady)
{
    // Set assertion variables
    bool is_invoked{false};

    // Set offer state to NOT_READY
    rx_offer_service_ptr->m_offer_state = offer_service_state::NOT_READY;

    // Set offer ttl expire callback
    rx_offer_service_ptr->set_offer_ttl_expire_callback(
        [&](service_id_t, instance_id_t, major_version_t, minor_version_t) { is_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->on_expiry_offer_ttl_timer());

    // Check if callback set is invoked
    EXPECT_FALSE(is_invoked);
}

///
/// @brief Tests that start_offer_ttl_timer() executes correctly when
///        set_offer_ttl_expire_callback is not set
///
/// Expected:
/// - No exception is thrown
///
TEST_F(RxOfferServiceTimerTest, OnExpiryOfferTtlTimerCbkNotSet)
{
    // Set test variables
    rx_offer_service_ptr->m_offer_state = offer_service_state::READY;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr->on_expiry_offer_ttl_timer());
}

///
/// @brief Tests that ~rx_offer_service() executes correctly when
///        rx_offer_service_ptr->m_timer_ptr is active
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_impl::stop_timer is invoked
/// - timer_thread_pool::release_timer_thread is invoked
///
TEST_F(RxOfferServiceTimerTest, InvokeDestructorActiveTtlTimer)
{
    m_tmr_thr_pool.set_max_size(1);

    // Set test parameters
    std::weak_ptr<timer_thread_impl> ret_ptr = m_tmr_thr_pool.get_timer_thread();
    rx_offer_service_ptr->m_timer_ptr = ret_ptr;

    m_tmr_thr_pool.m_timer_thread_pool[0]->m_stop_invoked = false;
    m_tmr_thr_pool.m_release_invoked = false;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr.reset());

    // Check if timer_thread_impl::stop_timer is invoked
    // and timer_thread_pool::release_timer_thread is invoked
    EXPECT_TRUE(m_tmr_thr_pool.m_timer_thread_pool[0]->m_stop_invoked);
    EXPECT_TRUE(m_tmr_thr_pool.m_release_invoked);
}

///
/// @brief Tests that ~rx_offer_service() executes correctly when
///        rx_offer_service_ptr->m_timer_ptr is expired
///
/// Expected:
/// - No exception is thrown
/// - timer_thread_pool::release_timer_thread is not invoked
///
TEST_F(RxOfferServiceTimerTest, InvokeDestructorExpiredTtlTimer)
{
    // Set test parameters
    std::weak_ptr<timer_thread_impl> ret_ptr;
    rx_offer_service_ptr->m_timer_ptr = ret_ptr;

    m_tmr_thr_pool.m_release_invoked = false;

    // Execute test
    EXPECT_NO_THROW(rx_offer_service_ptr.reset());

    // Check if timer_thread_pool::release_timer_thread is invoked
    EXPECT_FALSE(m_tmr_thr_pool.m_release_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
