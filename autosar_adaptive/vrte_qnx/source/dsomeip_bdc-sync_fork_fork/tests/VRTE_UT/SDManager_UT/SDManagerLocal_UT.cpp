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
class SDManagerLocalTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_start_find_service_invoked  = false;
        m_stop_offer_service_invoked  = false;
        m_start_offer_service_invoked = false;
        m_stop_find_service_invoked   = false;

        m_src_endpoint.ip_addr  = "192.168.0.1";
        m_src_endpoint.tcp_port = 117;
        m_src_endpoint.udp_port = 601;

        service_instance_pair = service_instance_t{service_id, instance_id_1, major};
        m_local_subscriber    = std::make_shared<local_subscriber_s>();

        m_sdm.m_map_handler.m_tx_offer_map[offer_key] = tx_offer_minor_map_t{
            {minor, std::make_shared<tx_offer_service>()}};
        m_sdm.m_map_handler.m_rx_offer_map[offer_key]         = std::make_shared<rx_offer_service>();
        m_sdm.m_map_handler.m_tx_find_map[find_key]           = std::make_shared<tx_find_service>();
        m_sdm.m_map_handler.m_rx_find_map[find_key]           = std::make_shared<rx_find_service>();
        m_sdm.m_map_handler.m_rx_subscribe_map[subscribe_key] = std::make_shared<rx_subscribe>();
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key] = std::make_shared<tx_subscribe>();

        m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_service_id    = service_id;
        m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_instance_id   = instance_id_1;
        m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_major_version = major;
        m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_minor_version = minor;
        m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_eventgroup_list.emplace_back(eventgroup);

        m_sdm.m_map_handler.m_tx_find_map[find_key]->m_client_list.emplace_back(app_name);

        m_sdm.m_map_handler.m_rx_offer_map[offer_key] = std::make_shared<rx_offer_service>();
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber      = m_local_subscriber;
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_app_name_in_list      = false;
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_count = 0;

        m_sdm.m_cfg_mgr.m_sd_config->m_required_services[service_instance_pair] = nullptr;

        m_sdm.m_cfg_mgr.m_required_eventgroup                      = std::make_shared<eventgroup_config_s>();
        m_sdm.m_cfg_mgr.m_sd_config->m_sd_collection_timeout.value = 0;

        m_sdm.m_cfg_mgr.m_src_addr  = "192.168.1.11";
        m_sdm.m_cfg_mgr.m_ipv4_addr = "192.168.1.11";
        m_sdm.m_cfg_mgr.m_udp_port  = 5000;
        m_sdm.m_cfg_mgr.m_tcp_port  = 6000;
        m_sdm.m_cfg_mgr.m_port      = 30491;

        m_sdm.m_lg_availability_cbk     = nullptr;
        m_sdm.m_lg_client_subscribe_cbk = nullptr;

        m_sdm.m_udp_handler->m_is_sent = true;
    }

    virtual void TearDown() override
    {
        m_sdm.m_map_handler.m_tx_offer_map.clear();
        m_sdm.m_map_handler.m_tx_find_map.clear();
        m_sdm.m_map_handler.m_tx_subscribe_map.clear();

        m_sdm.m_map_handler.m_rx_offer_map.clear();
        m_sdm.m_map_handler.m_rx_find_map.clear();
        m_sdm.m_map_handler.m_rx_subscribe_map.clear();

        m_local_subscriber.reset();
        m_sdm.m_cfg_mgr.m_required_eventgroup.reset();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id_1{0x13};
    const instance_id_t instance_id_2{0x14};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const eventgroup_id_t eventgroup{0x0001};
    const ara::core::String app_name=m_sdm.m_apl_name;

    source_endpoint_s m_src_endpoint;
    service_instance_t service_instance_pair;

    const offer_service_keys_s offer_key{service_id, instance_id_1, major};
    const find_service_keys_s find_key{service_id, instance_id_1, major, minor};
    const eventgroup_entry_key_s subscribe_key{service_id, instance_id_1, major, eventgroup};

    std::shared_ptr<local_subscriber_s> m_local_subscriber;
};

///
/// @brief Tests local_find_service when service is already available
/// but callback is not set
///
/// Expected:
/// - No Exception is thrown when test function is executed
///
TEST_F(SDManagerLocalTest, LocalFindServiceOfferAvailButCallbackNotSet)
{
    
    // Execute test and Assertion
    EXPECT_NO_THROW(m_sdm.local_find_service(service_id, instance_id_1, major, minor, true));
}

///
/// @brief Tests local_find_service when service is already available
/// but callback is not set and link is down
///
/// Expected:
/// - No Exception is thrown when test function is executed
///
TEST_F(SDManagerLocalTest, LocalFindServiceOfferAvailButCallbackNotSetAndLinkDown)
{
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;
    m_sdm.on_udp_link_state_change(service_instance_pair, link_state);

    // Execute test and Assertion
    EXPECT_NO_THROW(m_sdm.local_find_service(service_id, instance_id_1, major, minor, true));
}

///
/// @brief Tests local_find_service when service is already available
/// and callback is set
///
/// Expected:
/// - Callback is invoked
/// - Callback values are correct
///
TEST_F(SDManagerLocalTest, LocalFindServiceOfferAvailAndCallbackIsSet)
{
    // Initialize variables
    service_id_t actual_service   = 0;
    instance_id_t actual_instance = 0;
    major_version_t actual_major  = 0;
    minor_version_t actual_minor  = 0;
    option_arr_t actual_options;
    bool actual_is_avail     = false;
    bool actual_is_reboot    = true;
    bool is_callback_invoked = false;

    m_sdm.m_map_handler.m_rx_offer_map[offer_key]->m_service_id    = service_id;
    m_sdm.m_map_handler.m_rx_offer_map[offer_key]->m_instance_id   = instance_id_1;
    m_sdm.m_map_handler.m_rx_offer_map[offer_key]->m_major_version = major;
    m_sdm.m_map_handler.m_rx_offer_map[offer_key]->m_minor_version = minor;

    // Set Callback
    m_sdm.set_availability_cbk([&](service_id_t service,
                                   instance_id_t instance,
                                   major_version_t major_ver,
                                   minor_version_t minor_ver,
                                   bool is_available,
                                   bool is_reboot_detected,
                                   option_arr_t& endpoint_options) {
        is_callback_invoked = true;
        actual_service      = service;
        actual_instance     = instance;
        actual_major        = major_ver;
        actual_minor        = minor_ver;
        actual_is_avail     = is_available;
        actual_is_reboot    = is_reboot_detected;
        actual_options      = endpoint_options;
    });
    const e_link_state_type link_state        = e_link_state_type::E_LINK_UP;
    m_sdm.on_udp_link_state_change(service_instance_pair, link_state);

    // Execute test
    m_sdm.local_find_service(service_id, instance_id_1, major, minor, true);

    // Assertion
    // Callback is invoked
    ASSERT_TRUE(is_callback_invoked);
    // Callback values are correct
    EXPECT_EQ(actual_service, service_id);
    EXPECT_EQ(actual_instance, instance_id_1);
    EXPECT_EQ(actual_major, major);
    EXPECT_EQ(actual_minor, minor);
    ASSERT_TRUE(actual_is_avail);
    ASSERT_FALSE(actual_is_reboot);
    ASSERT_TRUE(actual_options.empty());
}

///
/// @brief Tests local_find_service when service is NOT available
/// but find is already sent
///
/// Expected:
/// - Find Service is NOT started
/// - Tx find client list size is 2
///
TEST_F(SDManagerLocalTest, LocalFindServiceOfferNotAvailButFindAlreadyExists)
{
    // Initialize variables
    const ara::core::String app_name2 = "app_name2";
    const size_t expected_size_1      = 1;
    const size_t expected_size_2      = 2;

    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Check Tx Find is not empty
    ASSERT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());

    // Check that Tx Find has one client
    ASSERT_EQ(m_sdm.m_map_handler.m_tx_find_map[find_key]->m_client_list.size(), expected_size_1);

    // Execute test
    //
    m_sdm.set_apl_name(app_name2);
    m_sdm.local_find_service(service_id, instance_id_1, major, minor, true);

    // Assertion
    // Find Service is NOT started
    EXPECT_FALSE(m_start_find_service_invoked);
    // New Tx Find client has two clients
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_find_map[find_key]->m_client_list.size(), expected_size_2);
}

///
/// @brief Tests local_find_service when service is NOT available
/// for any instance but UDP is NOT established
///
/// Expected:
/// - Find Service is NOT started
/// - Tx Find Map is empty
///
TEST_F(SDManagerLocalTest, LocalFindServiceAnyInstanceButUdpFailed)
{
    // Initialize variables
    const instance_id_t any_instance = 0xFFFF;

    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Execute test
    m_sdm.local_find_service(service_id, any_instance, major, minor, true);

    // Assertion
    // Find Service is not started
    EXPECT_FALSE(m_start_find_service_invoked);
    // Tx Find Map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests local_find_service when service is NOT available
/// for any instance but UDP is established
///
/// Expected:
/// - Find Service is started
/// - Tx Find Map is NOT empty
///
TEST_F(SDManagerLocalTest, LocalFindServiceAnyInstance)
{
    // Initialize variables
    const instance_id_t any_instance = 0xFFFF;

    // Set SD config
    service_discovery_config_s sd_cfg;
    sd_cfg.port                        = 30491;
    sd_cfg.src_ipv4_address            = "192.168.1.11";
    sd_cfg.dst_ipv4_multicast_address  = "192.168.1.15";
    sd_cfg.network_mask                = "200.200.200.1";
    m_sdm.m_cfg_mgr.m_someip_sd_config = sd_cfg;

    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Execute test
    m_sdm.local_find_service(service_id, any_instance, major, minor, true);

    // Assertion
    // Find Service is started
    EXPECT_TRUE(m_start_find_service_invoked);
    // Tx Find Map is NOT empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests local_find_service when service is NOT available
/// for specific instance but required services config is null
///
/// Expected:
/// - Find Service is NOT started
/// - Tx Find Map is empty
///
TEST_F(SDManagerLocalTest, LocalFindServiceRqrdCfgIsNull)
{
    // Initialize variables
    const service_id_t temp_service = 0;

    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Execute test
    m_sdm.local_find_service(temp_service, instance_id_1, major, minor, true);

    // Assertion
    // Find Service is NOT started
    EXPECT_FALSE(m_start_find_service_invoked);
    // Tx Find Map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests local_find_service when service is NOT available
/// for specific instance but UDP is NOT established
///
/// Expected:
/// - Find Service is NOT started
/// - Tx Find Map is empty
///
TEST_F(SDManagerLocalTest, LocalFindServiceButUdpFailed)
{
    // Set config port to 0
    m_sdm.m_cfg_mgr.m_port = 0;

    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Execute test
    m_sdm.local_find_service(service_id, instance_id_1, major, minor, true);

    // Assertion
    // Find Service is NOT started
    EXPECT_FALSE(m_start_find_service_invoked);
    // Tx Find Map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests local_find_service when service is NOT available
/// for specific instance and UDP is established
///
/// Expected:
/// - Find Service is started
/// - Tx Find Map is NOT empty
///
TEST_F(SDManagerLocalTest, LocalFindService)
{
    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Execute test
    m_sdm.local_find_service(service_id, instance_id_1, major, minor, true);

    // Assertion
    // Find Service is started
    EXPECT_TRUE(m_start_find_service_invoked);
    // Tx Find Map is NOT empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests local_find_service when find_service flag is false
///
/// Expected:
/// - Find Service is NOT started
/// - Tx Find Map is NOT empty
///
TEST_F(SDManagerLocalTest, LocalFindServiceFalse)
{
    // Clear Rx Offer Map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Clear Tx Find Map
    m_sdm.m_map_handler.m_tx_find_map.clear();

    // Execute test
    m_sdm.local_find_service(service_id, instance_id_1, major, minor, false);

    // Assertion
    // Find Service is NOT started
    EXPECT_FALSE(m_start_find_service_invoked);
    // Tx Find Map is NOT empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests local_stop_find_service when service-instance
/// major-minor is not found in Tx Find Map
///
/// Expected:
/// - Tx Find Map is NOT Empty
/// - Find Service is NOT stopped
///
TEST_F(SDManagerLocalTest, LocalStopFindServiceNotInMap)
{
    // Execute test
    m_sdm.local_stop_find_service(service_id, instance_id_2, major, minor);

    // Assertion
    // Tx Find Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Find Service is NOT stopped
    EXPECT_FALSE(m_stop_find_service_invoked);
}

///
/// @brief Tests local_stop_find_service when service-instance
/// major-minor is found in Tx Find Map (Single Client)
///
/// Expected:
/// - Tx Find Map is Empty
/// - Find Service is stopped
///
TEST_F(SDManagerLocalTest, LocalStopFindServiceSingleClient)
{
    // Execute test
    m_sdm.local_stop_find_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Tx Find Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Find Service is stopped
    EXPECT_TRUE(m_stop_find_service_invoked);
}

///
/// @brief Tests local_stop_find_service when service-instance
/// major-minor is found in Tx Find Map (Multiple Client)
///
/// Expected:
/// - Tx Find Map is NOT Empty
/// - Find Service is NOT stopped
///
TEST_F(SDManagerLocalTest, LocalStopFindServiceMultipleClient)
{
    // Initialize another client
    const ara::core::String app_name2 = "app_name2";

    // Add another client in Tx Find
    m_sdm.m_map_handler.m_tx_find_map[find_key]->m_client_list.emplace_back(app_name2);

    // Execute test
    m_sdm.local_stop_find_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Tx Find Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // Find Service is NOT stopped
    EXPECT_FALSE(m_stop_find_service_invoked);
}

///
/// @brief Tests local_stop_find_service when service-instance
/// major-minor is found in Tx Find Map but client is not
/// found in map
///
/// Expected:
/// - Tx Find Map is NOT Empty
/// - Find Service is NOT stopped
///
TEST_F(SDManagerLocalTest, LocalStopFindServiceClientNotFound)
{

    // Initialize another client
    const ara::core::String wrong_name_app{"wrong_name"};
    
    // Execute test
    m_sdm.set_apl_name(wrong_name_app);

    m_sdm.local_stop_find_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Tx Find Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
    // // Find Service is NOT stopped
    EXPECT_FALSE(m_stop_find_service_invoked);
}

///
/// @brief Tests local_stop_offer_service when service-instance
/// and major is not found in Tx Offer Map
///
/// Expected:
/// - Rx Find Map is NOT Empty
/// - Tx Offer Map is NOT Empty
/// - Offer Service is NOT stopped
/// - Rx Subscribe Map is NOT Empty
///
TEST_F(SDManagerLocalTest, LocalStopOfferServiceNotInMap)
{
    // Execute test
    m_sdm.local_stop_offer_service(service_id, instance_id_2, major, minor);

    // Assertion
    // Rx Find Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_find_map.empty());
    // Tx Offer Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is NOT stopped
    EXPECT_FALSE(m_stop_offer_service_invoked);
    // Rx Subscribe Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests local_stop_offer_service when service-instance
/// and major is found in Tx Offer Map But Eventgroup List
/// is empty
///
/// Expected:
/// - Rx Find Map is Empty
/// - Tx Offer Map is Empty
/// - Offer Service is stopped
/// - Rx Subscribe Map is NOT Empty
///
TEST_F(SDManagerLocalTest, LocalStopOfferServiceInMapButEventgroupListIsEmpty)
{
    // Clear Eventgroup list from Tx Offer Map
    m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_eventgroup_list.clear();

    // Execute test
    m_sdm.local_stop_offer_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Rx Find Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_find_map.empty());
    // Tx Offer Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is stopped
    EXPECT_TRUE(m_stop_offer_service_invoked);
    // Rx Subscribe Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests local_stop_offer_service when service-instance
/// and major is found in Tx Offer Map But Rx Subscriber
/// is not found in map
///
/// Expected:
/// - Rx Find Map is Empty
/// - Tx Offer Map is Empty
/// - Offer Service is stopped
/// - Rx Subscribe Map is NOT Empty
///
TEST_F(SDManagerLocalTest, LocalStopOfferServiceInMapButSubscriberDoesNotExist)
{
    // Initialize a Different eventgroup
    eventgroup_id_t eventgroup_2{0x0002};
    // Clear Eventgroup List
    m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_eventgroup_list.clear();
    // Add a different eventgroup in list
    m_sdm.m_map_handler.m_tx_offer_map[offer_key].begin()->second->m_eventgroup_list.emplace_back(eventgroup_2);

    // Execute test
    m_sdm.local_stop_offer_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Rx Find Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_find_map.empty());
    // Tx Offer Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is stopped
    EXPECT_TRUE(m_stop_offer_service_invoked);
    // Rx Subscribe Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests local_stop_offer_service when service-instance
/// and major is found in Tx Offer Map
///
/// Expected:
/// - Rx Find Map is Empty
/// - Tx Offer Map is Empty
/// - Offer Service is stopped
/// - Rx Subscribe Map is Empty
///
TEST_F(SDManagerLocalTest, LocalStopOfferServiceInMap)
{
    // Execute test
    m_sdm.local_stop_offer_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Rx Find Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_find_map.empty());
    // Tx Offer Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is stopped
    EXPECT_TRUE(m_stop_offer_service_invoked);
    // Rx Subscribe Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_subscribe_map.empty());
}

///
/// @brief Tests local_offer_service when service-instance
/// and major is found in Tx Offer Map
///
/// Expected:
/// - Tx Offer Map is NOT Empty
/// - Offer Service is NOT started
///
TEST_F(SDManagerLocalTest, LocalOfferServiceAlreadyOffered)
{
    // Execute test
    m_sdm.local_offer_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Tx Offer Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is NOT started
    EXPECT_FALSE(m_start_offer_service_invoked);
}

///
/// @brief Tests local_offer_service when service-instance is not
/// found in config
///
/// Expected:
/// - Tx Offer Map is Empty
/// - Offer Service is NOT started
///
TEST_F(SDManagerLocalTest, LocalOfferServiceCfgIsNull)
{
    // Initialize Parameters
    const service_id_t temp_service = 0;

    // Clear Tx Offer Map
    m_sdm.m_map_handler.m_tx_offer_map.clear();

    // Execute test
    m_sdm.local_offer_service(temp_service, instance_id_1, major, minor);

    // Assertion
    // Tx Offer Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is NOT started
    EXPECT_FALSE(m_start_offer_service_invoked);
}

///
/// @brief Tests local_offer_service when service-instance is
/// found in config but UDP connection is NOT established
///
/// Expected:
/// - Tx Offer Map is Empty
/// - Offer Service is NOT started
///
TEST_F(SDManagerLocalTest, LocalOfferServiceCfgIsNotNullButUdpIsClosed)
{
    // Set config port to 0
    m_sdm.m_cfg_mgr.m_port = 0;

    // Clear Tx Offer Map
    m_sdm.m_map_handler.m_tx_offer_map.clear();

    // Execute test
    m_sdm.local_offer_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Tx Offer Map is Empty
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is NOT started
    EXPECT_FALSE(m_start_offer_service_invoked);
}

///
/// @brief Tests local_offer_service when service-instance is
/// found in config and UDP connection is established
///
/// Expected:
/// - Tx Offer Map is NOT Empty
/// - Offer Service is started
///
TEST_F(SDManagerLocalTest, LocalOfferService)
{
    // Clear Tx Offer Map
    m_sdm.m_map_handler.m_tx_offer_map.clear();

    // Execute test
    m_sdm.local_offer_service(service_id, instance_id_1, major, minor);

    // Assertion
    // Tx Offer Map is NOT Empty
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_offer_map.empty());
    // Offer Service is started
    EXPECT_TRUE(m_start_offer_service_invoked);
}

///
/// @brief Tests local_offer_service when service-instance is
/// found in config and UDP connection is established with link down
///
/// Expected:
/// - Offer Service is trying to send offer_service with flag true
///
TEST_F(SDManagerLocalTest, LocalOfferServicelinkdown)
{
    // Clear Tx Offer Map
    m_sdm.m_map_handler.m_tx_offer_map.clear();
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;
    m_sdm.on_udp_link_state_change(service_instance_pair, link_state);

    // Execute test and Assertion
    m_sdm.local_offer_service(service_id, instance_id_1, major, minor);
    // Offer Service is not started
    EXPECT_FALSE(m_start_offer_service_invoked);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is empty
///
/// Expected:
/// - subscribe info was inserted in the map
/// - m_subscribe_ttl_started is true
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeMapIsEmpty)
{
    // Clear tx_subscribe_map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_subscribe_ttl_started);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty but
///        no local_subscriber exists
///
/// Expected:
/// - subscribe info was deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id_1
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeMapIsNotEmptyNoLocalSubscriber)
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

    // Clear rx offer map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Set local_subscriber to nullptr
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber = nullptr;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id_1, actual_instance_id);
    EXPECT_EQ(eventgroup, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty and
///        local_subscriber state is PENDING
///
/// Expected:
/// - subscribe info was deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id_1
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsPending)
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

    // Make udp_handler::send_message return false
    m_sdm.m_udp_handler->m_is_sent = false;

    // Set state to PENDING
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::PENDING;

    // // Insert element into m_rx_offer_map
    // m_sdm.m_map_handler.m_rx_offer_map[offer_key]->m_eidc_flag = true;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id_1, actual_instance_id);
    EXPECT_EQ(eventgroup, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty and
///        local_subscriber state is PENDING but rx_offer_map is empty
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsPendingRxOfferMapIsEmpty)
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

    // Clear rx_offer_map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Set state to PENDING
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::PENDING;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty and
///        local_subscriber state is SUBSCRIBED
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id_1
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup
/// - is_subscribed is true
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is true
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsSubscribed)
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

    // Set state to SUBSCRIBED
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::SUBSCRIBED;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id_1, actual_instance_id);
    EXPECT_EQ(eventgroup, actual_eventgroup_id);
    EXPECT_TRUE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_TRUE(is_send_failed);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty and
///        local_subscriber state is SUBSCRIBED but callback is not registered
///
/// Expected:
/// - no exception is thrown when executing local_subscribe
/// - subscribe info was not deleted from the map
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsSubscribedCallbackNotRegistered)
{
    // Set state to SUBSCRIBED
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::SUBSCRIBED;

    // Execute test
    EXPECT_NO_THROW(m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint));

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty and
///        local_subscriber state is UNSUBSCRIBED
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsUnSubscribed)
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

    // Set state to UNSUBSCRIBED
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::UNSUBSCRIBED;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty but app name is
///        in list and local_subscriber state is SUBSCRIBED
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsSubscribedAppInList)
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

    // Set state to SUBSCRIBE and make add_app_name_in_list return true
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_app_name_in_list        = true;
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::SUBSCRIBED;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests local_subscribe when tx_subscribe_map is not empty but app name is
///        in list and local_subscriber state is UNSUBSCRIBED
///
/// Expected:
/// - subscribe info was deleted from the map
/// - callback_invoked is true
/// - actual_service_id is equal to service_id
/// - actual_instance_id is equal to instance_id_1
/// - actual_major is equal to major
/// - actual_eventgroup_id is equal to eventgroup
/// - is_subscribed is false
/// - has_expired is false
/// - recv_options is empty
/// - is_reboot_detected is false
/// - is_send_failed is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeLocalSubscriberStateIsUnsubscribedAppNotInList)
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

    // Clear rx offer map
    m_sdm.m_map_handler.m_rx_offer_map.clear();

    // Set state to unsubscribe and make add_app_name_in_list return true
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_app_name_in_list        = true;
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::UNSUBSCRIBED;

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(service_id, actual_service_id);
    EXPECT_EQ(instance_id_1, actual_instance_id);
    EXPECT_EQ(eventgroup, actual_eventgroup_id);
    EXPECT_FALSE(is_subscribed);
    EXPECT_FALSE(has_expired);
    EXPECT_TRUE(recv_options.empty());
    EXPECT_FALSE(is_reboot_detected);
    EXPECT_FALSE(is_send_failed);
}

///
/// @brief Tests local_subscribe when there are no required eventgroup
///
/// Expected:
/// - subscribe info was not deleted from the map
/// - callback_invoked is false
///
TEST_F(SDManagerLocalTest, LocalSubscribeTxSubscribeRequiredEventGroupIsNull)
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

    // Set required eventgroup to null
    m_sdm.m_cfg_mgr.m_required_eventgroup.reset();

    // Execute test
    m_sdm.local_subscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint);

    // Assertion
    EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map.empty());
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests local_unsubscribe() when tx instance in map is not found resulting an invalid pointer
///
/// Expected:
/// - Function does not throw an exception
/// - Tx instance in map is not deleted
///
TEST_F(SDManagerLocalTest, LocalUnsubNullChecking)
{
    // Execute test
    {
        // Specify invalid service id to result invalid pointer from rx offer map
        const service_id_t invalid_service_id{0x0064};
        EXPECT_NO_THROW(
            m_sdm.local_unsubscribe(invalid_service_id, instance_id_1, major, eventgroup, m_src_endpoint));
        EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key),
                  m_sdm.m_map_handler.m_tx_subscribe_map.end());
    }

    {
        // Specify invalid eventgroup id to result invalid pointer from tx subs map
        const eventgroup_id_t invalid_eventgroup{0x0002};
        EXPECT_NO_THROW(
            m_sdm.local_unsubscribe(service_id, instance_id_1, major, invalid_eventgroup, m_src_endpoint));
        EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key),
                  m_sdm.m_map_handler.m_tx_subscribe_map.end());
    }

    {
        // Specify uninitialized local subs pointer
        m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber = nullptr;
        EXPECT_NO_THROW(m_sdm.local_unsubscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint));
        EXPECT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key),
                  m_sdm.m_map_handler.m_tx_subscribe_map.end());
    }
}

///
/// @brief Tests local_unsubscribe() when specified and existing app name does not matched
///
/// Expected:
/// - Function does not throw an exception
/// - Tx instance in map is not deleted
/// - Unmatched app name is not deleted
///
TEST_F(SDManagerLocalTest, LocalUnsubAppNameNotExist)
{
    const ara::core::String test_name{"test_app"};

    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.emplace_back(app_name);

    m_sdm.set_apl_name(test_name);

    // Execute test
    EXPECT_NO_THROW(m_sdm.local_unsubscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint));
    ASSERT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.empty());
}

///
/// @brief Tests local_unsubscribe() when multiple app name exist in tx instance
///
/// Expected:
/// - Function does not throw an exception
/// - Tx instance in map is not deleted
/// - Matched app name is deleted
///     - Unmatched app name is retained
///
TEST_F(SDManagerLocalTest, LocalUnsubMultipleAppNameExist)
{
    const ara::core::String test_name{"test_app"};
    const size_t expected_list_size{1};

    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.emplace_back(app_name);
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.emplace_back(test_name);

    m_sdm.set_apl_name(test_name);
    
    // Execute test
    EXPECT_NO_THROW(m_sdm.local_unsubscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint));
    ASSERT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.empty());
    EXPECT_EQ(expected_list_size,
              m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.size());
}

///
/// @brief Tests local_unsubscribe() when retry is running and tx instance in map has multiple endpoints
///
/// Expected:
/// - Function does not throw an exception
/// - Tx instance in map is not deleted
/// - Retry thread is stopped:
///     - is_retry_subscribe_running = false
///     - is_retry_subscribe_running = true
/// - State is set to unsubscribe
/// - Matched endpoint is deleted
///     - Unmatched endpoint is retained
///
TEST_F(SDManagerLocalTest, LocalUnsubRetryIsRunningMultipleEndpointExist)
{
    const size_t expected_list_size{1};
    source_endpoint_s src_endpoint_2;
    src_endpoint_2.ip_addr  = "225.225.254.245";
    src_endpoint_2.tcp_port = 0xDEAD;
    src_endpoint_2.udp_port = 0xBEEF;

    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_client_endpoint_count = 1;

    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[m_src_endpoint]
        = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[src_endpoint_2]
        = std::make_shared<local_subscriber_s>();

    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.emplace_back(app_name);
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state = e_subscriber_state::SUBSCRIBED;
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->is_retry_subscribe_running = true;
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->stop_flag                  = false;

    // Execute test
    EXPECT_NO_THROW(m_sdm.local_unsubscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint));
    ASSERT_NE(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->is_retry_subscribe_running);
    EXPECT_EQ(e_subscriber_state::UNSUBSCRIBED,
              m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->state);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->stop_flag);
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map.empty());
    EXPECT_EQ(expected_list_size, m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map.size());

    // Cleanup for pointers before clearing/deleting instance in map
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[m_src_endpoint].reset();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[src_endpoint_2].reset();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber.reset();

    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[m_src_endpoint] = nullptr;
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[src_endpoint_2] = nullptr;
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber                    = nullptr;
}

///
/// @brief Tests local_unsubscribe() when service instance unsubscribed is valid instance from map
///
/// Expected:
/// - Function does not throw an exception
/// - Tx instance in map is deleted
///
TEST_F(SDManagerLocalTest, LocalUnsubDeleteSubInstanceFromMap)
{
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_endpoint_client_map[m_src_endpoint]
        = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->client_name_list.emplace_back(app_name);
    m_sdm.m_map_handler.m_tx_subscribe_map[subscribe_key]->m_local_subscriber->is_retry_subscribe_running = false;

    // Execute test
    EXPECT_NO_THROW(m_sdm.local_unsubscribe(service_id, instance_id_1, major, eventgroup, m_src_endpoint));
    EXPECT_EQ(m_sdm.m_map_handler.m_tx_subscribe_map.find(subscribe_key), m_sdm.m_map_handler.m_tx_subscribe_map.end());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
