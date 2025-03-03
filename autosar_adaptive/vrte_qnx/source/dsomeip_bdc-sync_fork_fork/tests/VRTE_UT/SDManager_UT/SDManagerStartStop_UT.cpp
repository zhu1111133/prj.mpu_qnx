#include "thread_pool.h"
#include "timer_thread_pool.h"
#define private public
#include "service_discovery_manager.h"
#undef private

#include "config_manager.h"

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
bool m_start_find_service_invoked;
bool m_start_offer_service_invoked;
bool m_stop_find_service_invoked;
bool m_stop_offer_service_invoked;
bool m_stop_offer_ttl_timer_invoked;
bool m_stop_subscribe_ttl_invoked;
bool m_stop_server_subscribe_ttl_timer_invoked;

namespace testing
{
class SDManagerStartTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_start_find_service_invoked  = false;
        m_start_offer_service_invoked = false;

        m_sdm.m_map_handler.m_tx_find_map[find_key]   = std::make_shared<tx_find_service>();
        m_sdm.m_map_handler.m_tx_offer_map[offer_key] = tx_offer_minor_map_t{
            {minor, std::make_shared<tx_offer_service>()}};
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_tx_find_map.clear();
        m_sdm.m_map_handler.m_tx_offer_map.clear();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const find_service_keys_s find_key{service_id, instance_id, major, minor};
    const offer_service_keys_s offer_key{service_id, instance_id, major};
};

///
/// @brief Tests start_all_tx_offers when map is empty
///
/// Expected:
/// - m_start_offer_service_invoked is false
/// - m_tx_offer_map is empty
///
TEST_F(SDManagerStartTest, StartAllTxOffersMapIsEmpty)
{
    // Clear tx_offer_map
    m_sdm.m_map_handler.m_tx_offer_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());

    // Execute test
    m_sdm.start_all_tx_offers();

    EXPECT_FALSE(m_start_offer_service_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
}

///
/// @brief Tests start_all_tx_offers when map is not empty
///
/// Expected:
/// - m_start_offer_service_invoked is true
/// - m_tx_offer_map is not empty
///
TEST_F(SDManagerStartTest, StartAllTxOffersMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());

    // Execute test
    m_sdm.start_all_tx_offers();

    EXPECT_TRUE(m_start_offer_service_invoked);
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());
}

///
/// @brief Tests start_all_tx_find when map is empty
///
/// Expected:
/// - m_start_find_service_invoked is false
/// - m_tx_find_map is empty
///
TEST_F(SDManagerStartTest, StartAllTxFindMapIsEmpty)
{
    // Clear tx_find_map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute test
    m_sdm.start_all_tx_find();

    EXPECT_FALSE(m_start_find_service_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests start_all_tx_find when map is empty
///
/// Expected:
/// - m_start_find_service_invoked is false
/// - m_tx_find_map is empty
///
TEST_F(SDManagerStartTest, StartAllTxFindMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute test
    m_sdm.start_all_tx_find();

    EXPECT_TRUE(m_start_find_service_invoked);
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests on_change_link_status when COM link is UP
///
///
/// Expected:
/// - Maps are not empty
/// - Find Service is started
/// - Offer Service is started
///
TEST_F(SDManagerStartTest, OnChangeLinkStatusUp)
{
    // Execute test
    m_sdm.on_change_link_status(e_link_status::CLS_LINK_UP);

    // Assertion
    // Maps are not empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Find Service is started
    EXPECT_TRUE(m_start_find_service_invoked);
    // Offer Service is started
    EXPECT_TRUE(m_start_offer_service_invoked);
}

///
/// @brief Tests on_change_link_status when COM link is INIT
///
/// Expected:
/// - Maps are not empty
/// - Find Service is started
/// - Offer Service is started
///
TEST_F(SDManagerStartTest, OnChangeLinkStatusInit)
{
    // Execute test
    m_sdm.on_change_link_status(e_link_status::CLS_INIT);

    // Assertion
    // Maps are not empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Find Service is started
    EXPECT_TRUE(m_start_find_service_invoked);
    // Offer Service is started
    EXPECT_TRUE(m_start_offer_service_invoked);
    ;
}

class SDManagerStopTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_stop_find_service_invoked               = false;
        m_stop_offer_service_invoked              = false;
        m_stop_offer_ttl_timer_invoked            = false;
        m_stop_subscribe_ttl_invoked              = false;
        m_stop_server_subscribe_ttl_timer_invoked = false;

        m_sdm.m_map_handler.m_tx_find_map[find_key]   = std::make_shared<tx_find_service>();
        m_sdm.m_map_handler.m_tx_offer_map[offer_key] = tx_offer_minor_map_t{
            {minor, std::make_shared<tx_offer_service>()}};
        m_sdm.m_map_handler.m_rx_offer_map[offer_key]         = std::make_shared<rx_offer_service>();
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key] = std::make_shared<tx_subscribe>();
        m_sdm.m_map_handler.m_rx_subscribe_map[subscribe_key] = std::make_shared<rx_subscribe>();

        src_endpoint = std::make_pair("192.168.1.10", 5000);
        dst_endpoint = std::make_pair("192.168.1.10", 5000);

        rx_session_key = {src_endpoint, dst_endpoint};

        m_sdm.m_map_handler.m_rx_session_map[rx_session_key] = std::make_shared<reboot_session_s>();
        m_sdm.m_map_handler.m_tx_session_map[dst_endpoint]   = std::make_shared<reboot_session_s>();
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_tx_find_map.clear();
        m_sdm.m_map_handler.m_tx_offer_map.clear();
        m_sdm.m_map_handler.m_rx_offer_map.clear();
        m_sdm.m_map_handler.m_tx_subscribe_map.clear();
        m_sdm.m_map_handler.m_rx_subscribe_map.clear();

        m_sdm.m_map_handler.m_rx_session_map.clear();
        m_sdm.m_map_handler.m_tx_session_map.clear();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const eventgroup_id_t event{0x0001};
    const find_service_keys_s find_key{service_id, instance_id, major, minor};
    const offer_service_keys_s offer_key{service_id, instance_id, major};
    const eventgroup_entry_key_s subscribe_key{service_id, instance_id, major, event};

    ip_endpoint_t src_endpoint, dst_endpoint;
    src_dst_endpoint_s rx_session_key;
};

///
/// @brief Tests stop_all_tx_find when map is empty
///
/// Expected:
/// - m_stop_find_service_invoked is false
/// - m_tx_find_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxFindMapIsEmpty)
{
    // Clear tx_find_map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute test
    m_sdm.stop_all_tx_find();

    EXPECT_FALSE(m_stop_find_service_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests stop_all_tx_find when map is not empty and state machine
///        is started
///
/// Expected:
/// - m_stop_find_service_invoked is true
/// - m_tx_find_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxFindMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Execute test
    m_sdm.stop_all_tx_find();

    EXPECT_TRUE(m_stop_find_service_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests stop_all_tx_offers when map is empty
///
/// Expected:
/// - m_stop_offer_service_invoked is false
/// - m_tx_offer_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxOffersMapIsEmpty)
{
    // Clear tx_offer_map
    m_sdm.m_map_handler.m_tx_offer_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());

    // Execute test
    m_sdm.stop_all_tx_offers();

    EXPECT_FALSE(m_stop_offer_service_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
}

///
/// @brief Tests stop_all_tx_offers when map is not empty
///
/// Expected:
/// - m_stop_offer_service_invoked is true
/// - m_tx_offer_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxOffersMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());

    // Execute test
    m_sdm.stop_all_tx_offers();

    EXPECT_TRUE(m_stop_offer_service_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
}

///
/// @brief Tests stop_all_rx_offer when map is empty
///
/// Expected:
/// - m_stop_offer_ttl_timer_invoked is false
/// - m_rx_offer_map is empty
///
TEST_F(SDManagerStopTest, StopAllRxOfferMapIsEmpty)
{
    // Clear rx_offer_map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());

    // Execute test
    m_sdm.stop_all_rx_offer();

    EXPECT_FALSE(m_stop_offer_ttl_timer_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
}

///
/// @brief Tests stop_all_tx_offer when map is not empty
///
/// Expected:
/// - m_stop_offer_ttl_timer_invoked is true
/// - m_rx_offer_map is empty
///
TEST_F(SDManagerStopTest, StopAllRxOfferMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_offer_map.empty());

    // Execute test
    m_sdm.stop_all_rx_offer();

    EXPECT_TRUE(m_stop_offer_ttl_timer_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
}

///
/// @brief Tests stop_all_tx_subscribe when map is empty
///
/// Expected:
/// - m_stop_subscribe_ttl_invoked is false
/// - m_tx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxSubscribeMapIsEmpty)
{
    // Clear m_tx_subscribe_map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Execute test
    m_sdm.stop_all_tx_subscribe();

    EXPECT_FALSE(m_stop_subscribe_ttl_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
}

///
/// @brief Tests stop_all_tx_subscribe when map is not empty
///        but client list is empty
///
/// Expected:
/// - m_stop_subscribe_ttl_invoked is false
/// - m_tx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxSubscribeMapIsNotEmptyClientListIsEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Execute test
    m_sdm.stop_all_tx_subscribe();

    EXPECT_FALSE(m_stop_subscribe_ttl_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
}

///
/// @brief Tests stop_all_tx_subscribe when map is not empty and
///        is_retry_subscribe_running is true
///
/// Expected:
/// - m_stop_subscribe_ttl_invoked is true
/// - m_tx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxSubscribeMapIsNotEmptyClientRetrySubscribe)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Create local_subscriber
    std::shared_ptr<local_subscriber_s> subscriber = std::make_shared<local_subscriber_s>();
    subscriber->is_retry_subscribe_running         = true;

    // Insert subsriber into the map
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_list.emplace_back(subscriber);

    // Execute test
    m_sdm.stop_all_tx_subscribe();

    EXPECT_TRUE(m_stop_subscribe_ttl_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
}

///
/// @brief Tests stop_all_tx_subscribe when map is not empty and
///        is_retry_subscribe_running is false
///
/// Expected:
/// - m_stop_subscribe_ttl_invoked is true
/// - m_tx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllTxSubscribeMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());

    // Create local_subscriber
    std::shared_ptr<local_subscriber_s> subscriber = std::make_shared<local_subscriber_s>();

    // Insert subsriber into the map
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_list.emplace_back(subscriber);

    // Execute test
    m_sdm.stop_all_tx_subscribe();

    EXPECT_TRUE(m_stop_subscribe_ttl_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
}

///
/// @brief Tests stop_all_rx_subscribe when map is empty
///
/// Expected:
/// - m_stop_server_subscribe_ttl_timer_invoked is false
/// - m_rx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllRxSubscribeMapIsEmpty)
{
    // Clear m_tx_subsribe_map
    m_sdm.m_map_handler.m_rx_subscribe_map.clear();

    // Confirm that map is empty
    ASSERT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());

    // Execute test
    m_sdm.stop_all_rx_subscribe();

    EXPECT_FALSE(m_stop_server_subscribe_ttl_timer_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests stop_all_rx_subscribe when rx_subscribe_map is not empty but
///        client_list is empty
///
/// Expected:
/// - m_stop_server_subscribe_ttl_timer_invoked is false
/// - m_rx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllRxSubscribeMapIsNotEmptyClientListIsEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());

    // Execute test
    m_sdm.stop_all_rx_subscribe();

    EXPECT_FALSE(m_stop_server_subscribe_ttl_timer_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests stop_all_rx_subscribe when maps are not empty
///
/// Expected:
/// - m_stop_server_subscribe_ttl_timer_invoked is true
/// - m_rx_subscribe_map is empty
///
TEST_F(SDManagerStopTest, StopAllRxSubscribeMapIsNotEmpty)
{
    // Confirm that map is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());

    // Create remote subscriber
    std::shared_ptr<remote_subscriber_s> subscriber = std::make_shared<remote_subscriber_s>();

    // Insert into map
    m_sdm.m_map_handler.m_rx_subscribe_map[subscribe_key]->m_clients_list.emplace_back(subscriber);

    // Execute test
    m_sdm.stop_all_rx_subscribe();

    EXPECT_TRUE(m_stop_server_subscribe_ttl_timer_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests on_change_link_status when COM link is DOWN
///
/// Expected:
/// - Tx Offer Service is stopped
/// - Tx Find Service is stopped
/// - Rx Offer Service is stopped
/// - Maps are empty
///
TEST_F(SDManagerStopTest, OnChangeLinkStatusDown)
{
    // Execute test
    m_sdm.on_change_link_status(e_link_status::CLS_LINK_DOWN);

    // Assertion
    // Tx Offer Service is stopped
    EXPECT_TRUE(m_stop_offer_service_invoked);
    // Tx Find Service is stopped
    EXPECT_TRUE(m_stop_find_service_invoked);
    // Rx Offer Service is stopped
    EXPECT_TRUE(m_stop_offer_ttl_timer_invoked);
    // Maps are empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_session_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_session_map.empty());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara