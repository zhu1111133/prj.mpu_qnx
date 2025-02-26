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
class SDCreateStopOfferMessageTest : public ::testing::Test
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

///
/// @brief Tests that the create_stop_offer_entry_and_options does not create
/// stop offer entry and options when message header is null
/// Expected:
/// - create_stop_offer_entry_and_options() returns valid service_entry_ptr_t
///
TEST_F(SDCreateStopOfferMessageTest, CreateStopOfferEntryAndOptionsMessageHeaderIsNull)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> message_header = nullptr;
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type p_type{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{3};

    // Assertion
    service_entry_ptr_t service_entry_ptr;
    EXPECT_NO_THROW(service_entry_ptr =
                        sd_message_factory_ptr->create_stop_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        minor_ver, port1, p_type, ipv4_addr, port2));
    EXPECT_EQ(service_entry_ptr, nullptr);
}

///
/// @brief Tests that the create_stop_offer_entry_and_options creates
/// stop offer entry without options when ipv4 is zero
/// Expected:
/// - create_stop_offer_entry_and_options() returns valid service_entry_ptr_t
///
TEST_F(SDCreateStopOfferMessageTest, CreateStopOfferEntryAndOptionsIpv4IsZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type p_type{protocol_type::TCP};
    const uint32_t ipv4_addr{0};
    const port_t port2{3};
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const uint8_t default_num_of_option{0};
    const uint8_t default_index_of_option{0};

    // Execute Test
    service_entry_ptr_t service_entry_ptr =
                        sd_message_factory_ptr->create_stop_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        minor_ver, port1, p_type, ipv4_addr, port2);
    
    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), default_num_of_option);
}

///
/// @brief Tests that the create_stop_offer_entry_and_options creates
/// stop offer entry and options when port1 is zero and port2 is not zero
/// Expected:
/// - create_stop_offer_entry_and_options() returns valid service_entry_ptr_t
///
TEST_F(SDCreateStopOfferMessageTest, CreateStopOfferEntryAndOptionsPort1IsZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{0};
    const protocol_type p_type{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{1};
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const option_type default_option_type{option_type::IPv4_ENDPOINT};
    const uint8_t option_count{1};

    // Execute Test
    service_entry_ptr_t service_entry_ptr =
                        sd_message_factory_ptr->create_stop_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        minor_ver, port1, p_type, ipv4_addr, port2);

    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), option_count);
}

///
/// @brief Tests that the create_stop_offer_entry_and_options creates
/// stop offer entry and options when port1 is not zero and port2 is zero
/// Expected:
/// - create_stop_offer_entry_and_options() returns valid service_entry_ptr_t
///
TEST_F(SDCreateStopOfferMessageTest, CreateStopOfferEntryAndOptionsPort2IsZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type p_type{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{0};
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const option_type default_option_type{option_type::IPv4_ENDPOINT};
    const uint8_t option_count{1};

    // Execute Test
    service_entry_ptr_t service_entry_ptr =
                        sd_message_factory_ptr->create_stop_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        minor_ver, port1, p_type, ipv4_addr, port2);
    
    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), option_count);
}

///
/// @brief Tests that the create_stop_offer_entry_and_options creates
/// stop offer entry without options when ports are zero
/// Expected:
/// - create_stop_offer_entry_and_options() returns valid service_entry_ptr_t
///
TEST_F(SDCreateStopOfferMessageTest, CreateStopOfferEntryAndOptionsPortsAreZero)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{0};
    const protocol_type p_type{protocol_type::TCP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{0};
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const uint8_t default_num_of_option{0};
    const uint8_t default_index_of_option{0};

    // Execute Test
    service_entry_ptr_t service_entry_ptr =
                        sd_message_factory_ptr->create_stop_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        minor_ver, port1, p_type, ipv4_addr, port2);
    
    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->get_first_option_run(), default_index_of_option);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), default_num_of_option);
}

///
/// @brief Tests that the create_stop_offer_entry_and_options creates stop
/// offer entry and options when entry and options are valid
/// Expected:
/// - create_stop_offer_entry_and_options() returns valid service_entry_ptr_t
///
TEST_F(SDCreateStopOfferMessageTest, CreateStopOfferEntryAndOptionsValidEntryAndOptions)
{
    // Initialize variables
    std::shared_ptr<message_sd_impl> message_header = std::make_shared<message_sd_impl>();
    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x0013};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000001};
    const port_t port1{1};
    const protocol_type p_type{protocol_type::UDP};
    const uint32_t ipv4_addr{0x00000154};
    const port_t port2{3};
    const entry_type default_entry_type{entry_type::OFFER_SERVICE};
    const option_type default_option_type = option_type::IPv4_ENDPOINT;
    const int option_count = 2;

    // Execute Test
    service_entry_ptr_t service_entry_ptr =
                        sd_message_factory_ptr->create_stop_offer_entry_and_options(
                        message_header, service_id, instance_id, major_ver,
                        minor_ver, port1, p_type, ipv4_addr, port2);
    
    // Assertion
    EXPECT_EQ(service_entry_ptr->get_type(), default_entry_type);
    EXPECT_EQ(service_entry_ptr->get_service_id(), service_id);
    EXPECT_EQ(service_entry_ptr->get_instance_id(), instance_id);
    EXPECT_EQ(service_entry_ptr->get_major_ver(), major_ver);
    EXPECT_EQ(service_entry_ptr->get_minor_version(), minor_ver);
    EXPECT_EQ(service_entry_ptr->m_first_option.m_option_type, default_option_type);
    EXPECT_EQ(service_entry_ptr->get_num_first_option(), option_count);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
