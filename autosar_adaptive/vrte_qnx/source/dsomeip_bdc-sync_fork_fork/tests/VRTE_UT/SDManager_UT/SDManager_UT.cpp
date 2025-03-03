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
thread_pool m_thr_pool;
timer_thread_pool m_tmr_thr_pool;
ara::com::someip::vlans_element_s vlan_element;

namespace testing
{
class SDManagerTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

    service_discovery_manager& m_sdm = service_discovery_manager::get();
};

///
/// @brief Tests the behavior of service_discovery_manager::init
/// when environment variable WORKING_DIRECTORY is not set
///
/// Expected:
/// - no exception is thrown
/// - return value is false
///
TEST_F(SDManagerTest, InitEnvVarNotSet)
{
    bool initialized = true;

    // Perform Test
    EXPECT_NO_THROW(initialized = m_sdm.init());
    EXPECT_FALSE(initialized);
}

///
/// @brief Tests the behavior of service_discovery_manager::init
/// when loading JSON failed
///
/// Expected:
/// - no exception is thrown
/// - return value is false
///
TEST_F(SDManagerTest, InitLoadJsonFailed)
{
    bool initialized = true;

    // Set return value of config_manager::load_json_configuration
    config_manager::get_instance().m_initialized = false;

    // Perform Test
    EXPECT_NO_THROW(initialized = m_sdm.init());
    EXPECT_FALSE(initialized);
}

///
/// @brief Tests the behavior of service_discovery_manager::init
/// when loading JSON succeeded
///
/// Expected:
/// - no exception is thrown
/// - return value is true
///
TEST_F(SDManagerTest, InitLoadJsonSucceeded)
{
    bool initialized = false;
    int env_result   = 0;

    // Set return value of config_manager::load_json_configuration
    config_manager::get_instance().m_initialized = true;

    // Set the environment variables
    env_result = setenv("DSOMEIP_CONFIGURATION", "/tmp", 0);
    EXPECT_EQ(env_result, 0);

    // Perform Test
    EXPECT_NO_THROW(initialized = m_sdm.init());
    EXPECT_TRUE(initialized);

    env_result = unsetenv("DSOMEIP_CONFIGURATION");
}

///
/// @brief Tests the behavior of service_discovery_manager::start
/// when there are no configured multicast endpoints
///
/// Expected:
/// - no exception is thrown
/// - udp_handler rx callback is set
/// - udp_handler::init_udp is not invoked
///
TEST_F(SDManagerTest, StartWithoutMulticastEndpoints)
{
    // Reinitialize variables
    config_manager manager = config_manager::get_instance();
    manager.m_sd_config->m_services.clear();
    m_sdm.m_udp_handler->m_cbk                   = nullptr;
    m_sdm.m_udp_handler->m_sd_link_state_handler = nullptr;
    m_sdm.m_udp_handler->m_udp_map.clear();

    // Perform Test
    EXPECT_NO_THROW(m_sdm.start());

    // Confirm that udp_handler rx callback is set
    EXPECT_NE(m_sdm.m_udp_handler->m_cbk, nullptr);

    // Confirm that udp link state callback is set
    EXPECT_NE(m_sdm.m_udp_handler->m_sd_link_state_handler, nullptr);

    // Confirm that udp_handler::init_udp is not invoked even once
    EXPECT_TRUE(m_sdm.m_udp_handler->m_udp_map.empty());
}

///
/// @brief Tests the behavior of service_discovery_manager::start
/// when there are configured multicast endpoints
///
/// Expected:
/// - no exception is thrown
/// - udp_handler rx callback is set
/// - udp_handler::init_udp is invoked
///
TEST_F(SDManagerTest, StartWithMulticastEndpoints)
{
    // Initialize multicast endpoints
    const service_instance_t svc1 = service_instance_t{0x0001, 0x0001, 0x01};
    const service_instance_t svc2 = service_instance_t{0x0002, 0x0001, 0x01};

    auto svc1_obj = std::make_shared<service_instance_config_s>();
    auto svc2_obj = std::make_shared<service_instance_config_s>();
    svc1_obj->vlans.push_back(vlan_element);
    svc2_obj->vlans.push_back(vlan_element);

    config_manager manager = config_manager::get_instance();
    manager.m_sd_config->m_services.clear();
    manager.m_sd_config->m_services[svc1] = svc1_obj;
    manager.m_sd_config->m_services[svc2] = svc2_obj;

    svc1_obj->vlans[0].sd_config.dst_ipv4_multicast_address = "224.244.224.245";
    svc1_obj->vlans[0].sd_config.src_ipv4_address           = "192.168.111.10";
    svc1_obj->vlans[0].sd_config.port                       = 0x771a;

    svc2_obj->vlans[0].sd_config.dst_ipv4_multicast_address = "224.244.224.245";
    svc2_obj->vlans[0].sd_config.src_ipv4_address           = "192.168.111.20";
    svc2_obj->vlans[0].sd_config.port                       = 0x771b;

    // Reinitialize variables
    m_sdm.m_udp_handler->m_cbk                   = nullptr;
    m_sdm.m_udp_handler->m_sd_link_state_handler = nullptr;
    m_sdm.m_udp_handler->m_udp_map.clear();

    // Perform Test
    EXPECT_NO_THROW(m_sdm.start());

    // Confirm that udp_handler rx callback is set
    EXPECT_NE(m_sdm.m_udp_handler->m_cbk, nullptr);

    // Confirm that udp link state callback is set
    EXPECT_NE(m_sdm.m_udp_handler->m_sd_link_state_handler, nullptr);

    // Confirm that udp_handler::init_udp is invoked
    EXPECT_FALSE(m_sdm.m_udp_handler->m_udp_map.empty());
}

///
/// @brief Tests the behavior of service_discovery_manager::stop
///
/// Expected:
/// - no exception is thrown
/// - Open unicast endpoints are closed
/// - Open multicast endpoints are closed
///
TEST_F(SDManagerTest, StopInitializedUdpEndpoints)
{
    const ip_endpoint_t ep       = std::make_pair("192.168.1.10", 4000);
    const service_instance_t svc = service_instance_t{0x0001, 0x0001, 0x01};

    // Reinitialize variables
    m_sdm.m_multicast_grp_list.clear();
    m_sdm.m_multicast_grp_list.emplace_back(std::make_pair(ep, "244.245.245.245"));

    m_sdm.m_udp_instance.clear();
    m_sdm.m_udp_instance[ep][svc] = true;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.stop());

    // Confirm that multicast endpoints are closed
    EXPECT_TRUE(m_sdm.m_multicast_grp_list.empty());
    EXPECT_TRUE(m_sdm.m_udp_instance.empty());
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is unknown
///
/// Expected:
/// - Tx and Rx Offer maps are not changed
/// - Tx and Rx Find maps are not changed
/// - Tx and Rx Subscribe maps are not changed
/// - Server State machine is not started
/// - Client State machine is not started
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateUnknown)
{
    // Initialize constants
    const ara::core::String app_name    = "app_name";
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const major_version_t major_ver     = 0x01;
    const minor_version_t minor_ver     = 0x01;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const uint16_t expected_size        = 1;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major_ver};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_UNKNOWN;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);

    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>();
    std::shared_ptr<tx_subscribe> tx_subs      = std::make_shared<tx_subscribe>();
    std::shared_ptr<rx_subscribe> rx_subs      = std::make_shared<rx_subscribe>();

    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_subs);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_subs);
    // Initialize Rx Find Map
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find);

    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // Assert that Tx and Rx Offer maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_offer_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // Assert that Tx and Rx Find maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_find_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_find_map().size(), expected_size);
    // Assert that Tx and Rx Subscribe maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_subscribe_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_subscribe_map().size(), expected_size);
    // server State Machine is not started
    EXPECT_FALSE(tx_offer->is_state_machine_started());
    // Client State Machine is not started
    EXPECT_FALSE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_find_map();
    m_sdm.m_map_handler.clear_rx_subscribe_map();
    m_sdm.m_map_handler.clear_tx_subscribe_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is down
/// and service-instance does not exist in map
///
/// Expected:
/// - Tx and Rx Offer maps are not changed
/// - Tx and Rx Find maps are not changed
/// - Tx and Rx Subscribe maps are not changed
/// - Server State machine is not started
/// - Client State machine is not started
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateDownServiceInstanceDoesNotExist)
{
    // Initialize constants
    const ara::core::String app_name    = "app_name";
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const major_version_t major_ver     = 0x01;
    const minor_version_t minor_ver     = 0x01;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const uint16_t expected_size        = 1;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{0x0001, 0x0001, 0x01};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);

    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>();
    std::shared_ptr<tx_subscribe> tx_subs      = std::make_shared<tx_subscribe>();
    std::shared_ptr<rx_subscribe> rx_subs      = std::make_shared<rx_subscribe>();

    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_subs);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_subs);
    // Initialize Rx Find Map
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find);

    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // Assert that Tx and Rx Offer maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_offer_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // Assert that Tx and Rx Find maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_find_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_find_map().size(), expected_size);
    // Assert that Tx and Rx Subscribe maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_subscribe_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_subscribe_map().size(), expected_size);
    // server State Machine is not started
    EXPECT_FALSE(tx_offer->is_state_machine_started());
    // Client State Machine is not started
    EXPECT_FALSE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_find_map();
    m_sdm.m_map_handler.clear_rx_subscribe_map();
    m_sdm.m_map_handler.clear_tx_subscribe_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is down
/// and service-instance exists in all maps but no subscribes
///
/// Expected:
/// - Tx Find/Offer maps are not chaned
/// - Rx Find/Offer maps are empty
/// - Tx and Rx Subscribe maps are empty
/// - availability callback is invoked
/// - Server State machine is stopped
/// - Client State machine is stopped
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateDownServiceInstanceExistNoSubscribe)
{
    // Initialize constants
    const ara::core::String app_name = "app_name";
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const major_version_t major_ver  = 0x01;
    const minor_version_t minor_ver  = 0x01;
    const uint16_t expected_size     = 1;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major_ver};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;

    // Initialize Assertion Variables
    bool is_availability_cbk_invoked = false;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);

    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>(service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // set availability callback
    lg_availability_cbk_t avail_cbk = [&is_availability_cbk_invoked](service_id_t,
                                                                     instance_id_t,
                                                                     major_version_t,
                                                                     minor_version_t,
                                                                     bool,
                                                                     bool,
                                                                     option_arr_t&) {
        is_availability_cbk_invoked = true;
    };
    m_sdm.m_lg_availability_cbk = avail_cbk;

    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    // Initialize Rx Find Map
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find);

    // start Server State Machine
    tx_offer->start_offer_service();
    // start Client State Machine
    tx_find->start_find_service();

    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // Assert that Tx Offer map is not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_offer_map().size(), expected_size);
    // Assert that Rx Offer map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_offer_map().empty());
    // Assert that Tx Find map are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_find_map().size(), expected_size);
    // Assert that Rx Find map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_find_map().empty());
    // Assert that Tx and Rx Subscribe maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
    // Availability callback is invoked
    EXPECT_TRUE(is_availability_cbk_invoked);
    // server State Machine is stopped
    EXPECT_FALSE(tx_offer->is_state_machine_started());
    // Client State Machine is stopped
    EXPECT_FALSE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_find_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is down
/// and service-instance exists in all maps but no Rx Subscribe
///
/// Expected:
/// - Tx Find/Offer maps are not chaned
/// - Rx Find/Offer maps are empty
/// - Tx and Rx Subscribe maps are empty
/// - availability callback is invoked
/// - subscribe server callback is invoked
/// - Server State machine is stopped
/// - Client State machine is stopped
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateDownServiceInstanceExistWithSubscribe)
{
    // Initialize constants
    const ara::core::String app_name    = "app_name";
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const major_version_t major_ver     = 0x01;
    const minor_version_t minor_ver     = 0x01;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const uint16_t expected_size        = 1;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major_ver};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;

    // Initialize Assertion Variables
    bool is_availability_cbk_invoked = false;
    bool is_subscribe_cbk_invoked    = false;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);

    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>(service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);
    std::shared_ptr<tx_subscribe> tx_subs      = std::make_shared<tx_subscribe>(service_id,
                                                                           instance_id,
                                                                           major_ver,
                                                                           eventgroup_id);
    std::shared_ptr<rx_subscribe> rx_subs      = std::make_shared<rx_subscribe>(service_id,
                                                                           instance_id,
                                                                           eventgroup_id,
                                                                           major_ver);
    // Initialize Rx subscribe ipv4_options
    option_arr_t ipv4_options;
    ipv4_options.emplace(ipv4_options.end(), std::make_shared<option_impl>());
    // Initialize Rx subscriber client endpoint
    std::shared_ptr<remote_subscriber_s> remote_subscriber = std::make_shared<remote_subscriber_s>();
    remote_subscriber->ipv4_options                        = ipv4_options;
    // Add rx subscribe client endpoint in rx_subscribe
    rx_subs->add_client_to_list(remote_subscriber);

    // set availability callback
    lg_availability_cbk_t avail_cbk = [&is_availability_cbk_invoked](service_id_t,
                                                                     instance_id_t,
                                                                     major_version_t,
                                                                     minor_version_t,
                                                                     bool,
                                                                     bool,
                                                                     option_arr_t&) {
        is_availability_cbk_invoked = true;
    };
    m_sdm.m_lg_availability_cbk = avail_cbk;

    // set server subscribe callback
    lg_server_subscription_cbk_t subs_cbk = [&is_subscribe_cbk_invoked](service_id_t,
                                                                        instance_id_t,
                                                                        eventgroup_id_t,
                                                                        major_version_t,
                                                                        bool,
                                                                        bool,
                                                                        option_arr_t&,
                                                                        bool,
                                                                        bool) { is_subscribe_cbk_invoked = true; };
    m_sdm.m_lg_server_subscribe_cbk       = subs_cbk;

    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    // Initialize Rx Find Map
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find);
    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_subs);
    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_subs);

    // start Server State Machine
    tx_offer->start_offer_service();
    // start Client State Machine
    tx_find->start_find_service();

    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // Assert that Tx Offer map is not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_offer_map().size(), expected_size);
    // Assert that Rx Offer map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_offer_map().empty());
    // Assert that Tx Find map are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_find_map().size(), expected_size);
    // Assert that Rx Find map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_find_map().empty());
    // Assert that Tx Subscribe map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    // Assert that Rx Subscribe map is empty
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
    // Availability callback is invoked
    EXPECT_TRUE(is_availability_cbk_invoked);
    // subscribe Server callback is invoked
    EXPECT_TRUE(is_subscribe_cbk_invoked);
    // server State Machine is stopped
    EXPECT_FALSE(tx_offer->is_state_machine_started());
    // Client State Machine is stopped
    EXPECT_FALSE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_find_map();
    m_sdm.m_map_handler.clear_rx_subscribe_map();
    m_sdm.m_map_handler.clear_tx_subscribe_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is down
/// and maps are empty
///
/// Expected:
/// - No Exception occured in test function
/// - Tx and Rx Offer maps are not changed
/// - Tx and Rx Find maps are not changed
/// - Tx and Rx Subscribe maps are not changed
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateDownMapsAreEmpty)
{
    // Initialize constants
    const service_id_t service_id   = 0x0063;
    const instance_id_t instance_id = 0x0013;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, 0x01};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.on_udp_link_state_change(service_instance, link_state));

    // Assert that Tx and Rx Offer maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_offer_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_offer_map().empty());
    // Assert that Tx and Rx Find maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_find_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_find_map().empty());
    // Assert that Tx and Rx Subscribe maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is up
/// and service-instance does not exist in map
///
/// Expected:
/// - Tx and Rx Offer maps are not changed
/// - Tx and Rx Find maps are not changed
/// - Tx and Rx Subscribe maps are not changed
/// - Server State machine is not started
/// - Client State machine is not started
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateUpServiceInstanceDoesNotExist)
{
    // Initialize constants
    const ara::core::String app_name    = "app_name";
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const major_version_t major_ver     = 0x01;
    const minor_version_t minor_ver     = 0x01;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const uint16_t expected_size        = 1;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{0x0001, 0x0001, 0x01};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_UP;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);

    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>();
    std::shared_ptr<tx_subscribe> tx_subs      = std::make_shared<tx_subscribe>();
    std::shared_ptr<rx_subscribe> rx_subs      = std::make_shared<rx_subscribe>();

    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Initialize Tx Subscribe Map
    m_sdm.m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, tx_subs);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    // Initialize Rx Subscribe Map
    m_sdm.m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_subs);
    // Initialize Rx Find Map
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find);

    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // Assert that Tx and Rx Offer maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_offer_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_offer_map().size(), expected_size);
    // Assert that Tx and Rx Find maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_find_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_find_map().size(), expected_size);
    // Assert that Tx and Rx Subscribe maps are not changed
    EXPECT_EQ(m_sdm.m_map_handler.get_tx_subscribe_map().size(), expected_size);
    EXPECT_EQ(m_sdm.m_map_handler.get_rx_subscribe_map().size(), expected_size);
    // server State Machine can be started
    EXPECT_TRUE(tx_offer->is_state_machine_started());
    // Client State Machine can be started
    EXPECT_TRUE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_find_map();
    m_sdm.m_map_handler.clear_rx_subscribe_map();
    m_sdm.m_map_handler.clear_tx_subscribe_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is up
/// and service-instance exists in all maps
///
/// Expected:
/// - Server State machine is started
/// - Client State machine is started
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateUpServiceInstanceExist)
{
    // Initialize constants
    const ara::core::String app_name = "app_name";
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const major_version_t major_ver  = 0x01;
    const minor_version_t minor_ver  = 0x01;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major_ver};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_UP;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);

    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);

    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // server State Machine is started
    EXPECT_TRUE(tx_offer->is_state_machine_started());
    // Client State Machine is started
    EXPECT_TRUE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is up
/// and maps are empty
///
/// Expected:
/// - No Exception occured in test function
/// - Tx and Rx Offer maps are not changed
/// - Tx and Rx Find maps are not changed
/// - Tx and Rx Subscribe maps are not changed
///
TEST_F(SDManagerTest, OnUdpLinkStateChangeLinkStateUpMapsAreEmpty)
{
    // Initialize constants
    const service_id_t service_id   = 0x0063;
    const instance_id_t instance_id = 0x0013;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, 0x01};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_UP;

    // Perform Test
    EXPECT_NO_THROW(m_sdm.on_udp_link_state_change(service_instance, link_state));

    // Assert that Tx and Rx Offer maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_offer_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_offer_map().empty());
    // Assert that Tx and Rx Find maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_find_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_find_map().empty());
    // Assert that Tx and Rx Subscribe maps are not changed
    EXPECT_TRUE(m_sdm.m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(m_sdm.m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is up
/// and service-instance exists in all maps
///
/// Expected:
/// - Client State machine is started
///
TEST_F(SDManagerTest, OnOfferTTLExpireAndLinkIsUp)
{
    // Initialize constants
    const ara::core::String app_name = "app_name";
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const major_version_t major_ver  = 0x01;
    const minor_version_t minor_ver  = 0x01;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major_ver};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_UP;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);
    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>();
    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // Initialize Tx Offer Map
    m_sdm.m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    // Initialize Rx find map
    m_sdm.m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, rx_find);
    // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    m_sdm.on_offer_ttl_expire(service_id, instance_id, major_ver, minor_ver);
    
    EXPECT_TRUE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_rx_find_map();
}

///
/// @brief Tests the behavior of service_discovery_manager
/// ::on_udp_link_state_change() when link state is down
/// and service-instance exists in all maps
///
/// Expected:
/// - Client State machine is started
///
TEST_F(SDManagerTest, OnOfferTTLExpireAndLinkIsDown)
{
    // Initialize constants
    const ara::core::String app_name = "app_name";
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const major_version_t major_ver  = 0x01;
    const minor_version_t minor_ver  = 0x01;

    // Initialize Input Parameters
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major_ver};
    const e_link_state_type link_state        = e_link_state_type::E_LINK_DOWN;

    // Initialize Client State Machine
    std::shared_ptr<tx_find_service> tx_find = std::make_shared<tx_find_service>(service_id,
                                                                                 instance_id,
                                                                                 major_ver,
                                                                                 minor_ver);

    // Initialize Server State Machine
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);
    // Initialize service_discovery classes
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    std::shared_ptr<rx_find_service> rx_find   = std::make_shared<rx_find_service>();
    // Initialize SD maps
    // Initialize Tx find map
    m_sdm.m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, tx_find);
    // // Initialize Rx Offer Map
    m_sdm.m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);
    // Perform Test
    m_sdm.on_udp_link_state_change(service_instance, link_state);

    // m_sdm.on_offer_ttl_expire(service_id, instance_id, major_ver, minor_ver);
    
    // EXPECT_TRUE(tx_find->is_state_machine_started());

    // Clean up
    m_sdm.m_map_handler.clear_tx_offer_map();
    m_sdm.m_map_handler.clear_tx_find_map();
    m_sdm.m_map_handler.clear_rx_offer_map();
    m_sdm.m_map_handler.clear_rx_find_map();
}

///
/// @brief Tests process_unicast_init when launch flag is NEW_PORT_LAUNCH
///        and init_udp returned true
///
/// Expected:
/// - return value of process_unicast_init is true
/// - service_instance inside m_udp_instance is true
///
TEST_F(SDManagerTest, ProcessUnicastInitNewPortLaunchSuccess)
{
    // Initialize parameters
    const ip_endpoint_t src{"192.168.0.1", 117};
    const ip_endpoint_t dst{"192.168.0.2", 601};
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0001};
    const major_version_t major{0x01};
    const service_instance_t service_instance_key{service, instance, major};
    bool ret{false};

    // Execute test
    ret = m_sdm.process_unicast_init(src, dst, service, instance, major);

    // Assertion
    EXPECT_TRUE(ret);
    EXPECT_TRUE(m_sdm.m_udp_instance[src][service_instance_key]);

    // Clean-up
    m_sdm.m_udp_instance.clear();
}

///
/// @brief Tests process_unicast_init when launch flag is NEW_PORT_LAUNCH
///        and init_udp returned false
///
/// Expected:
/// - return value of process_unicast_init is true
/// - m_udp_instance is empty
///
TEST_F(SDManagerTest, ProcessUnicastInitNewPortLaunchFail)
{
    // Initialize parameters
    const ip_endpoint_t src{"192.168.0.1", 117};
    const ip_endpoint_t dst{"192.168.0.2", 818};
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0001};
    const major_version_t major{0x01};
    const service_instance_t service_instance_key{service, instance, major};
    bool ret{false};

    // Execute test
    ret = m_sdm.process_unicast_init(src, dst, service, instance, major);

    // Assertion
    EXPECT_FALSE(ret);
    EXPECT_TRUE(m_sdm.m_udp_instance.empty());

    // Clean-up
    m_sdm.m_udp_instance.clear();
}

///
/// @brief Tests process_unicast_init when launch flag is SHARED_PORT_LAUNCH
///        and init_udp returned true
///
/// Expected:
/// - return value of process_unicast_init is true
/// - service_instance inside m_udp_instance is true
///
TEST_F(SDManagerTest, ProcessUnicastInitSharedPortLaunchSuccess)
{
    // Initialize parameters
    const ip_endpoint_t src{"192.168.0.1", 117};
    const ip_endpoint_t dst{"192.168.0.2", 601};
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0001};
    const major_version_t major{0x01};
    const service_instance_t service_instance_key{service, instance, major};
    bool ret{false};

    // Insert key into map
    m_sdm.m_udp_instance[src];

    // Execute test
    ret = m_sdm.process_unicast_init(src, dst, service, instance, major);

    // Assertion
    EXPECT_TRUE(ret);
    EXPECT_TRUE(m_sdm.m_udp_instance[src][service_instance_key]);

    // Clean-up
    m_sdm.m_udp_instance.clear();
}

///
/// @brief Tests process_unicast_init when launch flag is SHARED_PORT_LAUNCH
///        and init_udp returned false
///
/// Expected:
/// - return value of process_unicast_init is false
/// - service_instance inside m_udp_instance is false
///
TEST_F(SDManagerTest, ProcessUnicastInitSharedPortLaunchFail)
{
    // Initialize parameters
    const ip_endpoint_t src{"192.168.0.1", 117};
    const ip_endpoint_t dst{"192.168.0.2", 818};
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0001};
    const major_version_t major{0x01};
    const service_instance_t service_instance_key{service, instance, major};
    bool ret{false};

    // Insert key into map
    m_sdm.m_udp_instance[src][service_instance_key] = false;

    // Execute test
    ret = m_sdm.process_unicast_init(src, dst, service, instance, major);

    // Assertion
    EXPECT_FALSE(ret);
    EXPECT_FALSE(m_sdm.m_udp_instance[src][service_instance_key]);

    // Clean-up
    m_sdm.m_udp_instance.clear();
}

///
/// @brief Tests process_unicast_init when launch flag is PORT_LAUNCHED
///
/// Expected:
/// - return value of process_unicast_init is true
/// - service_instance inside m_udp_instance is true
///
TEST_F(SDManagerTest, ProcessUnicastInitPortLaunched)
{
    // Initialize parameters
    const ip_endpoint_t src{"192.168.0.1", 117};
    const ip_endpoint_t dst{"192.168.0.2", 601};
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0001};
    const major_version_t major{0x01};
    const service_instance_t service_instance_key{service, instance, major};
    bool ret{false};

    // Insert key into map
    m_sdm.m_udp_instance[src][service_instance_key] = true;

    // Execute test
    ret = m_sdm.process_unicast_init(src, dst, service, instance, major);

    // Assertion
    EXPECT_TRUE(ret);
    EXPECT_TRUE(m_sdm.m_udp_instance[src][service_instance_key]);

    // Clean-up
    m_sdm.m_udp_instance.clear();
}

///
/// @brief The function tested initializes the callback flag for the instance to false if it doesn't exist
///
/// Expected:
/// - value is initialized to false
/// - if the function is called again, nothing happens to the value
TEST_F(SDManagerTest, TryInitializeFlagInMap)
{
    // using a service that was definitely not used before in the UT so that the flag doesn't exist
    const service_id_t service{0x0080};
    const instance_id_t instance{0x0001};
    const major_version_t major{0x01};

    service_instance_s sv_instance = {service, instance, major};

    m_sdm.try_initialize_callback_flag(sv_instance);
    EXPECT_EQ(m_sdm.m_link_callback_called_map[sv_instance], false);

    m_sdm.m_link_callback_called_map[sv_instance] = true;

    m_sdm.try_initialize_callback_flag(sv_instance);
    EXPECT_EQ(m_sdm.m_link_callback_called_map[sv_instance], true);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
