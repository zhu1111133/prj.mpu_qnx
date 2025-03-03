#include "entry_impl.h"
#include "ip_option_impl.h"

#include "gtest/gtest.h"
#include <tuple>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class IpOptionImplTest : public ::testing::Test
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
/// @brief Tests that the ip_option_impl() sets default values of member fields
///
/// Expected:
/// - get_port() will return 0x0000
/// - get_protocol() will return protocol_type::INIT
/// - get_reserved_() will return 0x00
///
TEST_F(IpOptionImplTest, ConstructorNoParamDefaultValues)
{
    const port_t port{0x0000};
    const uint8_t reserved{0x00};

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    EXPECT_EQ(ip_option_ptr->get_port(), port);
    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::INIT);
    EXPECT_EQ(ip_option_ptr->get_reserved_(), reserved);
}

///
/// @brief Tests that the ip_option_impl(uint16_t port, protocol_type protocol, IP_address_t address) sets
/// correct values for member fields based on param input values
///
/// Expected:
/// - get_port() will return 0x7fff
/// - get_protocol() will return protocol_type::UNKNOWN
/// - get_IP_address() will return vector of uint8 with {192, 168, 0, 10} value
///
TEST_F(IpOptionImplTest, ConstructorValidValues)
{
    const uint16_t port{0x7fff};
    const protocol_type protocol{protocol_type::UNKNOWN};
    IP_address_t address;
    address.push_back(192);
    address.push_back(168);
    address.push_back(0);
    address.push_back(10);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);

    EXPECT_EQ(ip_option_ptr->get_port(), port);
    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::UNKNOWN);
    EXPECT_EQ(ip_option_ptr->get_IP_address(), address);
}

///
/// @brief Tests that the ip_option_impl(uint8_t stream[], int size) sets correct values for member fields
/// based on value of stream param
///
/// Expected:
/// - get_reserved_() will return 0x00
/// - get_protocol() will return protocol_type::INIT
/// - get_port() will return 0x771b
///
TEST_F(IpOptionImplTest, ConstructorStreamParamInitType)
{
    const uint8_t reserved{0x00};
    const uint8_t protocol{0x00};
    const port_t port{0x771b};
    const int size{50};
    uint8_t stream[50];

    stream[0] = reserved;
    stream[1] = protocol;
    stream[2] = 0x77;
    stream[3] = 0x1b;

    for (int count = 4; count < size; count++)
    {
        stream[count] = 0xff;
    }

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(stream, size);

    EXPECT_EQ(ip_option_ptr->get_reserved_(), reserved);
    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::INIT);
    EXPECT_EQ(ip_option_ptr->get_port(), port);
}

///
/// @brief Tests that the get_protocol() returns the set protocol_type::INIT value
///
/// Expected:
/// - get_protocol() will return protocol_type::INIT
///
TEST_F(IpOptionImplTest, SetProtocolInitProtocolType)
{
    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_protocol(protocol_type::INIT);

    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::INIT);
}

///
/// @brief Tests that the get_protocol() returns the set protocol_type::TCP value
///
/// Expected:
/// - get_protocol() will return protocol_type::TCP
///
TEST_F(IpOptionImplTest, SetProtocolTcpProtocolType)
{
    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_protocol(protocol_type::TCP);

    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::TCP);
}

///
/// @brief Tests that the get_protocol() returns the set protocol_type::UDP value
///
/// Expected:
/// - get_protocol() will return protocol_type::UDP
///
TEST_F(IpOptionImplTest, SetProtocolUdpProtocolType)
{
    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_protocol(protocol_type::UDP);

    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::UDP);
}

///
/// @brief Tests that the get_protocol() returns the set protocol_type::UDP_TCP value
///
/// Expected:
/// - get_protocol() will return protocol_type::UDP_TCP
///
TEST_F(IpOptionImplTest, SetProtocolUdpTcpProtocolType)
{
    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_protocol(protocol_type::UDP_TCP);

    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::UDP_TCP);
}

///
/// @brief Tests that the get_protocol() returns the set protocol_type::UNKNOWN value
///
/// Expected:
/// - get_protocol() will return protocol_type::UNKNOWN
///
TEST_F(IpOptionImplTest, SetProtocolUnkownProtocolType)
{
    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_protocol(protocol_type::UNKNOWN);

    EXPECT_EQ(ip_option_ptr->get_protocol(), protocol_type::UNKNOWN);
}

///
/// @brief Tests that the get_port() returns the set port value of 0x7fff
///
/// Expected:
/// - get_port() will return 0x7fff
///
TEST_F(IpOptionImplTest, GetPortSet)
{
    const uint16_t port{0x7fff};

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_port(port);

    EXPECT_EQ(ip_option_ptr->get_port(), port);
}

///
/// @brief Tests that the get_reserved() returns the set reserved value of 0x7f
///
/// Expected:
/// - get_reserved() will return 0x7f
///
TEST_F(IpOptionImplTest, GetReservedSet)
{
    const uint8_t reserved{0x7f};

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();

    ip_option_ptr->set_reserved(reserved);

    EXPECT_EQ(ip_option_ptr->get_reserved_(), reserved);
}

///
/// @brief Tests that the get_IP_address() returns the set valid {192, 168, 0, 10} vector value
///
/// Expected:
/// - get_IP_address() will return uint8 vector with {192, 168, 0, 10} value
///
TEST_F(IpOptionImplTest, GetIpAddressValidOctet)
{
    const uint16_t port{0x771b};
    const protocol_type protocol{protocol_type::INIT};
    IP_address_t address;
    address.push_back(192);
    address.push_back(168);
    address.push_back(0);
    address.push_back(10);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    EXPECT_EQ(ip_option_ptr->get_IP_address(), address);
}

///
/// @brief Tests that the get_IP_address() returns the set invalid {192, 168, 0} vector value
///
/// Expected:
/// - get_IP_address() will return uint8 vector with {192, 168, 0} value
///
TEST_F(IpOptionImplTest, GetIpAddressInvalidOctet)
{
    const uint16_t port{0x771b};
    const protocol_type protocol{protocol_type::INIT};
    IP_address_t address;
    address.push_back(192);
    address.push_back(168);
    address.push_back(0);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    EXPECT_EQ(ip_option_ptr->get_IP_address(), address);
}

///
/// @brief helper function for asserting convert_to_bytes() test cases
///
void ConverToBytesTest(const uint16_t port, protocol_type protocol, IP_address_t address, option_type type, ara::core::Vector<uint8_t>& p_vector)
{
    const uint16_t length{0x0009};

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    ip_option_ptr->set_type(type);
    ip_option_ptr->set_length(length);

    ip_option_ptr->convert_to_bytes(p_vector);
}


///
/// @brief Tests that the convert_to_bytes() returns the set ip address, port, protocol and default reserved value when
//  option_type set is IPv4_ENDPOINT
///
/// Expected:
/// - p_vector.size() is equal to 8 bytes
/// - p_vector[0] is equal to 192
/// - p_vector[1] is equal to 168
/// - p_vector[2] is equal to 0
/// - p_vector[3] is equal to 10
/// - p_vector[4] is equal to 0
/// - p_vector[5] is equal to 0x06
/// - p_vector[6] is equal to 0x77
/// - p_vector[7] is equal to 0x1b
///
TEST_F(IpOptionImplTest, ConvertToBytesIpv4EndpointOptionType)
{
    ara::core::Vector<uint8_t> p_vector;
    ara::core::Vector<uint8_t> expected{192, 168, 0, 10, 0, (uint8_t)protocol_type::UDP, 0x77, 0x1b};
    size_t expected_size{8};
    ConverToBytesTest(0x771b, protocol_type::UDP, {192, 168, 0, 10}, option_type::IPv4_ENDPOINT, p_vector);
    EXPECT_EQ(p_vector.size(), expected_size);
    EXPECT_EQ(p_vector, expected);
}

///
/// @brief Tests that the convert_to_bytes() returns the set ip address, port, protocol and default reserved value when
//  option_type set is IPv4_MULTICAST
///
/// Expected:
/// - p_vector.size() is equal to 8 bytes
/// - p_vector[0] is equal to 192
/// - p_vector[1] is equal to 168
/// - p_vector[2] is equal to 0
/// - p_vector[3] is equal to 10
/// - p_vector[4] is equal to 0
/// - p_vector[5] is equal to 0x06
/// - p_vector[6] is equal to 0x77
/// - p_vector[7] is equal to 0x1b
///
TEST_F(IpOptionImplTest, ConvertToBytesIpv4MulticastOptionType)
{
    ara::core::Vector<uint8_t> p_vector;
    ara::core::Vector<uint8_t> expected{192, 168, 0, 10, 0, (uint8_t)protocol_type::UDP, 0x77, 0x1b};
    size_t expected_size{8};
    ConverToBytesTest(0x771b, protocol_type::UDP, {192, 168, 0, 10}, option_type::IPv4_MULTICAST, p_vector);
    EXPECT_EQ(p_vector.size(), expected_size);
    EXPECT_EQ(p_vector, expected);
}

///
/// @brief Tests that the convert_to_bytes() returns the set port, protocol and default reserved value when option_type
/// set is UNKNOWN
///
/// Expected:
/// - p_vector.size() is equal to 4 bytes
/// - p_vector[0] is equal to 0
/// - p_vector[1] is equal to 0x06
/// - p_vector[2] is equal to 0x77
/// - p_vector[3] is equal to 0x1b
///
TEST_F(IpOptionImplTest, ConvertToBytesUnknownOptionType)
{
    ara::core::Vector<uint8_t> p_vector;
    ara::core::Vector<uint8_t> expected{0, (uint8_t)protocol_type::UDP, 0x77, 0x1b};
    size_t expected_size{4};
    ConverToBytesTest(0x771b, protocol_type::UDP, {192, 168, 0, 10}, option_type::UNKNOWN, p_vector);
    EXPECT_EQ(p_vector.size(), expected_size);
    EXPECT_EQ(p_vector, expected);
    
}

///
/// @brief Tests that the convert_to_bytes() returns an empty vector when ip address is invalid but the capacity remain the same
///
/// Expected:
/// - p_vector is empty
/// - p_vector capacity is reset to 0
///
TEST_F(IpOptionImplTest, ConvertToBytesInvalidIpAddress)
{
    ara::core::Vector<uint8_t> p_vector;
    const size_t expected_cap{4};

    // dummy data to test deallocating memory handling of the target fn
    p_vector.push_back(0x0A);
    p_vector.push_back(0x0B);
    p_vector.push_back(0x0C);
    p_vector.push_back(0x0D);
    EXPECT_EQ(p_vector.capacity(), expected_cap);

    ConverToBytesTest(0x771b, protocol_type::UDP, {192, 168, 0}, option_type::IPv4_ENDPOINT, p_vector);
    EXPECT_TRUE(p_vector.empty());
    // capacity is still 4 after the vector is cleared as shrink_to_fit() is not used
    EXPECT_EQ(p_vector.capacity(), expected_cap);
}

///
/// @brief Tests that the convert_to_bytes() returns an empty vector when length is invalid
///
/// Expected:
/// - p_vector is empty
/// - p_vector capacity is reset to 0
///
TEST_F(IpOptionImplTest, ConvertToBytesInvalidMessageLength)
{
    const uint16_t port{0x771b};
    const uint16_t length{0x0008};
    const protocol_type protocol{protocol_type::UDP};
    const size_t expected_cap{4};

    ara::core::Vector<uint8_t> p_vector;
    IP_address_t address;
    address.push_back(192);
    address.push_back(168);
    address.push_back(0);
    address.push_back(10);

    // dummy data to test deallocating memory handling of the target fn
    p_vector.push_back(0x0A);
    p_vector.push_back(0x0B);
    p_vector.push_back(0x0C);
    p_vector.push_back(0x0D);
    EXPECT_EQ(p_vector.capacity(), expected_cap);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    ip_option_ptr->set_type(option_type::IPv4_ENDPOINT);
    ip_option_ptr->set_length(length);

    ip_option_ptr->convert_to_bytes(p_vector);

    EXPECT_TRUE(p_vector.empty());
    // capacity is still 4 after the vector is cleared as shrink_to_fit() is not used
    EXPECT_EQ(p_vector.capacity(), expected_cap);
}

///
/// @brief Helper function  for vector_set_ip_option() test cases
///- creates an ip_option instance and executes vector_set_ip_option()
///- returns return value of vector_set_ip_option() operation
///
bool vectorSetIpOptionTest(option_type type)
{
    const uint16_t port{0x771b};
    const uint16_t length{0x0009};
    const protocol_type protocol{protocol_type::UDP};
    IP_address_t address{192, 168, 0, 10};
    vector_converter_impl option_byte_vector;

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    ip_option_ptr->set_type(type);
    ip_option_ptr->set_length(length);

    return (ip_option_ptr->vector_set_ip_option(option_byte_vector));
}

///
/// @brief Tests that the vector_set_ip_option() returns true when option_type set is IPv4_ENDPOINT
///
/// Expected:
/// - vector_set_ip_option() will return true
///
TEST_F(IpOptionImplTest, VectorSetIpOptionIpv4EndpointOptionType)
{
    EXPECT_TRUE(vectorSetIpOptionTest(option_type::IPv4_ENDPOINT));
}

///
/// @brief Tests that the vector_set_ip_option() returns true when option_type set is IPv4_MULTICAST
///
/// Expected:
/// - vector_set_ip_option() will return true
///
TEST_F(IpOptionImplTest, VectorSetIpOptionIpv4MulticastOptionType)
{
    EXPECT_TRUE(vectorSetIpOptionTest(option_type::IPv4_MULTICAST));
}

///
/// @brief Tests that the vector_set_ip_option() returns true when option_type set is UNKNOWN
///
/// Expected:
/// - vector_set_ip_option() will return true
///
TEST_F(IpOptionImplTest, VectorSetIpOptionUnknownOptionType)
{
    EXPECT_TRUE(vectorSetIpOptionTest(option_type::UNKNOWN));
}

///
/// @brief Tests that the vector_set_ip_option() returns false when ip address set is invalid
///
/// Expected:
/// - vector_set_ip_option() will return false
///
TEST_F(IpOptionImplTest, VectorSetIpOptionInvalidIpAddress)
{
    const uint16_t port{0x771b};
    const uint16_t length{0x0009};
    const protocol_type protocol{protocol_type::UDP};
    IP_address_t address;
    vector_converter_impl option_byte_vector;

    address.push_back(192);
    address.push_back(168);
    address.push_back(10);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    ip_option_ptr->set_type(option_type::IPv4_ENDPOINT);
    ip_option_ptr->set_length(length);

    EXPECT_FALSE(ip_option_ptr->vector_set_ip_option(option_byte_vector));
}

///
/// @brief Tests that the vector_set_ip_option() returns false when length set is invalid
///
/// Expected:
/// - vector_set_ip_option() will return false
///
TEST_F(IpOptionImplTest, VectorSetIpOptionInvalidMessageLength)
{
    const uint16_t port{0x771b};
    const uint16_t length{0x0000};
    const protocol_type protocol{protocol_type::UDP};
    IP_address_t address;
    vector_converter_impl option_byte_vector;

    address.push_back(192);
    address.push_back(168);
    address.push_back(0);
    address.push_back(10);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    ip_option_ptr->set_type(option_type::IPv4_ENDPOINT);
    ip_option_ptr->set_length(length);

    EXPECT_FALSE(ip_option_ptr->vector_set_ip_option(option_byte_vector));
}

///
/// @brief Tests that the vector_set_ip_option() returns true when option_type is not set
///
/// Expected:
/// - vector_set_ip_option() will return true
///
TEST_F(IpOptionImplTest, VectorSetIpOptionOptionTypeNotSet)
{
    const uint16_t port{0x771b};
    const uint16_t length{0x0009};
    const protocol_type protocol{protocol_type::UDP};
    IP_address_t address;
    vector_converter_impl option_byte_vector;

    address.push_back(192);
    address.push_back(168);
    address.push_back(0);
    address.push_back(10);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);
    ip_option_ptr->set_length(length);

    EXPECT_TRUE(ip_option_ptr->vector_set_ip_option(option_byte_vector));
}

///
/// @brief helper function for vector_get_ip_option() test cases
///
/// @return
/// array of uint8 with expected stream value
uint8_t* createStream(uint8_t protocol, IP_address_t& address, int& size)
{
    const uint8_t octet_1{192};
    const uint8_t octet_2{168};
    const uint8_t octet_3{0};
    const uint8_t octet_4{10};
    const uint8_t reserved{0x00};
    static uint8_t stream[50];

    size = 50;

    stream[0] = octet_1;
    stream[1] = octet_2;
    stream[2] = octet_3;
    stream[3] = octet_4;
    stream[4] = reserved;
    stream[5] = protocol;
    stream[6] = 0x77;
    stream[7] = 0x1b;

    for (int count = 8; count < size; count++)
    {
        stream[count] = 0xff;
    }

    address.push_back(octet_1);
    address.push_back(octet_2);
    address.push_back(octet_3);
    address.push_back(octet_4);

    return stream;
}

///
/// @brief helper function for asserting vector_get_ip_option() test cases
/// - creates ip_option instance and executes vector_get_ip_option()
/// - returns a tuple with address, reserved, port and protocol values generated from vector_get_ip_option()
///
std::tuple<IP_address_t, uint8_t, port_t, protocol_type>  vectorGetIpOptTest(uint8_t protocol)
{
    int size;
    vector_converter_impl bytes;
    IP_address_t address;

    auto stream = createStream(protocol, address, size);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>();
    ip_option_ptr->set_type(option_type::IPv4_ENDPOINT);
    bytes.base_vector_.insert(bytes.base_vector_.end(), stream, stream + size);

    ip_option_ptr->vector_get_ip_option(bytes);

    return std::make_tuple(ip_option_ptr->get_IP_address(), ip_option_ptr->get_reserved_(), ip_option_ptr->get_port(), ip_option_ptr->get_protocol());
}

///
/// @brief Tests that the vector_get_ip_option() will set field members (ip address, reserved, protocol(INIT) and port)
/// based on stream bytes set
///
/// Expected:
/// - get_IP_address() will return 192.168.0.10
/// - get_reserved_() will return 0
/// - get_protocol() will return protocol_type::INIT
/// - get_port() will return 0x771b
///
TEST_F(IpOptionImplTest, VectorGetIpOptionTypeInit)
{
    IP_address_t address, expected_addr{192, 168, 0, 10};
    uint8_t reserved;
    port_t port;
    protocol_type type;

    std::tie(address, reserved, port, type) = vectorGetIpOptTest(0x00);

    EXPECT_EQ(address, expected_addr);
    EXPECT_EQ(reserved, 0);
    EXPECT_EQ(type, protocol_type::INIT);
    EXPECT_EQ(port, 0x771b);
}


///
/// @brief Tests that the vector_get_ip_option() will set field members (ip address, reserved, protocol(TCP) and port)
/// based on stream bytes set
///
/// Expected:
/// - get_IP_address() will return 192.168.0.10
/// - get_reserved_() will return 0
/// - get_protocol() will return protocol_type::TCP
/// - get_port() will return 0x771b
///
TEST_F(IpOptionImplTest, VectorGetIpOptionTypeTcp)
{
    IP_address_t address, expected_addr{192, 168, 0, 10};
    uint8_t reserved;
    port_t port;
    protocol_type type;

    std::tie(address, reserved, port, type) = vectorGetIpOptTest(0x06);

    EXPECT_EQ(address, expected_addr);
    EXPECT_EQ(reserved, 0);
    EXPECT_EQ(type, protocol_type::TCP);
    EXPECT_EQ(port, 0x771b);
}


///
/// @brief Tests that the vector_get_ip_option() will set field members (ip address, reserved, protocol(UDP) and port)
/// based on stream bytes set
///
/// Expected:
/// - get_IP_address() will return 192.168.0.10
/// - get_reserved_() will return 0
/// - get_protocol() will return protocol_type::UDP
/// - get_port() will return 0x771b
///
TEST_F(IpOptionImplTest, VectorGetIpOptionTypeUdp)
{
    IP_address_t address, expected_addr{192, 168, 0, 10};
    uint8_t reserved;
    port_t port;
    protocol_type type;

    std::tie(address, reserved, port, type) = vectorGetIpOptTest(0x11);

    EXPECT_EQ(address, expected_addr);
    EXPECT_EQ(reserved, 0);
    EXPECT_EQ(type, protocol_type::UDP);
    EXPECT_EQ(port, 0x771b);
}


///
/// @brief Tests that the vector_get_ip_option() will set field members (ip address, reserved, protocol(UDP_TCP) and
/// port) based on stream bytes set
///
/// Expected:
/// - get_IP_address() will return 192.168.0.10
/// - get_reserved_() will return 0
/// - get_protocol() will return protocol_type::UDP_TCP
/// - get_port() will return 0x771b
///
TEST_F(IpOptionImplTest, VectorGetIpOptionTypeUdpTcp)
{
    IP_address_t address, expected_addr{192, 168, 0, 10};
    uint8_t reserved;
    port_t port;
    protocol_type type;

    std::tie(address, reserved, port, type) = vectorGetIpOptTest(0x17);

    EXPECT_EQ(address, expected_addr);
    EXPECT_EQ(reserved, 0);
    EXPECT_EQ(type, protocol_type::UDP_TCP);
    EXPECT_EQ(port, 0x771b);
}

///
/// @brief Tests that the vector_get_ip_option() will set field members (ip address, reserved, protocol(UNKNOWN) and
/// port) based on stream bytes set
///
/// Expected:
/// - get_IP_address() will return uint8 vector with {192, 168, 0, 10} value
/// - get_reserved_() will return 0
/// - get_protocol() will return protocol_type::UNKNOWN
/// - get_port() will return 0x771b
///
TEST_F(IpOptionImplTest, VectorGetIpOptionTypeUnknown)
{
    IP_address_t address, expected_addr{192, 168, 0, 10};
    uint8_t reserved;
    port_t port;
    protocol_type type;

    std::tie(address, reserved, port, type) = vectorGetIpOptTest(0xff);

    EXPECT_EQ(address, expected_addr);
    EXPECT_EQ(reserved, 0);
    EXPECT_EQ(type, protocol_type::UNKNOWN);
    EXPECT_EQ(port, 0x771b);
}

///
/// @brief Tests that the get_IP_address_integer() will return integer format of set IP address
///
/// Expected:
/// - get_IP_address_integer() will return 0xffffffff for IP Address (255.255.255.255) value
///
TEST_F(IpOptionImplTest, GetIpAddressIntegerMaxValue)
{
    const uint16_t port{0x771b};
    const protocol_type protocol{protocol_type::UDP};
    IP_address_t address;

    address.push_back(255);
    address.push_back(255);
    address.push_back(255);
    address.push_back(255);

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);

    EXPECT_EQ(ip_option_ptr->get_IP_address_integer(), 0xffffffff);
}

///
/// @brief Tests that the get_IP_address_integer() will return 0 when IP_address_t is empty
///
/// Expected:
/// - get_IP_address_integer() will return 0x00000000
///
TEST_F(IpOptionImplTest, GetIpAddressIntegerEmptyValue)
{
    const uint16_t port{0x771b};
    const protocol_type protocol{protocol_type::UDP};
    IP_address_t address;

    std::shared_ptr<ip_option_impl> ip_option_ptr = std::make_shared<ip_option_impl>(port, protocol, address);

    EXPECT_EQ(ip_option_ptr->get_IP_address_integer(), 0x00000000);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara