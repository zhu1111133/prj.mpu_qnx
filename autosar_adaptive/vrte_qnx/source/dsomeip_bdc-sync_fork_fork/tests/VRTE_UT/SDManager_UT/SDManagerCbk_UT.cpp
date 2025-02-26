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

offer_service_state m_offer_state;

namespace testing
{

class SDManagerCbkTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize eventgroup_entry
        m_eventgroup_entry = std::make_shared<eventgroup_entry_impl>();

        m_eventgroup_entry->m_service_id    = service_id;
        m_eventgroup_entry->m_instance_id   = instance_id;
        m_eventgroup_entry->m_major_ver     = major;
        m_eventgroup_entry->m_eventgroup_id = eventgroup_id;
        m_eventgroup_entry->m_ttl           = 1;

        // Initialize service_entry
        m_service_entry = std::make_shared<service_entry_impl>();

        // Insert into entry vector
        m_entries.emplace_back(m_eventgroup_entry);

        // Initialize local subscriber
        m_local_subscriber = std::make_shared<local_subscriber_s>();

        m_local_subscriber->is_sent_by_retry_subscribe = true;
        m_local_subscriber->is_retry_subscribe_running = true;
        m_local_subscriber->stop_flag                  = false;

        // Initialize endpoints
        m_event_endpoint.tcp = tcp_endpoint;
        m_event_endpoint.udp = udp_endpoint;

        // Initialize remote subscriber
        m_remote_subscriber = std::make_shared<remote_subscriber_s>();

        m_remote_subscriber->event_endpoint.tcp     = tcp_endpoint;
        m_remote_subscriber->event_endpoint.udp     = udp_endpoint;
        m_remote_subscriber->should_invoke_callback = true;

        // Initialize tx_subscribe_map
        m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key] = std::make_shared<tx_subscribe>();

        m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber      = m_local_subscriber;
        m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_client_endpoint_count = 0;

        // Initialize rx_subscribe_map
        m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key] = std::make_shared<rx_subscribe>();

        m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_clients_list.emplace_back(m_remote_subscriber);

        // Initialize sd_msg_collection
        m_sd_msg_collection = std::make_shared<sd_msg_collection_s>();

        m_sd_msg_collection->wrapped_sd_msg = std::make_shared<message_sd_impl>();

        m_sd_msg_collection->wrapped_sd_msg->m_entries.emplace_back(m_eventgroup_entry);
        m_sd_msg_collection->src_endpoint_map[0]   = m_src_endpoint;
        m_sd_msg_collection->event_endpoint_map[0] = m_event_endpoint;

        // Initialize Tx Offer map
        m_sdm.m_map_handler.m_tx_offer_map[offer_key] = tx_offer_minor_map_t{
            {minor, std::make_shared<tx_offer_service>()}};

        // Initialize Rx Offer map
        m_sdm.m_map_handler.m_rx_offer_map[offer_key] = std::make_shared<rx_offer_service>();

        // Set Offer state
        m_offer_state = offer_service_state::READY;

        // Initialize Tx Find map
        m_sdm.m_map_handler.m_tx_find_map[find_key] = std::make_shared<tx_find_service>();

        // Initialize Tx Find variables
        m_start_find_service_invoked = false;

        // Set callback to nullptr
        m_sdm.m_lg_offer_ttl_expiry_cbk = nullptr;
        m_sdm.m_lg_client_subscribe_cbk = nullptr;
        m_sdm.m_lg_server_subscribe_cbk = nullptr;
    }

    virtual void TearDown() override
    {
        m_entries.clear();
        m_eventgroup_entry.reset();
        m_service_entry.reset();
        m_local_subscriber.reset();
        m_remote_subscriber.reset();
        m_sd_msg_collection->wrapped_sd_msg->m_entries.clear();
        m_sd_msg_collection->wrapped_sd_msg.reset();
        m_sd_msg_collection.reset();
        m_sdm.m_map_handler.m_tx_offer_map.clear();
        m_sdm.m_map_handler.m_rx_offer_map.clear();
        m_sdm.m_map_handler.m_tx_find_map.clear();
        m_sdm.m_map_handler.m_tx_subscribe_map.clear();
        m_sdm.m_map_handler.m_rx_subscribe_map.clear();
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();

    eventgroup_entry_ptr_t m_eventgroup_entry;
    service_entry_ptr_t m_service_entry;
    source_endpoint_s m_src_endpoint;

    std::shared_ptr<sd_msg_collection_s> m_sd_msg_collection;
    std::shared_ptr<local_subscriber_s> m_local_subscriber;
    std::shared_ptr<remote_subscriber_s> m_remote_subscriber;

    ara::core::Vector<entry_ptr_t> m_entries;

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const eventgroup_id_t eventgroup_id{0x0001};
    const ip_endpoint_t tcp_endpoint{"192.168.0.1", 117};
    const ip_endpoint_t udp_endpoint{"192.168.0.2", 601};
    const ara::core::String app_name{"app_name"};

    const offer_service_keys_s offer_key{service_id, instance_id, major};
    const find_service_keys_s find_key{service_id, instance_id, major, minor};
    eventgroup_entry_key_s eventgroup_entry_key{service_id, instance_id, major, eventgroup_id};

    event_endpoint_s m_event_endpoint;
};

///
/// @brief Tests on_offer_ttl_expire when map is empty
///
/// Expected:
/// - No exception is thrown when test function is executed
///
TEST_F(SDManagerCbkTest, OnOfferTtlExpireMapIsEmpty)
{
    // Clear Rx Offer map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Execute Test and Assertion
    EXPECT_NO_THROW(m_sdm.on_offer_ttl_expire(service_id, instance_id, major, minor));
}

///
/// @brief Tests on_offer_ttl_expire when maps are NOT empty
/// and callback is set
///
/// Expected:
/// - Offer State is NOT READY
/// - Offer State is Deleted
/// - Find Service is Started
/// - Callback is invoked
/// - Callback values are correct
///
TEST_F(SDManagerCbkTest, OnOfferTtlExpireMapIsNotEmptyAndCallbackIsSet)
{
    // Initialize variables
    service_id_t actual_service   = 0;
    instance_id_t actual_instance = 0;
    major_version_t actual_major  = 0;
    minor_version_t actual_minor  = 0;
    bool is_callback_invoked      = false;

    // Set callback
    m_sdm.set_offer_ttl_expiry_cbk(
        [&](service_id_t service, instance_id_t instance, major_version_t major_ver, minor_version_t minor_ver) {
            is_callback_invoked = true;
            actual_service      = service;
            actual_instance     = instance;
            actual_major        = major_ver;
            actual_minor        = minor_ver;
        });

    // Check that maps are not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute Test
    m_sdm.on_offer_ttl_expire(service_id, instance_id, major, minor);

    // Assertion
    // Offer State is NOT READY
    EXPECT_EQ(m_offer_state, offer_service_state::NOT_READY);
    // Rx Offer map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    // Find Service is started
    EXPECT_TRUE(m_start_find_service_invoked);
    // Callback is invoked
    EXPECT_TRUE(is_callback_invoked);
    // Callback values are correct
    EXPECT_EQ(actual_service, service_id);
    EXPECT_EQ(actual_instance, instance_id);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_minor, minor);
}

///
/// @brief Tests on_offer_ttl_expire when rx offer map is NOT empty
/// and callback is NOT set but Tx Find map is empty
///
/// Expected:
/// - No Exception is thrown when test function is executed
/// - Offer State is NOT READY
/// - Rx Offer map is empty
/// - Find Service is NOT Started
///
TEST_F(SDManagerCbkTest, OnOfferTtlExpireMapIsNotEmptyAndCallbackIsNotSet)
{
    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Check that Rx Offer map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    // Check that Tx Find map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute Test
    EXPECT_NO_THROW(m_sdm.on_offer_ttl_expire(service_id, instance_id, major, minor));

    // Assertion
    // Offer State is NOT READY
    EXPECT_EQ(m_offer_state, offer_service_state::NOT_READY);
    // Rx Offer map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    // Find Service is NOT started
    EXPECT_FALSE(m_start_find_service_invoked);
}

///
/// @brief Tests on_find_ttl_expire when map is empty
///
/// Expected:
/// - No exception is thrown when test function is executed
///
TEST_F(SDManagerCbkTest, OnFindTtlExpireMapIsEmpty)
{
    // Clear Tx Find map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Check that Tx Find map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute Test and Assertion
    EXPECT_NO_THROW(m_sdm.on_find_ttl_expire(service_id, instance_id, major, minor));
}

///
/// @brief Tests on_find_ttl_expire when map is NOT empty
/// but no clients
///
/// Expected:
/// - Tx Find map is empty
/// - Callback is NOT invoked
///
TEST_F(SDManagerCbkTest, OnFindTtlExpireMapIsNotEmptyButNoClient)
{
    // Initialize variables
    bool is_callback_invoked = false;

    // Check that Tx Find map is NOT empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Set Callback
    m_sdm.set_find_ttl_expiry_cbk([&](service_id_t service,
                                      instance_id_t instance,
                                      major_version_t major_ver,
                                      minor_version_t minor_ver,
                                      const ara::core::String& client_name) { is_callback_invoked = true; });
    // Execute Test
    m_sdm.on_find_ttl_expire(service_id, instance_id, major, minor);

    // Assertion
    // Tx Find map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Callback is NOT invoked
    EXPECT_FALSE(is_callback_invoked);
}

///
/// @brief Tests on_find_ttl_expire when map is NOT empty
/// with client but callback is not set
///
/// Expected:
/// - No exception is thrown when test function is executed
/// - Tx Find map is empty
///
TEST_F(SDManagerCbkTest, OnFindTtlExpireMapIsNotEmptyButCallbackNotSet)
{
    // Check that Tx Find map is NOT empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Add Client
    m_sdm.m_map_handler.m_tx_find_map[find_key]->m_client_list.emplace_back(app_name);

    // Execute Test
    EXPECT_NO_THROW(m_sdm.on_find_ttl_expire(service_id, instance_id, major, minor));

    // Assertion
    // Tx Find map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests on_find_ttl_expire when map is NOT empty
/// with client and callback is set
///
/// Expected:
/// - Tx Find map is empty
/// - Callback is invoked
/// - Callback values are correct
///
TEST_F(SDManagerCbkTest, OnFindTtlExpireMapIsNotEmpty)
{
    // Initialize variables
    service_id_t actual_service   = 0;
    instance_id_t actual_instance = 0;
    major_version_t actual_major  = 0;
    minor_version_t actual_minor  = 0;
    ara::core::String actual_app  = "";
    bool is_callback_invoked      = false;

    // Check that Tx Find map is NOT empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Add Client
    m_sdm.m_map_handler.m_tx_find_map[find_key]->m_client_list.emplace_back(app_name);

    // Set Callback
    m_sdm.set_find_ttl_expiry_cbk([&](service_id_t service,
                                      instance_id_t instance,
                                      major_version_t major_ver,
                                      minor_version_t minor_ver,
                                      const ara::core::String& client_name) {
        is_callback_invoked = true;
        actual_service      = service;
        actual_instance     = instance;
        actual_major        = major_ver;
        actual_minor        = minor_ver;
        actual_app          = client_name;
    });
    // Execute Test
    EXPECT_NO_THROW(m_sdm.on_find_ttl_expire(service_id, instance_id, major, minor));

    // Assertion
    // Tx Find map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Callback is invoked
    EXPECT_TRUE(is_callback_invoked);
    // Callback values are correct
    EXPECT_EQ(actual_service, service_id);
    EXPECT_EQ(actual_instance, instance_id);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_minor, minor);
    EXPECT_EQ(actual_app, app_name);
}

///
/// @brief Tests on_subscribe_client_ttl_expire when map is empty
///
/// Expected:
/// - No exception is thrown when test function is executed
///
TEST_F(SDManagerCbkTest, OnSubscribeClientTtlMapIsEmpty)
{
    // Clear Tx Subscribe map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Execute Test and Assertion
    EXPECT_NO_THROW(m_sdm.on_subscribe_client_ttl_expire(service_id, instance_id, major, eventgroup_id, m_src_endpoint));
}

///
/// @brief Tests on_subscribe_client_ttl_expire when map is NOT empty
/// but no clients
///
/// Expected:
/// - No exception is thrown when test function is executed
///
TEST_F(SDManagerCbkTest, OnSubscribeClientTtlMapIsNotEmptyButNoClients)
{
    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Remove Tx Subscribe client
    m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber = nullptr;

    // Execute Test and Assertion
    EXPECT_NO_THROW(m_sdm.on_subscribe_client_ttl_expire(service_id, instance_id, major, eventgroup_id, m_src_endpoint));
}

///
/// @brief Tests on_subscribe_client_ttl_expire when map is NOT empty
/// with client and retry subscribe is running (callback is set)
///
/// Expected:
/// - Tx Subscribe map is empty
/// - Callback is invoked
/// - Callback values are correct
///
TEST_F(SDManagerCbkTest, OnSubscribeClientTtlMapIsNotEmptyAndRetrySubscribeIsTrue)
{
    // Initialize variables
    service_id_t actual_service       = 0;
    instance_id_t actual_instance     = 0;
    major_version_t actual_major      = 0;
    eventgroup_id_t actual_eventgroup = 0;
    option_arr_t recv_options;
    bool is_subscribed       = true;
    bool has_expired         = false;
    bool is_reboot_detected  = true;
    bool is_send_failed      = false;
    bool is_callback_invoked = false;

    // Check that Tx Subscribe map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Check that retry subscribe is running
    ASSERT_TRUE(
        m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->is_retry_subscribe_running);

    // Check that stop flag is False
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->stop_flag);

    // Set Callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) {
        is_callback_invoked = true;
        actual_service      = service_id;
        actual_instance     = instance_id;
        actual_major        = major;
        actual_eventgroup   = eventgroup_id;
        is_subscribed       = subscribed;
        has_expired         = expired;
        recv_options        = endpoint_options;
        is_reboot_detected  = reboot;
        is_send_failed      = send_failed;
    });

    // Execute Test
    m_sdm.on_subscribe_client_ttl_expire(service_id, instance_id, major, eventgroup_id, m_src_endpoint);

    // Assertion
    // Tx Subscribe map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    // Callback is invoked
    EXPECT_TRUE(is_callback_invoked);
    // Callback values are correct
    EXPECT_EQ(actual_service, service_id);
    EXPECT_EQ(actual_instance, instance_id);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_eventgroup, eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_TRUE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_TRUE(is_send_failed);
}

///
/// @brief Tests on_subscribe_client_ttl_expire when map is NOT empty
/// with client and retry subscribe is NOT running (callback is NOT set)
///
/// Expected:
/// - No Exception is thrown when test function is executed
/// - Tx Subscribe map is empty
///
TEST_F(SDManagerCbkTest, OnSubscribeClientTtlMapIsNotEmptyAndRetrySubscribeIsFalse)
{
    // Check that Tx Subscribe map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set that retry subscribe is NOT running
    m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->is_retry_subscribe_running = false;

    // Execute Test
    EXPECT_NO_THROW(m_sdm.on_subscribe_client_ttl_expire(service_id, instance_id, major, eventgroup_id, m_src_endpoint));

    // Assertion
    // Tx Subscribe map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        SUBS_EVENT_GRP
///
/// Expected:
/// - subscribe info was deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup_id
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsSubsEventGrp)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{true};
    bool has_expired{true};
    bool is_reboot_detected{true};
    bool is_send_failed{true};
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) {
        callback_invoked     = true;
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major         = major;
        actual_eventgroup_id = eventgroup_id;
        is_subscribed        = subscribed;
        has_expired          = expired;
        recv_options         = endpoint_options;
        is_reboot_detected   = reboot;
        is_send_failed       = send_failed;
    });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        SUBS_EVENT_GRP but ttl is 0
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsSubsEventGrpTtlIsZero)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { callback_invoked = true; });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Set ttl to 0
    m_eventgroup_entry->m_ttl = 0;

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        SUBS_EVENT_GRP but src_endpoint_map is empty
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsSubsEventGrpSrcEndpointMapEmpty)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { callback_invoked = true; });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Clear src_endpoint_map
    m_sd_msg_collection->src_endpoint_map.clear();

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is true
/// - has_expired is false
/// - request_flag is true
/// - recv_options is empty
/// - is_sent is true
/// - m_server_subscribe_ttl_timer_started is true
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsSubsEventGrpAck)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{false};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{false};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, true);

    // Assertion
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_TRUE(request_flag);
    EXPECT_TRUE(is_sent);

    // Check if key exists before accessing the map
    ASSERT_NE(m_sdm.m_map_handler.m_rx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_rx_subscribe_map.end());

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_server_subscribe_ttl_timer_started);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK but ttl is 0
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsSubsEventGrpAckTtlIsZero)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Set ttl to 0
    m_eventgroup_entry->m_ttl = 0;

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, true);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK but event_endpoint_map is empty
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsSubsEventGrpAckEventEndpointMapEmpty)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Clear event_endpoint_map
    m_sd_msg_collection->event_endpoint_map.clear();

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, true);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when sd_msg_collection has no entries
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageNoEntries)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Clear entries
    m_sd_msg_collection->wrapped_sd_msg->m_entries.clear();

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        FIND_SERVICE
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsFindService)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type to FIND_SERVICE
    m_service_entry->m_type = entry_type::FIND_SERVICE;
    m_sd_msg_collection->wrapped_sd_msg->m_entries.clear();
    m_sd_msg_collection->wrapped_sd_msg->m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        OFFER_SERVICE
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsOfferService)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type to OFFER_SERVICE
    m_service_entry->m_type = entry_type::OFFER_SERVICE;
    m_sd_msg_collection->wrapped_sd_msg->m_entries.clear();
    m_sd_msg_collection->wrapped_sd_msg->m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_accumulated_sd_message when entry_type is
///        invalid
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentAccumulatedSDMessageEntryTypeIsInvalid)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type to an invalid type
    m_eventgroup_entry->m_type = static_cast<entry_type>(0x10);

    // Execute test
    m_sdm.handle_sent_accumulated_sd_message(m_sd_msg_collection, false);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_before_send_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is true
/// - has_expired is false
/// - request_flag is true
/// - recv_options is empty
/// - m_server_subscribe_ttl_timer_started is true
///
TEST_F(SDManagerCbkTest, HandleBeforeSendSDMessageEntryTypeIsSubsEventGrpAck)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{false};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{false};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        callback_invoked     = true;
    });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Execute test
    m_sdm.handle_before_send_sd_message(m_entries, m_event_endpoint);

    // Assertion
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_TRUE(request_flag);

    // Check if key exists before accessing the map
    ASSERT_NE(m_sdm.m_map_handler.m_rx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_rx_subscribe_map.end());

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_server_subscribe_ttl_timer_started);
}

///
/// @brief Tests handle_before_send_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK but ttl is 0
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleBeforeSendSDMessageEntryTypeIsSubsEventGrpAckTtlIsZero)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Set ttl to 0
    m_eventgroup_entry->m_ttl = 0;

    // Execute test
    m_sdm.handle_before_send_sd_message(m_entries, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_before_send_sd_message when entry_type is FIND_SERVICE
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleBeforeSendSDMessageEntryTypeIsFindService)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_service_entry->m_type = entry_type::FIND_SERVICE;
    m_entries.clear();
    m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_before_send_sd_message(m_entries, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_before_send_sd_message when entry_type is OFFER_SERVICE
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleBeforeSendSDMessageEntryTypeIsOfferService)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_service_entry->m_type = entry_type::OFFER_SERVICE;
    m_entries.clear();
    m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_before_send_sd_message(m_entries, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_before_send_sd_message when entry_type is SUBS_EVENT_GRP
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleBeforeSendSDMessageEntryTypeIsSubsEventGrp)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_service_entry->m_type = entry_type::SUBS_EVENT_GRP;
    m_entries.clear();
    m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_before_send_sd_message(m_entries, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_before_send_sd_message when entry_type is invalid
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleBeforeSendSDMessageEntryTypeIsInvalid)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_eventgroup_entry->m_type = static_cast<entry_type>(0x10);

    // Execute test
    m_sdm.handle_before_send_sd_message(m_entries, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is
///        SUBS_EVENT_GRP
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsSubsEventGrp)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{true};
    bool has_expired{true};
    bool is_reboot_detected{true};
    bool is_send_failed{true};
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) {
        callback_invoked     = true;
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major         = major;
        actual_eventgroup_id = eventgroup_id;
        is_subscribed        = subscribed;
        has_expired          = expired;
        recv_options         = endpoint_options;
        is_reboot_detected   = reboot;
        is_send_failed       = send_failed;
    });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, false, m_event_endpoint);

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is
///        SUBS_EVENT_GRP but ttl is zero
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsSubsEventGrpTtlIsZero)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { callback_invoked = true; });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Set TTL to 0
    m_eventgroup_entry->m_ttl = 0;

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, false, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is true
/// - has_expired is false
/// - request_flag is true
/// - recv_options is empty
/// - is_sent is true
/// - m_server_subscribe_ttl_timer_started is true
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsSubsEventGrpAck)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{false};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{false};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, true, m_event_endpoint);

    // Assertion
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_TRUE(request_flag);
    EXPECT_TRUE(is_sent);

    // Check if key exists before accessing the map
    ASSERT_NE(m_sdm.m_map_handler.m_rx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_rx_subscribe_map.end());

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_server_subscribe_ttl_timer_started);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is
///        SUBS_EVENT_GRP_ACK but ttl is 0
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsSubsEventGrpAckTtlIsZero)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Set entry_type to SUBS_EVENT_GRP
    m_eventgroup_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Set ttl to 0
    m_eventgroup_entry->m_ttl = 0;

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, true, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests handle_sent_sd_message when there are no entries
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageNoEntries)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Clear entries
    m_entries.clear();

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, false, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is FIND_SERVICE
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsFindService)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_service_entry->m_type = entry_type::FIND_SERVICE;
    m_entries.clear();
    m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, false, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is OFFER_SERVICE
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsOfferService)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_service_entry->m_type = entry_type::OFFER_SERVICE;
    m_entries.clear();
    m_entries.emplace_back(m_service_entry);

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, false, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests handle_sent_sd_message when entry_type is invalid
///
/// Expected:
/// - client_callback_invoked is false
/// - server_callback_invoked is false
///
TEST_F(SDManagerCbkTest, HandleSentSDMessageEntryTypeIsInvalid)
{
    // Test Parameters
    bool client_callback_invoked{false};
    bool server_callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { client_callback_invoked = true; });

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { server_callback_invoked = true; });

    // Set entry_type
    m_eventgroup_entry->m_type = static_cast<entry_type>(0x10);

    // Execute test
    m_sdm.handle_sent_sd_message(m_entries, m_src_endpoint, false, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(client_callback_invoked);
    EXPECT_FALSE(server_callback_invoked);
}

///
/// @brief Tests notify_lg_sent_subscribe when maps are not empty and is_sent is false
///
/// Expected:
/// - subscribe info was deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup_id
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeIsSentIsFalse)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    bool is_subscribed{true};
    bool has_expired{true};
    bool is_reboot_detected{true};
    option_arr_t recv_options;
    bool is_send_failed{true};
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) {
        callback_invoked     = true;
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major         = major;
        actual_eventgroup_id = eventgroup_id;
        is_subscribed        = subscribed;
        has_expired          = expired;
        recv_options         = endpoint_options;
        is_reboot_detected   = reboot;
        is_send_failed       = send_failed;
    });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Execute test
    m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, false);

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests notify_lg_sent_subscribe when maps are not empty and is_sent is false
///        and client_endpoint_count is not equal to 0
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup_id
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeIsSentIsFalseClientEndpointCountNotEqualToZero)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    bool is_subscribed{true};
    bool has_expired{true};
    bool is_reboot_detected{true};
    option_arr_t recv_options;
    bool is_send_failed{true};
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) {
        callback_invoked     = true;
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_major         = major;
        actual_eventgroup_id = eventgroup_id;
        is_subscribed        = subscribed;
        has_expired          = expired;
        recv_options         = endpoint_options;
        is_reboot_detected   = reboot;
        is_send_failed       = send_failed;
    });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set client count
    m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_client_endpoint_count = 1;

    // Execute test
    m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, false);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests notify_lg_sent_subscribe when maps are not empty but callback is not registered
///
/// Expected:
/// - No exception is thrown when invoking notify_lg_sent_subscribe
/// - subscribe info was deleted from the map
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeIsSentIsFalseCallbackNotRegistered)
{
    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Execute test
    EXPECT_NO_THROW(m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, false));

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());
}

///
/// @brief Tests notify_lg_sent_subscribe when maps are not empty and is_sent is true and
///        is_sent_by_retry_subscribe is false
///
/// Expected:
/// - m_subscribe_ttl_started is true
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeIsSentIsTrue)
{
    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Set is_sent_by_return_subscribe flag to false
    m_local_subscriber->is_sent_by_retry_subscribe = false;

    std::thread notify_thread([&]() {
        while (!m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->stop_flag)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        {
            std::lock_guard<std::mutex> lock(
                m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->retry_subscribe_mutex);
            m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->is_retry_subscribe_running
                = false;
        }
        m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->thread_end_cv.notify_one();
    });

    // Execute test
    m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, true);

    notify_thread.join();

    // Check that subscribe info was not deleted in the map
    ASSERT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());

    // Assertion
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_subscribe_ttl_started);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber->stop_flag);
}

///
/// @brief Tests notify_lg_sent_subscribe when maps are not empty and is_sent is true and
///        is_sent_by_retry_subscribe is true
///
/// Expected:
/// - m_subscribe_ttl_started is true
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeIsSentIsTrueSentByRetrySubscribe)
{
    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Execute test
    m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, true);

    // Check that subscribe info was not deleted in the map
    ASSERT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_tx_subscribe_map.end());

    // Assertion
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_subscribe_ttl_started);
}

///
/// @brief Tests notify_lg_sent_subscribe when tx_subscribe_map is empty
///
/// Expected:
/// - No exception is thrown when invoking notify_lg_sent_subscribe
/// - subscribe info was deleted from the map
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeTxSubscribeMapEmpty)
{
    // Test Parameters
    bool callback_invoked{false};

    // Clear map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { callback_invoked = true; });

    // Execute test
    m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, false);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests notify_lg_sent_subscribe when tx_subscribe_map is not empty but no clients
///        exists
///
/// Expected:
/// - No exception is thrown when invoking notify_lg_sent_subscribe
/// - subscribe info was deleted from the map
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeNoClient)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register client subscribe callback
    m_sdm.set_client_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       major_version_t major,
                                       eventgroup_id_t eventgroup_id,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool reboot,
                                       bool send_failed) { callback_invoked = true; });

    // Check that tx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Remove client
    m_sdm.m_map_handler.m_tx_subscribe_map[eventgroup_entry_key]->m_local_subscriber = nullptr;

    // Execute test
    m_sdm.notify_lg_sent_subscribe(m_eventgroup_entry, m_src_endpoint, false);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty and callback
///        should be invoked
///
/// Expected:
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is true
/// - has_expired is false
/// - request_flag is true
/// - is_sent is true
/// - m_server_subscribe_ttl_timer_started is true
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckIsSentIsTrueShouldInvokeCallback)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{false};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{false};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Execute test
    m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, true, m_event_endpoint);

    // Assertion
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_TRUE(request_flag);
    EXPECT_TRUE(is_sent);

    // Check if key exists before accessing the map
    ASSERT_NE(m_sdm.m_map_handler.m_rx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_rx_subscribe_map.end());

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_server_subscribe_ttl_timer_started);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty and callback
///        should not be invoked
///
/// Expected:
/// - callback_invoked is false
/// - m_server_subscribe_ttl_timer_started is true
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckIsSentIsTrueShouldNotInvokeCallback)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Set should_invoke_callback_flag
    m_remote_subscriber->should_invoke_callback = false;

    // Execute test
    m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, true, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(callback_invoked);

    // Check if key exists before accessing the map
    ASSERT_NE(m_sdm.m_map_handler.m_rx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_rx_subscribe_map.end());

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_server_subscribe_ttl_timer_started);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty and callback
///        is not registered
///
/// Expected:
/// - no exception is thrown when invoking notify_lg_sent_subscribe_ack
/// - m_server_subscribe_ttl_timer_started is true
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckIsSentIsTrueCallbackNotRegistered)
{
    // Execute test
    EXPECT_NO_THROW(m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, true, m_event_endpoint));

    // Check if key exists before accessing the map
    ASSERT_NE(m_sdm.m_map_handler.m_rx_subscribe_map.find(eventgroup_entry_key),
              m_sdm.m_map_handler.m_rx_subscribe_map.end());

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_server_subscribe_ttl_timer_started);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty and is_sent is
///        false and only 1 client exists
///
/// Expected:
/// - m_rx_subscribe_map is empty
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - request_flag is true
/// - is_sent is false
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckIsSentIsFalseClientCountIsZero)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{true};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{true};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Execute test
    m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, false, m_event_endpoint);

    // Assertion
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_TRUE(request_flag);
    EXPECT_FALSE(is_sent);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty and is_sent is
///        false and only 2 client exists
///
/// Expected:
/// - m_rx_subscribe_map is not empty
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - request_flag is true
/// - is_sent is false
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckIsSentIsFalseClientCountIsNotZero)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{true};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{true};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Initialize secondary client
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp.first            = "192.168.1.1";
    remote_subscriber->event_endpoint.tcp.second           = 601;
    remote_subscriber->event_endpoint.udp.first            = "192.168.1.2";
    remote_subscriber->event_endpoint.udp.second           = 117;

    // Insert another client to m_clients_list
    m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_clients_list.emplace_back(remote_subscriber);

    // Execute test
    m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, false, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_TRUE(request_flag);
    EXPECT_FALSE(is_sent);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty and is_sent
///        is false and callback is not registered
///
/// Expected:
/// - no exception is thrown when invoking notify_lg_sent_subscribe_ack
/// - m_rx_subscribe_map is empty
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckIsSentIsFalseCallbackNotRegistered)
{
    // Execute test
    EXPECT_NO_THROW(m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, false, m_event_endpoint));

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is not empty but no clients
///        exists
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckNoClients)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Clear m_clients_list
    m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_clients_list.clear();

    // Execute test
    m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, true, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests notify_lg_sent_subscribe_ack when rx_subscribe_map is empty
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, NotifyLgSentSubscribeAckMapIsEmpty)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Clear rx_subscribe_map
    m_sdm.m_map_handler.m_rx_subscribe_map.clear();

    // Execute test
    m_sdm.notify_lg_sent_subscribe_ack(m_eventgroup_entry, true, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests on_subscribe_server_ttl_expire when rx_subscribe_map is not empty
///        and only 1 client exists
///
/// Expected:
/// - m_rx_subscribe_map is empty
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is false
/// - has_expired is true
/// - recv_options is empty
/// - request_flag is false
/// - is_sent is true
///
TEST_F(SDManagerCbkTest, OnSubscribeServerTtlExpireSingleClient)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{true};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{true};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Execute test
    m_sdm.on_subscribe_server_ttl_expire(service_id, instance_id, major, eventgroup_id, m_event_endpoint);

    // Assertion
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_FALSE(is_subscribed);
    EXPECT_TRUE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(request_flag);
    EXPECT_TRUE(is_sent);
}

///
/// @brief Tests on_subscribe_server_ttl_expire when rx_subscribe_map is not empty
///        and multiple client exists
///
/// Expected:
/// - m_rx_subscribe_map is not empty
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id
/// - actual_eventgroup_id is equal to eventgroup_id
/// - actual_major is equal to major
/// - is_subscribed is false
/// - has_expired is true
/// - recv_options is empty
/// - request_flag is false
/// - is_sent is true
///
TEST_F(SDManagerCbkTest, OnSubscribeServerTtlExpireMultipleClient)
{
    // Test Parameters
    service_id_t actual_service_id{0};
    instance_id_t actual_instance_id{0};
    major_version_t actual_major{0};
    eventgroup_id_t actual_eventgroup_id{0};
    option_arr_t recv_options;
    bool is_subscribed{true};
    bool has_expired{true};
    bool request_flag{false};
    bool is_sent{true};
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) {
        actual_service_id    = service_id;
        actual_instance_id   = instance_id;
        actual_eventgroup_id = eventgroup_id;
        actual_major         = major;
        is_subscribed        = subscribed;
        has_expired          = expired;
        request_flag         = initial_data;
        recv_options         = endpoint_options;
        is_sent              = sent;
        callback_invoked     = true;
    });

    // Initialize secondary client
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp.first            = "192.168.1.1";
    remote_subscriber->event_endpoint.tcp.second           = 601;
    remote_subscriber->event_endpoint.udp.first            = "192.168.1.2";
    remote_subscriber->event_endpoint.udp.second           = 117;

    // Insert another client to m_clients_list
    m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_clients_list.emplace_back(remote_subscriber);

    // Execute test
    m_sdm.on_subscribe_server_ttl_expire(service_id, instance_id, major, eventgroup_id, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id, actual_instance_id);
    EXPECT_EQ(eventgroup_id, actual_eventgroup_id);
    EXPECT_EQ(major, actual_major);
    EXPECT_FALSE(is_subscribed);
    EXPECT_TRUE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(request_flag);
    EXPECT_TRUE(is_sent);
}

///
/// @brief Tests on_subscribe_server_ttl_expire when rx_subscribe_map is not empty
///        and only 1 client exists but callback is not registered
///
/// Expected:
/// - no exception is thrown
/// - m_rx_subscribe_map is empty
///
TEST_F(SDManagerCbkTest, OnSubscribeServerTtlExpireCallbackNotRegistered)
{
    // Execute test
    EXPECT_NO_THROW(
        m_sdm.on_subscribe_server_ttl_expire(service_id, instance_id, major, eventgroup_id, m_event_endpoint));

    // Assertion
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests on_subscribe_server_ttl_expire when rx_subscribe_map is not empty
///        but no clients exists
///
/// Expected:
/// - m_rx_subscribe_map is not empty
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, OnSubscribeServerTtlExpireNoSubscriberClient)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Clear m_clients_list
    m_sdm.m_map_handler.m_rx_subscribe_map[eventgroup_entry_key]->m_clients_list.clear();

    // Execute test
    m_sdm.on_subscribe_server_ttl_expire(service_id, instance_id, major, eventgroup_id, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests on_subscribe_server_ttl_expire when rx_subscribe_map is empty
///
/// Expected:
/// - m_rx_subscribe_map is not empty
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, OnSubscribeServerTtlExpireRxSubscribeMapIsEmpty)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Clear rx_subscribe_map
    m_sdm.m_map_handler.m_rx_subscribe_map.clear();

    // Execute test
    m_sdm.on_subscribe_server_ttl_expire(service_id, instance_id, major, eventgroup_id, m_event_endpoint);

    // Assertion
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests on_subscribe_server_ttl_expire when tx_offer_map is empty
///
/// Expected:
/// - m_rx_subscribe_map is not empty
/// - callback_invoked is false
///
TEST_F(SDManagerCbkTest, OnSubscribeServerTtlExpireTxOfferMapIsEmpty)
{
    // Test Parameters
    bool callback_invoked{false};

    // Register server subscribe callback
    m_sdm.set_server_subscribe_cbk([&](service_id_t service_id,
                                       instance_id_t instance_id,
                                       eventgroup_id_t eventgroup_id,
                                       major_version_t major,
                                       bool subscribed,
                                       bool expired,
                                       option_arr_t& endpoint_options,
                                       bool initial_data,
                                       bool sent) { callback_invoked = true; });

    // Clear rx_subscribe_map
    m_sdm.m_map_handler.m_tx_offer_map.clear();

    // Execute test
    m_sdm.on_subscribe_server_ttl_expire(service_id, instance_id, major, eventgroup_id, m_event_endpoint);

    // Assertion
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara