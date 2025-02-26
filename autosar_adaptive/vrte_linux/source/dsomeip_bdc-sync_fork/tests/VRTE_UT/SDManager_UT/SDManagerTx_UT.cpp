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
extern bool m_stop_server_subscribe_ttl_timer_invoked;
bool sd_message_factory::create_find_entry_invoked;
bool udp_handler::send_message_invoked;
bool sd_message_factory::create_offer_eo_invoked;

namespace testing
{
class SDManagerTxTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize Endpoints
        ip_endpoint_t src("192.168.1.10", 5000);
        ip_endpoint_t dst("192.168.1.11", 6000);
        key_endpoint = {src, dst};

        src_endpoint.ip_addr.clear();
        event_endpoint.tcp.first.clear();
        event_endpoint.udp.first.clear();

        // Intialize SD Message
        tx_sd_message = std::make_shared<message_sd_impl>();
        sd_map.m_sd_message_map.clear();
    }

    virtual void TearDown() override
    {
        m_tmr_thr_pool.stop();
        while (m_tmr_thr_pool.m_timer_thread_pool.size() > 0)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        tx_sd_message->m_entries.clear();
        tx_sd_message->m_options.clear();
        tx_sd_message.reset();

        if (sd_map.m_sd_message_map.find(key_endpoint) != sd_map.m_sd_message_map.end())
        {
            sd_map.m_sd_message_map[key_endpoint]->wrapped_sd_msg->get_options().clear();
            sd_map.m_sd_message_map[key_endpoint]->wrapped_sd_msg->get_entries().clear();
        }
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();
    sd_map_handler& sd_map           = sd_map_handler::get();

    src_dst_endpoint_s key_endpoint;
    std::shared_ptr<message_sd_impl> tx_sd_message;

    source_endpoint_s src_endpoint;
    event_endpoint_s event_endpoint;
};

///
/// @brief Tests send_sd_message when sd collection timeout is 0
///
/// Expected:
/// - return value of m_map_handler.get_sd_message() is null
///
TEST_F(SDManagerTxTest, SendSDMessageTimeOutIsZero)
{
    // Set SD collection timeout to 0
    config_manager::get_instance().m_sd_config->m_sd_collection_timeout.value = 0;

    // Execute test
    m_sdm.send_sd_message(key_endpoint, tx_sd_message);

    // Assertion
    // Assert key_endpoint is not added in wrapping
    EXPECT_EQ(m_sdm.m_map_handler.get_sd_message(key_endpoint), nullptr);
}

///
/// @brief Tests send_sd_message when sd collection timeout is 1
///
/// Expected:
/// - return value of m_map_handler.get_sd_message() is not null
///
TEST_F(SDManagerTxTest, SendSDMessageTimeOutIsNotZero)
{
    // Set SD collection timeout to 1
    config_manager::get_instance().m_sd_config->m_sd_collection_timeout.value = 1;

    // Execute test
    m_sdm.send_sd_message(key_endpoint, tx_sd_message);

    // Assertion
    // Assert key_endpoint is added in wrapping
    EXPECT_NE(m_sdm.m_map_handler.get_sd_message(key_endpoint), nullptr);
}

///
/// @brief Tests wrap_sd_message() when no entry instance is retrieved from sd message
///
/// Expected:
/// - No exception is thrown when wrap_sd_message() is executed
///
TEST_F(SDManagerTxTest, WrapSDMessageNullMsgptrs)
{
    tx_sd_message = nullptr;

    // Execute test
    EXPECT_NO_THROW(m_sdm.wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoint));
}

///
/// @brief Tests wrap_sd_message() when no entry instance is retrieved from sd message
///
/// Expected:
/// - No exception is thrown when wrap_sd_message() is executed
/// - No endpoints are saved in map
///
TEST_F(SDManagerTxTest, WrapSDMessageNoEntriesRetrived)
{
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    sd_msg_collection->wrapped_sd_msg                      = std::make_shared<message_sd_impl>();
    sd_map.add_sd_message(key_endpoint, sd_msg_collection);

    // Execute test
    EXPECT_NO_THROW(m_sdm.wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoint));
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->wrapped_sd_msg->get_options().empty());
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->wrapped_sd_msg->get_entries().empty());
}

///
/// @brief Tests wrap_sd_message() when endpoints specified are invalid and options from message are provided
///
/// Expected:
/// - No exception is thrown when wrap_sd_message() is executed
/// - Invalid endpoints are not added in map
/// - Options are saved
///
TEST_F(SDManagerTxTest, WrapSDMessageInvalidEndpoints)
{
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    sd_msg_collection->wrapped_sd_msg                      = std::make_shared<message_sd_impl>();
    sd_map.add_sd_message(key_endpoint, sd_msg_collection);

    entry_ptr_t entry = std::make_shared<entry_impl>();
    tx_sd_message->insert(entry);

    ara::core::Vector<option_ptr_t> rx_options{nullptr, nullptr, nullptr};
    tx_sd_message->insert(rx_options);

    ara::core::Vector<option_ptr_t> exp_options{nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

    // Execute test
    EXPECT_NO_THROW(m_sdm.wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoint));
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->event_endpoint_map.empty());
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->src_endpoint_map.empty());
    ASSERT_FALSE(sd_msg_collection->wrapped_sd_msg->get_options().empty());
    EXPECT_EQ(exp_options, sd_msg_collection->wrapped_sd_msg->get_options());
}

///
/// @brief Tests wrap_sd_message() when endpoints specified are valid
///
/// Expected:
/// - No exception is thrown when wrap_sd_message() is executed
/// - Valid endpoints are added in map
///
TEST_F(SDManagerTxTest, WrapSDMessageValidEndpoints)
{
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    sd_msg_collection->wrapped_sd_msg                      = std::make_shared<message_sd_impl>();
    sd_map.add_sd_message(key_endpoint, sd_msg_collection);

    entry_ptr_t entry = std::make_shared<entry_impl>();
    tx_sd_message->insert(entry);

    src_endpoint.ip_addr     = "192.168.1.10";
    event_endpoint.tcp.first = "192.168.1.10";
    event_endpoint.udp.first = "192.168.1.20";

    // Execute test
    EXPECT_NO_THROW(m_sdm.wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoint));
    ASSERT_FALSE(sd_map.m_sd_message_map[key_endpoint]->event_endpoint_map.empty());
    EXPECT_EQ(event_endpoint, sd_map.m_sd_message_map[key_endpoint]->event_endpoint_map[1]);

    ASSERT_FALSE(sd_map.m_sd_message_map[key_endpoint]->src_endpoint_map.empty());
    EXPECT_EQ(src_endpoint, sd_map.m_sd_message_map[key_endpoint]->src_endpoint_map[1]);
}

///
/// @brief Tests wrap_sd_message() when new message for accumulation is processed, endpoints specified are invalid
///    and no timer thread is available
///
/// Expected:
/// - No exception is thrown when wrap_sd_message() is executed
/// - Invalid endpoints are not added in map
/// - No timer thread retrieved from pool
///
TEST_F(SDManagerTxTest, WrapSDMessageNewMsgInvalidEndpointsNoTimerAvailable)
{
    entry_ptr_t entry = std::make_shared<entry_impl>();
    tx_sd_message->insert(entry);

    // Execute test
    EXPECT_NO_THROW(m_sdm.wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoint));
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->event_endpoint_map.empty());
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->src_endpoint_map.empty());
    EXPECT_TRUE(sd_map.m_sd_message_map[key_endpoint]->timer_ptr.expired());
}

///
/// @brief Tests wrap_sd_message() when new message for accumulation is processed and timer is expired/finished
///
/// Expected:
/// - No exception is thrown when wrap_sd_message() is executed
/// - Valid endpoints are added in map
/// - Timer thread is retrieved from pool
/// - SD Message instance is deleted in map when timer is expired/finished
///
TEST_F(SDManagerTxTest, WrapSDMessageNewMsgValidEndpointsTimerAvailable)
{
    const int max_thrd_wait_iter{15};

    entry_ptr_t entry = std::make_shared<entry_impl>();
    entry->m_type     = entry_type(0xAB);
    tx_sd_message->insert(entry);

    src_endpoint.ip_addr     = "192.168.1.10";
    event_endpoint.tcp.first = "192.168.1.10";
    event_endpoint.udp.first = "192.168.1.20";

    m_tmr_thr_pool.set_max_size(1);
    m_sdm.m_cfg_mgr.m_sd_config->m_sd_collection_timeout.value = 250;

    // Execute test
    EXPECT_NO_THROW(m_sdm.wrap_sd_message(key_endpoint, tx_sd_message, src_endpoint, event_endpoint));

    std::unique_lock<std::mutex> lock(m_sdm.m_sd_collection_mutex);

    // Check first if instance is still existing in map
    if (sd_map.m_sd_message_map.find(key_endpoint) != sd_map.m_sd_message_map.end())
    {
        ASSERT_FALSE(sd_map.m_sd_message_map[key_endpoint]->event_endpoint_map.empty());
        EXPECT_EQ(event_endpoint, sd_map.m_sd_message_map[key_endpoint]->event_endpoint_map[0]);

        ASSERT_FALSE(sd_map.m_sd_message_map[key_endpoint]->src_endpoint_map.empty());
        EXPECT_EQ(src_endpoint, sd_map.m_sd_message_map[key_endpoint]->src_endpoint_map[0]);

        EXPECT_FALSE(sd_map.m_sd_message_map[key_endpoint]->timer_ptr.expired());
    }

    lock.unlock();

    // Wait for the timer thread to finish its execution
    for (int i = 0; i < max_thrd_wait_iter; i++)
    {
        lock.lock();
        if (m_tmr_thr_pool.get_timer_thread().expired())
        {
            lock.unlock();
            std::this_thread::sleep_for(std::chrono::milliseconds(75));
        }
        else
        {
            lock.unlock();
            break;
        }
    }

    lock.lock();
    EXPECT_EQ(sd_map.m_sd_message_map.find(key_endpoint), sd_map.m_sd_message_map.end());
    lock.unlock();
}

class SDManagerSendOfferResponseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Create local subscriber
        m_local_subscriber = std::make_shared<local_subscriber_s>();

        m_local_subscriber->state                      = e_subscriber_state::UNSUBSCRIBED;
        m_local_subscriber->is_sent_by_retry_subscribe = true;

        // Insert subscribe info into tx_subscribe_map
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key] = std::make_shared<tx_subscribe>(service_id,
                                                                                               instance_id,
                                                                                               major,
                                                                                               eventgroup_id);

        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_list.emplace_back(m_local_subscriber);
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber      = m_local_subscriber;
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_count = 0;

        m_sdm.m_lg_client_subscribe_cbk = nullptr;
    }

    virtual void TearDown() override
    {
        m_local_subscriber.reset();
        m_sdm.m_map_handler.m_tx_subscribe_map.clear();
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();

    std::shared_ptr<local_subscriber_s> m_local_subscriber;

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const eventgroup_id_t eventgroup_id{0x0001};

    eventgroup_entry_key_s subscribe_key{service_id, instance_id, major, eventgroup_id};
};

///
/// @brief Tests send_offer_response when local subscriber state is not PENDING
///
/// Expected:
/// - m_local_subscriber state is PENDING
/// - is_sent_by_retry_subscribe is false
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
TEST_F(SDManagerSendOfferResponseTest, SendOfferResponseLocalSubscriberStateIsNotPending)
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

    // Execute test
    m_sdm.send_offer_response(service_id, instance_id, major);

    // Assertion
    EXPECT_EQ(e_subscriber_state::PENDING, m_local_subscriber->state);
    EXPECT_FALSE(m_local_subscriber->is_sent_by_retry_subscribe);
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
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
/// @brief Tests send_offer_response when local subscriber state is PENDING
///
/// Expected:
/// - m_local_subscriber state is PENDING
/// - is_sent_by_retry_subscribe is false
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
TEST_F(SDManagerSendOfferResponseTest, SendOfferResponseLocalSubscriberStateIsPending)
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

    // Set local_subscriber_state to pending
    m_local_subscriber->state = e_subscriber_state::PENDING;

    // Execute test
    m_sdm.send_offer_response(service_id, instance_id, major);

    // Assertion
    EXPECT_EQ(e_subscriber_state::PENDING, m_local_subscriber->state);
    EXPECT_FALSE(m_local_subscriber->is_sent_by_retry_subscribe);
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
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
/// @brief Tests send_offer_response when no local subscriber exists
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is false
///
TEST_F(SDManagerSendOfferResponseTest, SendOfferResponseNoLocalSubscriber)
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

    // Clear client_endpoint_list
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_list.clear();

    // Execute test
    m_sdm.send_offer_response(service_id, instance_id, major);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests send_offer_response when tx_subscribe_map is empty
///
/// Expected:
/// - callback_invoked is false
///
TEST_F(SDManagerSendOfferResponseTest, SendOfferResponseTxSubscribeMapIsEmpty)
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

    // Clear tx_subscribe_map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Execute test
    m_sdm.send_offer_response(service_id, instance_id, major);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

class SDManagerSendAccumulatedSdMsgTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        src                       = std::make_pair("192.168.1.10", 6001);
        dst                       = std::make_pair("192.168.1.20", 6002);
        key_endpoint.src_endpoint = src;
        key_endpoint.dst_endpoint = dst;

        m_sdm.m_map_handler.is_del_sd_msg_invoked = false;
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_sd_message_map.clear();
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();

    ip_endpoint_t src, dst;
    src_dst_endpoint_s key_endpoint;
};

///
/// @brief Tests send_accumulated_sd_msg when m_sd_message_map is empty
///
/// Expected:
/// - function does not throw
/// - m_sd_message_map is empty
///
TEST_F(SDManagerSendAccumulatedSdMsgTest, SendAccumulatedSdMsgNullSdCollection)
{
    // Execute test
    EXPECT_NO_THROW(m_sdm.send_accumulated_sd_msg(key_endpoint));

    EXPECT_TRUE(m_sdm.m_map_handler.m_sd_message_map.empty());
}

///
/// @brief Tests send_accumulated_sd_msg when m_sd_message_map is empty and timer is expired
///
/// Expected:
/// - function does not throw
/// - del_sd_message is invoked
/// - m_sd_message_map is empty
///
TEST_F(SDManagerSendAccumulatedSdMsgTest, SendAccumulatedSdMsgTimerExpired)
{
    // Test parameters
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    sd_msg_collection->wrapped_sd_msg                      = std::make_shared<message_sd_impl>();
    sd_msg_collection->timer_ptr                           = std::weak_ptr<timer_thread_impl>();

    m_sdm.m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);

    // Execute test
    EXPECT_NO_THROW(m_sdm.send_accumulated_sd_msg(key_endpoint));

    EXPECT_TRUE(m_sdm.m_map_handler.is_del_sd_msg_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_sd_message_map.empty());
}

///
/// @brief Tests send_accumulated_sd_msg when m_sd_message_map is empty and timer is not expired
///
/// Expected:
/// - function does not throw
/// - del_sd_message is invoked
/// - m_sd_message_map is empty
///
TEST_F(SDManagerSendAccumulatedSdMsgTest, SendAccumulatedSdMsgTimerNotExpired)
{
    // Test Parameters
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    sd_msg_collection->wrapped_sd_msg                      = std::make_shared<message_sd_impl>();
    sd_msg_collection->timer_ptr = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);

    m_sdm.m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);

    // Execute test
    EXPECT_NO_THROW(m_sdm.send_accumulated_sd_msg(key_endpoint));

    EXPECT_TRUE(m_sdm.m_map_handler.is_del_sd_msg_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_sd_message_map.empty());
}

class SDManagerSendUnicastOfferTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        dst = std::make_pair("192.168.1.10", 6001);
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_rx_find_map.clear();
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};

    ip_endpoint_t dst;
};

///
/// @brief Tests on_send_unicast_offer when rx_find_map is empty
///
/// Expected:
/// - function does not throw
///
TEST_F(SDManagerSendUnicastOfferTest, OnSendUnicastOfferNullRxFindService)
{
    // Execute test
    EXPECT_NO_THROW(m_sdm.on_send_unicast_offer(service_id, instance_id, major_ver, minor_ver, dst));
}

///
/// @brief Tests on_send_unicast_offer when offer service list is empty
///
/// Expected:
/// - function does not throw
/// - m_rx_find_map is empty
///
TEST_F(SDManagerSendUnicastOfferTest, OnSendUnicastOfferOfferListIsEmpty)
{
    // Add rx find service
    std::shared_ptr<rx_find_service> rx_find_ptr = std::make_shared<rx_find_service>();
    rx_find_ptr->m_service_id                    = service_id;
    rx_find_ptr->m_instance_id                   = instance_id;
    rx_find_ptr->m_major_version                 = major_ver;
    rx_find_ptr->m_minor_version                 = minor_ver;
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find_ptr);

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_send_unicast_offer(service_id, instance_id, major_ver, minor_ver, dst));

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_find_map.empty());
}

///
/// @brief Tests on_send_unicast_offer when tx offer is nullptr in offer service
///        list
///
/// Expected:
/// - function does not throw
/// - m_rx_find_map is empty
///
TEST_F(SDManagerSendUnicastOfferTest, OnSendUnicastOfferNullTxOffer)
{
    tx_offer_list_t tx_offer_list;
    std::shared_ptr<tx_offer_service> tx_offer_ptr = nullptr;
    tx_offer_list.emplace_back(tx_offer_ptr);

    // Add rx find service
    std::shared_ptr<rx_find_service> rx_find_ptr = std::make_shared<rx_find_service>();
    rx_find_ptr->m_service_id                    = service_id;
    rx_find_ptr->m_instance_id                   = instance_id;
    rx_find_ptr->m_major_version                 = major_ver;
    rx_find_ptr->m_minor_version                 = minor_ver;
    rx_find_ptr->m_offer_service_list            = tx_offer_list;
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find_ptr);

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_send_unicast_offer(service_id, instance_id, major_ver, minor_ver, dst));

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_find_map.empty());
}

///
/// @brief Tests on_send_unicast_offer when offer_service_list is null and
///        running timers count is greater than 0
///
/// Expected:
/// - function does not throw
/// - m_rx_find_map is not empty
///
TEST_F(SDManagerSendUnicastOfferTest, OnSendUnicastOfferNullOfferListNonZeroRunningTimerCount)
{
    tx_offer_list_t tx_offer_list;
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_list.emplace_back(tx_offer_ptr);

    // Add rx find service
    std::shared_ptr<rx_find_service> rx_find_ptr = std::make_shared<rx_find_service>();
    rx_find_ptr->m_service_id                    = service_id;
    rx_find_ptr->m_instance_id                   = instance_id;
    rx_find_ptr->m_major_version                 = major_ver;
    rx_find_ptr->m_minor_version                 = minor_ver;
    rx_find_ptr->m_offer_service_list            = tx_offer_list;
    rx_find_ptr->m_running_timers_count          = 1;
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find_ptr);

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_send_unicast_offer(service_id, instance_id, major_ver, minor_ver, dst));

    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_find_map.empty());
}

///
/// @brief Tests on_send_unicast_offer when tx_offer config is nullptr on create_unicast_offer
///
/// Expected:
/// - function does not throw
/// - m_rx_find_map is empty
///
TEST_F(SDManagerSendUnicastOfferTest, OnSendUnicastOfferNullConfig)
{
    service_id_t zero_service_id{0};

    tx_offer_list_t tx_offer_list;
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->m_service_id                     = zero_service_id;
    tx_offer_list.emplace_back(tx_offer_ptr);

    // Add rx find service
    std::shared_ptr<rx_find_service> rx_find_ptr = std::make_shared<rx_find_service>();
    rx_find_ptr->m_service_id                    = zero_service_id;
    rx_find_ptr->m_instance_id                   = instance_id;
    rx_find_ptr->m_major_version                 = major_ver;
    rx_find_ptr->m_minor_version                 = minor_ver;
    rx_find_ptr->m_offer_service_list            = tx_offer_list;
    m_sdm.m_map_handler.add_rx_find_service(zero_service_id, instance_id, major_ver, minor_ver, rx_find_ptr);

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_send_unicast_offer(zero_service_id, instance_id, major_ver, minor_ver, dst));

    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_find_map.empty());
}

class SDManagerSendFindServiceTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        sd_message_factory::create_find_entry_invoked = false;
        udp_handler::send_message_invoked             = false;
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_tx_find_map.clear();
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();
    config_manager& m_config_manager = config_manager::get_instance();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};
};

///
/// @brief Tests on_send_find_service when send_tx_find is null
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerSendFindServiceTest, OnSendFindServiceSendTxFindIsNull)
{
    // Execute Test
    EXPECT_NO_THROW(m_sdm.on_send_find_service(service_id, instance_id, major_ver, minor_ver));
}

///
/// @brief Tests on_send_find_service when send_tx_find is not null and
///        get_sd_endpoint_list is empty
///
/// Expected:
/// - function does not throw an exception
/// - sd_message_factory::create_find_entry is invoked
/// - udp_handler::send_message is not invoked
///
TEST_F(SDManagerSendFindServiceTest, OnSendFindServiceSendTxFindIsNotNullAndEndpointListIsEmpty)
{
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);

    // Execute test
    EXPECT_NO_THROW(m_sdm.on_send_find_service(service_id, instance_id, major_ver, minor_ver));

    EXPECT_TRUE(sd_message_factory::create_find_entry_invoked);
    EXPECT_FALSE(udp_handler::send_message_invoked);
}

///
/// @brief Tests on_send_find_service when send_tx_find is not null and
///        get_sd_endpoint_list is not empty
///
/// Expected:
/// - function does not throw an exception
/// - sd_message_factory::create_find_entry is invoked
/// - udp_handler::send_message is invoked
///
TEST_F(SDManagerSendFindServiceTest, OnSendFindServiceSendTxFindIsNotNullAndEndpointListIsNotEmpty)
{
    // Initialize parameters
    service_discovery_config_s sd_endpoint_list;
    sd_endpoint_list.port                       = 0x1770;
    sd_endpoint_list.src_ipv4_address           = "192.168.1.10";
    sd_endpoint_list.dst_ipv4_multicast_address = "255.255.255.1";
    sd_endpoint_list.network_mask               = "192.168.1.20";

    m_config_manager.m_sd_config->m_sd_collection_timeout.value = 0;

    std::shared_ptr<tx_find_service> find_service = std::make_shared<tx_find_service>(service_id,
                                                                                      instance_id,
                                                                                      major_ver,
                                                                                      minor_ver);
    find_service->m_sd_endpoint_list.emplace_back(sd_endpoint_list);
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, find_service);

    // Execute test
    m_sdm.on_send_find_service(service_id, instance_id, major_ver, minor_ver);

    EXPECT_TRUE(sd_message_factory::create_find_entry_invoked);
    EXPECT_TRUE(udp_handler::send_message_invoked);
}

class SDManagerSubscribeResponseTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        is_suback                  = true;
        event_endpoints.tcp.first  = tcp_endpoint.first;
        event_endpoints.tcp.second = tcp_endpoint.second;
        event_endpoints.udp.first  = udp_endpoint.first;
        event_endpoints.udp.second = udp_endpoint.second;
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_rx_subscribe_map.clear();
        m_stop_server_subscribe_ttl_timer_invoked = false;
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const eventgroup_id_t eventgroup_id{0x0001};
    event_endpoint_s event_endpoints;
    const ip_endpoint_t tcp_endpoint{"192.168.0.1", 117};
    const ip_endpoint_t udp_endpoint{"192.168.0.2", 601};
    bool is_suback;
};

///
/// @brief Tests that send_subscribe_response executes
/// properly when rx_sub is equal to nullptr
///
/// Expected:
/// - no exception thrown when send_subscribe_response is called
///
TEST_F(SDManagerSubscribeResponseTest, SendSubscribeResponseRxSubIsNull)
{
    // Execute Test and Assertion
    EXPECT_NO_THROW(
        m_sdm.send_subscribe_response(service_id, instance_id, major, eventgroup_id, event_endpoints, is_suback));
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_subscribe(service_id, instance_id, major, eventgroup_id), nullptr);
}

///
/// @brief Tests that send_subscribe_response executes
/// properly when subscriber and entry is equal to nullptr
///
/// Expected:
/// - no exception thrown when send_subscribe_response is called
///
TEST_F(SDManagerSubscribeResponseTest, SendSubscribeResponseSubscriberAndEntryIsNull)
{
    // Initialize variable
    std::shared_ptr<rx_subscribe> rx_subscriber;

    // Initialize rx_subscribe
    rx_subscriber = std::make_shared<rx_subscribe>(service_id, instance_id, eventgroup_id, major);

    // Execute Test and Assertion
    // Check if rx_subscriber is successfully added
    ASSERT_EQ(m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major, eventgroup_id, rx_subscriber), true);

    // Check if the map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_NO_THROW(
        m_sdm.send_subscribe_response(service_id, instance_id, major, eventgroup_id, event_endpoints, is_suback));
}

///
/// @brief Tests that send_subscribe_response executes
/// properly when subscriber and entry has valid values,
/// and is_suback is true
///
/// Expected:
/// - no exception thrown when send_subscribe_response is called
/// - remote subscribe's state is SUBSCRIBED
///
TEST_F(SDManagerSubscribeResponseTest, SendSubscribeResponseSubsciberAndEntryNotNull)
{
    // Initialize variables
    std::shared_ptr<rx_subscribe> rx_subscriber;

    // Initialize rx_subscribe
    rx_subscriber = std::make_shared<rx_subscribe>(service_id, instance_id, eventgroup_id, major);
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp                  = tcp_endpoint;
    remote_subscriber->event_endpoint.udp                  = udp_endpoint;

    // Execute Test and Assertion
    // Check remote_subscriber is successfully added to client list
    ASSERT_EQ(rx_subscriber->add_client_to_list(remote_subscriber), true);

    // rx_subscriber is successfully added to the map
    ASSERT_EQ(m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major, eventgroup_id, rx_subscriber), true);

    // m_rx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());

    EXPECT_NO_THROW(m_sdm.send_subscribe_response(service_id,
                                                  instance_id,
                                                  major,
                                                  eventgroup_id,
                                                  remote_subscriber->event_endpoint,
                                                  is_suback));

    std::shared_ptr<rx_subscribe> actual_rx_subscriber            = m_sdm.m_map_handler.get_rx_subscribe(service_id,
                                                                                              instance_id,
                                                                                              major,
                                                                                              eventgroup_id);
    std::shared_ptr<remote_subscriber_s> actual_remote_subscriber = actual_rx_subscriber->find_client_in_list(
        remote_subscriber->event_endpoint);

    EXPECT_EQ(actual_remote_subscriber->state, e_subscriber_state::SUBSCRIBED);
}

///
/// @brief Tests that send_subscribe_response executes
/// properly when subscriber and entry has valid values,
/// is_suback is false, and client count is zero
///
/// Expected:
/// - no exception thrown when send_subscribe_response is called
/// - m_stop_server_subscribe_ttl_timer_invoked is equal to true
/// - rx_subscribe is deleted from the map
///
TEST_F(SDManagerSubscribeResponseTest, SendSubscribeResponseEntryNotNullSubAckFalseCltCntZero)
{
    // Initialize variables
    is_suback = false;
    std::shared_ptr<rx_subscribe> rx_subscriber;

    // Initialize rx_subscribe
    rx_subscriber = std::make_shared<rx_subscribe>(service_id, instance_id, eventgroup_id, major);
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp                  = tcp_endpoint;
    remote_subscriber->event_endpoint.udp                  = udp_endpoint;

    // Execute Test and Assertion
    // Check if subscribe ttl timer is not yet invoked
    ASSERT_FALSE(m_stop_server_subscribe_ttl_timer_invoked);

    // Check remote_subscriber is successfully added to client list
    ASSERT_EQ(rx_subscriber->add_client_to_list(remote_subscriber), true);

    // Check rx_subscriber is successfully added to the map
    ASSERT_EQ(m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major, eventgroup_id, rx_subscriber), true);

    // Check m_rx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_NO_THROW(m_sdm.send_subscribe_response(service_id,
                                                  instance_id,
                                                  major,
                                                  eventgroup_id,
                                                  remote_subscriber->event_endpoint,
                                                  is_suback));

    // Check if subscribe ttl timer is invoked
    EXPECT_TRUE(m_stop_server_subscribe_ttl_timer_invoked);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_subscribe(service_id, instance_id, major, eventgroup_id), nullptr);
}

///
/// @brief Tests that send_subscribe_response executes
/// properly when subscriber and entry has valid values,
/// is_suback is false, and client count is not zero
///
/// Expected:
/// - no exception thrown when send_subscribe_response is called
/// - m_stop_server_subscribe_ttl_timer_invoked is equal to true
/// - rx_subscribe is deleted from the map
/// - expected_client_count is 1
///
TEST_F(SDManagerSubscribeResponseTest, SendSubscribeResponseEntryNotNullSubAckFalseCltCntNotZero)
{
    // Initialize variables
    const ip_endpoint_t tcp_endpoint2{"192.168.0.3", 118};
    const ip_endpoint_t udp_endpoint2{"192.168.0.4", 602};
    is_suback                       = false;
    const int expected_client_count = 1;
    std::shared_ptr<rx_subscribe> rx_subscriber, actual_rx_subscriber;

    // Initialize rx_subscriber
    rx_subscriber = std::make_shared<rx_subscribe>(service_id, instance_id, eventgroup_id, major);
    std::shared_ptr<remote_subscriber_s> remote_subscriber1 = std::make_shared<remote_subscriber_s>();
    remote_subscriber1->event_endpoint.tcp                  = tcp_endpoint;
    remote_subscriber1->event_endpoint.udp                  = udp_endpoint;

    std::shared_ptr<remote_subscriber_s> remote_subscriber2 = std::make_shared<remote_subscriber_s>();
    remote_subscriber2->event_endpoint.tcp                  = tcp_endpoint2;
    remote_subscriber2->event_endpoint.udp                  = udp_endpoint2;

    // Execute Test and Assertion
    // Check if subscribe ttl timer is not yet invoked
    ASSERT_FALSE(m_stop_server_subscribe_ttl_timer_invoked);

    // Check remote_subscriber1 is successfully added to client list
    ASSERT_EQ(rx_subscriber->add_client_to_list(remote_subscriber1), true);

    // Check remote_subscriber2 is successfully added to client list
    ASSERT_EQ(rx_subscriber->add_client_to_list(remote_subscriber2), true);

    // Check rx_subscriber is successfully added to the map
    ASSERT_EQ(m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major, eventgroup_id, rx_subscriber), true);

    // Check m_rx_subscribe_map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
    EXPECT_NO_THROW(m_sdm.send_subscribe_response(service_id,
                                                  instance_id,
                                                  major,
                                                  eventgroup_id,
                                                  remote_subscriber1->event_endpoint,
                                                  is_suback));

    // Check if subscribe ttl timer is invoked
    EXPECT_TRUE(m_stop_server_subscribe_ttl_timer_invoked);
    actual_rx_subscriber = m_sdm.m_map_handler.get_rx_subscribe(service_id, instance_id, major, eventgroup_id);
    EXPECT_NE(actual_rx_subscriber, nullptr);
    EXPECT_EQ(actual_rx_subscriber->get_client_count(), expected_client_count);
}

class SDManagerMulticastOfferTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        sd_message_factory::create_offer_eo_invoked = false;
        udp_handler::send_message_invoked           = false;
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_tx_offer_map.clear();
    }
    service_discovery_manager& m_sdm = service_discovery_manager::get();
    service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x01};
};

///
/// @brief Tests that on_send_multicast_offer executes
/// properly when tx_offer is null
///
/// Expected:
/// - no exception thrown when send_subscribe_response is called
///
TEST_F(SDManagerMulticastOfferTest, OnSendMulticastOfferSendTxOfferNull)
{
    // Execute Test and Assertion
    EXPECT_NO_THROW(m_sdm.on_send_multicast_offer(service_id, instance_id, major, minor));
}

///
/// @brief Tests that on_send_multicast_offer executes
/// properly when tx_offer is not null
///
/// Expected:
/// - sd_message_factory::create_offer_entry_and_options is invoked
/// - m_udp_handler::send_message_invoked is true
///
TEST_F(SDManagerMulticastOfferTest, OnSendMulticastOfferSendTxOfferNotNull)
{
    // Initialize variable
    ara::core::String app_name{"Test"};

    std::shared_ptr<tx_offer_service> add_tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                        service_id,
                                                                                        instance_id,
                                                                                        major,
                                                                                        minor);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major, minor, add_tx_offer);

    // Execute Test
    m_sdm.on_send_multicast_offer(service_id, instance_id, major, minor);

    // Assertion
    ASSERT_TRUE(sd_message_factory::create_offer_eo_invoked);
    ASSERT_TRUE(udp_handler::send_message_invoked);
}

///
/// @brief Tests that on_send_multicast_offer executes
/// properly when tx_offer is not null and
/// sd_collection_timeout is not 0
///
/// Expected:
/// - sd_message_factory::create_offer_entry_and_options is invoked
/// - m_udp_handler::send_message_invoked is false
///
TEST_F(SDManagerMulticastOfferTest, OnSendMulticastOfferSendTxOfferNotNullTimeOutNotZero)
{
    // Initialize variable
    config_manager::get_instance().m_sd_config->m_sd_collection_timeout.value = 1;
    service_id                                                                = 0;
    ara::core::String app_name{"Test"};

    std::shared_ptr<tx_offer_service> add_tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                        service_id,
                                                                                        instance_id,
                                                                                        major,
                                                                                        minor);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major, minor, add_tx_offer);

    // Execute Test
    m_sdm.on_send_multicast_offer(service_id, instance_id, major, minor);

    // Assertion
    ASSERT_TRUE(sd_message_factory::create_offer_eo_invoked);
    ASSERT_FALSE(udp_handler::send_message_invoked);
}

class SDManagerSendSubscribeMessageTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
        m_cfg.m_ipv4_addr = "";
        m_cfg.m_port      = 0;
        m_sdm.m_map_handler.m_rx_offer_map.clear();
        udp_handler::send_message_invoked = false;
    }

    service_discovery_manager& m_sdm            = service_discovery_manager::get();
    config_manager& m_cfg                       = config_manager::get_instance();
    std::shared_ptr<message_sd_impl> sd_msg_obj = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};
    source_endpoint_s src_endpoint;
    bool ret{false};
};

///
/// @brief Tests send_subscribe_message when get_rx_offer is null
///
/// Expected:
/// - no exception thrown when send_subscribe_message is called
/// - subscribe message is not sent
/// - send message is not invoked
///
TEST_F(SDManagerSendSubscribeMessageTest, SendSubscribeMessageGetRxOfferIsNull)
{
    // Execute test
    EXPECT_NO_THROW(ret = m_sdm.send_subscribe_message(service_id, instance_id, major_ver, sd_msg_obj, src_endpoint));

    // Assertion
    EXPECT_FALSE(ret);
    EXPECT_FALSE(udp_handler::send_message_invoked);
}

///
/// @brief Tests send_subscribe_message when get_rx_offer is not null and get_required_service
/// is null
///
/// Expected:
/// - no exception thrown when send_subscribe_message is called
/// - subscribe message is not sent
/// - send message is not invoked
///
TEST_F(SDManagerSendSubscribeMessageTest, SendSubscribeMessageGetRxOfferIsNotNullGetRequiredServiceIsNull)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);

    // Execute test
    EXPECT_NO_THROW(ret = m_sdm.send_subscribe_message(service_id, instance_id, major_ver, sd_msg_obj, src_endpoint));

    // Assertion
    EXPECT_FALSE(ret);
    EXPECT_FALSE(udp_handler::send_message_invoked);
}

///
/// @brief Tests send_subscribe_message when get_rx_offer is not null and get_required_service
/// is not null
///
/// Expected:
/// - no exception thrown when send_subscribe_message is called
/// - subscribe message is sent
/// - send message is invoked
///
TEST_F(SDManagerSendSubscribeMessageTest, SendSubscribeMessageGetRxOfferAndGetRequiredServiceAreNotNull)
{
    // Initialize parameters
    src_endpoint.ip_addr                                       = "192.168.1.11";
    src_endpoint.tcp_port                                      = 6000;
    src_endpoint.udp_port                                      = 5000;
    m_sdm.m_cfg_mgr.m_sd_config->m_sd_collection_timeout.value = 0;

    std::shared_ptr<ara::com::someip::service_instance_config_s> req_service_val
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    service_instance_t service_instance_pair = service_instance_t{service_id, instance_id, major_ver};
    m_sdm.m_cfg_mgr.m_sd_config->m_required_services[service_instance_pair] = req_service_val;
    m_sdm.m_cfg_mgr.m_port                                                  = 0x1770;

    // Execute test
    EXPECT_NO_THROW(ret = m_sdm.send_subscribe_message(service_id, instance_id, major_ver, sd_msg_obj, src_endpoint));

    // Assertion
    EXPECT_TRUE(ret);
    EXPECT_TRUE(udp_handler::send_message_invoked);
}

class SDManagerSendSubackNackMessageTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        src                                              = std::make_pair("192.168.1.10", 5000);
        dst                                              = std::make_pair("192.168.1.11", 6000);
        key_endpoint                                     = {src, dst};
        udp_handler::send_message_invoked                = false;
        m_cfg.m_sd_config->m_sd_collection_timeout.value = 0;
    }

    virtual void TearDown() override
    {
        m_cfg.m_ipv4_addr = "";
        m_cfg.m_port      = 0;
        m_sdm.m_map_handler.m_rx_offer_map.clear();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();
    config_manager& m_cfg            = config_manager::get_instance();
    service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    event_endpoint_s event_endpoints;
    std::shared_ptr<message_sd_impl> sd_msg_obj;
    ip_endpoint_t src, dst;
    src_dst_endpoint_s key_endpoint;
    const major_version_t major_ver{0x01};
};

///
/// @brief Tests send_suback_nack_message when sd_message_obj is null
///
/// Expected:
/// - no exception thrown when send_suback_nack_message is called
/// - subscribe ack/nack message is not sent
///
TEST_F(SDManagerSendSubackNackMessageTest, SendSubackNackMessageMsgObjIsNull)
{
    // Initialize parameters
    sd_msg_obj = nullptr;

    // Execute test
    EXPECT_NO_THROW(
        m_sdm.send_suback_nack_message(service_id, instance_id, major_ver, src, dst, sd_msg_obj, event_endpoints));

    // Assertion
    EXPECT_FALSE(udp_handler::send_message_invoked);
}

///
/// @brief Tests send_suback_nack_message when sd_message_obj is not null
/// and get_service() is null
///
/// Expected:
/// - no exception thrown when send_suback_nack_message is called
/// - subscribe ack/nack message is sent
///
TEST_F(SDManagerSendSubackNackMessageTest, SendSubackNackMessageMsgObjIsNotNullAndGetServiceIsNull)
{
    // Initialize parameters
    sd_msg_obj        = std::make_shared<message_sd_impl>();
    m_cfg.m_ipv4_addr = "192.168.1.11";
    m_cfg.m_port      = 30491;
    service_id        = 0;

    // Execute test
    EXPECT_NO_THROW(
        m_sdm.send_suback_nack_message(service_id, instance_id, major_ver, src, dst, sd_msg_obj, event_endpoints));

    // Assertion
    EXPECT_TRUE(udp_handler::send_message_invoked);
}

///
/// @brief Tests send_suback_nack_message when sd_message_obj is not null
/// and get_service() is not null
///
/// Expected:
/// - no exception thrown when send_suback_nack_message is called
/// - subscribe ack/nack message is sent
///
TEST_F(SDManagerSendSubackNackMessageTest, SendSubackNackMessageMsgObjAndGetServiceAreNotNull)
{
    // Initialize parameters
    sd_msg_obj        = std::make_shared<message_sd_impl>();
    m_cfg.m_ipv4_addr = "192.168.1.11";
    m_cfg.m_port      = 30491;

    // Execute test
    EXPECT_NO_THROW(
        m_sdm.send_suback_nack_message(service_id, instance_id, major_ver, src, dst, sd_msg_obj, event_endpoints));

    // Assertion
    EXPECT_TRUE(udp_handler::send_message_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara