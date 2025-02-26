#include "gtest/gtest.h"
#include <gmock/gmock.h>

#define private public
#include "application_gateway.h"
#undef private

#include "thread_pool.h"

#include <functional>
#include <memory>
#include <vector>

namespace ara
{
namespace com
{
namespace someip
{
thread_pool m_thr_pool;

namespace testing
{
class ApplicationGatewayTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize Threads
        config_manager& cfg_mgr   = config_manager::get_instance();
        cfg_mgr.empty_config_flag = false;
        m_thr_pool.set_max_size(10, 5);
    }
    virtual void TearDown() override
    {
        // Stop Thread
        m_thr_pool.stop();
        m_someip_map_handler.clear_all_someip_maps();
    }
};

///
/// @brief Helper function for initializing config
///
void init_service_instance_config(std::shared_ptr<service_instance_config_s> config)
{
    // Initialize service, instance, and major ver
    config->service_id          = 0x0063;
    config->instance_id         = 0x0013;
    config->major_version.value = 0x0001;

    // Initialize Source Endpoint Config
    config->src_addresses.emplace_back("192.168.1.10");
    config->src_ports.tcp_port = 5000;
    config->src_ports.udp_port = 6000;

    // Initialize Static SD Config
    config->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    config->static_sd_config.src_ip_addr.tcp_port = 5000;
    config->static_sd_config.src_ip_addr.udp_port = 6000;

    source_endpoint_s dst_endpoint;
    dst_endpoint.ip_addr  = "192.168.1.20";
    dst_endpoint.tcp_port = 5001;
    dst_endpoint.udp_port = 6001;
    config->static_sd_config.dst_addresses.emplace_back(dst_endpoint);

    // Add Methods in Config
    config->methods.emplace(0x0001, std::make_shared<method_config_s>());
    config->methods.emplace(0x0002, std::make_shared<method_config_s>());
}

///
/// @brief Tests for application_gateway::send_message()
///         executes correctly
///
/// Expected:
/// - actual_output and expected_output are equal
///
TEST_F(ApplicationGatewayTest, SendMessageSuccessful)
{
    // Initialize expected bool output for Test Case Execution
    bool expected_output = true;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    bool actual_output = app_gw->send_message(std::make_shared<message_impl>());

    // Check actual output and expected output
    EXPECT_EQ(actual_output, expected_output);
}

///
/// @brief Test  for application_gateway::load_static_config()
///        when maps are empty
///
/// Expected:
/// - Tx Offer Map size is
/// - Rx Request Route Map size is 0
/// - Tx Route Event Map size is
/// - Rx Subscribe Map size is 0
/// - Rx Offer Map size is 0
/// - Tx Request Route Map size is 0
///
TEST_F(ApplicationGatewayTest, LoadStaticConfigMapsEmpty)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set Config Manager Maps to Empty
    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = true;

    // Execute Test
    app_gw->load_static_config();

    // get tx offer map
    tx_offer_map_t tx_offer_map = m_someip_map_handler.get_tx_offer_map();

    // get rx request route map
    rx_request_route_map_t rx_request_route_map = m_someip_map_handler.get_rx_request_route_map();

    // get tx route event map
    tx_route_event_map_t tx_route_event_map = m_someip_map_handler.get_tx_route_event_map();

    // get rx subscribe
    rx_subscribe_map_t rx_subscribe_map = m_someip_map_handler.get_rx_subscribe_map();

    // get rx offer map
    rx_offer_map_t rx_offer_map = m_someip_map_handler.get_rx_offer_map(0x1, 0x1, 0x1, 0x1);

    // get tx request route map
    tx_request_route_map_t tx_request_route_map = m_someip_map_handler.get_tx_request_route_map();

    // Tx offer Map size should be 0
    EXPECT_EQ((std::size_t)(0), tx_offer_map.size());

    // Rx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), rx_request_route_map.size());

    // Tx route event Map size should be 0
    EXPECT_EQ((std::size_t)(0), tx_route_event_map.size());

    // Rx Subscribe Map size should be 0
    EXPECT_EQ((std::size_t)(0), rx_subscribe_map.size());

    // Rx offer Map size should be 0
    EXPECT_EQ((std::size_t)(0), rx_offer_map.size());

    // Tx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), tx_request_route_map.size());
}

///
/// @brief Test  for application_gateway::load_static_config()
///        when maps are not empty
///
/// Expected:
/// - Tx Offer Map has an entry for service (0x0063),
///   instance (0x0013), major (0x0001), minor (0x0001)
/// - Rx Request Map has an entry for the input service (0x0063),
///   major version (0x0001), TCP (5000) and UDP (6000), and
///   source ip (102.168.1.10)
/// - Tx Route Event Map has an entry for the input service (0x0063),
///   instance (0x00013), event (0x8001)
/// - Rx Subscribe Map has an entry for the input service (0x0063),
///   instance (0x00013), eventgroup (0x8001)
/// - Rx Offer Map has an entry for the input service (0x0063),
///   instance (0x00013), major (0x0001)
/// - Tx Request Route Map has an entry for the input service (0x0063),
///   instance (0x00013), major (0x0001)
///
TEST_F(ApplicationGatewayTest, LoadStaticConfigMapsNotEmpty)
{
    // Declare Input parameters
    service_id_t service_id    = 0x0063;
    instance_id_t instance_id  = 0x0013;
    major_version_t major_ver  = 0x0001;
    minor_version_t minor_ver  = 0x0001;
    event_id_t event_id        = 0x8001;
    eventgroup_id_t eventgroup = 0x0001;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Set Config Manager Maps to Not Empty
    config_manager& cfg_mgr   = config_manager::get_instance();
    cfg_mgr.empty_config_flag = false;

    // Execute Test
    app_gw->load_static_config();

    // Set TCP route for checking (defined in config)
    ip_endpoint_sock_s tcp_src;
    tcp_src.addr = "192.168.1.10";
    tcp_src.port = 5000;

    // Set UDP route for checking (defined in config)
    ip_endpoint_sock_s udp_src;
    udp_src.addr = "192.168.1.10";
    udp_src.port = 6000;

    // Tx offer Map should return true
    EXPECT_TRUE(m_someip_map_handler.get_tx_offer(service_id, instance_id, major_ver));

    // Rx Request Map should have an entry for TCP route
    EXPECT_NE(nullptr, m_someip_map_handler.get_rx_request_route(tcp_src, true, service_id, major_ver));

    // Rx Request Map should have an entry for UDP route
    EXPECT_NE(nullptr, m_someip_map_handler.get_rx_request_route(udp_src, false, service_id, major_ver));

    // Tx route event Map should not return nullptr
    EXPECT_NE(nullptr, m_someip_map_handler.get_tx_route_event(service_id, instance_id, major_ver, event_id));

    // Rx Subscribe Map should return true
    EXPECT_TRUE(m_someip_map_handler.get_rx_subscribe(service_id, instance_id, eventgroup));

    // Rx offer Map should return true
    EXPECT_FALSE(m_someip_map_handler.get_rx_offer(service_id, instance_id, major_ver, minor_ver).empty());

    // Tx Request Map should not return nullptr
    EXPECT_NE(nullptr, m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_ver));
}

///
/// @brief Test  for application_gateway::add_tx_request_route()
///        when config is null
///
/// Expected:
/// - Tx Request Map size is 0
/// - someip_handler::init_multicast should not be invoked
///
/// This test case is DISABLED
/// Reason: if config is nullptr application_gateway::add_tx_request_route()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_AddTxRequestRouteConfigNull)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize someip_handler
    std::shared_ptr<someip_handler> smp_handler = std::make_shared<someip_handler>();

    // Execute Test
    app_gw->add_tx_request_route(nullptr,
                                 std::make_shared<ip_endpoint_sock_s>(),
                                 std::make_shared<ip_endpoint_sock_s>());

    // get tx request route map
    tx_request_route_map_t tx_request_route_map = m_someip_map_handler.get_tx_request_route_map();

    // Tx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), tx_request_route_map.size());

    // Check init multicast
    EXPECT_FALSE(smp_handler->is_init_multicast());
}

///
/// @brief Test  for application_gateway::add_tx_request_route()
///        when config is not null but Routes are null
///
/// Expected:
/// - Tx Request Map size is 0
/// - someip_handler::init_multicast should not be invoked
///
/// This test case is DISABLED
/// Reason: if routes are a nullptr application_gateway::add_tx_request_route()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_AddTxRequestRouteConfigNotNullButRoutesAreNull)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize someip_handler
    std::shared_ptr<someip_handler> smp_handler = std::make_shared<someip_handler>();

    // Execute Test
    app_gw->add_tx_request_route(std::make_shared<service_instance_config_s>(), nullptr, nullptr);

    // get tx request route map
    tx_request_route_map_t tx_request_route_map = m_someip_map_handler.get_tx_request_route_map();

    // Tx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), tx_request_route_map.size());

    // Check init multicast
    EXPECT_FALSE(smp_handler->is_init_multicast());
}

///
/// @brief Test  for application_gateway::add_tx_request_route()
///        when config is not null but Routes are Empty
///
/// Expected:
/// - Tx Request Map size is 0
/// - someip_handler::init_multicast should not be invoked
///
TEST_F(ApplicationGatewayTest, AddTxRequestRouteConfigRoutesAreEmpty)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->add_tx_request_route(std::make_shared<service_instance_config_s>(),
                                 std::make_shared<ip_endpoint_sock_s>(),
                                 std::make_shared<ip_endpoint_sock_s>());

    // get tx request route map
    tx_request_route_map_t tx_request_route_map = m_someip_map_handler.get_tx_request_route_map();

    // Tx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), tx_request_route_map.size());

    // Check init multicast
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_multicast());
}

///
/// @brief Test  for application_gateway::add_tx_request_route()
///        when config is not null and TCP and UDP is set
///
/// Expected:
/// - Tx Request Map has an entry for the input service (0x0063),
///   instance ID (0x0013) and major version (0x0001)
/// - someip_handler::init_multicast should not be invoked
///
TEST_F(ApplicationGatewayTest, AddTxRequestRouteConfigRoutesNotEmpty)
{
    // Declare Input parameters
    service_id_t service_id   = 0x0063;
    instance_id_t instance_id = 0x0013;
    major_version_t major_ver = 0x0001;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    init_service_instance_config(config);

    // Initialize TCP route
    std::shared_ptr<ip_endpoint_sock_s> tcp_route = std::make_shared<ip_endpoint_sock_s>();
    tcp_route->addr                               = "192.168.1.20";
    tcp_route->port                               = 5001;

    // Initialize UDP route
    std::shared_ptr<ip_endpoint_sock_s> udp_route = std::make_shared<ip_endpoint_sock_s>();
    udp_route->addr                               = "192.168.1.20";
    udp_route->port                               = 6001;

    // Execute Test
    app_gw->add_tx_request_route(config, tcp_route, udp_route);

    // Tx Request Map should not return nullptr
    EXPECT_NE(nullptr, m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_ver));

    // Check init multicast
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_multicast());

    // clean up
    m_someip_map_handler.clear_all_someip_maps();
}

///
/// @brief Test  for application_gateway::add_tx_request_route()
///        when static sd is enabled and multicast is set
///
/// Expected:
/// - Tx Request Map has an entry for the input service (0x0063),
///   instance ID (0x0013) and major version (0x0001)
/// - someip_handler::init_multicast should be invoked
///
TEST_F(ApplicationGatewayTest, AddTxRequestRouteConfigStaticMulticast)
{
    // Declare Input parameters
    service_id_t service_id   = 0x0063;
    instance_id_t instance_id = 0x0013;
    major_version_t major_ver = 0x0001;
    minor_version_t minor_ver = 0x0000;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    init_service_instance_config(config);

    // Enable Static SD enabled
    config->static_sd_enabled = true;

    // Initialize Multicast Endpoint
    config->static_sd_config.src_multicast_ip_addr.first  = "255.255.255.254";
    config->static_sd_config.src_multicast_ip_addr.second = 30609;

    // Initialize TCP route
    std::shared_ptr<ip_endpoint_sock_s> tcp_route = std::make_shared<ip_endpoint_sock_s>();
    tcp_route->addr                               = "192.168.1.20";
    tcp_route->port                               = 5001;

    // Initialize UDP route
    std::shared_ptr<ip_endpoint_sock_s> udp_route = std::make_shared<ip_endpoint_sock_s>();
    udp_route->addr                               = "192.168.1.20";
    udp_route->port                               = 6001;

    // Execute Test
    app_gw->add_tx_request_route(config, tcp_route, udp_route);

    // Tx Request Map should not return nullptr
    EXPECT_NE(nullptr, m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_ver));

    // Check init multicast
    EXPECT_TRUE(app_gw->m_someip_handler->is_init_multicast());

    // clean up
    m_someip_map_handler.clear_all_someip_maps();
}

///
/// @brief Test  for application_gateway::add_rx_request_route()
///        when config is null
///
/// Expected:
/// - Rx Request Map size is 0
///
/// This test case is DISABLED
/// Reason: if config is nullptr application_gateway::add_rx_request_route()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_AddRxRequestRouteConfigNull)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->add_rx_request_route(nullptr);

    // get rx request route map
    rx_request_route_map_t rx_request_route_map = m_someip_map_handler.get_rx_request_route_map();

    // Rx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), rx_request_route_map.size());
}

///
/// @brief Test  for application_gateway::add_rx_request_route()
///        when config is Empty
///
/// Expected:
/// - Rx Request Map size is 0
///
/// This test case is DISABLED
/// Reason: the routes are still added in map even if config is Empty
///         because the checking is lacking Method for testing
///         should add checking if ***_routes are not Empty
///
TEST_F(ApplicationGatewayTest, DISABLED_AddRxRequestRouteConfigEmpty)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->add_rx_request_route(std::make_shared<service_instance_config_s>());

    // get rx request route map
    rx_request_route_map_t rx_request_route_map = m_someip_map_handler.get_rx_request_route_map();

    // Rx Request Map size should be 0
    EXPECT_EQ((std::size_t)(0), rx_request_route_map.size());
}

///
/// @brief Test  for application_gateway::add_rx_request_route()
///        when config TCP and UDP is set
///
/// Expected:
/// - Rx Request Map has an entry for the input service (0x0063),
///   major version (0x0001), TCP (5000) and UDP (6000), and
///   source ip (102.168.1.10)
///
TEST_F(ApplicationGatewayTest, AddRxRequestRouteConfigNotEmpty)
{
    // Declare Input parameters
    service_id_t service_id   = 0x0063;
    major_version_t major_ver = 0x0001;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    init_service_instance_config(config);

    // Execute Test
    app_gw->add_rx_request_route(config);

    // Set TCP route for checking (defined in config)
    ip_endpoint_sock_s tcp_src;
    tcp_src.addr = "192.168.1.10";
    tcp_src.port = 5000;

    // Set UDP route for checking (defined in config)
    ip_endpoint_sock_s udp_src;
    udp_src.addr = "192.168.1.10";
    udp_src.port = 6000;

    // Rx Request Map should have an entry for TCP route
    EXPECT_NE(nullptr, m_someip_map_handler.get_rx_request_route(tcp_src, true, service_id, major_ver));

    // Rx Request Map should have an entry for UDP route
    EXPECT_NE(nullptr, m_someip_map_handler.get_rx_request_route(udp_src, false, service_id, major_ver));

    // clean up
    m_someip_map_handler.clear_all_someip_maps();
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when Config is Nullptr
///
/// Expected:
/// - expected_route and actual_route are both empty
///
/// This test case is DISABLED
/// Reason: if config is nullptr application_gateway::set_tx_route_info()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_SetTxRouteInfoConfigNull)
{
    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_route_info(nullptr,
                              actual_route,
                              std::make_shared<ip_endpoint_sock_s>(),
                              std::make_shared<ip_endpoint_sock_s>());

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route->tcp.src.addr, actual_route->tcp.src.addr);
    EXPECT_EQ(expected_route->tcp.src.port, actual_route->tcp.src.port);
    EXPECT_EQ(expected_route->tcp.dst.addr, actual_route->tcp.dst.addr);
    EXPECT_EQ(expected_route->tcp.dst.port, actual_route->tcp.dst.port);

    // Check actual output and expected output for UDP
    EXPECT_EQ(expected_route->udp.src.addr, actual_route->udp.src.addr);
    EXPECT_EQ(expected_route->udp.src.port, actual_route->udp.src.port);
    EXPECT_EQ(expected_route->udp.dst.addr, actual_route->udp.dst.addr);
    EXPECT_EQ(expected_route->udp.dst.port, actual_route->udp.dst.port);
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when route is a nullptr
///
/// Expected:
/// - expected_route and actual_route are both null
///
/// This test case is DISABLED
/// Reason: if route is nullptr application_gateway::set_tx_route_info()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_SetTxRouteInfoRouteNull)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Set Config Static Enabled to True
    config->static_sd_enabled = true;

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = nullptr;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = nullptr;

    // Execute Test
    app_gw->set_tx_route_info(config,
                              actual_route,
                              std::make_shared<ip_endpoint_sock_s>(),
                              std::make_shared<ip_endpoint_sock_s>());

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route, actual_route);
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when DST Endpoints are null
///
/// Expected:
/// - expected_route and actual_route are both empty
///
TEST_F(ApplicationGatewayTest, SetTxRouteInfoStaticDisabledEndpointsNull)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Set Config Static Enabled to True
    config->static_sd_enabled = false;

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_route_info(config, actual_route, nullptr, nullptr);

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route->tcp.src.addr, actual_route->tcp.src.addr);
    EXPECT_EQ(expected_route->tcp.src.port, actual_route->tcp.src.port);
    EXPECT_EQ(expected_route->tcp.dst.addr, actual_route->tcp.dst.addr);
    EXPECT_EQ(expected_route->tcp.dst.port, actual_route->tcp.dst.port);

    // Check actual output and expected output for UDP
    EXPECT_EQ(expected_route->udp.src.addr, actual_route->udp.src.addr);
    EXPECT_EQ(expected_route->udp.src.port, actual_route->udp.src.port);
    EXPECT_EQ(expected_route->udp.dst.addr, actual_route->udp.dst.addr);
    EXPECT_EQ(expected_route->udp.dst.port, actual_route->udp.dst.port);
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when Static is Enabled and Config is Empty
///
/// Expected:
/// - expected_route and actual_route are both empty
///
TEST_F(ApplicationGatewayTest, SetTxRouteInfoStaticEnabledAndConfigEmpty)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Set Config Static Enabled to True
    config->static_sd_enabled = true;

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_route_info(config,
                              actual_route,
                              std::make_shared<ip_endpoint_sock_s>(),
                              std::make_shared<ip_endpoint_sock_s>());

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route->tcp.src.addr, actual_route->tcp.src.addr);
    EXPECT_EQ(expected_route->tcp.src.port, actual_route->tcp.src.port);
    EXPECT_EQ(expected_route->tcp.dst.addr, actual_route->tcp.dst.addr);
    EXPECT_EQ(expected_route->tcp.dst.port, actual_route->tcp.dst.port);

    // Check actual output and expected output for UDP
    EXPECT_EQ(expected_route->udp.src.addr, actual_route->udp.src.addr);
    EXPECT_EQ(expected_route->udp.src.port, actual_route->udp.src.port);
    EXPECT_EQ(expected_route->udp.dst.addr, actual_route->udp.dst.addr);
    EXPECT_EQ(expected_route->udp.dst.port, actual_route->udp.dst.port);
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when Static is Enabled and Config is Not Empty
///
/// Expected:
/// - expected_route and actual_route are equal
///
TEST_F(ApplicationGatewayTest, SetTxRouteInfoStaticEnabledAndConfigIsNotEmpty)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Set Config Static Enabled to True
    config->static_sd_enabled = true;

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    expected_route->tcp.src.addr = "192.168.1.10";
    expected_route->tcp.src.port = 5000;
    expected_route->tcp.dst.addr = "192.168.1.20";
    expected_route->tcp.dst.port = 5001;

    expected_route->udp.src.addr = "192.168.1.10";
    expected_route->udp.src.port = 6000;
    expected_route->udp.dst.addr = "192.168.1.20";
    expected_route->udp.dst.port = 6001;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_route_info(config,
                              actual_route,
                              std::make_shared<ip_endpoint_sock_s>(),
                              std::make_shared<ip_endpoint_sock_s>());

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route->tcp.src.addr, actual_route->tcp.src.addr);
    EXPECT_EQ(expected_route->tcp.src.port, actual_route->tcp.src.port);
    EXPECT_EQ(expected_route->tcp.dst.addr, actual_route->tcp.dst.addr);
    EXPECT_EQ(expected_route->tcp.dst.port, actual_route->tcp.dst.port);

    // Check actual output and expected output for UDP
    EXPECT_EQ(expected_route->udp.src.addr, actual_route->udp.src.addr);
    EXPECT_EQ(expected_route->udp.src.port, actual_route->udp.src.port);
    EXPECT_EQ(expected_route->udp.dst.addr, actual_route->udp.dst.addr);
    EXPECT_EQ(expected_route->udp.dst.port, actual_route->udp.dst.port);
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when Static is Disabled and Config Empty
///
/// Expected:
/// - expected_route and actual_route are both empty
///
TEST_F(ApplicationGatewayTest, SetTxRouteInfoStaticDisabledAndConfigEmpty)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Set Config Static Enabled to False
    config->static_sd_enabled = false;

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_route_info(config,
                              actual_route,
                              std::make_shared<ip_endpoint_sock_s>(),
                              std::make_shared<ip_endpoint_sock_s>());

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route->tcp.src.addr, actual_route->tcp.src.addr);
    EXPECT_EQ(expected_route->tcp.src.port, actual_route->tcp.src.port);
    EXPECT_EQ(expected_route->tcp.dst.addr, actual_route->tcp.dst.addr);
    EXPECT_EQ(expected_route->tcp.dst.port, actual_route->tcp.dst.port);

    // Check actual output and expected output for UDP
    EXPECT_EQ(expected_route->udp.src.addr, actual_route->udp.src.addr);
    EXPECT_EQ(expected_route->udp.src.port, actual_route->udp.src.port);
    EXPECT_EQ(expected_route->udp.dst.addr, actual_route->udp.dst.addr);
    EXPECT_EQ(expected_route->udp.dst.port, actual_route->udp.dst.port);
}

///
/// @brief Tests for application_gateway::set_tx_route_info()
///        when Static is Disabled and Config is Defined
///
/// Expected:
/// - expected_route and actual_route are equal
///
TEST_F(ApplicationGatewayTest, SetTxRouteInfoStaticDisabledAndConfigIsNotEmpty)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Set Config Static Enabled to False
    config->static_sd_enabled = false;

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize TCP DST
    std::shared_ptr<ip_endpoint_sock_s> tcp_dst_in = std::make_shared<ip_endpoint_sock_s>();
    tcp_dst_in->addr                               = "192.168.1.20";
    tcp_dst_in->port                               = 5001;

    // Initialize UDP DST
    std::shared_ptr<ip_endpoint_sock_s> udp_dst_in = std::make_shared<ip_endpoint_sock_s>();
    udp_dst_in->addr                               = "192.168.1.20";
    udp_dst_in->port                               = 6001;

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    expected_route->tcp.src.addr = "192.168.1.10";
    expected_route->tcp.src.port = 5000;
    expected_route->tcp.dst.addr = "192.168.1.20";
    expected_route->tcp.dst.port = 5001;

    expected_route->udp.src.addr = "192.168.1.10";
    expected_route->udp.src.port = 6000;
    expected_route->udp.dst.addr = "192.168.1.20";
    expected_route->udp.dst.port = 6001;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_route_info(config, actual_route, tcp_dst_in, udp_dst_in);

    // Check actual output and expected output for TCP
    EXPECT_EQ(expected_route->tcp.src.addr, actual_route->tcp.src.addr);
    EXPECT_EQ(expected_route->tcp.src.port, actual_route->tcp.src.port);
    EXPECT_EQ(expected_route->tcp.dst.addr, actual_route->tcp.dst.addr);
    EXPECT_EQ(expected_route->tcp.dst.port, actual_route->tcp.dst.port);

    // Check actual output and expected output for UDP
    EXPECT_EQ(expected_route->udp.src.addr, actual_route->udp.src.addr);
    EXPECT_EQ(expected_route->udp.src.port, actual_route->udp.src.port);
    EXPECT_EQ(expected_route->udp.dst.addr, actual_route->udp.dst.addr);
    EXPECT_EQ(expected_route->udp.dst.port, actual_route->udp.dst.port);
}

///
/// @brief Tests for application_gateway::set_tx_methods()
///        when Config is null
///
/// Expected:
/// - expected_route->methods and actual_route->methods are equal
///
/// This test case is DISABLED
/// Reason: if config is nullptr application_gateway::set_tx_methods()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_SetTxMethodsConfigNull)
{
    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_methods(nullptr, actual_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_route->methods, expected_route->methods);
}

///
/// @brief Tests for application_gateway::set_tx_methods() when
///        route is null
///
/// Expected:
/// - expected_route and actual_route are equal
///
/// This test case is DISABLED
/// Reason: if route is nullptr application_gateway::set_tx_methods()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_SetTxMethodsRouteIsNull)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = nullptr;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = nullptr;

    // Execute Test
    app_gw->set_tx_methods(config, actual_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_route, actual_route);
}

///
/// @brief Tests for application_gateway::set_tx_methods()
///        when methods is empty
///
/// Expected:
/// - expected_route->methods and actual_route->methods are equal
///
TEST_F(ApplicationGatewayTest, SetTxMethodsConfigEmpty)
{
    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_methods(std::make_shared<service_instance_config_s>(), actual_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_route->methods, actual_route->methods);
}

///
/// @brief Tests for application_gateway::set_tx_methods()
///        when methods is not empty
///
/// Expected:
/// - expected_route and actual_route are equal
///
TEST_F(ApplicationGatewayTest, SetTxMethodsConfigNotEmpty)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize expected output for Test Case Execution
    tx_request_route_ptr_t expected_route = std::make_shared<tx_request_route_s>();
    expected_route->methods.emplace(0x0001, std::make_shared<method_info_s>());
    expected_route->methods.emplace(0x0002, std::make_shared<method_info_s>());

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    tx_request_route_ptr_t actual_route = std::make_shared<tx_request_route_s>();

    // Execute Test
    app_gw->set_tx_methods(config, actual_route);

    // check expected and actual output methods size
    EXPECT_EQ(expected_route->methods.size(), actual_route->methods.size());

    // Check actual output and expected output methods
    for (const auto& method : expected_route->methods)
    {
        // check if key(method id) in expected_route->methods exists in actual_route->methods
        EXPECT_TRUE(actual_route->methods.find(method.first) != actual_route->methods.end());
    }
}

///
/// @brief Tests for application_gateway::set_rx_methods()
///        when methods is null
///
/// Expected:
/// - expected_tcp_udp_route->methods and actual_tcp_route->methods are equal
/// - expected_tcp_udp_route->methods and actual_udp_route->methods are equal
///
/// This test case is DISABLED
/// Reason: if method is nullptr application_gateway::set_rx_methods()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_SetRxMethodsConfigNull)
{
    // Initialize expected output for Test Case Execution
    rx_request_route_ptr_t expected_tcp_udp_route = std::make_shared<rx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    rx_request_route_ptr_t actual_tcp_route = std::make_shared<rx_request_route_s>();
    rx_request_route_ptr_t actual_udp_route = std::make_shared<rx_request_route_s>();

    // Execute Test
    app_gw->set_rx_methods(nullptr, actual_tcp_route, actual_udp_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_tcp_udp_route->methods, actual_tcp_route->methods);
    EXPECT_EQ(expected_tcp_udp_route->methods, actual_udp_route->methods);
}

///
/// @brief Tests for application_gateway::set_rx_methods()
///        when methods is not empty but routes are null
///
/// Expected:
/// - expected_tcp_udp_route and actual_tcp_route are equal
/// - expected_tcp_udp_route and actual_udp_route are equal
///
/// This test case is DISABLED
/// Reason: if routes are a nullptr application_gateway::set_rx_methods()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_SetRxMethodsRoutesAreNull)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize expected output for Test Case Execution
    rx_request_route_ptr_t expected_tcp_udp_route = nullptr;

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    rx_request_route_ptr_t actual_tcp_route = nullptr;
    rx_request_route_ptr_t actual_udp_route = nullptr;

    // Execute Test
    app_gw->set_rx_methods(config, actual_tcp_route, actual_udp_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_tcp_udp_route, actual_tcp_route);
    EXPECT_EQ(expected_tcp_udp_route, actual_udp_route);
}

///
/// @brief Tests for application_gateway::set_rx_methods()
///        when methods is empty
///
/// Expected:
/// - expected_tcp_udp_route->methods and actual_tcp_route->methods are equal
/// - expected_tcp_udp_route->methods and actual_udp_route->methods are equal
///
TEST_F(ApplicationGatewayTest, SetRxMethodsConfigEmpty)
{
    // Initialize expected output for Test Case Execution
    rx_request_route_ptr_t expected_tcp_udp_route = std::make_shared<rx_request_route_s>();

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    rx_request_route_ptr_t actual_tcp_route = std::make_shared<rx_request_route_s>();
    rx_request_route_ptr_t actual_udp_route = std::make_shared<rx_request_route_s>();

    // Execute Test
    app_gw->set_rx_methods(std::make_shared<service_instance_config_s>(), actual_tcp_route, actual_udp_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_tcp_udp_route->methods, actual_tcp_route->methods);
    EXPECT_EQ(expected_tcp_udp_route->methods, actual_udp_route->methods);
}

///
/// @brief Tests for application_gateway::set_rx_methods()
///        when methods is not empty
///
/// Expected:
/// - expected_tcp_udp_route->methods and actual_tcp_route->methods are equal
/// - expected_tcp_udp_route->methods and actual_udp_route->methods are equal
///
TEST_F(ApplicationGatewayTest, SetRxMethodsConfigNotEmpty)
{
    // Initialize Config
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();

    // Initialize Service Instance Config
    init_service_instance_config(config);

    // Initialize expected output for Test Case Execution
    rx_request_route_ptr_t expected_tcp_udp_route = std::make_shared<rx_request_route_s>();

    expected_tcp_udp_route->methods.emplace_back(0x0001);
    expected_tcp_udp_route->methods.emplace_back(0x0002);

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Declare actual output for Test Case Execution
    rx_request_route_ptr_t actual_tcp_route = std::make_shared<rx_request_route_s>();
    rx_request_route_ptr_t actual_udp_route = std::make_shared<rx_request_route_s>();

    // Execute Test
    app_gw->set_rx_methods(config, actual_tcp_route, actual_udp_route);

    // Check actual output and expected output
    EXPECT_EQ(expected_tcp_udp_route->methods, actual_tcp_route->methods);
    EXPECT_EQ(expected_tcp_udp_route->methods, actual_udp_route->methods);
}

///
/// @brief Tests for application_gateway::on_update_tx_request_route()
///         executes correctly when map state is Deleted and route is null
///
/// Expected:
/// - is_connection_closed() should return false
///
/// This test case is DISABLED
/// Reason: if route is nullptr application_gateway::on_update_tx_request_route()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_OnUpdateTxRequestRouteStateDeletedRouteNull)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->on_update_tx_request_route(tx_route_key_s(), nullptr, e_map_entry_state::E_DELETED);

    // check if m_someip_handler->close_connection() is not invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_connection_closed());
}

///
/// @brief Tests for application_gateway::on_update_tx_request_route()
///         executes correctly when map state is ADDED
///
/// Expected:
/// - is_connection_closed() should return false
///
TEST_F(ApplicationGatewayTest, OnUpdateTxRequestRouteStateAdded)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->on_update_tx_request_route(tx_route_key_s(),
                                       std::make_shared<tx_request_route_s>(),
                                       e_map_entry_state::E_ADDED);

    // check if smp_handler->close_connection() is not invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_connection_closed());
}

///
/// @brief Tests for application_gateway::on_update_tx_request_route()
///         executes correctly when map state is Deleted and TCP
///         and UDP route is not set
///
/// Expected:
/// - is_connection_closed() should return false
///
TEST_F(ApplicationGatewayTest, OnUpdateTxRequestRouteStateDeletedNoRoutes)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->on_update_tx_request_route(tx_route_key_s(),
                                       std::make_shared<tx_request_route_s>(),
                                       e_map_entry_state::E_DELETED);

    // check if m_someip_handler->close_connection() is not invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_connection_closed());
}

///
/// @brief Tests for application_gateway::on_update_tx_request_route()
///         executes correctly when map state is Deleted and TCP
///         and UDP route is set
///
/// Expected:
/// - is_connection_closed() should return true
///
TEST_F(ApplicationGatewayTest, OnUpdateTxRequestRouteStateDeletedWithRoutes)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize TCP and UDP routes
    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();

    route->tcp.src.addr = "192.168.1.10";
    route->tcp.src.port = 5000;

    route->udp.src.addr = "192.168.1.10";
    route->udp.src.port = 6000;

    // Execute Test
    app_gw->on_update_tx_request_route(tx_route_key_s(), route, e_map_entry_state::E_DELETED);

    // check if m_someip_handler->close_connection() is invoked
    EXPECT_TRUE(app_gw->m_someip_handler->is_connection_closed());
}

///
/// @brief Tests for application_gateway::on_update_rx_request_route()
///         executes correctly when map state is DELETED
///
/// Expected:
/// - none of the protocol is initialized (all false)
///
TEST_F(ApplicationGatewayTest, OnUpdateRxRequestRouteStateDeleted)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->on_update_rx_request_route(rx_route_key_s(),
                                       std::make_shared<rx_request_route_s>(),
                                       e_map_entry_state::E_DELETED);

    // check if all initializition of protocol were invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_tcp());
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_udp());
}

///
/// @brief Tests for application_gateway::on_update_rx_request_route()
///         executes correctly when map state is Added
///         and TCP key is set but route is null
///
/// Expected:
/// - none of the protocol is initialized (all false)
///
/// This test case is DISABLED
/// Reason: if route is nullptr application_gateway::on_update_rx_request_route()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_OnUpdateRxRequestRouteStateAddedTCPRouteNull)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize TCP route key
    rx_route_key_s key;
    key.addr        = "192.168.1.10";
    key.port        = 5000;
    key.is_reliable = true;

    // Execute Test
    app_gw->on_update_rx_request_route(key, nullptr, e_map_entry_state::E_ADDED);

    // check if all initializition of protocol were invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_tcp());
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_udp());
}

///
/// @brief Tests for application_gateway::on_update_rx_request_route()
///         executes correctly when map state is Added
///         and UDP key is set but route is null
///
/// Expected:
/// - none of the protocol is initialized (all false)
///
/// This test case is DISABLED
/// Reason: if route is nullptr application_gateway::on_update_rx_request_route()
///         will run into a segfault
///
TEST_F(ApplicationGatewayTest, DISABLED_OnUpdateRxRequestRouteStateAddedUDPRouteNull)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize TCP route key
    rx_route_key_s key;
    key.addr        = "192.168.1.10";
    key.port        = 6000;
    key.is_reliable = false;

    // Execute Test
    app_gw->on_update_rx_request_route(key, nullptr, e_map_entry_state::E_ADDED);

    // check if all initializition of protocol were invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_tcp());
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_udp());
}

///
/// @brief Tests for application_gateway::on_update_rx_request_route()
///         executes correctly when map state is Added and
///         TCP only is Set
///
/// Expected:
/// - TCP is initialized and all other protocols are not
///
TEST_F(ApplicationGatewayTest, OnUpdateRxRequestRouteStateAddedTCP)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize TCP route key
    rx_route_key_s key;
    key.addr        = "192.168.1.10";
    key.port        = 5000;
    key.is_reliable = true;

    // Initialize TCP route
    rx_request_route_ptr_t route = std::make_shared<rx_request_route_s>();

    // Execute Test
    app_gw->on_update_rx_request_route(key, route, e_map_entry_state::E_ADDED);

    // check if all initializition of protocol were invoked
    EXPECT_TRUE(app_gw->m_someip_handler->is_init_tcp());
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_udp());

    // re-initialize static members
    app_gw->m_someip_handler->init();
}

///
/// @brief Tests for application_gateway::on_update_rx_request_route()
///         executes correctly when map state is Added and
///         UDP only is Set
///
/// Expected:
/// - UDP is initialized and all other protocols are not
///
TEST_F(ApplicationGatewayTest, OnUpdateRxRequestRouteStateAddedUDP)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize TCP route key
    rx_route_key_s key;
    key.addr        = "192.168.1.10";
    key.port        = 6000;
    key.is_reliable = false;

    // Initialize TCP route
    rx_request_route_ptr_t route = std::make_shared<rx_request_route_s>();

    // Execute Test
    app_gw->on_update_rx_request_route(key, route, e_map_entry_state::E_ADDED);

    // check if all initializition of protocol were invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_tcp());
    EXPECT_TRUE(app_gw->m_someip_handler->is_init_udp());

    // re-initialize static members
    app_gw->m_someip_handler->init();
}

///
/// @brief Tests for application_gateway::on_update_rx_request_route()
///         executes correctly when map state is Added and
///         No protocol is set
///
/// Expected:
/// - none of the protocol is initialized (all false)
///
TEST_F(ApplicationGatewayTest, OnUpdateRxRequestRouteStateAddedNoProtocol)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Execute Test
    app_gw->on_update_rx_request_route(rx_route_key_s(),
                                       std::make_shared<rx_request_route_s>(),
                                       e_map_entry_state::E_ADDED);

    // check if all initializition of protocol were invoked
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_tcp());
    EXPECT_FALSE(app_gw->m_someip_handler->is_init_udp());
}

///
/// @brief Tests that application_gateway::register_message_handler() adds the message handler
/// to the map and that application_gateway::unregister_message_handler() deletes the message handler
/// from the map
///
/// Expected:
/// - nullptr is not returned by get_message_handler after register_message_handler is invoked
/// - nullptr is returned by get_message_handler after unregister_message_handler is invoked
///
TEST_F(ApplicationGatewayTest, RegisterUnregisterMessageHandlerValidValues)
{
    // Initialize Handler Keys
    const service_id_t service_id{0x1};
    const instance_id_t instance_id{0x1};
    const method_id_t method_id{0x1};
    const major_version_t major{0x1};
    const e_serializer serializer{e_serializer::E_SOMEIP};
    message_handler_t handler = [](std::shared_ptr<message>) {};

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Register message handler
    app_gw->register_message_handler(service_id, instance_id, method_id, major, handler);

    auto result = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major, serializer);

    // Check handler result
    EXPECT_NE(result.first, nullptr);

    // Unregister message handler
    app_gw->unregister_message_handler(service_id, instance_id, method_id, major);

    result = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major, serializer);

    // Check handler result
    EXPECT_EQ(result.first, nullptr);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Tests that invoke_msg_handler will not throw any exceptions when either the msg is equal to nullptr or when
/// message handler was not set
///
/// Expected:
/// - invoke_msg_handler will not throw any exceptions
///
TEST_F(ApplicationGatewayTest, InvokeMsgHandlerMsgAndHandlerIsNullptr)
{
    // Test Parameters
    const uint8_t run_count{2};
    const std::shared_ptr<message> msg[run_count]{nullptr, std::make_shared<message_impl>()};
    const e_serializer serializer{e_serializer::E_SOMEIP};

    for (uint8_t run_idx = 0; run_idx < run_count; run_idx++)
    {
        // Declare application_gateway instance
        std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

        // Call invoke_msg_handler function and expect no exceptions will be thrown
        EXPECT_NO_THROW(app_gw_ptr->invoke_msg_handler(msg[run_idx], serializer));

        // Perform clean-up
        app_gw_ptr.reset();
    }
}

///
/// @brief Tests that invoke_msg_handler will successfully invoke the message handler and update the availability status
/// of affected method/event for both E_SOMEIP and E_SIGNALBASED serializers
///
/// Expected:
/// - invoke_msg_handler will not throw any exceptions
/// - msg passed to msg_handler is equivalent to msg passed to invoke_msg_handler
/// - availability of method is updated and is equal to TRUE
///
TEST_F(ApplicationGatewayTest, InvokeMsgHandlerSuccess)
{
    // Test Parameters
    const uint8_t serializer_count{2};
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const method_id_t method_ids[serializer_count]{0x0bb8, 0x8001};
    const major_version_t major{0x01};
    const e_serializer serializers[serializer_count]{e_serializer::E_SOMEIP, e_serializer::E_SIGNALBASED};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call invoke_msg handler for E_SOMEIP and E_SIGNALBASED
    for (uint8_t idx = 0; idx < serializer_count; idx++)
    {
        const e_serializer serializer = serializers[idx];
        const method_id_t method      = method_ids[idx];

        std::shared_ptr<message> msg = std::make_shared<message_impl>();
        msg->set_service_id(service_id);
        msg->set_instance_id(instance_id);
        msg->set_method_id(method);
        msg->set_interface_version(major);

        // Add message handler
        std::shared_ptr<message> invoked_msg{nullptr};
        m_someip_map_handler.add_message_handler(service_id,
                                                 instance_id,
                                                 method,
                                                 major,
                                                 [&invoked_msg](const std::shared_ptr<message>& msg_param) {
                                                     invoked_msg = msg_param;
                                                 });
        m_someip_map_handler.set_available_handler(service_id, instance_id, method, major, serializer, false);

        // Call invoke_msg_handler function and expect no exceptions will be thrown and message handler was invoked
        EXPECT_NO_THROW(app_gw_ptr->invoke_msg_handler(msg, serializer));
        EXPECT_EQ(msg, invoked_msg);

        // Confirm that message handler is set to available
        auto handler = m_someip_map_handler.get_message_handler(service_id, instance_id, method, major, serializer);
        EXPECT_NE(handler.first, nullptr);
        EXPECT_TRUE(handler.second);
    }

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that invoke_msg_handler will not invoke the message handler when stop_handler is set to true
///
/// Expected:
/// - invoke_msg_handler will not throw any exceptions
/// - msg handler was not invoked and invoked_msg remains as nullptr
///
TEST_F(ApplicationGatewayTest, InvokeMsgHandlerStopHandlerIsTrue)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const method_id_t method_id{0x8001};
    const major_version_t major{0x01};
    const e_serializer serializer{e_serializer::E_SIGNALBASED};

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    msg->set_service_id(service_id);
    msg->set_instance_id(instance_id);
    msg->set_method_id(method_id);
    msg->set_interface_version(major);

    // Add message handler
    std::shared_ptr<message> invoked_msg{nullptr};
    m_someip_map_handler.add_message_handler(service_id,
                                             instance_id,
                                             method_id,
                                             major,
                                             [&invoked_msg](const std::shared_ptr<message>& msg_param) {
                                                 invoked_msg = msg_param;
                                             });
    m_someip_map_handler.set_available_handler(service_id, instance_id, method_id, major, serializer, false);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");
    app_gw_ptr->stop_handler                        = true;

    // Call invoke_msg_handler function and expect no exceptions will be thrown and message handler was not invoked
    EXPECT_NO_THROW(app_gw_ptr->invoke_msg_handler(msg, serializer));
    EXPECT_EQ(invoked_msg, nullptr);

    // Confirm that message handler is set to available
    auto handler = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major, serializer);
    EXPECT_NE(handler.first, nullptr);
    EXPECT_TRUE(handler.second);

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that no messages are enqueued to m_dispatch_queue if msg passed is equal to nullptr
///
/// Expected:
/// - on_message will not throw any exceptions
/// - m_dispatch_queue is empty
///
TEST_F(ApplicationGatewayTest, OnMessageMsgIsNullptr)
{
    // Test Parameters
    const e_serializer serializer{e_serializer::E_SOMEIP};

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call on_message function and expect no exceptions will be thrown and dispatch queue is empty
    EXPECT_NO_THROW(app_gw_ptr->on_message(nullptr, serializer));
    EXPECT_TRUE(app_gw_ptr->m_dispatch_queue.empty());

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that message is enqueued to m_dispatch_queue if msg passed is not equal to nullptr
///
/// Expected:
/// - on_message will not throw any exceptions
/// - m_dispatch_queue size is equal to 1
/// - data enqueued to m_dispatch_queue is equal to msg and serializer passed in on_message
///
TEST_F(ApplicationGatewayTest, OnMessageMsgEnqueued)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const method_id_t method_id{0x0bb8};
    const major_version_t major{0x01};
    const e_serializer serializer{e_serializer::E_SOMEIP};

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    msg->set_service_id(service_id);
    msg->set_instance_id(instance_id);
    msg->set_method_id(method_id);
    msg->set_interface_version(major);

    // Set config_manager dispatch queue limit
    config_manager::set_dispatch_queue_limit(static_cast<uint32_t>(5));

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call on_message function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_message(msg, serializer));

    // Check m_dispatch_queue and expect that msg was enqueued
    EXPECT_EQ(app_gw_ptr->m_dispatch_queue.size(), (std::size_t)(1));
    if (app_gw_ptr->m_dispatch_queue.size() == 1)
    {
        std::pair<std::shared_ptr<message>, e_serializer> enqueued_msg{app_gw_ptr->m_dispatch_queue.front()};
        EXPECT_EQ(enqueued_msg.first, msg);
        EXPECT_EQ(enqueued_msg.second, serializer);
    }

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that on_rx_tcp_state_request will not throw any exception
///        if service instance is not defined in configuration and ipv4 TCP endpoint
///        is not detected
///
/// Expected:
/// - on_rx_tcp_state_request will not throw any exceptions
//  - is_connected is set to false;
///
TEST_F(ApplicationGatewayTest, OnRxTcpStateRequestUninitEndpoint)
{
    // Test Parameters
    const service_id_t service_id{0xdead};
    const instance_id_t instance_id{0xbeef};
    const major_version_t major{0x1};
    bool is_connected = true;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0, 0);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call process_tcp_state_request function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_rx_tcp_state_request(service_id, instance_id, major, ipv4_endpoints, is_connected));

    EXPECT_FALSE(is_connected);
}

///
/// @brief Tests that on_rx_tcp_state_request will not throw any exception
///        server_endpoint exists but client_endpoint does not exist
///
/// Expected:
/// - on_rx_tcp_state_request will not throw any exceptions
/// - is_connected is set to false
///
TEST_F(ApplicationGatewayTest, OnRxTcpStateRequestOnlyServerEndpointExists)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x1};
    bool is_connected = true;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::UDP] = std::make_pair(0xC0A80114, 8000);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call process_tcp_state_request function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_rx_tcp_state_request(service_id, instance_id, major, ipv4_endpoints, is_connected));

    EXPECT_FALSE(is_connected);
}

///
/// @brief Tests that on_rx_tcp_state_request will not throw any exception
///        if client_endpoint exists but server_endpoint does not exist
///
/// Expected:
/// - on_rx_tcp_state_request will not throw any exceptions
/// - is_connected is set to false
///
TEST_F(ApplicationGatewayTest, OnRxTcpStateRequestOnlyClientEndpointExists)
{
    // Test Parameters
    const service_id_t service_id{0xdead};
    const instance_id_t instance_id{0xbeef};
    const major_version_t major{0x1};
    bool is_connected = true;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A8011E, 8001);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call process_tcp_state_request function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_rx_tcp_state_request(service_id, instance_id, major, ipv4_endpoints, is_connected));

    EXPECT_FALSE(is_connected);
}

///
/// @brief Tests that on_rx_tcp_state_request will not throw any exception
///        if service instance is defined in configuration and has_tcp_client
///        returns TRUE
///
/// Expected:
/// - process_tcp_state_request will not throw any exceptions
/// - is_connected is set to true
///
TEST_F(ApplicationGatewayTest, OnRxTcpStateRequestHasTcpClient)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x1};
    bool is_connected = false;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A8011E, 8001);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call process_tcp_state_request function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_rx_tcp_state_request(service_id, instance_id, major, ipv4_endpoints, is_connected));

    EXPECT_TRUE(is_connected);
}

///
/// @brief Tests that on_rx_tcp_state_request will not throw any exception
///        if service instance is defined in configuration but has_tcp_client returns FALSE
///
/// Expected:
/// - on_rx_tcp_state_request will not throw any exceptions
/// - is_connected is set to false
///
TEST_F(ApplicationGatewayTest, ProcessTcpStateRequestNoTcpClient)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x1};
    bool is_connected = true;

    ara::core::Map<protocol_type, endpoint_t> ipv4_endpoints;
    ipv4_endpoints[protocol_type::TCP] = std::make_pair(0xC0A8011F, 8001);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call process_tcp_state_request function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_rx_tcp_state_request(service_id, instance_id, major, ipv4_endpoints, is_connected));

    EXPECT_FALSE(is_connected);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to TRUE and
/// static_sd_config's src_ip_addr was not defined
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src is uninitialized
/// - tcp_src is uninitialized
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoStaticSrcIpAddrEmpty)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = true;
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;
    ip_endpoint_sock_s empty_ip_endpoint_sock;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, udp_src, tcp_src));
    // Check that udp_src and tcp_src remains uninitialized
    EXPECT_EQ(udp_src, empty_ip_endpoint_sock);
    EXPECT_EQ(tcp_src, empty_ip_endpoint_sock);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to TRUE and
/// static_sd_config's src_ip_addr is defined but port number was not defined for both tcp and udp
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src is uninitialized
/// - tcp_src is uninitialized
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoStaticUdpAndTcpPortIsZero)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = true;
    config->static_sd_config.src_ip_addr.ip_addr      = "192.168.1.10";
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;
    ip_endpoint_sock_s empty_ip_endpoint_sock;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, udp_src, tcp_src));
    // Check that udp_src and tcp_src remains uninitialized
    EXPECT_EQ(udp_src, empty_ip_endpoint_sock);
    EXPECT_EQ(tcp_src, empty_ip_endpoint_sock);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to TRUE and
/// static_sd_config's src_ip_addr and udp/tcp ports are defined
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src.addr is equal to static_sd_config.src_ip_addr.ip_addr
/// - udp_src.port is equal to static_sd_config.src_ip_addr.udp_port
/// - tcp_src.addr is equal to static_sd_config.src_ip_addr.ip_addr
/// - tcp_src.port is equal to static_sd_config.src_ip_addr.tcp_port
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoStaticUdpAndTcpPortIsSet)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = true;
    config->static_sd_config.src_ip_addr.ip_addr      = "192.168.1.10";
    config->static_sd_config.src_ip_addr.udp_port     = 6000;
    config->static_sd_config.src_ip_addr.tcp_port     = 8001;
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, tcp_src, udp_src));
    // Check that udp_src and tcp_src were set based on the values in static_sd_config
    EXPECT_EQ(udp_src.addr, config->static_sd_config.src_ip_addr.ip_addr);
    EXPECT_EQ(udp_src.port, config->static_sd_config.src_ip_addr.udp_port);
    EXPECT_EQ(tcp_src.addr, config->static_sd_config.src_ip_addr.ip_addr);
    EXPECT_EQ(tcp_src.port, config->static_sd_config.src_ip_addr.tcp_port);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to FALSE and
/// config's src_addresses vector is empty
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src is uninitialized
/// - tcp_src is uninitialized
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoDynamicSrcAddrEmpty)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = false;
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;
    ip_endpoint_sock_s empty_ip_endpoint_sock;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, udp_src, tcp_src));
    // Check that udp_src and tcp_src remains uninitialized
    EXPECT_EQ(udp_src, empty_ip_endpoint_sock);
    EXPECT_EQ(tcp_src, empty_ip_endpoint_sock);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to FALSE and
/// config's src_addresses vector contains an empty string
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src is uninitialized
/// - tcp_src is uninitialized
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoDynamicSrcAddrDefinedIsEmpty)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = false;
    config->src_addresses.emplace_back("");
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;
    ip_endpoint_sock_s empty_ip_endpoint_sock;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, udp_src, tcp_src));
    // Check that udp_src and tcp_src remains uninitialized
    EXPECT_EQ(udp_src, empty_ip_endpoint_sock);
    EXPECT_EQ(tcp_src, empty_ip_endpoint_sock);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to FALSE and
/// config's src_addresses vector contains a valid IP address but udp/tcp ports were not defined
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src is uninitialized
/// - tcp_src is uninitialized
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoDynamicUdpAndTcpPortIsZero)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = false;
    config->src_addresses.emplace_back("192.168.1.10");
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;
    ip_endpoint_sock_s empty_ip_endpoint_sock;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, udp_src, tcp_src));
    // Check that udp_src and tcp_src remains uninitialized
    EXPECT_EQ(udp_src, empty_ip_endpoint_sock);
    EXPECT_EQ(tcp_src, empty_ip_endpoint_sock);
}

///
/// @brief Tests that set_rx_route_info will not throw any exception when static_sd_enabled is equal to FALSE and
/// config's src_addresses vector contains a valid IP address and udp/tcp ports were defined
///
/// Expected:
/// - set_rx_route_info will not throw any exceptions
/// - udp_src.addr is equal to config's src_addresses.front()
/// - udp_src.port is equal to config->src_ports.udp_port
/// - tcp_src.addr is equal to config's src_addresses.front()
/// - tcp_src.port is equal to config->src_ports.tcp_port
///
TEST_F(ApplicationGatewayTest, SetRxRouteInfoDynamicUdpAndTcpPortIsSet)
{
    // Test Parameters
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = false;
    config->src_addresses.emplace_back("192.168.1.10");
    config->src_ports.udp_port = 6000;
    config->src_ports.tcp_port = 8001;
    ip_endpoint_sock_s udp_src;
    ip_endpoint_sock_s tcp_src;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->set_rx_route_info(config, tcp_src, udp_src));
    // Check that udp_src and tcp_src were set based on the values in src_addresses and src_ports
    EXPECT_EQ(udp_src.addr, config->src_addresses.front());
    EXPECT_EQ(udp_src.port, config->src_ports.udp_port);
    EXPECT_EQ(tcp_src.addr, config->src_addresses.front());
    EXPECT_EQ(tcp_src.port, config->src_ports.tcp_port);
}

///
/// @brief Tests that on_reboot_detected will not throw any exception when endpoints passed does not match any tx route
///
/// Expected:
/// - on_reboot_detected will not throw any exceptions
/// - service instance A was not deleted from rx offer map
/// - state of tx subscriber info for service instance remains SUBSCRIBED
/// - m_tx_request_route map size is equal to 1 (del_tx_route was not called)
///
TEST_F(ApplicationGatewayTest, OnRebootDetectedEndpointDoesNotMatch)
{
    // Test Parameters
    const ip_endpoint_sock_s udp_endpoint_a{"192.168.1.10", 6000};
    const ip_endpoint_sock_s tcp_endpoint_a{"192.168.1.10", 8001};
    const ip_endpoint_sock_s udp_endpoint_b{"192.168.1.20", 7000};
    const ip_endpoint_sock_s tcp_endpoint_b{"192.168.1.20", 9001};
    const service_id_t service_id_a{0x0063};
    const service_id_t service_id_b{0x0064};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const minor_version_t minor{0x000001};
    const eventgroup_id_t eventgroup_id{0x1};
    const event_id_t event{0x8002};
    // Initialize first tx route
    const tx_route_key_s route_key_a{service_id_a, instance_id, major};
    tx_request_route_ptr_t tx_request_route_a            = std::make_shared<tx_request_route_s>();
    tx_request_route_a->udp.dst                          = udp_endpoint_b;
    tx_request_route_a->tcp.dst                          = tcp_endpoint_a;
    m_someip_map_handler.m_tx_request_route[route_key_a] = tx_request_route_a;
    // Initialize second tx route
    const tx_route_key_s route_key_b{service_id_b, instance_id, major};
    tx_request_route_ptr_t tx_request_route_b            = std::make_shared<tx_request_route_s>();
    tx_request_route_b->udp.dst                          = udp_endpoint_a;
    tx_request_route_b->tcp.dst                          = tcp_endpoint_b;
    m_someip_map_handler.m_tx_request_route[route_key_b] = tx_request_route_b;

    // Add service instance to rx offer map
    rx_offer_key_t rx_offer_key{service_id_a, instance_id, major};
    m_someip_map_handler.add_rx_offer(service_id_a, instance_id, major, minor);

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    m_someip_map_handler.add_tx_subscribe(service_id_a, instance_id, eventgroup_id, major, event, info);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(
        app_gw_ptr->on_reboot_detected(udp_endpoint_a, tcp_endpoint_a, service_id_a, instance_id, major, minor));
    // Expect that rx offer of service instance was not deleted from m_rx_offer_map
    EXPECT_EQ(m_someip_map_handler.m_rx_offer_map.count(rx_offer_key), static_cast<size_t>(1));
    // Expect that the subscriber status of service instance remains SUBSCRIBED
    EXPECT_EQ(info->state, e_subscriber_state::SUBSCRIBED);
    // Expect that no tx route info was deleted from tx_request_route map
    EXPECT_EQ(m_someip_map_handler.m_tx_request_route.count(route_key_a), static_cast<size_t>(1));
    EXPECT_EQ(m_someip_map_handler.m_tx_request_route.count(route_key_b), static_cast<size_t>(1));

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that on_reboot_detected will not throw any exception when endpoint passed matches tx route info but
/// service is not configured
///
/// Expected:
/// - on_reboot_detected will not throw any exceptions
/// - state of tx subscriber info for service instance remains SUBSCRIBED
/// - tx_request_route is not deleted from m_tx_request_route
///
TEST_F(ApplicationGatewayTest, OnRebootDetectedConfigIsNull)
{
    // Test Parameters
    const ip_endpoint_sock_s udp_endpoint{"192.168.1.10", 6000};
    const ip_endpoint_sock_s tcp_endpoint{"192.168.1.10", 8001};
    const service_id_t service_id{0xdead};
    const instance_id_t instance_id{0xbeef};
    const major_version_t major{0x01};
    const minor_version_t minor{0x000001};
    const eventgroup_id_t eventgroup_id{0x1};
    const event_id_t event{0x8002};
    // Initialize first tx route
    const tx_route_key_s route_key{service_id, instance_id, major};
    tx_request_route_ptr_t tx_request_route            = std::make_shared<tx_request_route_s>();
    tx_request_route->udp.dst                          = udp_endpoint;
    tx_request_route->tcp.dst                          = tcp_endpoint;
    m_someip_map_handler.m_tx_request_route[route_key] = tx_request_route;

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_reboot_detected(udp_endpoint, tcp_endpoint, service_id, instance_id, major, minor));
    // Expect that the subscriber status of service instance remains SUBSCRIBED
    EXPECT_EQ(info->state, e_subscriber_state::SUBSCRIBED);
    // Expect that no tx route info was deleted from tx_request_route map
    EXPECT_EQ(m_someip_map_handler.m_tx_request_route.count(route_key), (std::size_t)(1));

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that on_reboot_detected will not throw any exception when endpoints passed matches tx route info but
/// service is configured as static
///
/// Expected:
/// - on_reboot_detected will not throw any exceptions
/// - state of tx subscriber info for service instance remains SUBSCRIBED
/// - tx_request_rout is not deleted from m_tx_request_route
///
TEST_F(ApplicationGatewayTest, OnRebootDetectedStatic)
{
    // Test Parameters
    const ip_endpoint_sock_s udp_endpoint{"192.168.1.10", 6000};
    const ip_endpoint_sock_s tcp_endpoint{"192.168.1.10", 8001};
    const service_id_t service_id{0xcccc};
    const instance_id_t instance_id{0xbeef};
    const major_version_t major{0x01};
    const minor_version_t minor{0x000001};
    const eventgroup_id_t eventgroup_id{0x1};
    const event_id_t event{0x8002};
    // Initialize first tx route
    const tx_route_key_s route_key{service_id, instance_id, major};
    tx_request_route_ptr_t tx_request_route            = std::make_shared<tx_request_route_s>();
    tx_request_route->udp.dst                          = udp_endpoint;
    tx_request_route->tcp.dst                          = tcp_endpoint;
    m_someip_map_handler.m_tx_request_route[route_key] = tx_request_route;

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_reboot_detected(udp_endpoint, tcp_endpoint, service_id, instance_id, major, minor));
    // Expect that the subscriber status of service instance remains SUBSCRIBED
    EXPECT_EQ(info->state, e_subscriber_state::SUBSCRIBED);
    // Expect that no tx route info was deleted from tx_request_route map
    EXPECT_EQ(m_someip_map_handler.m_tx_request_route.count(route_key), (std::size_t)(1));

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that on_reboot_detected will not throw any exception when endpoints passed matches tx route info but
/// does not match service instance. service instance will also be deleted from rx offer map and
/// its availability handler will be called
///
/// Expected:
/// - on_reboot_detected will not throw any exceptions
/// - tx_request_route was deleted from m_tx_request_route
/// - service instance is deleted from rx offer map
/// - state of tx subscriber info for service instance changed to UNSUBSCRIBED
/// - service instance availability handler is called (available = false, expired = false)
///
TEST_F(ApplicationGatewayTest, OnRebootDetectedDelRxOffer)
{
    // Test Parameters
    const ip_endpoint_sock_s udp_endpoint{"192.168.1.10", 6000};
    const ip_endpoint_sock_s tcp_endpoint{"192.168.1.10", 8001};
    const service_id_t service_id_a{0xdeed};
    const service_id_t service_id_b{0xffff};
    const instance_id_t instance_id{0xbeef};
    const major_version_t major{0x01};
    const minor_version_t minor{0x000001};
    const eventgroup_id_t eventgroup_id{0x1};
    const event_id_t event{0x8002};
    bool any_flag = false;

    // Initialize tx route
    const tx_route_key_s route_key{service_id_a, instance_id, major};
    tx_request_route_ptr_t tx_request_route            = std::make_shared<tx_request_route_s>();
    tx_request_route->udp.dst                          = udp_endpoint;
    tx_request_route->tcp.dst                          = tcp_endpoint;
    m_someip_map_handler.m_tx_request_route[route_key] = tx_request_route;

    // Add availability handler for service-instance
    bool availability_handler_invoked{false};
    bool is_available{true};
    bool has_expired{true};
    m_someip_map_handler.add_availability_handler(service_id_b,
                                                  instance_id,
                                                  major,
                                                  minor,
                                                  any_flag,
                                                  [&availability_handler_invoked,
                                                   &is_available,
                                                   &has_expired](service_id_t,
                                                                 instance_id_t,
                                                                 major_version_t,
                                                                 minor_version_t,
                                                                 bool available,
                                                                 bool expired) {
                                                      availability_handler_invoked = true;
                                                      is_available                 = available;
                                                      has_expired                  = expired;
                                                  });

    // Add Rx Offer for checking after on_reboot_detected is called
    rx_offer_key_t rx_offer_key{service_id_b, instance_id, major};
    m_someip_map_handler.add_rx_offer(service_id_b, instance_id, major, minor);
    // Expect that rx offer of service instance exists in m_rx_offer_map
    EXPECT_EQ(m_someip_map_handler.m_rx_offer_map.count(rx_offer_key), (std::size_t)(1));

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    m_someip_map_handler.add_tx_subscribe(service_id_a, instance_id, eventgroup_id, major, event, info);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_reboot_detected(udp_endpoint, tcp_endpoint, service_id_b, instance_id, major, minor));
    // Expect that service in tx_request_route has been deleted
    EXPECT_EQ(m_someip_map_handler.m_tx_request_route.count(route_key), (std::size_t)(0));

    // Expect that rx offer of service_instance has been deleted from rx offer map
    EXPECT_EQ(m_someip_map_handler.m_rx_offer_map.count(rx_offer_key), (std::size_t)(0));
    // Expect that the subscriber status of service instance is changed to UNSUBSCRIBED
    EXPECT_EQ(info->state, e_subscriber_state::UNSUBSCRIBED);
    // Expect that availability handler was called and is_available and has_expired is equal to FALSE
    EXPECT_TRUE(availability_handler_invoked);
    EXPECT_FALSE(is_available);
    EXPECT_FALSE(has_expired);

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that on_reboot_detected will not throw any exception when endpoints passed matches tx route and tx
/// route matches service instance
///
/// Expected:
/// - on_reboot_detected will not throw any exceptions
/// - service instance is not deleted from rx offer map
/// - state of tx subscriber info for service instance changed to UNSUBSCRIBED
/// - tx_request_route was deleted from m_tx_request_route
///
TEST_F(ApplicationGatewayTest, OnRebootDetectedServiceInstanceMatchesTxRequest)
{
    // Test Parameters
    const ip_endpoint_sock_s udp_endpoint{"192.168.1.10", 6000};
    const ip_endpoint_sock_s tcp_endpoint{"192.168.1.10", 8001};
    const service_id_t service_id{0xdeed};
    const instance_id_t instance_id{0xbeef};
    const major_version_t major{0x01};
    const minor_version_t minor{0x000001};
    const eventgroup_id_t eventgroup_id{0x1};
    const event_id_t event{0x8002};

    // Initialize tx route
    const tx_route_key_s route_key{service_id, instance_id, major};
    tx_request_route_ptr_t tx_request_route            = std::make_shared<tx_request_route_s>();
    tx_request_route->udp.dst                          = udp_endpoint;
    tx_request_route->tcp.dst                          = tcp_endpoint;
    m_someip_map_handler.m_tx_request_route[route_key] = tx_request_route;

    // Add service instance to rx offer map
    rx_offer_key_t rx_offer_key{service_id, instance_id, major};
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->state                             = e_subscriber_state::SUBSCRIBED;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->on_reboot_detected(udp_endpoint, tcp_endpoint, service_id, instance_id, major, minor));
    // Expect that rx offer of service instance was not deleted from m_rx_offer_map
    EXPECT_EQ(m_someip_map_handler.m_rx_offer_map.count(rx_offer_key), static_cast<size_t>(1));
    // Expect that the subscriber status of service instance remains SUBSCRIBED
    EXPECT_EQ(info->state, e_subscriber_state::UNSUBSCRIBED);
    // Expect that service in tx_request_route has been deleted
    EXPECT_EQ(m_someip_map_handler.m_tx_request_route.count(route_key), (std::size_t)(0));

    // Perform clean-up
    app_gw_ptr.reset();
}

///
/// @brief Tests that del_rx_request_route will not throw any exception when the port values configured in the service
/// instance config are invalid
///
/// Expected:
/// - del_rx_request_route will not throw any exceptions
/// - route_key_udp's count in someip_map_handler's m_rx_request_route is equal to 1
/// - route_key_tcp's count in someip_map_handler's m_rx_request_route is equal to 1
///
TEST_F(ApplicationGatewayTest, DelRxRequestRoutePortValuesAreZero)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const major_version_t major{0x01};
    const ara::core::String ip_address{"192.168.1.10"};
    const port_t invalid_port{0};
    const port_t valid_udp_port{6000};
    const port_t valid_tcp_port{8000};
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = false;
    config->src_addresses.emplace_back(ip_address);
    config->src_ports.udp_port = invalid_port;
    config->src_ports.tcp_port = invalid_port;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");
    // Insert rx request route for service instance
    rx_route_key_s route_key_udp{ip_address, valid_udp_port, false, service_id, major};
    rx_route_key_s route_key_tcp{ip_address, valid_tcp_port, true, service_id, major};
    m_someip_map_handler.m_rx_request_route[route_key_udp] = std::make_shared<rx_request_route_s>();
    m_someip_map_handler.m_rx_request_route[route_key_tcp] = std::make_shared<rx_request_route_s>();

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->del_rx_request_route(service_id, major, config));
    // Check that rx_request route info were not deleted since port detected in config is equal to 0
    EXPECT_EQ(m_someip_map_handler.m_rx_request_route.count(route_key_udp), (std::size_t)(1));
    EXPECT_EQ(m_someip_map_handler.m_rx_request_route.count(route_key_tcp), (std::size_t)(1));
}

///
/// @brief Tests that del_rx_request_route will not throw any exception when the port values configured in the service
/// instance config are valid
///
/// Expected:
/// - del_rx_request_route will not throw any exceptions
/// - route_key_udp's count in someip_map_handler's m_rx_request_route is equal to 0
/// - route_key_tcp's count in someip_map_handler's m_rx_request_route is equal to 0
///
TEST_F(ApplicationGatewayTest, DelRxRequestRoutePortValuesAreValid)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const major_version_t major{0x01};
    const ara::core::String ip_address{"192.168.1.10"};
    const port_t udp_port{6000};
    const port_t tcp_port{8000};
    std::shared_ptr<service_instance_config_s> config = std::make_shared<service_instance_config_s>();
    config->static_sd_enabled                         = false;
    config->src_addresses.emplace_back(ip_address);
    config->src_ports.udp_port = udp_port;
    config->src_ports.tcp_port = tcp_port;

    // Declare application_gateway instance
    std::shared_ptr<application_gateway> app_gw_ptr = std::make_shared<application_gateway>("sample_app");
    // Insert rx request route for service instance
    rx_route_key_s route_key_udp{ip_address, udp_port, false, service_id, major};
    rx_route_key_s route_key_tcp{ip_address, tcp_port, true, service_id, major};
    m_someip_map_handler.m_rx_request_route[route_key_udp] = std::make_shared<rx_request_route_s>();
    m_someip_map_handler.m_rx_request_route[route_key_tcp] = std::make_shared<rx_request_route_s>();

    // Call set_rx_route_info function and expect no exceptions will be thrown
    EXPECT_NO_THROW(app_gw_ptr->del_rx_request_route(service_id, major, config));
    // Check that rx_request route info were deleted since port detected in config is greater than 0
    EXPECT_EQ(m_someip_map_handler.m_rx_request_route.count(route_key_udp), (std::size_t)(0));
    EXPECT_EQ(m_someip_map_handler.m_rx_request_route.count(route_key_tcp), (std::size_t)(0));
}

///
/// @brief Test that checks on_rx_tcp_state_request() of application_gateway is called
///
/// Expected:
/// - No exception is thrown when invoking invoke_tcp_state_handler_stub()
/// - m_tcp_state_connected is true
///
TEST_F(ApplicationGatewayTest, OnRxTcpStateRequestInvoked)
{
    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_tcp_state_handler_stub());

    // Get tcp connection state
    app_gw->m_sd_runtime->get_tcp_connection_state();

    EXPECT_TRUE(app_gw->m_sd_runtime->m_tcp_state_connected);

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Test that checks on_failure_to_send_subscribe() of application_gateway is called
///
/// Expected:
/// - Expect that subscribe info is in map
/// - Expect that subscribe handler is invoked
/// - subscribe state is UNSUBSCRIBED
///
TEST_F(ApplicationGatewayTest, OnFailureToSendSubscribeInvoked)
{
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const minor_version_t minor         = 0x0000001;
    const event_id_t event_id           = 0x8001;

    endpoint_t ipv4_endpoints;

    auto eventgroup_info                     = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                   = e_subscriber_state::PENDING;
    eventgroup_info->service_id              = service_id;
    eventgroup_info->instance_id             = instance_id;
    eventgroup_info->major                   = major;
    eventgroup_info->eventgroup              = eventgroup_id;
    eventgroup_info->rx_event_list[event_id] = nullptr;

    bool is_subscription_handler_invoked = false;

    // add subscription state handler in map
    sub_state_handler_t subscribe_cbk = [&is_subscription_handler_invoked](service_id_t,
                                                                           instance_id_t,
                                                                           major_version_t,
                                                                           event_id_t,
                                                                           bool is_subscribed) {
        is_subscription_handler_invoked = true;
    };
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, eventgroup_id, event_id, subscribe_cbk);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_failure_to_send_subscribe_stub(service_id,
                                                                                instance_id,
                                                                                major,
                                                                                eventgroup_id,
                                                                                ipv4_endpoints));

    auto get_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe handler is invoked
    EXPECT_TRUE(is_subscription_handler_invoked);

    if (get_eventgroup_info != nullptr)
    {
        // Expect that subscribe state is UNSUBSCRIBED
        EXPECT_EQ(get_eventgroup_info->state, e_subscriber_state::UNSUBSCRIBED);
    }
    else
    {
        ADD_FAILURE();
    }

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Test that checks on_expiry_tx_subscribe() of application_gateway is called
///
/// Expected:
/// - Expect that subscribe info is in map
/// - Expect that subscribe handler is invoked
/// - subscribe state is UNSUBSCRIBED
///
TEST_F(ApplicationGatewayTest, OnExpiryTxSubscribeInvoked)
{
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const minor_version_t minor         = 0x0000001;
    const event_id_t event_id           = 0x8001;

    endpoint_t ipv4_endpoints;

    auto eventgroup_info                     = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                   = e_subscriber_state::SUBSCRIBED;
    eventgroup_info->service_id              = service_id;
    eventgroup_info->instance_id             = instance_id;
    eventgroup_info->major                   = major;
    eventgroup_info->eventgroup              = eventgroup_id;
    eventgroup_info->rx_event_list[event_id] = nullptr;

    bool is_subscription_handler_invoked = false;

    // add subscription state handler in map
    sub_state_handler_t subscribe_cbk = [&is_subscription_handler_invoked](service_id_t,
                                                                           instance_id_t,
                                                                           major_version_t,
                                                                           event_id_t,
                                                                           bool is_subscribed) {
        is_subscription_handler_invoked = true;
    };
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, eventgroup_id, event_id, subscribe_cbk);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_on_expiry_tx_subscribe_stub(service_id,
                                                                             instance_id,
                                                                             major,
                                                                             eventgroup_id,
                                                                             ipv4_endpoints));

    auto get_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe handler is invoked
    EXPECT_TRUE(is_subscription_handler_invoked);

    if (get_eventgroup_info != nullptr)
    {
        // Expect that subscribe state is UNSUBSCRIBED
        EXPECT_EQ(get_eventgroup_info->state, e_subscriber_state::UNSUBSCRIBED);
    }
    else
    {
        ADD_FAILURE();
    }

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Test that checks on_rx_subscribe_nack() of application_gateway is called
/// and UDP is the protocol in tx request route map
///
/// Expected:
/// - Expect that subscribe info deleted from map
/// - Expect that subscribe handler is invoked
/// - magic cookie is not sent
///
TEST_F(ApplicationGatewayTest, OnRxSubscribeNackInvokedUDP)
{
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const minor_version_t minor         = 0x0000001;
    const event_id_t event_id           = 0x8001;

    endpoint_t ipv4_endpoints;

    auto eventgroup_info                     = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                   = e_subscriber_state::PENDING;
    eventgroup_info->service_id              = service_id;
    eventgroup_info->instance_id             = instance_id;
    eventgroup_info->major                   = major;
    eventgroup_info->eventgroup              = eventgroup_id;
    eventgroup_info->rx_event_list[event_id] = nullptr;

    bool is_subscription_handler_invoked                        = false;
    std::shared_ptr<tx_subscribe_info> expected_eventgroup_info = nullptr;

    // add subscription state handler in map
    sub_state_handler_t subscribe_cbk = [&is_subscription_handler_invoked](service_id_t,
                                                                           instance_id_t,
                                                                           major_version_t,
                                                                           event_id_t,
                                                                           bool is_subscribed) {
        is_subscription_handler_invoked = true;
    };
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, eventgroup_id, event_id, subscribe_cbk);

    // add tx request route information to map
    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    route->udp.src.addr          = "192.168.1.20";
    route->udp.src.port          = 5000;
    route->udp.dst.addr          = "192.168.1.10";
    route->udp.dst.port          = 6000;

    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_on_rx_subscribe_nack_stub(service_id,
                                                                           instance_id,
                                                                           major,
                                                                           eventgroup_id,
                                                                           ipv4_endpoints));

    auto get_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe info is NOT found in map
    EXPECT_EQ(get_eventgroup_info, expected_eventgroup_info);

    // Expect that subscribe handler is invoked
    EXPECT_TRUE(is_subscription_handler_invoked);

    // check that magic cookie is not sent
    EXPECT_FALSE(app_gw->m_someip_handler->is_magic_cookie_sent());

    // Perform Cleanup
    app_gw.reset();
}

///
/// @brief Test that checks on_rx_subscribe_nack() of application_gateway is called
/// and TCP is the protocol in tx request route map
///
/// Expected:
/// - Expect that subscribe info deleted from map
/// - Expect that subscribe handler is invoked
/// - magic cookie is not sent
///
TEST_F(ApplicationGatewayTest, OnRxSubscribeNackInvokedTCP)
{
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const minor_version_t minor         = 0x0000001;
    const event_id_t event_id           = 0x8001;

    endpoint_t ipv4_endpoints;

    auto eventgroup_info                     = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                   = e_subscriber_state::PENDING;
    eventgroup_info->service_id              = service_id;
    eventgroup_info->instance_id             = instance_id;
    eventgroup_info->major                   = major;
    eventgroup_info->eventgroup              = eventgroup_id;
    eventgroup_info->rx_event_list[event_id] = nullptr;

    bool is_subscription_handler_invoked                        = false;
    std::shared_ptr<tx_subscribe_info> expected_eventgroup_info = nullptr;

    // add subscription state handler in map
    sub_state_handler_t subscribe_cbk = [&is_subscription_handler_invoked](service_id_t,
                                                                           instance_id_t,
                                                                           major_version_t,
                                                                           event_id_t,
                                                                           bool is_subscribed) {
        is_subscription_handler_invoked = true;
    };
    m_someip_map_handler
        .add_subscriptionstate_handler(service_id, instance_id, major, eventgroup_id, event_id, subscribe_cbk);

    // add tx request route information to map
    tx_request_route_ptr_t route = std::make_shared<tx_request_route_s>();
    route->tcp.src.addr          = "192.168.1.20";
    route->tcp.src.port          = 5000;
    route->tcp.dst.addr          = "192.168.1.10";
    route->tcp.dst.port          = 6000;

    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major, route);

    // Add tx subscribe information to map
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event_id, eventgroup_info);

    // Initialize application_gateway
    std::shared_ptr<application_gateway> app_gw = std::make_shared<application_gateway>("sample_app");

    // Initialize sd_runtime
    EXPECT_NO_THROW(app_gw->init());

    // Execute test
    EXPECT_NO_THROW(app_gw->m_sd_runtime->invoke_on_rx_subscribe_nack_stub(service_id,
                                                                           instance_id,
                                                                           major,
                                                                           eventgroup_id,
                                                                           ipv4_endpoints));

    auto get_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);

    // Expect that subscribe info is NOT found in map
    EXPECT_EQ(get_eventgroup_info, expected_eventgroup_info);

    // Expect that subscribe handler is invoked
    EXPECT_TRUE(is_subscription_handler_invoked);

    // check that magic cookie is sent
    EXPECT_TRUE(app_gw->m_someip_handler->is_magic_cookie_sent());

    // Perform Cleanup
    app_gw.reset();
}

class LogStreamOperatorTestProtocolType
    : public ::testing::TestWithParam<std::tuple<uint8_t, protocol_type, const char*>>
{
protected:
    virtual void SetUp() override
    {
        ara::log::log_message = "";
    }
    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests the behavior of LogStream operator<< for protocol_type
///
/// Expected:
/// - logged message is correct based on the specified parameters
/// - no exception is thrown
///
TEST_P(LogStreamOperatorTestProtocolType, LogStreamOperator)
{
    uint8_t test_idx;
    protocol_type test_protocol_type;
    const char* expected_log_message;

    std::tie(test_idx, test_protocol_type, expected_log_message) = GetParam();

    ara::log::LogStream log_stream;

    // Execute overloaded operator directly
    // Message will be stored in ara::log::log_message based on stubs
    EXPECT_NO_THROW(log_stream << test_protocol_type);

    EXPECT_EQ(expected_log_message, ara::log::log_message);
}

///
/// @brief Tests the return value of overloaded operator<< of LogStream when:
///
/// 1. protocol_type is equal to TCP
/// 2. protocol_type is equal to UDP
/// 3. protocol_type is equal to UDP_TCP
/// 4. protocol_type is equal to INIT
/// 5. protocol_type is equal to UNKNOWN
/// 6. protocol_type is invalid
///
INSTANTIATE_TEST_SUITE_P(LogStreamOperator,
                         LogStreamOperatorTestProtocolType,
                         ::testing::Values(std::make_tuple(0, protocol_type::TCP, "TCP"),
                                           std::make_tuple(1, protocol_type::UDP, "UDP"),
                                           std::make_tuple(2, protocol_type::UDP_TCP, "UDP and TCP"),
                                           std::make_tuple(3, protocol_type::INIT, "NONE"),
                                           std::make_tuple(4, protocol_type::UNKNOWN, "NONE"),
                                           std::make_tuple(5, static_cast<protocol_type>(0xFE), "NONE")),
                         [](const ::testing::TestParamInfo<LogStreamOperatorTestProtocolType::ParamType>& info) {
                             std::vector<std::string> testcase_str;
                             testcase_str.push_back("ProtocolTypeTcp");
                             testcase_str.push_back("ProtocolTypeUdp");
                             testcase_str.push_back("ProtocolTypeUdpTcp");
                             testcase_str.push_back("ProtocolTypeInit");
                             testcase_str.push_back("ProtocolTypeUnknown");
                             testcase_str.push_back("ProtocolTypeInvalid");
                             return testcase_str[std::get<0>(info.param)];
                         });

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
