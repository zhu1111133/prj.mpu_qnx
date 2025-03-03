#include "primitive_types.h"

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class PrimitiveTypesTest : public ::testing::Test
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
/// @brief Tests that the source_endpoint_s object is comparable
/// to another source_endpoint_s object using operator==
///
/// Expected:
/// - operator== returns true (bool) when left and right operands are equal
/// - operator== returns false (bool) when left operand is less than right operand
/// - operator== returns false (bool) when left operand is greater than right operand
///
TEST_F(PrimitiveTypesTest, SourceEndpointSTestIsEqualOp)
{
    source_endpoint_s source_endpoint_value1;
    source_endpoint_s source_endpoint_value2;

    source_endpoint_value1.ip_addr  = "192.168.1.10";
    source_endpoint_value1.tcp_port = 0x0001;
    source_endpoint_value1.udp_port = 0x0002;

    source_endpoint_value2.ip_addr  = "192.168.1.10";
    source_endpoint_value2.tcp_port = 0x0001;
    source_endpoint_value2.udp_port = 0x0002;

    // Test operator when first param is equal to second param
    EXPECT_TRUE(source_endpoint_value1 == source_endpoint_value2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    source_endpoint_value1.tcp_port = 0x01;
    source_endpoint_value2.tcp_port = 0x02;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_FALSE(source_endpoint_value1 == source_endpoint_value2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(source_endpoint_value2 == source_endpoint_value1);
}

///
/// @brief Tests that the source_endpoint_s object is comparable
/// to another source_endpoint_s object using operator<
///
/// Expected:
/// - operator< returns false (bool) when left and right operands are equal
/// - operator< returns true (bool) when left operand is less than right operand
/// - operator< returns false (bool) when left operand is greater than right operand
///
TEST_F(PrimitiveTypesTest, SourceEndpointSTestLessThanOp)
{
    source_endpoint_s source_endpoint_value1;
    source_endpoint_s source_endpoint_value2;

    source_endpoint_value1.ip_addr  = "192.168.1.10";
    source_endpoint_value1.tcp_port = 0x0001;
    source_endpoint_value1.udp_port = 0x0002;

    source_endpoint_value2.ip_addr  = "192.168.1.10";
    source_endpoint_value2.tcp_port = 0x0001;
    source_endpoint_value2.udp_port = 0x0002;

    // Test operator when when left and right operands are equal
    EXPECT_FALSE(source_endpoint_value1 < source_endpoint_value2);

    // Set value2 > value1
    source_endpoint_value1.tcp_port = 0x01;
    source_endpoint_value2.tcp_port = 0x02;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_TRUE(source_endpoint_value1 < source_endpoint_value2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(source_endpoint_value2 < source_endpoint_value1);
}

///
/// @brief Tests that the source_endpoint_s object is initialized with default values
///
/// Expected:
/// - source_endpoint_value.ip_addr is empty
/// - source_endpoint_value.tcp_port is 0
/// - source_endpoint_value.udp_port is 0
///
TEST_F(PrimitiveTypesTest, SourceEndpointSCheckInitialValues)
{
    source_endpoint_s source_endpoint_value;
    const port_t expected_port{0};

    EXPECT_TRUE(source_endpoint_value.ip_addr.empty());
    EXPECT_EQ(expected_port, source_endpoint_value.tcp_port);
    EXPECT_EQ(expected_port, source_endpoint_value.udp_port);
}

///
/// @brief Tests that the so_addr_info object is comparable
/// to another so_addr_info object using operator==
///
/// Expected:
/// - operator== returns true (bool) when left and right operands are equal
/// - operator== returns false (bool) when left operand is less than right operand
/// - operator== returns false (bool) when left operand is greater than right operand
///
TEST_F(PrimitiveTypesTest, SoAddrInfoTestIsEqualOp)
{
    so_addr_info so_addr_info_value1;
    so_addr_info so_addr_info_value2;

    so_addr_info_value1.is_reliable = false;
    so_addr_info_value1.port        = 0x8000;
    so_addr_info_value1.addr        = "192.168.1.10";
    so_addr_info_value1.socket_type = e_socket_type::UNKNOWN;

    so_addr_info_value2.is_reliable = false;
    so_addr_info_value2.port        = 0x8000;
    so_addr_info_value2.addr        = "192.168.1.10";
    so_addr_info_value2.socket_type = e_socket_type::UNKNOWN;

    // Test operator when when left and right operands are equal
    EXPECT_TRUE(so_addr_info_value1 == so_addr_info_value2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    so_addr_info_value2.port = 0x8001;
    so_addr_info_value2.addr = "192.168.1.20";

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_FALSE(so_addr_info_value1 == so_addr_info_value2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(so_addr_info_value2 == so_addr_info_value1);
}

///
/// @brief Tests that the so_addr_info object is comparable
/// to another so_addr_info object using operator<
///
/// Expected:
/// - operator< returns false (bool) when left and right operands are equal
/// - operator< returns true (bool) when left operand is less than right operand
/// - operator< returns false (bool) when left operand is greater than right operand
///
TEST_F(PrimitiveTypesTest, SoAddrInfoTestLessThanOp)
{
    so_addr_info so_addr_info_value1;
    so_addr_info so_addr_info_value2;

    so_addr_info_value1.is_reliable = false;
    so_addr_info_value1.port        = 0x8000;
    so_addr_info_value1.addr        = "192.168.1.10";
    so_addr_info_value1.socket_type = e_socket_type::UNKNOWN;

    so_addr_info_value2.is_reliable = false;
    so_addr_info_value2.port        = 0x8000;
    so_addr_info_value2.addr        = "192.168.1.10";
    so_addr_info_value2.socket_type = e_socket_type::UNKNOWN;

    // Test operator when when left and right operands are equal
    EXPECT_FALSE(so_addr_info_value1 < so_addr_info_value2);

    // Set value2 > value1
    so_addr_info_value2.port = 0x8001;
    so_addr_info_value2.addr = "192.168.1.20";

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_TRUE(so_addr_info_value1 < so_addr_info_value2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(so_addr_info_value2 < so_addr_info_value1);
}

///
/// @brief Tests that the so_addr_info object is initialized with default values
///
/// Expected:
/// - so_addr_info_value.is_reliable is initialized with (bool) false value
/// - so_addr_info_value.port is initialized with 0 value
/// - so_addr_info_value.addr is initialized with empty string value
/// - so_addr_info_value.socket_type is initialized with e_socket_type::UNKNOWN value
///
TEST_F(PrimitiveTypesTest, SoAddrInfoCheckInitialValues)
{
    so_addr_info so_addr_info_value;
    const port_t expected_port{0};

    EXPECT_FALSE(so_addr_info_value.is_reliable);
    EXPECT_EQ(expected_port, so_addr_info_value.port);
    EXPECT_TRUE(so_addr_info_value.addr.empty());
    EXPECT_EQ(e_socket_type::UNKNOWN, so_addr_info_value.socket_type);
}

///
/// @brief Tests that the event_endpoint_s object is initialized with default values
///
/// Expected:
/// - event_endpoint_value.tcp.first is initialized with empty string
/// - event_endpoint_value.udp.first is initialized with empty string
/// - event_endpoint_value.multicast.first is initialized with empty string
/// - event_endpoint_value.tcp.second is initialized with 0
/// - event_endpoint_value.udp.second is initialized with 0
/// - event_endpoint_value.multicast.second is initialized with 0
///
TEST_F(PrimitiveTypesTest, EventEndpointSCheckInitialValues)
{
    event_endpoint_s event_endpoint_value;
    const port_t expected_port{0};

    EXPECT_TRUE(event_endpoint_value.tcp.first.empty());
    EXPECT_TRUE(event_endpoint_value.udp.first.empty());
    EXPECT_TRUE(event_endpoint_value.multicast.first.empty());

    EXPECT_EQ(expected_port, event_endpoint_value.tcp.second);
    EXPECT_EQ(expected_port, event_endpoint_value.udp.second);
    EXPECT_EQ(expected_port, event_endpoint_value.multicast.second);
}

///
/// @brief Tests that the event_endpoint_s object is comparable
/// to another event_endpoint_s object using operator==
///
/// Expected:
/// - operator== returns true (bool) when left and right operands are equal
/// - operator== returns false (bool) when left operand is less than right operand
/// - operator== returns false (bool) when left operand is greater than right operand
///
TEST_F(PrimitiveTypesTest, EventEndpointSTestIsEqualOp)
{
    event_endpoint_s event_endpoint_value1;
    event_endpoint_s event_endpoint_value2;

    event_endpoint_value1.tcp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);
    event_endpoint_value1.udp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);

    event_endpoint_value2.tcp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);
    event_endpoint_value2.udp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);

    // Test operator when when left and right operands are equal
    EXPECT_TRUE(event_endpoint_value1 == event_endpoint_value2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    event_endpoint_value2.tcp.second = 0x9000;
    event_endpoint_value2.udp.second = 0x9000;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_FALSE(event_endpoint_value1 == event_endpoint_value2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(event_endpoint_value2 == event_endpoint_value1);
}

///
/// @brief Tests that the event_endpoint_s object is comparable
/// to another event_endpoint_s object using operator<
///
/// Expected:
/// - operator< returns false (bool) when left and right operands are equal
/// - operator< returns true (bool) when left operand is less than right operand
/// - operator< returns false (bool) when left operand is greater than right operand
///
TEST_F(PrimitiveTypesTest, EventEndpointSTestLessThanOp)
{
    event_endpoint_s event_endpoint_value1;
    event_endpoint_s event_endpoint_value2;

    event_endpoint_value1.tcp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);
    event_endpoint_value1.udp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);

    event_endpoint_value2.tcp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);
    event_endpoint_value2.udp       = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x8000);

    // Test operator when when left and right operands are equal
    EXPECT_FALSE(event_endpoint_value1 < event_endpoint_value2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    event_endpoint_value2.tcp.second = 0x9000;
    event_endpoint_value2.udp.second = 0x9000;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_TRUE(event_endpoint_value1 < event_endpoint_value2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(event_endpoint_value2 < event_endpoint_value1);
}

///
/// @brief Tests that the service_discovery_config_s object is initialized with default values
///
/// Expected:
/// - service_discovery_config_value.port is initialized with 0
/// - service_discovery_config_value.src_ipv4_address is initialized with empty string
/// - service_discovery_config_value.dst_ipv4_multicast_address is initialized with empty string
/// - service_discovery_config_value.network_mask is initialized with empty string
///
TEST_F(PrimitiveTypesTest, SDConfigSCheckInitialValues)
{
    service_discovery_config_s service_discovery_config_value;
    const port_t expected_port{0};

    EXPECT_EQ(expected_port, service_discovery_config_value.port);
    EXPECT_TRUE(service_discovery_config_value.src_ipv4_address.empty());
    EXPECT_TRUE(service_discovery_config_value.dst_ipv4_multicast_address.empty());
    EXPECT_TRUE(service_discovery_config_value.network_mask.empty());
}

///
/// @brief Tests that the response_delay_s and  object is initialized with default values
///
/// Expected:
/// - response_delay_value.minimum_delay.value is initialized with 0
/// - response_delay_value.minimum_delay.is_set is initialized with (bool) false value
/// - response_delay_value.minimum_delay.is_misconfig is initialized with (bool) false value
/// - response_delay_value.maximum_delay.value is initialized with 0
/// - response_delay_value.maximum_delay.is_set is initialized with (bool) false value
/// - response_delay_value.maximum_delay.is_misconfig is initialized with (bool) false value
///
TEST_F(PrimitiveTypesTest, ResponseDelayConfigParamSCheckInitialValues)
{
    response_delay_s response_delay_value;
    const delay_t expected_value{0};

    EXPECT_EQ(expected_value, response_delay_value.minimum_delay.value);
    EXPECT_FALSE(response_delay_value.minimum_delay.is_set);
    EXPECT_FALSE(response_delay_value.minimum_delay.is_misconfig);

    EXPECT_EQ(expected_value, response_delay_value.maximum_delay.value);
    EXPECT_FALSE(response_delay_value.maximum_delay.is_set);
    EXPECT_FALSE(response_delay_value.maximum_delay.is_misconfig);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
