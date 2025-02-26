
#include "sd_validator.h"

#include "gtest/gtest.h"

#define private public
#include "service_discovery_manager.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
bool m_get_protocol_invoked;
extern bool m_stop_find_service_invoked;
extern bool m_stop_offer_ttl_timer_invoked;
extern bool m_is_msg_valid;

bool sd_validator::m_valid_find_service;
bool sd_validator::m_valid_offer_service;
bool sd_validator::m_valid_subscribe;
bool sd_validator::m_valid_sub_ack_nack;
bool sd_message_factory::create_subscribe_eo_invoked;
bool sd_message_factory::create_suback_eo_invoked;
bool sd_message_factory::create_subnack_eo_invoked;
ara::core::Vector<entry_ptr_t> message_sd_impl::m_entries;
// ara::core::Vector<uint8_t> message_sd_impl::resized_vec;
ara::core::Vector<option_ptr_t> message_sd_impl::m_options;
// bool message_sd_impl::m_reboot_flag;
bool m_response_timer_invoked;
bool m_is_multicast;

namespace testing
{
class SDManagerRemoteTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        m_is_msg_valid                                  = true;
        m_get_protocol_invoked                          = false;
        m_stop_find_service_invoked                     = false;
        m_response_timer_invoked                        = false;
        m_is_multicast                                  = false;
        // message_sd_impl::m_reboot_flag                  = false;
        m_handler.is_add_rx_find_invoked                = false;
        m_handler.is_add_rx_offer_invoked               = false;
        m_handler.is_add_rx_sub_invoked                 = false;
        m_handler.is_del_tx_find_invoked                = false;
        m_handler.is_del_rx_find_invoked                = false;
        m_handler.is_del_rx_offer_invoked               = false;
        m_handler.is_del_rx_sub_invoked                 = false;
        m_handler.is_get_tx_offer_invoked               = false;
        m_handler.is_update_rx_rb_invoked               = false;
        m_handler.get_tx_offer_list                     = false;
        sd_message_factory::create_subscribe_eo_invoked = false;
        sd_message_factory::create_suback_eo_invoked    = false;
        sd_message_factory::create_subnack_eo_invoked   = false;
        sd_map_handler::is_del_tx_subs_invoked          = false;
        rx_subscribe::return_non_zero                   = false;
        m_config_manager.m_tcp_port                     = 0;
        m_config_manager.m_udp_port                     = 0;
        m_sdm.m_lg_offer_ttl_expiry_cbk                 = nullptr;
        m_sdm.m_lg_availability_cbk                     = nullptr;
        m_sdm.m_lg_client_subscribe_cbk                 = nullptr;
        m_sdm.m_lg_server_subscribe_cbk                 = nullptr;
        m_sdm.m_lg_request_tcp_state_cbk                = nullptr;
    }

    virtual void TearDown() override
    {
        message_sd_impl::m_entries.clear();
        message_sd_impl::m_options.clear();
        // message_sd_impl::resized_vec.clear();
        m_sdm.m_map_handler.m_tx_find_map.clear();
        m_sdm.m_map_handler.m_rx_find_map.clear();
        m_sdm.m_map_handler.m_rx_offer_map.clear();
        m_sdm.m_map_handler.m_tx_offer_map.clear();
        m_sdm.m_map_handler.m_tx_subscribe_map.clear();
        m_sdm.m_map_handler.m_rx_subscribe_map.clear();
        m_sdm.m_map_handler.m_rx_subscribe_counter_map.clear();
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();
    sd_map_handler& m_handler        = sd_map_handler::get();
    config_manager& m_config_manager = config_manager::get_instance();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};
    const eventgroup_id_t eventgroup_id{0x0001};
    const ip_endpoint_t src{"192.168.1.10", 6001};
};

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when received_msg_vec is empty
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgEmptyMsgVector)
{
    // Set test parameters
    ip_endpoint_t src = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when received_msg_vec has invalid length
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgMsgVectorInvalidLength)
{
    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    m_is_msg_valid = false;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when received_msg_vec is valid and is resized
///
/// Expected:
/// - function does not throw an exception
/// - msg_vec is resized correctly
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgMsgVectorValidLengthResize)
{
    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01,      // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c,      // Length
        0x00, 0x04, 0x00, 0x05,      // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00,      // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b, 0x0c // Payload
    };
    ara::core::Vector<uint8_t> expected_msg = {0x00, 0x64, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0c, 0x00, 0x04,
                                               0x00, 0x05, 0x06, 0x07, 0x00, 0x00, 0x09, 0x10, 0x0a, 0x0b};
    std::shared_ptr<entry_impl> entry       = std::make_shared<service_entry_impl>();
    entry->m_type                           = entry_type::FIND_SERVICE;
    message_sd_impl::m_entries.emplace_back(entry);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    // EXPECT_EQ(expected_msg, message_sd_impl::resized_vec);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when reboot is detected and suback entry is received
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::update_rx_reboot is invoked
/// - m_lg_availability_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgMsgVectorValidLengthRebootDetectedSubAckEntry)
{
    // Set Assertion Variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    // message_sd_impl::m_reboot_flag    = true;
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    entry->m_type                     = entry_type::SUBS_EVENT_GRP_ACK;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add rx offer service
    std::shared_ptr<rx_offer_service> rx_offer_ptr = std::make_shared<rx_offer_service>();
    rx_offer_ptr->set_server_endpoint(src);
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer_ptr);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(m_handler.is_update_rx_rb_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when reboot is detected and offer entry is received
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::update_rx_reboot is invoked
/// - m_lg_availability_cbk is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgMsgVectorValidLengthRebootDetectedOfferEntry)
{
    // Set Assertion Variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    // message_sd_impl::m_reboot_flag    = true;
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    entry->m_type                     = entry_type::OFFER_SERVICE;
    entry->m_service_id               = service_id;
    entry->m_instance_id              = instance_id;
    entry->m_major_ver                = major_ver;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add rx offer service
    std::shared_ptr<rx_offer_service> rx_offer_ptr = std::make_shared<rx_offer_service>();
    rx_offer_ptr->set_server_endpoint(src);
    rx_offer_ptr->m_service_id    = service_id;
    rx_offer_ptr->m_instance_id   = instance_id;
    rx_offer_ptr->m_major_version = major_ver;
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer_ptr);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(m_handler.is_update_rx_rb_invoked);
    EXPECT_FALSE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when find_service is valid
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::add_rx_find_service is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidFindService)
{
    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_find_service = true;
    std::shared_ptr<entry_impl> entry  = std::make_shared<service_entry_impl>();
    entry->m_service_id                = service_id;
    entry->m_instance_id               = instance_id;
    entry->m_major_ver                 = major_ver;
    entry->m_type                      = entry_type::FIND_SERVICE;
    entry->m_first_option_run          = 0;
    entry->m_num_first_option          = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(m_handler.is_add_rx_find_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when find_service is invalid
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::add_rx_find_service is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgInvalidFindService)
{
    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_find_service = false;
    std::shared_ptr<entry_impl> entry  = std::make_shared<service_entry_impl>();
    entry->m_service_id                = service_id;
    entry->m_instance_id               = instance_id;
    entry->m_major_ver                 = major_ver;
    entry->m_type                      = entry_type::FIND_SERVICE;
    entry->m_first_option_run          = 0;
    entry->m_num_first_option          = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_FALSE(m_handler.is_add_rx_find_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when offer_service is valid and ttl is equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::del_rx_offer_service is invoked
/// - m_lg_availability_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidOfferServiceZeroTtl)
{
    // Set Assertion Variables
    bool availability_is_invoked{false};

    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_offer_service = true;
    std::shared_ptr<entry_impl> entry   = std::make_shared<service_entry_impl>();
    entry->m_service_id                 = service_id;
    entry->m_instance_id                = instance_id;
    entry->m_major_ver                  = major_ver;
    entry->m_type                       = entry_type::OFFER_SERVICE;
    entry->m_ttl                        = 0;
    entry->m_first_option_run           = 0;
    entry->m_num_first_option           = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add rx offer service
    std::shared_ptr<rx_offer_service> rx_offer_ptr = std::make_shared<rx_offer_service>();
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer_ptr);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(m_handler.is_del_rx_offer_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when offer_service is valid and ttl is not equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::add_rx_offer_service is invoked
/// - m_lg_availability_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidOfferServiceNonZeroTtl)
{
    // Set Assertion Variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_offer_service = true;
    m_config_manager.m_tcp_port         = 0x1770;
    std::shared_ptr<entry_impl> entry   = std::make_shared<service_entry_impl>();
    entry->m_service_id                 = service_id;
    entry->m_instance_id                = instance_id;
    entry->m_major_ver                  = major_ver;
    entry->m_type                       = entry_type::OFFER_SERVICE;
    entry->m_ttl                        = 1;
    entry->m_first_option_run           = 0;
    entry->m_num_first_option           = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(m_handler.is_add_rx_offer_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when offer_service is invalid
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgInvalidOfferService)
{
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_offer_service = false;
    std::shared_ptr<entry_impl> entry   = std::make_shared<service_entry_impl>();
    entry->m_type                       = entry_type::OFFER_SERVICE;
    entry->m_ttl                        = 1;
    entry->m_first_option_run           = 0;
    entry->m_num_first_option           = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe is invalid and ttl is equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_server_subscribe_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidSubscribeZeroTtl)
{
    // Set Assertion Variables
    bool server_sub_invoked{false};

    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_subscribe              = true;
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_type                                = entry_type::SUBS_EVENT_GRP;
    entry->m_ttl                                 = 0;
    entry->m_first_option_run                    = 0;
    entry->m_num_first_option                    = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);

    // Set callback function: on availability status change
    m_sdm.set_server_subscribe_cbk([&server_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { server_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(server_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe is valid and ttl is not equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::add_rx_subscribe is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidSubscribeNonZeroTtl)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list = {0x1};

    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_subscribe              = true;
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_type                                = entry_type::SUBS_EVENT_GRP;
    entry->m_ttl                                 = 1;
    entry->m_first_option_run                    = 0;
    entry->m_num_first_option                    = 1;
    message_sd_impl::m_entries.emplace_back(entry);
    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    option->m_type                         = option_type::IPv4_ENDPOINT;
    option->m_protocol                     = protocol_type::TCP;
    option->m_port                         = 1;
    message_sd_impl::m_options.emplace_back(option);

    // Set config values
    m_config_manager.m_tcp_port = 0x1770;

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(m_handler.is_add_rx_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe is invalid and ttl is not equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - sd_message_factory::create_subscribe_event_nack_entry_and_options is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgInvalidSubscribeNonZeroTtl)
{
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_subscribe   = false;
    std::shared_ptr<entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_type                     = entry_type::SUBS_EVENT_GRP;
    entry->m_ttl                      = 1;
    entry->m_first_option_run         = 0;
    entry->m_num_first_option         = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_TRUE(sd_message_factory::create_subnack_eo_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe is invalid and ttl is equal to zero
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgInvalidSubscribeZeroTtl)
{
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_subscribe   = false;
    std::shared_ptr<entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_type                     = entry_type::SUBS_EVENT_GRP;
    entry->m_ttl                      = 0;
    entry->m_first_option_run         = 0;
    entry->m_num_first_option         = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_FALSE(sd_message_factory::create_subnack_eo_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe_ack_nack is valid and ttl is equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - tx subscribe state is e_subscriber_state::UNSUBSCRIBED
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidSubAckNackZeroTtl)
{
    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_sub_ack_nack           = true;
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_type                                = entry_type::SUBS_EVENT_GRP_ACK;
    entry->m_ttl                                 = 0;
    entry->m_first_option_run                    = 0;
    entry->m_num_first_option                    = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add tx to subscriber list
    std::shared_ptr<tx_subscribe> subscribe_list = std::make_shared<tx_subscribe>();
    subscribe_list->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, subscribe_list);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_EQ(subscribe_list->m_client_endpoint->state, e_subscriber_state::UNSUBSCRIBED);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe_ack_nack is valid and ttl is not equal to zero
///
/// Expected:
/// - function does not throw an exception
/// - tx subscribe state is e_subscriber_state::SUBSCRIBED
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgValidSubAckNackNonZeroTtl)
{
    // Set test parameters
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_sub_ack_nack           = true;
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_type                                = entry_type::SUBS_EVENT_GRP_ACK;
    entry->m_ttl                                 = 1;
    entry->m_first_option_run                    = 0;
    entry->m_num_first_option                    = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Add tx to subscriber list
    std::shared_ptr<tx_subscribe> subscribe_list = std::make_shared<tx_subscribe>();
    subscribe_list->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, subscribe_list);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));

    EXPECT_EQ(subscribe_list->m_client_endpoint->state, e_subscriber_state::SUBSCRIBED);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when subscribe_ack_nack is invalid
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgInvalidSubAckNack)
{
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_sub_ack_nack = false;
    std::shared_ptr<entry_impl> entry  = std::make_shared<eventgroup_entry_impl>();
    entry->m_type                      = entry_type::SUBS_EVENT_GRP_ACK;
    entry->m_ttl                       = 1;
    entry->m_first_option_run          = 0;
    entry->m_num_first_option          = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_sd_message
///        when entry type is invalid
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSdMsgInvalidEntryType)
{
    ip_endpoint_t src                  = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                  = std::make_pair("192.168.1.20", 6002);
    ara::core::Vector<uint8_t> msg_vec = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    sd_validator::m_valid_sub_ack_nack = false;
    std::shared_ptr<entry_impl> entry  = std::make_shared<eventgroup_entry_impl>();
    entry->m_type                      = (entry_type)0x2;
    entry->m_ttl                       = 1;
    entry->m_first_option_run          = 0;
    entry->m_num_first_option          = 1;
    message_sd_impl::m_entries.emplace_back(entry);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_sd_message(src, dst, std::move(msg_vec)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        when maps are empty but offer entry is empty
///
/// Expected:
/// - function does not throw an exception
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceEntryIsEmpty)
{
    // Set Assertion Variables
    bool availability_is_invoked{false};

    // Set Test Parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                 = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<entry_impl> entry = std::make_shared<service_entry_impl>();
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected));

    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        when tx find is set, rx offer is set and subscriptions are empty
///        but required callbacks are NOT set
///
/// Expected:
/// - function does not throw an exception
/// - tx find is stopped
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceCallbackNotSet)
{
    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Add tx find service
    std::shared_ptr<tx_find_service> find_service = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, find_service);

    // Add rx offer service
    std::shared_ptr<rx_offer_service> offer_service = std::make_shared<rx_offer_service>();
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, offer_service);

    // Clear Tx Subscribe map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected));

    EXPECT_TRUE(m_stop_find_service_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        when tx find is set, rx offer is nullptr, subscriptions are empty
///        and required callbacks are set
///
/// Expected:
/// - tx find is stopped
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceCallbackIsSet)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Add tx find service
    std::shared_ptr<tx_find_service> find_service = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, find_service);

    // Clear Tx Subscribe map
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_TRUE(m_stop_find_service_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        where tx find is set, rx offer is nullptr,
///        subscriptions are not empty (multicast offer),
///        and response_delay is not zero
///
/// Expected:
/// - tx find is stopped
/// - request response timer is started
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceMulticast)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Set dst_endpoint is valid multicast
    m_is_multicast = true;

    // Add tx find service
    std::shared_ptr<tx_find_service> find_service = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, find_service);

    // Add tx to subscriber list
    std::shared_ptr<tx_subscribe> subscribe_list = std::make_shared<tx_subscribe>();
    subscribe_list->m_req_min_delay.value        = 1;
    subscribe_list->m_req_max_delay.value        = 5;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, subscribe_list);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_TRUE(m_stop_find_service_invoked);
    EXPECT_TRUE(m_response_timer_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        when tx find is Null
///
/// Expected:
/// - m_tx_find_map is NOT empty
TEST_F(SDManagerRemoteTest, RemoteOfferServiceTxFindMapIsNull)
{
    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);
    EXPECT_FALSE(m_sdm.m_map_handler.m_tx_find_map.empty());
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        where tx find is nullptr, rx offer is nullptr,
///        and subscriptions are empty (multicast offer)
///
/// Expected:
/// - request response delay is not started
/// - subscribe message is NOT created
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceMulticastButNoSubscriber)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Set dst_endpoint is valid multicast
    m_is_multicast = true;

    // Clear Subscribers
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_FALSE(m_response_timer_invoked);
    EXPECT_FALSE(sd_message_factory::create_subscribe_eo_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        where tx find is nullptr, rx offer is nullptr,
///        subscriptions are NOT empty (multicast offer),
///        but delay is zero
///
/// Expected:
/// - request response delay is not started
/// - subscribe message is created
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceMulticastButDelayIsZero)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Set dst_endpoint is valid multicast
    m_is_multicast = true;

    // Add tx to subscriber list
    std::shared_ptr<tx_subscribe> subscribe_list         = std::make_shared<tx_subscribe>();
    std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();
    local_subscriber->state                              = e_subscriber_state::UNSUBSCRIBED;
    subscribe_list->m_req_min_delay.value                = 0;
    subscribe_list->m_req_max_delay.value                = 0;
    subscribe_list->m_client_endpoint_list.emplace_back(local_subscriber);
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, subscribe_list);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_FALSE(m_response_timer_invoked);
    EXPECT_TRUE(sd_message_factory::create_subscribe_eo_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        where tx find is nullptr, rx offer is nullptr,
///        subscriptions are NOT empty (unicast offer)
///        and delay is NOT zero
///
/// Expected:
/// - request response delay is not started
/// - subscribe message is created
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceUnicast)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("192.168.1.11", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Add tx to subscriber list
    std::shared_ptr<tx_subscribe> subscribe_list         = std::make_shared<tx_subscribe>();
    std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();
    local_subscriber->state                              = e_subscriber_state::UNSUBSCRIBED;
    subscribe_list->m_req_min_delay.value                = 1;
    subscribe_list->m_req_max_delay.value                = 5;
    subscribe_list->m_client_endpoint_list.emplace_back(local_subscriber);
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, subscribe_list);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_FALSE(m_response_timer_invoked);
    EXPECT_TRUE(sd_message_factory::create_subscribe_eo_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        where tx find is nullptr, rx offer is nullptr,
///        subscriptions are NOT empty (unicast offer)
///        and delay is zero
///
/// Expected:
/// - request response delay is not started
/// - subscribe message is created
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceUnicastAndDelayIsZero)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("192.168.1.11", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Add tx to subscriber list
    std::shared_ptr<tx_subscribe> subscribe_list         = std::make_shared<tx_subscribe>();
    std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();
    local_subscriber->state                              = e_subscriber_state::UNSUBSCRIBED;
    subscribe_list->m_req_min_delay.value                = 0;
    subscribe_list->m_req_max_delay.value                = 0;
    subscribe_list->m_client_endpoint_list.emplace_back(local_subscriber);
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, subscribe_list);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_FALSE(m_response_timer_invoked);
    EXPECT_TRUE(sd_message_factory::create_subscribe_eo_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        where tx find is nullptr, rx offer is nullptr,
///        but subscriptions are empty (unicast offer)
///
/// Expected:
/// - request response delay is not started
/// - subscribe message is NOT created
/// - availability cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceUnicastNoSubscriber)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                         = std::make_pair("192.168.1.11", 5094);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Clear Subscribers
    m_sdm.m_map_handler.m_tx_subscribe_map.clear();

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected);

    EXPECT_FALSE(m_response_timer_invoked);
    EXPECT_FALSE(sd_message_factory::create_subscribe_eo_invoked);
    EXPECT_TRUE(availability_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_offer_service
///        when dynamic_pointer_cast fails for offer entry
///
/// Expected:
/// - function does not throw an exception
/// - m_stop_find_service_invoked is false
///
TEST_F(SDManagerRemoteTest, RemoteOfferServiceDynamicPointerCastFails)
{
    // Set Assertion Variables
    bool availability_is_invoked{false};

    // Set Test Parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                 = std::make_pair("255.255.255.254", 5094);
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);
    bool reboot_detected{false};

    // Add tx find service
    std::shared_ptr<tx_find_service> find_service = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, find_service);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_offer_service(src, dst, std::move(entry), std::move(options), reboot_detected));

    EXPECT_FALSE(m_stop_find_service_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_stop_offer_service
///        when tx find is null and rx offer is null
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::del_rx_offer_service is not invoked
/// - sd_map_handler::del_tx_find_service is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteStopOfferServiceNullTxFindRxOffer)
{
    // Set test parameters
    std::shared_ptr<entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id               = service_id;
    entry->m_instance_id              = instance_id;
    entry->m_major_ver                = major_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_stop_offer_service(std::move(entry), std::move(options)));

    EXPECT_FALSE(m_handler.is_del_rx_offer_invoked);
    EXPECT_FALSE(m_handler.is_del_tx_find_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_stop_offer_service
///        when tx find is set, rx offer is set, and m_lg_availability_cbk is not set
///
/// Expected:
/// - function does not throw an exception
/// - m_tx_find_map and m_rx_offer_map is empty
/// - m_stop_find_service_invoked is true
/// - m_stop_offer_ttl_timer_invoked is true
///
TEST_F(SDManagerRemoteTest, RemoteStopOfferServiceTxFindRxOfferCbkNotSet)
{
    // Set test parameters
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    option->m_type                      = option_type::IPv4_ENDPOINT;
    options.emplace_back(option);

    // Add tx find service
    std::shared_ptr<tx_find_service> tx_find_ptr = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find_ptr);

    // Add rx offer service
    std::shared_ptr<rx_offer_service> rx_offer_ptr = std::make_shared<rx_offer_service>();
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_stop_offer_service(std::move(entry), std::move(options)));

    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    EXPECT_TRUE(m_stop_find_service_invoked);
    EXPECT_TRUE(m_stop_offer_ttl_timer_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_stop_offer_service
///        when tx find is set, rx offer is set, and m_lg_availability_cbk is set
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_availability_cbk is invoked
/// - m_tx_find_map and m_rx_offer_map is empty
/// - m_stop_find_service_invoked is true
/// - m_stop_offer_ttl_timer_invoked is true
///
TEST_F(SDManagerRemoteTest, RemoteStopOfferServiceTxFindRxOfferSetCbk)
{
    // Set assertion variables
    bool availability_is_invoked{false};

    // Set test parameters
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Add tx find service
    std::shared_ptr<tx_find_service> tx_find_ptr = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find_ptr);

    // Add rx offer service
    std::shared_ptr<rx_offer_service> rx_offer_ptr = std::make_shared<rx_offer_service>();
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer_ptr);

    // Set callback function: on availability status change
    m_sdm.set_availability_cbk([&availability_is_invoked](service_id_t,
                                                          instance_id_t,
                                                          major_version_t,
                                                          minor_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&) { availability_is_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_stop_offer_service(std::move(entry), std::move(options)));

    EXPECT_TRUE(availability_is_invoked);
    EXPECT_TRUE(m_sdm.m_map_handler.m_tx_find_map.empty());
    EXPECT_TRUE(m_sdm.m_map_handler.m_rx_offer_map.empty());
    EXPECT_TRUE(m_stop_find_service_invoked);
    EXPECT_TRUE(m_stop_offer_ttl_timer_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_stop_offer_service
///        when dynamic_pointer_cast fails for entry
///
/// Expected:
/// - function does not throw an exception
/// - m_stop_find_service_invoked is false
///
TEST_F(SDManagerRemoteTest, RemoteStopOfferServiceDynamicPointerCastFails)
{
    // Set test parameters
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Add tx find service
    std::shared_ptr<tx_find_service> tx_find_ptr = std::make_shared<tx_find_service>();
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_stop_offer_service(std::move(entry), std::move(options)));

    EXPECT_FALSE(m_stop_find_service_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_find_service
///        when rx find is null and tx offer is null
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::get_active_tx_offer_service_list is invoked
///
TEST_F(SDManagerRemoteTest, RemoteFindServiceNullTxFindRxOffer)
{
    // Set Test Parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    std::shared_ptr<entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id               = service_id;
    entry->m_instance_id              = instance_id;
    entry->m_major_ver                = major_ver;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_find_service(src, std::move(entry)));

    EXPECT_TRUE(m_handler.get_tx_offer_list);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_find_service
///        when rx find is set, tx offer is null, and response delay is zero
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::add_rx_find_service is invoked
/// - sd_map_handler::del_rx_find_service is invoked
///
TEST_F(SDManagerRemoteTest, RemoteFindServiceTxFindRxOfferCbkNotSet)
{
    config_param_s<delay_t> delay_min, delay_max;
    delay_min.value = 0;
    delay_max.value = 0;

    // Set test parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    std::shared_ptr<entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id               = service_id;
    entry->m_instance_id              = instance_id;
    entry->m_major_ver                = major_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_resp_delay_min(delay_min);
    tx_offer_ptr->set_resp_delay_max(delay_max);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_find_service(src, std::move(entry)));

    EXPECT_TRUE(m_handler.is_add_rx_find_invoked);
    EXPECT_TRUE(m_handler.is_del_rx_find_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_find_service
///        when rx find is set, tx offer is set, and response delay is not zero
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handker::add_rx_find_service is invoked
/// - response cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteFindServiceTxFindRxOfferSetCbk)
{
    config_param_s<delay_t> delay_min, delay_max;
    delay_min.value = 1;
    delay_max.value = 5;

    // Set assertion variables
    bool response_is_invoked{false};

    // Set test parameters
    ip_endpoint_t src                         = std::make_pair("192.168.1.10", 6001);
    std::shared_ptr<service_entry_impl> entry = std::make_shared<service_entry_impl>();
    entry->m_service_id                       = service_id;
    entry->m_instance_id                      = instance_id;
    entry->m_major_ver                        = major_ver;
    entry->m_minor_ver                        = minor_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Add rx find service
    std::shared_ptr<rx_find_service> rx_find_ptr = std::make_shared<rx_find_service>();
    rx_find_ptr->set_response_timer_stub_cbk(
        [&response_is_invoked](delay_t, ip_endpoint_t) { response_is_invoked = true; });
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find_ptr);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_resp_delay_min(delay_min);
    tx_offer_ptr->set_resp_delay_max(delay_max);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_find_service(src, std::move(entry)));

    EXPECT_TRUE(m_handler.is_add_rx_find_invoked);
    EXPECT_TRUE(response_is_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_find_service
///        when dynamic_pointer_cast fails for entry
///
/// Expected:
/// - function does not throw an exception
/// - get_tx_offer_list is false
///
TEST_F(SDManagerRemoteTest, RemoteFindServiceDynamicPointerCastFails)
{
    // Set test parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_find_service(src, std::move(entry)));

    EXPECT_FALSE(m_handler.get_tx_offer_list);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when tx offer is null
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::get_tx_offer_service is invoked
/// - sd_message_factory::create_subscribe_event_nack_entry_and_options is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupNullTxOffer)
{
    // Set test parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                 = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id               = service_id;
    entry->m_instance_id              = instance_id;
    entry->m_major_ver                = major_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_TRUE(m_handler.is_get_tx_offer_invoked);
    EXPECT_TRUE(sd_message_factory::create_subnack_eo_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when tx offer is not null, eventgroup list is empty
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::get_tx_offer_service is invoked
/// - sd_message_factory::create_subscribe_event_nack_entry_and_options is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupNullEventGroupList)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list;

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_TRUE(m_handler.is_get_tx_offer_invoked);
    EXPECT_TRUE(sd_message_factory::create_subnack_eo_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when tx offer is not null, eventgroup list is not empty, tcp endpoint and
///        udp endpoint are both empty
///
/// Expected:
/// - function does not throw an exception
/// - sd_message_factory::create_subscribe_event_nack_entry_and_options is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupEmptyTcpAndUdpEndpoint)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list = {eventgroup_id};

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_ttl                                 = 1;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option1 = std::make_shared<ip_option_impl>();
    option1->set_type(option_type::IPv4_ENDPOINT);
    option1->m_protocol = protocol_type::TCP;

    std::shared_ptr<ip_option_impl> option2 = std::make_shared<ip_option_impl>();
    option2->set_type(option_type::IPv4_ENDPOINT);
    option2->m_protocol = protocol_type::UDP;

    options.emplace_back(option1);
    options.emplace_back(option2);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_TRUE(sd_message_factory::create_subnack_eo_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when tx offer is not null, eventgroup list not empty, tcp endpoint is not empty and valid,
///        udp endpoint is empty, eventgroup config is null, rx subscribe is null,
///        has no new remote subscriber and callback is set
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_request_tcp_state_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupValidTcpEmptyUdpCbkSet)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list = {eventgroup_id};

    // Set assertion variables
    bool req_tcp_state_invoked{false};

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_ttl                                 = 1;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option1 = std::make_shared<ip_option_impl>();
    option1->set_type(option_type::IPv4_ENDPOINT);
    option1->m_protocol = protocol_type::TCP;
    option1->set_port(1);

    std::shared_ptr<ip_option_impl> option2 = std::make_shared<ip_option_impl>();
    option2->set_type(option_type::IPv4_ENDPOINT);
    option2->m_protocol = protocol_type::UDP;

    options.emplace_back(option1);
    options.emplace_back(option2);

    // Set config values
    m_config_manager.m_tcp_port = 0x1770;

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    m_sdm.set_request_tcp_state_cbk(
        [&req_tcp_state_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, option_arr_t&) {
            req_tcp_state_invoked = true;
        });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_TRUE(req_tcp_state_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when tx offer is not null, eventgroup list not empty, tcp endpoint is empty,
///        udp endpoint is not empty, eventgroup config is not null, rx subscribe is not null,
///        and has new remote subscriber
///
/// Expected:
/// - function does not throw an exception
/// - sd_message_factory::create_subscribe_event_ack_entry_and_options is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupEmptyTcpValidUdp)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list = {eventgroup_id};

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_ttl                                 = 1;
    entry->set_counter(1);
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option1 = std::make_shared<ip_option_impl>();
    option1->set_type(option_type::IPv4_ENDPOINT);
    option1->m_protocol = protocol_type::UDP;
    option1->m_ip_address = {192U, 168U, 1U, 20U};
    option1->m_port = 0x1770;

    options.emplace_back(option1);

    // Set config values
    m_config_manager.m_udp_port                                = 0x1770;
    m_config_manager.m_services_eventgroup                     = std::make_shared<eventgroup_config_s>();
    m_config_manager.m_services_eventgroup->multicast_endpoint = std::make_pair("255.255.255.1", 1);

    // Set client list
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp                  = std::make_pair("", 0);
    remote_subscriber->event_endpoint.udp                  = std::make_pair("", 0x1770);
    remote_subscriber->event_endpoint.multicast            = std::make_pair("255.255.255.1", 1);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();
    rx_sub_ptr->m_clients_list.emplace_back(remote_subscriber);
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);
    m_sdm.m_map_handler.add_rx_susbcribe_counter(service_id, instance_id, major_ver, eventgroup_id, src, entry->get_counter());

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_TRUE(sd_message_factory::create_suback_eo_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when tx offer is not null, eventgroup list not empty, tcp endpoint is not empty,
///        udp endpoint is not empty, eventgroup config is not null, rx subscribe is not null,
///        has new remote subscriber and callback is not set
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_request_tcp_state_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupValidTcpAndUdp)
{
    // Set assertion variables
    bool req_tcp_state_invoked{false};

    ara::core::Vector<eventgroup_id_t> eventgroup_list = {eventgroup_id};

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_ttl                                 = 1;
    entry->set_counter(1);
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option1 = std::make_shared<ip_option_impl>();
    option1->set_type(option_type::IPv4_ENDPOINT);
    option1->m_protocol = protocol_type::TCP;
    option1->m_ip_address = {192U, 168U, 1U, 10U};
    option1->set_port(0x1770);

    std::shared_ptr<ip_option_impl> option2 = std::make_shared<ip_option_impl>();
    option2->set_type(option_type::IPv4_ENDPOINT);
    option2->m_protocol = protocol_type::UDP;
    option2->m_ip_address = {192U, 168U, 1U, 20U};
    option2->set_port(0x1771);

    options.emplace_back(option1);
    options.emplace_back(option2);

    // Set config values
    m_config_manager.m_tcp_port                                = 0x1770;
    m_config_manager.m_udp_port                                = 0x1771;
    m_config_manager.m_services_eventgroup                     = std::make_shared<eventgroup_config_s>();
    m_config_manager.m_services_eventgroup->multicast_endpoint = std::make_pair("255.255.255.1", 1);

    // Set client list
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp                  = std::make_pair("", 0x1770);
    remote_subscriber->event_endpoint.udp                  = std::make_pair("", 0x1771);
    remote_subscriber->event_endpoint.multicast            = std::make_pair("255.255.255.1", 1);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();
    rx_sub_ptr->m_clients_list.emplace_back(remote_subscriber);
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);
    m_sdm.m_map_handler.add_rx_susbcribe_counter(service_id, instance_id, major_ver, eventgroup_id, src, entry->get_counter());

    m_sdm.set_request_tcp_state_cbk(
        [&req_tcp_state_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, option_arr_t&) {
            req_tcp_state_invoked = true;
        });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_TRUE(req_tcp_state_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when dynamic_pointer_cast fails for entry
///
/// Expected:
/// - function does not throw an exception
/// - is_get_tx_offer_invoked is false
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupDynamicPointerCastFailsForEntry)
{
    // Set test parameters
    ip_endpoint_t src                 = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                 = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    options.emplace_back(option);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_FALSE(m_handler.is_get_tx_offer_invoked);
}

///
/// @brief Tests the behaviour when it receives StopSubscribe but there are still counters left
///
/// Expected:
/// - none of the calls throw an exception
/// - the 2 entries with different counters are added correctly
/// - when a single entry with one of the counters is removed, the callback should not get invoked
/// - when all the counters have finally been removed, the callback should be invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupMultipleCounters)
{
    // Set assertion variables
    bool req_tcp_state_invoked{false};
    bool m_lg_server_subscribe_cbk_invoked{false};

    ara::core::Vector<eventgroup_id_t> eventgroup_list = {eventgroup_id};

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry1 = std::make_shared<eventgroup_entry_impl>();
    entry1->m_service_id                          = service_id;
    entry1->m_instance_id                         = instance_id;
    entry1->m_major_ver                           = major_ver;
    entry1->m_eventgroup_id                       = eventgroup_id;
    entry1->m_ttl                                 = 1;
    entry1->counter                               = 1;
    ara::core::Vector<option_ptr_t> options1;

    std::shared_ptr<ip_option_impl> option1 = std::make_shared<ip_option_impl>();
    option1->set_type(option_type::IPv4_ENDPOINT);
    option1->m_protocol = protocol_type::TCP;
    option1->m_ip_address = {192U, 168U, 1U, 10U};
    option1->set_port(0x1770);

    std::shared_ptr<ip_option_impl> option2 = std::make_shared<ip_option_impl>();
    option2->set_type(option_type::IPv4_ENDPOINT);
    option2->m_protocol = protocol_type::UDP;
    option2->m_ip_address = {192U, 168U, 1U, 20U};
    option2->set_port(0x1771);

    options1.emplace_back(option1);
    options1.emplace_back(option2);

    // add a se
    std::shared_ptr<eventgroup_entry_impl> entry2 = std::make_shared<eventgroup_entry_impl>();
    *entry2 = *entry1;
    entry2->set_counter(2);

    ara::core::Vector<option_ptr_t> options2 = options1;

    // Set config values
    m_config_manager.m_tcp_port                                = 0x1770;
    m_config_manager.m_udp_port                                = 0x1771;
    m_config_manager.m_services_eventgroup                     = std::make_shared<eventgroup_config_s>();
    m_config_manager.m_services_eventgroup->multicast_endpoint = std::make_pair("255.255.255.1", 1);

    // Set client list
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp                  = std::make_pair("", 0x1770);
    remote_subscriber->event_endpoint.udp                  = std::make_pair("", 0x1771);
    remote_subscriber->event_endpoint.multicast            = std::make_pair("255.255.255.1", 1);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    m_sdm.set_request_tcp_state_cbk(
        [&req_tcp_state_invoked](service_id_t, instance_id_t, major_version_t, eventgroup_id_t, option_arr_t&) {
            req_tcp_state_invoked = true;
        });

    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, entry1, std::move(options1)));

    EXPECT_TRUE(req_tcp_state_invoked);

    // send an entry with a differnt counter

    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, entry2, std::move(options2)));

    EXPECT_TRUE(req_tcp_state_invoked);

    m_sdm.set_server_subscribe_cbk([&m_lg_server_subscribe_cbk_invoked]
        (service_id_t, instance_id_t, eventgroup_id_t, major_version_t, bool, bool, option_arr_t&, bool, bool)
    {
        std::cout << "callback called\n";
        m_lg_server_subscribe_cbk_invoked = true;
    });

    // repopulate the options since they were moved previously
    options1.emplace_back(option1);
    options1.emplace_back(option2);

    options2 = options1;

    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, entry1, std::move(options1)));

    EXPECT_FALSE(m_lg_server_subscribe_cbk_invoked);

    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, entry2, std::move(options2)));

    EXPECT_TRUE(m_lg_server_subscribe_cbk_invoked);

    // unset the callback since the boolean will no longer be available after the scope is exited
    m_sdm.set_server_subscribe_cbk([]
        (service_id_t, instance_id_t, eventgroup_id_t, major_version_t, bool, bool, option_arr_t&, bool, bool){});
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subscribe_eventgroup
///        when dynamic_pointer_cast fails for option
///
/// Expected:
/// - function does not throw an exception
/// - m_get_protocol_invoked is false
///
TEST_F(SDManagerRemoteTest, RemoteSubEventgroupDynamicPointerCastFailsForOption)
{
    ara::core::Vector<eventgroup_id_t> eventgroup_list = {eventgroup_id};

    // Set test parameters
    ip_endpoint_t src                            = std::make_pair("192.168.1.10", 6001);
    ip_endpoint_t dst                            = std::make_pair("192.168.1.20", 6002);
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    entry->m_ttl                                 = 1;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    option->set_type(option_type::IPv4_ENDPOINT);
    options.emplace_back(option);

    // Set client list
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->event_endpoint.tcp                  = std::make_pair("", 0x1770);
    remote_subscriber->event_endpoint.multicast            = std::make_pair("255.255.255.1", 1);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    tx_offer_ptr->set_eventgroup_list(eventgroup_list);
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();
    rx_sub_ptr->m_clients_list.emplace_back(remote_subscriber);
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subscribe_eventgroup(src, dst, std::move(entry), std::move(options)));

    EXPECT_FALSE(m_get_protocol_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_suback_eventgroup
///        when tx subscriber is null
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSubAckEventgroupNullTxSubscribe)
{
    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();

    options.emplace_back(option);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_suback_eventgroup(std::move(entry), std::move(options)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_suback_eventgroup
///        when tx subscriber is not null and local subscriber is null
///
/// Expected:
/// - function does not throw an exception
/// - Callback is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubAckEventgroupNullLocalSubscriber)
{
    // Initialize assertion parameters
    bool is_callback_invoked = false;

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();

    options.emplace_back(option);

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = nullptr;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&is_callback_invoked](service_id_t,
                                                          instance_id_t,
                                                          eventgroup_id_t,
                                                          major_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&,
                                                          bool,
                                                          bool) { is_callback_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_suback_eventgroup(std::move(entry), std::move(options)));

    EXPECT_FALSE(is_callback_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_suback_eventgroup
///        when tx subscriber is not null, local subscriber is not null, retry subscribe thread
///        is running and subscriber state is SUBSCRIBED
///
/// Expected:
/// - function does not throw an exception
/// - callback is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubAckEventgroupRetrySubThreadIsRunningClientEndpointStateIsSubscribed)
{
    // Initialize assertion parameters
    bool is_callback_invoked = false;

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();

    options.emplace_back(option);

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr                  = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint                             = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint->is_retry_subscribe_running = true;
    tx_sub_ptr->m_client_endpoint->state                      = e_subscriber_state::SUBSCRIBED;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&is_callback_invoked](service_id_t,
                                                          instance_id_t,
                                                          eventgroup_id_t,
                                                          major_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&,
                                                          bool,
                                                          bool) { is_callback_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_suback_eventgroup(std::move(entry), std::move(options)));

    EXPECT_FALSE(is_callback_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_suback_eventgroup
///        when tx subscriber is not null, local subscriber is not null, retry subscribe thread
///        is not running, subscriber state is not SUBSCRIBED and callback is not set
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSubAckEventgroupClientEndpointStateNotSubscribedCbkNotSet)
{
    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();

    options.emplace_back(option);

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint->state     = e_subscriber_state::PENDING;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_suback_eventgroup(std::move(entry), std::move(options)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_suback_eventgroup
///        when tx subscriber is not null, local subscriber is not null, retry subscribe thread
///        is not running, subscriber state is not SUBSCRIBED and callback is set
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_client_subscribe_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubAckEventgroupClientEndpointStateNotSubscribedCbkSet)
{
    // Set assertion variables
    bool client_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();

    options.emplace_back(option);

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint->state     = e_subscriber_state::PENDING;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&client_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { client_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_suback_eventgroup(std::move(entry), std::move(options)));

    EXPECT_TRUE(client_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_suback_eventgroup
///        when dynamic_pointer_cast fails for entry
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_client_subscribe_cbk is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubAckEventgroupDynamicPointerCastFails)
{
    // Set assertion variables
    bool client_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    options.emplace_back(option);

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint->state     = e_subscriber_state::PENDING;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&client_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { client_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_suback_eventgroup(std::move(entry), std::move(options)));

    EXPECT_FALSE(client_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subnack_eventgroup
///        when tx subscriber is null
///
/// Expected:
/// - function does not throw an exception
///
TEST_F(SDManagerRemoteTest, RemoteSubNackEventgroupNullTxSubscribe)
{
    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subnack_eventgroup(std::move(entry)));
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subnack_eventgroup
///        when tx subscriber is not null and local subscriber is null
///
/// Expected:
/// - function does not throw an exception
/// - callback is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubNackEventgroupNullLocalSubscriber)
{
    // Set assertion variables
    bool is_callback_invoked{false};

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = nullptr;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&is_callback_invoked](service_id_t,
                                                          instance_id_t,
                                                          eventgroup_id_t,
                                                          major_version_t,
                                                          bool,
                                                          bool,
                                                          option_arr_t&,
                                                          bool,
                                                          bool) { is_callback_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subnack_eventgroup(std::move(entry)));

    EXPECT_FALSE(is_callback_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subnack_eventgroup
///        when tx subscriber is not null, local subscriber is not null, retry subscribe thread
///        is running, client endpoint count is zero and callback is not set
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::del_tx_subscribe is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubNackEventgroupRetrySubThreadRunningZeroClientEndpointCountCbkNotSet)
{
    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr                  = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint                             = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint->is_retry_subscribe_running = true;
    tx_sub_ptr->m_client_endpoint_count                       = 0;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subnack_eventgroup(std::move(entry)));

    EXPECT_TRUE(sd_map_handler::is_del_tx_subs_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subnack_eventgroup
///        when tx subscriber is not null, local subscriber is not null, retry subscribe thread
///        is not running, client endpoint count is not zero and callback is set
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::del_tx_subscribe is not invoked
/// - m_lg_client_subscribe_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubNackEventgroupRetrySubThreadNotRunningNonZeroClientEndpointCountCbkSet)
{
    // Set assertion variables
    bool client_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint_count      = 1;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&client_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { client_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subnack_eventgroup(std::move(entry)));

    EXPECT_TRUE(client_sub_invoked);
    EXPECT_FALSE(sd_map_handler::is_del_tx_subs_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_subnack_eventgroup
///        when dynamic_pointer_cast fails for entry
///
/// Expected:
/// - function does not throw an exception
/// - m_lg_client_subscribe_cbk is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteSubNackEventgroupDynamicPointerCastFails)
{
    // Set assertion variables
    bool client_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();

    // Add tx subscribe
    std::shared_ptr<tx_subscribe> tx_sub_ptr = std::make_shared<tx_subscribe>();
    tx_sub_ptr->m_client_endpoint            = std::make_shared<local_subscriber_s>();
    tx_sub_ptr->m_client_endpoint_count      = 1;
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_sub_ptr);

    m_sdm.set_client_subscribe_cbk([&client_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { client_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_subnack_eventgroup(std::move(entry)));

    EXPECT_FALSE(client_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_unsubscribe_eventgroup
///        when tx offer is null
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::get_tx_offer_service is invoked
/// - m_lg_server_subscribe_cbk is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteUnsubEventgroupNullTxOffer)
{
    // Set assertion variables
    bool server_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id               = service_id;
    entry->m_instance_id              = instance_id;
    entry->m_major_ver                = major_ver;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    options.emplace_back(option);

    // Set callback function: on availability status change
    m_sdm.set_server_subscribe_cbk([&server_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { server_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, std::move(entry), std::move(options)));

    EXPECT_TRUE(m_handler.is_get_tx_offer_invoked);
    EXPECT_FALSE(server_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_unsubscribe_eventgroup
///        when tx offer is not null and rx subscribe is null
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::get_tx_offer_service is invoked
/// - m_lg_server_subscribe_cbk is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteUnsubEventgroupNullRxSubscribe)
{
    // Set assertion variables
    bool server_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    options.emplace_back(option);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Set callback function: on availability status change
    m_sdm.set_server_subscribe_cbk([&server_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { server_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, std::move(entry), std::move(options)));

    EXPECT_TRUE(m_handler.is_get_tx_offer_invoked);
    EXPECT_FALSE(server_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_unsubscribe_eventgroup
///        when tx offer is not null, rx subscribe is not null, ipv4_options is empty,
///        client count is zero and callback is not set
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::del_rx_subscribe is invoked
///
TEST_F(SDManagerRemoteTest, RemoteUnsubEventgroupEmptyIpv4OptionsZeroClientCountCbkNotSet)
{
    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    options.emplace_back(option);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, std::move(entry), std::move(options)));

    EXPECT_TRUE(m_handler.is_del_rx_sub_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_unsubscribe_eventgroup
///        when tx offer is not null, rx subscribe is not null, ipv4_options is not empty,
///        client count is not zero and callback is set
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::del_rx_subscribe is not invoked
/// - m_lg_server_subscribe_cbk is invoked
///
TEST_F(SDManagerRemoteTest, RemoteUnsubEventgroupNonZeroClientCountCbkSet)
{
    // Set assertion variables
    bool server_sub_invoked{false};

    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<ip_option_impl> option1 = std::make_shared<ip_option_impl>();
    option1->m_type                         = option_type::IPv4_ENDPOINT;
    option1->m_protocol                     = protocol_type::TCP;

    std::shared_ptr<ip_option_impl> option2 = std::make_shared<ip_option_impl>();
    option2->m_type                         = option_type::IPv4_ENDPOINT;
    option2->m_protocol                     = protocol_type::UDP;

    options.emplace_back(option1);
    options.emplace_back(option2);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();

    rx_subscribe::return_non_zero = true;
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);

    // Set callback function: on availability status change
    m_sdm.set_server_subscribe_cbk([&server_sub_invoked](service_id_t,
                                                         instance_id_t,
                                                         eventgroup_id_t,
                                                         major_version_t,
                                                         bool,
                                                         bool,
                                                         option_arr_t&,
                                                         bool,
                                                         bool) { server_sub_invoked = true; });

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, std::move(entry), std::move(options)));

    EXPECT_FALSE(m_handler.is_del_rx_sub_invoked);
    EXPECT_TRUE(server_sub_invoked);

    // Clean-up
    rx_subscribe::return_non_zero = false;
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_unsubscribe_eventgroup
///        when dynamic_pointer_cast fails for entry
///
/// Expected:
/// - function does not throw an exception
/// - sd_map_handler::get_tx_offer_service is not invoked
///
TEST_F(SDManagerRemoteTest, RemoteUnsubEventgroupDynamicPointerCastFailsForEntry)
{
    // Set test parameters
    std::shared_ptr<entry_impl> entry = std::make_shared<entry_impl>();
    ara::core::Vector<option_ptr_t> options;
    std::shared_ptr<ip_option_impl> option = std::make_shared<ip_option_impl>();
    options.emplace_back(option);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, std::move(entry), std::move(options)));

    EXPECT_FALSE(m_handler.is_get_tx_offer_invoked);
}

///
/// @brief Tests the behavior of service_discovery_manager::remote_unsubscribe_eventgroup
///        when dynamic_pointer_cast fails for option
///
/// Expected:
/// - function does not throw an exception
/// - m_get_protocol_invoked is false
///
TEST_F(SDManagerRemoteTest, RemoteUnsubEventgroupDynamicPointerCastFailsForOption)
{
    // Set test parameters
    std::shared_ptr<eventgroup_entry_impl> entry = std::make_shared<eventgroup_entry_impl>();
    entry->m_service_id                          = service_id;
    entry->m_instance_id                         = instance_id;
    entry->m_major_ver                           = major_ver;
    entry->m_eventgroup_id                       = eventgroup_id;
    ara::core::Vector<option_ptr_t> options;

    std::shared_ptr<option_impl> option = std::make_shared<option_impl>();
    option->m_type                      = option_type::IPv4_ENDPOINT;
    options.emplace_back(option);

    // Add tx offer service
    std::shared_ptr<tx_offer_service> tx_offer_ptr = std::make_shared<tx_offer_service>();
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer_ptr);

    // Add rx subscribe
    std::shared_ptr<rx_subscribe> rx_sub_ptr = std::make_shared<rx_subscribe>();

    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub_ptr);

    // Perform Test
    EXPECT_NO_THROW(m_sdm.remote_unsubscribe_eventgroup(src, std::move(entry), std::move(options)));

    EXPECT_FALSE(m_get_protocol_invoked);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara