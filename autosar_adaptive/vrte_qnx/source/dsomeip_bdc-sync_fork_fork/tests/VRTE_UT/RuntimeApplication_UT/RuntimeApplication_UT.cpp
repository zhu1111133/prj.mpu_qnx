#include "gtest/gtest.h"
#define private public
#include "application_gateway.h"
#include "message_impl.h"
#include "runtime_application.h"
#undef private

#include <thread>
#include <memory>
#include <tuple>
#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
thread_pool m_thr_pool;
timer_thread_pool m_tmr_thr_pool;
log_manager m_log_mgr;
namespace testing
{
enum class e_api_test : uint8_t
{
    E_START                                = 0x00,
    E_STOP                                 = 0x01,
    E_SEND_MESSAGE                         = 0x02,
    E_OFFER_SERVICE                        = 0x03,
    E_STOP_OFFER_SERVICE                   = 0x04,
    E_IS_AVAILABLE                         = 0x05,
    E_GET_AVAILABLE_INSTANCES              = 0x06,
    E_REGISTER_AVAILABILITY_HANDLER        = 0x07,
    E_UNREGISTER_AVAILABILITY_HANDLER      = 0x08,
    E_SUBSCRIBE                            = 0x09,
    E_UNSUBSCRIBE                          = 0xA,
    E_REGISTER_SUBSCRIPTIONSTATE_HANDLER   = 0xB,
    E_UNREGISTER_SUBSCRIPTIONSTATE_HANDLER = 0xC,
    E_REGISTER_MESSAGE_HANDLER             = 0xD,
    E_UNREGISTER_MESSAGE_HANDLER           = 0xE

};

class RuntimeApplicationTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_runtime_app = std::make_shared<runtime_application>("sample_app");
    }
    virtual void TearDown() override
    {
        m_runtime_app.reset();
    }
    std::shared_ptr<runtime_application> m_runtime_app;
};

class RuntimeApplicationParameterizedTest : public ::testing::TestWithParam<std::tuple<uint8_t, bool>>
{
protected:
    virtual void SetUp() override
    {
        m_runtime_app = std::make_shared<runtime_application>("sample_app");
    }
    virtual void TearDown() override
    {
        m_runtime_app.reset();
    }
    std::shared_ptr<runtime_application> m_runtime_app;
};

/**
 * \test Tests the behavior of runtime_application functions
 *
 * Expected:
 * - Respective stubs are invoked when application_gateway is initialized
 * - Respective stubs are invoked when application_gateway is not initialized
 *
 */
TEST_P(RuntimeApplicationParameterizedTest, AppGwStatus)
{
    uint8_t api_test;
    bool is_initialized;
    std::tie(api_test, is_initialized) = GetParam();
    bool is_app_gw_stub_called         = false;
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000000};
    const eventgroup_id_t eventgroup_id{0x1};
    const event_id_t event_id{0x8000};
    const method_id_t method_id{0x7FFE};

    // Will be used for testing stubs
    if (is_initialized)
    {
        // Initialize app_gw
        m_runtime_app->init();
    }

    switch ((uint8_t)api_test)
    {
    case (uint8_t)e_api_test::E_START:
    {
        m_runtime_app->m_app_gw->set_start_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->start();
        break;
    }
    case (uint8_t)e_api_test::E_STOP:
    {
        m_runtime_app->m_app_gw->set_stop_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->stop();
        break;
    }
    case (uint8_t)e_api_test::E_SEND_MESSAGE:
    {
        std::shared_ptr<message> msg = std::make_shared<message_impl>();
        m_runtime_app->m_app_gw->set_send_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->send_message(msg);
        break;
    }
    case (uint8_t)e_api_test::E_OFFER_SERVICE:
    {
        m_runtime_app->m_app_gw->set_offer_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->offer_service(service_id, instance_id, major, minor);
        break;
    }
    case (uint8_t)e_api_test::E_STOP_OFFER_SERVICE:
    {
        m_runtime_app->m_app_gw->set_stop_offer_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->stop_offer_service(service_id, instance_id, major, minor);
        break;
    }
    case (uint8_t)e_api_test::E_IS_AVAILABLE:
    {
        m_runtime_app->m_app_gw->set_available_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->is_available(service_id, instance_id, major, minor);
        break;
    }
    case (uint8_t)e_api_test::E_GET_AVAILABLE_INSTANCES:
    {
        std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();
        m_runtime_app->m_app_gw->set_available_instances_cbk_stub(
            [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->get_available_instances(instances);
        break;
    }
    case (uint8_t)e_api_test::E_REGISTER_AVAILABILITY_HANDLER:
    {
        m_runtime_app->m_app_gw->set_register_availability_cbk_stub(
            [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        EXPECT_NO_THROW(
            m_runtime_app->register_availability_handler(service_id, instance_id, nullptr, major, minor, false));
        break;
    }
    case (uint8_t)e_api_test::E_UNREGISTER_AVAILABILITY_HANDLER:
    {
        m_runtime_app->m_app_gw->set_unregister_availability_cbk_stub(
            [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->unregister_availability_handler(service_id, instance_id, major, minor, false);
        break;
    }
    case (uint8_t)e_api_test::E_SUBSCRIBE:
    {
        m_runtime_app->m_app_gw->set_subscribe_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->subscribe(service_id, instance_id, major, event_id);
        break;
    }
    case (uint8_t)e_api_test::E_UNSUBSCRIBE:
    {
        m_runtime_app->m_app_gw->set_unsubscribe_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->unsubscribe(service_id, instance_id, event_id, major);
        break;
    }
    case (uint8_t)e_api_test::E_REGISTER_SUBSCRIPTIONSTATE_HANDLER:
    {
        m_runtime_app->m_app_gw->set_register_substate_cbk_stub(
            [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        EXPECT_NO_THROW(
            m_runtime_app
                ->register_subscriptionstate_handler(service_id, instance_id, major, event_id, nullptr));
        break;
    }
    case (uint8_t)e_api_test::E_UNREGISTER_SUBSCRIPTIONSTATE_HANDLER:
    {
        m_runtime_app->m_app_gw->set_unregister_substate_cbk_stub(
            [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->unregister_subscriptionstate_handler(service_id, instance_id, major, event_id);

        break;
    }
    case (uint8_t)e_api_test::E_REGISTER_MESSAGE_HANDLER:
    {
        m_runtime_app->m_app_gw->set_register_msg_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        EXPECT_NO_THROW(m_runtime_app->register_message_handler(service_id, instance_id, major, method_id, nullptr));
        break;
    }
    case (uint8_t)e_api_test::E_UNREGISTER_MESSAGE_HANDLER:
    {
        m_runtime_app->m_app_gw->set_unregister_msg_cbk_stub(
            [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });
        m_runtime_app->unregister_message_handler(service_id, instance_id, major, method_id);
        break;
    }
    default:
        break;
    }

    EXPECT_EQ(is_app_gw_stub_called, is_initialized);
}

/**
 * \test Tests the behavior of runtime_application functions when application_gateway is initialized
 *
 * 1. runtime_application::start()
 * 2. runtime_application::stop()
 * 3. runtime_application::send_message()
 * 4. runtime_application::offer_service()
 * 5. runtime_application::stop_offer_service()
 * 6. runtime_application::is_available()
 * 7. runtime_application::get_available_instances()
 * 8. runtime_application::register_availability_handler()
 * 9. runtime_application::unregister_availability_handler()
 * 10. runtime_application::subscribe()
 * 11. runtime_application::unsbscribe()
 * 12. runtime_application::register_subscriptionstate_handler()
 * 13. runtime_application::unregister_subscriptionstate_handler()
 * 14. runtime_application::register_message_handler()
 * 15. runtime_application::unregister_message_handler()
 *
 * Test parameters:
 * - api_test       Target function to test
 * - is_initialized Flag to determine whether application_gateway is initialized
 *
 */
INSTANTIATE_TEST_SUITE_P(
    AppGwInitialized,
    RuntimeApplicationParameterizedTest,
    ::testing::Values(
        // Tests the behavior of runtime_application::start() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_START, true),
        // Tests the behavior of runtime_application::stop() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_STOP, true),
        // Tests the behavior of runtime_application::send_message() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_SEND_MESSAGE, true),
        // Tests the behavior of runtime_application::offer_service() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_OFFER_SERVICE, true),
        // Tests the behavior of runtime_application::stop_offer_service() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_STOP_OFFER_SERVICE, true),
        // Tests the behavior of runtime_application::is_available() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_IS_AVAILABLE, true),
        // Tests the behavior of runtime_application::get_available_instances() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_GET_AVAILABLE_INSTANCES, true),
        // Tests the behavior of runtime_application::register_availability_handler() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_REGISTER_AVAILABILITY_HANDLER, true),
        // Tests the behavior of runtime_application::unregister_availability_handler() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_UNREGISTER_AVAILABILITY_HANDLER, true),
        // Tests the behavior of runtime_application::subscribe() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_SUBSCRIBE, true),
        // Tests the behavior of runtime_application::unsbscribe() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_UNSUBSCRIBE, true),
        // Tests the behavior of runtime_application::register_subscriptionstate_handler() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_REGISTER_SUBSCRIPTIONSTATE_HANDLER, true),
        // Tests the behavior of runtime_application::unregister_subscriptionstate_handler() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_UNREGISTER_SUBSCRIPTIONSTATE_HANDLER, true),
        // Tests the behavior of runtime_application::register_message_handler() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_REGISTER_MESSAGE_HANDLER, true),
        // Tests the behavior of runtime_application::unregister_message_handler() when app_gw is initialized
        std::make_tuple((uint8_t)e_api_test::E_UNREGISTER_MESSAGE_HANDLER, true)),
    [](const ::testing::TestParamInfo<RuntimeApplicationParameterizedTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("Start");
        testcase_str.push_back("Stop");
        testcase_str.push_back("SendMessage");
        testcase_str.push_back("OfferService");
        testcase_str.push_back("StopOfferService");
        testcase_str.push_back("IsAvailable");
        testcase_str.push_back("GetAvailableInstances");
        testcase_str.push_back("RegisterAvailabilityHandler");
        testcase_str.push_back("UnregisterAvailabilityHandler");
        testcase_str.push_back("Subscribe");
        testcase_str.push_back("Unsubscribe");
        testcase_str.push_back("RegisterSubscriptionStateHandler");
        testcase_str.push_back("UnregisterSubscriptionStateHandler");
        testcase_str.push_back("RegisterMessageHandler");
        testcase_str.push_back("UnregisterMessageHandler");
        return testcase_str[std::get<0>(info.param)];
    });

/**
 * \test Tests the behavior of public functions when application_gateway is not initialized
 *
 * 1. runtime_application::start()
 * 2. runtime_application::stop()
 * 3. runtime_application::send_message()
 * 4. runtime_application::offer_service()
 * 5. runtime_application::stop_offer_service()
 * 6. runtime_application::is_available()
 * 7. runtime_application::get_available_instances()
 * 8. runtime_application::register_availability_handler()
 * 9. runtime_application::unregister_availability_handler()
 * 10. runtime_application::subscribe()
 * 11. runtime_application::unsbscribe()
 * 12. runtime_application::register_subscriptionstate_handler()
 * 13. runtime_application::unregister_subscriptionstate_handler()
 * 14. runtime_application::register_message_handler()
 * 15. runtime_application::unregister_message_handler()
 *
 * Test parameters:
 * - api_test       Target function to test
 * - is_initialized Flag to determine whether application_gateway is initialized
 *
 */
INSTANTIATE_TEST_SUITE_P(
    AppGwNotInitialized,
    RuntimeApplicationParameterizedTest,
    ::testing::Values(
        // Tests the behavior of runtime_application::start() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_START, false),
        // Tests the behavior of runtime_application::stop() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_STOP, false),
        // Tests the behavior of runtime_application::send_message() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_SEND_MESSAGE, false),
        // Tests the behavior of runtime_application::offer_service() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_OFFER_SERVICE, false),
        // Tests the behavior of runtime_application::stop_offer_service() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_STOP_OFFER_SERVICE, false),
        // Tests the behavior of runtime_application::is_available() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_IS_AVAILABLE, false),
        // Tests the behavior of runtime_application::get_available_instances() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_GET_AVAILABLE_INSTANCES, false),
        // Tests the behavior of runtime_application::register_availability_handler() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_REGISTER_AVAILABILITY_HANDLER, false),
        // Tests the behavior of runtime_application::unregister_availability_handler() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_UNREGISTER_AVAILABILITY_HANDLER, false),
        // Tests the behavior of runtime_application::subscribe() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_SUBSCRIBE, false),
        // Tests the behavior of runtime_application::unsbscribe() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_UNSUBSCRIBE, false),
        // Tests the behavior of runtime_application::register_subscriptionstate_handler() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_REGISTER_SUBSCRIPTIONSTATE_HANDLER, false),
        // Tests the behavior of runtime_application::unregister_subscriptionstate_handler() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_UNREGISTER_SUBSCRIPTIONSTATE_HANDLER, false),
        // Tests the behavior of runtime_application::register_message_handler() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_REGISTER_MESSAGE_HANDLER, false),
        // Tests the behavior of runtime_application::unregister_message_handler() when app_gw is not initialized
        std::make_tuple((uint8_t)e_api_test::E_UNREGISTER_MESSAGE_HANDLER, false)),
    [](const ::testing::TestParamInfo<RuntimeApplicationParameterizedTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("Start");
        testcase_str.push_back("Stop");
        testcase_str.push_back("SendMessage");
        testcase_str.push_back("OfferService");
        testcase_str.push_back("StopOfferService");
        testcase_str.push_back("IsAvailable");
        testcase_str.push_back("GetAvailableInstances");
        testcase_str.push_back("RegisterAvailabilityHandler");
        testcase_str.push_back("UnregisterAvailabilityHandler");
        testcase_str.push_back("Subscribe");
        testcase_str.push_back("Unsubscribe");
        testcase_str.push_back("RegisterSubscriptionStateHandler");
        testcase_str.push_back("UnregisterSubscriptionStateHandler");
        testcase_str.push_back("RegisterMessageHandler");
        testcase_str.push_back("UnregisterMessageHandler");
        return testcase_str[std::get<0>(info.param)];
    });

///
/// @brief Tests the behavior of runtime_application::init()
/// when application_gateway is not yet initialized
///
/// Expected:
/// - return value is true
/// - application_gateway::init() is called
///
TEST_F(RuntimeApplicationTest, InitAppGwNotInitialized)
{
    bool is_initialized        = false;
    bool is_app_gw_init_called = false;
    bool is_app_gw_stop_called = false;

    // Stubs for testing if app_gw functions are called
    m_runtime_app->m_app_gw->set_init_cbk_stub([&is_app_gw_init_called]() { is_app_gw_init_called = true; });
    m_runtime_app->m_app_gw->set_stop_cbk_stub([&is_app_gw_stop_called]() { is_app_gw_stop_called = true; });

    is_initialized = m_runtime_app->init();
    EXPECT_TRUE(is_app_gw_init_called);
    EXPECT_TRUE(is_initialized);

    m_runtime_app->stop();
    EXPECT_TRUE(is_app_gw_stop_called);
}

///
/// @brief Tests the behavior of runtime_application::init()
/// when application_gateway is already initialized
///
/// Expected:
/// - application_gateway::init() is called once
///
/// This test case is disabled.
/// Reason: This test case will result to NG when executed
///         In the current implementation, m_initialized
///         value is always set to false
///
TEST_F(RuntimeApplicationTest, DISABLED_InitAppGwInitialized)
{
    bool is_initialized        = false;
    bool is_app_gw_init_called = false;

    // Stub for testing if app_gw function is called
    m_runtime_app->m_app_gw->m_initialize_count = 0;
    m_runtime_app->m_app_gw->set_init_cbk_stub([&is_app_gw_init_called]() { is_app_gw_init_called = true; });

    m_runtime_app->init();

    // Reset is_app_gw_init_called on the second call to init()
    is_app_gw_init_called = false;

    is_initialized = m_runtime_app->init();
    EXPECT_TRUE(is_initialized);
    EXPECT_FALSE(is_app_gw_init_called);
    EXPECT_EQ(m_runtime_app->m_app_gw->m_initialize_count, 1);
}

///
/// @brief Tests the behavior of runtime_application::send_message()
/// when message sent is nullprtr
///
/// Expected:
/// - no exception is thrown
/// - application_gateway::send_message() is not called
///
TEST_F(RuntimeApplicationTest, SendMessageMsgIsNullptr)
{
    bool is_app_gw_send_called   = false;
    std::shared_ptr<message> msg = nullptr;

    // Initialize app_gw
    m_runtime_app->init();

    // Stub for testing if app_gw function is called
    m_runtime_app->m_app_gw->set_send_cbk_stub([&is_app_gw_send_called]() { is_app_gw_send_called = true; });

    EXPECT_NO_THROW(m_runtime_app->send_message(msg));
    EXPECT_FALSE(is_app_gw_send_called);
}

///
/// @brief Tests the behavior of runtime_application::get_available_instances()
/// when instance map is nullprtr
///
/// Expected:
/// - no exception is thrown
/// - application_gateway::get_available_instances() is not called
///
TEST_F(RuntimeApplicationTest, GetAvailableInstancesInstanceMapIsNullptr)
{
    bool is_app_gw_stub_called = false;

    // Initialize app_gw
    m_runtime_app->init();

    // Stub for testing if app_gw function is called
    m_runtime_app->m_app_gw->set_available_instances_cbk_stub(
        [&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });

    EXPECT_NO_THROW(m_runtime_app->get_available_instances(nullptr));
    EXPECT_FALSE(is_app_gw_stub_called);
}

///
/// @brief Tests the behavior of runtime_application::register_message_handler()
/// when instance id uses ANY_INSTANCE
///
/// Expected:
/// - application_gateway::register_message_handler() is not called
///
TEST_F(RuntimeApplicationTest, RegisterMessageHandlerInstanceIsAny)
{
    bool is_app_gw_stub_called = false;
    const service_id_t service_id{0x0063};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000000};
    const method_id_t method_id{0x7FFE};

    // Initialize app_gw
    m_runtime_app->init();

    // Stub for testing if app_gw function is called
    m_runtime_app->m_app_gw->set_register_msg_cbk_stub([&is_app_gw_stub_called]() { is_app_gw_stub_called = true; });

    EXPECT_NO_THROW(m_runtime_app->register_message_handler(service_id, ANY_INSTANCE, major, method_id, nullptr));
    EXPECT_FALSE(is_app_gw_stub_called);
}

///
/// @brief Helper function that calls offer_service
///
void CallOffer(instance_id_t instance_id, std::weak_ptr<runtime_application> weak_ptr_runtime)
{
    const service_id_t service_id{0x0063};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000000};

    std::shared_ptr<runtime_application> runtime_app = weak_ptr_runtime.lock();

    runtime_app->offer_service(service_id, instance_id, major, minor);
}

///
/// @brief Tests calling offer_service on multiple threads
///
/// Expected:
/// - offer_service is reentrant
///
TEST_F(RuntimeApplicationTest, MultipleOffers)
{
    constexpr unsigned int NUM_THREADS = 100;
    std::atomic<bool> is_app_gw_stub_called{false};
    std::atomic<unsigned int> no_times_called{0};
    instance_id_t instance_id{0x0000};

    // Initialize app_gw
    m_runtime_app->init();

    std::vector<std::thread> th;

    m_runtime_app->m_app_gw->set_offer_cbk_stub([&is_app_gw_stub_called, &no_times_called]() 
    { 
        is_app_gw_stub_called = true;
        no_times_called++; 
    });

    for (unsigned int i = 0; i < NUM_THREADS; ++i)
    {
        instance_id++;
        auto weak_ptr_runtime = std::weak_ptr<runtime_application>(m_runtime_app);
        th.emplace_back(std::thread(CallOffer, instance_id, weak_ptr_runtime));
    }

    for (auto& thread : th) {
        thread.join();
    }

    EXPECT_TRUE(is_app_gw_stub_called);
    EXPECT_EQ(no_times_called, NUM_THREADS);
}
} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara