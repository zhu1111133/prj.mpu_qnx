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
class SDMessageFactoryTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        sd_message_factory_ptr = std::make_shared<sd_message_factory>();
    }
    virtual void TearDown() override
    {
        sd_message_factory_ptr.reset();
        sd_message_factory_ptr = nullptr;
    }
    std::shared_ptr<sd_message_factory> sd_message_factory_ptr;
};

////
/// @brief Tests that create_eventgroup_entry() executes correctly
/// when parent_msg parameter is not null
///
/// Expected:
/// - eventgroup_entry_ptr's parent_message =  parent_msg
/// - eventgroup_entry_ptr is inserted in parent_msg's SD messages
///
TEST_F(SDMessageFactoryTest, CreateEventGroupEntryParentNotNull)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> parent_msg = std::make_shared<message_sd_impl>();
    eventgroup_entry_ptr_t eventgroup_entry_ptr;
    const uint8_t default_counter{0};
    const uint16_t default_eventgroup_id{0};
    const uint8_t default_reserved{0};
    const uint8_t default_reserved_second{0};
    minor_version_t default_minor_ver{0};
    const entry_type default_entry_type{entry_type::SUBS_EVENT_GRP};
    const uint16_t default_service_id = 0;
    const uint16_t default_instance_id = 0;
    const uint8_t default_major_ver_id = 0;
    const uint32_t default_ttl = 0;

    // Execute Test
    eventgroup_entry_ptr = sd_message_factory_ptr->create_eventgroup_entry(parent_msg);

    // Assertion
    EXPECT_EQ(eventgroup_entry_ptr->get_counter(), default_counter);
    EXPECT_EQ(eventgroup_entry_ptr->get_eventgroup_id(), default_eventgroup_id);
    EXPECT_EQ(eventgroup_entry_ptr->get_reserved(), default_reserved);
    EXPECT_EQ(eventgroup_entry_ptr->get_reserved_second(), default_reserved_second);
    EXPECT_EQ(eventgroup_entry_ptr->get_minor_version(), default_minor_ver);
    EXPECT_EQ(eventgroup_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(eventgroup_entry_ptr->get_service_id(), default_service_id);
    EXPECT_EQ(eventgroup_entry_ptr->get_instance_id(), default_instance_id);
    EXPECT_EQ(eventgroup_entry_ptr->get_major_ver(), default_major_ver_id);
    EXPECT_EQ(eventgroup_entry_ptr->get_ttl(), default_ttl);
}

////
/// @brief Tests that create_eventgroup_entry() executes correctly
/// when parent_msg parameter is null
///
/// Expected:
/// - no exception thrown when create_eventgroup_entry is called
///
TEST_F(SDMessageFactoryTest, CreateEventGroupEntryParentIsNull)
{
    // Intialize variable
    std::shared_ptr<message_sd_impl> parent_msg = nullptr;

    // Execute Test and Assertion
    EXPECT_NO_THROW(sd_message_factory_ptr->create_eventgroup_entry(parent_msg));
}

////
/// @brief Tests that create_service_entry() executes correctly
/// when parent_msg parameter is not null
///
/// Expected:
/// - service_entry_ptr's parent_message =  parent_msg
/// - service_entry_ptr is inserted in parent_msg's SD messages
///
TEST_F(SDMessageFactoryTest, CreateServiceEntryParentNotNull)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> parent_msg = std::make_shared<message_sd_impl>();
    service_entry_ptr_t service_entry_ptr;
    minor_version_t default_minor_ver{0};
    const entry_type default_entry_type{entry_type::FIND_SERVICE};
    const uint16_t default_service_id = 0;
    const uint16_t default_instance_id = 0;
    const uint8_t default_major_ver_id = 0;
    const uint32_t default_ttl = 0;

    // Execute Test
    service_entry_ptr = sd_message_factory_ptr->create_service_entry(parent_msg);

    // Assertion
    EXPECT_EQ(service_entry_ptr->get_minor_version(), default_minor_ver);
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), default_service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), default_instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), default_major_ver_id);
    EXPECT_EQ(service_entry_ptr->get_ttl(), default_ttl);
}

////
/// @brief Tests that create_service_entry() executes correctly
/// when parent_msg parameter is null
///
/// Expected:
/// - no exception thrown when create_service_entry is called
///
TEST_F(SDMessageFactoryTest, CreateServiceEntryParentIsNull)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> parent_msg = nullptr;

    // Execute Test and Assertion
    EXPECT_NO_THROW(sd_message_factory_ptr->create_service_entry(parent_msg));
}

////
/// @brief Tests that create_offer_entry_and_options() executes correctly
/// when message_header parameter is null
///
/// Expected:
/// - no exception thrown when create_offer_entry_and_options is called
///
TEST_F(SDMessageFactoryTest, CreateOfferEntryOptionsMsgHeaderNull)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = nullptr;
    const service_id_t service_id{0};
    const instance_id_t instance_id{0};
    const major_version_t major_ver{0};
    const ttl_t ttl{0};
    const minor_version_t minor_ver{0};
    const port_t port1{0};
    const protocol_type protocol{protocol_type::UNKNOWN};
    const uint32_t ipv4_addr{0};
    const port_t port2{0};

    // Execute Test and Assertion
    EXPECT_NO_THROW(sd_message_factory_ptr->create_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        ttl, minor_ver, port1, protocol, ipv4_addr, port2));
}

////
/// @brief Tests that create_offer_entry_and_options() executes correctly
/// when port parameters are zero
///
/// Expected:
/// - create_offer_entry_and_options returns a valid service_entry_ptr_t
/// - service_entry_ptr's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateOfferEntryOptionsPortsAreZero)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const ttl_t ttl{66051};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{0};
    const protocol_type protocol{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{0};
    service_entry_ptr_t service_entry_ptr;
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const uint8_t default_num_of_option{0};
    const uint8_t default_index_of_option{0};

    // Execute Test
    service_entry_ptr = sd_message_factory_ptr->create_offer_entry_and_options(
                            message_header, service_id, instance_id, major_ver,
                            ttl, minor_ver, port1, protocol, ipv4_addr, port2);
    
    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_ttl(), ttl);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), default_num_of_option);
}

////
/// @brief Tests that create_offer_entry_and_options() executes correctly
/// when ipv4_addr parameter is zero
///
/// Expected:
/// - create_offer_entry_and_options returns a valid service_entry_ptr_t
/// - service_entry_ptr's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateOfferEntryOptionsIpv4IsZero)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const ttl_t ttl{66051};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::TCP};
    const uint32_t ipv4_addr{0};
    const port_t port2{0};
    service_entry_ptr_t service_entry_ptr;
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const uint8_t default_num_of_option{0};
    const uint8_t default_index_of_option{0};

    // Execute Test
    service_entry_ptr = sd_message_factory_ptr->create_offer_entry_and_options(
                            message_header, service_id, instance_id, major_ver,
                            ttl, minor_ver, port1, protocol, ipv4_addr, port2);

    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_ttl(), ttl);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), default_num_of_option);
}

////
/// @brief Tests that create_offer_entry_and_options() executes correctly
/// when all parameters are correct
///
/// Expected:
/// - create_offer_entry_and_options returns a valid service_entry_ptr_t
/// - service_entry_ptr's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateOfferEntryOptionsValid)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const ttl_t ttl{66051};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{3};
    service_entry_ptr_t service_entry_ptr;
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const option_type default_option_type = option_type::IPv4_ENDPOINT;
    const int option_count = 2;

    // Execute Test
    service_entry_ptr = sd_message_factory_ptr->create_offer_entry_and_options(
                            message_header, service_id, instance_id, major_ver,
                            ttl, minor_ver, port1, protocol, ipv4_addr, port2);

    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_ttl(), ttl);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), option_count);
}

////
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry and options when port1 is zero and port2 is not zero
///
/// Expected:
/// - create_offer_entry_and_options returns a valid service_entry_ptr_t
/// - service_entry_ptr's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateOfferEntryPort1IsZero)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const ttl_t ttl{66051};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{0};
    const protocol_type protocol{protocol_type::UNKNOWN};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{2};
    service_entry_ptr_t service_entry_ptr;
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const option_type default_option_type = option_type::IPv4_ENDPOINT;
    const int option_count = 1;

    // Execute Test
    service_entry_ptr = sd_message_factory_ptr->create_offer_entry_and_options(
                            message_header, service_id, instance_id, major_ver,
                            ttl, minor_ver, port1, protocol, ipv4_addr, port2);

    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_ttl(), ttl);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), option_count);
}

////
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry and options when port1 is not zero and port2 ist zero
///
/// Expected:
/// - create_offer_entry_and_options returns a valid service_entry_ptr_t
/// - service_entry_ptr's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateOfferEntryPort2IsZero)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const ttl_t ttl{66051};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::UDP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{0};
    service_entry_ptr_t service_entry_ptr;
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const option_type default_option_type = option_type::IPv4_ENDPOINT;
    const int option_count = 1;

    // Execute Test
    service_entry_ptr = sd_message_factory_ptr->create_offer_entry_and_options(
                            message_header, service_id, instance_id, major_ver,
                            ttl, minor_ver, port1, protocol, ipv4_addr, port2);

    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_ttl(), ttl);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), option_count);
}

////
/// @brief Tests that create_subscribe_event_ack_entry_and_options() executes correctly
/// when message_header parameter is null
///
/// Expected:
/// - no exception thrown when create_subscribe_event_ack_entry_and_options is called
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventAckEntryAndOptionsMsgHdrNull)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = nullptr;
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const uint16_t eventgroup_id{0};
    const ttl_t ttl{0};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::UNKNOWN};
    const uint32_t ipv4_addr{1};
    const uint8_t reserved{0};
    const uint8_t reserved_second{0};
    const uint8_t counter{0};

    // Execute Test and Assertion
    EXPECT_NO_THROW(sd_message_factory_ptr->create_subscribe_event_ack_entry_and_options(
                        message_header, service_id, instance_id, major_ver, eventgroup_id,
                        ttl, port1, protocol, ipv4_addr, reserved, reserved_second, counter));
}

////
/// @brief Tests that create_subscribe_event_ack_entry_and_options() executes correctly
/// when ipv4_addr parameter is zero
///
/// Expected:
/// - create_subscribe_event_ack_entry_and_options returns a valid eventgroup_entry_ptr_t
/// - eventgroup_entry_ptr_t's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventAckEntryAndOptionsIpv4IsZero)
{
    // Initialize variable
    eventgroup_entry_ptr_t sub_event;
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_version{0x01};
    const uint16_t eventgroup_id{1};
    const ttl_t ttl{10};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::UDP};
    const uint32_t ipv4_addr{0};
    const uint8_t reserved{3};
    const uint8_t reserved_second{1};
    const uint8_t counter{3};
    const entry_type default_type = ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK;
    const int default_index_of_option = 0;
    const int default_num_of_option = 0;

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_ack_entry_and_options(
                        message_header, service_id, instance_id, major_version, eventgroup_id,
                        ttl, port1, protocol, ipv4_addr, reserved, reserved_second, counter);

    // Assertion
    EXPECT_EQ(sub_event->get_type(), default_type);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major_version);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_reserved(), reserved);
    EXPECT_EQ(sub_event->get_reserved_second(), reserved_second);
    EXPECT_EQ(sub_event->get_counter(), counter);
    EXPECT_EQ(sub_event->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(sub_event->get_num_first_option(), default_num_of_option);
}

////
/// @brief Tests that create_subscribe_event_ack_entry_and_options() executes correctly
/// when port1 parameter is zero
///
/// Expected:
/// - create_subscribe_event_ack_entry_and_options returns a valid eventgroup_entry_ptr_t
/// - eventgroup_entry_ptr_t's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventAckEntryAndOptionsPortIsZero)
{
    // Initialize variable
    eventgroup_entry_ptr_t sub_event;
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_version{0x01};
    const uint16_t eventgroup_id{1};
    const ttl_t ttl{10};
    const port_t port1{0};
    const protocol_type protocol{protocol_type::UDP};
    const uint32_t ipv4_addr{0x00000154};
    const uint8_t reserved{3};
    const uint8_t reserved_second{1};
    const uint8_t counter{3};
    const entry_type default_type = ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK;
    const int default_index_of_option = 0;
    const int default_num_of_option = 0;

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_ack_entry_and_options(
                        message_header, service_id, instance_id, major_version, eventgroup_id,
                        ttl, port1, protocol, ipv4_addr, reserved, reserved_second, counter);

    // Assertion
    EXPECT_EQ(sub_event->get_type(), default_type);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major_version);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_reserved(), reserved);
    EXPECT_EQ(sub_event->get_reserved_second(), reserved_second);
    EXPECT_EQ(sub_event->get_counter(), counter);
    EXPECT_EQ(sub_event->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(sub_event->get_num_first_option(), default_num_of_option);
}

////
/// @brief Tests that create_subscribe_event_ack_entry_and_options() executes correctly
/// when all parameters is correct
///
/// Expected:
/// - create_subscribe_event_ack_entry_and_options returns a valid eventgroup_entry_ptr_t
/// - eventgroup_entry_ptr_t's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventAckEntryAndOptionsValid)
{
    // Initialize variable
    eventgroup_entry_ptr_t sub_event;
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_version{0x01};
    const uint16_t eventgroup_id{1};
    const ttl_t ttl{10};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::UDP};
    const uint32_t ipv4_addr{0x00000154};
    const uint8_t reserved{3};
    const uint8_t reserved_second{1};
    const uint8_t counter{3};
    const entry_type default_type = ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK;
    const option_type default_option_type = option_type::IPv4_MULTICAST;
    const int default_num_of_option = 1;

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_ack_entry_and_options(
                        message_header, service_id, instance_id, major_version, eventgroup_id,
                        ttl, port1, protocol, ipv4_addr, reserved, reserved_second, counter);

    // Assertion
    EXPECT_EQ(sub_event->get_type(), default_type);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major_version);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_reserved(), reserved);
    EXPECT_EQ(sub_event->get_reserved_second(), reserved_second);
    EXPECT_EQ(sub_event->get_counter(), counter);
    EXPECT_EQ(sub_event->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(sub_event->get_num_first_option(), default_num_of_option);
}

////
/// @brief Tests that create_subscribe_event_ack_entry_and_options() executes correctly
/// when protocol is TCP
///
/// Expected:
/// - create_subscribe_event_ack_entry_and_options returns a valid eventgroup_entry_ptr_t
/// - eventgroup_entry_ptr_t's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventAckEntryAndOptionsProtocolIsTcp)
{
    // Initialize variable
    eventgroup_entry_ptr_t sub_event;
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_version{0x01};
    const uint16_t eventgroup_id{1};
    const ttl_t ttl{10};
    const port_t port1{1};
    const protocol_type protocol{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const uint8_t reserved{3};
    const uint8_t reserved_second{1};
    const uint8_t counter{3};
    const entry_type default_type = ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK;
    const option_type default_option_type = option_type::IPv4_MULTICAST;
    const int default_num_of_option = 0;

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_ack_entry_and_options(
                        message_header, service_id, instance_id, major_version, eventgroup_id,
                        ttl, port1, protocol, ipv4_addr, reserved, reserved_second, counter);

    // Assertion
    EXPECT_EQ(sub_event->get_type(), default_type);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major_version);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_reserved(), reserved);
    EXPECT_EQ(sub_event->get_reserved_second(), reserved_second);
    EXPECT_EQ(sub_event->get_counter(), counter);
    EXPECT_EQ(sub_event->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(sub_event->get_num_first_option(), default_num_of_option);
}

////
/// @brief Tests that create_subscribe_event_nack_entry_and_options() executes correctly
/// when message_header parameter is null
///
/// Expected:
/// - no exception thrown when create_subscribe_event_nack_entry_and_options is called
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventNackEntryAndOptionsMsgHdrNull)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = nullptr;
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const uint16_t eventgroup_id{0};
    const uint8_t reserved{0};
    const uint8_t counter{0};

    // Execute Test and Assertion
    EXPECT_NO_THROW(sd_message_factory_ptr->create_subscribe_event_nack_entry_and_options(
                        message_header, service_id, instance_id, major_ver, eventgroup_id,
                        reserved, counter));
}

////
/// @brief Tests that create_subscribe_event_nack_entry_and_options() executes correctly
/// when message_header parameter is not null
///
/// Expected:
/// - create_subscribe_event_ack_entry_and_options returns a valid eventgroup_entry_ptr_t
/// - eventgroup_entry_ptr_t's fields are set properly
///
TEST_F(SDMessageFactoryTest, CreateSubscribeEventNackEntryAndOptionsMsgHdrNotNull)
{
    // Initialize variable
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const uint16_t eventgroup_id{0};
    const uint8_t reserved{0};
    const uint8_t counter{0};
    const entry_type default_type = ara::com::someip::entry_type::SUBS_EVENT_GRP_ACK;
    const ttl_t default_ttl{0};
    eventgroup_entry_ptr_t sub_event;

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_nack_entry_and_options(
                        message_header, service_id, instance_id, major_ver, eventgroup_id,
                        reserved, counter);

    EXPECT_EQ(sub_event->get_type(), default_type);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major_ver);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), default_ttl);
    EXPECT_EQ(sub_event->get_reserved(), reserved);
    EXPECT_EQ(sub_event->get_counter(), counter);
}

///
/// @brief Tests that the create_message_sd_header does not set values when provided
/// message header is null
/// Expected:
/// - create_message_sd_header() does not set the fixed service discovery values
///
TEST_F(SDMessageFactoryTest, CreateMessageSdHeaderMessageHeaderIsNull)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = nullptr;

    // Execute Test
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);

    // Assertion
    EXPECT_EQ(sd_message_obj, nullptr);
}

///
/// @brief Tests that the create_message_sd_header sets values when provided
/// message header is not null
/// Expected:
/// - create_message_sd_header() sets the fixed service discovery values
///
TEST_F(SDMessageFactoryTest, CreateMessageSdHeaderMessageHeaderIsNotNull)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    
    // Execute Test
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);

    // Assertion
    EXPECT_NE(sd_message_obj, nullptr);
    EXPECT_EQ(sd_message_obj->get_service_id(), SD_SERVICE_ID);
    EXPECT_EQ(sd_message_obj->get_method_id(), SD_METHOD_ID);
    EXPECT_EQ(sd_message_obj->get_client_id(), 0x0000);
    EXPECT_EQ(sd_message_obj->get_session_id(), 0);
    EXPECT_EQ(int(sd_message_obj->get_protocol_version()), SD_PROTOCOL_VERSION);
    EXPECT_EQ(int(sd_message_obj->get_interface_version()), SD_INTERFACE_VERSION);
    EXPECT_EQ(int(sd_message_obj->get_message_type()), (uint8_t) e_message_type::NOTIFICATION);
    EXPECT_EQ(int(sd_message_obj->get_return_code()), (uint8_t) e_return_code::E_OK);
}

///
/// @brief Tests that the create_find_entry does not set the find service entry
/// values when provided message header is null
/// Expected:
/// - create_find_entry() sets the find_entry values
///
TEST_F(SDMessageFactoryTest, CreateFindEntryMessageHeaderIsNull)
{
    // Test Parameters
    std::shared_ptr<message_sd_impl> message_header = nullptr;
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const ttl_t ttl{66051};

    // Perform Test
    service_entry_ptr_t find_entry;
    EXPECT_NO_THROW(find_entry = sd_message_factory_ptr->create_find_entry(message_header, 
        service_id, instance_id, major_ver, minor_ver, ttl));
    EXPECT_EQ(find_entry, nullptr);
}

///
/// @brief Tests that the create_find_entry sets the find service entry
/// values when provided message header is not null
/// Expected:
/// - create_find_entry() sets the find_entry values
///
TEST_F(SDMessageFactoryTest, CreateFindEntryMessageHeaderIsNotNull)
{
    // Test Parameters
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const ttl_t ttl{66051};

    service_entry_ptr_t find_entry = 
        sd_message_factory_ptr->create_find_entry(message_header, service_id, instance_id, 
        major_ver, minor_ver, ttl);

    // Perform Test
    EXPECT_NE(find_entry, nullptr);
    EXPECT_EQ(find_entry->get_service_id(), service_id);
    EXPECT_EQ(find_entry->get_instance_id(), instance_id);
    EXPECT_EQ(find_entry->get_major_ver(), major_ver);
    EXPECT_EQ(find_entry->get_minor_version(), minor_ver);
    EXPECT_EQ(find_entry->get_ttl(), ttl);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
