#include "gtest/gtest.h"

#define private public
#include "service_discovery_manager.h"
#undef private

#include "config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{

namespace testing
{
class SDManagerRebootTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize Endpoints
        src_endpoint = std::make_pair("192.168.1.11", 6000);
        dst_endpoint = std::make_pair("192.168.1.10", 5000);
        tcp_endpoint = std::make_pair("192.168.1.10", 5001);
        udp_endpoint = std::make_pair("192.168.1.10", 5002);

        // Initialize Rx Offer Services
        rx_offer1 = std::make_shared<rx_offer_service>(service_id, instance_id_1, major_ver, minor_ver);
        rx_offer1->set_server_endpoint(src_endpoint);

        rx_offer2 = std::make_shared<rx_offer_service>(service_id, instance_id_2, major_ver, minor_ver);
        rx_offer2->set_server_endpoint(src_endpoint);

        // Initialize Tx Subscribes
        tx_subscribe1 = std::make_shared<tx_subscribe>(service_id, instance_id_1, major_ver, eventgroup_id);
        std::shared_ptr<local_subscriber_s> local_subscriber1 = std::make_shared<local_subscriber_s>();
        local_subscriber1->state                              = e_subscriber_state::SUBSCRIBED;
        tx_subscribe1->add_client_endpoint(source_endpoint_s(), local_subscriber1);

        tx_subscribe2 = std::make_shared<tx_subscribe>(service_id, instance_id_2, major_ver, eventgroup_id);
        std::shared_ptr<local_subscriber_s> local_subscriber2 = std::make_shared<local_subscriber_s>();
        local_subscriber2->state                              = e_subscriber_state::SUBSCRIBED;
        tx_subscribe2->add_client_endpoint(source_endpoint_s(), local_subscriber2);

        // Initialize Tx Finds
        tx_find1 = std::make_shared<tx_find_service>(service_id, instance_id_1, major_ver, minor_ver);
        tx_find1->set_server_endpoint(src_endpoint);

        tx_find2 = std::make_shared<tx_find_service>(service_id, instance_id_2, major_ver, minor_ver);
        tx_find2->set_server_endpoint(src_endpoint);

        // Initialize Rx Subscribe
        rx_subscribe1 = std::make_shared<rx_subscribe>(service_id, instance_id_1, eventgroup_id, major_ver);
        std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
        remote_subscriber->event_endpoint.tcp                  = tcp_endpoint;
        remote_subscriber->event_endpoint.udp                  = udp_endpoint;
        remote_subscriber->src_endpoint                        = src_endpoint;
        remote_subscriber->state                               = e_subscriber_state::SUBSCRIBED;
        rx_subscribe1->add_client_to_list(remote_subscriber);

        // Initialize Tx Offer
        tx_offer1 = std::make_shared<tx_offer_service>("app_name", service_id, instance_id_1, major_ver, minor_ver);

        // Initialize callbacks
        m_sdm.m_lg_availability_cbk     = nullptr;
        m_sdm.m_lg_client_subscribe_cbk = nullptr;
        m_sdm.m_lg_server_subscribe_cbk = nullptr;
    }

    virtual void TearDown() override
    {
        rx_offer1.reset();
        rx_offer2.reset();
        tx_subscribe1.reset();
        tx_subscribe2.reset();
        tx_find1.reset();
        tx_find2.reset();
        rx_subscribe1.reset();
        tx_offer1.reset();

        m_sdm.m_map_handler.clear_rx_offer_map();
        m_sdm.m_map_handler.clear_tx_find_map();
        m_sdm.m_map_handler.clear_tx_subscribe_map();
        m_sdm.m_map_handler.clear_rx_subscribe_map();
        m_sdm.m_map_handler.clear_tx_offer_map();

        m_sdm.m_lg_availability_cbk     = nullptr;
        m_sdm.m_lg_client_subscribe_cbk = nullptr;
        m_sdm.m_lg_server_subscribe_cbk = nullptr;
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    ip_endpoint_t src_endpoint, dst_endpoint;
    ip_endpoint_t tcp_endpoint, udp_endpoint;

    std::shared_ptr<rx_offer_service> rx_offer1, rx_offer2;
    std::shared_ptr<tx_subscribe> tx_subscribe1, tx_subscribe2;
    std::shared_ptr<tx_find_service> tx_find1, tx_find2;
    std::shared_ptr<rx_subscribe> rx_subscribe1;
    std::shared_ptr<tx_offer_service> tx_offer1;

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id_1{0x13};
    const instance_id_t instance_id_2{0x14};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const eventgroup_id_t eventgroup_id{0x0001};
};

///
/// @brief Tests on_reboot_detected for multiple offer instance
///
/// Expected:
/// - Rx Offer Service Map size is 1 and it should be Service-Instance 1
/// - Availability callback for Service-Instance 1 is NOT invoked
/// - Availability callback for Service-Instance 2 is invoked
/// - Tx Subscribe Map is empty
/// - Tx Find for Service-Instance 1 should not start find service
/// - Tx Find for Service-Instance 2 should start find service
///
TEST_F(SDManagerRebootTest, OnRebootDetectedMultipleInstance)
{
    // Initialize Expected Values
    const uint32_t expected_size = 1;
    bool is_instance_1_invoked   = false;
    bool is_instance_2_invoked   = false;

    // Initialize Actual Values
    service_id_t actual_service_id   = 0;
    instance_id_t actual_instance_id = 0;
    major_version_t actual_major     = 0;
    minor_version_t actual_minor     = 0;
    bool actual_is_available         = true;
    bool actual_is_reboot_detected   = false;
    option_arr_t actual_endpoints;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;
    offer_service_keys_s offer_service = {service_id, instance_id_1, major_ver};
    offered_list.emplace_back(offer_service);

    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_1, major_ver, minor_ver, rx_offer1);
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_2, major_ver, minor_ver, rx_offer2);

    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, tx_subscribe1);
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_2, major_ver, eventgroup_id, tx_subscribe2);

    // Initialize Tx Find Map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_1, major_ver, minor_ver, tx_find1);
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_2, major_ver, minor_ver, tx_find2);

    // Set Availability Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   minor_version_t minor,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) {
        if (instance_id_1 == instance)
        {
            is_instance_1_invoked = true;
        }
        else if (instance_id_2 == instance)
        {
            is_instance_2_invoked = true;
        }
        actual_service_id         = service;
        actual_instance_id        = instance;
        actual_major              = major;
        actual_minor              = minor;
        actual_is_available       = is_available;
        actual_is_reboot_detected = is_reboot_detected;
        actual_endpoints          = endpoint_options;
    });
    // Execute test
    m_sdm.on_reboot_detected(src_endpoint, dst_endpoint, false, offered_list);

    // Assertion
    // Rx Offer Service Map should only have 1 Service-Instance
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // Rx Offer Service Map should have the offered Service-Instance 1 in Map
    EXPECT_NE(m_sdm.m_map_handler.get_rx_offer_service(service_id, instance_id_1, major_ver), nullptr);
    // Availability callback for Service-Instance 1 is NOT invoked
    EXPECT_FALSE(is_instance_1_invoked);
    // Availability callback for Service-Instance 2 is invoked
    EXPECT_TRUE(is_instance_2_invoked);
    // Assert actual callback values
    EXPECT_EQ(actual_service_id, service_id);
    EXPECT_EQ(actual_instance_id, instance_id_2);
    EXPECT_EQ(actual_major, major_ver);
    EXPECT_EQ(actual_minor, minor_ver);
    EXPECT_FALSE(actual_is_available);
    EXPECT_TRUE(actual_is_reboot_detected);
    EXPECT_TRUE(actual_endpoints.empty());
    // All subscriptions are deleted
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    // Tx Find for Service-Instance 1 should not start find service
    EXPECT_FALSE(tx_find1->is_state_machine_started());
    // Tx Find for Service-Instance 2 should start find service
    EXPECT_TRUE(tx_find2->is_state_machine_started());
}

///
/// @brief Tests on_reboot_detected for Suback and Offer (Same Service-Instance)
///
/// Expected:
/// - Rx Offer Service Map size is 1 and it should be Service-Instance 1
/// - Availability callback for Service-Instance 1 is NOT invoked
/// - Availability callback for Service-Instance 2 is invoked
/// - Subscribe callback for Service-Instance 1 is invoked
/// - Subscribe callback for Service-Instance 2 is invoked
/// - Tx Subscribe Map is empty
/// - Tx Find for Service-Instance 1 should not start find service
/// - Tx Find for Service-Instance 2 should start find service
///
TEST_F(SDManagerRebootTest, OnRebootDetectedOfferAndSuback)
{
    // Initialize Expected Values
    const uint32_t expected_size     = 1;
    bool is_avail_instance_1_invoked = false;
    bool is_avail_instance_2_invoked = false;
    bool is_sub_instance_1_invoked   = false;
    bool is_sub_instance_2_invoked   = false;

    // Initialize Actual Values
    service_id_t actual_offer_service_id   = 0;
    instance_id_t actual_offer_instance_id = 0;
    major_version_t actual_offer_major     = 0;
    minor_version_t actual_offer_minor     = 0;
    bool actual_offer_is_available         = true;
    bool actual_offer_is_reboot_detected   = false;
    option_arr_t actual_offer_endpoints;

    service_id_t actual_sub_service_id     = 0;
    instance_id_t actual_sub_instance_id_1 = 0;
    instance_id_t actual_sub_instance_id_2 = 0;
    minor_version_t actual_sub_eventgroup  = 0;
    major_version_t actual_sub_major       = 0;
    bool actual_sub_is_subscribed          = false;
    bool actual_sub_has_expired            = true;
    option_arr_t actual_sub_endpoints;
    bool actual_sub_is_reboot_detected = false;
    bool actual_sub_is_subscribe_sent  = false;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;
    offer_service_keys_s offer_service = {service_id, instance_id_1, major_ver};
    offered_list.emplace_back(offer_service);

    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_1, major_ver, minor_ver, rx_offer1);
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_2, major_ver, minor_ver, rx_offer2);

    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, tx_subscribe1);
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_2, major_ver, eventgroup_id, tx_subscribe2);

    // Initialize Tx Find Map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_1, major_ver, minor_ver, tx_find1);
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_2, major_ver, minor_ver, tx_find2);

    // Set Availability Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   minor_version_t minor,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) {
        if (instance_id_1 == instance)
        {
            is_avail_instance_1_invoked = true;
        }
        else if (instance_id_2 == instance)
        {
            is_avail_instance_2_invoked = true;
        }
        actual_offer_service_id         = service;
        actual_offer_instance_id        = instance;
        actual_offer_major              = major;
        actual_offer_minor              = minor;
        actual_offer_is_available       = is_available;
        actual_offer_is_reboot_detected = is_reboot_detected;
        actual_offer_endpoints          = endpoint_options;
    });

    // Set Client Subscribe Callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool is_reboot_detected,
                                       bool is_subscribe_sent) {
        if (instance_id_1 == instance)
        {
            is_sub_instance_1_invoked = true;
            actual_sub_instance_id_1  = instance;
        }
        else if (instance_id_2 == instance)
        {
            is_sub_instance_2_invoked = true;
            actual_sub_instance_id_2  = instance;
        }
        actual_sub_service_id         = service;
        actual_sub_major              = major;
        actual_sub_eventgroup         = eventgroup;
        actual_sub_is_subscribed      = is_subscribed;
        actual_sub_has_expired        = has_expired;
        actual_sub_endpoints          = endpoint_options;
        actual_sub_is_reboot_detected = is_reboot_detected;
        actual_sub_is_subscribe_sent  = is_subscribe_sent;
    });

    // Execute test
    m_sdm.on_reboot_detected(src_endpoint, dst_endpoint, true, offered_list);

    // Assertion
    // Rx Offer Service Map should only have 1 Service-Instance
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // Rx Offer Service Map should have the offered Service-Instance 1 in Map
    EXPECT_NE(m_sdm.m_map_handler.get_rx_offer_service(service_id, instance_id_1, major_ver), nullptr);
    // Availability callback for Service-Instance 1 is NOT invoked
    EXPECT_FALSE(is_avail_instance_1_invoked);
    // Availability callback for Service-Instance 2 is invoked
    EXPECT_TRUE(is_avail_instance_2_invoked);
    // Assert actual availability callback values
    EXPECT_EQ(actual_offer_service_id, service_id);
    EXPECT_EQ(actual_offer_instance_id, instance_id_2);
    EXPECT_EQ(actual_offer_major, major_ver);
    EXPECT_EQ(actual_offer_minor, minor_ver);
    EXPECT_FALSE(actual_offer_is_available);
    EXPECT_TRUE(actual_offer_is_reboot_detected);
    EXPECT_TRUE(actual_offer_endpoints.empty());
    // All subscriptions are deleted
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    // Subscription callback for Service-Instance 1 is invoked
    EXPECT_TRUE(is_sub_instance_1_invoked);
    // Subscription callback for Service-Instance 2 is invoked
    EXPECT_TRUE(is_sub_instance_2_invoked);
    // Assert actual subscription callback values
    EXPECT_EQ(actual_sub_service_id, service_id);
    EXPECT_EQ(actual_sub_instance_id_1, instance_id_1);
    EXPECT_EQ(actual_sub_instance_id_2, instance_id_2);
    EXPECT_EQ(actual_sub_major, major_ver);
    EXPECT_EQ(actual_sub_eventgroup, eventgroup_id);
    EXPECT_TRUE(actual_sub_is_subscribed);
    EXPECT_FALSE(actual_sub_has_expired);
    EXPECT_TRUE(actual_sub_endpoints.empty());
    EXPECT_TRUE(actual_sub_is_reboot_detected);
    EXPECT_TRUE(actual_sub_is_subscribe_sent);
    // Tx Find for Service-Instance 1 should not start find service
    EXPECT_FALSE(tx_find1->is_state_machine_started());
    // Tx Find for Service-Instance 2 should start find service
    EXPECT_TRUE(tx_find2->is_state_machine_started());
}

///
/// @brief Tests on_reboot_detected when maps are empty
///
/// Expected:
/// - Rx Offer Service Map is empty
/// - Tx Subscribe Map is empty
/// - Tx Find Map is empty
/// - Rx Subscribe Map is empty
/// - Client state machines are not started
/// - Availability callback is NOT invoked
/// - Tx Subscribe callback is NOT invoked
/// - Rx Subscribe callback is NOT invoked
///
TEST_F(SDManagerRebootTest, OnRebootDetectedMapsAreEmpty)
{
    // Initialize Expected Values
    bool is_avail_invoked  = false;
    bool is_tx_sub_invoked = false;
    bool is_rx_sub_invoked = false;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;

    // Set Availability Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   minor_version_t minor,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) { is_avail_invoked = true; });

    // Set Client Subscribe Callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool is_reboot_detected,
                                       bool is_send_failed) { is_tx_sub_invoked = true; });

    // Set Server Subscribe Callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool request_flag,
                                       bool is_sent) { is_rx_sub_invoked = true; });

    // Execute test
    m_sdm.on_reboot_detected(src_endpoint, dst_endpoint, false, offered_list);

    // Assertion
    // Maps Are Empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_offer_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_find_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
    // Tx Find for Service-Instance 1 should not start find service
    EXPECT_FALSE(tx_find1->is_state_machine_started());
    // Tx Find for Service-Instance 2 should not start find service
    EXPECT_FALSE(tx_find2->is_state_machine_started());
    // Callbacks are not invoked
    EXPECT_FALSE(is_avail_invoked);
    EXPECT_FALSE(is_tx_sub_invoked);
    EXPECT_FALSE(is_rx_sub_invoked);
}

///
/// @brief Tests on_reboot_detected when maps are not empty but
/// reboot is detected from a different source endpoint
///
/// Expected:
/// - Rx Offer Service Map is empty
/// - Tx Subscribe Map is empty
/// - Tx Find Map is empty
/// - Rx Subscribe Map is empty
/// - Availability callback is NOT invoked
/// - Tx Subscribe callback is NOT invoked
/// - Rx Subscribe callback is NOT invoked
///
TEST_F(SDManagerRebootTest, OnRebootDetectedSrcEndpointDoesNotMatch)
{
    // Initialize Expected Values
    const uint32_t expected_size_1 = 1;
    const uint32_t expected_size_2 = 2;
    bool is_avail_invoked          = false;
    bool is_tx_sub_invoked         = false;
    bool is_rx_sub_invoked         = false;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;
    offer_service_keys_s offer_service = {service_id, instance_id_1, major_ver};
    offered_list.emplace_back(offer_service);

    ip_endpoint_t diff_src_endpoint{"192.168.2.21", 6000};

    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_1, major_ver, minor_ver, rx_offer1);
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_2, major_ver, minor_ver, rx_offer2);

    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, tx_subscribe1);
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_2, major_ver, eventgroup_id, tx_subscribe2);

    // Initialize Tx Find Map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_1, major_ver, minor_ver, tx_find1);
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_2, major_ver, minor_ver, tx_find2);

    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, rx_subscribe1);

    // Set Availability Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   minor_version_t minor,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) { is_avail_invoked = true; });

    // Set Client Subscribe Callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool is_reboot_detected,
                                       bool is_send_failed) { is_tx_sub_invoked = true; });

    // set Server Subscribe Callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool request_flag,
                                       bool is_sent) { is_rx_sub_invoked = true; });

    // Execute test
    m_sdm.on_reboot_detected(diff_src_endpoint, dst_endpoint, false, offered_list);

    // Assertion
    // Rx Offer Map size is not changed (2)
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size_2);
    // Tx Subscribe Map size is not changed (2)
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_subscribe_map().size(), expected_size_2);
    // Tx Find for Service-Instance 1 should not start find service
    EXPECT_FALSE(tx_find1->is_state_machine_started());
    // Tx Find for Service-Instance 2 should not start find service
    EXPECT_FALSE(tx_find2->is_state_machine_started());
    // Rx Subscribe Map size is not changed (1)
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_subscribe_map().size(), expected_size_1);
    // Callbacks are not invoked
    EXPECT_FALSE(is_avail_invoked);
    EXPECT_FALSE(is_tx_sub_invoked);
    EXPECT_FALSE(is_rx_sub_invoked);
}

///
/// @brief Tests on_reboot_detected for single offer instance
/// and callbacks are not set
///
/// Expected:
/// - Should not throw any exception
/// - Rx Offer Service Map size is 1
/// - Tx Subscribe Map is empty
/// - Tx Find for Service-Instance 1 should not start find service
/// - Rx Subscribe Map is empty
///
TEST_F(SDManagerRebootTest, OnRebootDetectedSingleInstance)
{
    // Initialize Expected Values
    const uint32_t expected_size = 1;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;
    offer_service_keys_s offer_service = {service_id, instance_id_1, major_ver};
    offered_list.emplace_back(offer_service);

    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_1, major_ver, minor_ver, rx_offer1);

    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, tx_subscribe1);

    // Initialize Tx Find Map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_1, major_ver, minor_ver, tx_find1);

    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, rx_subscribe1);

    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id_1, major_ver, minor_ver, tx_offer1);

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_reboot_detected(src_endpoint, dst_endpoint, false, offered_list));

    // Assertion
    // Rx Offer Service Map should only have 1 Service-Instance
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // All subscriptions are deleted
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    // Tx Find for Service-Instance 1 should not start find service
    EXPECT_FALSE(tx_find1->is_state_machine_started());
    // All Subscribers are deleted
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests on_reboot_detected for single offer instance
/// and callbacks are not set
///
/// Expected:
/// - Rx Offer Service Map size is 1
/// - Availability Callback is NOT invoked
/// - Tx Find for Service-Instance 1 should not start find service
/// - Rx Subscribe Map is empty
///
TEST_F(SDManagerRebootTest, OnRebootDetectedMultipleClientSubscribers)
{
    // Initialize Expected Values
    const uint32_t expected_size = 1;
    bool is_avail_invoked        = false;
    bool is_rx_sub_invoked       = false;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;
    offer_service_keys_s offer_service = {service_id, instance_id_1, major_ver};
    offered_list.emplace_back(offer_service);

    // Add another Rx Client Subcriber
    ip_endpoint_t tcp_endpoint2{"192.168.2.22", 6000};
    std::shared_ptr<remote_subscriber_s> remote_subscriber2 = std::make_shared<remote_subscriber_s>();
    remote_subscriber2->event_endpoint.tcp                  = tcp_endpoint2;
    remote_subscriber2->event_endpoint.udp                  = udp_endpoint;
    remote_subscriber2->src_endpoint                        = src_endpoint;
    remote_subscriber2->state                               = e_subscriber_state::SUBSCRIBED;
    rx_subscribe1->add_client_to_list(remote_subscriber2);

    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_1, major_ver, minor_ver, rx_offer1);

    // Initialize Tx Find Map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_1, major_ver, minor_ver, tx_find1);

    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, rx_subscribe1);

    // Set Availability Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   minor_version_t minor,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) { is_avail_invoked = true; });

    // Set Server Subscribe Callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool request_flag,
                                       bool is_sent) { is_rx_sub_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_reboot_detected(src_endpoint, dst_endpoint, false, offered_list));

    // Assertion
    // Rx Offer Service Map should only have 1 Service-Instance
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // Availability Callback is NOT invoked
    EXPECT_FALSE(is_avail_invoked);
    // Tx Find for Service-Instance 1 should not start find service
    EXPECT_FALSE(tx_find1->is_state_machine_started());
    // All subscribers are deleted
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
    // Rx Subscribe Callback is NOT invoked
    EXPECT_FALSE(is_rx_sub_invoked);
}

///
/// @brief Tests on_reboot_detected for single offer instance
/// and callbacks are not set
///
/// Expected:
/// - Rx Offer Service Map size is 1
/// - Availability Callback is NOT invoked
/// - Tx Find for Service-Instance 1 should not start find service
/// - Rx Subscribe Map is empty
///
TEST_F(SDManagerRebootTest, OnRebootDetectedSingleClientSubscriber)
{
    // Initialize Expected Values
    bool is_avail_invoked  = false;
    bool is_rx_sub_invoked = false;

    // Initialize Actual Values
    service_id_t actual_offer_service_id   = 0;
    instance_id_t actual_offer_instance_id = 0;
    major_version_t actual_offer_major     = 0;
    minor_version_t actual_offer_minor     = 0;
    bool actual_offer_is_available         = true;
    bool actual_offer_is_reboot_detected   = false;
    option_arr_t actual_offer_endpoints;

    service_id_t actual_sub_service_id    = 0;
    instance_id_t actual_sub_instance_id  = 0;
    minor_version_t actual_sub_eventgroup = 0;
    major_version_t actual_sub_major      = 0;
    bool actual_sub_is_subscribed         = true;
    bool actual_sub_has_expired           = true;
    option_arr_t actual_sub_endpoints;
    bool actual_sub_request_flag = true;
    bool actual_sub_is_sent      = false;

    // Initialize Parameters
    // Initialize offered_service_list
    offered_service_list_t offered_list;
    offer_service_keys_s offer_service = {service_id, instance_id_2, major_ver};
    offered_list.emplace_back(offer_service);

    // Add another Rx Client Subcriber
    ip_endpoint_t tcp_endpoint2{"192.168.2.22", 6000};
    std::shared_ptr<remote_subscriber_s> remote_subscriber2 = std::make_shared<remote_subscriber_s>();
    remote_subscriber2->event_endpoint.tcp                  = tcp_endpoint2;
    remote_subscriber2->event_endpoint.udp                  = udp_endpoint;
    remote_subscriber2->src_endpoint                        = src_endpoint;
    remote_subscriber2->state                               = e_subscriber_state::SUBSCRIBED;
    rx_subscribe1->add_client_to_list(remote_subscriber2);

    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id_1, major_ver, minor_ver, rx_offer1);

    // Initialize Tx Find Map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id_1, major_ver, minor_ver, tx_find1);

    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id_1, major_ver, eventgroup_id, rx_subscribe1);

    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id_1, major_ver, minor_ver, tx_offer1);

    // Set Availability Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major,
                                   minor_version_t minor,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) {
        is_avail_invoked                = true;
        actual_offer_service_id         = service;
        actual_offer_instance_id        = instance;
        actual_offer_major              = major;
        actual_offer_minor              = minor;
        actual_offer_is_available       = is_available;
        actual_offer_is_reboot_detected = is_reboot_detected;
        actual_offer_endpoints          = endpoint_options;
    });

    // Set Server Subscribe Callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool request_flag,
                                       bool is_sent) {
        is_rx_sub_invoked        = true;
        actual_sub_service_id    = service;
        actual_sub_instance_id   = instance;
        actual_sub_eventgroup    = eventgroup;
        actual_sub_major         = major;
        actual_sub_is_subscribed = is_subscribed;
        actual_sub_has_expired   = has_expired;
        actual_sub_endpoints     = endpoint_options;
        actual_sub_request_flag  = request_flag;
        actual_sub_is_sent       = is_sent;
    });

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_reboot_detected(src_endpoint, dst_endpoint, false, offered_list));

    // Assertion
    // All received offers are deleted from map
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_offer_map().empty());
    // Availability Callback is invoked
    EXPECT_TRUE(is_avail_invoked);
    // Assert actual availability callback values
    EXPECT_EQ(actual_offer_service_id, service_id);
    EXPECT_EQ(actual_offer_instance_id, instance_id_1);
    EXPECT_EQ(actual_offer_major, major_ver);
    EXPECT_EQ(actual_offer_minor, minor_ver);
    EXPECT_FALSE(actual_offer_is_available);
    EXPECT_TRUE(actual_offer_is_reboot_detected);
    EXPECT_TRUE(actual_offer_endpoints.empty());
    // Tx Find for Service-Instance 1 should start find service
    EXPECT_TRUE(tx_find1->is_state_machine_started());
    // All subscribers are deleted
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
    // Rx Subscribe Callback is invoked
    EXPECT_TRUE(is_rx_sub_invoked);
    // Assert Actual Subscriber Callback values
    EXPECT_EQ(actual_sub_service_id, service_id);
    EXPECT_EQ(actual_sub_instance_id, instance_id_1);
    EXPECT_EQ(actual_sub_eventgroup, eventgroup_id);
    EXPECT_EQ(actual_sub_major, major_ver);
    EXPECT_FALSE(actual_sub_is_subscribed);
    EXPECT_FALSE(actual_sub_has_expired);
    EXPECT_TRUE(actual_sub_endpoints.empty());
    EXPECT_FALSE(actual_sub_request_flag);
    EXPECT_TRUE(actual_sub_is_sent);
}

///
/// @brief Tests notify_suback_reboot when list is empty
///
/// Expected:
/// - Tx Subscribe callback is NOT invoked
///
TEST_F(SDManagerRebootTest, NotifySubackAckRebootListIsEmpty)
{
    // Initialize Expected Values
    bool is_tx_sub_invoked = false;

    // Initialize Parameters
    // Initialize tx subscribe list
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Set Client Subscribe Callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool is_reboot_detected,
                                       bool is_send_failed) { is_tx_sub_invoked = true; });

    // Execute test
    m_sdm.notify_suback_reboot(tx_subscribe_list);

    // Assertion
    // Tx Subscribe callback is NOT invoked
    EXPECT_FALSE(is_tx_sub_invoked);
}

///
/// @brief Tests notify_suback_reboot when list is not empty
/// and callback is set
///
/// Expected:
/// - Tx Subscribe callback is invoked
/// - Tx Subscribe callback values are correct
///
TEST_F(SDManagerRebootTest, NotifySubackRebootListIsNotEmptyCallbackIsSet)
{
    // Initialize Expected Values
    service_id_t actual_sub_service_id    = 0;
    instance_id_t actual_sub_instance_id  = 0;
    minor_version_t actual_sub_eventgroup = 0;
    major_version_t actual_sub_major      = 0;
    option_arr_t actual_sub_endpoints;
    bool actual_sub_is_subscribed      = false;
    bool actual_sub_has_expired        = true;
    bool actual_sub_is_reboot_detected = false;
    bool actual_sub_is_subscribe_sent  = false;
    bool is_tx_sub_invoked             = false;

    // Initialize Parameters
    // Initialize tx subscribe list
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Insert tx_subscribe in list
    tx_subscribe_list.emplace_back(tx_subscribe1);

    // Set Client Subscribe Callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service,
                                       instance_id_t instance,
                                       eventgroup_id_t eventgroup,
                                       major_version_t major,
                                       bool is_subscribed,
                                       bool has_expired,
                                       option_arr_t& endpoint_options,
                                       bool is_reboot_detected,
                                       bool is_subscribe_sent) {
        is_tx_sub_invoked             = true;
        actual_sub_service_id         = service;
        actual_sub_instance_id        = instance;
        actual_sub_major              = major;
        actual_sub_eventgroup         = eventgroup;
        actual_sub_is_subscribed      = is_subscribed;
        actual_sub_has_expired        = has_expired;
        actual_sub_endpoints          = endpoint_options;
        actual_sub_is_reboot_detected = is_reboot_detected;
        actual_sub_is_subscribe_sent  = is_subscribe_sent;
    });

    // Execute test
    m_sdm.notify_suback_reboot(tx_subscribe_list);

    // Assertion
    // Tx Subscribe callback is invoked
    ASSERT_TRUE(is_tx_sub_invoked);
    // Assert actual Tx Subscribe callback values
    EXPECT_EQ(actual_sub_service_id, service_id);
    EXPECT_EQ(actual_sub_instance_id, instance_id_1);
    EXPECT_EQ(actual_sub_eventgroup, eventgroup_id);
    EXPECT_EQ(actual_sub_major, major_ver);
    EXPECT_TRUE(actual_sub_is_subscribed);
    EXPECT_FALSE(actual_sub_has_expired);
    EXPECT_TRUE(actual_sub_endpoints.empty());
    EXPECT_TRUE(actual_sub_is_reboot_detected);
    EXPECT_TRUE(actual_sub_is_subscribe_sent);
}

///
/// @brief Tests notify_suback_reboot when list is not empty
/// and callback is NOT set
///
/// Expected:
/// - Test Function will not throw an exception
///
TEST_F(SDManagerRebootTest, NotifySubackRebootListIsNotEmptyCallbackIsNotSet)
{
    // Initialize Parameters
    // Initialize tx subscribe list
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Insert tx_subscribe in list
    tx_subscribe_list.emplace_back(tx_subscribe1);

    // Execute test and Assertion
    EXPECT_NO_THROW(m_sdm.notify_suback_reboot(tx_subscribe_list));
}

class SDManagerCheckRebootTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize Endpoints
        src_endpoint = std::make_pair("192.168.1.11", 6000);
        dst_endpoint = std::make_pair("192.168.1.10", 5000);

        // Initialize Received SD Message
        rcv_sd_message = std::make_shared<message_sd_impl>();
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.clear_rx_session();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    ip_endpoint_t src_endpoint, dst_endpoint;

    std::shared_ptr<message_sd_impl> rcv_sd_message;
};

///
/// @brief Tests check_reboot for when map is empty
///
/// Expected:
/// - Reboot is NOT detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootMapIsEmpty)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Check that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_rx_session_map.empty());

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should NOT be detected
    EXPECT_FALSE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

///
/// @brief Tests check_reboot for when map is NOT empty
/// and reboot flag is NOT changed
///
/// Expected:
/// - Reboot is NOT detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootWhenRebootFlagIsNotChanged)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Initialize previous reboot session
    std::shared_ptr<reboot_session_s> rx_session = std::make_shared<reboot_session_s>();
    rx_session->reboot_flag                      = false;
    rx_session->session_id                       = 0;

    // Initialize Reboot map key
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Add previous reboot session in map
    m_sdm.m_map_handler.set_rx_session(key_endpoint, rx_session);

    // Set New reboot flag in received message
    rcv_sd_message->set_reboot_flag(false);

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should NOT be detected
    EXPECT_FALSE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

///
/// @brief Tests check_reboot for when map is NOT empty
/// and reboot flag is changed to False
///
/// Expected:
/// - Reboot is NOT detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootWhenRebootFlagIsChangedToFalse)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Initialize previous reboot session
    std::shared_ptr<reboot_session_s> rx_session = std::make_shared<reboot_session_s>();
    rx_session->reboot_flag                      = true;
    rx_session->session_id                       = 0;

    // Initialize Reboot map key
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Add previous reboot session in map
    m_sdm.m_map_handler.set_rx_session(key_endpoint, rx_session);

    // Set New reboot flag in received message
    rcv_sd_message->set_reboot_flag(false);

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should NOT be detected
    EXPECT_FALSE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

///
/// @brief Tests check_reboot for when map is NOT empty
/// and reboot flag is changed to True
///
/// Expected:
/// - Reboot is detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootWhenRebootFlagIsChangedToTrue)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Initialize previous reboot session
    std::shared_ptr<reboot_session_s> rx_session = std::make_shared<reboot_session_s>();
    rx_session->reboot_flag                      = false;
    rx_session->session_id                       = 0;

    // Initialize Reboot map key
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Add previous reboot session in map
    m_sdm.m_map_handler.set_rx_session(key_endpoint, rx_session);

    // Set New reboot flag in received message
    rcv_sd_message->set_reboot_flag(true);

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should be detected
    EXPECT_TRUE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

///
/// @brief Tests check_reboot for when map is NOT empty
/// and reboot flag is unchanged but prev session < new session
///
/// Expected:
/// - Reboot is NOT detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootWhenPrevSessionIsLessThanNewSession)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Initialize previous reboot session
    std::shared_ptr<reboot_session_s> rx_session = std::make_shared<reboot_session_s>();
    ;
    rx_session->reboot_flag = true;
    rx_session->session_id  = 0;

    // Initialize Reboot map key
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Add previous reboot session in map
    m_sdm.m_map_handler.set_rx_session(key_endpoint, rx_session);

    // Set New reboot flag in received message
    rcv_sd_message->set_reboot_flag(true);
    // Set New session in received message
    rcv_sd_message->set_session_id(1);

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should NOT be detected
    EXPECT_FALSE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

///
/// @brief Tests check_reboot for when map is NOT empty
/// and reboot flag is unchanged but prev session == new session
///
/// Expected:
/// - Reboot is detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootWhenPrevSessionIsEqualToNewSession)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Initialize previous reboot session
    std::shared_ptr<reboot_session_s> rx_session = std::make_shared<reboot_session_s>();
    rx_session->reboot_flag                      = true;
    rx_session->session_id                       = 1;

    // Initialize Reboot map key
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Add previous reboot session in map
    m_sdm.m_map_handler.set_rx_session(key_endpoint, rx_session);

    // Set New reboot flag in received message
    rcv_sd_message->set_reboot_flag(true);
    // Set New session in received message
    rcv_sd_message->set_session_id(1);

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should be detected
    EXPECT_TRUE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

///
/// @brief Tests check_reboot for when map is NOT empty
/// and reboot flag is unchanged but prev session > new session
///
/// Expected:
/// - Reboot is detected
/// - Size of Reboot map is 1
///
TEST_F(SDManagerCheckRebootTest, CheckRebootWhenPrevSessionIsGreaterThanNewSession)
{
    // Initialize expected values
    const uint32_t expected_size = 1;

    // Initialize previous reboot session
    std::shared_ptr<reboot_session_s> rx_session = std::make_shared<reboot_session_s>();
    rx_session->reboot_flag                      = true;
    rx_session->session_id                       = 2;

    // Initialize Reboot map key
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Add previous reboot session in map
    m_sdm.m_map_handler.set_rx_session(key_endpoint, rx_session);

    // Set New reboot flag in received message
    rcv_sd_message->set_reboot_flag(true);
    // Set New session in received message
    rcv_sd_message->set_session_id(1);

    // Execute test
    bool is_reboot_detected = m_sdm.check_reboot(src_endpoint, dst_endpoint, rcv_sd_message);

    // Assertion
    // Reboot should be detected
    EXPECT_TRUE(is_reboot_detected);
    // Size of Reboot map is 1
    EXPECT_EQ(m_sdm.m_map_handler.m_rx_session_map.size(), expected_size);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara