#include "dummy_option.h"
#include "entry_impl.h"
#include "enumeration_types.h"
#include "ip_option_impl.h"
#include "message_sd_impl.h"
#include "option_impl.h"
#include "service_entry_impl.h"

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class EntryImplTest : public ::testing::Test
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
/// @brief Test that type can be set and retrieved.
///
/// Expected:
/// - get_type() will return FIND_SERVICE
TEST_F(EntryImplTest, GetTypeSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->set_type(entry_type::FIND_SERVICE);

    EXPECT_EQ(entry_type::FIND_SERVICE, entry_ptr->get_type());
}

///
/// @brief Test that service id can be set and retrieved.
///
/// Expected:
/// - get_service_id() will return expected_service_id(11793)
TEST_F(EntryImplTest, GetServiceIDSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    const uint16_t expected_service_id    = 11793;

    entry_ptr->set_service_id(expected_service_id);

    EXPECT_EQ(expected_service_id, entry_ptr->get_service_id());
}

///
/// @brief Test that default service id will be returned
///        when no service id was set.
///
/// Expected:
/// - get_service_id() will return 0
TEST_F(EntryImplTest, GetServiceIDNotSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    EXPECT_EQ(0, entry_ptr->get_service_id());
}

///
/// @brief Test that instance id can be set and retrieved.
///
/// Expected:
/// - get_instance_id() will return expected_instance_id(6193)
TEST_F(EntryImplTest, GetInstanceIDSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    const uint16_t expected_instance_id   = 6193;

    entry_ptr->set_instance_id(expected_instance_id);

    EXPECT_EQ(expected_instance_id, entry_ptr->get_instance_id());
}

///
/// @brief Test that default instance id will be returned
///        when no instance id was set.
///
/// Expected:
/// - get_instance_id() will return 0
TEST_F(EntryImplTest, GetInstanceIDNotSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    EXPECT_EQ(0, entry_ptr->get_instance_id());
}

///
/// @brief Test that major version can be set and retrieved.
///
/// Expected:
/// - get_major_version() will return expected_major_version(10)
TEST_F(EntryImplTest, GetMajorVersionSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    const uint8_t expected_major_version  = 10;

    entry_ptr->set_major_ver(expected_major_version);

    EXPECT_EQ(expected_major_version, entry_ptr->get_major_ver());
}

///
/// @brief Test that default major version will be returned
///        when no major version was set.
///
/// Expected:
/// - get_major_version() will return 0
TEST_F(EntryImplTest, GetMajorVersionNotSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    EXPECT_EQ(0, entry_ptr->get_major_ver());
}

///
/// @brief Test that TTL can be set and retrieved.
///
/// Expected:
/// - get_ttl() will return expected_ttl(100)
TEST_F(EntryImplTest, GetTtlSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    const uint32_t expected_ttl           = 100;

    entry_ptr->set_ttl(expected_ttl);

    EXPECT_EQ(expected_ttl, entry_ptr->get_ttl());
}

///
/// @brief Test that TTL cannot be set when
///        parameter is more than 24 bits.
///
/// Expected:
/// - get_ttl() will return 0
TEST_F(EntryImplTest, GetTtlMoreThan24bitsSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    uint32_t invalid_ttl                  = 0x1FFFFFF;

    entry_ptr->set_ttl(invalid_ttl);

    EXPECT_EQ(0, entry_ptr->get_ttl());
}

///
/// @brief Test that default TTL will be returned
///        when no TTL was set.
///
/// Expected:
/// - get_ttl() will return 0
TEST_F(EntryImplTest, GetTtlNotSet)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    EXPECT_EQ(0, entry_ptr->get_ttl());
}

///
/// @brief Test that option with can be added as first option when
///        m_num_of_options is 0
///
/// Expected:
/// - get_num_first_option() will return expected_first_num_option(1)
/// - get_first_option_run() will return expected_first_index_of_option(1)
TEST_F(EntryImplTest, AddOptionFirstOptionNumofOptionsIs0)
{
    option_ptr_t firstOption                        = std::make_shared<ip_option_impl>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();
    const uint8_t expected_first_num_of_option      = 1;
    const uint8_t expected_first_index_of_option    = 1;

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_message);

    entry_ptr->add_option(firstOption);

    EXPECT_EQ(expected_first_num_of_option, entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_first_index_of_option, entry_ptr->get_first_option_run());
}

///
/// @brief Test that option with can be added as first option when
///        m_num_of_options is not 0
///
/// Expected:
/// - get_num_first_option() will return expected_first_num_option(2)
/// - get_first_option_run() will return expected_first_index_of_option(1)
TEST_F(EntryImplTest, AddOptionFirstOptionNumofOptionsIsNot0)
{
    option_ptr_t firstOption                        = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                       = std::make_shared<ip_option_impl>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();
    const uint8_t expected_first_num_of_option      = 2;
    const uint8_t expected_first_index_of_option    = 1;

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_message);

    entry_ptr->add_option(firstOption);
    entry_ptr->add_option(secondOption);

    EXPECT_EQ(expected_first_num_of_option, entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_first_index_of_option, entry_ptr->get_first_option_run());
}

///
/// @brief Test that option with can be added as second option when
///        m_num_of_options is 0
///
/// Expected:
/// - get_num_second_option() will return expected_second_num_option(1)
/// - get_second_option_run() will return expected_second_index_of_option(1)
TEST_F(EntryImplTest, AddOptionSecondOptionNumofOptionsIs0)
{
    option_ptr_t firstOption                        = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                       = std::make_shared<ip_option_impl>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();
    const uint8_t expected_second_num_of_option     = 1;
    const uint8_t expected_second_index_of_option   = 1;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_message);

    entry_ptr->add_option(firstOption);
    entry_ptr->add_option(secondOption);

    EXPECT_EQ(expected_second_num_of_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_second_index_of_option, entry_ptr->get_second_option_run());
}

///
/// @brief Test that option with can be added as second option when
///        m_num_of_options is not 0
///
/// Expected:
/// - get_num_second_option() will return expected_second_num_option(2)
/// - get_second_option_run() will return expected_second_index_of_option(1)
TEST_F(EntryImplTest, AddOptionSecondOptionNumofOptionsIsNot0)
{
    option_ptr_t firstOption                        = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                       = std::make_shared<ip_option_impl>();
    option_ptr_t thirdOption                        = std::make_shared<ip_option_impl>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();
    const uint8_t expected_second_num_of_option     = 2;
    const uint8_t expected_second_index_of_option   = 1;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);
    thirdOption->set_type(option_type::IPv4_MULTICAST);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_message);

    entry_ptr->add_option(firstOption);
    entry_ptr->add_option(secondOption);
    entry_ptr->add_option(thirdOption);

    EXPECT_EQ(expected_second_num_of_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_second_index_of_option, entry_ptr->get_second_option_run());
}

///
/// @brief Test that second option will not be added if the option type of
///        the new option is not equal to the previous type
///
/// Expected:
/// - get_num_second_option() will return expected_second_num_option(1)
/// - get_second_option_run() will return expected_second_index_of_option(1)
TEST_F(EntryImplTest, AddOptionSecondOptionNotAdded)
{
    option_ptr_t firstOption                        = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                       = std::make_shared<ip_option_impl>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();
    const uint8_t expected_second_num_of_option     = 1;
    const uint8_t expected_second_index_of_option   = 1;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_message);

    entry_ptr->add_option(firstOption);
    entry_ptr->add_option(secondOption);
    EXPECT_EQ(expected_second_num_of_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_second_index_of_option, entry_ptr->get_second_option_run());
}

///
/// @brief Test that option will not be added if the option index
///        does not exist
///
/// Expected:
/// - get_num_first_option() will return 0
/// - get_num_second_option() will return 0
/// - get_first_option_run() will return 0
/// - get_second_option_run() will return 0
TEST_F(EntryImplTest, AddOptionOptionNotAddedIndexDoesNotExist)
{
    option_ptr_t firstOption                        = std::make_shared<dummy_option>();
    option_ptr_t secondOption                       = std::make_shared<dummy_option>();
    option_ptr_t thirdOption                        = std::make_shared<dummy_option>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    entry_ptr->set_parent_message(parent_message);

    EXPECT_EQ(0, entry_ptr->get_num_first_option());
    EXPECT_EQ(0, entry_ptr->get_first_option_run());
    EXPECT_EQ(0, entry_ptr->get_num_second_option());
    EXPECT_EQ(0, entry_ptr->get_second_option_run());

    entry_ptr->add_option(firstOption);
    entry_ptr->add_option(secondOption);
    entry_ptr->add_option(thirdOption);

    EXPECT_EQ(0, entry_ptr->get_num_first_option());
    EXPECT_EQ(0, entry_ptr->get_first_option_run());
    EXPECT_EQ(0, entry_ptr->get_num_second_option());
    EXPECT_EQ(0, entry_ptr->get_second_option_run());
}

///
/// @brief Test that option will not be added if there
///        is no parent message.
///
/// Expected:
/// - get_num_first_option() will return 0
/// - get_num_second_option() will return 0
/// - get_first_option_run() will return 0
/// - get_second_option_run() will return 0
TEST_F(EntryImplTest, AddOptionOptionNoParentMessage)
{
    option_ptr_t firstOption                        = std::make_shared<dummy_option>();
    option_ptr_t secondOption                       = std::make_shared<dummy_option>();
    option_ptr_t thirdOption                        = std::make_shared<dummy_option>();
    std::shared_ptr<message_sd_impl> parent_message = std::make_shared<message_sd_impl>();

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    EXPECT_EQ(0, entry_ptr->get_num_first_option());
    EXPECT_EQ(0, entry_ptr->get_first_option_run());
    EXPECT_EQ(0, entry_ptr->get_num_second_option());
    EXPECT_EQ(0, entry_ptr->get_second_option_run());

    entry_ptr->add_option(firstOption);
    entry_ptr->add_option(secondOption);
    entry_ptr->add_option(thirdOption);

    EXPECT_EQ(0, entry_ptr->get_num_first_option());
    EXPECT_EQ(0, entry_ptr->get_first_option_run());
    EXPECT_EQ(0, entry_ptr->get_num_second_option());
    EXPECT_EQ(0, entry_ptr->get_second_option_run());
}

///
/// @brief Test that option with parent_options_size
///        can be added as first option
///
/// Expected:
/// - get_num_first_option() will return expected_first_num_option(1)
/// - get_first_option_run() will return expected_first_index_of_option(2)
TEST_F(EntryImplTest, AddOptionWithParentOptionSizeFirstOptionNumOfOptionsIs0)
{
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    option_ptr_t firstOption                     = std::make_shared<ip_option_impl>();
    int option_size                              = 2;
    const uint8_t expected_first_num_of_option   = 1;
    const uint8_t expected_first_index_of_option = 2;

    options.emplace_back(firstOption);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->add_option(option_size, options);

    EXPECT_EQ(expected_first_num_of_option, entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_first_index_of_option, entry_ptr->get_first_option_run());
}

///
/// @brief Test that option with parent_options_size
///        can be added as first option when m_num_of_options
///        for first option is not 0
///
/// Expected:
/// - get_num_first_option() will return expected_first_num_option(2)
/// - get_first_option_run() will return expected_first_index_of_option(2)
TEST_F(EntryImplTest, AddOptionWithParentOptionSizeFirstOptionNumOfOptionsIsNot0)
{
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    option_ptr_t firstOption                     = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                    = std::make_shared<ip_option_impl>();
    int option_size                              = 2;
    const uint8_t expected_first_num_of_option   = 2;
    const uint8_t expected_first_index_of_option = 2;

    options.emplace_back(firstOption);
    options.emplace_back(secondOption);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->add_option(option_size, options);

    EXPECT_EQ(expected_first_num_of_option, entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_first_index_of_option, entry_ptr->get_first_option_run());
}

///
/// @brief Test that option with parent_options_size
///        can be added as second option
///
/// Expected:
/// - get_num_second_option() will return expected_second_num_option(1)
/// - get_second_option_run() will return expected_second_index_of_option(4)
TEST_F(EntryImplTest, AddOptionWithParentOptionSizeSecondOptionNumOfOptionsIs0)
{
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    option_ptr_t firstOption                      = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                     = std::make_shared<ip_option_impl>();
    int option_size                               = 2;
    const uint8_t expected_second_num_option      = 1;
    const uint8_t expected_second_index_of_option = 3;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);

    options.emplace_back(firstOption);
    options.emplace_back(secondOption);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->add_option(option_size, options);

    EXPECT_EQ(expected_second_num_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_second_index_of_option, entry_ptr->get_second_option_run());
}

///
/// @brief Test that option with parent_options_size
///        can be added as second option when m_num_of_options
///        for second option is not 0
///
/// Expected:
/// - get_num_second_option() will return expected_second_num_option(2)
/// - get_second_option_run() will return expected_second_index_of_option(4)
TEST_F(EntryImplTest, AddOptionWithParentOptionSizeSecondOptionNumOfOptionsIsNot0)
{
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    option_ptr_t firstOption                      = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                     = std::make_shared<ip_option_impl>();
    option_ptr_t thirdOption                      = std::make_shared<ip_option_impl>();
    int option_size                               = 2;
    const uint8_t expected_second_num_option      = 2;
    const uint8_t expected_second_index_of_option = 3;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);
    thirdOption->set_type(option_type::IPv4_MULTICAST);

    options.emplace_back(firstOption);
    options.emplace_back(secondOption);
    options.emplace_back(thirdOption);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->add_option(option_size, options);

    EXPECT_EQ(expected_second_num_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_second_index_of_option, entry_ptr->get_second_option_run());
}

///
/// @brief Test that option with parent_options_size
///        will be added as second option when option type is not
///        the same as second option type.
///
/// Expected:
/// - get_num_second_option() will return expected_second_num_option(1)
/// - get_second_option_run() will return expected_second_index_of_option(4)
TEST_F(EntryImplTest, AddOptionWithParentOptionSizeSecondOptionNumOfOptionsIsNotAdded)
{
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    option_ptr_t firstOption                      = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                     = std::make_shared<ip_option_impl>();
    int option_size                               = 2;
    const uint8_t expected_second_num_option      = 1;
    const uint8_t expected_second_index_of_option = 3;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);

    options.emplace_back(firstOption);
    options.emplace_back(secondOption);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->add_option(option_size, options);

    EXPECT_EQ(expected_second_num_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_second_index_of_option, entry_ptr->get_second_option_run());
}

///
/// @brief Test that options can be cleared
///
/// Expected:
/// - get_num_first_option() will return 0
/// - get_num_second_option() will return 0
TEST_F(EntryImplTest, ClearOptions)
{
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    option_ptr_t firstOption                    = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption                   = std::make_shared<ip_option_impl>();
    int option_size                             = 2;
    const uint8_t expected_first_num_of_option  = 1;
    const uint8_t expected_second_num_of_option = 1;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);

    options.emplace_back(firstOption);
    options.emplace_back(secondOption);

    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    entry_ptr->add_option(option_size, options);

    EXPECT_EQ(expected_first_num_of_option, entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_second_num_of_option, entry_ptr->get_num_second_option());

    entry_ptr->clear_options();

    EXPECT_EQ(0, entry_ptr->get_num_first_option());
    EXPECT_EQ(0, entry_ptr->get_num_second_option());
}

///
/// @brief Test that allowed option type is ENDPOINT
///        when option is IPv4_ENDPOINT
///
/// Expected:
/// - opt_type will be ENDPOINT
TEST_F(EntryImplTest, GetAllowedOptionTypeIPv4Endpoint)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    allowed_option_type opt_type = entry_ptr->get_allowed_option_type(option_type::IPv4_ENDPOINT);

    EXPECT_EQ(allowed_option_type::ENDPOINT, opt_type);
}

///
/// @brief Test that allowed option type is MULTICAST
///        when option is IPv4_MULTICAST
///
/// Expected:
/// - opt_type will be MULTICAST
TEST_F(EntryImplTest, GetAllowedOptionTypeIPv4Multicast)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    allowed_option_type opt_type = entry_ptr->get_allowed_option_type(option_type::IPv4_MULTICAST);

    EXPECT_EQ(allowed_option_type::MULTICAST, opt_type);
}

///
/// @brief Test that allowed option type is UNKNOWN
///        when option is UNKOWN
///
/// Expected:
/// - opt_type will be UNKNOWN
TEST_F(EntryImplTest, GetAllowedOptionTypeUnknown)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();

    allowed_option_type opt_type = entry_ptr->get_allowed_option_type(option_type::UNKNOWN);

    EXPECT_EQ(allowed_option_type::UNKNOWN, opt_type);
}

///
/// @brief Test that common entry fields can be converted to object
///
/// Expected:
/// - get_type() will return FIND_SERVICE
/// - get_first_option_run() will return expected_first_option_run(2)
/// - get_second_option_run() will return expected_second_option_run(3)
/// - get_num_first_option() will return expected_num_first_option(1)
/// - get_num_second_option() will return expected_num_second_option(2)
/// - get_service_id() will return expected_service_id(1)
/// - get_instance_id() will return expected_instance_id(2)
/// - get_major_ver() will return expected_major_ver(1)
/// - get_ttl() will return expected_ttl(66051)
TEST_F(EntryImplTest, VectorSetEntryCommonFields)
{
    std::shared_ptr<entry_impl> entry_ptr = std::make_shared<service_entry_impl>();
    option_ptr_t firstOption              = std::make_shared<ip_option_impl>();
    option_ptr_t secondOption             = std::make_shared<ip_option_impl>();
    option_ptr_t thirdOption              = std::make_shared<ip_option_impl>();
    ara::core::Vector<std::shared_ptr<option_impl>> options;
    int option_size            = 2;
    const uint8_t major_ver    = 1;
    const uint16_t service_id  = 1;
    const uint16_t instance_id = 2;
    const uint32_t ttl         = 66051;

    firstOption->set_type(option_type::IPv4_ENDPOINT);
    secondOption->set_type(option_type::IPv4_MULTICAST);
    thirdOption->set_type(option_type::IPv4_MULTICAST);

    options.emplace_back(firstOption);
    options.emplace_back(secondOption);
    options.emplace_back(thirdOption);

    ara::core::Vector<uint8_t> expected_stream = {
        0x00, // Type
        0x02, // First Option Index
        0x03, // Second Option Index
        0x12, // Number Of Options
        0x00, // Service ID - Start
        0x01, // Service ID - End
        0x00, // Instance ID - Start
        0x02, // Instance ID - End
        0x01, // Major Version
        0x01, // TTL - Start
        0x02,
        0x03 // TTL - End
    };

    entry_ptr->set_type(entry_type::FIND_SERVICE);
    entry_ptr->set_service_id(service_id);
    entry_ptr->set_instance_id(instance_id);
    entry_ptr->set_major_ver(major_ver);
    entry_ptr->set_ttl(ttl);
    entry_ptr->add_option(option_size, options);

    vector_converter_impl entry_bytes;

    entry_ptr->vector_set_entry_common_fields(entry_bytes);

    for (size_t index = 0; index < expected_stream.size(); index++)
    {
        EXPECT_EQ(expected_stream[index], entry_bytes.base_vector_[index]);
    }
}

///
/// @brief Test that common entry fields can be converted to object
///
/// Expected:
/// - get_type() will return FIND_SERVICE
/// - get_first_option_run() will return expected_first_option_run(2)
/// - get_second_option_run() will return expected_second_option_run(3)
/// - get_num_first_option() will return expected_num_first_option(1)
/// - get_num_second_option() will return expected_num_second_option(2)
/// - get_service_id() will return expected_service_id(1)
/// - get_instance_id() will return expected_instance_id(2)
/// - get_major_ver() will return expected_major_ver(1)
/// - get_ttl() will return expected_ttl(66051)
TEST_F(EntryImplTest, VectorGetEntryCommonFields)
{
    std::shared_ptr<entry_impl> entry_ptr    = std::make_shared<service_entry_impl>();
    const uint8_t expected_first_option_run  = 2;
    const uint8_t expected_second_option_run = 3;
    const uint8_t expected_num_first_option  = 1;
    const uint8_t expected_num_second_option = 2;
    const uint8_t expected_majort_ver        = 1;
    const uint16_t expected_service_id       = 1;
    const uint16_t expected_instance_id      = 2;
    const uint32_t expected_ttl              = 66051;

    ara::core::Vector<uint8_t> in_stream = {
        0x00, // Type
        0x02, // First Option Index
        0x03, // Second Option Index
        0x12, // Number Of Options
        0x00, // Service ID - Start
        0x01, // Service ID - End
        0x00, // Instance ID - Start
        0x02, // Instance ID - End
        0x01, // Major Version
        0x01, // TTL - Start
        0x02,
        0x03 // TTL - End
    };

    vector_converter_impl entry_bytes;

    entry_bytes.base_vector_.insert(entry_bytes.base_vector_.end(), in_stream.begin(), in_stream.end());

    entry_ptr->vector_get_entry_common_fields(entry_bytes);

    EXPECT_EQ(entry_type::FIND_SERVICE, entry_ptr->get_type());
    EXPECT_EQ(expected_first_option_run, entry_ptr->get_first_option_run());
    EXPECT_EQ(expected_second_option_run, entry_ptr->get_second_option_run());
    EXPECT_EQ(expected_num_first_option, entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_num_second_option, entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_service_id, entry_ptr->get_service_id());
    EXPECT_EQ(expected_instance_id, entry_ptr->get_instance_id());
    EXPECT_EQ(expected_majort_ver, entry_ptr->get_major_ver());
    EXPECT_EQ(expected_ttl, entry_ptr->get_ttl());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
