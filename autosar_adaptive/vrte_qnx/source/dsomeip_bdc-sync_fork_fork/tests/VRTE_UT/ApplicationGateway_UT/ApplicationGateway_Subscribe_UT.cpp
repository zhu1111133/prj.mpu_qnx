#include "gtest/gtest.h"
#include <gmock/gmock.h>

#define private public
#include "application_gateway.h"
#undef private

#include <functional>
#include <memory>
#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
ara::com::someip::vlans_element_s vlan;
class ApplicationGatewaySubscribeTest : public ::testing::Test
{
protected:
    std::shared_ptr<application_gateway> m_app_gw;

    void SetUp() override
    {
        // Initialize config_manager
        config_manager& cfg_mgr   = config_manager::get_instance();
        cfg_mgr.empty_config_flag = false;

        // Initialize Thread
        m_thr_pool.set_max_size(10, 5);

        // Initialize application_gateway
        m_app_gw = std::make_shared<application_gateway>("sample_app");
        m_app_gw->init();
    }

    void TearDown() override
    {
        // Remove all infor from maps
        m_someip_map_handler.clear_all_someip_maps();

        // Stop Thread
        m_thr_pool.stop();

        // Reset application_gateway
        m_app_gw.reset();
    }
};

///
/// @brief Tests that application_gateway::subscribe does not throw an exception
/// when the handler is a nullptr
///
/// Expected:
/// - nullptr is returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - subscribe will not throw any exceptions
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeHandlerNotSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = nullptr;

    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_EQ(result, nullptr);

    // Subscribe is invoked
    EXPECT_NO_THROW({ m_app_gw->subscribe(service_id, instance_id, major, event); });

    // Check if handler is invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe invokes the subscriptionstate handler
/// when there are no required services in the config
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeNoRequiredServiceConfig)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe invokes the subscriptionstate handler
/// when the service is not available
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeServiceNotAvailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x64};
    const instance_id_t instance_id{0x14};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe invokes the subscriptionstate handler
/// when the subscription status is already SUBSCRIBED
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeServiceSubscribed)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x8};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x2};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = false;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_TRUE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe invokes the subscriptionstate handler
/// when the eventgroup protocol is UNKNOWN
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeUnknownProtocol)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe invokes the subscriptionstate handler
/// when the tx_request_route information is unavailable
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is false
/// - subscribe was added in map (should match subscribe request)
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeRouteInformationNotAvailable)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    bool is_handler_invoked = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            is_handler_invoked = true;
        };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // check if subscribe was added in map
    auto get_tx_subscribe = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    if (get_tx_subscribe != nullptr)
    {
        EXPECT_EQ(service_id, get_tx_subscribe->service_id);
        EXPECT_EQ(instance_id, get_tx_subscribe->instance_id);
        EXPECT_EQ(eventgroup_id, get_tx_subscribe->eventgroup);
        EXPECT_EQ(major, get_tx_subscribe->major);
        EXPECT_FALSE(get_tx_subscribe->rx_event_list.empty());
        EXPECT_EQ(e_subscriber_state::PENDING, get_tx_subscribe->state);
    }
    else
    {
        ADD_FAILURE();
    }
}

///
/// @brief Tests that application_gateway::subscribe does not invoke the subscriptionstate handler
/// when the eventgroup protocol type is UDP only
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeUdpProtocolOnly)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe does not invoke the subscriptionstate handler
/// when the eventgroup protocol type is TCP only
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeTcpProtocolOnly)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8003};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe does not invoke the subscriptionstate handler
/// when the eventgroup protocol type is UDP_TCP
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeUdpTcpProtocol)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8004};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe invokes the subscriptionstate handler
/// when the subscription state handler is set and the configuration is static
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is true
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeStaticConfigurationHandlerSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x65};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = false;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_TRUE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe does not invoke the subscriptionstate handler
/// when the subscription state handler is set and the configuration is static
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeStaticConfigurationHandlerSetStopCalled)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x65};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Set tx request route info
    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Invoke stop
    m_app_gw->stop();

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::subscribe does not thrown an exception
/// when the subscription state handler is invoked but no handler was set
/// and the configuration is static
///
/// Expected:
/// - nullptr is returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - No exception is thrown when subscribe is invoked
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeStaticConfigurationHandlerNotSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x65};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    sub_state_handler_t handler = nullptr;

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_EQ(result, nullptr);

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Subscribe is invoked
    EXPECT_NO_THROW({ m_app_gw->subscribe(service_id, instance_id, major, event); });
}

///
/// @brief Tests that application_gateway::subscribe does not invoke the subscriptionstate handler
/// when init_connection failed and start_retry_connection is triggered with subscribe
/// retry max set to 0
///
/// Expected:
/// - nullptr is returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_request_route after add_tx_request_route is invoked
/// - No exception is thrown when subscribe is invoked
///
TEST_F(ApplicationGatewaySubscribeTest, SubscribeStartRetryConnectionZeroRetryMax)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x68};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Add rx offer before subscribe is invoked
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);
    auto route_info = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major);

    // Check route_info result
    EXPECT_NE(route_info, nullptr);

    // Subscribe is invoked
    m_app_gw->subscribe(service_id, instance_id, major, event);

    // Check if handler is not invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe does not invoke the subscriptionstate handler
/// when there are no required services in the config
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeNoRequiredServiceConfig)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// when there are tx subscribe info found in the map
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeNoTxSubscribeInfo)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// when there are still greater than 0 events found under the tx subscribe info
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeOneEventInTxSubscribeInfo)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8003};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// when there are no events found for the tx subscribe info and the number of events
/// is less than 0
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeNoEventInTxSubscribeInfo)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8001};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// when static configuration is enabled and no events exist in the tx subscribe info
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeStaticConfiguration)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x65};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_EQ(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// when static configuration is enabled and no events exist in the tx subscribe info but
/// retry connection is active
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeStaticConfigurationRetryConnectSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x65};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;
    info->retry_connect                     = true;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_EQ(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// no events exist in the tx subscribe info but no endpoints are defined in the tx subscribe info
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is not returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeNoEndpoints)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe invokes the subscriptionstate handler
/// no events exist in the tx subscribe info and tcp and udp endpoints are defined in the tx subscribe info
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is true
/// - message info in handler is correct
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeTcpUdpEndpoints)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    service_id_t result_service_id{0};
    instance_id_t result_instance_id{0};
    major_version_t result_major{0};
    event_id_t result_event{0};
    bool result_is_subscribed = true;
    bool is_handler_invoked   = false;
    sub_state_handler_t handler =
        [&](service_id_t service, instance_id_t instance, major_version_t major, event_id_t event, bool is_subscribed) {
            result_service_id    = service;
            result_instance_id   = instance;
            result_major         = major;
            result_event         = event;
            result_is_subscribed = is_subscribed;
            is_handler_invoked   = true;
        };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->endpoints.tcp.first               = "192.168.1.1";
    info->endpoints.tcp.second              = 6000;
    info->endpoints.udp.first               = "192.168.1.1";
    info->endpoints.udp.second              = 5000;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_EQ(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_EQ(service_id, result_service_id);
    EXPECT_EQ(instance_id, result_instance_id);
    EXPECT_EQ(major, result_major);
    EXPECT_EQ(event, result_event);
    EXPECT_FALSE(result_is_subscribed);
    EXPECT_TRUE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe does not invoke the subscriptionstate handler
/// no events exist in the tx subscribe info and tcp and udp endpoints are defined in the tx subscribe info
/// but stop is invoked
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is returned by get_tx_subscribe after unsubscribe is invoked
/// - is_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeTcpUdpEndpointsStopCalled)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    bool is_handler_invoked     = false;
    sub_state_handler_t handler = [&](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {
        is_handler_invoked = true;
    };

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->endpoints.tcp.first               = "192.168.1.1";
    info->endpoints.tcp.second              = 6000;
    info->endpoints.udp.first               = "192.168.1.1";
    info->endpoints.udp.second              = 5000;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Invoke stop
    m_app_gw->stop();

    // Unsubscribe is invoked
    m_app_gw->unsubscribe(service_id, instance_id, major, event);

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_EQ(result_tx_subs_info, nullptr);

    // Check if handler is invoked
    EXPECT_FALSE(is_handler_invoked);
}

///
/// @brief Tests that application_gateway::unsubscribe does not thrown an exception
/// when the subscription state handler is invoked but no handler was set, no events
/// exist in the tx subscribe info, and tcp and udp endpoints are defined
/// in the tx subscribe info
///
/// Expected:
/// - nullptr is not returned by get_tx_subscribe after add_tx_subscribe is invoked
/// - nullptr is returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - unsubscribe does not throw an exception
/// - nullptr is returned by get_tx_subscribe after unsubscribe is invoked
///
TEST_F(ApplicationGatewaySubscribeTest, UnsubscribeTcpUdpEndpointsHandlerNotSet)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x1};
    const major_version_t major{0x1};
    const minor_version_t minor{0x1};
    const event_id_t event{0x8002};
    sub_state_handler_t handler = nullptr;

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->endpoints.tcp.first               = "192.168.1.1";
    info->endpoints.tcp.second              = 6000;
    info->endpoints.udp.first               = "192.168.1.1";
    info->endpoints.udp.second              = 5000;
    info->rx_event_list[event]              = nullptr;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);
    auto result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_NE(result_tx_subs_info, nullptr);

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_EQ(result, nullptr);

    // Invoke stop
    m_app_gw->stop();

    // Unsubscribe is invoked
    EXPECT_NO_THROW({ m_app_gw->unsubscribe(service_id, instance_id, major, event); });

    result_tx_subs_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Check subscribe info result
    EXPECT_EQ(result_tx_subs_info, nullptr);
}

///
/// @brief Tests that application_gateway::register_subscriptionstate_handler() adds the subscription state handler
/// to the map and that application_gateway::unregister_subscriptionstate_handler() deletes the subscription handler
/// from the map
///
/// Expected:
/// - nullptr is not returned by get_subscriptionstate_handler after register_subscriptionstate_handler is invoked
/// - nullptr is returned by get_subscriptionstate_handler after unregister_subscriptionstate_handler is invoked
///
TEST_F(ApplicationGatewaySubscribeTest, RegisterUnregisterSubscriptionStateHandlerValidValues)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const major_version_t major{0x1};
    const event_id_t event{0x1};
    sub_state_handler_t handler = [](service_id_t, instance_id_t, major_version_t, event_id_t, bool) {};

    // Register subscriptionstate handler
    m_app_gw->register_subscriptionstate_handler(service_id, instance_id, major, event, handler);

    auto result = m_someip_map_handler.get_subscriptionstate_handler(service_id,
                                                                     instance_id,
                                                                     major,
                                                                     event);

    // Check handler result
    EXPECT_NE(result, nullptr);

    // Unregister subscriptionstate handler
    m_app_gw->unregister_subscriptionstate_handler(service_id, instance_id, major, event);

    result = m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, event);

    // Check handler result
    EXPECT_EQ(result, nullptr);
}

///
/// @brief Test on_rx_susbcribe() when tcp endpoints are set
///
/// Expected:
/// - No exception is thrown when invoking on_rx_susbcribe()
/// - is_subscribe_added is true
/// - is_initial_event_sent is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeTcpEndpointsSet)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = false;
    bool is_subscribe_added             = false;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was sent
    EXPECT_TRUE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when udp endpoints are set
///
/// Expected:
/// - No exception is thrown when invoking on_rx_susbcribe()
/// - is_subscribe_added is true
/// - is_initial_event_sent is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeUdpEndpointsSet)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = false;
    bool is_subscribe_added             = false;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was sent
    EXPECT_TRUE(is_initial_event_sent);
}

///
/// @brief Test on_rx_susbcribe() when services_eventgroup_cfg
///        is null
///
/// Expected:
/// - No exception is thrown when invoking on_rx_susbcribe()
/// - is_subscribe_added is true
/// - is_initial_event_sent is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeServicesEventGroupCfgIsNull)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0009;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = false;
    bool is_subscribe_added             = false;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was sent
    EXPECT_TRUE(is_initial_event_sent);
}

///
/// @brief Test on_rx_susbcribe() when ipv4_endpoints is empty
///
/// Expected:
/// - No exception is thrown when invoking on_rx_susbcribe()
/// - is_subscribe_added is false
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeIpv4EndpointsIsEmpty)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = true;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was not added in the map
    EXPECT_FALSE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when endpoint protocol is
///        invalid
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeIpv4EndpointsProtocolIsInvalid)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UNKNOWN] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when service_offered is false
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is false
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeServiceOfferedIsFalse)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = true;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was not added in the map
    EXPECT_FALSE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when is_initial_data parameter
///        is false
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeIsInitialDataIsFalse)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = false;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when evtgrp_config inside
///        get_initial_events() is null
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - is_initial_event_sent is false
/// - size of initial_events is 0
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeGetInitialEventsEvtgrpConfigIsNull)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0008;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Vector<std::shared_ptr<message>> initial_events;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    initial_events = m_app_gw->get_initial_events(service_id, instance_id, major, eventgroup_id);

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that size of initial_event is 0
    EXPECT_EQ(initial_events.size(), (std::size_t)(0));

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when evtgrp_config->events inside
///        get_initial_events() is empty
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - size of initial_events is 0
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeGetInitialEventsEvtgrpConfigEventsIsEmpty)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0007;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Vector<std::shared_ptr<message>> initial_events;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    initial_events = m_app_gw->get_initial_events(service_id, instance_id, major, eventgroup_id);

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that size of initial_event is 0
    EXPECT_EQ(initial_events.size(), (std::size_t)(0));

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when route_event inside
///        get_initial_events() is empty
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - size of initial_events is 0
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeGetInitialEventsRouteEventIsNull)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Vector<std::shared_ptr<message>> initial_events;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    initial_events = m_app_gw->get_initial_events(service_id, instance_id, major, eventgroup_id);

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that size of initial_event is 0
    EXPECT_EQ(initial_events.size(), (std::size_t)(0));

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when is_field member of route_event
///        inside get_initial_events() is false
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - size of initial_events is 0
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeGetInitialEventsRouteEventIsNotField)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Vector<std::shared_ptr<message>> initial_events;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = false;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SOMEIP;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    initial_events = m_app_gw->get_initial_events(service_id, instance_id, major, eventgroup_id);

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that size of initial_event is 0
    EXPECT_EQ(initial_events.size(), (std::size_t)(0));

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when size of payload member of route_event
///        inside get_initial_events() is 1
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - size of initial_events is 1
/// - is_initial_event_sent is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeGetInitialEventsRouteEventPayloadSizeIsZero)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = true;
    bool is_subscribe_added             = false;

    ara::core::Vector<std::shared_ptr<message>> initial_events;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->serializer          = e_serializer::E_SOMEIP;
    route_event->if_version          = 0x01;
    route_event->session_id          = 0x0002;
    route_event->client_id           = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    initial_events = m_app_gw->get_initial_events(service_id, instance_id, major, eventgroup_id);

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that size of initial_event is 1
    EXPECT_EQ(initial_events.size(), (std::size_t)(1));

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was not sent
    EXPECT_TRUE(is_initial_event_sent);
}

///
/// @brief Test on_rx_subscribe() when serializer of route_event
/// inside get_initial_events() is SIGNALBASED
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe()
/// - is_subscribe_added is true
/// - size of initial_events is greater than 0
/// - is_initial_event_sent is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeGetInitialEventsRouteEventSerializerIsSignalBased)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0001;
    const minor_version_t minor         = 0x0000000;
    const bool is_initial_data          = true;
    bool is_initial_event_sent          = false;
    bool is_subscribe_added             = false;

    ara::core::Vector<std::shared_ptr<message>> initial_events;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 123);

    tx_route_event_ptr_t route_event = std::make_shared<tx_route_event_s>();
    route_event->is_field            = true;
    route_event->message.emplace_back(0x01);
    route_event->serializer = e_serializer::E_SIGNALBASED;
    route_event->if_version = 0x01;
    route_event->session_id = 0x0002;
    route_event->client_id  = 0x0003;

    // Add to tx_offer_map
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // Add event_info to map
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event, route_event);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints, is_initial_data));

    initial_events = m_app_gw->get_initial_events(service_id, instance_id, major, eventgroup_id);

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    is_subscribe_added = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that size of initial_event is greater than 0
    EXPECT_GT(initial_events.size(), (std::size_t)(0));

    // Expect that subscribe info was added in the map
    EXPECT_TRUE(is_subscribe_added);

    // Expect that initial event was sent
    EXPECT_TRUE(is_initial_event_sent);
}

///
/// @brief Test send_initial_events() when no initial_events were set
///
/// Expected:
/// - No exception is thrown when invoking send_initial_events()
/// - is_initial_event_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, SendInitialEventsNoInitialEvents)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const eventgroup_id_t eventgroup_id = 0x0003;
    bool is_initial_event_sent          = true;

    event_endpoint_s endpoint;
    endpoint.udp.first  = "192.168.0.1";
    endpoint.udp.second = 123;

    ara::core::Vector<std::shared_ptr<message>> initial_event;

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->send_initial_events(eventgroup_id, std::move(initial_event), endpoint));

    is_initial_event_sent = m_app_gw->m_someip_handler->is_initial_event_sent();

    // Expect that initial event was not sent
    EXPECT_FALSE(is_initial_event_sent);
}

///
/// @brief Test on_failure_to_send_subscribe_ack() when TCP endpoint
///        is configured
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe_ack()
/// - is_subscribe_in_map is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeAckTcpEndpointSet)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.tcp.first        = "192.168.0.1";
    endpoint.tcp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_failure_to_send_subscribe_ack(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_FALSE(is_subscribe_in_map);
}

///
/// @brief Test on_failure_to_send_subscribe_ack() when UDP endpoint
///        is configured
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe_ack()
/// - is_subscribe_in_map is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeAckUdpEndpointSet)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.udp.first        = "192.168.0.1";
    endpoint.udp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_failure_to_send_subscribe_ack(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_FALSE(is_subscribe_in_map);
}

///
/// @brief Test on_failure_to_send_subscribe_ack() when service_event_group config
///        is null
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe_ack()
/// - is_subscribe_in_map is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeAckServiceEventGroupConfigNull)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0009;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.tcp.first  = "192.168.0.1";
    endpoint.tcp.second = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_failure_to_send_subscribe_ack(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_FALSE(is_subscribe_in_map);
}

///
/// @brief Test on_failure_to_send_subscribe_ack() when invalid endpoint
///        protocol is configured
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe_ack()
/// - is_subscribe_in_map is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeAckInvalidEndpointProtocol)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.udp.first        = "192.168.0.1";
    endpoint.udp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UNKNOWN] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_failure_to_send_subscribe_ack(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is not deleted on the map
    EXPECT_TRUE(is_subscribe_in_map);
}

///
/// @brief Test on_failure_to_send_subscribe_ack() when ipv4 endpoints
///        is not configured
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe_ack()
/// - is_subscribe_in_map is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeAckIpv4EndpointsEmpty)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.tcp.first        = "192.168.0.1";
    endpoint.tcp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_failure_to_send_subscribe_ack(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is not deleted on the map
    EXPECT_TRUE(is_subscribe_in_map);
}

///
/// @brief Test on_rx_unsubscribe() when TCP endpoint
///        is configured
///
/// Expected:
/// - No exception is thrown when invoking on_rx_unsubscribe()
/// - is_subscribe_in_map is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxUnsubscribelTcpEndpointSet)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.tcp.first        = "192.168.0.1";
    endpoint.tcp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_unsubscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_FALSE(is_subscribe_in_map);
}

///
/// @brief Test on_rx_unsubscribe() when UDP endpoint
///        is configured
///
/// Expected:
/// - No exception is thrown when invoking on_rx_unsubscribe()
/// - is_susbcribe_in_map is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxUnsubscribeUdpEndpointSet)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.udp.first        = "192.168.0.1";
    endpoint.udp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_unsubscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_FALSE(is_subscribe_in_map);
}

///
/// @brief Test on_rx_unsubscribe() when service_event_group config
///        is null
///
/// Expected:
/// - No exception is thrown when invoking on_rx_unsubscribe()
/// - is_subscribe_in_map is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxUnsubscribeServiceEventGroupConfigNull)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0009;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.tcp.first  = "192.168.0.1";
    endpoint.tcp.second = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_unsubscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_FALSE(is_subscribe_in_map);
}

///
/// @brief Test on_rx_unsubscribe() when invalid endpoint
///        protocol is configured
///
/// Expected:
/// - No exception is thrown when invoking on_rx_unsubscribe()
/// - is_subscribe_in_map is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxUnsubscribeInvalidEndpointProtocol)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.udp.first        = "192.168.0.1";
    endpoint.udp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UNKNOWN] = std::make_pair(0xC0A80001, 456);

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_unsubscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is deleted on the map
    EXPECT_TRUE(is_subscribe_in_map);
}

///
/// @brief Test on_rx_unsubscribe() when ipv4 endpoints
///        is not configured
///
/// Expected:
/// - No exception is thrown when invoking on_rx_unsubscribe()
/// - is_subscribe_in_map is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxUnsubscribeIpv4EndpointsEmpty)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const minor_version_t minor         = 0x0000006;
    const bool request_flag             = true;
    bool is_subscribe_in_map            = false;

    event_endpoint_s endpoint;
    endpoint.multicast.first  = "255.255.255.255";
    endpoint.multicast.second = 123;
    endpoint.tcp.first        = "192.168.0.1";
    endpoint.tcp.second       = 456;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;

    // Add rx subscribe information to map
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major, endpoint, request_flag);

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is added on the map
    EXPECT_TRUE(is_subscribe_in_map);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_unsubscribe(service_id, instance_id, major, eventgroup_id, ipv4_endpoints));

    is_subscribe_in_map = m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup_id);

    // Expect that subscribe info is not deleted on the map
    EXPECT_TRUE(is_subscribe_in_map);
}

///
/// @brief Test normal behavior of on_expiry_tx_subscribe()
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_tx_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnExpiryTxSubscribe)
{
    // Initialize variables
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was set to false
    EXPECT_FALSE(is_subscribed);
}

///
/// @brief Test  on_expiry_tx_subscribe() in case of 2 eventgroups
///        with the same event
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_tx_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is true then false
/// - is_subscribe_state_handler_invoked is false then true
///
TEST_F(ApplicationGatewaySubscribeTest, OnExpiryTxSubscribeNoNotification)
{
    // Initialize variables
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;
    endpoint_t mcast_endpoint           = std::make_pair(0xe0e0e0e1, 0x7000);

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    std::shared_ptr<tx_subscribe_info> info2 = std::make_shared<tx_subscribe_info>();
    info2->state                             = e_subscriber_state::PENDING;
    info2->service_id                        = service_id;
    info2->instance_id                       = instance_id;
    info2->eventgroup                        = eventgroup_id + 1;
    info2->major                             = major;
    info2->rx_event_list[event]              = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id + 1, major, event, info2);

    // Callback function for subscription state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed, &is_subscribe_state_handler_invoked](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
            is_subscribe_state_handler_invoked = true;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(service_id,
                                                  instance_id,
                                                  major,
                                                  eventgroup_id,
                                                  mcast_endpoint,
                                                  false));

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(service_id,
                                                  instance_id,
                                                  major,
                                                  eventgroup_id + 1,
                                                  mcast_endpoint,
                                                  false));

    is_subscribe_state_handler_invoked = false;
    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was set to true
    EXPECT_TRUE(is_subscribed);
    // Expect that is_subscribe_state_handler_invoked was set to false
    EXPECT_FALSE(is_subscribe_state_handler_invoked);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id + 1));
    // Expect that is_subscribed was set to false
    EXPECT_FALSE(is_subscribed);
    // Expect that is_subscribe_state_handler_invoked was set to true
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test normal behavior of process_tx_subscribe_expired()
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_tx_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is false
/// - init_event_info is reset
///
TEST_F(ApplicationGatewaySubscribeTest, OnExpiryTxSubscribeHasInitEvent)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    ip_endpoint_t src_endpoint         = std::make_pair("192.168.1.10", 0x8000);
    ip_endpoint_t dst_endpoint         = std::make_pair("192.168.1.20", 0x8001);
    ara::core::Vector<uint8_t> msg_vec = {0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01,
                                          0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    bool is_reliable                   = false;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Add initial events info
    m_someip_map_handler.add_initial_event(service_id,
                                           instance_id,
                                           major,
                                           eventgroup_id,
                                           event,
                                           src_endpoint,
                                           dst_endpoint,
                                           msg_vec,
                                           is_reliable);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was set to false
    EXPECT_FALSE(is_subscribed);
    // Expect to check if init_event is deleted
    auto rx_event_info = event_info->rx_event_list.find(event);
    EXPECT_EQ(nullptr, rx_event_info->second);
}

///
/// @brief Test on_expiry_tx_subscribe() when event_list is empty
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_tx_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnExpiryTxSubscribeEventListEmpty)
{
    // Initialize variables
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was not set to false
    EXPECT_TRUE(is_subscribed);
}

///
/// @brief Test on_expiry_tx_subscribe() when no subscriber info
///        exists
///
/// Expected:
/// - No exception is thrown when invoking on_expiry_tx_subscribe()
/// - event_info is null
/// - is_subscribed is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnExpiryTxSubscribeEventIsNull)
{
    // Initialize variables
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that event_info is null
    EXPECT_EQ(nullptr, event_info);
    // Expect that is_subscribed is still true
    EXPECT_TRUE(is_subscribed);
}

///
/// @brief Test normal behavior of on_failure_to_send_subscribe()
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribe)
{
    // Initialize variables
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_failure_to_send_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was set to false
    EXPECT_FALSE(is_subscribed);
}

///
/// @brief Test behavior of on_failure_to_send_subscribe() in case of other eventgroup
///        that is subscribed and has the same event
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is true then false
/// - is_subscribe_state_handler_invoked if false then true
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeNoNotification)
{
    // Initialize variables
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;
    endpoint_t mcast_endpoint           = std::make_pair(0xe0e0e0e1, 0x7000);

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    std::shared_ptr<tx_subscribe_info> info2 = std::make_shared<tx_subscribe_info>();
    info2->state                             = e_subscriber_state::PENDING;
    info2->service_id                        = service_id;
    info2->instance_id                       = instance_id;
    info2->eventgroup                        = eventgroup_id + 1;
    info2->major                             = major;
    info2->rx_event_list[event]              = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id + 1, major, event, info2);

    // Callback function for subscription state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed, &is_subscribe_state_handler_invoked](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
            is_subscribe_state_handler_invoked = true;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(service_id,
                                                  instance_id,
                                                  major,
                                                  eventgroup_id + 1,
                                                  mcast_endpoint,
                                                  false));

    is_subscribe_state_handler_invoked = false;
    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_failure_to_send_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was set to true
    EXPECT_TRUE(is_subscribed);
    // Expect that is_subscribe_state_handler_invoked was set to false
    EXPECT_FALSE(is_subscribe_state_handler_invoked);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_expiry_tx_subscribe(service_id, instance_id, major, eventgroup_id + 1));
    // Expect that is_subscribed was set to false
    EXPECT_FALSE(is_subscribed);
    // Expect that is_subscribe_state_handler_invoked was set to true
    EXPECT_TRUE(is_subscribe_state_handler_invoked);
}

///
/// @brief Test normal behavior of on_failure_to_send_subscribe()
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is false
/// - init_event_info is reset
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubsribeHasInitEvent)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    ip_endpoint_t src_endpoint         = std::make_pair("192.168.1.10", 0x8000);
    ip_endpoint_t dst_endpoint         = std::make_pair("192.168.1.20", 0x8001);
    ara::core::Vector<uint8_t> msg_vec = {0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01,
                                          0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    bool is_reliable                   = false;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Add initial events info
    m_someip_map_handler.add_initial_event(service_id,
                                           instance_id,
                                           major,
                                           eventgroup_id,
                                           event,
                                           src_endpoint,
                                           dst_endpoint,
                                           msg_vec,
                                           is_reliable);

    // Create local instance of application gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>(apl_name);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_failure_to_send_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was set to false
    EXPECT_FALSE(is_subscribed);
    // Expect to check if init_event is deleted
    auto rx_event_info = event_info->rx_event_list.find(event);
    EXPECT_EQ(nullptr, rx_event_info->second);
}

///
/// @brief Test on_failure_to_send_subscribe() when event_list is empty
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe()
/// - event_info state is UNSUBSCRIBED
/// - is_subscribed is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeEventListEmpty)
{
    // Initialize variables
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_failure_to_send_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe state was set to UNSUBSCRIBED
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    // Expect that is_subscribed was not set to false
    EXPECT_TRUE(is_subscribed);
}

///
/// @brief Test on_failure_to_send_subscribe() when no subscriber info
///        exists
///
/// Expected:
/// - No exception is thrown when invoking on_failure_to_send_subscribe()
/// - event_info is null
/// - is_subscribed is true
TEST_F(ApplicationGatewaySubscribeTest, OnFailureToSendSubscribeEventIsNull)
{
    // Initialize variables
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = true;

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_failure_to_send_subscribe(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that event_info is null
    EXPECT_EQ(nullptr, event_info);
    // Expect that is_subscribed is still true
    EXPECT_TRUE(is_subscribed);
}

///
/// @brief Test that checks re_subscribe_all() of application_gateway throws no exceptions when service instance is defined
///
/// Expected:
/// - No exception is thrown when invoking re_subscribe_all()
/// - subscribe_handler_invoked is equals to true
///
TEST_F(ApplicationGatewaySubscribeTest, ReSubscribeAllServiceInstanceIsDefined)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000000};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8002};

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Set ip endpoint sockets
    route_s route_udp;
    route_udp.src.addr = "192.168.0.10";
    route_udp.src.port = 0x1771;
    route_udp.dst.addr = "192.168.0.20";
    route_udp.dst.port = 0x1775;

    route_s route_tcp;
    route_tcp.src.addr = "192.168.0.10";
    route_tcp.src.port = 0x1772;
    route_tcp.dst.addr = "192.168.0.20";
    route_tcp.dst.port = 0x1776;

    // Set tx request route info
    method_id_t method_id{0x8001};
    method_info_ptr_t method_info_ptr = std::make_shared<method_info_s>();
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->minor                 = minor_ver;
    route_info->udp                   = route_udp;
    route_info->tcp                   = route_tcp;
    route_info->methods.emplace(std::make_pair(method_id, method_info_ptr));

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_ver, route_info);

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Execute test
    EXPECT_NO_THROW(m_app_gw->re_subscribe_all(service_id, instance_id, major_ver));

    // subscribe_handler_invoked is equals to true
    ASSERT_EQ(m_app_gw->m_sd_runtime->m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Test that checks re_subscribe_all() of application_gateway throws no exceptions when service is unknown
///
/// Expected:
/// - No exception is thrown when invoking re_subscribe_all()
/// - subscribe_handler_invoked is equals to false
///
TEST_F(ApplicationGatewaySubscribeTest, ReSubscribeAllUnknownService)
{
    // Handler to check if subscribe is invoked
    bool subscribe_handler_invoked{false};

    // Test Parameters
    const service_id_t service_id{0x0063};
    const service_id_t unknown_service_id{0x0064};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000000};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Set ip endpoint sockets
    route_s route_udp;
    route_udp.src.addr = "192.168.0.10";
    route_udp.src.port = 0x1771;
    route_udp.dst.addr = "192.168.0.20";
    route_udp.dst.port = 0x1775;

    route_s route_tcp;
    route_tcp.src.addr = "192.168.0.10";
    route_tcp.src.port = 0x1772;
    route_tcp.dst.addr = "192.168.0.20";
    route_tcp.dst.port = 0x1776;

    // Set tx request route info
    method_id_t method_id{0x8001};
    method_info_ptr_t method_info_ptr = std::make_shared<method_info_s>();
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->minor                 = minor_ver;
    route_info->udp                   = route_udp;
    route_info->tcp                   = route_tcp;
    route_info->methods.emplace(std::make_pair(method_id, method_info_ptr));

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_ver, route_info);

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Callback function to check if subscribe is invoked
    m_someip_map_handler.subscribe_handler_stub(
        [&subscribe_handler_invoked](bool) { subscribe_handler_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(m_app_gw->re_subscribe_all(unknown_service_id, instance_id, major_ver));

    // subscribe_handler_invoked is equals to false
    ASSERT_FALSE(subscribe_handler_invoked);
}

///
/// @brief Test that checks re_subscribe_all() of application_gateway throws no exceptions when instance is unknown
///
/// Expected:
/// - No exception is thrown when invoking re_subscribe_all()
/// - subscribe_handler_invoked is equals to false
///
TEST_F(ApplicationGatewaySubscribeTest, ReSubscribeAllUnknownInstance)
{
    // Handler to check if subscribe is invoked
    bool subscribe_handler_invoked{false};

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const instance_id_t unknown_instance_id{0x0014};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000000};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Set ip endpoint sockets
    route_s route_udp;
    route_udp.src.addr = "192.168.0.10";
    route_udp.src.port = 0x1771;
    route_udp.dst.addr = "192.168.0.20";
    route_udp.dst.port = 0x1775;

    route_s route_tcp;
    route_tcp.src.addr = "192.168.0.10";
    route_tcp.src.port = 0x1772;
    route_tcp.dst.addr = "192.168.0.20";
    route_tcp.dst.port = 0x1776;

    // Set tx request route info
    method_id_t method_id{0x8001};
    method_info_ptr_t method_info_ptr = std::make_shared<method_info_s>();
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->minor                 = minor_ver;
    route_info->udp                   = route_udp;
    route_info->tcp                   = route_tcp;
    route_info->methods.emplace(std::make_pair(method_id, method_info_ptr));

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_ver, route_info);

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Callback function to check if subscribe is invoked
    m_someip_map_handler.subscribe_handler_stub(
        [&subscribe_handler_invoked](bool) { subscribe_handler_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(m_app_gw->re_subscribe_all(service_id, unknown_instance_id, major_ver));

    // subscribe_handler_invoked is equals to false
    ASSERT_FALSE(subscribe_handler_invoked);
}

///
/// @brief Test that checks re_subscribe_all() of application_gateway throws no exceptions when major version is unknown
///
/// Expected:
/// - No exception is thrown when invoking re_subscribe_all()
/// - subscribe_handler_invoked is equals to false
///
TEST_F(ApplicationGatewaySubscribeTest, ReSubscribeAlUnknownlMajorVersion)
{
    // Handler to check if subscribe is invoked
    bool subscribe_handler_invoked{false};

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const major_version_t unknown_major_ver{0x02};
    const minor_version_t minor_ver{0x00000000};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Set ip endpoint sockets
    route_s route_udp;
    route_udp.src.addr = "192.168.0.10";
    route_udp.src.port = 0x1771;
    route_udp.dst.addr = "192.168.0.20";
    route_udp.dst.port = 0x1775;

    route_s route_tcp;
    route_tcp.src.addr = "192.168.0.10";
    route_tcp.src.port = 0x1772;
    route_tcp.dst.addr = "192.168.0.20";
    route_tcp.dst.port = 0x1776;

    // Set tx request route info
    method_id_t method_id{0x8001};
    method_info_ptr_t method_info_ptr = std::make_shared<method_info_s>();
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->minor                 = minor_ver;
    route_info->udp                   = route_udp;
    route_info->tcp                   = route_tcp;
    route_info->methods.emplace(std::make_pair(method_id, method_info_ptr));

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_ver, route_info);

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Callback function to check if subscribe is invoked
    m_someip_map_handler.subscribe_handler_stub(
        [&subscribe_handler_invoked](bool) { subscribe_handler_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(m_app_gw->re_subscribe_all(service_id, instance_id, unknown_major_ver));

    // subscribe_handler_invoked is equals to true
    ASSERT_FALSE(subscribe_handler_invoked);
}

///
/// @brief Test that checks re_subscribe_all() of application_gateway throws no exceptions when subscribe state is
///        SUBSCRIBED
///
/// Expected:
/// - No exception is thrown when invoking re_subscribe_all()
/// - subscribe_handler_invoked is equals to false
///
TEST_F(ApplicationGatewaySubscribeTest, ReSubscribeAllSubscriberStateIsSubscribe)
{
    // Handler to check if subscribe is invoked
    bool subscribe_handler_invoked{false};

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000000};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Set ip endpoint sockets
    route_s route_udp;
    route_udp.src.addr = "192.168.0.10";
    route_udp.src.port = 0x1771;
    route_udp.dst.addr = "192.168.0.20";
    route_udp.dst.port = 0x1775;

    route_s route_tcp;
    route_tcp.src.addr = "192.168.0.10";
    route_tcp.src.port = 0x1772;
    route_tcp.dst.addr = "192.168.0.20";
    route_tcp.dst.port = 0x1776;

    // Set tx request route info
    method_id_t method_id{0x8001};
    method_info_ptr_t method_info_ptr = std::make_shared<method_info_s>();
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->minor                 = minor_ver;
    route_info->udp                   = route_udp;
    route_info->tcp                   = route_tcp;
    route_info->methods.emplace(std::make_pair(method_id, method_info_ptr));

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_ver, route_info);

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Callback function to check if subscribe is invoked
    m_someip_map_handler.subscribe_handler_stub(
        [&subscribe_handler_invoked](bool) { subscribe_handler_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(m_app_gw->re_subscribe_all(service_id, instance_id, major_ver));

    // subscribe_handler_invoked is equals to false
    ASSERT_FALSE(subscribe_handler_invoked);
}

///
/// @brief Test that checks re_subscribe_all() of application_gateway throws no exceptions when subscribe state is
///        PENDING
///
/// Expected:
/// - No exception is thrown when invoking re_subscribe_all()
/// - subscribe_handler_invoked is equals to false
///
TEST_F(ApplicationGatewaySubscribeTest, ReSubscribeAllSubscriberStateIsPending)
{
    // Handler to check if subscribe is invoked
    bool subscribe_handler_invoked{false};

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000000};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->state                             = e_subscriber_state::PENDING;
    info->rx_event_list[event_id]           = nullptr;

    // Set ip endpoint sockets
    route_s route_udp;
    route_udp.src.addr = "192.168.0.10";
    route_udp.src.port = 0x1771;
    route_udp.dst.addr = "192.168.0.20";
    route_udp.dst.port = 0x1775;

    route_s route_tcp;
    route_tcp.src.addr = "192.168.0.10";
    route_tcp.src.port = 0x1772;
    route_tcp.dst.addr = "192.168.0.20";
    route_tcp.dst.port = 0x1776;

    // Set tx request route info
    method_id_t method_id{0x8001};
    method_info_ptr_t method_info_ptr = std::make_shared<method_info_s>();
    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->minor                 = minor_ver;
    route_info->udp                   = route_udp;
    route_info->tcp                   = route_tcp;
    route_info->methods.emplace(std::make_pair(method_id, method_info_ptr));

    // Add test parameters to m_rx_offer_map
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major_ver, minor_ver);

    // Add test parameters to m_tx_request_route
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_ver, route_info);

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Callback function to check if subscribe is invoked
    m_someip_map_handler.subscribe_handler_stub(
        [&subscribe_handler_invoked](bool) { subscribe_handler_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(m_app_gw->re_subscribe_all(service_id, instance_id, major_ver));

    // subscribe_handler_invoked is equals to false
    ASSERT_FALSE(subscribe_handler_invoked);
}

///
/// @brief Test that checks stop() of application_gateway able to clear m_tx_subscribe_someip_map when tx_subscribe_info
///        retry_connect is true
///
/// Expected:
/// - info->retry_connect is equal to false
/// - info->stopped is equal to true
///
TEST_F(ApplicationGatewaySubscribeTest, StopRetryConnectIsTrue)
{
    std::shared_ptr<tx_subscribe_info> tx_subscribe_info_var = std::make_shared<tx_subscribe_info>();

    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    m_app_gw->stop_dispatch = false;

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->retry_connect                     = true;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Execute test
    m_app_gw->stop();

    EXPECT_FALSE(info->retry_connect);
    EXPECT_TRUE(info->stopped);
}

///
/// @brief Test that checks stop() of application_gateway able to clear m_tx_subscribe_someip_map when tx_subscribe_info
///        retry_connect is false
///
/// Expected:
/// - m_someip_map_handler.get_tx_subscribe() is null
/// - m_app_gw->stop_dispatch is equal to true
///
TEST_F(ApplicationGatewaySubscribeTest, StopRetryConnectIsFalse)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    m_app_gw->stop_dispatch = false;

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->retry_connect                     = false;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Execute test
    m_app_gw->stop();

    // m_someip_map_handler.get_tx_subscribe is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver), nullptr);

    // m_app_gw->stop_dispatch is equal to true
    EXPECT_TRUE(m_app_gw->stop_dispatch);
}

///
/// @brief Test that checks stop() of application_gateway able to clear m_tx_subscribe_someip_map when
///        m_running_msg_handlers change value from 1 to 0
///
/// Expected:
/// - m_someip_map_handler.get_tx_subscribe() is null
/// - m_app_gw->stop_dispatch is equal to true
///
TEST_F(ApplicationGatewaySubscribeTest, StopRunningMsgHandlerIsSetToOne)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const eventgroup_id_t eventgroup_id{0x01};
    const event_id_t event_id{0x8001};

    m_app_gw->stop_dispatch = false;

    // Set tx_subscribe_info
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->major                             = major_ver;
    info->eventgroup                        = eventgroup_id;
    info->retry_connect                     = false;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->rx_event_list[event_id]           = nullptr;

    // Add test parameters to tx_subscribe_map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver, event_id, info);

    // Set value to m_running_msg_handlers
    m_app_gw->m_running_msg_handlers.value = 1;

    // Initialize thread for m_running_msg_handlers
    std::thread m_running_msg_handlers_thread(
        // Declare lambda function to decrement m_running_msg_handlers in separate thread
        [this]() {
            // Wait until stop is called and stop_handler has been set to true
            while (!m_app_gw->stop_handler)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }

            std::unique_lock<std::mutex> lock(m_app_gw->m_msg_handler_mutex);
            m_app_gw->m_running_msg_handlers.value--;
        });

    // Execute test
    m_app_gw->stop();

    // Synchronize Threads
    while (!m_running_msg_handlers_thread.joinable())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    m_running_msg_handlers_thread.join();

    // m_someip_map_handler.get_tx_subscribe is nullptr
    EXPECT_EQ(m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major_ver), nullptr);

    // m_app_gw->stop_dispatch is equal to true
    EXPECT_TRUE(m_app_gw->stop_dispatch);
}

///
/// @brief Tests that start_retry_connection will not throw any exception when the service instance is not configured or
/// when retry connect is already enabled
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - m_thr_pool.m_thread_pool is empty
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionRetryConnectEnabledOrNotConfigured)
{
    // Test Parameters
    const protocol_type transport_protocol{protocol_type::TCP};
    tx_request_route_ptr_t route_event = std::make_shared<tx_request_route_s>();
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{false};

    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();

    for (uint8_t run_idx = 0; run_idx < 2; run_idx++)
    {
        if (run_idx == 1)
        {
            // Modify retry_connect to TRUE so that start_retry_connection detects that retry connect is already ongoing
            eventgroup_info->retry_connect = true;
        }

        // Call start_retry_connection function and expect no exceptions will be thrown
        EXPECT_NO_THROW(m_app_gw->start_retry_connection(transport_protocol,
                                                         route_event,
                                                         eventgroup_info,
                                                         endpoints,
                                                         static_sd_enabled));
        // Expect that no threads were created for start_retry_connection
        EXPECT_TRUE(m_thr_pool.m_thread_pool.empty());
    }
}

///
/// @brief Tests that start_retry_connection will not throw any exception when retry count is not infinite and maximum
/// number of retries is zero
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - m_thr_pool.m_thread_pool is empty
/// - expect that retry_connect is equal to FALSE
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionRetryNotInfiniteAndMaxRetryIsZero)
{
    // Test Parameters
    const protocol_type transport_protocol{protocol_type::TCP};
    tx_request_route_ptr_t route_event                 = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{false};

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));
    // Expect that no threads were created for start_retry_connection
    EXPECT_TRUE(m_thr_pool.m_thread_pool.empty());
    // expect that retry_connect was not set to TRUE since no threads were started
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests that start_retry_connection will not throw any exception when there are no threads available in the
/// thread pool
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - m_thr_pool.m_thread_pool is empty
/// - expect that retry_connect is equal to FALSE
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionNoThreadAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const protocol_type transport_protocol{protocol_type::TCP};
    tx_request_route_ptr_t route_event                 = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->major                             = major;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{false};

    // Set thread pool size to 0 so that no available threads will be detected
    m_thr_pool.m_thread_pool_size = 0;

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));
    // Expect that no threads were created for start_retry_connection
    EXPECT_TRUE(m_thr_pool.m_thread_pool.empty());
    // expect that retry_connect was not set to TRUE since no threads were started
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests that start_retry_connection will not throw any exception and will enqueue a message in m_tx_queue if
/// retry_connection succeeded
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - retry_connect of eventgroup_info was set to TRUE after starting retry_connection thread
/// - size of m_thr_pool's m_thread_pool is equal to 1
/// - retry_connect of eventgroup_info was set to FALSE after retry_connection processing
/// - sd_runtime::subscribe is invoked
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionSuccess)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const eventgroup_id_t eventgroup_id{0x0001};
    const event_id_t event_id{0x8001};
    const major_version_t major{0x01};
    const protocol_type transport_protocol{protocol_type::TCP};
    tx_request_route_ptr_t route_event                 = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->eventgroup                        = eventgroup_id;
    eventgroup_info->major                             = major;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{false};

    // Set thread pool size to 1 so that only 1 thread will be created
    m_thr_pool.m_thread_pool_size = 1;

    // Add tx_subscribe
    std::shared_ptr<tx_subscribe_info> tx_info = std::make_shared<tx_subscribe_info>();
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, tx_info);

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));

    // Expect that 1 thread was created for start_retry_connection
    ASSERT_EQ(m_thr_pool.m_thread_pool.size(), (std::size_t)(1));

    // Wait until retry_connection is finished
    while (m_thr_pool.get_thread().expired())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Confirm that sd_runtime::subscribe is invoked
    EXPECT_EQ(m_app_gw->m_sd_runtime->m_sd_message, sd_message::SUBSCRIBE);

    // Expect that retry_connect was set to FALSE after retry_connection processing
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests that start_retry_connection will not throw any exception and retry_connection proceeds as expected when
/// eventgroup_info->stopped is detected to be true while retry_connection is still ongoing
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - retry_connect of eventgroup_info was set to TRUE after starting retry_connection thread
/// - size of m_thr_pool's m_thread_pool is equal to 1
/// - event_a_handler_subscribed is equal to FALSE
/// - event_b_handler_subscribed is equal to FALSE
/// - retry_connect of eventgroup_info was set to FALSE after retry_connection processing
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionSubscribeStopped)
{
    // Test Parameters
    const service_id_t service_id{0x0073};
    const instance_id_t instance_id{0x0013};
    const eventgroup_id_t eventgroup_id{0x0001};
    const event_id_t event_id_a{0x8001};
    const event_id_t event_id_b{0x8002};
    const major_version_t major{0x01};
    const protocol_type transport_protocol{protocol_type::TCP};
    tx_request_route_ptr_t route_event = std::make_shared<tx_request_route_s>();
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{false};
    bool event_a_handler_subscribed{true};
    bool event_b_handler_subscribed{true};

    // Add tx_subscribe
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->eventgroup                        = eventgroup_id;
    eventgroup_info->major                             = major;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id_a, eventgroup_info);
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id_b, eventgroup_info);
    m_app_gw->register_subscriptionstate_handler(service_id,
                                                 instance_id,
                                                 major,
                                                 event_id_a,
                                                 [&event_a_handler_subscribed](service_id_t,
                                                                               instance_id_t,
                                                                               major_version_t,
                                                                               event_id_t,
                                                                               bool is_subscribed) {
                                                     event_a_handler_subscribed = is_subscribed;
                                                 });
    m_app_gw->register_subscriptionstate_handler(service_id,
                                                 instance_id,
                                                 major,
                                                 event_id_b,
                                                 [&event_b_handler_subscribed](service_id_t,
                                                                               instance_id_t,
                                                                               major_version_t,
                                                                               event_id_t,
                                                                               bool is_subscribed) {
                                                     event_b_handler_subscribed = is_subscribed;
                                                 });

    // Set thread pool size to 1 so that only 1 thread will be created
    m_thr_pool.m_thread_pool_size = 1;

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));
    // expect that retry_connect was set to TRUE since start_retry_connection was successfully ran
    EXPECT_TRUE(eventgroup_info->retry_connect);

    // set stopped for eventgroup_info to TRUE after 500 milliseconds
    std::thread stop_thread([&eventgroup_info]() {
        while (m_thr_pool.m_thread_pool.empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        eventgroup_info->stopped = true;
        eventgroup_info->retry_connect_cv.notify_one();
    });

    while (!stop_thread.joinable())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    stop_thread.join();

    // Wait until retry_connection is finished
    while (m_thr_pool.get_thread().expired())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that 1 thread was created for start_retry_connection
    EXPECT_EQ(m_thr_pool.m_thread_pool.size(), (std::size_t)(1));
    // expect that notify_subscription_status was called for both events and is_subscribed is equal to FALSE
    EXPECT_FALSE(event_a_handler_subscribed);
    EXPECT_FALSE(event_b_handler_subscribed);
    // expect that retry_connect was set to FALSE after retry_connection processing
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests that start_retry_connection will not throw any exception and
///        will invoke notify_subscription_status if static sd is enabled and event
///        subscription is failed
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - retry_connect of eventgroup_info was set to true after starting retry_connection thread
/// - size of m_thr_pool's m_thread_pool is equal to 1
/// - actual_service_id is equal to 0x00063
/// - actual_instance_id is equal to 0x0013
/// - actual_major is equal to 0x01
/// - actual_minor is equal to 0x01
/// - actual_event_id is equal to 0x0001
/// - event_handler_subscribed is equal to false
/// - retry_connect of eventgroup_info was set to false after retry_connection processing
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionStaticSdSubscribeFailed)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const eventgroup_id_t eventgroup_id{0x0001};
    const event_id_t event_id{0x8001};
    const major_version_t major{0x01};
    const protocol_type transport_protocol{protocol_type::TCP};

    // Actual output
    service_id_t actual_service_id;
    instance_id_t actual_instance_id;
    event_id_t actual_event_id;
    major_version_t actual_major;

    // Set tx_subscribe_info
    tx_request_route_ptr_t route_event                 = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->eventgroup                        = eventgroup_id;
    eventgroup_info->major                             = major;
    eventgroup_info->state                             = e_subscriber_state::UNSUBSCRIBED;
    eventgroup_info->stopped                           = true;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{true};
    bool event_handler_subscribed{true};

    // Set thread pool size to 1 so that only 1 thread will be created
    m_thr_pool.m_thread_pool_size = 1;

    // Add parameter to tx_subscribe_maps
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Register parameter to subscription state handler
    m_app_gw->register_subscriptionstate_handler(service_id,
                                                 instance_id,
                                                 major,
                                                 event_id,
                                                 [&actual_service_id,
                                                  &actual_instance_id,
                                                  &actual_major,
                                                  &actual_event_id,
                                                  &event_handler_subscribed](service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major_version,
                                                                             event_id_t event_id,
                                                                             bool is_subscribed) {
                                                     actual_service_id        = service_id;
                                                     actual_instance_id       = instance_id;
                                                     actual_major             = major_version;
                                                     actual_event_id          = event_id;
                                                     event_handler_subscribed = is_subscribed;
                                                 });

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));

    // Expect that 1 thread was created for start_retry_connection
    EXPECT_EQ(m_thr_pool.m_thread_pool.size(), (std::size_t)(1));

    // Wait until retry_connection is finished
    while (m_thr_pool.get_thread().expired())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that actual values of service-instance matched to the expected values
    EXPECT_EQ(actual_service_id, service_id);
    EXPECT_EQ(actual_instance_id, instance_id);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_event_id, event_id);

    // Expect that event_handler_subscribed is false
    EXPECT_FALSE(event_handler_subscribed);

    // Expect that retry_connect was set to false after retry_connection processing
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests that start_retry_connection will not throw any exception and
///        will invoke notify_subscription_status if static sd is enabled and event
///        subscription is succeeded
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - retry_connect of eventgroup_info was set to true after starting retry_connection thread
/// - size of m_thr_pool's m_thread_pool is equal to 1
/// - actual_service_id is equal to 0x00063
/// - actual_instance_id is equal to 0x0013
/// - actual_major is equal to 0x01
/// - actual_minor is equal to 0x01
/// - actual_event_id is equal to 0x0001
/// - event_handler_subscribed is equal to true
/// - retry_connect of eventgroup_info was set to false after retry_connection processing
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionStaticSdSubscribeSucceed)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const eventgroup_id_t eventgroup_id{0x0001};
    const event_id_t event_id{0x8001};
    const major_version_t major{0x01};
    const protocol_type transport_protocol{protocol_type::TCP};

    // Actual output
    service_id_t actual_service_id;
    instance_id_t actual_instance_id;
    event_id_t actual_event_id;
    major_version_t actual_major;

    // Set tx_subscribe_info
    tx_request_route_ptr_t route_event                 = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->eventgroup                        = eventgroup_id;
    eventgroup_info->major                             = major;
    eventgroup_info->state                             = e_subscriber_state::SUBSCRIBED;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{true};
    bool event_handler_subscribed{false};

    // Set thread pool size to 1 so that only 1 thread will be created
    m_thr_pool.m_thread_pool_size = 1;

    // Add parameter to tx_subscribe_maps
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Register parameter to subscription state handler
    m_app_gw->register_subscriptionstate_handler(service_id,
                                                 instance_id,
                                                 major,
                                                 event_id,
                                                 [&actual_service_id,
                                                  &actual_instance_id,
                                                  &actual_major,
                                                  &actual_event_id,
                                                  &event_handler_subscribed](service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major_version,
                                                                             event_id_t event_id,
                                                                             bool is_subscribed) {
                                                     actual_service_id        = service_id;
                                                     actual_instance_id       = instance_id;
                                                     actual_major             = major_version;
                                                     actual_event_id          = event_id;
                                                     event_handler_subscribed = is_subscribed;
                                                 });

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));

    // Expect that 1 thread was created for start_retry_connection
    EXPECT_EQ(m_thr_pool.m_thread_pool.size(), (std::size_t)(1));

    // Wait until retry_connection is finished
    while (m_thr_pool.get_thread().expired())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that actual values of service-instance matched to the expected values
    EXPECT_EQ(actual_service_id, service_id);
    EXPECT_EQ(actual_instance_id, instance_id);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_event_id, event_id);

    // Expect that event_handler_subscribed is true
    EXPECT_TRUE(event_handler_subscribed);

    // Expect that retry_connect was set to false after retry_connection processing
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests that start_retry_connection will not throw any exception and
///        will invoke notify_subscription_status if static sd is enabled and
///        is_infinite_retry is true
///
/// Expected:
/// - start_retry_connection will not throw any exceptions
/// - retry_connect of eventgroup_info was set to true after starting retry_connection thread
/// - size of m_thr_pool's m_thread_pool is equal to 1
/// - actual_service_id is equal to 0x00063
/// - actual_instance_id is equal to 0x0013
/// - actual_major is equal to 0x01
/// - actual_minor is equal to 0x01
/// - actual_event_id is equal to 0x0001
/// - event_handler_subscribed is equal to true
/// - retry_connect of eventgroup_info was set to false after retry_connection processing
///
TEST_F(ApplicationGatewaySubscribeTest, StartRetryConnectionStaticSdRetryInfiniteIsTrue)
{
    // Test Parameters
    const service_id_t service_id{0x0090};
    const instance_id_t instance_id{0x0013};
    const eventgroup_id_t eventgroup_id{0x0001};
    const event_id_t event_id{0x8001};
    const major_version_t major{0x01};
    const protocol_type transport_protocol{protocol_type::TCP};

    // Actual output
    service_id_t actual_service_id;
    instance_id_t actual_instance_id;
    event_id_t actual_event_id;
    major_version_t actual_major;

    // Set tx_subscribe_info
    tx_request_route_ptr_t route_event                 = std::make_shared<tx_request_route_s>();
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->eventgroup                        = eventgroup_id;
    eventgroup_info->major                             = major;
    eventgroup_info->state                             = e_subscriber_state::SUBSCRIBED;
    eventgroup_info->rx_event_list[event_id]           = nullptr;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    const bool static_sd_enabled{true};
    bool event_handler_subscribed{false};

    // Set thread pool size to 1 so that only 1 thread will be created
    m_thr_pool.m_thread_pool_size = 1;

    // Add parameter to tx_subscribe_maps
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Register parameter to subscription state handler
    m_app_gw->register_subscriptionstate_handler(service_id,
                                                 instance_id,
                                                 major,
                                                 event_id,
                                                 [&actual_service_id,
                                                  &actual_instance_id,
                                                  &actual_major,
                                                  &actual_event_id,
                                                  &event_handler_subscribed](service_id_t service_id,
                                                                             instance_id_t instance_id,
                                                                             major_version_t major_version,
                                                                             event_id_t event_id,
                                                                             bool is_subscribed) {
                                                     actual_service_id        = service_id;
                                                     actual_instance_id       = instance_id;
                                                     actual_major             = major_version;
                                                     actual_event_id          = event_id;
                                                     event_handler_subscribed = is_subscribed;
                                                 });

    // Call start_retry_connection function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        m_app_gw->start_retry_connection(transport_protocol, route_event, eventgroup_info, endpoints, static_sd_enabled));

    // Expect that 1 thread was created for start_retry_connection
    EXPECT_EQ(m_thr_pool.m_thread_pool.size(), (std::size_t)(1));

    // Wait until retry_connection is finished
    while (m_thr_pool.get_thread().expired())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that actual values of service-instance matched to the expected values
    EXPECT_EQ(actual_service_id, service_id);
    EXPECT_EQ(actual_instance_id, instance_id);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_event_id, event_id);

    // Expect that event_handler_subscribed is true
    EXPECT_TRUE(event_handler_subscribed);

    // Expect that retry_connect was set to false after retry_connection processing
    EXPECT_FALSE(eventgroup_info->retry_connect);
}

///
/// @brief Tests change of client subscription ack status when subscription cbk is registered
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - event_info->state is equal to e_subscriber_state::SUBSCRIBED
/// - is_multicast_set is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAck)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_TRUE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when event id is null
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckEventIsNull)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const major_version_t expected_major_version    = 0x04;
    const eventgroup_id_t expected_eventgroup_id    = 0x01;
    const minor_version_t expected_minor_version    = 0x0000006;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;
    event_id_t expected_event_id                    = 0x8001;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_EQ(nullptr, event_info);
    EXPECT_FALSE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when subscription state is SUBSCRIBED
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckSubscriberStateIsSubscribed)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    ip_endpoint_t tcp       = std::make_pair("192.168.1.20", 0x7000);
    ip_endpoint_t udp       = std::make_pair("192.168.1.20", 0x6000);
    ip_endpoint_t multicast = std::make_pair("224.224.224.225", 0x9000);

    event_endpoint_s endpoints;
    endpoints.tcp       = tcp;
    endpoints.udp       = udp;
    endpoints.multicast = multicast;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->endpoints                         = endpoints;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_FALSE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when reboot is detected
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - event_info state is UNSUBSCRIBED
/// - is_multicast_set is true
/// - is_subscribed is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckRebootDetected)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = true;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    event_endpoint_s endpoints;
    ip_endpoint_t tcp       = std::make_pair("192.168.1.20", 0x7000);
    ip_endpoint_t udp       = std::make_pair("192.168.1.20", 0x6000);
    ip_endpoint_t multicast = std::make_pair("224.224.224.225", 0x9000);
    endpoints.tcp           = tcp;
    endpoints.udp           = udp;
    endpoints.multicast     = multicast;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->endpoints                         = endpoints;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED, event_info->state);
    EXPECT_TRUE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when multicast settings are set
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - event_info->state is equal to e_subscriber_state::SUBSCRIBED
/// - is_multicast_set is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckMulticast)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_TRUE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when multicast port is zero
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - event_info->state is equal to e_subscriber_state::SUBSCRIBED
/// - is_multicast_set is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckMulticastPortIsZero)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = true;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_FALSE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when multicast address is zero
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - event_info->state is equal to e_subscriber_state::SUBSCRIBED
/// - is_multicast_set is false
///
/// This test case is DISABLED because even if multicast address is set to 0,
/// someip_utility::convert_ipv4_addr_to_string() will never return an empty string
///
TEST_F(ApplicationGatewaySubscribeTest, DISABLED_OnRxSubscribeAckMulticastAddrIsZero)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0, 30491);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_FALSE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when multicast address is empty
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - event_info->state is equal to e_subscriber_state::SUBSCRIBED
/// - is_multicast_set is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckMulticastAddrIsEmpty)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    const bool expected_is_reboot_detected          = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;
    bool is_multicast_set                           = true;
    endpoint_t mcast_endpoint                       = std::make_pair(0, 0);

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_FALSE(is_multicast_set);
}

///
/// @brief Tests change of client subscription ack status when event list is empty
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
/// - is_multicast_set is equal to true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckEventListIsEmpty)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_TRUE(is_multicast_set);
}

///
/// @brief Test on_rx_subscribe_ack() when event_list is empty
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe_ack()
/// - event_info state is SUBSCRIBED
/// - is_multicast_set is true
/// - is_subscribed is false
//  - init_event_info is reset to nullptr
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckHasInitEvent)
{
    // Initialize variables
    const ara::core::String apl_name    = "sample_app_name";
    const service_id_t service_id       = 0x0001;
    const instance_id_t instance_id     = 0x0002;
    const eventgroup_id_t eventgroup_id = 0x0003;
    const major_version_t major         = 0x04;
    const event_id_t event              = 0x0005;
    bool is_subscribed                  = false;
    endpoint_t mcast_endpoint           = std::make_pair(0xFFFFFFFF, 123);
    bool is_reboot_detected             = false;
    bool is_multicast_set               = false;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = service_id;
    info->instance_id                       = instance_id;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list[event]              = nullptr;

    ip_endpoint_t src_endpoint         = std::make_pair("192.168.1.10", 0x8000);
    ip_endpoint_t dst_endpoint         = std::make_pair("192.168.1.20", 0x8001);
    ara::core::Vector<uint8_t> msg_vec = {0x00, 0x63, 0x80, 0x01, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x01,
                                          0x01, 0x01, 0x02, 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07};
    bool is_reliable                   = false;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&is_subscribed](service_id_t, instance_id_t, major_version_t, event_id_t, bool subscribed) {
            is_subscribed = subscribed;
        };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Add initial events info
    m_someip_map_handler.add_initial_event(service_id,
                                           instance_id,
                                           major,
                                           eventgroup_id,
                                           event,
                                           src_endpoint,
                                           dst_endpoint,
                                           msg_vec,
                                           is_reliable);

    // Create local instance of application gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>(apl_name);

    // Initialize app_gw to initialize someip_handler
    app_gw->init();

    // Expect that no exception is thrown
    EXPECT_NO_THROW(
        m_app_gw->on_rx_subscribe_ack(service_id, instance_id, major, eventgroup_id, mcast_endpoint, is_reboot_detected));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    is_multicast_set = app_gw->m_someip_handler->is_multicast_set();

    // Expect that subscribe state was set to SUBSCRIBED
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    // Expect that multicast is true
    EXPECT_TRUE(is_multicast_set);
    // Expect that is_subscribed is true
    EXPECT_TRUE(is_subscribed);
    // Expect to check if init_event is deleted
    auto rx_event_info = event_info->rx_event_list.find(event);
    EXPECT_EQ(nullptr, rx_event_info->second);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests change of client subscription ack status when subscription state cbk is not registered
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
/// - is_multicast_set is equal to true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeAckSubsStateNotRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = false;
    endpoint_t mcast_endpoint                       = std::make_pair(0xe0e0e0e1, 0x7000);
    const bool expected_is_reboot_detected          = false;
    bool is_multicast_set                           = false;
    m_app_gw->m_someip_handler->m_is_init_multicast = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  mcast_endpoint,
                                                  expected_is_reboot_detected));

    // Get status of multicast address and port
    is_multicast_set = m_app_gw->m_someip_handler->is_multicast_set();

    // Get Tx subscriber info
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
    EXPECT_TRUE(is_multicast_set);
}

///
/// @brief Tests change of client subscription nack status when event is null
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackEventIsNull)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const major_version_t expected_major_version    = 0x04;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const minor_version_t expected_minor_version    = 0x0000006;
    bool is_subscribed                              = true;
    bool magic_cookie_sent                          = true;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;
    event_id_t expected_event_id                    = 0x8001;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(expected_service_id,
                                                   expected_instance_id,
                                                   expected_major_version,
                                                   expected_eventgroup_id));

    // Check if magic_cookie was sent
    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_FALSE(magic_cookie_sent);
}

///
/// @brief Test on_rx_subscribe_nack() when state is PENDING but tcp
///        is not configured
///
/// Expected:
/// - No exception is thrown when invoking on_rx_subscribe_nack()
/// - event_info is null
/// - magic_cookie_sent is false
/// - callback_invoked is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackTcpNotconfigured)
{
    // Initialize variables
    const ara::core::String apl_name                = "sample_app";
    const service_id_t service_id                   = 0x0001;
    const instance_id_t instance_id                 = 0x0002;
    const eventgroup_id_t eventgroup_id             = 0x0003;
    const major_version_t major                     = 0x04;
    const event_id_t event                          = 0x0005;
    bool callback_invoked                           = false;
    bool magic_cookie_sent                          = true;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->rx_event_list[event]              = nullptr;

    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->tcp.src.addr          = "";
    route_info->tcp.src.port          = 0;
    route_info->tcp.dst.addr          = "";
    route_info->tcp.dst.port          = 0;

    // Add route info to map
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route_info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk =
        [&callback_invoked](service_id_t, instance_id_t, major_version_t, event_id_t, bool) { callback_invoked = true; };

    // Add subscription state handler
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, event, subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(service_id, instance_id, major, eventgroup_id));

    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscriber information is deleted
    EXPECT_EQ(nullptr, event_info);

    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Expect that magic cookie was not sent and callback was invoked
    EXPECT_FALSE(magic_cookie_sent);
    EXPECT_TRUE(callback_invoked);
}

///
/// @brief Tests change of client subscription nack status when subscription state is not pending
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackStateIsNotPendingNoRoute)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = true;
    bool magic_cookie_sent                          = true;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(expected_service_id,
                                                   expected_instance_id,
                                                   expected_major_version,
                                                   expected_eventgroup_id));

    // Check if magic_cookie was sent
    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Get tx subscribe
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(magic_cookie_sent);
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, event_info->state);
}

///
/// @brief Tests change of client subscription nack status when subscription state is pending
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - magic_cookie_sent is true
/// - event_info is nullptr
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackStateIsPending)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    bool is_subscribed                              = true;
    bool magic_cookie_sent                          = false;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;
    event_id_t expected_event_id;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->tcp.src.addr          = "192.168.0.1";
    route_info->tcp.src.port          = 123;
    route_info->tcp.dst.addr          = "192.168.0.2";
    route_info->tcp.dst.port          = 456;

    // Add route info to map
    m_someip_map_handler.add_tx_request_route(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              route_info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(expected_service_id,
                                                   expected_instance_id,
                                                   expected_major_version,
                                                   expected_eventgroup_id));

    // Check if magic_cookie was sent
    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Get tx subscribe
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_TRUE(magic_cookie_sent);
    EXPECT_EQ(nullptr, event_info);
}

///
/// @brief Tests there is no subscription notification in case nack is received
///        for one eventgroup while other still active, containing same event
///
/// Expected:
/// - no exception is thrown
/// - actual_service_id is equal to expected_service_id (0x0001)
/// - actual_instance_id is equal to expected_instance_id (0x0002)
/// - actual_major_version is equal to expected_major_version (0x04)
/// - actual_event_id is equal to expected_event_id (0x0005)
/// - actual_minor_version is equal to expected_minor_version (0x0000006)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - magic_cookie_sent is true
/// - event_info is nullptr
/// - is_subscribe_state_handler_invoked is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackNoNotification)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0063;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    bool is_subscribed                              = true;
    bool magic_cookie_sent                          = false;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;


    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    const event_id_t expected_event_id{0x8001};
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    std::shared_ptr<tx_subscribe_info> info2 = std::make_shared<tx_subscribe_info>();
    info2->state                             = e_subscriber_state::PENDING;
    info2->service_id                        = expected_service_id;
    info2->instance_id                       = expected_instance_id;
    info2->eventgroup                        = expected_eventgroup_id + 1;
    info2->major                             = expected_major_version;
    info2->rx_event_list[expected_event_id]  = nullptr;

    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->tcp.src.addr          = "192.168.0.1";
    route_info->tcp.src.port          = 123;
    route_info->tcp.dst.addr          = "192.168.0.2";
    route_info->tcp.dst.port          = 456;
    endpoint_t mcast_endpoint         = std::make_pair(0xe0e0e0e1, 0x7000);

    // Set subscribe state handler
    bool is_subscribe_state_handler_invoked = false;
    sub_state_handler_t subscribe_handler   = [&is_subscribe_state_handler_invoked](
                                                                                  service_id_t,
                                                                                  instance_id_t,
                                                                                  major_version_t,
                                                                                  event_id_t,
                                                                                  bool) {
        is_subscribe_state_handler_invoked = true;
    };

    // Register subscription state handler
    m_app_gw->register_subscriptionstate_handler(expected_service_id, expected_instance_id, expected_major_version, expected_event_id, subscribe_handler);
    auto subscribe_result = m_someip_map_handler.get_subscriptionstate_handler(expected_service_id,
                                                                               expected_instance_id,
                                                                               expected_major_version,
                                                                               expected_event_id);

    // Check subscription state handler result
    EXPECT_NE(subscribe_result, nullptr);

    // Add route info to map
    m_someip_map_handler.add_tx_request_route(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              route_info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id + 1,
                                          expected_major_version,
                                          expected_event_id,
                                          info2);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_ack(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id + 1,
                                                  mcast_endpoint,
                                                  false));

    is_subscribe_state_handler_invoked = false;
    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(expected_service_id,
                                                   expected_instance_id,
                                                   expected_major_version,
                                                   expected_eventgroup_id));

    // Check if magic_cookie was sent
    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Get tx subscribe
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_TRUE(magic_cookie_sent);
    EXPECT_EQ(nullptr, event_info);

    // Check if subscribe state handler is invoked
    EXPECT_FALSE(is_subscribe_state_handler_invoked);
}

///
/// @brief Tests change of client subscription nack status when event list is empty
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
/// - magic_cookie_sent is true
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackEventListEmpty)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = true;
    bool magic_cookie_sent                          = true;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;

    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->tcp.src.addr          = "192.168.0.1";
    route_info->tcp.src.port          = 123;
    route_info->tcp.dst.addr          = "192.168.0.2";
    route_info->tcp.dst.port          = 456;

    // Add route info to map
    m_someip_map_handler.add_tx_request_route(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              route_info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Callback function for subscription state handler
    sub_state_handler_t subscribe_cbk = [&actual_service_id,
                                         &actual_instance_id,
                                         &actual_major_version,
                                         &actual_event_id,
                                         &is_subscribed](service_id_t service_id,
                                                         instance_id_t instance_id,
                                                         major_version_t major_version,
                                                         event_id_t event_id,
                                                         bool subscribed) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_event_id      = event_id;
        is_subscribed        = subscribed;
    };

    // Add subscription state handler
    m_someip_map_handler.add_subscriptionstate_handler(expected_service_id,
                                                       expected_instance_id,
                                                       expected_major_version,
                                                       expected_event_id,
                                                       subscribe_cbk);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(expected_service_id,
                                                   expected_instance_id,
                                                   expected_major_version,
                                                   expected_eventgroup_id));

    // Check if magic_cookie was sent
    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Get tx subscribe
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_TRUE(magic_cookie_sent);
    EXPECT_EQ(nullptr, event_info);
}

///
/// @brief Tests change of client subscription nack status when subscription state cbk is not registered
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
/// - magic_cookie_sent is false
///
TEST_F(ApplicationGatewaySubscribeTest, OnRxSubscribeNackSubsStateNotRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id          = 0x0001;
    const instance_id_t expected_instance_id        = 0x0002;
    const eventgroup_id_t expected_eventgroup_id    = 0x0003;
    const major_version_t expected_major_version    = 0x04;
    const event_id_t expected_event_id              = 0x0005;
    bool is_subscribed                              = true;
    bool magic_cookie_sent                          = true;
    m_app_gw->m_someip_handler->m_magic_cookie_sent = false;

    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    major_version_t actual_major_version = 0x00;
    event_id_t actual_event_id           = 0x00;
    minor_version_t actual_minor_version = 0x000000000;

    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::PENDING;
    info->service_id                        = expected_service_id;
    info->instance_id                       = expected_instance_id;
    info->eventgroup                        = expected_eventgroup_id;
    info->major                             = expected_major_version;
    info->rx_event_list[expected_event_id]  = nullptr;

    tx_request_route_ptr_t route_info = std::make_shared<tx_request_route_s>();
    route_info->tcp.src.addr          = "192.168.0.1";
    route_info->tcp.src.port          = 123;
    route_info->tcp.dst.addr          = "192.168.0.2";
    route_info->tcp.dst.port          = 456;

    // Add route info to map
    m_someip_map_handler.add_tx_request_route(expected_service_id,
                                              expected_eventgroup_id,
                                              expected_major_version,
                                              route_info);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(expected_service_id,
                                          expected_instance_id,
                                          expected_eventgroup_id,
                                          expected_major_version,
                                          expected_event_id,
                                          info);

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->on_rx_subscribe_nack(expected_service_id,
                                                   expected_instance_id,
                                                   expected_major_version,
                                                   expected_eventgroup_id));

    // Check if magic_cookie was sent
    magic_cookie_sent = m_app_gw->m_someip_handler->is_magic_cookie_sent();

    // Get tx subscribe
    auto event_info = m_someip_map_handler.get_tx_subscribe(expected_service_id,
                                                            expected_instance_id,
                                                            expected_eventgroup_id,
                                                            expected_major_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_event_id, actual_event_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(magic_cookie_sent);
    EXPECT_EQ(nullptr, event_info);
}

///
/// @brief Tests that application_gateway::initialize_subscribe_endpoints does not throw an exception
///         when protocol type is udp
///
/// Expected:
/// - no exception is thrown
/// - eventgroup_info->endpoints.udp.first is equal to src_add (192.168.0.20)
/// - eventgroup_info->endpoints.udp.second is equal to src_ports.udp_port (0x8000)
/// - endpoints map is not empty()
///
TEST_F(ApplicationGatewaySubscribeTest, InitializeSubscribeEndpointsProtocolTypeIsUdp)
{
    // Initialize variables
    service_id_t service_id   = 0x0063;
    instance_id_t instance_id = 0x0019;
    ara::core::String src_add = "192.168.0.20";

    source_endpoint_s src_ports;
    src_ports.ip_addr  = src_add;
    src_ports.tcp_port = 0x7000;
    src_ports.udp_port = 0x8000;

    source_endpoint_s dst_add;
    dst_add.ip_addr  = "192.168.1.10";
    dst_add.tcp_port = 0x7500;
    dst_add.udp_port = 0x8500;

    static_sd_config_s static_sd_config;
    static_sd_config.src_ip_addr           = src_ports;
    static_sd_config.src_multicast_ip_addr = std::make_pair("224.224.244.225", 0x9000);
    static_sd_config.dst_addresses.push_back(dst_add);

    protocol_type transport_protocol                     = protocol_type::UDP;
    std::shared_ptr<service_instance_config_s> r_service = std::make_shared<service_instance_config_s>();
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    r_service->vlans.push_back(vlan);

    eventgroup_info->state       = e_subscriber_state::PENDING;
    eventgroup_info->service_id  = service_id;
    eventgroup_info->instance_id = instance_id;
    eventgroup_info->major       = 0x001;
    eventgroup_info->eventgroup  = 0x01;

    r_service->service_id           = service_id;
    r_service->instance_id          = instance_id;
    r_service->vlans[0].src_ports   = src_ports;
    r_service->static_sd_config     = static_sd_config;
    r_service->static_sd_enabled    = false;
    r_service->vlans[0].src_address = src_add;

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->initialize_subscribe_endpoints(transport_protocol, r_service, endpoints, eventgroup_info));

    // Assertion
    EXPECT_EQ(eventgroup_info->endpoints.udp.first, src_add);
    EXPECT_EQ(eventgroup_info->endpoints.udp.second, src_ports.udp_port);
    EXPECT_FALSE(endpoints.empty());
}

///
/// @brief Tests that application_gateway::initialize_subscribe_endpoints does not throw an exception
///         when protocol type is tcp
///
/// Expected:
/// - no exception is thrown
/// - eventgroup_info->endpoints.tcp.first is equal to src_add (192.168.0.20)
/// - eventgroup_info->endpoints.tcp.second is equal to src_ports.tcp_port (0x8000)
/// - endpoints map is not empty()
///
TEST_F(ApplicationGatewaySubscribeTest, InitializeSubscribeEndpointsProtocolTypeIsTcp)
{
    // Initialize variables
    service_id_t service_id   = 0x0063;
    instance_id_t instance_id = 0x0019;
    ara::core::String src_add = "192.168.0.20";

    source_endpoint_s src_ports;
    src_ports.ip_addr  = src_add;
    src_ports.tcp_port = 0x7000;
    src_ports.udp_port = 0x8000;

    source_endpoint_s dst_add;
    dst_add.ip_addr  = "192.168.1.10";
    dst_add.tcp_port = 0x7500;
    dst_add.udp_port = 0x8500;

    static_sd_config_s static_sd_config;
    static_sd_config.src_ip_addr           = src_ports;
    static_sd_config.src_multicast_ip_addr = std::make_pair("224.224.244.225", 0x9000);
    static_sd_config.dst_addresses.push_back(dst_add);

    protocol_type transport_protocol                     = protocol_type::TCP;
    std::shared_ptr<service_instance_config_s> r_service = std::make_shared<service_instance_config_s>();
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    r_service->vlans.push_back(vlan);

    eventgroup_info->state       = e_subscriber_state::PENDING;
    eventgroup_info->service_id  = service_id;
    eventgroup_info->instance_id = instance_id;
    eventgroup_info->major       = 0x001;
    eventgroup_info->eventgroup  = 0x01;

    r_service->service_id           = service_id;
    r_service->instance_id          = instance_id;
    r_service->vlans[0].src_ports   = src_ports;
    r_service->static_sd_config     = static_sd_config;
    r_service->static_sd_enabled    = false;
    r_service->vlans[0].src_address = src_add;

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->initialize_subscribe_endpoints(transport_protocol, r_service, endpoints, eventgroup_info));

    // Assertion
    EXPECT_EQ(eventgroup_info->endpoints.tcp.first, src_add);
    EXPECT_EQ(eventgroup_info->endpoints.tcp.second, src_ports.tcp_port);
    EXPECT_FALSE(endpoints.empty());
}

///
/// @brief Tests that application_gateway::initialize_subscribe_endpoints does not throw an exception
///         when static sd is enabled
///
/// Expected:
/// - no exception is thrown
/// - eventgroup_info->endpoints is equal to expected_endpoints
///
TEST_F(ApplicationGatewaySubscribeTest, InitializeSubscribeEndpointsStaticSdIsEnabled)
{
    // Initialize variables
    service_id_t service_id   = 0x0063;
    instance_id_t instance_id = 0x0019;
    ara::core::String src_add = "192.168.0.20";

    source_endpoint_s src_ports;
    src_ports.ip_addr  = src_add;
    src_ports.tcp_port = 0x7000;
    src_ports.udp_port = 0x8000;

    source_endpoint_s dst_add;
    dst_add.ip_addr  = "192.168.1.10";
    dst_add.tcp_port = 0x7500;
    dst_add.udp_port = 0x8500;

    static_sd_config_s static_sd_config;
    static_sd_config.src_ip_addr           = src_ports;
    static_sd_config.src_multicast_ip_addr = std::make_pair("224.224.244.225", 0x9000);
    static_sd_config.dst_addresses.push_back(dst_add);

    protocol_type transport_protocol                     = protocol_type::UDP;
    std::shared_ptr<service_instance_config_s> r_service = std::make_shared<service_instance_config_s>();
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    r_service->vlans.push_back(vlan);

    eventgroup_info->state       = e_subscriber_state::PENDING;
    eventgroup_info->service_id  = service_id;
    eventgroup_info->instance_id = instance_id;
    eventgroup_info->major       = 0x001;
    eventgroup_info->eventgroup  = 0x01;

    r_service->service_id           = service_id;
    r_service->instance_id          = instance_id;
    r_service->vlans[0].src_ports   = src_ports;
    r_service->static_sd_config     = static_sd_config;
    r_service->static_sd_enabled    = true;
    r_service->vlans[0].src_address = src_add;

    ip_endpoint_t tcp       = std::make_pair("192.168.0.20", 0x7000);
    ip_endpoint_t udp       = std::make_pair("192.168.0.20", 0x8000);
    ip_endpoint_t multicast = std::make_pair("224.224.244.225", 0x9000);

    event_endpoint_s expected_endpoints;
    expected_endpoints.tcp       = tcp;
    expected_endpoints.udp       = udp;
    expected_endpoints.multicast = multicast;

    // Expect that no exception is thrown
    EXPECT_NO_THROW(m_app_gw->initialize_subscribe_endpoints(transport_protocol, r_service, endpoints, eventgroup_info));

    // Assertion
    EXPECT_EQ(eventgroup_info->endpoints, expected_endpoints);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
