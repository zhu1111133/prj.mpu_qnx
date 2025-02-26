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
class SDCreateSubscribeEventMessageTest : public ::testing::Test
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
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major{0x01};
    const eventgroup_id_t eventgroup_id{0x01};
    const uint8_t counter{0};
    const ttl_t ttl{66051};
    protocol_type p_type{protocol_type::UDP};
    const bool request_flag{0};
    eventgroup_entry_ptr_t sub_event;
    port_t port_1{1};
    uint32_t ipv4_addr{0x00000154};
    port_t port_2{1};
    uint8_t option_count{2};
};

///
/// @brief Tests that the create_subscribe_event_entry_and_options does not create subscribe
/// event entry and options when message header is null
/// Expected:
/// - create_subscribe_event_entry_and_options() returns null eventgroup_entry_ptr_t
///
TEST_F(SDCreateSubscribeEventMessageTest, CreateSubscribeEventEntryAndOptionsMessageHeaderIsNull)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = nullptr;
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);
    
    // Assertion
    EXPECT_NO_THROW(sub_event = sd_message_factory_ptr->create_subscribe_event_entry_and_options(sd_message_obj,
                                                                 service_id,
                                                                 instance_id,
                                                                 major,
                                                                 eventgroup_id,
                                                                 counter,
                                                                 ttl,
                                                                 port_1,
                                                                 p_type,
                                                                 ipv4_addr,
                                                                 port_2));
    EXPECT_EQ(sub_event, nullptr);
}

///
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry without options when ipv4 is zero
/// Expected:
/// - create_subscribe_event_entry_and_options() returns null eventgroup_entry_ptr_t
///
TEST_F(SDCreateSubscribeEventMessageTest, CreateSubscribeEventEntryAndOptionsIpv4IsZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);
    ipv4_addr = 0;
    option_count = 0;
    const uint8_t default_index_of_option{0};
    
    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_entry_and_options(sd_message_obj,
                                                                 service_id,
                                                                 instance_id,
                                                                 major,
                                                                 eventgroup_id,
                                                                 counter,
                                                                 ttl,
                                                                 port_1,
                                                                 p_type,
                                                                 ipv4_addr,
                                                                 port_2);
    
    // Assertion
    EXPECT_EQ(sub_event->get_type(), ara::com::someip::entry_type::SUBS_EVENT_GRP);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_counter(), static_cast<uint8_t>(counter));
    EXPECT_EQ(sub_event->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(sub_event->get_num_first_option(), option_count);
}
///
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry and options when port1 is zero and port2 is not zero
/// Expected:
/// - create_subscribe_event_entry_and_options() returns valid eventgroup_entry_ptr_t
///
TEST_F(SDCreateSubscribeEventMessageTest, CreateSubscribeEventEntryAndOptionsPort1IsZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);
    port_1 = 0;
    option_count = 1;
    const option_type default_option_type{option_type::IPv4_ENDPOINT};

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_entry_and_options(sd_message_obj,
                                                                 service_id,
                                                                 instance_id,
                                                                 major,
                                                                 eventgroup_id,
                                                                 counter,
                                                                 ttl,
                                                                 port_1,
                                                                 p_type,
                                                                 ipv4_addr,
                                                                 port_2);
    
    // Assertion
    EXPECT_EQ(sub_event->get_type(), ara::com::someip::entry_type::SUBS_EVENT_GRP);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_counter(), static_cast<uint8_t>(counter));
    EXPECT_EQ(sub_event->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(sub_event->get_num_first_option(), option_count);
}
///
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry and options when port1 is not zero and port2 is zero
/// Expected:
/// - create_subscribe_event_entry_and_options() returns valid eventgroup_entry_ptr_t
///
TEST_F(SDCreateSubscribeEventMessageTest, CreateSubscribeEventEntryAndOptionsPort2IsZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);
    port_2 = 0;
    option_count = 1;
    const option_type default_option_type{option_type::IPv4_ENDPOINT};

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_entry_and_options(sd_message_obj,
                                                                 service_id,
                                                                 instance_id,
                                                                 major,
                                                                 eventgroup_id,
                                                                 counter,
                                                                 ttl,
                                                                 port_1,
                                                                 p_type,
                                                                 ipv4_addr,
                                                                 port_2);
    
    // Assertion
    EXPECT_EQ(sub_event->get_type(), ara::com::someip::entry_type::SUBS_EVENT_GRP);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_counter(), static_cast<uint8_t>(counter));
    EXPECT_EQ(sub_event->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(sub_event->get_num_first_option(), option_count);
}
///
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry without options when both ports are zero
/// Expected:
/// - create_subscribe_event_entry_and_options() returns null eventgroup_entry_ptr_t
///
TEST_F(SDCreateSubscribeEventMessageTest, CreateSubscribeEventEntryAndOptionsPortsAreZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);
    port_1 = 0;
    port_2 = 0;
    option_count = 0;
    const uint8_t default_index_of_option{0};

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_entry_and_options(sd_message_obj,
                                                                 service_id,
                                                                 instance_id,
                                                                 major,
                                                                 eventgroup_id,
                                                                 counter,
                                                                 ttl,
                                                                 port_1,
                                                                 p_type,
                                                                 ipv4_addr,
                                                                 port_2);
    
    // Assertion
    EXPECT_EQ(sub_event->get_type(), ara::com::someip::entry_type::SUBS_EVENT_GRP);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_counter(), static_cast<uint8_t>(counter));
    EXPECT_EQ(sub_event->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(sub_event->get_num_first_option(), option_count);
}

///
/// @brief Tests that the create_subscribe_event_entry_and_options creates subscribe
/// event entry and options when entry and options are valid
/// Expected:
/// - create_subscribe_event_entry_and_options() returns valid eventgroup_entry_ptr_t
///
TEST_F(SDCreateSubscribeEventMessageTest, CreateSubscribeEventEntryAndOptionsValidEntryAndOptions)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> sd_message_obj = std::make_shared<message_sd_impl>();
    sd_message_factory_ptr->create_message_sd_header(sd_message_obj);
    const option_type default_option_type{option_type::IPv4_ENDPOINT};
    p_type = protocol_type::TCP;

    // Execute Test
    sub_event = sd_message_factory_ptr->create_subscribe_event_entry_and_options(sd_message_obj,
                                                                 service_id,
                                                                 instance_id,
                                                                 major,
                                                                 eventgroup_id,
                                                                 counter,
                                                                 ttl,
                                                                 port_1,
                                                                 p_type,
                                                                 ipv4_addr,
                                                                 port_2);
    
    // Assertion
    EXPECT_EQ(sub_event->get_type(), ara::com::someip::entry_type::SUBS_EVENT_GRP);
    EXPECT_EQ(sub_event->get_service_id(), service_id);
    EXPECT_EQ(sub_event->get_instance_id(), instance_id);
    EXPECT_EQ(sub_event->get_major_ver(), major);
    EXPECT_EQ(sub_event->get_eventgroup_id(), eventgroup_id);
    EXPECT_EQ(sub_event->get_ttl(), ttl);
    EXPECT_EQ(sub_event->get_counter(), static_cast<uint8_t>(counter));
    EXPECT_EQ(sub_event->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(sub_event->get_num_first_option(), option_count);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
