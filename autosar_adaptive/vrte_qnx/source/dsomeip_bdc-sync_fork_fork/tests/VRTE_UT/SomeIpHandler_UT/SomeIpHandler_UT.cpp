#include "message_impl_cast_fail.h"

#include "gtest/gtest.h"
#include <memory>

#define private public
#include "someip_handler.h"
#include "someip_map_handler.h"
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
someip_map_handler m_someip_map_handler;
timer_thread_pool m_tmr_thr_pool;

bool rx_tp_invoked;
bool rx_accum_invoked;
bool magic_cookie_sent;

namespace testing
{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeIpHandlerTest
///     :id: TS_UT_SomeIpHandler
///
///         .. doxygengroup:: SomeIpHandler_Test_Cases
///             :project: VRTE
class SomeIpHandlerTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        m_tmr_thr_pool.stop();
        m_tmr_thr_pool.set_max_size(5);
        m_tmr_thr_pool.RELEASE_THREAD_CALLED = false;
    }

    virtual void TearDown() override
    {
        m_tmr_thr_pool.stop();
        m_someip_map_handler.m_tx_request.clear();
        m_someip_map_handler.m_tx_subscribe_someip_map.clear();
    }
};

///
/// @brief Test that checks initialization of
///        someip handler
///
/// Expected:
/// - No exception is thrown when invoking init
///
TEST_F(SomeIpHandlerTest, Init)
{
    // Initialize parameters

    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Execute test
    EXPECT_NO_THROW(someip_handler_ptr->init());
}

///
/// @brief Tests that the destructor catches the std::bad_weak_ptr thrown from calls inside it.
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - No exception is thrown by reset, that also calls the destructor of the managed object.
///
TEST_F(SomeIpHandlerTest, DestructorDoesntThrowBadWeakPtr)
{
    // declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();
    // declare tcp_handler pointer
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();
    // Initialize someip_handler
    someip_handler_ptr->init();

    // Initialize TCP Parameters
    const service_instance_t service_instance{1, 1, 1};
    const ara::core::String src_addr = "133.133.133.133";
    const int src_port               = 42424;
    const ara::core::String dst_addr = "133.133.133.134";
    const int dst_port               = 24242;
    ip_endpoint_t source(src_addr, src_port);

    // Initialize TCP, special endpoints will cause m_tcp_handler->stop () to throw,
    // leading to throw in someip_handler::stop() at destruction via reset().
    someip_handler_ptr->init_tcp(service_instance, src_addr, src_port, dst_addr, dst_port, true);
    EXPECT_NO_THROW(someip_handler_ptr.reset());
}

///
/// @brief Test that checks on_connection_update
///        (connected) callback function from tcp_handler
///
/// Expected:
/// - server and client endpoints exists in someip session map
///
TEST_F(SomeIpHandlerTest, OnConnectionUpdateConnected)
{
    // Initialize parameters

    // declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();
    // declare tcp_handler pointer
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();
    // Initialize someip_handler
    someip_handler_ptr->init();

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.11", 5000);

    // Execute Test
    tcp_handler_ptr->accept_cbk_stub_connected(server, client);

    // Check Results
    EXPECT_TRUE(someip_handler_ptr->has_tcp_client(server, client));
}

///
/// @brief Test that checks on_connection_update
///        (disconnected) callback function from tcp_handler
///
/// Expected:
/// - server and client endpoints does not exist in someip session map
///
TEST_F(SomeIpHandlerTest, OnConnectionUpdateDisconnected)
{
    // Initialize parameters

    // declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // declare tcp_handler pointer
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();

    // Initialize Someip_handler
    someip_handler_ptr->init();

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.11", 5000);

    // Add connection in someip_handler via tcp callback
    tcp_handler_ptr->accept_cbk_stub_connected(server, client);

    // check if connection was added
    EXPECT_TRUE(someip_handler_ptr->has_tcp_client(server, client));

    // Execute Test
    tcp_handler_ptr->accept_cbk_stub_disconnected(server, client);

    // Check Results
    EXPECT_FALSE(someip_handler_ptr->has_tcp_client(server, client));
}

///
/// @brief Test that checks update_connection_instance
///        callback function from tcp_handler
///
/// Expected:
/// - No exception is thrown
///
TEST_F(SomeIpHandlerTest, UpdateConnectionInstanceTCP)
{
    // Initialize parameters

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Declare tcp_handler pointer
    std::shared_ptr<tcp_handler> tcp_handler_ptr = std::make_shared<tcp_handler>();

    // Initialize Someip_handler
    someip_handler_ptr->init();

    // Initialize TCP Parameters
    const service_instance_t service_instance{1, 1, 1};
    const ara::core::String src_addr = "192.168.1.10";
    const int src_port               = 6000;
    const ara::core::String dst_addr = "192.168.1.11";
    const int dst_port               = 5000;
    ip_endpoint_t source(src_addr, src_port);

    // Initialize TCP
    someip_handler_ptr->init_tcp(service_instance, src_addr, src_port, dst_addr, dst_port, true);

    // Execute Test
    EXPECT_NO_THROW(tcp_handler_ptr->close_cbk_stub_delete_handler(source));
}

///
/// @brief Test that checks update_connection_instance
///        callback function from udp_handler
///
/// Expected:
/// - No exception is thrown
///
TEST_F(SomeIpHandlerTest, UpdateConnectionInstanceUDP)
{
    // Initialize parameters

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Declare udp_handler pointer
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Initialize Someip_handler
    someip_handler_ptr->init();

    // Initialize UDP Parameters
    const service_instance_t service_instance{1, 1, 1};
    const ara::core::String src_addr = "192.168.1.10";
    const int src_port               = 6000;
    ip_endpoint_t source(src_addr, src_port);

    // Initialize UDP
    someip_handler_ptr->init_udp(service_instance, src_addr, src_port);

    // Execute Test
    EXPECT_NO_THROW(udp_handler_ptr->close_cbk_stub_delete_handler(source));
}

///
/// @brief Test that checks if tx request map is cleared
///        even if it was empty before stop()
///
/// Expected:
/// - tx request map should be empty
///
TEST_F(SomeIpHandlerTest, StopTxRequestMapIsEmpty)
{
    // Initialize parameters

    // declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Execute Test
    someip_handler_ptr->stop();

    // check tx request map
    tx_request_map_t request_map = m_someip_map_handler.get_tx_request_map();

    // Check Result
    EXPECT_TRUE(request_map.empty());
}

///
/// @brief Test that checks if tx request map is empty
///        with expired timer threads
///
/// Expected:
/// - tx request map should be empty
///
TEST_F(SomeIpHandlerTest, StopTxRequestMapIsNotEmptyAndExpired)
{
    // declare elements for tx request map
    tx_request_info_ptr_t request_info1;
    tx_request_info_ptr_t request_info2;
    tx_request_info_ptr_t request_info3;

    // add elements in tx request map
    m_someip_map_handler.add_tx_request(1, request_info1);
    m_someip_map_handler.add_tx_request(2, request_info2);
    m_someip_map_handler.add_tx_request(3, request_info3);

    // Initialize parameters

    // declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Execute Test
    someip_handler_ptr->stop();

    // check tx request map
    tx_request_map_t request_map = m_someip_map_handler.get_tx_request_map();

    // Check Result
    EXPECT_TRUE(request_map.empty());
}

///
/// @brief Test that checks sending of someip
///        notification message via tcp
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationTCP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();

    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        notification message (TP)
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationTP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();

    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0002);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        notification message
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationNonTP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0002);
    msg->set_length(0x04);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        notification message (signal-based)
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationTPSignalBased)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_event_id(0x8003);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        message via UDP Unicast
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationUDPUnicast)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0002);
    msg->set_event_id(0x8001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        message via UDP Unicast
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationNoService)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0009);
    msg->set_event_id(0x8001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        message via UDP Unicast
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessNotificationNoEvent)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_event_id(0x8009);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip request
///        when dynamic_pointer_cast failed.
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestDynamicPointerCastFailed)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl_cast_fail>();
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_interface_version(0x07);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        request message via tcp.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestTCP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        request message via tcp.
///
/// Expected:
/// - result flag value is equal to false
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestTCPfail)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x07);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        request message via tcp.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestUDP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0002);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        REQUEST_NO_RETURN message.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestRequestNoReturn)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0002);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST_NO_RETURN);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        REQUEST message when no route is configured.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestNoRoute)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0009);
    msg->set_method_id(0x0002);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        REQUEST message when no method is
///        available.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestNoMethod)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0003);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        REQUEST message when port is not set.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestPortNotSet)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x09);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of insecure someip
///        REQUEST message.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestNotSecured)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x08);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        REQUEST_NO_RETURN message via tcp.
///
/// Expected:
/// - result flag value is equal to false
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestNoReturnTCPfail)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x07);
    msg->set_message_type(e_message_type::REQUEST_NO_RETURN);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        REQUEST message via tcp with no Request.
///
/// Expected:
/// - result flag value is equal to false
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessRequestTCPfailNoRequest)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x07);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x99);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip response
///        when dynamic_pointer_cast failed.
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponseDynamicPointerCastFailed)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl_cast_fail>();

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->process_response(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        response message via udp.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponseUDP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::RESPONSE);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00010002);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        response message via tcp.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponseTCP)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::RESPONSE);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00020003);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        response message via tcp.
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponseNoRequest)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::RESPONSE);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00090009);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        ERROR message
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponseError)
{
    // Initialize parameters
    bool result = false;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::ERROR);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00020003);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        ERROR message
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponseInvalidInterfaceVersion)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0002);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x05);
    msg->set_message_type(e_message_type::ERROR);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00020003);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        response message via tcp.
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageProcessResponsePortNotSet)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::RESPONSE);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00030004);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of someip
///        response message via tcp.
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, SendSomeIpMessageInvalidMessageType)
{
    // Initialize parameters
    bool result = true;

    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_method_id(0x0001);
    msg->set_length(0x10);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::TP_ERROR);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(0x02);
    msg->set_request_id(0x00030004);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of magic cookie
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendMagicCookieSuccess)
{
    // Initialize parameters
    ip_endpoint_t src("192.168.1.10", 0x1770);
    ip_endpoint_t dst("224.244.224.245", 0x771b);
    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->send_magic_cookie(src, dst);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of initial event
///        via signal-based UDP
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventUDP)
{
    bool result                                        = false;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8002;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // tx_event_msg->set_length(0x10);
    // tx_event_msg->set_payload(std::move(event_msg_payload));

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    // result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    // EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of initial event
///        via signal-based UDP
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventUDPLenLessThanSomeIpHeader)
{
    bool result                                        = false;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8002;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of initial event
///        via TCP
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventTCP)
{
    bool result                                        = false;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8001;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of initial event
///        when no service is configured
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventNoService)
{
    bool result                                        = true;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0009;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8002;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of initial event
///        when no event is configured
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventNoEvent)
{
    bool result                                        = true;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8009;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    EXPECT_FALSE(result);
}

///
/// @brief Test that checks sending of initial event
///        via signal-based UDP
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventUDPSignalBased)
{
    bool result                                        = false;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8003;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of initial TP event
///        via signal-based UDP
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, SendInitialEventUDPSignalBasedTP)
{
    bool result                                        = true;
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<message> tx_event_msg              = std::make_shared<message_impl>();

    // Set up someip data
    const service_id_t service_id    = 0x0063;
    const instance_id_t instance_id  = 0x0013;
    const event_id_t event_id        = 0x8003;
    const client_id_t client_id      = 0x0000;
    const session_id_t session_id    = 0x0001;
    const interface_ver_t if_version = 0x01;

    ara::core::Vector<uint8_t> event_msg_payload{0xff, 0xff, 0xff, 0xff};
    ara::core::Vector<uint8_t> msg_vector(8 + 8 + event_msg_payload.size());
    memcpy(msg_vector.data() + 16, event_msg_payload.data(), event_msg_payload.size());
    tx_event_msg->set_message(std::move(msg_vector));

    // Set up events
    tx_event_msg->set_service_id(service_id);
    tx_event_msg->set_instance_id(instance_id);
    tx_event_msg->set_event_id(event_id);
    tx_event_msg->set_session_id(session_id);
    tx_event_msg->set_client_id(client_id);
    tx_event_msg->set_message_type(e_message_type::NOTIFICATION);
    tx_event_msg->set_protocol_version(COM_PROTOCOL_VERSION);
    tx_event_msg->set_interface_version(if_version);
    tx_event_msg->set_return_code(e_return_code::E_OK);

    // Set up endpoints
    event_endpoint_s endpoints;
    ip_endpoint_t tcp_endpoints       = std::make_pair("192.168.1.10", 0x1770);
    ip_endpoint_t udp_endpoints       = std::make_pair("192.168.1.10", 0x1388);
    ip_endpoint_t multicast_endpoints = std::make_pair("224.244.224.245", 0x7722);

    endpoints.tcp       = tcp_endpoints;
    endpoints.udp       = udp_endpoints;
    endpoints.multicast = multicast_endpoints;

    result = someip_handler_ptr->send_initial_event(tx_event_msg, endpoints);

    EXPECT_TRUE(result);
}

///
/// @brief Test that checks initialization of
///        TCP Server connection
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, InitTCPServer)
{
    // Initialize parameters
    const service_instance_t service_instance{0, 0, 1};
    const ara::core::String src_addr = "192.168.0.1";
    const int src_port               = 1234;
    const ara::core::String dst_addr = "192.168.0.2";
    const int dst_port               = 2345;
    const bool is_server             = true;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute tests
    result = someip_handler_ptr->init_tcp(service_instance, src_addr, src_port, dst_addr, dst_port, is_server);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks initialization of
///        TCP Client connection
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, InitTCPClient)
{
    // Initialize parameters
    const service_instance_t service_instance{0, 0, 1};
    const ara::core::String src_addr = "192.168.0.1";
    const int src_port               = 1234;
    const ara::core::String dst_addr = "192.168.0.2";
    const int dst_port               = 2345;
    const bool is_server             = false;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute tests
    result = someip_handler_ptr->init_tcp(service_instance, src_addr, src_port, dst_addr, dst_port, is_server);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks initialization of
///        UDP connection
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, InitUDP)
{
    // Initialize parameters
    const service_instance_t service_instance{0, 0, 1};
    const ara::core::String src_addr = "192.168.0.1";
    const int src_port               = 1234;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute Test
    result = someip_handler_ptr->init_udp(service_instance, src_addr, src_port);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks initialization of
///        multicast connection of a new port
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, InitMulticastNewPortLaunch)
{
    // Initialize parameters
    const service_id_t service_id          = 0;
    const instance_id_t instance_id        = 0;
    const major_version_t major            = 0;
    const ara::core::String src_addr       = "192.168.0.1";
    const int src_port                     = 1234;
    const ara::core::String multicast_addr = "255.255.255.254";
    const int multicast_port               = 2345;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute Test
    result = someip_handler_ptr
                 ->init_multicast(service_id, instance_id, major, src_addr, src_port, multicast_addr, multicast_port);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks initialization of
///        multicast connection of a shared port
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, InitMulticastSharedPortLaunch)
{
    // Initialize parameters
    const service_id_t service_id          = 0;
    const instance_id_t instance_id        = 0;
    const major_version_t major            = 0;
    const instance_id_t second_instance_id = 1;
    const ara::core::String src_addr       = "192.168.0.1";
    const int src_port                     = 1234;
    const ara::core::String multicast_addr = "255.255.255.254";
    const int multicast_port               = 2345;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr
                 ->init_multicast(service_id, instance_id, major, src_addr, src_port, multicast_addr, multicast_port);

    result = someip_handler_ptr->init_multicast(service_id,
                                                major,
                                                second_instance_id,
                                                src_addr,
                                                src_port,
                                                multicast_addr,
                                                multicast_port);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks initialization of
///        multicast connection of a launched port
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, InitMulticastPortLaunched)
{
    // Initialize parameters
    const service_id_t service_id          = 0;
    const instance_id_t instance_id        = 0;
    const major_version_t major            = 0;
    const ara::core::String src_addr       = "192.168.0.1";
    const int src_port                     = 1234;
    const ara::core::String multicast_addr = "255.255.255.254";
    const int multicast_port               = 2345;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr
                 ->init_multicast(service_id, instance_id, major, src_addr, src_port, multicast_addr, multicast_port);

    result = someip_handler_ptr
                 ->init_multicast(service_id, instance_id, major, src_addr, src_port, multicast_addr, multicast_port);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks closing connection of
///        tcp handler
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, CloseConnectionTcpHandler)
{
    // Initialize parameters
    const bool is_reliable          = true;
    const ara::core::String addr    = "192.168.0.1";
    const port_t src                = 0;
    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 2;
    const major_version_t major     = 1;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->close_connection(is_reliable, addr, src, service_id, instance_id, major);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks closing connection of
///        udp handler
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, CloseConnectionUdpHandler)
{
    const bool is_reliable          = false;
    const ara::core::String addr    = "192.168.0.1";
    const port_t src                = 0;
    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 2;
    const major_version_t major     = 1;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->close_connection(is_reliable, addr, src, service_id, instance_id, major);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks update of connection instance
///
/// Expected:
/// - No exception is thrown
///
TEST_F(SomeIpHandlerTest, UpdateConnectionInstance)
{
    // Initialize parameters
    const service_instance_t service_instance{0, 1, 1};
    const bool is_reliable       = false;
    const ara::core::String addr = "192.168.0.1";
    const int port               = 0;

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    result = someip_handler_ptr->init_udp(service_instance, addr, port);
    EXPECT_TRUE(result);

    // Execute test
    EXPECT_NO_THROW(someip_handler_ptr->update_connection_instance(is_reliable, port, addr));
}

///
/// @brief Test that checks init connection will
///        fail when TCP address is empty
///
/// Expected:
/// - result flag is false
///
TEST_F(SomeIpHandlerTest, InitConnectionTCPEmptyAddress)
{
    // Initialize parameters
    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 2;
    const major_version_t major     = 1;
    tx_request_route_s route;
    route.minor                      = 1;
    route.tcp.is_server              = false;
    route.tcp.src.addr               = "";
    route.tcp.src.port               = 999;
    route.tcp.dst.addr               = "192.168.0.2";
    route.tcp.dst.port               = 990;
    route.udp.is_server              = false;
    route.udp.src.addr               = "192.168.0.1";
    route.udp.src.port               = 1000;
    route.udp.dst.addr               = "192.168.0.2";
    route.udp.dst.port               = 1010;
    protocol_type transport_protocol = protocol_type::TCP;

    bool result = true;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Test execution
    result = someip_handler_ptr->init_connection(service_id, instance_id, major, route, transport_protocol);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks init connection will
///        fail when TCP port is 0
///
/// Expected:
/// - result flag is false
///
TEST_F(SomeIpHandlerTest, InitConnectionTCPPortIsZero)
{
    // Initialize parameters
    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 2;
    const major_version_t major     = 1;
    tx_request_route_s route;
    route.minor                      = 1;
    route.tcp.is_server              = false;
    route.tcp.src.addr               = "192.168.0.1";
    route.tcp.src.port               = 0;
    route.tcp.dst.addr               = "192.168.0.2";
    route.tcp.dst.port               = 990;
    route.udp.is_server              = false;
    route.udp.src.addr               = "192.168.0.1";
    route.udp.src.port               = 1000;
    route.udp.dst.addr               = "192.168.0.2";
    route.udp.dst.port               = 1010;
    protocol_type transport_protocol = protocol_type::TCP;

    bool result = true;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Test execution
    result = someip_handler_ptr->init_connection(service_id, instance_id, major, route, transport_protocol);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks init connection will
///        fail when UDP address is empty
///
/// Expected:
/// - result flag is false
///
TEST_F(SomeIpHandlerTest, InitConnectionUDPEmptyAddress)
{
    // Initialize parameters
    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 2;
    const major_version_t major     = 1;
    tx_request_route_s route;
    route.minor                      = 1;
    route.tcp.is_server              = false;
    route.tcp.src.addr               = "192.168.0.1";
    route.tcp.src.port               = 999;
    route.tcp.dst.addr               = "192.168.0.2";
    route.tcp.dst.port               = 990;
    route.udp.is_server              = false;
    route.udp.src.addr               = "";
    route.udp.src.port               = 1000;
    route.udp.dst.addr               = "192.168.0.2";
    route.udp.dst.port               = 1010;
    protocol_type transport_protocol = protocol_type::UDP;

    bool result = true;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Test execution
    result = someip_handler_ptr->init_connection(service_id, instance_id, major, route, transport_protocol);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks init connection will
///        fail when UDP port is 0
///
/// Expected:
/// - result flag is false
///
TEST_F(SomeIpHandlerTest, InitConnectionUDPPortIsZero)
{
    // Initialize parameters
    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 2;
    const major_version_t major     = 1;
    tx_request_route_s route;
    route.minor                      = 1;
    route.tcp.is_server              = false;
    route.tcp.src.addr               = "192.168.0.1";
    route.tcp.src.port               = 999;
    route.tcp.dst.addr               = "192.168.0.2";
    route.tcp.dst.port               = 990;
    route.udp.is_server              = false;
    route.udp.src.addr               = "192.168.0.1";
    route.udp.src.port               = 0;
    route.udp.dst.addr               = "192.168.0.2";
    route.udp.dst.port               = 1010;
    protocol_type transport_protocol = protocol_type::UDP;

    bool result = true;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Test execution
    result = someip_handler_ptr->init_connection(service_id, instance_id, major, route, transport_protocol);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks unconnected TCP client
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, HasTcpClientValueEmpty)
{
    // Initialize parameter

    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);

    bool result = true;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute tests
    result = someip_handler_ptr->has_tcp_client(src, dst);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks adding of TCP client
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, AddTcpClient)
{
    // Initialize parameters
    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);
    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    someip_handler_ptr->add_tcp_client(src, dst);

    // Execute test
    result = someip_handler_ptr->has_tcp_client(src, dst);

    // Check result
    EXPECT_TRUE(result);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of add_tcp_client() when reserve() function fails
///
/// Expected:
/// - Throw std::bad_alloc exception when the allocation limit is set to 900
///
TEST_F(SomeIpHandlerTest, AddTcpClientBadAlloc)
{
    // Initialize parameters
    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);
    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(someip_handler_ptr->add_tcp_client(src, dst), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(someip_handler_ptr->add_tcp_client(src, dst));
}
#endif // _QNX_

///
/// @brief Test that checks adding of an already
///        existing TCP client
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, AddTcpClientAlreadyExists)
{
    // Initialize parameters
    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);
    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    someip_handler_ptr->add_tcp_client(src, dst);
    someip_handler_ptr->add_tcp_client(src, dst);

    // Execute test
    result = someip_handler_ptr->has_tcp_client(src, dst);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks deleting TCP client
///        when no TCP client was added.
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, DelTcpClientNotExisting)
{
    // Initialize parameter

    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);
    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->has_tcp_client(src, dst);

    EXPECT_FALSE(result);

    someip_handler_ptr->del_tcp_client(src, dst);

    result = someip_handler_ptr->has_tcp_client(src, dst);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that waits for adding TCP client
///        when no TCP client was added
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, AddTcpClientWaiting)
{
    // Initialize parameter
    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);
    bool result = false;
    std::atomic<bool> is_thread_run{false};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Reason of retry by "for" sentence:
    // - Call sleep_for() to ensure that runs add_tcp_client() during wait_for() of has_tcp_client().
    // - But, depending on the CPU load, sleep_for() may not return in exactly 1 ms,
    //   and add_tcp_client() may runs after timeout of wait_for() of has_tcp_client().
    // - So, we retry for resolving this timing problem.
    for (int retry_count = 0; retry_count < 5; retry_count++)
    {
        // Execute test
        std::thread tcp_client_check_thread([&]() {
            is_thread_run.store(true, std::memory_order_release);
            result = someip_handler_ptr->has_tcp_client(src, dst);
        });

        for (int i = 0; i < 10; i++)
        {
            if (is_thread_run.load(std::memory_order_acquire))
            {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }

        someip_handler_ptr->add_tcp_client(src, dst);

        tcp_client_check_thread.join();

        if (result == true)
        {
            break;
        }

        someip_handler_ptr->del_tcp_client(src, dst);

        is_thread_run.store(false, std::memory_order_release);
    }

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that stops waiting for adding TCP client
///
/// Expected:
/// - result flag value is equal to FALSE
///
TEST_F(SomeIpHandlerTest, AddTcpClientWaitingStop)
{
    // Initialize parameter
    ip_endpoint_t src("192.168.1.10", 0x117);
    ip_endpoint_t dst("224.244.224.245", 0x601);
    bool result = true;
    std::atomic<bool> is_thread_run{false};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    someip_handler_ptr->m_stopped = true;

    // Execute test
    result = someip_handler_ptr->has_tcp_client(src, dst);

    // Check result
    EXPECT_FALSE(result);
}

///
/// @brief Test that checks getting client count
///
/// Expected:
/// - result value is equal to 6
///
TEST_F(SomeIpHandlerTest, GetClientCount)
{
    // Initialize parameters
    ip_endpoint_t src("192.168.0.1", 0x117);
    const int expected_client_count = 6;
    int result                      = 0;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->get_client_count(src);

    // Check result
    EXPECT_EQ(expected_client_count, result);
}

///
/// @brief Test that checks stopping of service instance
///
/// Expected:
/// - result flag will be equal to true
/// - No exception is thrown
///
TEST_F(SomeIpHandlerTest, StopServiceInstance)
{
    // Initialize parameter

    const service_id_t service_id   = 0;
    const instance_id_t instance_id = 1;
    const major_version_t major     = 1;
    const service_instance_t service_instance{0, 1, 1};
    const ara::core::String src_addr = "192.168.0.1";
    const int src_port               = 1234;
    const ara::core::String dst_addr = "192.168.0.2";
    const int dst_port               = 2345;
    const bool is_server             = false;
    const ip_endpoint_t src("192.168.0.1", 1234);

    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->init_tcp(service_instance, src_addr, src_port, dst_addr, dst_port, is_server);

    EXPECT_TRUE(result);
    EXPECT_NO_THROW(someip_handler_ptr->stop_service_instance(src, service_instance_t{service_id, instance_id, major}));
}

///
/// @brief Test that checks service_instance is not in map
///
/// Expected:
/// - No exception is thrown
///
TEST_F(SomeIpHandlerTest, StopServiceInstanceServiceInstanceNotInMap)
{
    // Initialize parameter

    const service_id_t service_id   = 1;
    const instance_id_t instance_id = 1;
    const major_version_t major     = 1;
    const service_instance_t service_instance{0, 1, 1};
    const ara::core::String src_addr = "192.168.0.1";
    const int src_port               = 1234;
    const ara::core::String dst_addr = "192.168.0.2";
    const int dst_port               = 2345;
    const bool is_server             = false;
    const ip_endpoint_t src("192.168.0.1", 1234);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    someip_handler_ptr->init_tcp(service_instance, src_addr, src_port, dst_addr, dst_port, is_server);

    EXPECT_NO_THROW(someip_handler_ptr->stop_service_instance(src, service_instance_t{service_id, instance_id, major}););
}

///
/// @brief Test if availability of service_instance is false
///
/// Expected:
/// - No exception is thrown
///
TEST_F(SomeIpHandlerTest, StopServiceInstanceServiceInstanceMapIsFalse)
{
    // Initialize parameter
    const service_id_t service_id   = 0;
    const instance_id_t instance_id = 1;
    const major_version_t major     = 1;
    const ip_endpoint_t src("192.168.0.1", 1234);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    someip_handler_ptr->m_instance[so_addr_info{true, static_cast<int>(src.second), src.first, e_socket_type::UNKNOWN}]
                                  [service_instance_t{service_id, instance_id, major}];

    EXPECT_NO_THROW(someip_handler_ptr->stop_service_instance(src, service_instance_t{service_id, instance_id, major}););
}

///
/// @brief Test that checks closing of server
///
/// Expected:
/// - result flag value is equal to TRUE
///
TEST_F(SomeIpHandlerTest, CloseServer)
{
    // Initialize paramaters

    ip_endpoint_t src("192.168.0.1", 0x117);
    bool result = false;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    // Execute test
    result = someip_handler_ptr->close_server(src);

    // Check result
    EXPECT_TRUE(result);
}
///
/// @brief Test that process_rx_notification is called if message type NOTIFICATION is passed to forward_rx_msg
///
/// Expected:
/// - contents of message passed to message handler is equivalent to someip_rx_msg for NOTIFICATION
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgNotification)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    std::shared_ptr<message> handler_msg;
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(someip_rx_msg, e_serializer::E_SOMEIP);

    expected_msg->set_instance_id(instance_id);

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&handler_msg](std::shared_ptr<message> msg, e_serializer serializer) { handler_msg = msg; });

    // Forward Rx Msg (Notification)
    tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

    // Expect that the message passed into message handler is equivalent to forwarded message
    EXPECT_EQ(handler_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(handler_msg->get_instance_id(), expected_msg->get_instance_id());
    EXPECT_EQ(handler_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(handler_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(handler_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(handler_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(handler_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(handler_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(handler_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(handler_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Test that process_rx_request is called when message type of either REQUEST or REQUEST_NO_RETURN is passed to
/// forward_rx_msg
///
/// Expected:
/// - contents of message passed to message handler is equivalent to someip_rx_msg for REQUEST
/// - contents of message passed to message handler is equivalent to someip_rx_msg for REQUEST_NO_RETURN
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgRequests)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    ara::core::Vector<e_message_type> request_msg_types{e_message_type::REQUEST, e_message_type::REQUEST_NO_RETURN};
    const uint8_t MSG_TYPE_IDX{14};

    std::shared_ptr<message> handler_msg;
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&handler_msg](std::shared_ptr<message> msg, e_serializer serializer) { handler_msg = msg; });

    // Forward Rx Msg (0 = Request, 1 = Request No Return)
    for (uint8_t i = 0; i < static_cast<uint8_t>(request_msg_types.size()); i++)
    {
        someip_rx_msg[MSG_TYPE_IDX]                = static_cast<uint8_t>(request_msg_types[i]);
        std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(someip_rx_msg,
                                                                                    e_serializer::E_SOMEIP);

        expected_msg->set_instance_id(instance_id);

        tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

        // Expect that the message passed into message handler is equivalent to forwarded message
        EXPECT_EQ(handler_msg->get_service_id(), expected_msg->get_service_id());
        EXPECT_EQ(handler_msg->get_instance_id(), expected_msg->get_instance_id());
        EXPECT_EQ(handler_msg->get_method_id(), expected_msg->get_method_id());
        EXPECT_EQ(handler_msg->get_length(), expected_msg->get_length());
        EXPECT_EQ(handler_msg->get_request_id(), expected_msg->get_request_id());
        EXPECT_EQ(handler_msg->get_protocol_version(), expected_msg->get_protocol_version());
        EXPECT_EQ(handler_msg->get_interface_version(), expected_msg->get_interface_version());
        EXPECT_EQ(handler_msg->get_message_type(), expected_msg->get_message_type());
        EXPECT_EQ(handler_msg->get_return_code(), expected_msg->get_return_code());
        EXPECT_EQ(handler_msg->get_message(), expected_msg->get_message());
    }
}

///
/// @brief Test that callback is not invoked when invalid service is detected during process_rx_request
///
/// Expected:
/// - msg_handler_invoked is equal to FALSE
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgRequestInvalidService)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    bool msg_handler_invoked{false};
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x73, 0x00, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    // Forward Rx Msg (Invalid Service ID)
    tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

    EXPECT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that callback is not invoked when invalid method_id is detected during process_rx_request
///
/// Expected:
/// - msg_handler_invoked is equal to FALSE
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgRequestInvalidMethodId)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    bool msg_handler_invoked{false};
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x63, 0x00, 0x07, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    // Forward Rx Msg (Invalid Method ID)
    tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

    EXPECT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that process_rx_response is called when message type of either RESPONSE or ERROR is passed to forward_rx_msg
///
/// Expected:
/// - contents of message passed to message handler is equivalent to someip_rx_msg for RESPONSE
/// - contents of message passed to message handler is equivalent to someip_rx_msg for ERROR
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgResponses)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    ara::core::Vector<e_message_type> response_msg_types{e_message_type::RESPONSE, e_message_type::ERROR};
    ara::core::Vector<uint8_t> response_session_ids{0x01, 0x02};
    const uint8_t MSG_SESSION_IDX{11};
    const uint8_t MSG_TYPE_IDX{14};

    std::shared_ptr<message> handler_msg;
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0xAA, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0x80, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&handler_msg](std::shared_ptr<message> msg, e_serializer serializer) { handler_msg = msg; });

    // Forward Rx Msg (0 = Response, 1 = Error)
    for (uint8_t i = 0; i < static_cast<uint8_t>(response_msg_types.size()); i++)
    {
        someip_rx_msg[MSG_SESSION_IDX]             = response_session_ids[i];
        someip_rx_msg[MSG_TYPE_IDX]                = static_cast<uint8_t>(response_msg_types[i]);
        std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(someip_rx_msg,
                                                                                    e_serializer::E_SOMEIP);

        expected_msg->set_instance_id(instance_id);

        tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

        // Expect that the message passed into message handler is equivalent to forwarded message
        EXPECT_EQ(handler_msg->get_service_id(), expected_msg->get_service_id());
        EXPECT_EQ(handler_msg->get_instance_id(), expected_msg->get_instance_id());
        EXPECT_EQ(handler_msg->get_method_id(), expected_msg->get_method_id());
        EXPECT_EQ(handler_msg->get_length(), expected_msg->get_length());
        EXPECT_EQ(handler_msg->get_request_id(), expected_msg->get_request_id());
        EXPECT_EQ(handler_msg->get_protocol_version(), expected_msg->get_protocol_version());
        EXPECT_EQ(handler_msg->get_interface_version(), expected_msg->get_interface_version());
        EXPECT_EQ(handler_msg->get_message_type(), expected_msg->get_message_type());
        EXPECT_EQ(handler_msg->get_return_code(), expected_msg->get_return_code());
        EXPECT_EQ(handler_msg->get_message(), expected_msg->get_message());
    }
}

///
/// @brief Test that no processing will occur when an invalid message type is passed in forward_rx_msg
///
/// Expected:
/// - msg_handler_invoked is equal to FALSE
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgInvalidMsgType)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    bool msg_handler_invoked{false};
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0xFF, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    // Forward Rx Msg (Invalid Message Type)
    tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

    EXPECT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that no processing will occur when someip_handler has already expired before calling forward_rx_msg
///
/// Expected:
/// - msg_handler_invoked is equal to FALSE
///
TEST_F(SomeIpHandlerTest, ForwardRxMsgExpiredSomeipHandler)
{
    // Initialize parameters

    ip_endpoint_t src_endpoint{"192.168.1.10", 5000};
    ip_endpoint_t dst_endpoint{"192.168.1.20", 8000};
    bool is_reliable{false};
    instance_id_t instance_id{0x13};

    bool msg_handler_invoked{false};
    ara::core::Vector<uint8_t>
        someip_rx_msg{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                      0x00, 0x00, 0x00, 0x1C, // Length
                      0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
                      0x01, 0x01, 0xFF, 0x00, // Protocol version, Interface version, Message Type, Return Code
                      0x00, 0x01, 0x02, 0x03, // Payload
                      0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();

    // Execute test
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });
    someip_handler_ptr.reset();

    // Forward Rx msg (Expired someip_handler)
    tp_handler_ptr->forward_rx_msg_stub(src_endpoint, dst_endpoint, someip_rx_msg, is_reliable, instance_id);

    EXPECT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when TP notification message is passed to someip send callback handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPNotification)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x22, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when TP request message is passed to someip send callback handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPRequest)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x20, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when TP request_no_return message is passed to someip send callback
/// handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPRequestNoReturn)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x21, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when TP response message is passed to someip send callback handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPResponse)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0xa0, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when TP error message is passed to someip send callback handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPError)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0xa1, 0x01, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that no processing will occur when an invalid message is passed in process_udp_message
///
/// Expected:
/// - msg_handler_invoked is equal to false
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPMessageInvalidMessageID)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x09, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that no processing will occur when someip_handler is already expired before calling process_udp_message
///
/// Expected:
/// - msg_handler_invoked is equal to false
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageTPMessageExpiredHandler)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x05, 0x7c, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0x00, 0x00, 0x00, 0x01, // Offset, More Segment Flag
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    for (int counter = 0; counter < 1382; counter++)
    {
        msg_vec.push_back(0xff);
    }

    e_send_trigger trigger = e_send_trigger::TP_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();
    std::shared_ptr<tp_handler> tp_handler_ptr         = std::make_shared<tp_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr       = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    someip_handler_ptr.reset();

    tp_handler_ptr->process_udp_message_stub(std::move(msg_vec), src_endpoint, dst_endpoint, trigger, service_instance);

    ASSERT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when accumulated event message is passed to someip send callback
/// handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageEventAccummulation)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when accumulated request message is passed to someip send callback
/// handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageRequestAccummulation)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x00, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when accumulated request_no_return message is passed to someip send
/// callback handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageRequestNoReturnAccummulation)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x01, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when accumulated response message is passed to someip send callback
/// handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageResponseAccummulation)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x80, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that process_udp_message is invoked when accumulated error message is passed to someip send callback
/// handler
///
/// Expected:
/// - msg_handler_invoked is equal to true
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageErrorAccummulation)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x00, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x81, 0x01, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_TRUE(msg_handler_invoked);
}

///
/// @brief Test that no processing will occur when an invalid accumulated message is passed in process_udp_message
///
/// Expected:
/// - msg_handler_invoked is equal to false
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageAccummulationInvalidMessageID)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x09, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0xff, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_FALSE(msg_handler_invoked);
}

///
/// @brief Test that no processing will occur when someip_handler is already expired before calling process_udp_message
///
/// Expected:
/// - msg_handler_invoked is equal to false
///
TEST_F(SomeIpHandlerTest, ProcessUdpMessageAccummulationExpiredHandler)
{
    bool msg_handler_invoked{false};

    ara::core::Vector<uint8_t>
        msg_vec{0x00, 0x63, 0x80, 0x01, // Message ID (Service ID/Method ID)
                0x00, 0x00, 0x00, 0x12, // Length
                0x00, 0x01, 0x00, 0x01, // Request ID (Client ID/Session ID)
                0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
                0xff, 0xff, 0xff, 0xff, // Payload
                0xff, 0xff, 0xff, 0xff, 0xff, 0xff};

    e_send_trigger trigger = e_send_trigger::ACCUMULATION_CALLBACK;

    ip_endpoint_t src_endpoint          = std::make_pair("192.168.1.20", 0x8157);
    ip_endpoint_t dst_endpoint          = std::make_pair("192.168.1.10", 0x1771);
    service_instance_t service_instance = service_instance_t{0x0063, 0x0013, 0x01};

    std::shared_ptr<someip_handler> someip_handler_ptr             = std::make_shared<someip_handler>();
    std::shared_ptr<accumulation_handler> accumulation_handler_ptr = std::make_shared<accumulation_handler>();
    std::shared_ptr<udp_handler> udp_handler_ptr                   = std::make_shared<udp_handler>();

    someip_handler_ptr->init();

    udp_handler_ptr->set_send_msg_handler_stub([&msg_handler_invoked](bool is_invoked) { msg_handler_invoked = true; });

    someip_handler_ptr.reset();

    accumulation_handler_ptr->process_udp_message_stub(std::move(msg_vec),
                                                       src_endpoint,
                                                       dst_endpoint,
                                                       trigger,
                                                       service_instance);

    ASSERT_FALSE(msg_handler_invoked);
}

///
/// @brief Test process_initial_event_msg() when messsage type is
///        non-tp and port is reliable
///
/// Expected:
/// - Message Handler set is invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgReliable)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    // Message
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x22,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10};

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->rx_event_list[event]->msg         = byte_data;

    value->rx_event_list[event]->is_reliable  = true;
    value->rx_event_list[event]->dst_endpoint = dst_endpoint;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler

    // Initialize parameters
    bool msg_handler_invoked{false};

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, event);

    EXPECT_TRUE(msg_handler_invoked);
    someip_handler_ptr.reset();
}

///
/// @brief Test process_initial_event_msg() when messsage type is
///        TP and port is unreliable
///
/// Expected:
/// - Processing TP Handler is invoked
/// - Message Handler set is not invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgUnreliableTp)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    // Message
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x22,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10};

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->rx_event_list[event]->msg         = byte_data;

    value->rx_event_list[event]->is_reliable  = false;
    value->rx_event_list[event]->dst_endpoint = dst_endpoint;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler

    // Initialize parameters
    bool msg_handler_invoked{false};
    rx_tp_invoked = false;

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, event);

    EXPECT_TRUE(rx_tp_invoked);
    EXPECT_FALSE(msg_handler_invoked);
    someip_handler_ptr.reset();
}

///
/// @brief Test process_initial_event_msg() when messsage type is
///        Non-TP and port is unreliable
///
/// Expected:
/// - Processing TP Handler is not invoked
/// - Message Handler set is invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgUnreliableNonTp)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    // Message
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x02,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10};

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->rx_event_list[event]->msg         = byte_data;

    value->rx_event_list[event]->is_reliable  = false;
    value->rx_event_list[event]->dst_endpoint = dst_endpoint;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler

    // Initialize parameters
    bool msg_handler_invoked{false};
    rx_tp_invoked = false;

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, event);

    EXPECT_FALSE(rx_tp_invoked);
    EXPECT_TRUE(msg_handler_invoked);
    someip_handler_ptr.reset();
}

///
/// @brief Test process_initial_event_msg() when messsage is invalid (based on validator)
///        and port is reliable
///
/// Expected:
/// - Processing TP Handler is not invoked
/// - Message Handler set is not invoked
/// - Sending magic cookie is invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgInvalidMsgReliable)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 9999};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    // Message
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x02,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10};

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->rx_event_list[event]->msg         = byte_data;

    value->rx_event_list[event]->is_reliable  = true;
    value->rx_event_list[event]->dst_endpoint = dst_endpoint;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler

    // Initialize parameters
    bool msg_handler_invoked{false};
    rx_tp_invoked     = false;
    magic_cookie_sent = false;

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, event);

    EXPECT_FALSE(rx_tp_invoked);
    EXPECT_FALSE(msg_handler_invoked);
    EXPECT_TRUE(magic_cookie_sent);
    someip_handler_ptr.reset();
}

///
/// @brief Test process_initial_event_msg() when messsage is invalid (based on validator)
///        and port is unreliable
///
/// Expected:
/// - Processing TP Handler is not invoked
/// - Message Handler set is not invoked
/// - Sending magic cookie is not invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgInvalidMsgUnreliable)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 9999};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    // Message
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x02,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10};

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->rx_event_list[event]->msg         = byte_data;

    value->rx_event_list[event]->is_reliable  = false;
    value->rx_event_list[event]->dst_endpoint = dst_endpoint;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler

    // Initialize parameters
    bool msg_handler_invoked{false};
    rx_tp_invoked     = false;
    magic_cookie_sent = false;

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, event);

    EXPECT_FALSE(rx_tp_invoked);
    EXPECT_FALSE(msg_handler_invoked);
    EXPECT_FALSE(magic_cookie_sent);
    someip_handler_ptr.reset();
}

///
/// @brief Test process_initial_event_msg() when rx_init_event_info_s is nullptr
///
/// Expected:
/// - Message Handler set is not invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgNullptrStruct)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 8000};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = nullptr;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler
    // Initialize parameters
    bool msg_handler_invoked{false};

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, event);

    EXPECT_FALSE(msg_handler_invoked);
    someip_handler_ptr.reset();
}

///
/// @brief Test process_initial_event_msg() when event and
///        eventgroup is unknown
///
/// Expected:
/// - Processing TP Handler is not invoked
/// - Message Handler set is not invoked
/// - Sending magic cookie is not invoked
///
TEST_F(SomeIpHandlerTest, ProcessInitEventMsgUnknownEventEventgrp)
{
    // Setup tx subscribe map
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const eventgroup_id_t unknown_eventgroup{0x0002};
    const major_version_t major{0x01};
    const event_id_t event{0x01};
    const event_id_t unknown_event{0x02};

    const ip_endpoint_t dst_endpoint{"192.168.1.20", 8001};
    const ip_endpoint_t src_endpoint{"192.168.1.10", 9999};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    // Message
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x02,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10};

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->rx_event_list[event]->msg         = byte_data;

    value->rx_event_list[event]->is_reliable  = false;
    value->rx_event_list[event]->dst_endpoint = dst_endpoint;

    value->endpoints.tcp = dst_endpoint;
    value->src_endpoint  = src_endpoint;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Setup someip handler

    // Initialize parameters
    bool msg_handler_invoked{false};
    rx_tp_invoked     = false;
    magic_cookie_sent = false;

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });

    {
        // Test func with unknown eventgroup
        someip_handler_ptr->process_initial_event_msg(service, instance, major, unknown_eventgroup, event);

        EXPECT_FALSE(rx_tp_invoked);
        EXPECT_FALSE(msg_handler_invoked);
        EXPECT_FALSE(magic_cookie_sent);
    }

    {
        // Test func with unknown event
        someip_handler_ptr->process_initial_event_msg(service, instance, major, eventgroup, unknown_event);

        EXPECT_FALSE(rx_tp_invoked);
        EXPECT_FALSE(msg_handler_invoked);
        EXPECT_FALSE(magic_cookie_sent);
    }

    someip_handler_ptr.reset();
}

///
/// @brief Test that processes a received UDP when the
///        someip_handler_ptr has expired
///
/// Expected:
/// - false is returned for msg_handler_invoked
///
TEST_F(SomeIpHandlerTest, ProcessRxMsgUdpExpiredSomeipHandler)
{
    // Initialize parameters
    bool msg_handler_invoked{false};

    // Declare someip_handler pointer
    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Declare udp_handler pointer
    std::shared_ptr<udp_handler> udp_handler_ptr = std::make_shared<udp_handler>();

    // Message to be received
    ara::core::Vector<uint8_t> byte_data{0x00,
                                         0x63,
                                         0x80,
                                         0x01, // Message ID (Service ID/Method ID)
                                         0x00,
                                         0x00,
                                         0x00,
                                         0x0a, // Length
                                         0x00,
                                         0x04,
                                         0x00,
                                         0x05, // Request ID (Client ID/Session ID)
                                         0x06,
                                         0x07,
                                         0x22,
                                         0x00, // Protocol version, Interface version, Message Type, Return Code
                                         0x09,
                                         0x10}; // Payload

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.11", 5001);

    // Initialize someip_handler
    someip_handler_ptr->init();
    someip_handler_ptr->set_message_handler(
        [&msg_handler_invoked](std::shared_ptr<message> msg, e_serializer serializer) { msg_handler_invoked = true; });
    someip_handler_ptr.reset();

    // Process Rx Msg (Expired someip_handler)
    udp_handler_ptr->notify_someip_handler_cbk_stub(server, client, byte_data);

    EXPECT_FALSE(msg_handler_invoked);
}

class SomeIpHandlerRxTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_tmr_thr_pool.set_max_size(5);
        m_someip_handler = std::make_shared<ara::com::someip::someip_handler>();

        m_someip_handler->init();

        m_rx_msg = nullptr;
        m_someip_handler->set_message_handler(
            [this](std::shared_ptr<message> msg, e_serializer serializer) { this->m_rx_msg = msg; });
    }

    void TearDown() override
    {
        m_tmr_thr_pool.stop();
        m_someip_map_handler.m_tx_subscribe_someip_map.clear();
        m_someip_handler.reset();
    }

    std::shared_ptr<ara::com::someip::someip_handler> m_someip_handler;
    std::shared_ptr<message> m_rx_msg = nullptr;
};

///
/// @brief Tests the behavior of processing rx message when received message is a Magic Cookie
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgMagicCookie)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t>
        rx_message{0xFF, 0xFF, 0x80, 0x00, 0x00, 0x00, 0x00, 0x08, 0xDE, 0xAD, 0xBE, 0xEF, 0x01, 0x01, 0x01, 0x00};

    // Execute Test
    m_someip_handler->m_tcp_handler->process_rx_msg_stub(server, client, rx_message);
    EXPECT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message has incomplete header
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgUdpIncompleteHeader)
{
    // Message to be received
    ara::core::Vector<uint8_t> rx_message{0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00};

    // Declare server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    EXPECT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// has an invalid length field
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgUdpMessageInvalidLength)
{
    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};

    // Declare server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    EXPECT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is an unknown service (service not configured)
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgEventUnknownService)
{
    // Declare server and client parameters
    ip_endpoint_t server("192.168.1.10", 9999);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x64, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};

    // Execute Test using TCP callback
    m_someip_handler->m_tcp_handler->process_rx_msg_stub(server, client, rx_message);
    EXPECT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is an event but there are no subscribe request for the event
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgEventNoSubscribe)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};

    // Execute Test
    m_someip_handler->m_tcp_handler->process_rx_msg_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a subscribed event
///
/// Expected:
/// - someip_handler's message handler is invoked (m_rx_msg is not null)
/// - message contents from message handler is correct
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgEventSubscribed)
{
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const event_id_t event              = 0x8002;

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(rx_message, e_serializer::E_SOMEIP);

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->endpoints.tcp.first               = "192.168.1.17";
    info->endpoints.tcp.second              = 5000;
    info->endpoints.udp.first               = "192.168.1.17";
    info->endpoints.udp.second              = 5000;
    info->state                             = e_subscriber_state::SUBSCRIBED;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Execute Test
    m_someip_handler->m_tcp_handler->process_rx_msg_stub(server, client, rx_message);
    ASSERT_NE(nullptr, m_rx_msg);

    std::shared_ptr<message_impl> actual_rx_msg = std::dynamic_pointer_cast<message_impl>(m_rx_msg);
    EXPECT_EQ(actual_rx_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(actual_rx_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(actual_rx_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(actual_rx_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(actual_rx_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(actual_rx_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(actual_rx_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(actual_rx_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(actual_rx_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is an event but subscribe status is pending
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - received event's information is stored
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgEventPending)
{
    // Initialize parameters
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const event_id_t event              = 0x8002;

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->endpoints.tcp.first               = "192.168.1.17";
    info->endpoints.tcp.second              = 5000;
    info->endpoints.udp.first               = "192.168.1.17";
    info->endpoints.udp.second              = 5000;
    info->state                             = e_subscriber_state::PENDING;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list.clear();
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Confirm that message handler is not invoked
    m_someip_handler->m_tcp_handler->process_rx_msg_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);

    // Confirm that tx_subscribe still exists
    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);
    ASSERT_NE(nullptr, event_info);

    // Confirm that init_event is added
    auto rx_event_info = event_info->rx_event_list.find(event);
    ASSERT_TRUE(rx_event_info != event_info->rx_event_list.end());
    ASSERT_NE(nullptr, rx_event_info->second);
    EXPECT_EQ(client, rx_event_info->second->dst_endpoint);
    EXPECT_EQ(rx_message, rx_event_info->second->msg);
    EXPECT_TRUE(rx_event_info->second->is_reliable);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is an event but subscribe status is pending
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - received event's information is not stored
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgEventUnsubscribed)
{
    // Initialize parameters
    const service_id_t service_id       = 0x0063;
    const instance_id_t instance_id     = 0x0013;
    const eventgroup_id_t eventgroup_id = 0x0001;
    const major_version_t major         = 0x01;
    const event_id_t event              = 0x8002;

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};

    // Add tx subscribe information to map
    std::shared_ptr<tx_subscribe_info> info = std::make_shared<tx_subscribe_info>();
    info->endpoints.tcp.first               = "192.168.1.17";
    info->endpoints.tcp.second              = 5000;
    info->endpoints.udp.first               = "192.168.1.17";
    info->endpoints.udp.second              = 5000;
    info->state                             = e_subscriber_state::UNSUBSCRIBED;
    info->eventgroup                        = eventgroup_id;
    info->major                             = major;
    info->rx_event_list.clear();
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major, event, info);

    // Confirm that message handler is not invoked
    m_someip_handler->m_tcp_handler->process_rx_msg_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);

    // Confirm that tx_subscribe still exists
    auto event_info = m_someip_map_handler.get_tx_subscribe(service_id, instance_id, eventgroup_id, major);
    ASSERT_NE(nullptr, event_info);

    // Confirm that init_event is not added
    auto rx_event_info = event_info->rx_event_list.find(event);
    ASSERT_TRUE(rx_event_info != event_info->rx_event_list.end());
    ASSERT_EQ(nullptr, rx_event_info->second);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is an event and received using multicast
///
/// Expected:
/// - someip_handler's message handler is invoked (m_rx_msg is not null)
/// - message contents from message handler is correct
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgEventUdpMulticast)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("224.244.224.245", 5001);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x80, 0x02, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x02, 0x00, 0x09, 0x10};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(rx_message, e_serializer::E_SOMEIP);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_NE(nullptr, m_rx_msg);

    std::shared_ptr<message_impl> actual_rx_msg = std::dynamic_pointer_cast<message_impl>(m_rx_msg);
    EXPECT_EQ(actual_rx_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(actual_rx_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(actual_rx_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(actual_rx_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(actual_rx_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(actual_rx_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(actual_rx_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(actual_rx_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(actual_rx_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (REQUEST) and is valid
///
/// Expected:
/// - someip_handler's message handler is invoked (m_rx_msg is not null)
/// - message contents from message handler is correct
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgRequestValidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x09, 0x10};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(rx_message, e_serializer::E_SOMEIP);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_NE(nullptr, m_rx_msg);

    std::shared_ptr<message_impl> actual_rx_msg = std::dynamic_pointer_cast<message_impl>(m_rx_msg);
    EXPECT_EQ(actual_rx_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(actual_rx_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(actual_rx_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(actual_rx_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(actual_rx_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(actual_rx_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(actual_rx_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(actual_rx_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(actual_rx_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (REQUEST_NO_RESPONSE) and is valid
///
/// Expected:
/// - someip_handler's message handler is invoked (m_rx_msg is not null)
/// - message contents from message handler is correct
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgRequestNoReturnValidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x01, 0x00, 0x09, 0x10};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(rx_message, e_serializer::E_SOMEIP);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_NE(nullptr, m_rx_msg);

    std::shared_ptr<message_impl> actual_rx_msg = std::dynamic_pointer_cast<message_impl>(m_rx_msg);
    EXPECT_EQ(actual_rx_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(actual_rx_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(actual_rx_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(actual_rx_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(actual_rx_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(actual_rx_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(actual_rx_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(actual_rx_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(actual_rx_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_REQUEST) and is valid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is invoked (rx_tp_invoked is true)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpRequestValidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x20, 0x00, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_TRUE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_REQUEST) and is valid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is invoked (rx_tp_invoked is true)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpRequestNoReturnValidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x21, 0x00, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_TRUE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (REQUEST) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgRequestInvalidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x64, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x00, 0x00, 0x09, 0x10};

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (REQUEST_NO_RESPONSE) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgRequestNoReturnInvalidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x64, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x01, 0x00, 0x09, 0x10};

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_REQUEST) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is not invoked (rx_tp_invoked is false)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpRequestInvalidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x64, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x20, 0x00, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_FALSE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_REQUEST) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is not invoked (rx_tp_invoked is false)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpRequestNoReturnInvalidRoute)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.17", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x64, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x21, 0x00, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_FALSE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (RESPONSE) and is valid
///
/// Expected:
/// - someip_handler's message handler is invoked (m_rx_msg is not null)
/// - message contents from message handler is correct
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgResponseValidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAB, 0x00, 0x01, 0x01, 0x01, 0x80, 0x00, 0x09, 0x10};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(rx_message, e_serializer::E_SOMEIP);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_NE(nullptr, m_rx_msg);

    std::shared_ptr<message_impl> actual_rx_msg = std::dynamic_pointer_cast<message_impl>(m_rx_msg);
    EXPECT_EQ(actual_rx_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(actual_rx_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(actual_rx_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(actual_rx_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(actual_rx_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(actual_rx_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(actual_rx_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(actual_rx_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(actual_rx_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (ERROR) and is valid
///
/// Expected:
/// - someip_handler's message handler is invoked (m_rx_msg is not null)
/// - message contents from message handler is correct
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgErrorValidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAB, 0x00, 0x01, 0x01, 0x01, 0x81, 0x01, 0x09, 0x10};
    std::shared_ptr<message_impl> expected_msg = std::make_shared<message_impl>(rx_message, e_serializer::E_SOMEIP);

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_NE(nullptr, m_rx_msg);

    std::shared_ptr<message_impl> actual_rx_msg = std::dynamic_pointer_cast<message_impl>(m_rx_msg);
    EXPECT_EQ(actual_rx_msg->get_service_id(), expected_msg->get_service_id());
    EXPECT_EQ(actual_rx_msg->get_method_id(), expected_msg->get_method_id());
    EXPECT_EQ(actual_rx_msg->get_length(), expected_msg->get_length());
    EXPECT_EQ(actual_rx_msg->get_request_id(), expected_msg->get_request_id());
    EXPECT_EQ(actual_rx_msg->get_protocol_version(), expected_msg->get_protocol_version());
    EXPECT_EQ(actual_rx_msg->get_interface_version(), expected_msg->get_interface_version());
    EXPECT_EQ(actual_rx_msg->get_message_type(), expected_msg->get_message_type());
    EXPECT_EQ(actual_rx_msg->get_return_code(), expected_msg->get_return_code());
    EXPECT_EQ(actual_rx_msg->get_message(), expected_msg->get_message());
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_RESPONSE) and is valid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is invoked (rx_tp_invoked is true)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpResponseValidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAB, 0x00, 0x01, 0x01, 0x01, 0xA0, 0x00, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_TRUE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_ERROR) and is valid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is invoked (rx_tp_invoked is true)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpErrorValidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0xAB, 0x00, 0x01, 0x01, 0x01, 0xA1, 0x01, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_TRUE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (RESPONSE) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgResponseInvalidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x01, 0x80, 0x00, 0x09, 0x10};

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (ERROR) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgErrorInvalidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x01, 0x81, 0x01, 0x09, 0x10};

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_RESPONSE) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is not invoked (rx_tp_invoked is false)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpResponseInvalidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x01, 0xA0, 0x00, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_FALSE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// is a method (TP_ERROR) and is invalid
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
/// - tp_handler's process_rx_tp_message is not invoked (rx_tp_invoked is false)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgTpErrorInvalidRequest)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x01, 0xA1, 0x01, 0x09, 0x10};

    // Execute Test
    rx_tp_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);

    ASSERT_EQ(nullptr, m_rx_msg);
    EXPECT_FALSE(rx_tp_invoked);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// has an unknown message type
///
/// Expected:
/// - someip_handler's message handler is not invoked (m_rx_msg is null)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgWrongMessageType)
{
    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6000);
    ip_endpoint_t client("192.168.1.20", 5000);

    // Message to be received
    ara::core::Vector<uint8_t> rx_message{
        0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xFF, 0x01, 0x01, 0xFF, 0x01, 0x09, 0x10};

    // Execute Test
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_EQ(nullptr, m_rx_msg);
}

///
/// @brief Tests the behavior of processing rx message when received message
/// contains multiple SOME/IP messages
///
/// Expected:
/// - accumulation_handler's parse_accumulated_data is invoked (rx_accum_invoked is true)
///
TEST_F(SomeIpHandlerRxTest, ProcessRxMsgUdpAccummulatedMessage)
{
    // Message to be received
    ara::core::Vector<uint8_t> rx_message{0x00, 0x63, 0x00, 0x01, 0x00, 0x00, 0x00, 0x08, 0x00, 0xAA, 0x00,
                                          0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x63, 0x00, 0x02, 0x00, 0x00,
                                          0x00, 0x08, 0x00, 0xAA, 0x00, 0x01, 0x01, 0x01, 0x01, 0x00};

    // Declare TCP server and client parameters
    ip_endpoint_t server("192.168.1.10", 6001);
    ip_endpoint_t client("192.168.1.11", 5001);

    // Execute Test
    rx_accum_invoked = false;
    m_someip_handler->m_udp_handler->notify_someip_handler_cbk_stub(server, client, rx_message);
    ASSERT_TRUE(rx_accum_invoked);
}

///
/// @brief Helper function that calls send_someip_msg
///
/// Expected:
/// - result flag value is equal to TRUE
///
void CallSendSomeipMessage(instance_id_t instance_id, std::weak_ptr<someip_handler> weak_ptr_someip)
{
    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    ara::core::Vector<uint8_t> msg_vector(8 + 8);
    msg->set_message(std::move(msg_vector));
    msg->set_service_id(0x0001);
    msg->set_event_id(0x8001);
    msg->set_length(0x10);
    msg->set_client_id(0x03);
    msg->set_session_id(0x04);
    msg->set_protocol_version(0x05);
    msg->set_interface_version(0x06);
    msg->set_message_type(e_message_type::REQUEST);
    msg->set_return_code(e_return_code::E_OK);
    msg->set_instance_id(instance_id);

    std::shared_ptr<someip_handler> someip_handler_ptr = weak_ptr_someip.lock();

    bool result = someip_handler_ptr->send_someip_msg(msg);

    // Check result
    EXPECT_TRUE(result);
}

///
/// @brief Test that checks sending of someip
///        notification message via tcp
///
/// Expected:
/// - send_someip_msg is reentrant
///
TEST_F(SomeIpHandlerTest, SendMultipleSomeIpMessage)
{
    constexpr unsigned int NUM_THREADS = 100;
    // Initialize parameters
    bool result               = false;
    instance_id_t instance_id = 0;

    std::shared_ptr<someip_handler> someip_handler_ptr = std::make_shared<someip_handler>();

    std::vector<std::thread> th;

    for (unsigned int i = 0; i < NUM_THREADS; ++i)
    {
        instance_id++;
        auto weak_ptr_someip = std::weak_ptr<someip_handler>(someip_handler_ptr);
        th.emplace_back(std::thread(CallSendSomeipMessage, instance_id, weak_ptr_someip));
    }

    for (auto& thread : th)
    {
        thread.join();
    }
}

/// @addtogroup SomeipHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipHandlerTest
///     :id: TS_UT_SomeipHandler_OnExpiryTxRequestRequestInfoNull
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that specified request id is deleted from the container
///     when the request id exists in the container. Deletion is confirmed
///     by using someip_map_handler::get_tx_request and checking that the tx
///     request map is empty. In addition, release_timer_thread has not been
///     called, as request_info ptr is null.
///
///     **Expected Result:**
///
///     - map returned by get_tx_request_map after deletion of the single entry
///       in the map is empty
///     - release_timer_thread has not been called
///
/// @endverbatim
TEST_F(SomeIpHandlerTest, OnExpiryTxRequestRequestInfoNull)
{
    // Request id that has nullptr request_info
    auto request = static_cast<request_id_t>(0x00000012);

    // Add it to tx request map.
    m_someip_map_handler.m_tx_request[request] = m_someip_map_handler.get_tx_request(request);

    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Trigger expiry of tx request
    someip_handler_ptr->on_expiry_tx_request(request);

    // Get tx request map.
    tx_request_map_t request_map = m_someip_map_handler.get_tx_request_map();

    // Map is empty.
    EXPECT_TRUE(request_map.empty());
    // Release timer thread not called because backing ptr is nullptr.
    EXPECT_FALSE(m_tmr_thr_pool.RELEASE_THREAD_CALLED);
}

/// @addtogroup SomeipHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipHandlerTest
///     :id: TS_UT_SomeipHandler_OnExpiryTXRequestRequestInfoPtrExpired
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that specified request id is deleted from the container
///     when the request id exists in the container. Deletion is confirmed
///     by using someip_map_handler::get_tx_request and checking that the tx
///     request map is empty. In addition, release_timer_thread has not been
///     called, as request_info weak ptr has expired.
///
///     **Expected Result:**
///
///     - map returned by get_tx_request_map after deletion of the single entry
///       in the map is empty
///     - release_timer_thread has not been called
///
/// @endverbatim
TEST_F(SomeIpHandlerTest, OnExpiryTXRequestRequestInfoPtrExpired)
{
    // Request id for which the shared ptr to request_info shall expire
    // as local variable in stub get_tx_request
    auto request = static_cast<request_id_t>(0x00000003);

    // Add request to tx request map.
    m_someip_map_handler.m_tx_request[request] = m_someip_map_handler.get_tx_request(request);

    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Trigger expiry of tx request.
    someip_handler_ptr->on_expiry_tx_request(request);

    // Get tx request map.
    tx_request_map_t request_map = m_someip_map_handler.get_tx_request_map();
    // Map should be empty.
    EXPECT_TRUE(request_map.empty());
    // Release timer thread not called because backing shared ptr has been deallocated.
    EXPECT_FALSE(m_tmr_thr_pool.RELEASE_THREAD_CALLED);
}

/// @addtogroup SomeipHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipHandlerTest
///     :id: TS_UT_SomeipHandler_OnExpiryTXRequestRequestInfoPtrNotExpired
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that specified request id is deleted from the container
///     when the request id exists in the container. Deletion is confirmed
///     by using someip_map_handler::get_tx_request and checking that the tx
///     request map is empty. In addition, release_timer_thread has been
///     called, as request_info shared ptr is static and not deallocated.
///
///     **Expected Result:**
///
///     - map returned by get_tx_request_map after deletion of the single entry
///       in the map is empty
///     - release_timer_thread has been called
///
/// @endverbatim
TEST_F(SomeIpHandlerRxTest, OnExpiryTXRequestRequestInfoPtrNotExpired)
{
    // Request id that has a request_info static shared_ptr
    // that makes the corresponding weak ptr not expire
    auto request                               = static_cast<request_id_t>(0x00000013);
    m_someip_map_handler.m_tx_request[request] = m_someip_map_handler.get_tx_request(request);

    std::shared_ptr<ara::com::someip::someip_handler> someip_handler_ptr
        = std::make_shared<ara::com::someip::someip_handler>();

    // Trigger expiry of tx request.
    someip_handler_ptr->on_expiry_tx_request(request);

    // Get tx request map.
    tx_request_map_t request_map = m_someip_map_handler.get_tx_request_map();
    // Map is empty.
    EXPECT_TRUE(request_map.empty());
    // Release timer thread called because backing shared ptr
    // for request_info not deallocated.
    EXPECT_TRUE(m_tmr_thr_pool.RELEASE_THREAD_CALLED);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
