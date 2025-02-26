#include "someip_map_types.h"

#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SomeIpMapTypesTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests that the service_key_s is comparable to another
/// service_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, ServiceKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};
    const minor_version_t minor{0x000000};

    service_key_s service_key_s_value;
    service_key_s dummy_service_key;

    // Set equal values for service_key_s and dummy service_key_s
    service_key_s_value.service  = service;
    service_key_s_value.instance = instance;
    service_key_s_value.major    = major;
    service_key_s_value.minor    = minor;

    dummy_service_key.service  = service;
    dummy_service_key.instance = instance;
    dummy_service_key.major    = major;
    dummy_service_key.minor    = minor;

    // Compare values of two service_key_s to trigger the structs inline operators
    lt_flag    = (service_key_s_value < dummy_service_key);
    equal_flag = (service_key_s_value == dummy_service_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the method_key_s is comparable to another
/// method_key_s instance
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, MethodKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const method_id_t method{0x0bbe};
    const major_version_t major{0x01};
    
    method_key_s method_key_s_value;
    method_key_s dummy_method_key;

    // Set equal values for method_key_s and dummy method_key_s
    method_key_s_value.service  = service;
    method_key_s_value.instance = instance;
    method_key_s_value.major    = major;
    method_key_s_value.method   = method;

    dummy_method_key.service  = service;
    dummy_method_key.instance = instance;
    dummy_method_key.major    = major;
    dummy_method_key.method   = method;

    // Compare values of two method_key_s to trigger the structs inline operators
    lt_flag    = (method_key_s_value < dummy_method_key);
    equal_flag = (method_key_s_value == dummy_method_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the event_key_s is comparable to another
/// event_key_s instance
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, EventKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const event_id_t event{0x0bbe};
    const major_version_t major{0x01};
    
    event_key_s event_key_s_value;
    event_key_s dummy_event_key;

    // Set equal values for event_key_s and dummy event_key_s
    event_key_s_value.service  = service;
    event_key_s_value.instance = instance;
    event_key_s_value.major    = major;
    event_key_s_value.event   = event;

    dummy_event_key.service  = service;
    dummy_event_key.instance = instance;
    dummy_event_key.major    = major;
    dummy_event_key.event   = event;

    // Compare values of two event_key_s to trigger the structs inline operators
    lt_flag    = (event_key_s_value < dummy_event_key);
    equal_flag = (event_key_s_value == dummy_event_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the route_key_s is comparable to another
/// route_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, RouteKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};

    route_key_s route_key_s_value;
    route_key_s dummy_route_key;

    // Set equal values for route_key_s and dummy route_key_s
    route_key_s_value.service  = service;
    route_key_s_value.instance = instance;
    route_key_s_value.major    = major;

    dummy_route_key.service  = service;
    dummy_route_key.instance = instance;
    dummy_route_key.major    = major;

    // Compare values of two route_key_s to trigger the structs inline operators
    lt_flag    = (route_key_s_value < dummy_route_key);
    equal_flag = (route_key_s_value == dummy_route_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the tx_route_key_s is comparable to another
/// tx_route_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, TxRouteKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};

    tx_route_key_s tx_route_key_s_value;
    tx_route_key_s dummy_tx_route_key;

    // Set equal values for tx_route_key_s and dummy tx_route_key_s
    tx_route_key_s_value.service  = service;
    tx_route_key_s_value.instance = instance;
    tx_route_key_s_value.major    = major;

    dummy_tx_route_key.service  = service;
    dummy_tx_route_key.instance = instance;
    dummy_tx_route_key.major    = major;

    // Compare values of two tx_route_key_s to trigger the structs inline operators
    lt_flag    = (tx_route_key_s_value < dummy_tx_route_key);
    equal_flag = (tx_route_key_s_value == dummy_tx_route_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the tx_event_key_s is comparable to another
/// tx_event_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, TxEventKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};
    const event_id_t event_id{0x8FFF};

    // Set equal values for tx_event_key_s and dummy tx_event_key_s
    tx_event_key_s tx_event_key_s_value{service, instance, major, event_id};
    tx_event_key_s dummy_tx_event_key{service, instance, major, event_id};

    // Compare values of two tx_event_key_s to trigger the structs inline operators
    lt_flag    = (tx_event_key_s_value < dummy_tx_event_key);
    equal_flag = (tx_event_key_s_value == dummy_tx_event_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the rx_route_key_s is comparable to another
/// rx_route_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, RxRouteKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const ara::core::String addr{"192.168.1.1"};
    const int port{5001};
    const bool is_reliable{false};
    const service_id_t service{0x0063};
    const major_version_t major{0x01};

    rx_route_key_s rx_route_key_s_value;
    rx_route_key_s dummy_rx_route_key;

    // Set equal values for rx_route_key_s and dummy rx_route_key_s
    rx_route_key_s_value.addr        = addr;
    rx_route_key_s_value.port        = port;
    rx_route_key_s_value.is_reliable = is_reliable;
    rx_route_key_s_value.service     = service;
    rx_route_key_s_value.major       = major;

    dummy_rx_route_key.addr        = addr;
    dummy_rx_route_key.port        = port;
    dummy_rx_route_key.is_reliable = is_reliable;
    dummy_rx_route_key.service     = service;
    dummy_rx_route_key.major       = major;

    // Compare values of two rx_route_key_s to trigger the structs inline operators
    lt_flag    = (rx_route_key_s_value < dummy_rx_route_key);
    equal_flag = (rx_route_key_s_value == dummy_rx_route_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the rx_eventgroup_key_s is comparable to another
/// rx_eventgroup_key_s instance
///
/// Expected:
/// - bool ne_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, RxEventgroupKeyStructInlineOperator)
{
    bool ne_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};
    const eventgroup_id_t eventgroup{0x04};

    event_endpoint_s endpoints;
    endpoints.tcp = std::make_pair("192.168.1.1", 5001);

    rx_eventgroup_key_s rx_eventgroup_key_s_value;
    rx_eventgroup_key_s dummy_rx_eventgroup_key;

    // Set equal values for rx_eventgroup_key_s and dummy rx_eventgroup_key_s
    rx_eventgroup_key_s_value.service    = service;
    rx_eventgroup_key_s_value.instance   = instance;
    rx_eventgroup_key_s_value.major      = major;
    rx_eventgroup_key_s_value.eventgroup = eventgroup;
    rx_eventgroup_key_s_value.endpoints  = endpoints;

    dummy_rx_eventgroup_key.service    = service;
    dummy_rx_eventgroup_key.instance   = instance;
    dummy_rx_eventgroup_key.major      = major;
    dummy_rx_eventgroup_key.eventgroup = eventgroup;
    dummy_rx_eventgroup_key.endpoints  = endpoints;

    // Compare values of two rx_eventgroup_key_s to trigger the structs inline operators
    ne_flag    = (rx_eventgroup_key_s_value < dummy_rx_eventgroup_key);
    equal_flag = (rx_eventgroup_key_s_value == dummy_rx_eventgroup_key);

    EXPECT_FALSE(ne_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the tx_subscribe_map_key_s is comparable to another
/// tx_subscribe_map_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, TxSubscribeMapKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};
    const eventgroup_id_t eventgroup{0x04};

    tx_subscribe_map_key_s tx_subs_map_key_s_value;
    tx_subscribe_map_key_s dummy_tx_subs_map_key;

    // Set equal values for tx_subscribe_map_key_s and dummy tx_subscribe_map_key_s
    tx_subs_map_key_s_value.service    = service;
    tx_subs_map_key_s_value.instance   = instance;
    tx_subs_map_key_s_value.major      = major;
    tx_subs_map_key_s_value.eventgroup = eventgroup;

    dummy_tx_subs_map_key.service    = service;
    dummy_tx_subs_map_key.instance   = instance;
    dummy_tx_subs_map_key.major      = major;
    dummy_tx_subs_map_key.eventgroup = eventgroup;

    // Compare values of two tx_subscribe_map_key_s to trigger the structs inline operators
    lt_flag    = (tx_subs_map_key_s_value < dummy_tx_subs_map_key);
    equal_flag = (tx_subs_map_key_s_value == dummy_tx_subs_map_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the ip_endpoint_sock_s is comparable to another
/// ip_endpoint_sock_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, IpEndpointSocketStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const ara::core::String addr{"192.168.1.1"};
    const int port{5001};

    ip_endpoint_sock_s ip_endpoint_sock_s_value;
    ip_endpoint_sock_s dummy_ip_endpoint_sock;

    // Set equal values for ip_endpoint_sock_s and dummy ip_endpoint_sock_s
    ip_endpoint_sock_s_value.addr = addr;
    ip_endpoint_sock_s_value.port = port;

    dummy_ip_endpoint_sock.addr = addr;
    dummy_ip_endpoint_sock.port = port;

    // Compare values of two ip_endpoint_sock_s to trigger the structs inline operators
    lt_flag    = (ip_endpoint_sock_s_value != dummy_ip_endpoint_sock);
    equal_flag = (ip_endpoint_sock_s_value == dummy_ip_endpoint_sock);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the eventgroup_key_s is comparable to another
/// eventgroup_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, EventgroupKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};
    const eventgroup_id_t eventgroup{0x04};
    const event_id_t event{0x05};

    eventgroup_key_s eventgroup_key_s_value;
    eventgroup_key_s dummy_eventgroup_key;

    // Set equal values for eventgroup_key_s and dummy eventgroup_key_s
    eventgroup_key_s_value.service    = service;
    eventgroup_key_s_value.instance   = instance;
    eventgroup_key_s_value.major      = major;
    eventgroup_key_s_value.eventgroup = eventgroup;
    eventgroup_key_s_value.event      = event;

    dummy_eventgroup_key.service    = service;
    dummy_eventgroup_key.instance   = instance;
    dummy_eventgroup_key.major      = major;
    dummy_eventgroup_key.eventgroup = eventgroup;
    dummy_eventgroup_key.event      = event;

    // Compare values of two eventgroup_key_s to trigger the structs inline operators
    lt_flag    = (eventgroup_key_s_value < dummy_eventgroup_key);
    equal_flag = (eventgroup_key_s_value == dummy_eventgroup_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the offer_value_s is comparable to another
/// offer_value_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, OfferValueStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const minor_version_t minor{0x01};
    const bool is_available{true};

    offer_value_s offer_value_s_value;
    offer_value_s dummy_offer_value;

    // Set equal values for offer_value_s and dummy offer_value_s
    offer_value_s_value.minor        = minor;
    offer_value_s_value.is_available = is_available;

    dummy_offer_value.minor        = minor;
    dummy_offer_value.is_available = is_available;

    // Compare values of two offer_value_s to trigger the structs inline operators
    lt_flag    = (offer_value_s_value < dummy_offer_value);
    equal_flag = (offer_value_s_value == dummy_offer_value);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the availability_handler_key_s is comparable to another
/// availability_handler_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, AvailabilityHandlerKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const service_id_t service{0x0063};
    const instance_id_t instance{0x0019};
    const major_version_t major{0x01};

    availability_handler_key_s availability_handler_key_s_value;
    availability_handler_key_s dummy_availability_handler_key;

    // Set equal values for availability_handler_key_s and dummy availability_handler_key_s
    availability_handler_key_s_value.service  = service;
    availability_handler_key_s_value.instance = instance;
    availability_handler_key_s_value.major    = major;

    dummy_availability_handler_key.service  = service;
    dummy_availability_handler_key.instance = instance;
    dummy_availability_handler_key.major    = major;

    // Compare values of two availability_handler_key_s to trigger the structs inline operators
    lt_flag    = (availability_handler_key_s_value < dummy_availability_handler_key);
    equal_flag = (availability_handler_key_s_value == dummy_availability_handler_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the availability_handler_minor_key_s is comparable to another
/// availability_handler_minor_key_s instance
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, AvailabilityHandlerMinorKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const minor_version_t minor{0x01};
    const bool any_flag{false};

    availability_handler_minor_key_s availability_handler_minor_key_s_value;
    availability_handler_minor_key_s dummy_availability_handler_minor_key;

    // Set equal values for availability_handler_minor_key_s and dummy availability_handler_minor_key_s
    availability_handler_minor_key_s_value.minor    = minor;
    availability_handler_minor_key_s_value.any_flag = any_flag;

    dummy_availability_handler_minor_key.minor    = minor;
    dummy_availability_handler_minor_key.any_flag = any_flag;

    // Compare values of two availability_handler_minor_key_s to trigger the structs inline operators
    lt_flag    = (availability_handler_minor_key_s_value < dummy_availability_handler_minor_key);
    equal_flag = (availability_handler_minor_key_s_value == dummy_availability_handler_minor_key);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}

///
/// @brief Tests that the rx_request_key_s is comparable to another
/// rx_request_key_s instance
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - bool lt_flag value is equal to false
/// - bool equal_flag value is equal to true
///
TEST_F(SomeIpMapTypesTest, RxRequestKeyStructInlineOperator)
{
    bool lt_flag{true};
    bool equal_flag{false};

    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};

    rx_request_key_s request_key1;
    rx_request_key_s request_key2;

    // Set equal values for request_key1 and request_key2
    request_key1.request_id  = request_id;
    request_key1.message_id  = message_id;
    request_key1.instance_id = instance_id;
   
    request_key2.request_id  = request_id;
    request_key2.message_id  = message_id;
    request_key2.instance_id = instance_id;

    // Compare values of two  rx_request_key_s to trigger the structs inline operators
    lt_flag    = (request_key1 < request_key2);
    equal_flag = (request_key1 == request_key2);

    EXPECT_FALSE(lt_flag);
    EXPECT_TRUE(equal_flag);
}
} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
