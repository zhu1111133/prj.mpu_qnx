#include "gtest/gtest.h"

#define private public
#include "service_discovery_manager.h"
#undef private

#include "thread_pool.h"
#include "timer_thread_pool.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{

bool sd_message_factory::is_sub_msg;
bool sd_message_factory::is_set;

namespace testing
{
class SDMRetrySubscribeTest
    : public ::testing::TestWithParam<std::tuple<int, bool, bool, uint8_t, size_t, bool, bool, bool, bool>>
{
protected:
    service_discovery_manager& m_sdm = service_discovery_manager::get();
    std::shared_ptr<tx_subscribe> subscription;
    std::shared_ptr<local_subscriber_s> local_subscriber;
    std::shared_ptr<rx_offer_service> offer;
    std::shared_ptr<entry_impl> entry;

    const service_id_t service_id{0x0064};
    const instance_id_t instance_id{0x0010};
    const major_version_t major_ver{0x0};
    const minor_version_t minor_ver{0x0};

    virtual void SetUp() override
    {
        subscription = std::make_shared<tx_subscribe>(service_id, instance_id, major_ver, 0x0);
        subscription->m_subscribe_retry_delay.value = 10;

        local_subscriber            = std::make_shared<local_subscriber_s>();
        local_subscriber->stop_flag = false;

        offer = std::make_shared<rx_offer_service>();
        m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, offer);

        entry = std::make_shared<entry_impl>();
        message_sd_impl::m_entries.emplace_back(entry);

        m_sdm.m_udp_handler->send_message_invoke_count = 0;
        sd_map_handler::get().iter_count               = 0;
        sd_message_factory::is_sub_msg                 = false;
        sd_message_factory::is_set                     = false;
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_rx_offer_map.clear();
        message_sd_impl::m_entries.clear();

        m_thr_pool.stop();
        while (m_thr_pool.m_thread_pool.size() > 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        m_thr_pool.m_thread_pool_size = 0;

        subscription.reset();
        local_subscriber.reset();
        offer.reset();
    }
};

/**
 * \test Tests the behavior of start_retry_subscribe_thread()
 *
 * Expected:
 * - Number of times subscribe is sent is correct
 * - Number of times get offer rx offer map is invoked is correct
 * - SD Message type set is correct
 */
TEST_P(SDMRetrySubscribeTest, TestRetrySubscribeThread)
{
    const bool is_param_initialized = std::get<1>(GetParam());
    const bool is_retry_running     = std::get<2>(GetParam());
    const uint8_t retry_max         = std::get<3>(GetParam());
    const size_t thread_size        = std::get<4>(GetParam());
    const bool is_rx_offer_exist    = std::get<5>(GetParam());
    const bool is_entries_set       = std::get<7>(GetParam());
    const bool is_retry_infinite    = std::get<8>(GetParam());
    const uint8_t expected_count    = 3;
    const uint8_t expected_iter     = 2;

    // If paramaters are set as null
    if (!is_param_initialized)
    {
        subscription                  = nullptr;
        local_subscriber              = nullptr;
        m_thr_pool.m_thread_pool_size = 0;
    }
    else
    {
        subscription->m_subscribe_retry_max.value    = retry_max;
        subscription->m_is_subscribe_retry_infinite  = is_retry_infinite;
        local_subscriber->is_retry_subscribe_running = is_retry_running;

        m_thr_pool.set_max_size(thread_size);
    }

    // If rx offer service map is set as empty
    if (!is_rx_offer_exist)
    {
        m_sdm.m_map_handler.m_rx_offer_map.clear();
    }

    // If entries are set as null
    if (!is_entries_set)
    {
        message_sd_impl::m_entries.clear();
    }

    // Test Execution
    if (local_subscriber && is_retry_running)
    {
        // Call target fn on another thread to avoid stuck exec in retry_subscribe_cv.wait
        std::thread test_thread([&]() {
            while (!local_subscriber->stop_flag)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }

            std::unique_lock<std::mutex> lock(local_subscriber->retry_subscribe_mutex);
            local_subscriber->is_retry_subscribe_running = false;
            lock.unlock();
            local_subscriber->thread_end_cv.notify_one();
        });

        EXPECT_NO_THROW(m_sdm.start_retry_subscribe_thread(subscription, local_subscriber));
        test_thread.join();
    }
    else
    {
        EXPECT_NO_THROW(m_sdm.start_retry_subscribe_thread(subscription, local_subscriber));
    }

    // If subscriber was initialized and thread size is configured
    if (local_subscriber && m_thr_pool.m_thread_pool_size)
    {
        // Case: retry subscribe infinite is enabled
        if (is_retry_infinite)
        {
            while (m_sdm.m_udp_handler->send_message_invoke_count < expected_count)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            }

            // Set stop flag to terminate loop
            std::unique_lock<std::mutex> lock(local_subscriber->retry_subscribe_mutex);
            local_subscriber->stop_flag = true;
            lock.unlock();
            local_subscriber->retry_subscribe_cv.notify_one();
        }

        // Wait until a single thread from thread pool is available (pool size is 1)
        while (m_thr_pool.get_thread().expired())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        // Check that retry subscribe thread is not running anymore
        ASSERT_FALSE(local_subscriber->is_retry_subscribe_running);

        // Assertions
        if (is_retry_infinite)
        {
            EXPECT_TRUE(m_sdm.m_udp_handler->send_message_invoke_count >= expected_count);
        }
        else
        {
            if (is_rx_offer_exist)
            {
                EXPECT_EQ(m_sdm.m_udp_handler->send_message_invoke_count, retry_max);
            }
            else
            {
                EXPECT_EQ(sd_map_handler::get().iter_count, expected_iter);
            }
        }
    }
}

/**
 * \test Tests the behavior of service_discovery_manager::start_retry_subscribe_thread() when:
 *
 * 0. Specified parameters are null
 * 1. Retry subscribe thread is not running
 * 2. Retry subscribe thread is running
 * 3. Retry max value is set but no thread is available
 * 4. Retry max value is set and thread is available but no offer instance is set
 * 5. Retry max value is set, thread is available, offer instance is set but eidc flag is off and no entries retrieved
 * 6. Retry max value is set, thread is available, offer instance is set but eidc flag is on
 * 7. Retry max value is set, thread is available, offer instance is set but eidc flag is off and entries are retrieved
 * 8. Retry max value is set, thread is available, offer instance is set but eidc flag is off and retry subscribe is set
 * to infinite
 * 9. Retry max value is set, thread is available, offer instance is set, eidc flag is on but no entries retrieved and
 * retry subscribe is set to infinite
 *
 * Test parameters:
 * - test_index              Test index to determine test name
 * - is_param_initialized    Flag to determine whether parameters are set or not
 * - is_retry_running        Flag to determine whether retry subscribe is already running or not
 * - retry_max               Maximum number of allowed retry for subscribe
 * - thread_size             Maximum number of threads for thread pool
 * - is_rx_offer_exist       Flag to determine whether rx offer map is empty or not
 * - is_entries_set          Flag to determine whether SD message has entries or not
 * - is_retry_infinite       Flag to determine whether number of allowed retry for subscribe is infinite or not
 *
 */
INSTANTIATE_TEST_SUITE_P(Normal,
                         SDMRetrySubscribeTest,
                         ::testing::Values(std::make_tuple(0, false, false, 0, 0, false, false, false, false),
                                           std::make_tuple(1, true, false, 0, 0, false, false, false, false),
                                           std::make_tuple(2, true, true, 0, 0, false, false, false, false),
                                           std::make_tuple(3, true, false, 2, 0, false, false, false, false),
                                           std::make_tuple(4, true, false, 2, 1, false, false, false, false),
                                           std::make_tuple(5, true, false, 2, 1, true, false, false, false),
                                           std::make_tuple(6, true, false, 2, 1, true, true, false, false),
                                           std::make_tuple(7, true, false, 2, 1, true, false, true, false),
                                           std::make_tuple(8, true, false, 2, 1, true, false, false, true),
                                           std::make_tuple(9, true, false, 2, 1, true, true, false, true)),
                         [](const ::testing::TestParamInfo<SDMRetrySubscribeTest::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("NullptrParamValues");
                             testcase_str.push_back("RetryIsNotRunning");
                             testcase_str.push_back("RetryIsRunning");
                             testcase_str.push_back("NoThreadAvailable");
                             testcase_str.push_back("NoOfferInstance");
                             testcase_str.push_back("EidcFlagOff");
                             testcase_str.push_back("EidcFlagOn");
                             testcase_str.push_back("DISABLED_EidcFlagOffWithEntries");
                             testcase_str.push_back("EidcFlagOffIsInfiniteWithoutEntries");
                             testcase_str.push_back("EidcFlagOnIsInfiniteWithoutEntries");
                             return testcase_str[std::get<0>(info.param)];
                         });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara