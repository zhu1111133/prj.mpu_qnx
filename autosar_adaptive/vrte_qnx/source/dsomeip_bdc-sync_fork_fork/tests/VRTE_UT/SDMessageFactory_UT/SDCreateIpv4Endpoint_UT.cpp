#include "gtest/gtest.h"

#define private public
#include "sd_message_factory.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDCreateIpv4EndpointTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        sd_message_factory_ptr = std::make_shared<sd_message_factory>();
        parent_msg = std::make_shared<message_sd_impl>();
        port = 1;
        protocol = protocol_type::TCP;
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
    ara::core::Vector<option_ptr_t> opt_vector;
    port_t port;
    protocol_type protocol;
    IP_address_t ip_v4_address;
};

///
/// @brief Tests that the create_ip_v4_endpoint_option does not create the
/// ipv4 endpoint option when parent msg is null
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns null ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionParentIsNull)
{
    // Initialize variables
    parent_msg.reset();
    parent_msg = nullptr;

    // Assertion
    EXPECT_NO_THROW(ip_v4_option =
                    sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_endpoint_option will still create
/// ipv4 endpoint option when option type is not IPv4_ENDPOINT
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionOptionTypeIsNotIPv4Endpoint)
{
    // Initialize variables
    option_ptr_t firstOption = std::make_shared<ip_option_impl>();
    firstOption->set_type(option_type::IPv4_MULTICAST);

    entry_ptr_t entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_msg);
    entry_ptr->add_option(firstOption);
    parent_msg->insert(entry_ptr);

    // Execute Test
    ip_v4_option = sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_v4_address);
    opt_vector.emplace_back(ip_v4_option);

    // Assertion
    EXPECT_EQ(ip_v4_option->get_port(), port);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol);
    EXPECT_EQ(ip_v4_option->get_IP_address(), ip_v4_address);
    EXPECT_EQ(ip_v4_option->get_parent_message().lock(), parent_msg);
    EXPECT_EQ(ip_v4_option->get_discardable_flag(), false);
    EXPECT_EQ(ip_v4_option->get_length(), SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
    EXPECT_EQ(ip_v4_option->get_type(), option_type::IPv4_ENDPOINT);
    EXPECT_EQ(ip_v4_option->get_reserved_(), 0);
    EXPECT_EQ(parent_msg->get_options(), opt_vector);
}

///
/// @brief Tests that the create_ip_v4_endpoint_option does not create the
/// ipv4 endpoint option when port is zero
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns invalid ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionPortIsZero)
{
    // Initialize variables
    port = 0;

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_endpoint_option creates the
/// ipv4 endpoint when provided protocol type is unknown
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionProtocolTypeUnknown)
{
    // Initialize variables
    protocol = protocol_type::UNKNOWN;

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_v4_address));
    EXPECT_EQ(ip_v4_option, nullptr);
}

///
/// @brief Tests that the create_ip_v4_endpoint_option creates the
/// ipv4 endpoint when provided protocol type is protocol_type::UDP
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionProtocolTypeUDP)
{
    // Initialize variables
    protocol = protocol_type::UDP;

    // Execute Test
    ip_v4_option = sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_v4_address);
    opt_vector.emplace_back(ip_v4_option);
    
    // Assertion
    EXPECT_EQ(ip_v4_option->get_port(), port);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol);
    EXPECT_EQ(ip_v4_option->get_IP_address(), ip_v4_address);
    EXPECT_EQ(ip_v4_option->get_parent_message().lock(), parent_msg);
    EXPECT_EQ(ip_v4_option->get_discardable_flag(), false);
    EXPECT_EQ(ip_v4_option->get_length(), SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
    EXPECT_EQ(ip_v4_option->get_type(), option_type::IPv4_ENDPOINT);
    EXPECT_EQ(ip_v4_option->get_reserved_(), 0);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol_type::UDP);
    EXPECT_EQ(parent_msg->get_options(), opt_vector);
}

///
/// @brief Tests that the create_ip_v4_endpoint_option creates the
/// ipv4 endpoint when provided protocol type is protocol_type::TCP
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionProtocolTypeTCP)
{
    // Execute Test
    ip_v4_option = sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_v4_address);
    opt_vector.emplace_back(ip_v4_option);
    
    // Assertion
    EXPECT_EQ(ip_v4_option->get_port(), port);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol);
    EXPECT_EQ(ip_v4_option->get_IP_address(), ip_v4_address);
    EXPECT_EQ(ip_v4_option->get_parent_message().lock(), parent_msg);
    EXPECT_EQ(ip_v4_option->get_discardable_flag(), false);
    EXPECT_EQ(ip_v4_option->get_length(), SD_IPv4_ENDPOINT_MULTICAST_OPT_LENGTH);
    EXPECT_EQ(ip_v4_option->get_type(), option_type::IPv4_ENDPOINT);
    EXPECT_EQ(ip_v4_option->get_reserved_(), 0);
    EXPECT_EQ(ip_v4_option->get_protocol(), protocol_type::TCP);
    EXPECT_EQ(parent_msg->get_options(), opt_vector);
}

///
/// @brief Tests that the create_ip_v4_endpoint_option does not create the
/// ipv4 endpoint when provided ipv4 address is zero
///
/// Expected:
/// - create_ip_v4_endpoint_option() returns valid ip_option_ptr_t
///
TEST_F(SDCreateIpv4EndpointTest, CreateIpv4EndpointOptionIpv4AddressIsZero)
{
    // Initialize variables
    const IP_address_t ip_addr;

    // Execute Test and Assertion
    EXPECT_NO_THROW(ip_v4_option = sd_message_factory_ptr->create_ip_v4_endpoint_option(
                    parent_msg, port, protocol, ip_addr));
    EXPECT_EQ(ip_v4_option, nullptr);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
