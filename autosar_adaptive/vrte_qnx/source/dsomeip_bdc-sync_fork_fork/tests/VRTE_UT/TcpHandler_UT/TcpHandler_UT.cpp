//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright (c) 2021-2023 by DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gtest/gtest.h"

#define private public
#include "tcp_communicator.h"
#include "tcp_handler.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
thread_pool m_thr_pool;
bool set_socket_rx_buffer_size_called;
bool set_socket_ipv4_ttl_called;
bool set_socket_vlan_priority_called;
bool setsockopt_called;
bool is_tcp_info_map_deleted = false;
bool is_accept_socket_called = false;

namespace testing
{
ara::com::someip::vlans_element_s vlan_element;
class TcpHandlerTest : public ::testing::Test
{
protected:
    std::shared_ptr<tcp_handler> m_tcp_handler;
    virtual void SetUp() override
    {
        m_tcp_handler                    = std::make_shared<tcp_handler>();
        set_socket_rx_buffer_size_called = false;
        set_socket_ipv4_ttl_called       = false;
        set_socket_vlan_priority_called  = false;
        setsockopt_called                = false;
    }

    virtual void TearDown() override
    {
        // stop thread pool if thread pool size > 0
        if (!m_thr_pool.is_empty())
        {
            m_thr_pool.stop();
        }

        // sleep until all threads are stopped
        while (!m_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        m_thr_pool.reset_pool_size();
        m_tcp_handler.reset();
    }
};

///
/// @brief Test initialization of tcp_handler when
///        share_port is true
///
/// Expected:
/// - result is equal to true
///
#if 0
TEST_F(TcpHandlerTest, InitTcpSharePort)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_SERVER;
    const bool share_port           = true;
    bool result                     = false;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns true
    EXPECT_TRUE(result);
}
#endif
///
/// @brief Tests that a new socket with socket type e_socket_type::TCP_CLIENT will be initialized once
/// previous key is deleted.
///
/// Expected:
/// - 1st and 2nd init_tcp() call is successful
/// - service_instance[0] matches the initialized service_instance
///
TEST_F(TcpHandlerTest, InitTcpExistingSocket)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.0.1", 117}, dst{"192.168.0.2", 601};
    const service_instance_t service_instance1{0x0063, 0x0013, 0x01};
    const service_instance_t service_instance2{0x0064, 0x0014, 0x01};
    const e_socket_type socket_type{e_socket_type::TCP_CLIENT};
    const bool share_port{false};
    bool result{false};

    // Initialize socket
    result = m_tcp_handler->init_tcp(src, dst, service_instance1, socket_type, share_port);
    EXPECT_TRUE(result);
    EXPECT_EQ(m_tcp_handler->m_tcp_info_map[src].service_instances[0].first, service_instance1);

    // Add thread for erasing recently added map value
    std::thread erase_key_thread([this, src]() {
        // ensure that the 2nd init_tcp() will be called first
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        // delete the key from the 1st init_tcp
        {
            std::unique_lock<std::mutex> lock(m_tcp_handler->m_tcp_map_mutex);
            m_tcp_handler->m_tcp_info_map.erase(src);
            m_tcp_handler->m_tcp_socket_cv.notify_all();
        }
    });

    // Execute Test
    result = m_tcp_handler->init_tcp(src, dst, service_instance2, socket_type, share_port);
    EXPECT_TRUE(result);
    EXPECT_EQ(m_tcp_handler->m_tcp_info_map[src].service_instances[0].first, service_instance2);

    // Join erase_key_thread
    erase_key_thread.join();
}

///
/// @brief Tests the behavior of init_tcp() and set_tcp_info()
/// when shared_port is true with different service instance
///
/// Expected:
/// - init_tcp results is TRUE
///
TEST_F(TcpHandlerTest, InitTCPShareportDiffServiceInstance)
{
    // Test Parameters
    const ip_endpoint_t src{"192.168.1.10", 2600}, dst{"192.168.1.20", 5001}, multicast{"", 0};
    const service_instance_t service_instance{0x0063, 0x0013, 0x01}, second_svc_instance{0x0064, 0x0014, 0x01};
    const e_socket_type socket_type{e_socket_type::TCP_SERVER};
    const bool first_init_port{false}, share_port{true};
    bool result{false};

    // Create local instance of tcp_handler
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();

    result = tcp_handler_ptr->init_tcp(src, dst, service_instance, socket_type, share_port);
    EXPECT_TRUE(result);

    result = tcp_handler_ptr->init_tcp(src, dst, second_svc_instance, socket_type, share_port);
    EXPECT_TRUE(result);

}

///
/// @brief Test initialization of tcp_handler when
///        socket type is TCP_SERVER
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpHandlerTest, InitTcpTcpServerSocketType)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_SERVER;
    const bool share_port           = false;
    bool result                     = false;

    // Initialize thread pool
    m_thr_pool.set_max_size(3);

    // Set connection update handler
    m_tcp_handler->set_connection_update_handler([](ip_endpoint_t, ip_endpoint_t, bool) {});

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns true
    EXPECT_TRUE(result);

    // Clean-up
    {
        std::lock_guard<std::mutex> lock(m_tcp_handler->m_tcp_info_map[src].msg_mutex[dst]);
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    }
    m_tcp_handler->m_tcp_info_map[src].start_process[dst].notify_one();
}

///
/// @brief Test initialization of tcp_handler when
///        socket type is TCP_SERVER and no thread is
///        available
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpHandlerTest, InitTcpTcpServerSocketTypeNoThread)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_SERVER;
    const bool share_port           = false;
    bool result                     = false;

    m_thr_pool.set_max_size(0, 0);

    // Set connection update handler
    m_tcp_handler->set_connection_update_handler([](ip_endpoint_t, ip_endpoint_t, bool) {});

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns true
    EXPECT_TRUE(result);
}

///
/// @brief Test initialization of tcp_handler when
///        socket type is TCP_CLIENT
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpHandlerTest, InitTcpTcpClientSocketType)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.1.1", 117);
    const ip_endpoint_t dst("192.168.1.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_CLIENT;
    const bool share_port           = false;
    bool result                     = false;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns true
    EXPECT_TRUE(result);
}

///
/// @brief Test failure of initialization of tcp_handler when
///        socket type is TCP_CLIENT because create_socket()
///        returned abnormal value.
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpHandlerTest, InitTcpTcpSocketTypeCreateSocketFailed)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 901);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_CLIENT;
    const bool share_port           = false;
    bool result                     = true;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns false
    EXPECT_FALSE(result);
}

///
/// @brief Test failure of initialization of tcp_handler when
///        socket type is TCP_CLIENT because bind_socket()
///        returned abnormal value.
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpHandlerTest, InitTcpTcpSocketTypeBindSocketFailed)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 902);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_CLIENT;
    const bool share_port           = false;
    bool result                     = true;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns false
    EXPECT_FALSE(result);
}

///
/// @brief Test failure of initialization of tcp_handler when
///        socket type is TCP_SERVER because listento_socket()
///        returned abnormal value.
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpHandlerTest, InitTcpTcpSocketTypeListenToSocketFailed)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 903);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_SERVER;
    const bool share_port           = false;
    bool result                     = true;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns false
    EXPECT_FALSE(result);
}

///
/// @brief Test failure of initialization of tcp_handler when
///        socket type is TCP_CLIENT because connect_socket()
///        returned abnormal value.
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpHandlerTest, InitTcpTcpSocketTypeConnectSocketFailed)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 904);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::TCP_CLIENT;
    const bool share_port           = false;
    bool result                     = true;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns false
    EXPECT_FALSE(result);
}

///
/// @brief Test failure of initialization of tcp_handler when
///        socket type is UDP_MULTICAST
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpHandlerTest, InitTcpUdpMulticastSocketType)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::UDP_MULTICAST;
    const bool share_port           = false;
    bool result                     = true;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns false
    EXPECT_FALSE(result);
}

///
/// @brief Test failure of initialization of tcp_handler when
///        socket type is UNKNOWN
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpHandlerTest, InitTcpUnknownSocketType)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type = e_socket_type::UNKNOWN;
    const bool share_port           = false;
    bool result                     = true;

    // Execute test
    result = m_tcp_handler->init_tcp(src, dst, service_instance, socket_type, share_port);

    // Expect that init_tcp returns false
    EXPECT_FALSE(result);
}

///
/// @brief Test get_client_count when endpoints does
///        not exist
///
/// Expected:
/// - result of get_client_count is greater than 0
TEST_F(TcpHandlerTest, GetClientCountEndpointsDoesNotExist)
{
    // Test Parameters
    const ip_endpoint_t src("192.168.0.1", 117);
    int client_count                = 0;
    const int expected_client_count = 0;

    // Execute test
    client_count = m_tcp_handler->get_client_count(src);

    // Expect that get_client_count is equal to 0
    EXPECT_EQ(client_count, expected_client_count);
}

///
/// @brief Tests set_tcp_socket_options when config is not found
///
/// Expected:
/// - set_socket_rx_buffer_size is not called
/// - set_socket_ipv4_ttl is not called
/// - set_socket_vlan_priority is not called
///
TEST_F(TcpHandlerTest, SetTcpSocketOptionsConfigValueNotFound)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    m_tcp_handler->set_tcp_socket_options(endpoint, 1);

    EXPECT_FALSE(set_socket_rx_buffer_size_called);
    EXPECT_FALSE(set_socket_ipv4_ttl_called);
    EXPECT_FALSE(set_socket_vlan_priority_called);
}

///
/// @brief Tests set_tcp_socket_options when buffer length specified are valid and invalid
///
/// Expected:
/// - set_socket_rx_buffer is called only when buffer length is valid
///
TEST_F(TcpHandlerTest, SetTcpSocketOptionsConfigRxBufferLenTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const ara::core::Vector<uint32_t> buffer_len{0, 20};
    const ara::core::Vector<bool> is_called{false, true};

    so_addr_info key{true, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < buffer_len.size(); iter++)
    {
        m_tcp_handler->m_cfg_mgr.m_aa_config->m_so_config[key].rcv_buffer = buffer_len[iter];
        m_tcp_handler->set_tcp_socket_options(endpoint, 1);
        EXPECT_EQ(is_called[iter], set_socket_rx_buffer_size_called);
    }
}

///
/// @brief Tests set_tcp_socket_options when ipv4_ttl are set and not set for unicast and multicast socket type
///
/// Expected:
/// - set_socket_ipv4_ttl is called only when socket type is unicast and ipv4 ttl value is set
///
TEST_F(TcpHandlerTest, SetTcpSocketOptionsConfigIpv4TtlTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};

    so_addr_info key{true, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        m_tcp_handler->m_cfg_mgr.m_aa_config->m_so_config[key].ipv4_ttl.is_set = is_set[iter];

        m_tcp_handler->set_tcp_socket_options(endpoint, 1);
        EXPECT_EQ(is_called[iter], set_socket_ipv4_ttl_called);
    }
}

/// @addtogroup TcpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TcpHandler
///     :id: TS_UT_TcpHandler_SetTcpSocketOptionsPriorityTest
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests set_tcp_socket_options when priority is set and not set
///
///     **Expected Result:**
///
///     - set_socket_vlan_priority is called when priority is set
///
/// @endverbatim
TEST_F(TcpHandlerTest, SetTcpSocketOptionsPriorityTest)
{
    // Initialize variables
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};

    so_addr_info key{true, endpoint.second, endpoint.first, e_socket_type::UNKNOWN};

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        m_tcp_handler->m_cfg_mgr.m_aa_config->m_so_config[key].priority.is_set = is_set[iter];

        m_tcp_handler->set_tcp_socket_options(endpoint, 1);
        EXPECT_EQ(is_called[iter], set_socket_vlan_priority_called);
    }
}

/// @addtogroup TcpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TcpHandler
///     :id: TS_UT_TcpHandler_SetTcpSocketKeepAliveSuccess
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00002
///
///     **Test Case:**
///
///     Tests set_tcp_socket_keep_alive when keep_alive is OFF and ON
///
///     **Expected Result:**
///
///     - setsockopt is not called when keep_alive is OFF
///     - setsockopt is called when keep_alive is ON
///     - errno is equal to 0
///
/// @endverbatim
TEST_F(TcpHandlerTest, SetTcpSocketKeepAliveSuccess)
{
    // Initialize variables
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const ara::core::Vector<bool> is_set{false, true};
    const ara::core::Vector<bool> is_called{false, true};
    const int socket_fd{1};
    errno = 0;

    auto service_config           = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_config->service_id    = {0x0063};
    service_config->instance_id   = {0x0013};
    service_config->major_version = {0x01};
    service_config->vlans.push_back(vlan_element);

    for (size_t iter = 0; iter < is_set.size(); iter++)
    {
        service_config->vlans[0].keep_alive.enable                         = is_set[iter];
        m_tcp_handler->m_cfg_mgr.m_aa_config->m_services[service_instance] = service_config;

        m_tcp_handler->set_tcp_socket_keep_alive(socket_fd, service_instance);
        EXPECT_EQ(is_called[iter], setsockopt_called);
    }
    EXPECT_EQ(0, errno);
}

/// @addtogroup TcpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TcpHandler
///     :id: TS_UT_TcpHandler_SetTcpSocketKeepAliveFail
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00002
///
///     **Test Case:**
///
///     Tests that set_tcp_socket_keep_alive fails if fd is < 0
///
///     **Expected Result:**
///
///     - errno is not equal to 0
///
/// @endverbatim
TEST_F(TcpHandlerTest, SetTcpSocketKeepAliveFail)
{
    // Initialize variables
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    const int socket_fd{-1}; // a value < 0 will result into failure for setsockopt() stub
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub

    auto service_config = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_config->vlans.push_back(vlan_element);
    service_config->service_id                                         = {0x0063};
    service_config->instance_id                                        = {0x0013};
    service_config->major_version                                      = {0x01};
    service_config->vlans[0].keep_alive.enable                         = true;
    m_tcp_handler->m_cfg_mgr.m_aa_config->m_services[service_instance] = service_config;

    m_tcp_handler->set_tcp_socket_keep_alive(socket_fd, service_instance);
    EXPECT_NE(0, errno);
}

/// @addtogroup TcpHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TcpHandler
///     :id: TS_UT_TcpHandler_StrErrorFail
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00002
///
///     **Test Case:**
///
///     Tests that strerror_r() raises an error if setsockopt() stub returns an invalid error number
///
///     **Expected Result:**
///
///     - errno is not equal to 0
///
/// @endverbatim
TEST_F(TcpHandlerTest, StrErrorFail)
{
    // Initialize variables
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    errno = 0; // set errno to 0 at the start of case to detect if any error will occur in setsockopt() stub
    const int socket_fd{0}; // a value == 0 causes the setsockopt() stub to return an invalid error number

    auto service_config = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_config->vlans.push_back(vlan_element);
    service_config->service_id                                         = {0x0063};
    service_config->instance_id                                        = {0x0013};
    service_config->major_version                                      = {0x01};
    service_config->vlans[0].keep_alive.enable                         = true;
    m_tcp_handler->m_cfg_mgr.m_aa_config->m_services[service_instance] = service_config;

    m_tcp_handler->set_tcp_socket_keep_alive(socket_fd, service_instance);
    EXPECT_NE(0, errno);
}

///
/// @brief Tests the behavior of manage_socket()
/// when using invalid socket type
///
/// Expected:
/// - result is not equal to 0
///
TEST_F(TcpHandlerTest, ManageSocketInvalidType)
{
    // Initialize variables
    int result = 0;
    const ip_endpoint_t endpoint{"192.168.0.1", 1001};
    result = m_tcp_handler->manage_socket(endpoint, endpoint, e_socket_type::UNKNOWN);

    EXPECT_NE(0, result);
}

///
/// @brief Tests the behavior of manage_socket()
/// when waiting for client polling over connect
///
/// Expected:
/// - result is not equal to 0
///
TEST_F(TcpHandlerTest, ManageSocketPollingOverConnectSuccess)
{
    // Initialize variables
    int result = 0;

    ip_endpoint_t endpoint_s{"192.168.1.10", 149};
    int sock_fd{5};
    // timeout pre-expired, no need to retry, we just reset connect_poll_state.
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(0), std::chrono::milliseconds(10)};
    m_tcp_handler->m_cfg_mgr.m_aa_config->m_sock_polling_timeout = timeout_polling_s;   
    result = m_tcp_handler->connect_client_socket(endpoint_s, endpoint_s, sock_fd, timeout_polling_s);


    ip_endpoint_t endpoint{"192.168.0.1", 119};
    socket_op_timeout_s timeout_polling_t{std::chrono::milliseconds(200), std::chrono::milliseconds(10)};
    m_tcp_handler->m_cfg_mgr.m_aa_config->m_sock_polling_timeout = timeout_polling_t;
    result = m_tcp_handler->manage_socket(endpoint, endpoint, e_socket_type::TCP_CLIENT);

    EXPECT_EQ(119, result);
}

///
/// @brief Tests the behavior of manage_socket()
/// when waiting for successful polling mechanism for bind_socket
///
/// Expected:
/// - result is not equal to 0
///
TEST_F(TcpHandlerTest, ManageSocketPollingOverBindSuccess)
{
    // Initialize variables
    int result = 0;
    
    ip_endpoint_t endpoint_s{"192.168.1.10", 143};
    int sock_fd{5};
    // timeout pre-expired, no need to retry, we just reset bind_poll_state.
    socket_op_timeout_s timeout_polling_s{std::chrono::milliseconds(0), std::chrono::milliseconds(10)};
    m_tcp_handler->m_cfg_mgr.m_aa_config->m_sock_polling_timeout = timeout_polling_s;   
    result = m_tcp_handler->connect_client_socket(endpoint_s, endpoint_s, sock_fd, timeout_polling_s);

    ip_endpoint_t endpoint{"192.168.0.1", 118};
    socket_op_timeout_s timeout_polling_t{std::chrono::milliseconds(200), std::chrono::milliseconds(10)};
    m_tcp_handler->m_cfg_mgr.m_aa_config->m_sock_polling_timeout = timeout_polling_t;
    result = m_tcp_handler->manage_socket(endpoint, endpoint, e_socket_type::TCP_CLIENT);

    EXPECT_EQ(118, result);
}


///
/// @brief Tests the behavior of manage_socket()
/// when server fails to create socket
///
/// Expected:
/// - result is not equal to 0
///
TEST_F(TcpHandlerTest, ManageSocketServerFailToCreateSocket)
{
    // Initialize variables
    int result = 0;
    const ip_endpoint_t endpoint{"192.168.0.1", 901};
    result = m_tcp_handler->manage_socket(endpoint, endpoint, e_socket_type::TCP_SERVER);

    EXPECT_NE(0, result);
}

class TcpClosingTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        src     = std::make_pair("192.168.1.10", 6001);
        dst     = std::make_pair("192.168.1.20", 6002);
        tmp_dst = std::make_pair("", 0);

        m_tcp_handler                                 = std::make_shared<tcp_handler>();
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;

        // Add socket resource to map
        {
            std::lock_guard<std::mutex> lock(m_tcp_handler->m_tcp_info_map[src].msg_mutex[dst]);
            m_tcp_handler->m_tcp_info_map[src].stop_loop.store(false, std::memory_order_release);
        }
        {
            std::lock_guard<std::mutex> rcv_lock(m_tcp_handler->m_tcp_info_map[src].rcv_mutex[dst]);
            m_tcp_handler->m_tcp_info_map[src].stop_recv.store(false, std::memory_order_release);
            m_tcp_handler->m_tcp_info_map[src].stop_poll.store(false, std::memory_order_release);
        }
        m_tcp_handler->m_tcp_info_map[src].socket       = 1;
        m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_CLIENT;
        m_tcp_handler->m_tcp_info_map[src].src_endpoint = src;
        m_tcp_handler->m_tcp_info_map[src].dst_endpoint = dst;
        m_tcp_handler->m_tcp_info_map[src]
            .service_instances.emplace_back(service_instance_t{service_id, instance_id, major}, true);
    }

    void TearDown() override
    {
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;
        m_tcp_handler.reset();
    }

    ip_endpoint_t src;
    ip_endpoint_t dst;
    ip_endpoint_t tmp_dst;
    std::shared_ptr<tcp_handler> m_tcp_handler;

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
};

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized SD
/// connection is closed
///
/// Expected:
/// - result is equal to TRUE
/// - del_handler_params is value is correct
///
TEST_F(TcpClosingTest, CloseConnectionTcpClientFromSD)
{
    // Test Parameters
    const bool sd_close{true};
    bool result{false};

    // Set variables which will contain info from delete handler
    std::tuple<bool, int, ara::core::String> del_handler_params;
    bool del_handler_invoked = false;

    // Set delete handler
    m_tcp_handler->set_delete_handler(
        [&del_handler_params, &del_handler_invoked](bool status, int port, ara::core::String addr) {
            del_handler_params  = std::make_tuple(status, port, addr);
            del_handler_invoked = true;
        });

    // Set flags to skip waiting
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    result = m_tcp_handler->close_connection(src.first, src.second, dst, sd_close, service_id, instance_id);

    while (!del_handler_invoked)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that close_connection succeeded and delete handler was successfully called
    EXPECT_TRUE(result);
    EXPECT_EQ(del_handler_params, std::make_tuple(true, src.second, src.first));
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is not called when an initialized SD connection
/// is closed but the delete handler was not set
///
/// Expected:
/// - result is equal to TRUE
///
TEST_F(TcpClosingTest, CloseConnectionDeleteHandlerNotSet)
{
    // Test Parameters
    const bool sd_close{true};
    bool result{false};

    // Set flags to skip waiting
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    result = m_tcp_handler->close_connection(src.first, src.second, dst, sd_close, service_id, instance_id);

    // Expect that close_connection succeeded
    EXPECT_TRUE(result);
}

///
/// @brief Tests that close_connection returns FALSE when closing an uninitialized connection
///
/// Expected:
/// - result is equal to FALSE
///
TEST_F(TcpClosingTest, CloseConnectionNotInitialized)
{
    // Test Parameters
    const bool sd_close{true};
    bool result{false};

    // Set flags to skip waiting
    m_tcp_handler->m_tcp_info_map.clear();

    // Trigger close connection
    result = m_tcp_handler->close_connection(src.first, src.second, dst, sd_close, service_id, instance_id);

    // Expect that close_connection failed
    EXPECT_FALSE(result);
}

///
/// @brief Tests that close_connection returns FALSE when socket type of initialized connection is not TCP
///
/// Expected:
/// - result is equal to FALSE
///
TEST_F(TcpClosingTest, CloseConnectionInvalidSocketTypes)
{
    // Test Parameters
    const bool sd_close{true};
    const ara::core::Vector<e_socket_type> socket_types{e_socket_type::UDP_MULTICAST, e_socket_type::UDP};

    // Iterate through invalid socket types
    for (size_t idx = 0; idx < socket_types.size(); idx++)
    {
        bool result{false};

        m_tcp_handler->m_tcp_info_map[src].socket_type = socket_types[idx];

        // Trigger close connection
        result = m_tcp_handler->close_connection(src.first, src.second, dst, sd_close, service_id, instance_id);

        // Expect that close_connection failed
        EXPECT_FALSE(result);
    }
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized SD
/// connection is closed even if the service no longer exists in the map
///
/// Expected:
/// - result is equal to TRUE
/// - del_handler_params is value is correct
///
TEST_F(TcpClosingTest, CloseConnectionNotExistingService)
{
    // Test Parameters
    const service_id_t invalid_service_id{0x0064};
    const instance_id_t invalid_instance_id{0x0014};
    const bool sd_close{true};
    bool result{false};

    // Set variables which will contain info from delete handler
    std::tuple<bool, int, ara::core::String> del_handler_params;
    bool del_handler_invoked = false;

    // Set delete handler
    m_tcp_handler->set_delete_handler(
        [&del_handler_params, &del_handler_invoked](bool status, int port, ara::core::String addr) {
            del_handler_params  = std::make_tuple(status, port, addr);
            del_handler_invoked = true;
        });

    // Set flags to skip waiting
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);

    // Trigger close connection
    result = m_tcp_handler
                 ->close_connection(src.first, src.second, dst, sd_close, invalid_service_id, invalid_instance_id);

    while (!del_handler_invoked)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that close_connection succeeded and delete handler was successfully called
    EXPECT_TRUE(result);
    EXPECT_EQ(del_handler_params, std::make_tuple(true, src.second, src.first));
}

///
/// @brief Tests that close_connection returns TRUE and delete handler is successfully called when an initialized TCP
/// server is closed
///
/// Expected:
/// - client_count is equal to 0
/// - del_handler_params is value is correct
/// - conn_handler_params is value is correct
/// - m_tcp_info_map is empty
///
TEST_F(TcpClosingTest, CloseConnectionTcpServer)
{
    // Update socket resource to map
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[dst]    = std::make_pair(1, false);
    m_tcp_handler->m_tcp_info_map[src].service_instances[0]
        = std::make_pair(service_instance_t{service_id, instance_id, major}, false);

    std::tuple<bool, int, ara::core::String> del_handler_params;
    std::tuple<ip_endpoint_t, ip_endpoint_t, bool> conn_handler_params;
    bool del_handler_invoked  = false;
    bool conn_handler_invoked = false;

    // Set delete handler
    m_tcp_handler->set_delete_handler(
        [&del_handler_params, &del_handler_invoked](bool status, int port, ara::core::String addr) {
            del_handler_params  = std::make_tuple(status, port, addr);
            del_handler_invoked = true;
        });

    m_tcp_handler->set_connection_update_handler(
        [&conn_handler_params, &conn_handler_invoked](ip_endpoint_t src, ip_endpoint_t dst, bool status) {
            conn_handler_params  = std::make_tuple(src, dst, status);
            conn_handler_invoked = true;
        });

    m_tcp_handler->close_connection(src.first, src.second, dst, false);
    while (!del_handler_invoked || !conn_handler_invoked)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    auto client_count = m_tcp_handler->get_client_count(src);
    EXPECT_EQ(client_count, 0);

    EXPECT_EQ(del_handler_params, std::make_tuple(true, src.second, src.first));
    EXPECT_EQ(conn_handler_params, std::make_tuple(src, dst, false));
    EXPECT_TRUE(m_tcp_handler->m_tcp_info_map.empty());
}

///
/// @brief Tests that delete handler is successfully called when initialized
/// connections for 2 services are closed
///
/// Expected:
/// - del_handler_params is value is correct
///
TEST_F(TcpClosingTest, CloseConnectionMultipleServiceInstances)
{
    // Test Parameters
    const service_id_t service_ids[2] = {service_id, 0x0064};
    std::vector<std::tuple<bool, int, ara::core::String>> del_handler_params;

    // Add another service instance and set flags to skip wait
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src]
        .service_instances.emplace_back(service_instance_t{service_ids[1], instance_id, major}, true);
    EXPECT_EQ(m_tcp_handler->m_tcp_info_map[src].service_instances.size(), 2);

    // Set delete handler
    m_tcp_handler->set_delete_handler([&del_handler_params](bool status, int port, ara::core::String addr) {
        del_handler_params.push_back(std::make_tuple(status, port, addr));
    });

    m_tcp_handler->close_connection(src.first, src.second, dst, false);
    while (del_handler_params.size() < 2)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    // Expect that close_connection succeeded by checking that delete handler was successfully called
    for (uint8_t service_idx = 0; service_idx < 2; service_idx++)
    {
        EXPECT_EQ(del_handler_params[service_idx], std::make_tuple(true, src.second, src.first));
    }
}

///
/// @brief Tests that close_connection returns TRUE when 2 client endpoints are
/// closed for a server and connection_update_handler has updated the status of
/// the connection correctly
///
/// Expected:
/// - result is true
/// - conn_handler_params is value is correct
///
TEST_F(TcpClosingTest, CloseConnectionServiceAvailableMultipleFds)
{
    const uint8_t client_count{2};
    const ip_endpoint_t dst_endpoints[client_count]{{"192.168.0.2", 298}, {"192.168.0.3", 299}};
    const int fd_values[client_count]{20, 21};
    const bool sd_close{false};

    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;

    for (uint8_t client_idx = 0; client_idx < client_count; client_idx++)
    {
        m_tcp_handler->m_tcp_info_map[src].fds[dst_endpoints[client_idx]] = std::make_pair(fd_values[client_idx], false);
    }

    std::tuple<ip_endpoint_t, ip_endpoint_t, bool> conn_handler_params;
    m_tcp_handler->set_connection_update_handler(
        [&conn_handler_params](ip_endpoint_t src, ip_endpoint_t dst, bool status) {
            conn_handler_params = std::make_tuple(src, dst, status);
        });

    for (uint8_t client_idx = 0; client_idx < client_count; client_idx++)
    {
        // Invoke close connection
        bool result = m_tcp_handler->close_connection(src.first, src.second, dst_endpoints[client_idx], sd_close);

        // Expect that connection update handler was called and close connection was successful
        EXPECT_TRUE(result);
        EXPECT_EQ(conn_handler_params, std::make_tuple(src, dst_endpoints[client_idx], false));
    }
}

///
/// @brief Tests that close_connection returns TRUE when a server is connected to 2 endpoints and 1 endpoint connection
/// is attempted to be closed when
///
/// Expected:
/// - result is true
/// - conn_handler_params is value is correct
///
TEST_F(TcpClosingTest, CloseConnectionServiceNotAvailableWithMultipleFds)
{
    const uint8_t client_count{2};
    const ip_endpoint_t dst_endpoints[client_count]{{"192.168.0.2", 298}, {"192.168.0.3", 299}};
    const int fd_values[client_count]{20, 21};
    const bool sd_close{false};

    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].service_instances[0]
        = std::make_pair(service_instance_t{service_id, instance_id, major}, false);

    for (uint8_t client_idx = 0; client_idx < client_count; client_idx++)
    {
        m_tcp_handler->m_tcp_info_map[src].fds[dst_endpoints[client_idx]] = std::make_pair(fd_values[client_idx], false);
    }

    std::tuple<ip_endpoint_t, ip_endpoint_t, bool> conn_handler_params;
    m_tcp_handler->set_connection_update_handler(
        [&conn_handler_params](ip_endpoint_t src, ip_endpoint_t dst, bool status) {
            conn_handler_params = std::make_tuple(src, dst, status);
        });

    // Invoke close connection
    bool result = m_tcp_handler->close_connection(src.first, src.second, dst_endpoints[0], sd_close);

    // Expect that connection update handler was called and close connection was successful
    EXPECT_TRUE(result);
    EXPECT_EQ(conn_handler_params, std::make_tuple(src, dst_endpoints[0], false));
}

///
/// @brief Tests stop_service_instance when source endpoint ip and service instance are initialize in init_tcp
///
/// Expected:
/// - No exception will be thrown by stop service instance
/// - Service instance entry in m_tcp_info_map is set to false
///
TEST_F(TcpClosingTest, StopServiceInstanceEndpointServiceInstanceExist)
{
    EXPECT_NO_THROW(m_tcp_handler->stop_service_instance(src, service_instance_t{service_id, instance_id, major}));
    EXPECT_FALSE(m_tcp_handler->m_tcp_info_map[src].service_instances[0].second);
}

///
/// @brief Tests stop_service_instance when source endpoint ip is unknown
///
/// Expected:
/// - No exception will be thrown by stop service instance
/// - Existing service instance entry in m_tcp_info_map is not changed
///
TEST_F(TcpClosingTest, StopServiceInstanceUnknowSourceEndpoint)
{
    const ip_endpoint_t unknown_src("192.168.1.1", 117);
    EXPECT_NO_THROW(
        m_tcp_handler->stop_service_instance(unknown_src, service_instance_t{service_id, instance_id, major}));
    EXPECT_TRUE(m_tcp_handler->m_tcp_info_map[src].service_instances[0].second);
}

///
/// @brief Tests stop_service_instance when service instance is unknown
///
/// Expected:
/// - No exception will be thrown by stop service instance
/// - Existing service instance entry in m_tcp_info_map still exists
///
TEST_F(TcpClosingTest, StopServiceInstanceUnknownServiceInstance)
{
    EXPECT_NO_THROW(m_tcp_handler->stop_service_instance(src, service_instance_t{0x0001, 0x0001, major}));
    EXPECT_FALSE(m_tcp_handler->m_tcp_info_map[src].service_instances.empty());
}

///
/// @brief Tests that stop() will not throw exception when socket is initialized
///
/// Expected:
/// - No exception will be thrown by stop
/// - get_client_count is equal to 0
///
/// This test case is DISABLED
/// Reason: When stop() is called with socket initialization, client fds is unable
///         to erase in the close_peer_connections. This cause client count to have
///         value of greater than 0.
///
TEST_F(TcpHandlerTest, DISABLED_StopSocketInitialized)
{
    // Test Parameterss
    const ip_endpoint_t src("192.168.0.1", 117);
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{1, 2, 1};
    const e_socket_type socket_type{e_socket_type::TCP_SERVER};
    const bool share_port{false};
    bool result{false}, socket_initialized{false};

    m_thr_pool.set_max_size(3, 0);

    // Create local instance of tcp_handler
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();

    // Set connection update handler
    tcp_handler_ptr->set_connection_update_handler([&socket_initialized](ip_endpoint_t, ip_endpoint_t, bool connected) {
        if (connected)
        {
            socket_initialized = true;
        }
    });

    // Initialize TCP map
    result = tcp_handler_ptr->init_tcp(src, dst, service_instance, socket_type, share_port);
    EXPECT_TRUE(result);

    // Delay for socket initialization
    while (!socket_initialized)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }

    // Execute test
    EXPECT_NO_THROW(tcp_handler_ptr->stop());

    // Check if client does not exist
    EXPECT_EQ(tcp_handler_ptr->get_client_count(src), 0);
}

/////
/// @brief Tests that stop() will not throw exception when no socket is initialized
///
/// Expected:
/// - No exception will be thrown by stop
/// - msg_handler_invoked is equal to true
///
/// This test case is DISABLED
/// Reason: When stop() is called without socket initialization, tcp_communicator::stop()
///         is also invoked. Invoking of tcp_communicator::stop() is unnecessary because
///         it is only used to stop reception and transmission of TCP messages in order to
///         exit loop when stop() is called while retry is ongoing in tcp_communicator.
///
TEST_F(TcpHandlerTest, DISABLED_StopSocketNotInitialized)
{
    bool is_stop_invoked{false};
    std::shared_ptr<tcp_handler> tcp_handler_ptr           = std::make_shared<tcp_handler>();
    std::shared_ptr<tcp_communicator> tcp_communicator_ptr = std::make_shared<tcp_communicator>();

    tcp_communicator_ptr->set_stop_handler_stub([&is_stop_invoked](bool is_invoked) { is_stop_invoked = true; });

    // Execute test
    EXPECT_NO_THROW(tcp_handler_ptr->stop());

    // Check if tcp_communicator::stop() is invoked
    EXPECT_FALSE(is_stop_invoked);
}

///
/// @brief Tests that close_listen_socket will return false if source endpoint being closed was not initialized
///
/// Expected:
/// - close_listen_socket_success is equal to FALSE
///
TEST_F(TcpClosingTest, CloseListenSocketNotInitialized)
{
    bool result{true};

    m_tcp_handler->m_tcp_info_map.clear();
    result = m_tcp_handler->close_listen_socket(src, dst);

    // Expect that close_listen_socket returns false
    EXPECT_FALSE(result);
}

///
/// @brief Tests that the return value of close_listen_socket is correct
/// TCP Server should return false for close_listen_socket when close_socket returns a value != 0
/// Additionally, it checks that m_tcp_info map information for the src_endpoint is deleted if m_stopped = false when
/// close_listen_socket was called
///
/// Expected:
/// - close_listen_socket_result for TCP Server is equal to FALSE
/// - m_tcp_info_map.count(src_endpoint) is equal to 0
///
///
TEST_F(TcpHandlerTest, CloseListenSocketCloseSocketFail)
{
    // Test Parameters
    const ip_endpoint_t src_endpoint{"192.168.1.10", 8039};
    const ip_endpoint_t dst_endpoint{"192.168.1.20", 4900};

    bool close_listen_socket_result{false};

    // Create local instance of tcp_handler
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();

    // Initialize tcp info map data
    tcp_handler_ptr->m_tcp_info_map[src_endpoint].socket      = 8;
    tcp_handler_ptr->m_tcp_info_map[src_endpoint].socket_type = e_socket_type::TCP_SERVER;
    tcp_handler_ptr->m_tcp_info_map[src_endpoint].stop_recv.store(false, std::memory_order_release);

    // Will set stop_recv and stop_poll to true so that close_listen_socket can proceed
    std::thread stop_recv_thread([&tcp_handler_ptr, &src_endpoint]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(400));
        tcp_handler_ptr->m_tcp_info_map[src_endpoint].stop_recv.store(true, std::memory_order_release);
        tcp_handler_ptr->m_tcp_info_map[src_endpoint].stop_poll.store(true, std::memory_order_release);
    });

    close_listen_socket_result = tcp_handler_ptr->close_listen_socket(src_endpoint, dst_endpoint);

    // Join stop_recv thread
    while (!stop_recv_thread.joinable())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    stop_recv_thread.join();

    // Expect that close_listen_socket failed and src_endpoint info is deleted from m_tcp_info_map
    EXPECT_FALSE(close_listen_socket_result);
    EXPECT_EQ(tcp_handler_ptr->m_tcp_info_map.count(src_endpoint), 0);

    // Clean-up
    tcp_handler_ptr->stop();
}

///
/// @brief Test closing of server when no socket was initialized
///
/// Expected:
/// - close_server will return false
///
TEST_F(TcpClosingTest, CloseServerUninitializedSocket)
{
    bool result = true;

    m_tcp_handler->m_tcp_info_map.clear();
    result = m_tcp_handler->close_server(src);
    EXPECT_FALSE(result);
}

///
/// @brief Test closing of server when close_socket() returns
///        abnormal value
///
/// Expected:
/// - result is equal to false
/// - m_tcp_info_map is not updated
///
TEST_F(TcpClosingTest, CloseServerCloseSocketFailed)
{
    bool result = true;

    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].socket      = 907;
    result                                         = m_tcp_handler->close_server(src);

    // Expect that close_server() returns false
    EXPECT_FALSE(result);
    EXPECT_FALSE(m_tcp_handler->m_tcp_info_map.empty());
}

///
/// @brief Test closing of server when socket type is invalid
///        e.g. TCP_CLIENT
///
/// Expected:
/// - result is equal to false
///
TEST_F(TcpClosingTest, CloseServerTcpClientType)
{
    bool result = true;

    result = m_tcp_handler->close_server(src);
    EXPECT_FALSE(result);
}

///
/// @brief Test closing of server when tcp_handler is not yet stopped.
///
/// Expected:
/// - result is equal to true
/// - m_tcp_info_map is updated
///
TEST_F(TcpClosingTest, CloseServerTcpHandlerNotStopped)
{
    bool result = true;

    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].socket      = 1;
    result                                         = m_tcp_handler->close_server(src);

    // Expect that close_server() returns false
    EXPECT_TRUE(result);
    EXPECT_TRUE(m_tcp_handler->m_tcp_info_map.empty());
}

///
/// @brief Test closing of server when tcp_handler is stopped
///
/// Expected:
/// - result is equal to true
///
TEST_F(TcpClosingTest, CloseServerTcpHandlerStopped)
{
    bool result = true;

    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].socket      = 1;
    m_tcp_handler->m_stopped                       = true;
    result                                         = m_tcp_handler->close_server(src);

    EXPECT_TRUE(result);
}

///
/// @brief Tests the behavior of close_peer_connection()
/// when map is empty
///
/// Expected:
/// - No exception will be thrown
/// - result is equal to 0
///
TEST_F(TcpClosingTest, ClosePeerConnectionEmptyMap)
{
    int result = -1;
    m_tcp_handler->m_tcp_info_map.clear();
    EXPECT_NO_THROW(result = m_tcp_handler->close_peer_connection(src, dst, m_tcp_handler->m_tcp_info_map.find(src)));

    EXPECT_EQ(0, result);
}

///
/// @brief Tests the behavior of close_peer_connection()
/// when fd container is empty
///
/// Expected:
/// - No exception will be thrown
/// - result is equal to 0
///
TEST_F(TcpClosingTest, ClosePeerConnectionEmptyFds)
{
    int result                                     = -1;
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    EXPECT_NO_THROW(result = m_tcp_handler->close_peer_connection(src, dst, m_tcp_handler->m_tcp_info_map.find(src)));

    EXPECT_EQ(0, result);
}

///
/// @brief Tests the behavior of sd_close_connection()
/// when map is empty
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(TcpClosingTest, SdCloseConnectionEmptyMap)
{
    const service_instance_t service_instance{1, 2, 1};
    m_tcp_handler->m_tcp_info_map.clear();
    EXPECT_NO_THROW(m_tcp_handler->sd_close_connection(src, service_instance));
}

///
/// @brief Tests the behavior of process_closing()
/// when using invalid socket type
///
/// Expected:
/// - No exception will be thrown
/// - result is equal to false
///
TEST_F(TcpClosingTest, ProcessClosingInvalidType)
{
    bool result{false};
    const service_instance_t service_instance{1, 2, 1};
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::UNKNOWN;
    m_tcp_handler->m_tcp_info_map[src].service_instances.clear();
    EXPECT_NO_THROW(result = m_tcp_handler->process_closing(src,
                                                            dst,
                                                            service_instance,
                                                            e_socket_type::UNKNOWN,
                                                            false,
                                                            m_tcp_handler->m_tcp_info_map.find(src)));
    EXPECT_FALSE(result);
}

///
/// @brief Tests the behavior of stop()
/// when stop flags are set to true
///
/// Expected:
/// - No exception will be thrown
/// - is_stop_invoked is equal to true
///
TEST_F(TcpClosingTest, StopFlagsSetToTrue)
{
    bool is_stop_invoked{false};
    {
        std::lock_guard<std::mutex> lock(m_tcp_handler->m_tcp_info_map[src].msg_mutex[dst]);
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
    }
    {
        std::lock_guard<std::mutex> rcv_lock(m_tcp_handler->m_tcp_info_map[src].rcv_mutex[dst]);
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    }
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].fds[dst]    = std::make_pair(1, false);

    m_tcp_handler->m_tcp_communicator->set_stop_handler_stub([&is_stop_invoked](bool) { is_stop_invoked = true; });
    EXPECT_NO_THROW(m_tcp_handler->stop());
    EXPECT_TRUE(is_stop_invoked);
}

///
/// @brief Tests the behavior of stop()
/// when stop flags are set to false and fds are empty
///
/// Expected:
/// - No exception will be thrown
/// - is_stop_invoked is equal to true
///
TEST_F(TcpClosingTest, StopFlagsSetToFalse)
{
    bool is_stop_invoked{false};
    m_tcp_handler->m_tcp_info_map[src].socket_type = e_socket_type::TCP_SERVER;
    m_tcp_handler->m_tcp_info_map[src].service_instances.clear();

    m_tcp_handler->m_tcp_communicator->set_stop_handler_stub([&is_stop_invoked](bool) { is_stop_invoked = true; });
    EXPECT_NO_THROW(m_tcp_handler->stop());
    EXPECT_TRUE(is_stop_invoked);
}

class TcpAcceptCallbackTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        src           = std::make_pair("192.168.1.1", 117);
        m_tcp_handler = std::make_shared<tcp_handler>();

        // Add socket resource to map
        m_tcp_handler->m_tcp_info_map[src].stop_loop.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(false, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].socket       = 1;
        m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
        m_tcp_handler->m_tcp_info_map[src].src_endpoint = src;

        // Set connection update handler
        m_tcp_handler->set_connection_update_handler([this](ip_endpoint_t src, ip_endpoint_t dst, bool connected) {
            if (connected)
            {
                this->client_count = this->m_tcp_handler->get_client_count(src);
                this->m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);
                this->m_tcp_handler->m_tcp_info_map[src].fds[dst].second.store(true, std::memory_order_release);
            }
        });

        m_thr_pool.set_max_size(5);
    }

    void TearDown() override
    {
        // stop thread pool if thread pool size > 0
        if (!m_thr_pool.is_empty())
        {
            m_thr_pool.stop();
        }

        // sleep until all threads are stopped
        while (!m_thr_pool.is_empty())
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        m_thr_pool.reset_pool_size();

        m_tcp_handler->m_tcp_communicator.reset();
        m_tcp_handler.reset();
    }

    ip_endpoint_t src;
    int client_count;
    std::shared_ptr<tcp_handler> m_tcp_handler;
};

///
/// @brief Test normal case of accept_cbk using
///        TCP_SERVER socket
///
/// Expected:
/// - result of get_client_count is greater than 0
/// - 2 new threads are created
///
TEST_F(TcpAcceptCallbackTest, AcceptCbkTcpServerSuccess)
{
    const int expected_client_count    = 1;
    const size_t expected_thread_count = 2;
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};

    std::thread accept_thread([this, dst, service_instance]() {
        this->m_tcp_handler->accept_cbk(this->src.first, this->src.second, dst, service_instance);
    });
    accept_thread.join();

    EXPECT_EQ(client_count, expected_client_count);
    EXPECT_EQ(m_thr_pool.get_thread_pool_size(), expected_thread_count);

    // Clean-up
    {
        std::lock_guard<std::mutex> rcv_lock(m_tcp_handler->m_tcp_info_map[src].rcv_mutex[dst]);
        m_tcp_handler->m_tcp_info_map[src].stop_recv.store(true, std::memory_order_release);
        m_tcp_handler->m_tcp_info_map[src].stop_poll.store(true, std::memory_order_release);
    }
    m_tcp_handler->m_tcp_info_map[src].start_process[dst].notify_one();
}

///
/// @brief Test abnormal case of accept_cbk using
///        TCP_SERVER socket
///
/// Expected:
/// - result of get_client_count is equal to 0
/// - No threads are created
///
TEST_F(TcpAcceptCallbackTest, AcceptCbkTcpServerFail)
{
    // Test Parameters
    const int expected_client_count    = 0;
    const size_t expected_thread_count = 0;
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};

    // Execute test
    m_tcp_handler->m_tcp_info_map[src].socket = 905;
    // need to create the mutex so that stop_recv and stop_poll are set
    auto search_key = m_tcp_handler->m_tcp_info_map.find(this->src);
    search_key->second.rcv_mutex[dst];

    std::thread accept_thread([this, dst, service_instance]() {
        this->m_tcp_handler->accept_cbk(this->src.first, this->src.second, dst, service_instance);
    });

    while ((!m_tcp_handler->m_tcp_info_map[src].stop_recv) && (!m_tcp_handler->m_tcp_info_map[src].stop_poll))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    m_tcp_handler->m_tcp_info_map[src].stop_loop.store(true, std::memory_order_release);   
    accept_thread.join();

    client_count = m_tcp_handler->get_client_count(src);

    // Expect that get_client_count is equal to 0
    EXPECT_EQ(client_count, expected_client_count);
    EXPECT_EQ(m_thr_pool.get_thread_pool_size(), expected_thread_count);
}

///
/// @brief Tests the behavior of accept_cbk()
/// when map is empty after accept_socket called
///
/// Expected:
/// - Check that m_tcp_info_map is empty after accept_socket
///
TEST_F(TcpAcceptCallbackTest, AcceptCbkEmptyMapAfterAcceptSocket)
{
    is_tcp_info_map_deleted = false;
    is_accept_socket_called = false;

    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};

    m_tcp_handler->m_tcp_info_map[src].socket = 55578;
    std::thread accept_thread([this, dst, service_instance]() {
        this->m_tcp_handler->accept_cbk(this->src.first, this->src.second, dst, service_instance);
    });

    for (int i = 0; i < 10; i++)
    {
        if (is_accept_socket_called)
        {
            m_tcp_handler->m_tcp_info_map.clear();
            is_tcp_info_map_deleted = true;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    accept_thread.join();

    EXPECT_EQ(is_accept_socket_called, true);
    EXPECT_EQ(is_tcp_info_map_deleted, true);
}

///
/// @brief Tests the behavior of accept_cbk()
/// when map is empty after accept_socket called and fd = -1
///
/// Expected:
/// - Check fd = -1 and m_tcp_info_map is empty
///
TEST_F(TcpAcceptCallbackTest, AcceptCallbackEmptyMap)
{
    is_tcp_info_map_deleted = false;
    is_accept_socket_called = false;

    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};

    m_tcp_handler->m_tcp_info_map[src].socket = 78;
    std::thread accept_thread([this, dst, service_instance]() {
        this->m_tcp_handler->accept_cbk(this->src.first, this->src.second, dst, service_instance);
    });

    for (int i = 0; i < 10; i++)
    {
        if (is_accept_socket_called)
        {
            m_tcp_handler->m_tcp_info_map.clear();
            is_tcp_info_map_deleted = true;
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    accept_thread.join();

    EXPECT_EQ(is_accept_socket_called, true);
    EXPECT_EQ(is_tcp_info_map_deleted, true);
}

///
/// @brief Tests the behavior of accept_cbk()
/// when map is empty
///
/// Expected:
/// - No exception will be thrown
///
TEST_F(TcpAcceptCallbackTest, AcceptCbkEmptyMap)
{
    const ip_endpoint_t dst("192.168.0.2", 601);
    const service_instance_t service_instance{0x0063, 0x0013, 0x01};
    m_tcp_handler->m_tcp_info_map.clear();
    EXPECT_NO_THROW(m_tcp_handler->accept_cbk(src.first, src.second, dst, service_instance));
}

class TcpThreadSafetyTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        src     = std::make_pair("192.168.1.10", 6001);
        src_cli = std::make_pair("192.168.1.10", 6003);
        dst     = std::make_pair("192.168.1.20", 6002);
        tmp_dst = std::make_pair("", 0);

        m_tcp_handler                                 = std::make_shared<tcp_handler>();
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;

        // Add socket resource to map
        {
            std::lock_guard<std::mutex> lock(m_tcp_handler->m_tcp_info_map[src].msg_mutex[dst]);
            m_tcp_handler->m_tcp_info_map[src].stop_loop.store(false, std::memory_order_release);
        }
        {
            std::lock_guard<std::mutex> rcv_lock(m_tcp_handler->m_tcp_info_map[src].rcv_mutex[dst]);
            m_tcp_handler->m_tcp_info_map[src].stop_recv.store(false, std::memory_order_release);
            m_tcp_handler->m_tcp_info_map[src].stop_poll.store(false, std::memory_order_release);
        }
        m_tcp_handler->m_tcp_info_map[src].socket       = 1;
        m_tcp_handler->m_tcp_info_map[src].socket_type  = e_socket_type::TCP_SERVER;
        m_tcp_handler->m_tcp_info_map[src].src_endpoint = src;
        m_tcp_handler->m_tcp_info_map[src].dst_endpoint = dst;
        m_tcp_handler->m_tcp_info_map[src]
            .service_instances.emplace_back(service_instance_t{service_id, instance_id, major}, true);
        m_tcp_handler->m_tcp_info_map[src].fds[dst] = std::make_pair(1, false);

        // Add socket resource to map
        {
            std::lock_guard<std::mutex> lock(m_tcp_handler->m_tcp_info_map[src].msg_mutex[dst]);
            m_tcp_handler->m_tcp_info_map[src_cli].stop_loop.store(false, std::memory_order_release);
        }
        {
            std::lock_guard<std::mutex> rcv_lock(m_tcp_handler->m_tcp_info_map[src_cli].rcv_mutex[dst]);
            m_tcp_handler->m_tcp_info_map[src_cli].stop_recv.store(true, std::memory_order_release);
            m_tcp_handler->m_tcp_info_map[src_cli].stop_poll.store(false, std::memory_order_release);
        }
        m_tcp_handler->m_tcp_info_map[src_cli].socket       = 2;
        m_tcp_handler->m_tcp_info_map[src_cli].socket_type  = e_socket_type::TCP_CLIENT;
        m_tcp_handler->m_tcp_info_map[src_cli].src_endpoint = src_cli;
        m_tcp_handler->m_tcp_info_map[src_cli].dst_endpoint = dst;
        m_tcp_handler->m_tcp_info_map[src_cli]
            .service_instances.emplace_back(service_instance_t{service_id, instance_id, major}, true);
        m_tcp_handler->m_tcp_info_map[src_cli].fds[dst] = std::make_pair(1, false);

        // Set connection update handler
        m_tcp_handler->set_connection_update_handler([](ip_endpoint_t, ip_endpoint_t, bool) {});

        // Set delete handler
        m_tcp_handler->set_delete_handler([&](bool status, int port, ara::core::String addr) {});
    }

    void TearDown() override
    {
        m_tcp_handler->m_tcp_communicator->rx_enabled = false;
        m_tcp_handler.reset();
    }

    ip_endpoint_t src;
    ip_endpoint_t src_cli;
    ip_endpoint_t dst;
    ip_endpoint_t tmp_dst;
    std::shared_ptr<tcp_handler> m_tcp_handler;

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
};

///
/// @brief Tests the concurent behaviour on closing the connection
/// Usecase: There is a server and a client closing connection on the same time
///
/// Expected:
/// - close_connection() should not block in infinite loop
/// - all running threads should finish work sucessfully
///
TEST_F(TcpThreadSafetyTest, ThreadSafetyCheck)
{
    const bool sd_close{true};

    std::thread run_thread3([this]() {
        // TCP_CLIENT
        EXPECT_NO_THROW(m_tcp_handler->poll_cbk(src_cli.first,
                                                static_cast<int>(src_cli.second),
                                                tmp_dst.first,
                                                static_cast<int>(tmp_dst.second)));
    });

    std::thread run_thread2([this]() {
        // TCP_CLIENT
        ASSERT_TRUE(
            m_tcp_handler
                ->close_connection(src_cli.first, src_cli.second, dst, sd_close, service_id, instance_id, major));
    });

    std::thread run_thread1([this]() {
        // TCP_SERVER
        ASSERT_TRUE(m_tcp_handler->close_server(src));
    });

    std::this_thread::sleep_for(std::chrono::seconds(1));

    // check if mutex is locked which means close connection is blocked
    // and test is failed so we need to force close it
    auto check = m_tcp_handler->m_tcp_map_mutex.try_lock();
    if (check)
    {
        m_tcp_handler->m_tcp_map_mutex.unlock();
    }

    ASSERT_TRUE(check) << "Check if call to close connection is blocked in infinite loop";

    if (run_thread1.joinable())
    {
        EXPECT_NO_THROW(run_thread1.join());
    }
    if (run_thread2.joinable())
    {
        EXPECT_NO_THROW(run_thread2.join());
    }
    if (run_thread3.joinable())
    {
        EXPECT_NO_THROW(run_thread3.join());
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
