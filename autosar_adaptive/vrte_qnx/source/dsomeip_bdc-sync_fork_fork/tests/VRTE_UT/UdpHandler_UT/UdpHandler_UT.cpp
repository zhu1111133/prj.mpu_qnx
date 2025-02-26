#include "udp_communicator.h"

#include "gtest/gtest.h"
#define private public
#include "udp_handler.h"
#undef private

#ifdef _QNX_
#    include <dlfcn.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
thread_pool m_thr_pool;
bool udp_rx_flag;
bool get_initial_state;
bool set_socket_rx_buffer_size_called;
bool set_socket_ipv4_ttl_called;
bool set_socket_ipv4_multicast_ttl_called;
bool set_socket_vlan_priority_called;
bool set_socket_multicast_if_called;

namespace testing
{
class UdpHandlerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        udp_rx_flag                          = false;
        get_initial_state                    = true;
        set_socket_rx_buffer_size_called     = false;
        set_socket_ipv4_ttl_called           = false;
        set_socket_ipv4_multicast_ttl_called = false;
        set_socket_vlan_priority_called      = false;
        set_socket_multicast_if_called       = false;
    }

    virtual void TearDown() override
    {
        if (!m_thr_pool.is_empty())
        {
            m_thr_pool.stop();
        }

        while (!(m_thr_pool.is_empty()))
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        m_thr_pool.reset_pool_size();
    }
};

///
/// @brief Tests that a new socket with socket type e_socket_type::UDP will be initialized once
/// previous key is deleted.
///
/// Expected:
/// - 1st and 2nd init_udp() call is successful
/// - service_instance[0] matches the initialized service_instance
///
TEST_F(UdpHandlerTest, InitUdpUnicastExistingSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance1{0x0063, 0x0013, 0x01};
    const service_instance_t service_instance2{0x0064, 0x0014, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{false};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize socket
    result = udp_handler_ptr->init_udp(src, dst, service_instance1, socket_type, multicast, share_port, is_sd);
    EXPECT_TRUE(result);
    EXPECT_EQ(udp_handler_ptr->m_udp_info_map[src].service_instances[0], service_instance1);

    // Add thread for erasing recently added map value
    std::thread erase_key_thread([udp_handler_ptr, src]() {
        // ensure that the 2nd init_udp() will be called first
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        // delete the key from the 1st init_udp
        {
            std::unique_lock<std::mutex> lock(udp_handler_ptr->m_udp_map_mutex);
            udp_handler_ptr->m_udp_info_map.erase(src);
            udp_handler_ptr->m_udp_socket_cv.notify_all();
        }
    });

    // Execute Test
    result = udp_handler_ptr->init_udp(src, dst, service_instance2, socket_type, multicast, share_port, is_sd);
    EXPECT_TRUE(result);
    EXPECT_EQ(udp_handler_ptr->m_udp_info_map[src].service_instances[0], service_instance2);

    // Join erase_key_thread
    erase_key_thread.join();
}

//
/// @brief Tests the behavior of manage_socket()
/// when waiting for unsuccessful polling mechanism for bind_socket
///
/// Expected:
/// - result is equal to 0
///
TEST_F(UdpHandlerTest, ManageSocketPollingOverBindFail)
{
    // Initialize variables
    int result = 0; 
    const ara::core::String interface{"eth"};
    // // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    ip_endpoint_t endpoint{"192.168.0.1", 902};
    socket_op_timeout_s timeout_polling_t{std::chrono::milliseconds(200), std::chrono::milliseconds(10)};
    udp_handler_ptr->m_cfg_mgr.m_aa_config->m_sock_polling_timeout = timeout_polling_t;
    result = udp_handler_ptr->manage_socket(endpoint, interface, e_socket_type::UDP, timeout_polling_t);

    EXPECT_EQ(-1, result);
}

//
/// @brief Tests the behavior of manage_socket()
/// when waiting for successful polling mechanism for bind_socket
///
/// Expected:
/// - result is equal to 0
///
TEST_F(UdpHandlerTest, ManageSocketPollingOverBindSuccess)
{
    // Initialize variables
    int result = 0;
    
    ip_endpoint_t endpoint_s{"192.168.1.10", 143};
    // timeout pre-expired, no need to retry, we just reset bind_poll_state.
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(0), std::chrono::milliseconds(10)};   
    const ara::core::String interface{"eth"};
    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    result = udp_handler_ptr->manage_socket(endpoint_s, interface, e_socket_type::UDP, timeout_polling_s);

    ip_endpoint_t endpoint{"192.168.0.1", 118};
    socket_op_timeout_s timeout_polling_t{std::chrono::milliseconds(200), std::chrono::milliseconds(10)};
    udp_handler_ptr->m_cfg_mgr.m_aa_config->m_sock_polling_timeout = timeout_polling_t;
    result = udp_handler_ptr->manage_socket(endpoint, interface, e_socket_type::UDP, timeout_polling_t);

    EXPECT_EQ(0, result);
}

///
/// @brief Tests that UDP connection is not initialized
/// when shared_port is true but no info with same endpoint is registered
///
/// Expected:
/// - init_udp results is FALSE
///
/// This test case is DISABLED
/// Reason: Currently there is no checking in init_udp of existing endpoints
///         before adding a shared port endpoint
///
TEST_F(UdpHandlerTest, DISABLED_InitUDPShareportNoExistingSameEndpoint)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{true};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    // This should return false since there is no registered info with same endpoint yet
    // or the map is still empty
    EXPECT_FALSE(result);
}

///
/// @brief Tests that UDP connection is successfully initialized
/// when shared_port is true with different service instance
///
/// Expected:
/// - init_udp results is TRUE
///
TEST_F(UdpHandlerTest, InitUDPShareportDiffServiceInstance)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01}, second_svc_instance{0x0064, 0x0014, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool first_init_port{false}, share_port{true};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize socket
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, first_init_port, is_sd);
    EXPECT_TRUE(result);
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, second_svc_instance, socket_type, multicast, share_port, is_sd);
    EXPECT_TRUE(result);

    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));
}

///
/// @brief Tests that UDP connection is successfully initialized
/// when shared_port is true with same endpoint and service instance
///
/// Expected:
/// - init_udp results is TRUE
/// - get_socket_type is equal to e_socket_type::UNKNOWN
///
TEST_F(UdpHandlerTest, InitUDPShareportSameEndpointAndServiceInstance)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool first_init_port{false}, share_port{true};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize socket
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, first_init_port, is_sd);
    EXPECT_TRUE(result);
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);
    EXPECT_TRUE(result);

    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));
}

///
/// @brief Tests that e_socket_type::UDP is successfully initialized when the socket info
/// provided is valid
///
/// Expected:
/// - init_udp results is TRUE
/// - get_socket_type is equal to e_socket_type::UDP
///
TEST_F(UdpHandlerTest, InitUdpUdpValidSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{false};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_TRUE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));
}

///
/// @brief Tests that e_socket_type::UDP is not initialized when the socket info
/// provided is invalid
///
/// Expected:
/// - init_udp results is FALSE
/// - get_socket_type is equal to e_socket_type::UNKNOWN
///
TEST_F(UdpHandlerTest, InitUdpUdpInvalidSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"", 0}, dst{"", 0}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{false};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_FALSE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UNKNOWN, udp_handler_ptr->get_socket_type(src));
}

///
/// @brief Tests that e_socket_type::UDP_MULTICAST is successfully initialized when the socket info
/// provided is valid
///
/// Expected:
/// - init_udp results is TRUE
/// - get_socket_type is equal to e_socket_type::UDP_MULTICAST
///
TEST_F(UdpHandlerTest, InitUdpUdpMulticastValidSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"224.244.224.245", 5002};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP_MULTICAST};
    const bool share_port{false};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_TRUE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP_MULTICAST, udp_handler_ptr->get_socket_type(multicast));
}

///
/// @brief Tests that e_socket_type::UDP_MULTICAST is not initialized when the socket info
/// provided is invalid
///
/// Expected:
/// - init_udp results is FALSE
/// - get_socket_type is equal to e_socket_type::UNKNOWN
///
TEST_F(UdpHandlerTest, InitUdpUdpMulticastInvalidSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"", 0}, dst{"", 0}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP_MULTICAST};
    const bool share_port{false};
    const bool is_sd{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_FALSE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UNKNOWN, udp_handler_ptr->get_socket_type(multicast));
}

///
/// @brief Tests that e_socket_type::UDP is successfully initialized when triggered from SD
/// and the socket info provided is valid
///
/// Expected:
/// - init_udp results is TRUE
/// - get_socket_type is equal to e_socket_type::UDP
/// - m_interface_map is not empty
///
TEST_F(UdpHandlerTest, InitUdpSDValidSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{false};
    const bool is_sd{true};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_TRUE(udp_handler_ptr->m_udp_communicator->m_interface_map.empty());

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_TRUE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));

    EXPECT_FALSE(udp_handler_ptr->m_udp_communicator->m_interface_map.empty());
}

///
/// @brief Tests that e_socket_type::UDP_MULTICAST is successfully initialized
/// when triggered from SD and the socket info provided is valid
/// Expected:
/// - init_udp results is TRUE
/// - get_socket_type is equal to e_socket_type::UDP_MULTICAST
/// - m_interface_map is not empty
///
TEST_F(UdpHandlerTest, InitUdpSDMulticastValidSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"224.244.224.245", 5002};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP_MULTICAST};
    const bool share_port{false};
    const bool is_sd{true};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_TRUE(udp_handler_ptr->m_udp_communicator->m_interface_map.empty());

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_TRUE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP_MULTICAST, udp_handler_ptr->get_socket_type(multicast));

    EXPECT_FALSE(udp_handler_ptr->m_udp_communicator->m_interface_map.empty());
}

///
/// @brief Tests that e_socket_type::UDP is successfully initialized when triggered from SD
/// and the socket info provided is valid but add_interface_name() returned false
///
/// Expected:
/// - init_udp results is TRUE
/// - get_socket_type is equal to e_socket_type::UDP
///
TEST_F(UdpHandlerTest, InitUdpSDInterfaceNameNotAdded)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 818}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{false};
    const bool is_sd{true};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port, is_sd);

    EXPECT_TRUE(result);
    // Get socket for an address in the map
    EXPECT_EQ(e_socket_type::UDP, udp_handler_ptr->get_socket_type(src));
}

///
/// @brief Tests that e_socket_type::UNKNOWN is returned by get_socket_type when an address not existing in the map is
/// passed as a parameter
///
/// Expected:
/// - return_socket_type is equal to e_socket_type::UNKNOWN
///
TEST_F(UdpHandlerTest, GetSocketTypeEndpointNotExisting)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600};
    e_socket_type return_socket_type{e_socket_type::UDP};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Get socket for an address which does not exist in the map
    return_socket_type = udp_handler_ptr->get_socket_type(src);

    // Expect that socket type is unknown
    EXPECT_EQ(e_socket_type::UNKNOWN, return_socket_type);
}

///
/// @brief Tests that two udp_rx_queue_entry_s pointers are initialized correctly
///
/// Expected:
/// - udp_rx_queue_entry_s pointer member values are same with values used in initialization
///
TEST_F(UdpHandlerTest, UdpRxQueueEntryStructInitializedCorrectly)
{
    // Test Parameters
    ip_endpoint_t src{"1.1.1.1", 22};
    ip_endpoint_t dst{"1.1.1.2", 23};
    ara::core::Vector<uint8_t> data{10, 20, 30};

    // Empty struct
    udp_rx_queue_entry_ptr_t udp_rx_queue_entry_ptr = std::make_shared<udp_rx_queue_entry_s>();
    // Expect that members are not set
    EXPECT_EQ(udp_rx_queue_entry_ptr->src, ip_endpoint_t("", 0));
    EXPECT_EQ(udp_rx_queue_entry_ptr->dst, ip_endpoint_t("", 0));
    EXPECT_TRUE(udp_rx_queue_entry_ptr->data.empty());

    // Initialized struct
    udp_rx_queue_entry_ptr = std::make_shared<udp_rx_queue_entry_s>(src, dst, data);

    // Expect that members of two structs are equal
    EXPECT_EQ(udp_rx_queue_entry_ptr->src, src);
    EXPECT_EQ(udp_rx_queue_entry_ptr->dst, dst);
    EXPECT_EQ(udp_rx_queue_entry_ptr->data, data);
}

///
/// @brief Tests that e_socket_type::UDP receives rx_message when length is equal to zero
///
/// Expected:
/// - init_udp results is TRUE
///
TEST_F(UdpHandlerTest, RxMessageUdpZeroLength)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};
    const bool share_port{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    udp_handler_ptr->m_udp_communicator->set_rx_stub([=]() {
        udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
        udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    });

    // Initialize Threads
    m_thr_pool.set_max_size(2);

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port);

    EXPECT_TRUE(result);

    // Clean up code
    udp_handler_ptr->stop();
}

///
/// @brief Tests that e_socket_type::UDP_MULTICAST receives rx_message when length is equal to zero
///
/// Expected:
/// - init_udp results is TRUE
///
TEST_F(UdpHandlerTest, RxMessageUdpMulticastZeroLength)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"224.244.224.245", 5002};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP_MULTICAST};
    const bool share_port{false};
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    udp_handler_ptr->m_udp_communicator->set_rx_stub([=]() {
        udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
        udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    });

    // Initialize Threads
    m_thr_pool.set_max_size(2);

    // Execute test
    result = udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port);

    EXPECT_TRUE(result);

    // Clean up code
    udp_handler_ptr->stop();
}

///
/// @brief Tests reception of message when message handler is not set
///
/// Expected:
/// - no segfault should occur
///
TEST_F(UdpHandlerTest, RxMessageMessageHandlerNotSet)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.1", 8000};
    const ara::core::Vector<uint8_t> rx_msg;

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test
    EXPECT_NO_THROW(udp_handler_ptr->notify_someip_handler(src, dst, rx_msg));
}

///
/// @brief Test sending of message using UDP
///        socket type
///
/// Expected:
/// - result is equal to true
///
TEST_F(UdpHandlerTest, SendMessageUdpSocket)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const ip_endpoint_t multicast{"224.244.224.245", 5002};
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::UDP;
    const bool share_port{false};
    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize socket
    udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port);

    // Execute test
    result = udp_handler_ptr->send_message(std::move(tx_msg), src, dst);

    // Expect that send_message returns true
    EXPECT_TRUE(result);
}

///
/// @brief Test sending of message using UDP_MULTICAST
///        socket type
///
/// Expected:
/// - result is equal to false
///
TEST_F(UdpHandlerTest, SendMessageUdpMulticastSocket)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const ip_endpoint_t multicast{"224.244.224.245", 5002};
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::UDP_MULTICAST;
    const bool share_port{false};
    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize socket
    udp_handler_ptr->init_udp(src, dst, service_instance, socket_type, multicast, share_port);

    // Execute test
    result = udp_handler_ptr->send_message(std::move(tx_msg), multicast, dst);

    // Expect that send_message returns true
    EXPECT_TRUE(result);
}

///
/// @brief Test sending of message when socket is
///        uninitialized
///
/// Expected:
/// - result is equal to false
///
TEST_F(UdpHandlerTest, SendMessageUninitializedSocket)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    ara::core::Vector<uint8_t> tx_msg = {
        0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x0c, // Length
        0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
        0x06, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x09, 0x10, 0x0a, 0x0b  // Payload
    };
    bool result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Execute test without initializing socket
    result = udp_handler_ptr->send_message(std::move(tx_msg), src, dst);

    // Expect that send_message returns true
    EXPECT_FALSE(result);
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized SD
/// connection is closed
///
/// Expected:
/// - close_connection_result is equal to TRUE
/// - delete_handler_port is equal to 2600
/// - delete_handler_addr is equal to "192.168.1.10"
///
TEST_F(UdpHandlerTest, CloseConnectionUdpFromSD)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const bool sd_close{true};
    bool close_connection_result{false}, delete_handler_invoked{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr     = std::make_shared<udp_handler>();
    udp_handler_ptr->m_udp_info_map[src].socket_type = e_socket_type::UDP;

    // Set variables which will contain info from delete handler
    int delete_handler_port{0};
    ara::core::String delete_handler_addr{""};

    // Set delete handler
    udp_handler_ptr->set_delete_handler([&delete_handler_port,
                                         &delete_handler_addr,
                                         &delete_handler_invoked](bool, int port, const ara::core::String& addr) {
        delete_handler_port    = port;
        delete_handler_addr    = addr;
        delete_handler_invoked = true;
    });

    // Set flags to skip waiting
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    close_connection_result = udp_handler_ptr->close_connection(src.first, src.second, sd_close, service_id, instance_id);

    while (!delete_handler_invoked)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that close_connection succeeded and delete handler was successfully called
    EXPECT_TRUE(close_connection_result);
    EXPECT_EQ(delete_handler_addr, src.first);
    EXPECT_EQ(delete_handler_port, src.second);
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized SD
/// connection is closed and socket_type is UDP_MULTICAST
///
/// Expected:
/// - close_connection_result is equal to TRUE
/// - delete_handler_port is equal to 6000
/// - delete_handler_addr is equal to "224.244.224.245"
///
TEST_F(UdpHandlerTest, CloseConnectionUdpFromSDMulticast)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const bool sd_close{true};
    bool close_connection_result{false}, delete_handler_invoked{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr     = std::make_shared<udp_handler>();
    udp_handler_ptr->m_udp_info_map[src].socket_type = e_socket_type::UDP_MULTICAST;

    // Set variables which will contain info from delete handler
    int delete_handler_port{0};
    ara::core::String delete_handler_addr{""};

    // Set delete handler
    udp_handler_ptr->set_delete_handler([&delete_handler_port,
                                         &delete_handler_addr,
                                         &delete_handler_invoked](bool, int port, const ara::core::String& addr) {
        delete_handler_port    = port;
        delete_handler_addr    = addr;
        delete_handler_invoked = true;
    });

    // Set flags to skip waiting
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    close_connection_result = udp_handler_ptr->close_connection(src.first, src.second, sd_close, service_id, instance_id);

    while (!delete_handler_invoked)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that close_connection succeeded and delete handler was successfully called
    EXPECT_TRUE(close_connection_result);
    EXPECT_EQ(delete_handler_addr, src.first);
    EXPECT_EQ(delete_handler_port, src.second);
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized
/// UDP_MULTICAST connection is closed
///
/// Expected:
/// - close_connection_result is equal to TRUE
/// - delete_handler_port is equal to 6000
/// - delete_handler_addr is equal to "224.244.224.245"
///
TEST_F(UdpHandlerTest, CloseConnectionUdpMulticast)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major};
    const ip_endpoint_t src{"224.244.224.245", 6000};
    const bool sd_close{false};
    const e_socket_type socket_type{e_socket_type::UDP_MULTICAST};
    bool close_connection_result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Set variables which will contain info from delete handler
    int delete_handler_port{0};
    ara::core::String delete_handler_addr{""};

    // Set delete handler
    udp_handler_ptr->set_delete_handler(
        [&delete_handler_port, &delete_handler_addr](bool, int port, const ara::core::String& addr) {
            delete_handler_port = port;
            delete_handler_addr = addr;
        });

    // Initialize udp map
    udp_handler_ptr->m_udp_info_map[src].socket_type = socket_type;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(service_instance);

    // Set flags to skip waiting
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    close_connection_result = udp_handler_ptr->close_connection(src.first, src.second, sd_close, service_id, instance_id);

    // Expect that close_connection succeeded and delete handler was successfully called
    EXPECT_TRUE(close_connection_result);
    EXPECT_EQ(delete_handler_addr, src.first);
    EXPECT_EQ(delete_handler_port, src.second);
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is not called when an initialized SD connection
/// is closed but the delete handler was not set
///
/// Expected:
/// - close_connection_result is equal to TRUE
/// - close_connection does not throw an exception
///
TEST_F(UdpHandlerTest, CloseConnectionDeleteHandlerNotSet)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major};
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const bool sd_close{true};
    const e_socket_type socket_type{e_socket_type::UDP};
    bool close_connection_result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize udp map
    udp_handler_ptr->m_udp_info_map[src].socket_type = socket_type;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(service_instance);

    // Set flags to skip waiting
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    EXPECT_NO_THROW({
        close_connection_result = udp_handler_ptr->close_connection(src.first,
                                                                    src.second,
                                                                    sd_close,
                                                                    service_id,
                                                                    instance_id);
    });

    // Expect that close_connection succeeded
    EXPECT_TRUE(close_connection_result);
}

///
/// @brief Tests that close_connection returns FALSE when closing an uninitialized connection
///
/// Expected:
/// - close_connection_result is equal to FALSE
///
TEST_F(UdpHandlerTest, CloseConnectionNotInitialized)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const ip_endpoint_t multicast{"224.244.224.245", 6000};
    const bool sd_close{true};
    bool close_connection_result{true};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Trigger close connection
    close_connection_result = udp_handler_ptr->close_connection(src.first, src.second, sd_close, service_id, instance_id);

    // Expect that close_connection succeeded and delete handler was not called
    EXPECT_FALSE(close_connection_result);
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized SD
/// connection is closed even if the service no longer exists in the map
///
/// Expected:
/// - close_connection_result is equal to TRUE
/// - delete_handler_port is equal to 2600
/// - delete_handler_addr is equal to "192.168.1.10"
///
TEST_F(UdpHandlerTest, CloseConnectionNotExistingService)
{
    // Test Parameters
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const service_id_t invalid_service_id{0x0064};
    const instance_id_t invalid_instance_id{0x0014};
    const service_instance_t service_instance = service_instance_t{service_id, instance_id, major};
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const bool sd_close{true};
    const e_socket_type socket_type{e_socket_type::UDP};
    bool close_connection_result{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Set variables which will contain info from delete handler
    int delete_handler_port{0};
    ara::core::String delete_handler_addr{""};

    // Set delete handler
    udp_handler_ptr->set_delete_handler(
        [&delete_handler_port, &delete_handler_addr](bool, int port, const ara::core::String& addr) {
            delete_handler_port = port;
            delete_handler_addr = addr;
        });

    // Initialize udp map
    udp_handler_ptr->m_udp_info_map[src].socket_type = socket_type;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(service_instance);

    // Set flags to skip waiting
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    close_connection_result = udp_handler_ptr->close_connection(src.first,
                                                                src.second,
                                                                sd_close,
                                                                invalid_service_id,
                                                                invalid_instance_id);

    // Expect that close_connection succeeded and delete handler was successfully called
    EXPECT_TRUE(close_connection_result);
    EXPECT_EQ(delete_handler_addr, src.first);
    EXPECT_EQ(delete_handler_port, src.second);
}

///
/// @brief Tests that monitoring thread is not invoked when there are no
///        threads available
///
/// Expected:
/// - link_state_handler is not invoked
///
TEST_F(UdpHandlerTest, StartMonitorThreadExpired)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 601};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    bool callback_invoked{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 601;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(service_instance);

    udp_handler_ptr->set_link_state_handler(
        [&](const service_instance_t, e_link_state_type) { callback_invoked = true; });

    // Execute tests
    EXPECT_NO_THROW(udp_handler_ptr->start_monitor_thread(src));

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Test monitor_link_state when link_state is changed to
///        E_LINK_UP
///
/// Expected:
/// - link state handler is invoked
/// - service_instance values are updated
/// - link state is set to E_LINK_UP
///
TEST_F(UdpHandlerTest, MonitorLinkStateChangedToLinkUp)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 601};
    const service_instance_t expected_service_instance{0x0001, 0x0002, 0x01};
    bool callback_invoked{false};
    e_link_state_type link_state{e_link_state_type::E_LINK_UNKNOWN};
    service_instance_t service_instance{0x0000, 0x0000, 0x00};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 601;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(expected_service_instance);

    // Register link state handler
    udp_handler_ptr->set_link_state_handler([&](const service_instance_t s_instance, e_link_state_type l_state) {
        callback_invoked = true;
        service_instance = s_instance;
        link_state       = l_state;
    });

    // Create thread to stop monitor thread
    std::thread stop_monitoring([&]() {
        // wait for link state to be invoked
        while (!callback_invoked)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        // stop monitor thread
        udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    });

    // Execute tests
    udp_handler_ptr->monitor_link_state(src);

    // Join stop_monitoring
    stop_monitoring.join();

    // Assertion
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(expected_service_instance, service_instance);
    EXPECT_EQ(e_link_state_type::E_LINK_UP, link_state);
}

///
/// @brief Test monitor_link_state when link_state is changed to
///        E_LINK_DOWN
///
/// Expected:
/// - link state handler is invoked
/// - service_instance values are updated
/// - link state is set to E_LINK_DOWN
///
TEST_F(UdpHandlerTest, MonitorLinkStateChangedToLinkDown)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 818};
    const service_instance_t expected_service_instance{0x0001, 0x0002, 0x01};
    bool callback_invoked{false};
    e_link_state_type link_state{e_link_state_type::E_LINK_UNKNOWN};
    service_instance_t service_instance{0x0000, 0x0000, 0x00};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 818;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(expected_service_instance);

    // Register link state handler
    udp_handler_ptr->set_link_state_handler([&](const service_instance_t s_instance, e_link_state_type l_state) {
        callback_invoked = true;
        service_instance = s_instance;
        link_state       = l_state;
    });

    // Create thread to stop monitor thread
    std::thread stop_monitoring([&]() {
        // wait for link state to be invoked
        while (!callback_invoked)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        // stop monitor thread
        udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    });

    // Execute tests
    udp_handler_ptr->monitor_link_state(src);

    // Join stop_monitoring
    stop_monitoring.join();

    // Assertion
    EXPECT_TRUE(callback_invoked);
    EXPECT_EQ(expected_service_instance, service_instance);
    EXPECT_EQ(e_link_state_type::E_LINK_DOWN, link_state);
}

///
/// @brief Test monitor_link_state when link_state is changed to
///        E_LINK_UNKNOWN
///
/// Expected:
/// - link state handler is not invoked
///
TEST_F(UdpHandlerTest, MonitorLinkStateChangedToLinkUnknown)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 999};
    const service_instance_t expected_service_instance{0x0001, 0x0002, 0x01};
    bool callback_invoked{false};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 999;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(expected_service_instance);

    // Register link state handler
    udp_handler_ptr->set_link_state_handler(
        [&](const service_instance_t, e_link_state_type) { callback_invoked = true; });

    // Create thread to stop monitor thread
    std::thread stop_monitoring([&]() {
        while (udp_handler_ptr->m_udp_communicator->m_get_if_name_invoke_count < 1)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }

        udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    });

    // Execute tests
    udp_handler_ptr->monitor_link_state(src);

    // Join stop threads
    stop_monitoring.join();

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Test monitor_link_state when link_state is not changed
///
/// Expected:
/// - link state handler is not invoked
///
TEST_F(UdpHandlerTest, MonitorLinkStateNotChanged)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 1000};
    const service_instance_t expected_service_instance{0x0001, 0x0002, 0x01};
    bool callback_invoked{false};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 1000;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(expected_service_instance);

    // Register link state handler
    udp_handler_ptr->set_link_state_handler(
        [&](const service_instance_t, e_link_state_type) { callback_invoked = true; });

    // Create thread to stop monitor thread
    std::thread stop_monitoring([&]() {
        while (udp_handler_ptr->m_udp_communicator->m_get_if_name_invoke_count < 1)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    });

    // Execute tests
    udp_handler_ptr->monitor_link_state(src);

    // Join stop threads
    stop_monitoring.join();

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Test monitor_link_state when m_udp_info_map
///        is empty
///
/// Expected:
/// - link state handler is not invoked
///
TEST_F(UdpHandlerTest, MonitorLinkStateMapIsEmpty)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 117};
    bool callback_invoked{false};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Register link state handler
    udp_handler_ptr->set_link_state_handler(
        [&](const service_instance_t, e_link_state_type) { callback_invoked = true; });

    // Execute tests
    udp_handler_ptr->monitor_link_state(src);

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Test monitor_link_state when link state handler is not registered
///
/// Expected:
/// - no exception is thrown when invoking monitor_link_state()
///
TEST_F(UdpHandlerTest, MonitorLinkStateHandlerNotRegistered)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 601};
    const service_instance_t expected_service_instance{0x0001, 0x0002, 0x01};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 601;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(expected_service_instance);

    // Create thread to stop monitor thread
    std::thread stop_monitoring([&]() {
        while (udp_handler_ptr->m_udp_communicator->m_get_if_name_invoke_count < 1)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    });

    // Execute tests
    EXPECT_NO_THROW(udp_handler_ptr->monitor_link_state(src));

    // Join stop_monitoring
    stop_monitoring.join();
}

///
/// @brief Test monitor_link_state when link_state is interface is not
///        found
///
/// Expected:
/// - link state handler is not invoked
///
TEST_F(UdpHandlerTest, MonitorLinkStateInterfaceNotFound)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 1001};
    const service_instance_t expected_service_instance{0x0001, 0x0002, 0x01};
    bool callback_invoked{false};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Insert socket into map
    udp_handler_ptr->m_udp_info_map[src].socket = 1001;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(expected_service_instance);

    // Register link state handler
    udp_handler_ptr->set_link_state_handler(
        [&](const service_instance_t, e_link_state_type) { callback_invoked = true; });

    // Create thread to stop monitor thread
    std::thread stop_monitoring([&]() {
        while (udp_handler_ptr->m_udp_communicator->m_get_if_name_invoke_count < 1)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    });

    // Execute tests
    udp_handler_ptr->monitor_link_state(src);

    // Join stop_monitoring
    stop_monitoring.join();

    // Assertion
    EXPECT_FALSE(callback_invoked);
}

///
/// @brief Tests process_send_message when socket type is invalid
///
/// Expected:
/// - is_processed is equal to FALSE
///
TEST_F(UdpHandlerTest, ProcessSendMessageInvalidSocket)
{
    // Initialize variables
    bool is_processed{true};
    ip_endpoint_t endpoint{"192.168.0.1", 1001};
    ara::core::Vector<uint8_t> msg{};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    auto itr                                     = udp_handler_ptr->m_udp_info_map.find(endpoint);
    is_processed = udp_handler_ptr->process_send_message(itr, e_socket_type::UNKNOWN, endpoint, msg);

    // Assertion
    EXPECT_FALSE(is_processed);
}

///
/// @brief Tests notify_someip_handler when m_msg_handler is set
///
/// Expected:
/// - No exception will be thrown
/// - Expected parameters will match actual parameters
///
TEST_F(UdpHandlerTest, NotifySomeipHandlerCbkSet)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.0.1", 1001};
    const ip_endpoint_t dst{"192.168.0.2", 1001};
    const ara::core::Vector<uint8_t> msg{10, 20};
    ara::core::Vector<uint8_t> actual_msg{};
    ip_endpoint_t actual_src, actual_dst;
    bool is_reliable = true;
    
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    udp_handler_ptr->set_msg_handler(
        [&actual_msg, &actual_src, &actual_dst, &is_reliable](const ip_endpoint_t& src,
                                                              const ip_endpoint_t& dst,
                                                              ara::core::Vector<uint8_t> data,
                                                              bool is_reliable_p) {
            actual_src  = src;
            actual_dst  = dst;
            actual_msg  = data;
            is_reliable = is_reliable_p;
        });

    EXPECT_NO_THROW(udp_handler_ptr->notify_someip_handler(src, dst, msg));
    EXPECT_EQ(src, actual_src);
    EXPECT_EQ(dst, actual_dst);
    EXPECT_EQ(msg, actual_msg);
    EXPECT_FALSE(is_reliable);
}

///
/// @brief Tests close_udp_connection when m_delete_handler is not set
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(UdpHandlerTest, CloseUdpConnectionCbkNotSet)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_NO_THROW(udp_handler_ptr->close_udp_connection(endpoint));
}

///
/// @brief Tests continue_processing when map is empty
///
/// Expected:
/// - No exception will be thrown
/// - is_socket_active is equal to FALSE
///
TEST_F(UdpHandlerTest, ContinueProcessingEmptyMap)
{
    // Initialize variables
    bool is_socket_active{true};
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_NO_THROW(is_socket_active = udp_handler_ptr->continue_processing(endpoint));

    // Assertion
    EXPECT_FALSE(is_socket_active);
}

///
/// @brief Tests poll_cbk when map is empty
///
/// Expected:
/// - No exception will be thrown
/// - map will remain empty, no issues will be caused by [] map operator
///
TEST_F(UdpHandlerTest, PollCbkEmptyMap)
{
    // Initialize variables
    const ara::core::String ip{"192.168.0.1"};
    const uint32_t port{1001};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_NO_THROW(udp_handler_ptr->poll_cbk(ip, port, ip, port));

    // Assertion
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map.empty());
}


///
/// @brief Tests the behavior of poll_cbk()
/// when socket type is UDP and m_udp_info_map is not empty
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(UdpHandlerTest, PollCbkProcessRxMessagesStopped)
{
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const ip_endpoint_t dst{"192.168.1.11", 8000};
    ip_endpoint_t tmp_dst;
    std::shared_ptr<udp_handler> m_udp_handler  = std::make_shared<udp_handler>();
    // Add socket resource to map
    m_udp_handler->m_udp_info_map[src].socket       = 1;
    m_udp_handler->m_udp_info_map[src].socket_type  = e_socket_type::UDP;
    m_udp_handler->m_udp_info_map[src].src_endpoint = src;
    m_udp_handler->m_udp_info_map[src].dst_endpoint = dst;

    const ara::core::Vector<uint8_t> message = {
            0x00, 0x64, 0x00, 0x01, // Message ID (Service ID/Method ID)
            0x00, 0x00, 0x00, 0x28, // Length
            0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
            0x17, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
            0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
            0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD
    };

    // Add message to queue
    auto rx_entry = std::make_shared<udp_rx_queue_entry_s>();
    rx_entry->data = std::move(message);
    rx_entry->src  = dst;
    rx_entry->dst  = src;
    m_udp_handler->m_udp_info_map[src].msg_queue.push(std::move(rx_entry));
  
     // Create thread to stop poll_cbk()
    std::thread stop([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        m_udp_handler->stop();
    });
   
    EXPECT_NO_THROW(m_udp_handler->poll_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second));
    stop.join();
}


///
/// @brief Tests the behavior of poll_cbk() 
/// when socket type is UDP, m_udp_info_map is not empty and stop_loop is true
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(UdpHandlerTest, PollCbkStopLoop)
{
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const ip_endpoint_t dst{"192.168.1.11", 8000};
    ip_endpoint_t tmp_dst;
    bool is_socket_active{true};
    std::shared_ptr<udp_handler> m_udp_handler  = std::make_shared<udp_handler>();
    // Add socket resource to map
    m_udp_handler->m_udp_info_map[src].stop_loop.store(false, std::memory_order_release);
    m_udp_handler->m_udp_info_map[src].socket       = 1;
    m_udp_handler->m_udp_info_map[src].socket_type  = e_socket_type::UDP;
    m_udp_handler->m_udp_info_map[src].src_endpoint = src;
    m_udp_handler->m_udp_info_map[src].dst_endpoint = dst;

    const ara::core::Vector<uint8_t> message = {
            0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
            0x00, 0x00, 0x00, 0x28, // Length
            0x00, 0x04, 0x00, 0x05, // Request ID (Client ID/Session ID)
            0x17, 0x07, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
            0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD,
            0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD, 0xAA, 0xBB, 0xCC, 0xDD
    };

    // Add message to queue
    auto rx_entry = std::make_shared<udp_rx_queue_entry_s>();
    rx_entry->data = std::move(message);
    rx_entry->src  = dst;
    rx_entry->dst  = src;
    m_udp_handler->m_udp_info_map[src].msg_queue.push(std::move(rx_entry));
  
     // Create thread to stop poll_cbk() when the continue_processing() function returns false
    std::thread stop_loop([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        m_udp_handler->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
        m_udp_handler->m_udp_info_map[src].start_process.notify_one();      
    });

    EXPECT_NO_THROW(m_udp_handler->poll_cbk(src.first, src.second, tmp_dst.first, tmp_dst.second));
    stop_loop.join();
}


///
/// @brief Tests receive_cbk when map is empty
///
/// Expected:
/// - No exception will be thrown
/// - map will remain empty, no issues will be caused by [] map operator
///
TEST_F(UdpHandlerTest, ReceiveCbkEmptyMap)
{
    // Initialize variables
    const ara::core::String ip{"192.168.0.1"};
    const uint32_t port{1001};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_NO_THROW(udp_handler_ptr->receive_cbk(ip, port, ip, port));

    // Assertion
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map.empty());
}

///
/// @brief Tests receive_cbk when stop_loop is true
///
/// Expected:
/// - stop_recv is set to true
///
TEST_F(UdpHandlerTest, ReceiveCbkStopLoop)
{
    // Initialize variables
    const ara::core::String ip{"192.168.0.1"};
    const uint32_t port{1001};
    const ip_endpoint_t key(ip, port);

    std::shared_ptr<udp_handler> udp_handler_ptr     = std::make_shared<udp_handler>();
    udp_handler_ptr->m_udp_info_map[key].socket_type = e_socket_type::UDP;
    udp_handler_ptr->m_udp_info_map[key].stop_loop.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[key].stop_recv.store(false, std::memory_order_release);
    udp_handler_ptr->receive_cbk(ip, port, ip, port);

    // Assertion
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map[key].stop_recv);
}

///
/// @brief Tests receive_cbk when received msg size is 0
///
/// Expected:
/// - m_udp_info_map becomes empty
///
TEST_F(UdpHandlerTest, RxMessageClientMsgSizeZero)
{
    // Initialize variables
    const ara::core::String ip{"192.168.0.1"};
    const uint32_t port{1001};
    const ip_endpoint_t key(ip, port);

    std::shared_ptr<udp_handler> udp_handler_ptr     = std::make_shared<udp_handler>();
    udp_handler_ptr->m_udp_info_map[key].socket_type = e_socket_type::UDP;
    udp_handler_ptr->m_udp_communicator->set_rx_stub([&]() {
        udp_handler_ptr->m_udp_info_map[key].stop_recv.store(true, std::memory_order_release);
        udp_handler_ptr->m_udp_info_map[key].stop_poll.store(true, std::memory_order_release);
    });

    udp_handler_ptr->receive_cbk(ip, port, ip, port);
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map.empty());
}

#ifdef _QNX_
///
/// @brief Tests the behavior of receive_cbk() when reserve function fails
///        
/// Expected:
/// - throw std::bad_alloc exception if UDP_MTU is greater than allocation limit 
///
TEST_F(UdpHandlerTest, ReceiveCbkBadAlloc)
{
    // Initialize variables
    const ara::core::String ip{"192.168.0.1"};
    const uint32_t port{1001};
    const ip_endpoint_t src(ip, port);

    std::shared_ptr<udp_handler> m_udp_handler     = std::make_shared<udp_handler>();
    m_udp_handler->m_udp_info_map[src].socket_type = e_socket_type::UDP;
    // Create thread to stop receive_cbk()
    std::thread stop_loop([&]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        m_udp_handler->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
        m_udp_handler->m_udp_info_map[src].start_process.notify_one();      
    });
    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(m_udp_handler->receive_cbk(ip, port, ip, port), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(m_udp_handler->receive_cbk(ip, port, ip, port););
    stop_loop.join();

}
#endif // _QNX_

///
/// @brief Tests process_rx_msg when map is empty
///
/// Expected:
/// - No exception will be thrown
/// - map will remain empty, no issues will be caused by [] map operator
///
TEST_F(UdpHandlerTest, ProcessRxMsgEmptyMap)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_NO_THROW(udp_handler_ptr->process_rx_msg(endpoint, endpoint));

    // Assertion
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map.empty());
}

///
/// @brief Tests process_rx_msg when queue is not empty
///
/// Expected:
/// - Queue is empty
/// - Handler for message is invoked
///
TEST_F(UdpHandlerTest, ProcessRxMsgQueueHasContent)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    bool msg_cbk_invoked{false};
    ara::core::Vector<uint8_t> data{10, 20, 30};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    udp_handler_ptr->set_msg_handler(
        [&msg_cbk_invoked](const ip_endpoint_t&, const ip_endpoint_t&, ara::core::Vector<uint8_t>, bool) {
            msg_cbk_invoked = true;
        });

    auto rx_entry  = std::make_shared<udp_rx_queue_entry_s>();
    rx_entry->data = std::move(data);
    udp_handler_ptr->m_udp_info_map[endpoint].msg_queue.push(std::move(rx_entry));
    udp_handler_ptr->m_udp_info_map[endpoint].stop_loop.store(false, std::memory_order_release);

    udp_handler_ptr->process_rx_msg(endpoint, endpoint);

    // Assertion
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map[endpoint].msg_queue.empty());
    EXPECT_TRUE(msg_cbk_invoked);
}

///
/// @brief Tests set_udp_socket_options when config is not found for AA
///
/// Expected:
/// - set_socket_rx_buffer_size is not called
///
TEST_F(UdpHandlerTest, SetUdpSocketOptionsAAConfigValueNotFound)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP, false);

    EXPECT_FALSE(set_socket_rx_buffer_size_called);
    EXPECT_FALSE(set_socket_ipv4_ttl_called);
    EXPECT_FALSE(set_socket_ipv4_multicast_ttl_called);
    EXPECT_FALSE(set_socket_vlan_priority_called);
}

///
/// @brief Tests set_udp_socket_options when config is not found for SD
///
/// Expected:
/// - set_socket_rx_buffer_size is not called
///
TEST_F(UdpHandlerTest, SetUdpSocketOptionsSDConfigValueNotFound)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP, true);

    EXPECT_FALSE(set_socket_rx_buffer_size_called);
    EXPECT_FALSE(set_socket_ipv4_ttl_called);
    EXPECT_FALSE(set_socket_ipv4_multicast_ttl_called);
    EXPECT_FALSE(set_socket_vlan_priority_called);
}

///
/// @brief Tests set_udp_socket_options when buffer len is valid and invalid for AA
///
/// Expected:
/// - set_socket_rx_buffer_size is called only when buffer len is valid
///
TEST_F(UdpHandlerTest, SetUdpSocketOptionsAAConfigRcvBufferTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const uint32_t valid_len{20}, invalid_len{0};
    const ara::core::Vector<uint32_t> buffer_len{invalid_len, valid_len};
    const ara::core::Vector<bool> is_called{false, true};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    so_addr_info key{false, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < buffer_len.size(); iter++)
    {
        udp_handler_ptr->m_cfg_mgr.m_aa_config->m_so_config[key].rcv_buffer = buffer_len[iter];
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UNKNOWN, false);
        EXPECT_EQ(is_called[iter], set_socket_rx_buffer_size_called);
    }
}

///
/// @brief Tests set_udp_socket_options when buffer len is valid and invalid for SD
///
/// Expected:
/// - set_socket_rx_buffer_size is called only when buffer len is valid
///
TEST_F(UdpHandlerTest, SetUdpSocketSDOptionsConfigRcvBufferTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const uint32_t valid_len{20}, invalid_len{0};
    const ara::core::Vector<uint32_t> buffer_len{invalid_len, valid_len};
    const ara::core::Vector<bool> is_called{false, true};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    so_addr_info key{false, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < buffer_len.size(); iter++)
    {
        udp_handler_ptr->m_cfg_mgr.m_sd_config->m_so_config[key].rcv_buffer = buffer_len[iter];
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UNKNOWN, true);
        EXPECT_EQ(is_called[iter], set_socket_rx_buffer_size_called);
    }
}

///
/// @brief Tests set_udp_socket_options when ipv4_ttl is set and not set for unicast and multicast socket type for AA
///
/// Expected:
/// - set_socket_ipv4_ttl is called only when socket type is unicast and ipv4 ttl value is set
///
TEST_F(UdpHandlerTest, SetUdpSocketOptionsAAConfigIpv4TtlTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};

    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    so_addr_info key{false, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        udp_handler_ptr->m_cfg_mgr.m_aa_config->m_so_config[key].ipv4_ttl.is_set = is_set[iter];

        // Test unicast socket type
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP, false);
        EXPECT_EQ(is_called[iter], set_socket_ipv4_ttl_called);
        EXPECT_EQ(is_called[iter], set_socket_ipv4_multicast_ttl_called);

        // Test multicast socket type
        set_socket_ipv4_ttl_called           = false;
        set_socket_ipv4_multicast_ttl_called = false;
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP_MULTICAST, false);
        EXPECT_FALSE(set_socket_ipv4_ttl_called);
        EXPECT_FALSE(set_socket_ipv4_multicast_ttl_called);
    }
}

///
/// @brief Tests set_udp_socket_options when ipv4_ttl is set and not set for unicast and multicast socket type for SD
///
/// Expected:
/// - set_socket_ipv4_ttl is called only when socket type is unicast and ipv4 ttl value is set
///
TEST_F(UdpHandlerTest, SetUdpSocketOptionsSDConfigIpv4TtlTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};

    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    so_addr_info key{false, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        udp_handler_ptr->m_cfg_mgr.m_sd_config->m_so_config[key].ipv4_ttl.is_set = is_set[iter];

        // Test unicast socket type
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP, true);
        EXPECT_EQ(is_called[iter], set_socket_ipv4_ttl_called);
        EXPECT_EQ(is_called[iter], set_socket_ipv4_multicast_ttl_called);

        // Test multicast socket type
        set_socket_ipv4_ttl_called           = false;
        set_socket_ipv4_multicast_ttl_called = false;
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP_MULTICAST, true);
        EXPECT_FALSE(set_socket_ipv4_ttl_called);
        EXPECT_FALSE(set_socket_ipv4_multicast_ttl_called);
    }
}

