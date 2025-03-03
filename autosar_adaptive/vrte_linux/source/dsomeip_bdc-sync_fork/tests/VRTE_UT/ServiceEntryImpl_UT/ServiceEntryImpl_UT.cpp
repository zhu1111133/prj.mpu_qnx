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
class ServiceEntryImplTest : public ::testing::Test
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
/// @brief Test set/get functions for minor version
///
/// Expected:
/// - get_minor_version() will return expected_minor_version(10)
TEST_F(ServiceEntryImplTest, GetMinorVersionSet)
{
    // declare expected set value for minor version
    minor_version_t expected_minor_version = 10;

    // declare service_entry_impl pointer
    std::shared_ptr<service_entry_impl> svc_entry_ptr = std::make_shared<service_entry_impl>();

    // set minor version value
    svc_entry_ptr->set_minor_version(expected_minor_version);

    // get minor version set
    minor_version_t actual_minor_version = svc_entry_ptr->get_minor_version();

    EXPECT_EQ(expected_minor_version, actual_minor_version);
}

///
/// @brief Test get function for minor version
///        when value is not set.
///
/// Expected:
/// - get_minor_version() will return expected_minor_version(0)
TEST_F(ServiceEntryImplTest, GetMinorVersionNotSet)
{
    // declare expected set value for minor version
    minor_version_t expected_minor_version = 0;

    // declare service_entry_impl pointer
    std::shared_ptr<service_entry_impl> svc_entry_ptr = std::make_shared<service_entry_impl>();

    // get minor version set
    minor_version_t actual_minor_version = svc_entry_ptr->get_minor_version();

    EXPECT_EQ(expected_minor_version, actual_minor_version);
}

///
/// @brief Test that vector of bytes can be converted into an entry object
///
/// Expected:
/// - get_type() will return FIND_SERVICE
/// - get_first_option_run() will return expected_first_opt_run(0)
/// - get_second_option_run() will return expected_second_opt_run(1)
/// - get_num_first_option() will return expected_first_opt(0)
/// - get_num_second_option will return expected_second_opt(0)
/// - get_service_id() will return expected_service_id(99)
/// - get_instance_id() will return expected_instance_id(19)
/// - get_major_ver() will return expected_major_ver(1)
/// - get_ttl() will return expected_ttl(16777215)
/// - get_minor_version() will return expected_minor(1)
TEST_F(ServiceEntryImplTest, ConvertBytesToObject)
{
    // declare expected values
    const uint32_t expected_first_opt_run  = 0;
    const uint32_t expected_second_opt_run = 1;
    const uint32_t expected_first_opt      = 0;
    const uint32_t expected_second_opt     = 0;
    const uint32_t expected_service_id     = 99;
    const uint32_t expected_instance_id    = 19;
    const uint32_t expected_major_ver      = 1;
    const uint32_t expected_ttl            = 16777215;
    const uint32_t expected_minor          = 1;

    // declare Byte stream to be converted (find service entry)
    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x00, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x00, 0x00, 0x01, 0x00, // Entry Type, Index of 1st option, Index of 2nd option, Number of option 1 & 2
        0x00, 0x63, 0x00, 0x13, // Service ID, Instance ID
        0x01, 0xFF, 0xFF, 0xFF, // Major Version, TTL
        0x00, 0x00, 0x00, 0x01, // Minor Version
        0x00, 0x00, 0x00, 0x00  // Length of Options
    };

    // declare service_entry_impl pointer and convert bytes to object
    std::shared_ptr<service_entry_impl> svc_entry_ptr = std::make_shared<service_entry_impl>(&in_stream[24], 16);

    EXPECT_EQ(entry_type::FIND_SERVICE, svc_entry_ptr->get_type());
    EXPECT_EQ(expected_first_opt_run, svc_entry_ptr->get_first_option_run());
    EXPECT_EQ(expected_second_opt_run, svc_entry_ptr->get_second_option_run());
    EXPECT_EQ(expected_first_opt, svc_entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_second_opt, svc_entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_service_id, svc_entry_ptr->get_service_id());
    EXPECT_EQ(expected_instance_id, svc_entry_ptr->get_instance_id());
    EXPECT_EQ(expected_major_ver, svc_entry_ptr->get_major_ver());
    EXPECT_EQ(expected_ttl, svc_entry_ptr->get_ttl());
    EXPECT_EQ(expected_minor, svc_entry_ptr->get_minor_version());
}

///
/// @brief Test that entry object can be converted into bytes
///
/// Expected:
/// - Contents of byte vector should be correct
TEST_F(ServiceEntryImplTest, ConvertObjectToBytes)
{
    // declare values to be set in object
    const service_id_t service_id   = 0x63;
    const instance_id_t instance_id = 0x13;
    const major_version_t major_ver = 0x01;
    const ttl_t ttl                 = 0xFFFFFF;
    const minor_version_t minor_ver = 0x01;

    // declare expected converted stream (find service entry)
    ara::core::Vector<uint8_t> expect_stream{
        0x00, // Entry Type
        0x00, // Index of 1st option
        0x00, // Index of 2nd option
        0x00, // Number of option 1 & 2
        0x00, // Service ID - Start
        0x63, // Service ID - End
        0x00, // Instance ID - Start
        0x13, // Instance ID - End
        0x01, // Major Version
        0xFF, // TTL - Start
        0xFF,
        0xFF, // TTL - End
        0x00, // Minor Version - Start
        0x00,
        0x00,
        0x01 // Minor Version - End
    };

    // declare actual stream
    ara::core::Vector<uint8_t> actual_stream;

    // declare service_entry_impl pointer
    std::shared_ptr<service_entry_impl> svc_entry_ptr = std::make_shared<service_entry_impl>();

    // set entry ptr value
    svc_entry_ptr->set_type(entry_type::FIND_SERVICE);
    svc_entry_ptr->set_service_id(service_id);
    svc_entry_ptr->set_instance_id(instance_id);
    svc_entry_ptr->set_major_ver(major_ver);
    svc_entry_ptr->set_ttl(ttl);
    svc_entry_ptr->set_minor_version(minor_ver);

    // convert object to bytes
    svc_entry_ptr->convert_to_bytes(actual_stream);

    for (size_t index = 0; index < expect_stream.size(); index++)
    {
        EXPECT_EQ(expect_stream[index], actual_stream[index]);
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
