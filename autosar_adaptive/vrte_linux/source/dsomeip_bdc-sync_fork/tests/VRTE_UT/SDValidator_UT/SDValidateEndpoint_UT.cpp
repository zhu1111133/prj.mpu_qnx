#include "gtest/gtest.h"

#define private public
#include "sd_validator.h"
#undef private

#include "ara/core/vector.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDValidateEndpointTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize options
        m_multicast_option               = std::make_shared<ip_option_impl>();
        m_multicast_option->m_type       = option_type::IPv4_MULTICAST;
        m_multicast_option->m_port       = 117;
        m_multicast_option->m_length     = 0x0009;
        m_multicast_option->m_protocol   = protocol_type::UDP;

        m_endpoint_option                = std::make_shared<ip_option_impl>();
        m_endpoint_option->m_type        = option_type::IPv4_ENDPOINT;
        m_endpoint_option->m_port        = 601;
        m_endpoint_option->m_length      = 0x0009;
        m_endpoint_option->m_protocol    = protocol_type::TCP;

        m_multicast_option->m_ip_address = {224, 0, 0, 1};
        m_endpoint_option->m_ip_address  = {192, 168, 0, 1};
    }

    virtual void TearDown() override
    {
        m_multicast_option.reset();
        m_endpoint_option.reset();
    }

    std::shared_ptr<ip_option_impl> m_multicast_option, m_endpoint_option;

    const uint32_t m_addr{0xC0A80001};
    const uint32_t m_mask{0xFFFFFF00};

    const uint16_t invalid_length{0x0001};
};

///
/// @brief Tests that IPv4_ENDPOINT option is valid when all configurations are set
///        and protocol_type is TCP
///
/// Expected:
/// - is_valid_endpoint_option will return true
///
TEST_F(SDValidateEndpointTest, IsValidEndpointOptionTcpProtocol)
{
    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_endpoint_option(m_endpoint_option));
}

///
/// @brief Tests that IPv4_ENDPOINT option is valid when all configurations are set
///        and protocol_type is UDP
///
/// Expected:
/// - is_valid_endpoint_option will return true
///
TEST_F(SDValidateEndpointTest, IsValidEndpointOptionUdpProtocol)
{
    // Set protocol_type to UDP
    m_endpoint_option->m_protocol = protocol_type::UDP;

    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_endpoint_option(m_endpoint_option));
}

///
/// @brief Tests that IPv4_ENDPOINT option is invalid when all configurations are set
///        and protocol_type is UNKNOWN
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidEndpointOptionUnknownProtocol)
{
    // Set protocol_type to UNKNOWN
    m_endpoint_option->m_protocol = protocol_type::UNKNOWN;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_endpoint_option));
}

///
/// @brief Tests that IPv4_ENDPOINT option is invalid when length is invalid
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidEndpointOptionInvalidLength)
{
    // Set length to invalid value
    m_endpoint_option->m_length = invalid_length;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_endpoint_option));
}

///
/// @brief Tests that IPv4_ENDPOINT option is invalid when address is invalid
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidEndpointOptionInvalidAddress)
{
    // Clear m_ip_address to make it invalid
    m_endpoint_option->m_ip_address.clear();

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_endpoint_option));
}

///
/// @brief Tests that IPv4_ENDPOINT option is invalid when port is invalid
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidEndpointOptionInvalidPort)
{
    // Set port to invalid value
    m_endpoint_option->m_port = 0;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_endpoint_option));
}

///
/// @brief Tests that IPv4_MULTICAST option is valid when all configurations are set
///        and protocol_type is UDP
///
/// Expected:
/// - is_valid_endpoint_option will return true
///
TEST_F(SDValidateEndpointTest, IsValidMulticastOptionUdpProtocol)
{
    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_endpoint_option(m_multicast_option));
}

///
/// @brief Tests that IPv4_MULTICAST option is invalid when all configurations are set
///        and protocol_type is TCP
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidMulticastOptionTcpProtocol)
{
    // Set protocol_type to TCP
    m_multicast_option->m_protocol = protocol_type::TCP;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_multicast_option));
}

///
/// @brief Tests that IPv4_MULTICAST option is invalid when length is invalid
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidMulticastOptionInvalidLength)
{
    // Set length to invalid value
    m_multicast_option->m_length = invalid_length;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_multicast_option));
}

///
/// @brief Tests that IPv4_MULTICAST option is invalid when address is invalid
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidMulticastOptionInvalidAddress)
{
    // Clear m_ip_address to make it invalid
    m_multicast_option->m_ip_address.clear();

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_multicast_option));
}

///
/// @brief Tests that IPv4_MULTICAST option is invalid when port is invalid
///
/// Expected:
/// - is_valid_endpoint_option will return false
///
TEST_F(SDValidateEndpointTest, IsValidMulticastOptionInvalidPort)
{
    // Set port to invalid value
    m_multicast_option->m_port = 0;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_endpoint_option(m_multicast_option));
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara