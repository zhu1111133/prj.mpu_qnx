#include "gtest/gtest.h"

#include "sd_message_factory.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDCreateIpv4MulticastTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        sd_message_factory_ptr = std::make_shared<sd_message_factory>();
        parent_msg = std::make_shared<message_sd_impl>();
        port = 1;
        protocol = protocol_type::UDP;
        ip_v4_address = {192, 168, 0, 10};
    }
    virtual void TearDown() override
    {
        sd_message_factory_ptr.reset();
        sd_message_factory_ptr = nullptr;
        ip_v4_option.reset();
        ip_v4_option = nullptr;
        parent_msg.reset();
        parent_msg = nullptr;
        port = 0;
        protocol = protocol_type::UNKNOWN;
        ip_v4_address.clear();
    }
    std::shared_ptr<sd_message_factory> sd_message_factory_ptr;
    ip_option_ptr_t ip_v4_option;
    std::shared_ptr<message_sd_impl> parent_msg;
    port_t port;
    protocol_type protocol;
    IP_address_t ip_v4_address;
};

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when parent_msg parameter is null
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - ip_v4_option is equal to nullptr
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionParentIsnull)
{
    // Initialize variable
    parent_msg.reset();
    parent_msg = nullptr;

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
        parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when port parameter is zero
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - ip_v4_option is equal to nullptr
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionPortIsZero)
{
    // Initialize variable
    port = 0;

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
        parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when protocol parameter is Unknown
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - ip_v4_option is equal to nullptr
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionProtocolUnknown)
{
    // Initialize variable
    protocol = protocol_type::UNKNOWN;

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
        parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when ip_v4_address parameter is zero
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - ip_v4_option is equal to nullptr
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionIpv4AddressIsZero)
{
    // Initialize variable
    ip_v4_address.clear();

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
        parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when protocol parameter is protocol_type::UDP
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - create_ip_v4_multicast_option returns a valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionProtocolUDP)
{
    // Initialize variables
    const bool default_discardable_flag{false};
    const option_type default_type{option_type::IPv4_MULTICAST};
    const uint8_t default_reserved{0};

    // Execute Test
    ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
                    parent_msg, port, protocol, ip_v4_address);
    
    // Assertion

    EXPECT_EQ(ip_v4_option->get_port(), port);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol);
    EXPECT_EQ(ip_v4_option->get_IP_address(), ip_v4_address);
    EXPECT_EQ(ip_v4_option->get_parent_message().lock(), parent_msg);
    EXPECT_EQ(ip_v4_option->get_discardable_flag(), default_discardable_flag);
    EXPECT_EQ(ip_v4_option->get_length(), SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
    EXPECT_EQ(ip_v4_option->get_type(), default_type);
    EXPECT_EQ(ip_v4_option->get_reserved_(), default_reserved);
}

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when protocol parameter is protocol_type::TCP
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - create_ip_v4_multicast_option returns a valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionProtocolTCP)
{
    // Initialize variables
    protocol = protocol_type::TCP;
    const bool default_discardable_flag{false};
    const option_type default_type{option_type::IPv4_MULTICAST};
    const uint8_t default_reserved{0};

    // Execute Test
    ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
                    parent_msg, port, protocol, ip_v4_address);
    
    // Assertion

    EXPECT_EQ(ip_v4_option->get_port(), port);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol);
    EXPECT_EQ(ip_v4_option->get_IP_address(), ip_v4_address);
    EXPECT_EQ(ip_v4_option->get_parent_message().lock(), parent_msg);
    EXPECT_EQ(ip_v4_option->get_discardable_flag(), default_discardable_flag);
    EXPECT_EQ(ip_v4_option->get_length(), SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
    EXPECT_EQ(ip_v4_option->get_type(), default_type);
    EXPECT_EQ(ip_v4_option->get_reserved_(), default_reserved);
}

///
/// @brief Tests that the create_ip_v4_multicast_option executes correctly
/// when option_type is not IPv4_MULTICAST
///
/// Expected:
/// - no exception thrown when create_ip_v4_multicast_option is called
/// - create_ip_v4_multicast_option returns a valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4MulticastTest, CreateIpv4MulticastOptionTypeIsNotMulticast)
{
    // Initialize variables
    option_ptr_t option = std::make_shared<ip_option_impl>();
    entry_ptr_t entry_ptr = std::make_shared<service_entry_impl>();
    const option_type default_type{option_type::IPv4_MULTICAST};
    const option_type type{option_type::IPv4_ENDPOINT};
    const uint8_t default_reserved{0};
    ara::core::Vector<option_ptr_t> opt_vector;
    
    option->set_type(type);
    entry_ptr->set_parent_message(parent_msg);
    entry_ptr->add_option(option);
    parent_msg->insert(entry_ptr);

    // Execute Test
    ip_v4_option = sd_message_factory_ptr->create_ip_v4_multicast_option(
                    parent_msg, port, protocol, ip_v4_address);
    opt_vector.emplace_back(ip_v4_option);

    // Assertion
    EXPECT_EQ(ip_v4_option->get_port(), port);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol);
    EXPECT_EQ(ip_v4_option->get_IP_address(), ip_v4_address);
    EXPECT_EQ(ip_v4_option->get_parent_message().lock(), parent_msg);
    EXPECT_EQ(ip_v4_option->get_discardable_flag(), false);
    EXPECT_EQ(ip_v4_option->get_length(), SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
    EXPECT_EQ(ip_v4_option->get_type(), default_type);
    EXPECT_EQ(ip_v4_option->get_reserved_(), default_reserved);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara