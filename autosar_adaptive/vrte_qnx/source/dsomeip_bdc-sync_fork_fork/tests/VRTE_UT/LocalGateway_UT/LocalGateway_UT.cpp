#include <gmock/gmock.h>

#define private public
#include "local_gateway.h"
#undef private

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class LocalGatewayTest : public ::testing::Test
{
protected:
    std::shared_ptr<local_gateway> m_local_gw;

    virtual void SetUp() override
    {
        m_local_gw = std::make_shared<local_gateway>("sample_app");
    }

    virtual void TearDown() override
    {
        m_local_gw.reset();
    }
};

///
/// @brief Tests the behavior of local_gateway::init
/// when service_discovery_manager::init returns false
///
/// Expected:
/// - No exception is thrown
/// - service_discovery_manager::init is invoked
/// - return value is false
/// - SD callback functions are not set
///
TEST_F(LocalGatewayTest, InitSDFailed)
{
    bool initialized{true};

    // Reset SD state
    m_local_gw->m_sd_mgr.m_state = class_state::UNKNOWN;

    // Set the return value of service_discovery_manager::init
    m_local_gw->m_sd_mgr.m_initialized = false;

    // Reset SD callback functions
    m_local_gw->m_sd_mgr.m_find_ttl_cbk            = nullptr;
    m_local_gw->m_sd_mgr.m_offer_ttl_cbk           = nullptr;
    m_local_gw->m_sd_mgr.m_availability_cbk        = nullptr;
    m_local_gw->m_sd_mgr.m_lg_client_subscribe_cbk = nullptr;
    m_local_gw->m_sd_mgr.m_lg_server_subscribe_cbk = nullptr;
    m_local_gw->m_sd_mgr.m_tcp_state_cbk           = nullptr;

    // Confirm that no exception is thrown
    // and init returns false when SD initialization fails
    EXPECT_NO_THROW(initialized = m_local_gw->init());
    EXPECT_FALSE(initialized);

    // Confirm that SD callback functions are not set
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_find_ttl_cbk, nullptr);
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_offer_ttl_cbk, nullptr);
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_availability_cbk, nullptr);
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_lg_client_subscribe_cbk, nullptr);
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_lg_server_subscribe_cbk, nullptr);
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_tcp_state_cbk, nullptr);

    // Confirm that service_discovery_manager::init is invoked
    // service_discovery_manager::start set the SD state to INITIALIZED
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_state, class_state::INITIALIZED);
}

///
/// @brief Tests the behavior of local_gateway::init
/// when service_discovery_manager::init returns true
///
/// Expected:
/// - No exception is thrown
/// - service_discovery_manager::init is invoked
/// - return value is true
/// - SD callback functions are set
///
TEST_F(LocalGatewayTest, InitSDSucceeded)
{
    bool initialized{false};

    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    ara::core::String app_name    = "sample_app";
    option_arr_t endpoints;
    eventgroup_id_t eventgroup_id = 0x0001;

    // Reset SD state
    m_local_gw->m_sd_mgr.m_state = class_state::UNKNOWN;

    // Set the return value of service_discovery_manager::init
    m_local_gw->m_sd_mgr.m_initialized = true;

    // Reset SD callback functions
    m_local_gw->m_sd_mgr.m_find_ttl_cbk            = nullptr;
    m_local_gw->m_sd_mgr.m_offer_ttl_cbk           = nullptr;
    m_local_gw->m_sd_mgr.m_availability_cbk        = nullptr;
    m_local_gw->m_sd_mgr.m_lg_client_subscribe_cbk = nullptr;
    m_local_gw->m_sd_mgr.m_lg_server_subscribe_cbk = nullptr;
    m_local_gw->m_sd_mgr.m_tcp_state_cbk           = nullptr;

    // Confirm that no exception is thrown
    // and init returns true when SD initialization succeeds
    EXPECT_NO_THROW(initialized = m_local_gw->init());
    EXPECT_TRUE(initialized);

    // Confirm that SD callback functions are set
    EXPECT_NE(m_local_gw->m_sd_mgr.m_find_ttl_cbk, nullptr);
    EXPECT_NO_THROW(
        m_local_gw->m_sd_mgr.m_find_ttl_cbk(service_id, instance_id, major_version, minor_version, app_name));

    EXPECT_NE(m_local_gw->m_sd_mgr.m_offer_ttl_cbk, nullptr);
    EXPECT_NO_THROW(m_local_gw->m_sd_mgr.m_offer_ttl_cbk(service_id, instance_id, major_version, minor_version));

    EXPECT_NE(m_local_gw->m_sd_mgr.m_availability_cbk, nullptr);
    EXPECT_NO_THROW(
        m_local_gw->m_sd_mgr
            .m_availability_cbk(service_id, instance_id, major_version, minor_version, true, false, endpoints));

    EXPECT_NE(m_local_gw->m_sd_mgr.m_lg_client_subscribe_cbk, nullptr);
    EXPECT_NO_THROW(m_local_gw->m_sd_mgr.m_lg_client_subscribe_cbk(
        service_id, instance_id, eventgroup_id, major_version, false, false, endpoints, false, false));

    EXPECT_NE(m_local_gw->m_sd_mgr.m_lg_server_subscribe_cbk, nullptr);
    EXPECT_NO_THROW(m_local_gw->m_sd_mgr.m_lg_server_subscribe_cbk(
        service_id, instance_id, eventgroup_id, major_version, false, false, endpoints, false, false));

    EXPECT_NE(m_local_gw->m_sd_mgr.m_tcp_state_cbk, nullptr);
    EXPECT_NO_THROW(
        m_local_gw->m_sd_mgr.m_tcp_state_cbk(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that service_discovery_manager::init is invoked
    // service_discovery_manager::start set the SD state to INITIALIZED
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_state, class_state::INITIALIZED);
}

///
/// @brief Tests the behavior of local_gateway::start
///
/// Expected:
/// - No exception is thrown
/// - service_discovery_manager::start is invoked
///
TEST_F(LocalGatewayTest, Start)
{
    // Reset SD state
    m_local_gw->m_sd_mgr.m_state = class_state::UNKNOWN;

    // Confirm that no exception is thrown
    EXPECT_NO_THROW(m_local_gw->start());

    // Confirm that service_discovery_manager::start is invoked
    // service_discovery_manager::start set the SD state to STARTED
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_state, class_state::STARTED);
}

///
/// @brief Tests the behavior of local_gateway::stop
///
/// Expected:
/// - No exception is thrown
/// - service_discovery_manager::stop is invoked
///
TEST_F(LocalGatewayTest, Stop)
{
    // Reset SD state
    m_local_gw->m_sd_mgr.m_state = class_state::UNKNOWN;

    // Confirm that no exception is thrown
    EXPECT_NO_THROW(m_local_gw->stop());

    // Confirm that service_discovery_manager::stop is invoked
    // service_discovery_manager::stop set the SD state to STOPPED
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_state, class_state::STOPPED);
}

///
/// @brief Tests the behavior of local_gateway::on_ttl_expiry_find_service when availability callback is not registered
///
/// Expected:
/// - No exception is thrown
///
TEST_F(LocalGatewayTest, OnTtlExpiryFindServiceUnregisteredCallback)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00;
    ara::core::String app_name    = "sample_app";

    // Confirm that no exception is thrown
    EXPECT_NO_THROW(
        m_local_gw->on_ttl_expiry_find_service(service_id, instance_id, major_version, minor_version, app_name));
}

///
/// @brief Tests the behavior of local_gateway::on_ttl_expiry_find_service when availability callback is registered
///
/// Expected:
/// - No exception is thrown
/// - Values retrieved from the callback parameters will match expected result
///
TEST_F(LocalGatewayTest, OnTtlExpiryFindServiceRegisteredCallback)
{
    // Expected values
    service_id_t expected_service_id                   = 0x0063;
    instance_id_t expected_instance_id                 = 0x0013;
    major_version_t expected_major_version             = 0x01;
    minor_version_t expected_minor_version             = 0x00;
    bool expected_reboot_detected_status               = false;
    bool expected_service_status                       = false;
    bool expected_expiry_status                        = true;
    e_availability_status expected_availability_status = e_availability_status::E_FIND_TTL_EXPIRED;
    ara::core::String app_name                         = "sample_app";

    // Actual retrieved values
    service_id_t actual_service_id                   = 0x0063;
    instance_id_t actual_instance_id                 = 0x0013;
    major_version_t actual_major_version             = 0x01;
    minor_version_t actual_minor_version             = 0x00;
    e_availability_status actual_availability_status = e_availability_status::E_UPDATED;
    ara::core::Map<protocol_type, endpoint_t> actual_ipv4_endpoints;
    bool actual_reboot_detected_status = !expected_reboot_detected_status;
    bool actual_service_status         = !expected_service_status;
    bool actual_expiry_status          = !expected_expiry_status;

    // Register availability handler
    m_local_gw->register_availability_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                                                  bool is_reboot_detected,
                                                  bool is_available,
                                                  bool has_expired,
                                                  e_availability_status availability_status) {
        actual_service_id             = service_id;
        actual_instance_id            = instance_id;
        actual_major_version          = major_version;
        actual_minor_version          = minor_version;
        actual_ipv4_endpoints         = ipv4_endpoints;
        actual_reboot_detected_status = is_reboot_detected;
        actual_service_status         = is_available;
        actual_expiry_status          = has_expired;
        actual_availability_status    = availability_status;
    });

    m_local_gw->init();

    // Execute test
    EXPECT_NO_THROW(m_local_gw->m_sd_mgr.invoke_find_ttl_expiry_cbk_stub());

    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_minor_version, actual_minor_version);
    EXPECT_EQ(expected_reboot_detected_status, actual_reboot_detected_status);
    EXPECT_EQ(expected_service_status, actual_service_status);
    EXPECT_EQ(expected_expiry_status, actual_expiry_status);
    EXPECT_EQ(expected_availability_status, actual_availability_status);
    EXPECT_EQ(0, actual_ipv4_endpoints.size());
}

///
/// @brief Tests the behavior of local_gateway::on_change_availability_status when find service is not sent but service
/// is already available
///
/// Expected:
/// - No exception is thrown
/// - Values retrieved from the callback parameters will match expected result
///
TEST_F(LocalGatewayTest, OnChangeAvailabilityStatusFindNotSent)
{
    // Expected values
    service_id_t expected_service_id                   = 0x0063;
    instance_id_t expected_instance_id                 = 0x0013;
    major_version_t expected_major_version             = 0x01;
    minor_version_t expected_minor_version             = 0x00;
    bool expected_reboot_detected_status               = false;
    bool expected_service_status                       = true;
    bool expected_expiry_status                        = false;
    e_availability_status expected_availability_status = e_availability_status::E_UPDATED;
    ara::core::String app_name                         = "sample_app";

    // Actual retrieved values
    service_id_t actual_service_id                   = 0x0063;
    instance_id_t actual_instance_id                 = 0x0013;
    major_version_t actual_major_version             = 0x01;
    minor_version_t actual_minor_version             = 0x00;
    e_availability_status actual_availability_status = e_availability_status::E_FIND_TTL_EXPIRED;
    ara::core::Map<protocol_type, endpoint_t> actual_ipv4_endpoints;
    bool actual_reboot_detected_status = !expected_reboot_detected_status;
    bool actual_service_status         = !expected_service_status;
    bool actual_expiry_status          = !expected_expiry_status;

    // Register availability handler
    m_local_gw->register_availability_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& ipv4_endpoints,
                                                  bool is_reboot_detected,
                                                  bool is_available,
                                                  bool has_expired,
                                                  e_availability_status availability_status) {
        actual_service_id             = service_id;
        actual_instance_id            = instance_id;
        actual_major_version          = major_version;
        actual_minor_version          = minor_version;
        actual_ipv4_endpoints         = ipv4_endpoints;
        actual_reboot_detected_status = is_reboot_detected;
        actual_service_status         = is_available;
        actual_expiry_status          = has_expired;
        actual_availability_status    = availability_status;
    });

    m_local_gw->init();

    // Execute test
    EXPECT_NO_THROW(m_local_gw->m_sd_mgr.invoke_find_not_sent_availability_cbk_stub());

    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_minor_version, actual_minor_version);
    EXPECT_EQ(expected_reboot_detected_status, actual_reboot_detected_status);
    EXPECT_EQ(expected_service_status, actual_service_status);
    EXPECT_EQ(expected_expiry_status, actual_expiry_status);
    EXPECT_EQ(expected_availability_status, actual_availability_status);
    EXPECT_TRUE(actual_ipv4_endpoints.empty());
}

///
/// @brief Tests that sends client a SubscribeAck message with valid ipv4 multicast option values
///
/// Expected:
/// - result returns true
/// - registered subscription handler is invoked
/// - ipv4 multicast address is equal to the decimal value 3774144757
/// - port is equal to 0x1770
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatusValidMulticastOption)
{
    bool result = m_local_gw->init();

    auto sd_mgr{service_discovery_manager::get()};

    // Set Message Details
    option_arr_t endpoint_options;
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major{0x1};
    const bool is_subscribed{true};
    const bool has_expired{false};
    const bool is_reboot_detected{true};
    const bool is_sent{true};

    IP_address_t addr = {224, 244, 224, 245};
    uint16_t port{0x1770};
    ip_option_ptr_t ip_v4_option(std::make_shared<ip_option_impl>(port, protocol_type::INIT, addr));

    ara::core::Vector<option_ptr_t> req_options;
    req_options.emplace(req_options.end(), ip_v4_option);
    endpoint_options = req_options;

    endpoint_t mcast_endpoint;
    bool is_invoked{false};

    m_local_gw->register_subscription_handler([&is_invoked, &mcast_endpoint](service_id_t,
                                                                             instance_id_t,
                                                                             major_version_t,
                                                                             eventgroup_id_t,
                                                                             const endpoint_t& endpoint,
                                                                             bool,
                                                                             bool,
                                                                             bool,
                                                                             bool) {
        is_invoked     = true;
        mcast_endpoint = endpoint;
    });

    sd_mgr.m_lg_client_subscribe_cbk(service_id,
                                     instance_id,
                                     eventgroup_id,
                                     major,
                                     is_subscribed,
                                     has_expired,
                                     endpoint_options,
                                     is_reboot_detected,
                                     is_sent);

    uint32_t ipv4_address = 3774144757;

    EXPECT_TRUE(result);
    EXPECT_TRUE(is_invoked);
    EXPECT_EQ(mcast_endpoint.first, ipv4_address);
    EXPECT_EQ(mcast_endpoint.second, port);
}

///
/// @brief Tests that sends client a SubscribeAck message with zero values in multicast option
///
/// Expected:
/// - result returns true
/// - registered subscription handler is invoked
/// - ipv4 multicast address is 0
/// - port is 0
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatusZeroMulticastOption)
{
    bool result = m_local_gw->init();

    auto sd_mgr{service_discovery_manager::get()};

    // Set Message Details
    option_arr_t endpoint_options;
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major{0x1};
    const bool is_subscribed{true};
    const bool has_expired{false};
    const bool is_reboot_detected{true};
    const bool is_sent{true};

    IP_address_t addr = {0, 0, 0, 0};
    uint16_t port{0x0};
    ip_option_ptr_t ip_v4_option(std::make_shared<ip_option_impl>(port, protocol_type::INIT, addr));

    ara::core::Vector<option_ptr_t> req_options;
    req_options.emplace(req_options.end(), ip_v4_option);
    endpoint_options = req_options;

    endpoint_t mcast_endpoint;
    bool is_invoked{false};

    m_local_gw->register_subscription_handler([&is_invoked, &mcast_endpoint](service_id_t,
                                                                             instance_id_t,
                                                                             major_version_t,
                                                                             eventgroup_id_t,
                                                                             const endpoint_t& endpoint,
                                                                             bool,
                                                                             bool,
                                                                             bool,
                                                                             bool) {
        is_invoked     = true;
        mcast_endpoint = endpoint;
    });

    sd_mgr.m_lg_client_subscribe_cbk(service_id,
                                     instance_id,
                                     eventgroup_id,
                                     major,
                                     is_subscribed,
                                     has_expired,
                                     endpoint_options,
                                     is_reboot_detected,
                                     is_sent);

    uint32_t ipv4_address = 0;

    EXPECT_TRUE(result);
    EXPECT_TRUE(is_invoked);
    EXPECT_EQ(mcast_endpoint.first, ipv4_address);
    EXPECT_EQ(mcast_endpoint.second, port);
}

///
/// @brief Tests that sends client a SubscribeAck message without an IPv4 multicast option
///
/// Expected:
/// - result returns true
/// - registered subscription handler is invoked
/// - ipv4 multicast address is 0
/// - port is 0
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatusWithoutMulticastOption)
{
    std::shared_ptr<local_gateway> m_local_gw = std::make_shared<local_gateway>("sample_app");
    bool result                               = m_local_gw->init();

    auto sd_mgr{service_discovery_manager::get()};

    // Set Message Details
    option_arr_t endpoint_options;
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major{0x1};
    const bool is_subscribed{true};
    const bool has_expired{false};
    const bool is_reboot_detected{true};
    const bool is_sent{true};

    endpoint_t mcast_endpoint;
    bool is_invoked{false};

    m_local_gw->register_subscription_handler([&is_invoked, &mcast_endpoint](service_id_t,
                                                                             instance_id_t,
                                                                             major_version_t,
                                                                             eventgroup_id_t,
                                                                             const endpoint_t& endpoint,
                                                                             bool,
                                                                             bool,
                                                                             bool,
                                                                             bool) {
        is_invoked     = true;
        mcast_endpoint = endpoint;
    });

    sd_mgr.m_lg_client_subscribe_cbk(service_id,
                                     instance_id,
                                     eventgroup_id,
                                     major,
                                     is_subscribed,
                                     has_expired,
                                     endpoint_options,
                                     is_reboot_detected,
                                     is_sent);

    uint32_t ipv4_address = 0;
    uint32_t port         = 0;

    EXPECT_TRUE(result);
    EXPECT_TRUE(is_invoked);
    EXPECT_EQ(mcast_endpoint.first, ipv4_address);
    EXPECT_EQ(mcast_endpoint.second, port);
}

///
/// @brief Tests on_change_client_subscription_status when specified endpoint option is empty
///
/// Expected:
/// - result returns true
/// - registered subscription handler is invoked
/// - ipv4 multicast address is 0
/// - port is 0
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatusEmptytOptions)
{
    bool result = m_local_gw->init();

    auto sd_mgr{service_discovery_manager::get()};

    // Set Message Details
    option_arr_t endpoint_options;
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major{0x1};
    const bool is_subscribed{true};
    const bool has_expired{false};
    const bool is_reboot_detected{true};
    const bool is_sent{true};

    IP_address_t addr = {224, 244, 224, 245};
    uint16_t port{0x1770};
    ip_option_ptr_t ip_v4_option(std::make_shared<ip_option_impl>(port, protocol_type::INIT, addr));

    endpoint_t mcast_endpoint;
    endpoint_t expected_endpoint = std::make_pair<ip_addr_t, port_t>(0, 0);
    bool is_invoked{false};

    m_local_gw->register_subscription_handler([&is_invoked, &mcast_endpoint](service_id_t,
                                                                             instance_id_t,
                                                                             major_version_t,
                                                                             eventgroup_id_t,
                                                                             const endpoint_t& endpoint,
                                                                             bool,
                                                                             bool,
                                                                             bool,
                                                                             bool) {
        is_invoked     = true;
        mcast_endpoint = endpoint;
    });

    sd_mgr.m_lg_client_subscribe_cbk(service_id,
                                     instance_id,
                                     eventgroup_id,
                                     major,
                                     is_subscribed,
                                     has_expired,
                                     endpoint_options,
                                     is_reboot_detected,
                                     is_sent);

    EXPECT_TRUE(result);
    EXPECT_TRUE(is_invoked);
    EXPECT_EQ(expected_endpoint, mcast_endpoint);
}

///
/// @brief Tests on_change_client_subscription_status when specified endpoint option is empty
///
/// Expected:
/// - no exception will be thrown by target function
/// - result returns true
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatusWithoutRegisteredSubsHandler)
{
    bool result = m_local_gw->init();

    auto sd_mgr{service_discovery_manager::get()};

    // Set Message Details
    option_arr_t endpoint_options;
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major{0x1};
    const bool is_subscribed{true};
    const bool has_expired{false};
    const bool is_reboot_detected{true};
    const bool is_sent{true};

    IP_address_t addr = {224, 244, 224, 245};
    uint16_t port{0x1770};
    ip_option_ptr_t ip_v4_option(std::make_shared<ip_option_impl>(port, protocol_type::INIT, addr));

    EXPECT_NO_THROW(sd_mgr.m_lg_client_subscribe_cbk(service_id,
                                                     instance_id,
                                                     eventgroup_id,
                                                     major,
                                                     is_subscribed,
                                                     has_expired,
                                                     endpoint_options,
                                                     is_reboot_detected,
                                                     is_sent));
    EXPECT_TRUE(result);
}

///
/// @brief Tests the behavior of local_gateway::find_service and local_gateway::stop_find_service
///
/// Expected:
/// - No exception is thrown
/// - service_discovery_manager::local_find_service and service_discovery_manager::local_stop_find_service is invoked
///
TEST_F(LocalGatewayTest, FindService)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_version{0x0001};
    const minor_version_t minor_version{0x0001};

    // Confirm that no exception is thrown
    EXPECT_NO_THROW(m_local_gw->find_service(service_id, instance_id, major_version, minor_version));

    // Confirm that service_discovery_manager::local_find_service is invoked
    // service_discovery_manager::local_find_service set the SD message to FIND_SERVICE
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_sd_message, sd_message::FIND_SERVICE);

    // Confirm that no exception is thrown
    EXPECT_NO_THROW(m_local_gw->stop_find_service(service_id, instance_id, major_version, minor_version));

    // Confirm that service_discovery_manager::local_stop_find_service is invoked
    // service_discovery_manager::local_stop_find_service set the SD message to STOP_FIND_SERVICE
    EXPECT_EQ(m_local_gw->m_sd_mgr.m_sd_message, sd_message::STOP_FIND_SERVICE);
}

///
/// @brief Tests that offer_service and stop_offer service can invoke
///        local_offer_service and local_stop_offer_service from
///        service_discovery_manager class
///
/// Expected:
/// - element is inserted into dummy_offer_map after offer_service is invoked
/// - element is deleted from dummy_offer_map after stop_offer_sercice is invoked
///
TEST_F(LocalGatewayTest, OfferServiceStopOfferService)
{
    /// Initialize variables
    const service_id_t service_id       = 0x01;
    const instance_id_t instance_id     = 0x02;
    const major_version_t major_version = 0x03;
    const minor_version_t minor_version = 0x04;
    offer_service_keys_s offer_key      = {service_id, instance_id, major_version};

    // Clear map to ensure that it is empty
    m_local_gw->m_sd_mgr.dummy_offer_map.clear();

    // Execute tests
    // Insert into map
    m_local_gw->offer_service(service_id, instance_id, major_version, minor_version);

    // Check that map was updated
    EXPECT_FALSE(m_local_gw->m_sd_mgr.dummy_offer_map.empty());
    EXPECT_EQ(minor_version, m_local_gw->m_sd_mgr.dummy_offer_map[offer_key]);

    // Execute tests
    m_local_gw->stop_offer_service(service_id, instance_id, major_version, minor_version);

    // Check that map is now empty
    EXPECT_TRUE(m_local_gw->m_sd_mgr.dummy_offer_map.empty());
}

///
/// @brief Tests change of availability status when service is offered
///
/// Expected:
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_major_version is equal to expected_major_version (0x03)
/// - actual_minor_version is equal to expected_minor_version(0x04)
/// - actual_endpoints is not empty
/// - contents of the map are correct
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (true)
/// - actual_is_available is equal to expected_is_avaialble (true)
/// - actual_is_expired is false
/// - actual_status is equal to expected_status (E_UPDATED)
///
TEST_F(LocalGatewayTest, OnChangeAvailabilityStatusIsAvailableIsTrue)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const bool expected_is_reboot_detected       = true;
    const bool expected_is_available             = true;
    const minor_version_t expected_minor_version = 0x04;
    const e_availability_status expected_status  = e_availability_status::E_UPDATED;
    const protocol_type expected_protocol        = protocol_type::TCP;
    const port_t expected_port                   = 117;
    const uint32_t expected_addr                 = 0xC0A80001;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint;
    endpoint.emplace_back(ip_option);

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    minor_version_t actual_minor_version = 0x00;
    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;
    bool actual_is_reboot_detected      = false;
    bool actual_is_available            = false;
    bool actual_is_expired              = true;
    e_availability_status actual_status = e_availability_status::E_OFFER_TTL_EXPIRED;
    bool is_callback_invoked            = false;

    // Register availability handler
    m_local_gw->register_availability_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                  bool is_reboot_detected,
                                                  bool is_available,
                                                  bool is_expired,
                                                  e_availability_status status) {
        is_callback_invoked       = true;
        actual_service_id         = service_id;
        actual_instance_id        = instance_id;
        actual_major_version      = major_version;
        actual_minor_version      = minor_version;
        actual_endpoints          = endpoints;
        actual_is_reboot_detected = is_reboot_detected;
        actual_is_available       = is_available;
        actual_is_expired         = is_expired;
        actual_status             = status;
    });

    // Execute test
    m_local_gw->on_change_availability_status(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              expected_minor_version,
                                              expected_is_reboot_detected,
                                              expected_is_available,
                                              endpoint);

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_minor_version, actual_minor_version);
    EXPECT_FALSE(actual_endpoints.empty());
    EXPECT_EQ(expected_addr, actual_endpoints[expected_protocol].first);
    EXPECT_EQ(expected_port, actual_endpoints[expected_protocol].second);
    EXPECT_EQ(expected_is_reboot_detected, actual_is_reboot_detected);
    EXPECT_EQ(expected_is_available, actual_is_available);
    EXPECT_FALSE(actual_is_expired);
    EXPECT_EQ(expected_status, actual_status);
}

///
/// @brief Tests change of availability status when service offer is stopped
///
/// Expected:
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_major_version is equal to expected_major_version (0x03)
/// - actual_minor_version is equal to expected_minor_version(0x04)
/// - actual_endpoints is empty
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (true)
/// - actual_is_available is equal to expected_is_avaialble (true)
/// - actual_is_expired is false
/// - actual_status is equal to expected_status (E_UPDATED)
///
TEST_F(LocalGatewayTest, OnChangeAvailabilityStatusIsAvailableIsFalse)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const bool expected_is_reboot_detected       = false;
    const bool expected_is_available             = false;
    const minor_version_t expected_minor_version = 0x04;
    const e_availability_status expected_status  = e_availability_status::E_UPDATED;
    const protocol_type expected_protocol        = protocol_type::TCP;
    const port_t expected_port                   = 117;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint;
    endpoint.emplace_back(ip_option);

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    minor_version_t actual_minor_version = 0x00;
    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;
    bool actual_is_reboot_detected      = true;
    bool actual_is_available            = true;
    bool actual_is_expired              = true;
    e_availability_status actual_status = e_availability_status::E_OFFER_TTL_EXPIRED;
    bool is_callback_invoked            = false;

    // Register availability handler
    m_local_gw->register_availability_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                  bool is_reboot_detected,
                                                  bool is_available,
                                                  bool is_expired,
                                                  e_availability_status status) {
        is_callback_invoked       = true;
        actual_service_id         = service_id;
        actual_instance_id        = instance_id;
        actual_major_version      = major_version;
        actual_minor_version      = minor_version;
        actual_endpoints          = endpoints;
        actual_is_reboot_detected = is_reboot_detected;
        actual_is_available       = is_available;
        actual_is_expired         = is_expired;
        actual_status             = status;
    });

    // Execute test
    m_local_gw->on_change_availability_status(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              expected_minor_version,
                                              expected_is_reboot_detected,
                                              expected_is_available,
                                              endpoint);

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_minor_version, actual_minor_version);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_EQ(expected_is_reboot_detected, actual_is_reboot_detected);
    EXPECT_EQ(expected_is_available, actual_is_available);
    EXPECT_FALSE(actual_is_expired);
    EXPECT_EQ(expected_status, actual_status);
}

///
/// @brief Tests change of availability status when availability handler
///        is not registered
///
/// Expected:
/// - actual values are not updated
///
TEST_F(LocalGatewayTest, OnChangeAvailabilityStatusCallbackNotRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const bool expected_is_reboot_detected       = false;
    const bool expected_is_available             = false;
    const minor_version_t expected_minor_version = 0x04;
    const e_availability_status expected_status  = e_availability_status::E_UPDATED;
    const protocol_type expected_protocol        = protocol_type::TCP;
    const port_t expected_port                   = 117;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint;
    endpoint.emplace_back(ip_option);

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    minor_version_t actual_minor_version = 0x00;
    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;
    bool actual_is_reboot_detected      = true;
    bool actual_is_available            = true;
    bool actual_is_expired              = true;
    e_availability_status actual_status = e_availability_status::E_OFFER_TTL_EXPIRED;

    // Execute test
    m_local_gw->on_change_availability_status(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              expected_minor_version,
                                              expected_is_reboot_detected,
                                              expected_is_available,
                                              endpoint);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_minor_version, actual_minor_version);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_NE(expected_is_reboot_detected, actual_is_reboot_detected);
    EXPECT_NE(expected_is_available, actual_is_available);
    EXPECT_TRUE(actual_is_expired);
    EXPECT_NE(expected_status, actual_status);
}

///
/// @brief Tests change of availability status when service is offered but dynamic_pointer_cast fails for option
///
/// Expected:
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_major_version is equal to expected_major_version (0x03)
/// - actual_minor_version is equal to expected_minor_version(0x04)
/// - actual_endpoints is empty
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (true)
/// - actual_is_available is equal to expected_is_avaialble (true)
/// - actual_is_expired is false
/// - actual_status is equal to expected_status (E_UPDATED)
///
TEST_F(LocalGatewayTest, OnChangeAvailabilityStatusDynamicPointerCastFails)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const bool expected_is_reboot_detected       = true;
    const bool expected_is_available             = true;
    const minor_version_t expected_minor_version = 0x04;
    const e_availability_status expected_status  = e_availability_status::E_UPDATED;
    std::shared_ptr<option_impl> option          = std::make_shared<option_impl>();

    option_arr_t endpoint;
    endpoint.emplace_back(option);

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    minor_version_t actual_minor_version = 0x00;
    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;
    bool actual_is_reboot_detected      = false;
    bool actual_is_available            = false;
    bool actual_is_expired              = true;
    e_availability_status actual_status = e_availability_status::E_OFFER_TTL_EXPIRED;
    bool is_callback_invoked            = false;

    // Register availability handler
    m_local_gw->register_availability_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                  bool is_reboot_detected,
                                                  bool is_available,
                                                  bool is_expired,
                                                  e_availability_status status) {
        is_callback_invoked       = true;
        actual_service_id         = service_id;
        actual_instance_id        = instance_id;
        actual_major_version      = major_version;
        actual_minor_version      = minor_version;
        actual_endpoints          = endpoints;
        actual_is_reboot_detected = is_reboot_detected;
        actual_is_available       = is_available;
        actual_is_expired         = is_expired;
        actual_status             = status;
    });

    // Execute test
    m_local_gw->on_change_availability_status(expected_service_id,
                                              expected_instance_id,
                                              expected_major_version,
                                              expected_minor_version,
                                              expected_is_reboot_detected,
                                              expected_is_available,
                                              endpoint);

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_minor_version, actual_minor_version);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_EQ(expected_is_reboot_detected, actual_is_reboot_detected);
    EXPECT_EQ(expected_is_available, actual_is_available);
    EXPECT_FALSE(actual_is_expired);
    EXPECT_EQ(expected_status, actual_status);
}

///
/// @brief Tests expiration of offer service TTL when availability handler
///        is registered.
///
/// Expected:
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_major_version is equal to expected_major_version (0x03)
/// - actual_minor_version is equal to expected_minor_version(0x04)
/// - actual_endpoints is empty
/// - actual_is_reboot_detected is false
/// - actual_is_available is false
/// - actual_is_expired is true
/// - actual_status is equal to expected_status (E_TTL_OFFER_EXPIRED)
///
TEST_F(LocalGatewayTest, OnTtlExpiryOfferServiceCallbackRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const minor_version_t expected_minor_version = 0x04;
    const e_availability_status expected_status  = e_availability_status::E_OFFER_TTL_EXPIRED;

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    minor_version_t actual_minor_version = 0x00;
    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;
    bool actual_is_reboot_detected      = true;
    bool actual_is_available            = true;
    bool actual_is_expired              = false;
    e_availability_status actual_status = e_availability_status::E_UPDATED;
    bool is_callback_invoked            = false;

    // Register availability handler
    m_local_gw->register_availability_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  minor_version_t minor_version,
                                                  const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                  bool is_reboot_detected,
                                                  bool is_available,
                                                  bool is_expired,
                                                  e_availability_status status) {
        is_callback_invoked       = true;
        actual_service_id         = service_id;
        actual_instance_id        = instance_id;
        actual_major_version      = major_version;
        actual_minor_version      = minor_version;
        actual_endpoints          = endpoints;
        actual_is_reboot_detected = is_reboot_detected;
        actual_is_available       = is_available;
        actual_is_expired         = is_expired;
        actual_status             = status;
    });

    // Execute test
    m_local_gw->on_ttl_expiry_offer_service(expected_service_id,
                                            expected_instance_id,
                                            expected_major_version,
                                            expected_minor_version);

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_minor_version, actual_minor_version);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_FALSE(actual_is_reboot_detected);
    EXPECT_FALSE(actual_is_available);
    EXPECT_TRUE(actual_is_expired);
    EXPECT_EQ(expected_status, actual_status);
}

///
/// @brief Tests expiration of offer service TTL when availability handler is not
///        registered.
///
/// Expected:
/// - actual values are not updated
///
TEST_F(LocalGatewayTest, OnTtlExpiryOfferServiceCallbackNotRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const minor_version_t expected_minor_version = 0x04;
    const e_availability_status expected_status  = e_availability_status::E_OFFER_TTL_EXPIRED;

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    minor_version_t actual_minor_version = 0x00;
    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;
    bool actual_is_reboot_detected      = true;
    bool actual_is_available            = true;
    bool actual_is_expired              = false;
    e_availability_status actual_status = e_availability_status::E_UPDATED;

    // Execute test
    m_local_gw->on_ttl_expiry_offer_service(expected_service_id,
                                            expected_instance_id,
                                            expected_major_version,
                                            expected_minor_version);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_minor_version, actual_minor_version);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_TRUE(actual_is_reboot_detected);
    EXPECT_TRUE(actual_is_available);
    EXPECT_FALSE(actual_is_expired);
    EXPECT_NE(expected_status, actual_status);
}

///
/// @brief Tests the behavior of local_gateway::subscribe when protocol type is udp
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::subscribe is invoked
/// - service_discovery_manager::subscribe is invoked
///
TEST_F(LocalGatewayTest, SubscribeEventgroupUdp)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;
    eventgroup_id_t eventgroup_id = 0x01;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    endpoint_t endpoint;
    endpoint.first  = 0xc0a8000a;
    endpoint.second = 7000;

    endpoints.emplace(protocol_type::UDP, endpoint);

    // Execute Test
    EXPECT_NO_THROW(m_local_gw->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::subscribe is invoked
    // local_gateway::subscribe invokes service_discovery_manager::local_subscribe
    // and sets the sd_message to SUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Tests the behavior of local_gateway::subscribe when protocol type is tcp
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::subscribe is invoked
/// - service_discovery_manager::subscribe is invoked
///
TEST_F(LocalGatewayTest, SubscribeEventgroupTcp)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;
    eventgroup_id_t eventgroup_id = 0x01;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    endpoint_t endpoint;
    endpoint.first  = 0xc0a8000a;
    endpoint.second = 7000;

    endpoints.emplace(protocol_type::TCP, endpoint);

    // Execute Test
    EXPECT_NO_THROW(m_local_gw->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::subscribe is invoked
    // local_gateway::subscribe invokes service_discovery_manager::local_subscribe
    // and sets the sd_message to SUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Tests the behavior of local_gateway::subscribe when protocol type is udp_tcp
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::subscribe is invoked
/// - service_discovery_manager::subscribe is invoked
///
TEST_F(LocalGatewayTest, SubscribeEventgroupUdpTcp)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    minor_version_t minor_version = 0x00000000;
    eventgroup_id_t eventgroup_id = 0x01;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    endpoint_t endpoint;
    endpoint.first  = 0xc0a8000a;
    endpoint.second = 7000;

    endpoints.emplace(protocol_type::UDP_TCP, endpoint);

    // Execute Test
    EXPECT_NO_THROW(m_local_gw->subscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::subscribe is invoked
    // local_gateway::subscribe invokes service_discovery_manager::local_subscribe
    // and sets the sd_message to SUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::SUBSCRIBE);
}

///
/// @brief Tests the behavior of local_gateway::unsubscribe when protocol type is udp
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::unsubscribe is invoked
/// - service_discovery_manager::unsubscribe is invoked
///
TEST_F(LocalGatewayTest, UnsubscribeEventgroupUdp)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    eventgroup_id_t eventgroup_id = 0x01;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    endpoint_t endpoint;
    endpoint.first  = 0xc0a8000a;
    endpoint.second = 7000;

    endpoints.emplace(protocol_type::UDP, endpoint);

    // Execute Test
    EXPECT_NO_THROW(m_local_gw->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::unsubscribe is invoked
    // local_gateway::unsubscribe invokes service_discovery_manager::local_unsubscribe
    // and sets the sd_message to UNSUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::UNSUBSCRIBE);
}

///
/// @brief Tests the behavior of local_gateway::unsubscribe when protocol type is tcp
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::unsubscribe is invoked
/// - service_discovery_manager::unsubscribe is invoked
///
TEST_F(LocalGatewayTest, UnsubscribeEventgroupTcp)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    eventgroup_id_t eventgroup_id = 0x01;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    endpoint_t endpoint;
    endpoint.first  = 0xc0a8000a;
    endpoint.second = 7000;

    endpoints.emplace(protocol_type::TCP, endpoint);

    // Execute Test
    EXPECT_NO_THROW(m_local_gw->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::unsubscribe is invoked
    // local_gateway::unsubscribe invokes service_discovery_manager::local_unsubscribe
    // and sets the sd_message to UNSUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::UNSUBSCRIBE);
}

///
/// @brief Tests the behavior of local_gateway::unsubscribe when protocol type is tcp
///
/// Expected:
/// - no exception is thrown
/// - local_gateway::unsubscribe is invoked
/// - service_discovery_manager::unsubscribe is invoked
///
TEST_F(LocalGatewayTest, UnsubscribeEventgroupUdpTcp)
{
    service_id_t service_id       = 0x0063;
    instance_id_t instance_id     = 0x0013;
    major_version_t major_version = 0x01;
    eventgroup_id_t eventgroup_id = 0x01;
    ara::core::Map<protocol_type, endpoint_t> endpoints;
    endpoint_t endpoint;
    endpoint.first  = 0xc0a8000a;
    endpoint.second = 7000;

    endpoints.emplace(protocol_type::UDP_TCP, endpoint);

    // Execute Test
    EXPECT_NO_THROW(m_local_gw->unsubscribe(service_id, instance_id, major_version, eventgroup_id, endpoints));

    // Confirm that local_gateway::unsubscribe is invoked
    // local_gateway::unsubscribe invokes service_discovery_manager::local_unsubscribe
    // and sets the sd_message to UNSUBSCRIBE
    EXPECT_EQ(service_discovery_manager::get().m_sd_message, sd_message::UNSUBSCRIBE);
}

///
/// @brief Tests change of client subscription status when subscription handler is registered
///
/// Expected:
/// - no exception is thrown
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x0063)
/// - actual_instance_id is equal to expected_instance_id (0x0013)
/// - actual_eventgroup_id is equal to expected_eventgroup_id(0x01)
/// - actual_major_version is equal to expected_major_version (0x01)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_has_expired is equal to expected_has_expired (false)
/// - actual_mcast_endpoint is equal to expected_mcast_endpoint (0x0ca80114, 0x7000)
/// - actual_is_reboot_detected is equal to expected_is_reboot_detected (false)
/// - actual_is_sent is equal to expected_is_sent (true)
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatus)
{
    // Initialize expected variables
    const service_id_t expected_service_id       = 0x0063;
    const instance_id_t expected_instance_id     = 0x0013;
    const eventgroup_id_t expected_eventgroup_id = 0x01;
    const major_version_t expected_major_version = 0x01;
    const bool expected_is_subscribed            = true;
    const bool expected_has_expired              = false;
    const bool expected_is_reboot_detected       = false;
    const bool expected_is_sent                  = true;
    endpoint_t expected_mcast_endpoint           = std::make_pair(0x0ca80114, 0x7000);
    option_arr_t expected_endpoint_options;

    IP_address_t ip_address;
    ip_address.emplace_back(0x0c);
    ip_address.emplace_back(0xa8);
    ip_address.emplace_back(0x01);
    ip_address.emplace_back(0x14);
    option_ptr_t ip_option = std::make_shared<ip_option_impl>(0x7000, protocol_type::UDP, ip_address);

    expected_endpoint_options.emplace_back(ip_option);

    // Initialize actual result variables
    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    eventgroup_id_t actual_eventgroup_id = 0x00;
    major_version_t actual_major_version = 0x00;
    bool actual_is_subscribed            = false;
    bool actual_has_expired              = true;
    bool actual_is_reboot_detected       = true;
    bool actual_is_sent                  = false;
    bool is_callback_invoked             = false;
    endpoint_t actual_mcast_endpoint;

    // Register subscrition handler
    m_local_gw->register_subscription_handler([&](service_id_t service_id,
                                                  instance_id_t instance_id,
                                                  major_version_t major_version,
                                                  eventgroup_id_t eventgroup_id,
                                                  const endpoint_t& mcast_endpoint,
                                                  bool is_reboot_detected,
                                                  bool is_subscribed,
                                                  bool has_expired,
                                                  bool is_sent) {
        is_callback_invoked       = true;
        actual_service_id         = service_id;
        actual_instance_id        = instance_id;
        actual_major_version      = major_version;
        actual_eventgroup_id      = eventgroup_id;
        actual_mcast_endpoint     = mcast_endpoint;
        actual_is_reboot_detected = is_reboot_detected;
        actual_is_subscribed      = is_subscribed;
        actual_has_expired        = has_expired;
        actual_is_sent            = is_sent;
    });

    // Execute test
    EXPECT_NO_THROW(m_local_gw->on_change_client_subscription_status(expected_service_id,
                                                                     expected_instance_id,
                                                                     expected_eventgroup_id,
                                                                     expected_major_version,
                                                                     expected_is_subscribed,
                                                                     expected_has_expired,
                                                                     expected_endpoint_options,
                                                                     expected_is_reboot_detected,
                                                                     expected_is_sent));

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_TRUE(actual_is_subscribed);
    EXPECT_FALSE(actual_has_expired);
    EXPECT_EQ(expected_mcast_endpoint, actual_mcast_endpoint);
    EXPECT_FALSE(actual_is_reboot_detected);
    EXPECT_TRUE(actual_is_sent);
}

///
/// @brief Tests change of client subscription status when subscription handler is not registered
///
/// Expected:
/// - no exception is thrown
/// - actual values are not updated
///
TEST_F(LocalGatewayTest, OnChangeClientSubscriptionStatusCallbackNotRegistered)
{
    // Initialize expected variables
    const service_id_t expected_service_id       = 0x0063;
    const instance_id_t expected_instance_id     = 0x0013;
    const eventgroup_id_t expected_eventgroup_id = 0x01;
    const major_version_t expected_major_version = 0x01;
    const bool expected_is_subscribed            = true;
    const bool expected_has_expired              = false;
    const bool expected_is_reboot_detected       = false;
    const bool expected_is_sent                  = true;
    endpoint_t expected_mcast_endpoint           = std::make_pair(0x0ca80114, 0x7000);
    option_arr_t expected_endpoint_options;

    IP_address_t ip_address;
    ip_address.emplace_back(0x0c);
    ip_address.emplace_back(0xa8);
    ip_address.emplace_back(0x01);
    ip_address.emplace_back(0x14);
    option_ptr_t ip_option = std::make_shared<ip_option_impl>(0x7000, protocol_type::UDP, ip_address);

    expected_endpoint_options.emplace_back(ip_option);

    // Initialize actual result variables
    service_id_t actual_service_id       = 0x0000;
    instance_id_t actual_instance_id     = 0x0000;
    eventgroup_id_t actual_eventgroup_id = 0x00;
    major_version_t actual_major_version = 0x00;
    bool actual_is_subscribed            = false;
    bool actual_has_expired              = true;
    bool actual_is_reboot_detected       = true;
    bool actual_is_sent                  = false;
    bool is_callback_invoked             = false;
    endpoint_t actual_mcast_endpoint     = std::make_pair(0x00000000, 0x0000);

    // Execute test
    EXPECT_NO_THROW(m_local_gw->on_change_client_subscription_status(expected_service_id,
                                                                     expected_instance_id,
                                                                     expected_eventgroup_id,
                                                                     expected_major_version,
                                                                     expected_is_subscribed,
                                                                     expected_has_expired,
                                                                     expected_endpoint_options,
                                                                     expected_is_reboot_detected,
                                                                     expected_is_sent));

    // Assertion
    EXPECT_FALSE(is_callback_invoked);
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_eventgroup_id, actual_eventgroup_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_FALSE(actual_is_subscribed);
    EXPECT_TRUE(actual_has_expired);
    EXPECT_NE(expected_mcast_endpoint, actual_mcast_endpoint);
    EXPECT_TRUE(actual_is_reboot_detected);
    EXPECT_FALSE(actual_is_sent);
}

///
/// @brief Tests on_change_server_subscriber_status when callback is registered
///
/// Expected:
/// - no exception is thrown when invoking m_sd_mgr.m_lg_server_subscribe_cbk
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_major_version is equal to expected_major_version (0x03)
/// - actual_eventgroup_id is equal to expected_eventgroup_id (0x04)
/// - actual_endpoints is not empty and contents are correct
/// - actual_request_flag is equal to expected_request_flag (true)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_has_expired is equal to expected_has_expired (false)
/// - actual_is_sent is equal to expected_is_sent (true)
///
TEST_F(LocalGatewayTest, OnChangeServerSubscriberStatusCallbackRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const bool expected_is_subscribed            = true;
    const bool expected_has_expired              = false;
    const bool expected_request_flag             = true;
    const bool expected_is_sent                  = true;
    const port_t expected_port                   = 123;
    const protocol_type expected_protocol        = protocol_type::TCP;
    const ip_addr_t expected_address             = 0xC0A80001;

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    eventgroup_id_t actual_eventgroup_id = 0x00;
    bool actual_is_subscribed            = false;
    bool actual_has_expired              = true;
    bool actual_request_flag             = false;
    bool actual_is_sent                  = false;
    bool is_callback_invoked             = false;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(ip_option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Register subscriber handler
    m_local_gw->register_subscriber_handler([&](service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_version,
                                                eventgroup_id_t eventgroup_id,
                                                const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                bool request_flag,
                                                bool is_subscribed,
                                                bool has_expired,
                                                bool is_sent) {
        is_callback_invoked  = true;
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_eventgroup_id = eventgroup_id;
        actual_endpoints     = endpoints;
        actual_request_flag  = request_flag;
        actual_is_subscribed = is_subscribed;
        actual_has_expired   = has_expired;
        actual_is_sent       = is_sent;
    });

    // Execute test
    EXPECT_NO_THROW(m_local_gw->on_change_server_subscriber_status(expected_service_id,
                                                                   expected_instance_id,
                                                                   expected_eventgroup_id,
                                                                   expected_major_version,
                                                                   expected_is_subscribed,
                                                                   expected_has_expired,
                                                                   endpoint_options,
                                                                   expected_request_flag,
                                                                   expected_is_sent));

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_eventgroup_id, actual_eventgroup_id);
    EXPECT_FALSE(actual_endpoints.empty());
    EXPECT_EQ(expected_address, actual_endpoints[expected_protocol].first);
    EXPECT_EQ(expected_port, actual_endpoints[expected_protocol].second);
    EXPECT_EQ(expected_request_flag, actual_request_flag);
    EXPECT_EQ(expected_is_subscribed, actual_is_subscribed);
    EXPECT_EQ(expected_has_expired, actual_has_expired);
    EXPECT_EQ(expected_is_sent, actual_is_sent);
}

///
/// @brief Tests on_change_server_subscriber_status when callback is not registered
///
/// Expected:
/// - actual values are not updated
///
TEST_F(LocalGatewayTest, OnChangeServerSubscriberStatusCallbackNotRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const bool expected_is_subscribed            = true;
    const bool expected_has_expired              = false;
    const bool expected_request_flag             = true;
    const bool expected_is_sent                  = true;
    const port_t expected_port                   = 123;
    const protocol_type expected_protocol        = protocol_type::TCP;

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    eventgroup_id_t actual_eventgroup_id = 0x00;
    bool actual_is_subscribed            = false;
    bool actual_has_expired              = true;
    bool actual_request_flag             = false;
    bool actual_is_sent                  = false;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(ip_option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Execute test
    m_local_gw->on_change_server_subscriber_status(expected_service_id,
                                                   expected_instance_id,
                                                   expected_eventgroup_id,
                                                   expected_major_version,
                                                   expected_is_subscribed,
                                                   expected_has_expired,
                                                   endpoint_options,
                                                   expected_request_flag,
                                                   expected_is_sent);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_NE(expected_major_version, actual_major_version);
    EXPECT_NE(expected_eventgroup_id, actual_eventgroup_id);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_NE(expected_request_flag, actual_request_flag);
    EXPECT_NE(expected_is_subscribed, actual_is_subscribed);
    EXPECT_NE(expected_has_expired, actual_has_expired);
    EXPECT_NE(expected_is_sent, actual_is_sent);
}

///
/// @brief Tests on_change_server_subscriber_status when callback is registered and dynamic_pointer_cast fails for option
///
/// Expected:
/// - no exception is thrown when invoking m_sd_mgr.m_lg_server_subscribe_cbk
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_major_version is equal to expected_major_version (0x03)
/// - actual_eventgroup_id is equal to expected_eventgroup_id (0x04)
/// - actual_endpoints is empty
/// - actual_request_flag is equal to expected_request_flag (true)
/// - actual_is_subscribed is equal to expected_is_subscribed (true)
/// - actual_has_expired is equal to expected_has_expired (false)
/// - actual_is_sent is equal to expected_is_sent (true)
///
TEST_F(LocalGatewayTest, OnChangeServerSubscriberStatusDynamicPointerCastFails)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const bool expected_is_subscribed            = true;
    const bool expected_has_expired              = false;
    const bool expected_request_flag             = true;
    const bool expected_is_sent                  = true;

    service_id_t actual_service_id       = 0x00;
    instance_id_t actual_instance_id     = 0x00;
    major_version_t actual_major_version = 0x00;
    eventgroup_id_t actual_eventgroup_id = 0x00;
    bool actual_is_subscribed            = false;
    bool actual_has_expired              = true;
    bool actual_request_flag             = false;
    bool actual_is_sent                  = false;
    bool is_callback_invoked             = false;
    std::shared_ptr<option_impl> option  = std::make_shared<option_impl>();

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Register subscriber handler
    m_local_gw->register_subscriber_handler([&](service_id_t service_id,
                                                instance_id_t instance_id,
                                                major_version_t major_version,
                                                eventgroup_id_t eventgroup_id,
                                                const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                                bool request_flag,
                                                bool is_subscribed,
                                                bool has_expired,
                                                bool is_sent) {
        is_callback_invoked  = true;
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major_version = major_version;
        actual_eventgroup_id = eventgroup_id;
        actual_endpoints     = endpoints;
        actual_request_flag  = request_flag;
        actual_is_subscribed = is_subscribed;
        actual_has_expired   = has_expired;
        actual_is_sent       = is_sent;
    });

    // Execute test
    EXPECT_NO_THROW(m_local_gw->on_change_server_subscriber_status(expected_service_id,
                                                                   expected_instance_id,
                                                                   expected_eventgroup_id,
                                                                   expected_major_version,
                                                                   expected_is_subscribed,
                                                                   expected_has_expired,
                                                                   endpoint_options,
                                                                   expected_request_flag,
                                                                   expected_is_sent));

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_EQ(expected_major_version, actual_major_version);
    EXPECT_EQ(expected_eventgroup_id, actual_eventgroup_id);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_EQ(expected_request_flag, actual_request_flag);
    EXPECT_EQ(expected_is_subscribed, actual_is_subscribed);
    EXPECT_EQ(expected_has_expired, actual_has_expired);
    EXPECT_EQ(expected_is_sent, actual_is_sent);
}

///
/// @brief Tests request_tcp_state when callback is registered and TCP endpoints
///        are configured
///
/// Expected:
/// - no exception is thrown when m_sd_mgr.m_tcp_state_cbk is invoked
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_endpoints is not empty and contents are correct
/// - m_subscribe_response of m_sd_mgr is true
///
TEST_F(LocalGatewayTest, RequestTcpStateCallbackRegisteredTcpEndpointsSet)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const port_t expected_port                   = 123;
    const protocol_type expected_protocol        = protocol_type::TCP;
    const ip_addr_t expected_address             = 0xC0A80001;

    service_id_t actual_service_id   = 0x00;
    instance_id_t actual_instance_id = 0x00;
    bool is_callback_invoked         = false;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(ip_option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Register tcp_state handler
    m_local_gw->register_tcp_state_handler([&](service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major,
                                               const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                               bool& is_connected) {
        actual_service_id   = service_id;
        actual_instance_id  = instance_id;
        actual_endpoints    = endpoints;
        is_callback_invoked = true;
        is_connected        = true;
    });

    // Set global m_subscriber_response of m_sd_mgr to false
    m_local_gw->m_sd_mgr.m_subscribe_response = false;

    // Execute test
    EXPECT_NO_THROW(m_local_gw->request_tcp_state(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  endpoint_options));

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_FALSE(actual_endpoints.empty());
    EXPECT_EQ(expected_address, actual_endpoints[expected_protocol].first);
    EXPECT_EQ(expected_port, actual_endpoints[expected_protocol].second);
    EXPECT_TRUE(m_local_gw->m_sd_mgr.m_subscribe_response);
}

///
/// @brief Tests request_tcp_state when callback is registered and UDP endpoints
///        are configured
///
/// Expected:
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_endpoints is not empty and contents are correct
/// - m_subscribe_response of m_sd_mgr is false
///
TEST_F(LocalGatewayTest, RequestTcpStateCallbackRegisteredUdpEndpointsSet)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const port_t expected_port                   = 123;
    const protocol_type expected_protocol        = protocol_type::UDP;
    const ip_addr_t expected_address             = 0xC0A80001;

    service_id_t actual_service_id   = 0x00;
    instance_id_t actual_instance_id = 0x00;
    bool is_callback_invoked         = false;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(ip_option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Register tcp_state handler
    m_local_gw->register_tcp_state_handler([&](service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major,
                                               const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                               bool& is_connected) {
        actual_service_id   = service_id;
        actual_instance_id  = instance_id;
        actual_endpoints    = endpoints;
        is_callback_invoked = true;
        is_connected        = false;
    });

    // Set global m_subscriber_response of m_sd_mgr to true
    m_local_gw->m_sd_mgr.m_subscribe_response = true;

    // Execute test
    m_local_gw->request_tcp_state(expected_service_id,
                                  expected_instance_id,
                                  expected_major_version,
                                  expected_eventgroup_id,
                                  endpoint_options);

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_FALSE(actual_endpoints.empty());
    EXPECT_EQ(expected_address, actual_endpoints[expected_protocol].first);
    EXPECT_EQ(expected_port, actual_endpoints[expected_protocol].second);
    EXPECT_FALSE(m_local_gw->m_sd_mgr.m_subscribe_response);
}

///
/// @brief Tests request_tcp_state when callback is registered but protocol
///        set is invalid
///
/// Expected:
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_endpoints is not empty and contents are correct
/// - m_subscribe_response of m_sd_mgr is false
///
TEST_F(LocalGatewayTest, RequestTcpStateCallbackRegisteredInvalidEndpointProtocolSet)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const port_t expected_port                   = 123;
    const protocol_type expected_protocol        = protocol_type::UNKNOWN;
    const ip_addr_t expected_address             = 0xC0A80001;

    service_id_t actual_service_id   = 0x00;
    instance_id_t actual_instance_id = 0x00;
    bool is_callback_invoked         = false;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(ip_option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Register tcp_state handler
    m_local_gw->register_tcp_state_handler([&](service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major,
                                               const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                               bool& is_connected) {
        actual_service_id   = service_id;
        actual_instance_id  = instance_id;
        actual_endpoints    = endpoints;
        is_callback_invoked = true;
        is_connected        = false;
    });

    // Set global m_subscriber_response of m_sd_mgr to true
    m_local_gw->m_sd_mgr.m_subscribe_response = true;

    // Execute test
    m_local_gw->request_tcp_state(expected_service_id,
                                  expected_instance_id,
                                  expected_major_version,
                                  expected_eventgroup_id,
                                  endpoint_options);

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_FALSE(actual_endpoints.empty());
    EXPECT_EQ(expected_address, actual_endpoints[expected_protocol].first);
    EXPECT_EQ(expected_port, actual_endpoints[expected_protocol].second);
    EXPECT_FALSE(m_local_gw->m_sd_mgr.m_subscribe_response);
}

///
/// @brief Tests request_tcp_state when callback is not registered
///
/// Expected:
/// - actual values are not updated
///
TEST_F(LocalGatewayTest, RequestTcpStateCallbackNotRegistered)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;
    const port_t expected_port                   = 123;
    const protocol_type expected_protocol        = protocol_type::UNKNOWN;

    service_id_t actual_service_id   = 0x00;
    instance_id_t actual_instance_id = 0x00;

    IP_address_t address;
    address.emplace_back(192);
    address.emplace_back(168);
    address.emplace_back(0);
    address.emplace_back(1);

    std::shared_ptr<ip_option_impl> ip_option = std::make_shared<ip_option_impl>(expected_port,
                                                                                 expected_protocol,
                                                                                 address);

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(ip_option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Set global m_subscriber_response of m_sd_mgr to false
    m_local_gw->m_sd_mgr.m_subscribe_response = false;

    // Execute test
    m_local_gw->request_tcp_state(expected_service_id,
                                  expected_instance_id,
                                  expected_major_version,
                                  expected_eventgroup_id,
                                  endpoint_options);

    // Assertion
    EXPECT_NE(expected_service_id, actual_service_id);
    EXPECT_NE(expected_instance_id, actual_instance_id);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_FALSE(m_local_gw->m_sd_mgr.m_subscribe_response);
}

///
/// @brief Tests request_tcp_state when callback is registered and dynamic_pointer_cast fails for option
///
/// Expected:
/// - no exception is thrown when m_sd_mgr.m_tcp_state_cbk is invoked
/// - is_callback_invoked is true
/// - actual_service_id is equal to expected_service_id (0x01)
/// - actual_instance_id is equal to expected_instance_id (0x02)
/// - actual_endpoints is empty
/// - m_subscribe_response of m_sd_mgr is true
///
TEST_F(LocalGatewayTest, RequestTcpStateDynamicPointerCastFails)
{
    // Initialize variables
    const service_id_t expected_service_id       = 0x01;
    const instance_id_t expected_instance_id     = 0x02;
    const major_version_t expected_major_version = 0x03;
    const eventgroup_id_t expected_eventgroup_id = 0x04;

    service_id_t actual_service_id      = 0x00;
    instance_id_t actual_instance_id    = 0x00;
    bool is_callback_invoked            = false;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();

    option_arr_t endpoint_options;
    endpoint_options.emplace_back(option);

    ara::core::Map<protocol_type, endpoint_t> actual_endpoints;

    // Register tcp_state handler
    m_local_gw->register_tcp_state_handler([&](service_id_t service_id,
                                               instance_id_t instance_id,
                                               major_version_t major,
                                               const ara::core::Map<protocol_type, endpoint_t>& endpoints,
                                               bool& is_connected) {
        actual_service_id   = service_id;
        actual_instance_id  = instance_id;
        actual_endpoints    = endpoints;
        is_callback_invoked = true;
        is_connected        = true;
    });

    // Set global m_subscriber_response of m_sd_mgr to false
    m_local_gw->m_sd_mgr.m_subscribe_response = false;

    // Execute test
    EXPECT_NO_THROW(m_local_gw->request_tcp_state(expected_service_id,
                                                  expected_instance_id,
                                                  expected_major_version,
                                                  expected_eventgroup_id,
                                                  endpoint_options));

    // Assertion
    EXPECT_TRUE(is_callback_invoked);
    EXPECT_EQ(expected_service_id, actual_service_id);
    EXPECT_EQ(expected_instance_id, actual_instance_id);
    EXPECT_TRUE(actual_endpoints.empty());
    EXPECT_TRUE(m_local_gw->m_sd_mgr.m_subscribe_response);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