/// @addtogroup UdpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UdpHandler
///     :id: TS_UT_UdpHandler_SetUdpSocketOptionsAAPriorityTest
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests set_udp_socket_options for AA when priority is set and not set
///
///     **Expected Result:**
///
///     - set_socket_vlan_priority is called when priority is set
///
/// @endverbatim
TEST_F(UdpHandlerTest, SetUdpSocketOptionsAAPriorityTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    so_addr_info key{false, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        udp_handler_ptr->m_cfg_mgr.m_aa_config->m_so_config[key].priority.is_set = is_set[iter];
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP, false);
        EXPECT_EQ(is_called[iter], set_socket_vlan_priority_called);
    }
}

/// @addtogroup UdpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UdpHandler
///     :id: TS_UT_UdpHandler_SetUdpSocketOptionsSDPriorityTest
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests set_udp_socket_options for SD when priority is set and not set
///
///     **Expected Result:**
///
///     - set_socket_vlan_priority is called when priority is set
///
/// @endverbatim
TEST_F(UdpHandlerTest, SetUdpSocketOptionsSDPriorityTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    so_addr_info key{false, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        udp_handler_ptr->m_cfg_mgr.m_sd_config->m_so_config[key].priority.is_set = is_set[iter];
        udp_handler_ptr->set_udp_socket_options(endpoint, 1, e_socket_type::UDP, true);
        EXPECT_EQ(is_called[iter], set_socket_vlan_priority_called);
    }
}

/// @addtogroup UdpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UdpHandler
///     :id: TS_UT_UdpHandler_SetUdpSocketOptionsMulticastLoop
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests set_udp_socket_options for SD and AA
///
///     **Expected Result:**
///
///     - set_socket_multicast_if is called 
///
/// @endverbatim
TEST_F(UdpHandlerTest, SetUdpSocketOptionsMulticastLoop)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // socket type is UDP and is_sd True
    const e_socket_type socket_type{e_socket_type::UDP};
    udp_handler_ptr->set_udp_socket_options(endpoint, 1, socket_type, true);
    EXPECT_TRUE(set_socket_multicast_if_called);

    // socket type is UDP and is_sd False
    udp_handler_ptr->set_udp_socket_options(endpoint, 1, socket_type, false);
    EXPECT_TRUE(set_socket_multicast_if_called);

}

///
/// @brief Tests stop when flags are already set to true
///
/// Expected:
/// - delete_handler is invoked with correct src endpoints
///
TEST_F(UdpHandlerTest, StopWithStopFlagsTrue)
{
    // Initialize variables
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const e_socket_type socket_type{e_socket_type::UDP};

    int delete_handler_port{0};
    ara::core::String delete_handler_addr{""};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    udp_handler_ptr->set_delete_handler(
        [&delete_handler_port, &delete_handler_addr](bool, int port, const ara::core::String& addr) {
            delete_handler_port = port;
            delete_handler_addr = addr;
        });

    // Initialize udp map
    udp_handler_ptr->m_udp_info_map[src].socket_type = socket_type;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(service_instance);

    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr->stop();

    // Assertion
    EXPECT_EQ(delete_handler_addr, src.first);
    EXPECT_EQ(delete_handler_port, src.second);
}

///
/// @brief Tests start_monitor_thread when udp_handler object is expired
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(UdpHandlerTest, StartMonitorThreadUdpHandlerExpired)
{
    // Initialize
    const ip_endpoint_t src{"192.168.1.10", 601};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    udp_handler_ptr->m_udp_info_map[src].socket  = 601;
    udp_handler_ptr->m_udp_info_map[src].service_instances.emplace_back(service_instance);

    m_thr_pool.set_max_size(1);
    EXPECT_NO_THROW(udp_handler_ptr->start_monitor_thread(src));

    udp_handler_ptr->m_udp_info_map[src].stop_loop.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[src].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr.reset();
}

///
/// @brief Tests start_rx_thread when udp_handler object is expired
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(UdpHandlerTest, StartRxThreadUdpHandlerExpired)
{
    // Initialize
    const ip_endpoint_t endpoint{"192.168.1.10", 601};
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    m_thr_pool.set_max_size(2);
    EXPECT_NO_THROW(udp_handler_ptr->start_rx_thread(endpoint, endpoint));

    udp_handler_ptr->m_udp_info_map[endpoint].stop_loop.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[endpoint].stop_recv.store(true, std::memory_order_release);
    udp_handler_ptr->m_udp_info_map[endpoint].stop_poll.store(true, std::memory_order_release);
    udp_handler_ptr.reset();
}

///
/// @brief Tests notify_poll_cbk when received msg size > 0
///
/// Expected:
/// - Queue is not empty
/// - notify_poll_cbk return is false
///
TEST_F(UdpHandlerTest, NotifyPollCbkMsgNotEmpty)
{
    // Initialize variables
    const ara::core::String ip{"192.168.0.1"};
    const uint32_t port{1001};
    const ip_endpoint_t endpoint{ip, port};
    bool stop_flag{false};
    ara::core::Vector<uint8_t> data{10, 20, 30};

    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    EXPECT_TRUE(udp_handler_ptr->m_udp_info_map[endpoint].msg_queue.empty());

    stop_flag = udp_handler_ptr->notify_poll_cbk(data, endpoint, endpoint);

    // Assertion
    EXPECT_FALSE(udp_handler_ptr->m_udp_info_map[endpoint].msg_queue.empty());
    EXPECT_FALSE(stop_flag);
}

///
/// @brief Tests that process_closing returns FALSE when socket type of initialized connection is not UDP
///
/// Expected:
/// - success is equal to FALSE
///
TEST_F(UdpHandlerTest, ProcessClosingInvalidSocketTypes)
{
    // Test Parameters
    const service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};
    const ip_endpoint_t src{"192.168.1.10", 2600};
    const ara::core::Vector<e_socket_type> socket_types{e_socket_type::TCP_CLIENT, e_socket_type::TCP_SERVER};
    bool success{false};

    // Create local instance of udp_handler
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();
    auto itr                                     = udp_handler_ptr->m_udp_info_map.find(src);
    udp_handler_ptr->m_udp_info_map[src].service_instances.clear();

    // Iterate through invalid socket types
    for (uint8_t index = 0; static_cast<size_t>(index) < socket_types.size(); index++)
    {
        // Trigger close connection
        success = udp_handler_ptr->process_closing(src, service_instance, socket_types[index], true, itr);

        // Expect that process_closing did not succeed
        EXPECT_FALSE(success);
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
