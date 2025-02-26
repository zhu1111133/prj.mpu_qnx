#include "eventgroup_entry_impl.h"

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class EventgroupEntryImplTest : public ::testing::Test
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
/// - get_minor_version() will return expected_minor_version(20)
TEST_F(EventgroupEntryImplTest, GetMinorVersionSet)
{
    // declare expected set value for minor version
    minor_version_t expected_minor_version = 20;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set minor version
    evtgrp_entry_ptr->set_minor_version(expected_minor_version);

    // get minor version
    minor_version_t actual_minor_version = evtgrp_entry_ptr->get_minor_version();

    EXPECT_EQ(expected_minor_version, actual_minor_version);
}

///
/// @brief Test get function for minor version
///        when value is not set
///
/// Expected:
/// - get_minor_version() will return expected_minor_version(0)
TEST_F(EventgroupEntryImplTest, GetMinorVersionNotSet)
{
    // declare expected set value for minor version
    minor_version_t expected_minor_version = 0;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // get minor version
    minor_version_t actual_minor_version = evtgrp_entry_ptr->get_minor_version();

    EXPECT_EQ(expected_minor_version, actual_minor_version);
}

///
/// @brief Test set/get functions for eventgroup counter
///
/// Expected:
/// - get_counter() will return expected_counter(2)
TEST_F(EventgroupEntryImplTest, GetCounterSet)
{
    // declare expected set value for eventgroup counter
    uint8_t expected_counter = 2;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set eventgroup counter
    evtgrp_entry_ptr->set_counter(expected_counter);

    // get eventgroup counter
    uint8_t actual_counter = evtgrp_entry_ptr->get_counter();

    EXPECT_EQ(expected_counter, actual_counter);
}

///
/// @brief Test set/get functions for eventgroup counter
///        when set value is over 4 bits
///
/// Expected:
/// - get_counter() will return expected_counter(0)
TEST_F(EventgroupEntryImplTest, GetCounterOver4BitsSet)
{
    // declare expected set value for eventgroup counter
    uint8_t expected_counter = 0;

    // declare set value that is over 4 bits
    uint8_t in_param_counter = 25;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set eventgroup counter
    evtgrp_entry_ptr->set_counter(in_param_counter);

    // get eventgroup counter
    uint8_t actual_counter = evtgrp_entry_ptr->get_counter();

    EXPECT_EQ(expected_counter, actual_counter);
}

///
/// @brief Test get function for eventgroup counter
///        when value is not set
///
/// Expected:
/// - get_counter() will return expected_counter(0)
TEST_F(EventgroupEntryImplTest, GetCounterNotSet)
{
    // declare expected set value for eventgroup counter
    uint8_t expected_counter = 0;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set eventgroup counter
    evtgrp_entry_ptr->set_counter(expected_counter);

    // get eventgroup counter
    uint8_t actual_counter = evtgrp_entry_ptr->get_counter();

    EXPECT_EQ(expected_counter, actual_counter);
}

///
/// @brief Test set/get functions for eventgroup ID
///
/// Expected:
/// - get_eventgroup_id() will return expected_eventgroup_id(10)
TEST_F(EventgroupEntryImplTest, GetEventgroupIDSet)
{
    // declare expected set value for eventgroup ID
    uint16_t expected_eventgroup_id = 10;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set eventgroup ID
    evtgrp_entry_ptr->set_eventgroup_id(expected_eventgroup_id);

    // get eventgroup ID
    uint16_t actual_eventgroup_id = evtgrp_entry_ptr->get_eventgroup_id();

    EXPECT_EQ(expected_eventgroup_id, actual_eventgroup_id);
}

///
/// @brief Test get function for eventgroup ID
///        when value is not set
///
/// Expected:
/// - get_eventgroup_id() will return expected_eventgroup_id(0)
TEST_F(EventgroupEntryImplTest, GetEventgroupIDNotSet)
{
    // declare expected set value for eventgroup ID
    uint16_t expected_eventgroup_id = 0;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // get eventgroup ID
    uint16_t actual_eventgroup_id = evtgrp_entry_ptr->get_eventgroup_id();

    EXPECT_EQ(expected_eventgroup_id, actual_eventgroup_id);
}

///
/// @brief Test set/get functions for eventgroup reserved
///
/// Expected:
/// - get_reserved() will return expected_reserved(5)
TEST_F(EventgroupEntryImplTest, GetEventgroupReservedSet)
{
    // declare expected set value for eventgroup reserved
    uint8_t expected_reserved = 5;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set eventgroup reserved
    evtgrp_entry_ptr->set_reserved(expected_reserved);

    // get eventgroup reserved
    uint8_t actual_reserved = evtgrp_entry_ptr->get_reserved();

    EXPECT_EQ(expected_reserved, actual_reserved);
}

///
/// @brief Test get function for eventgroup reserved
///        when value is not set
///
/// Expected:
/// - get_reserved() will return expected_reserved(0)
TEST_F(EventgroupEntryImplTest, GetEventgroupReservedNotSet)
{
    // declare expected set value for eventgroup reserved
    uint8_t expected_reserved = 0;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // get eventgroup reserved
    uint8_t actual_reserved = evtgrp_entry_ptr->get_reserved();

    EXPECT_EQ(expected_reserved, actual_reserved);
}

///
/// @brief Test set/get functions for eventgroup second reserved
///
/// Expected:
/// - get_reserved_second() will return expected_reserved_second(5)
TEST_F(EventgroupEntryImplTest, GetEventgroupReservedSecondSet)
{
    // declare expected set value for eventgroup reserved
    uint8_t expected_reserved_second = 5;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set eventgroup second reserved
    evtgrp_entry_ptr->set_reserved_second(expected_reserved_second);

    // get eventgroup second reserved
    uint8_t actual_reserved_second = evtgrp_entry_ptr->get_reserved_second();

    EXPECT_EQ(expected_reserved_second, actual_reserved_second);
}

///
/// @brief Test get functions for eventgroup second reserved
///        when value is not set
///
/// Expected:
/// - get_reserved_second() will return expected_reserved_second(0)
TEST_F(EventgroupEntryImplTest, GetEventgroupReservedSecondNotSet)
{
    // declare expected set value for eventgroup reserved
    uint8_t expected_reserved_second = 0;

    // declare eventgroup_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // get eventgroup second reserved
    uint8_t actual_reserved_second = evtgrp_entry_ptr->get_reserved_second();

    EXPECT_EQ(expected_reserved_second, actual_reserved_second);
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
/// - get_reserved() will return expected_reserved(0)
/// - get_reserved_second() will return expected_reserved_two(0)
/// - get_counter() will return expected_counter(0)
/// - get_eventgroup_id() will return expected_eventgroup_id(1)
TEST_F(EventgroupEntryImplTest, ConvertBytesToObject)
{
    // declare expected values
    const uint32_t expected_first_opt_run     = 0;
    const uint32_t expected_second_opt_run    = 1;
    const uint32_t expected_first_opt         = 0;
    const uint32_t expected_second_opt        = 0;
    const uint32_t expected_service_id        = 99;
    const uint32_t expected_instance_id       = 19;
    const uint32_t expected_major_ver         = 1;
    const uint32_t expected_ttl               = 16777215;
    const uint32_t expected_reserved          = 12;
    const uint32_t expected_reserved_two      = 3;
    const uint32_t expected_counter           = 4;
    const uint32_t expected_eventgroup_id     = 1;

    // declare Byte stream to be converted (subscribe eventgroup entry)
    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x00, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x06, 0x00, 0x01, 0x00, // Entry Type, Index of 1st option, Index of 2nd option, Number of option 1 & 2
        0x00, 0x63, 0x00, 0x13, // Service ID, Instance ID
        0x01, 0xFF, 0xFF, 0xFF, // Major Version, TTL
        0x0C, 0x34, 0x00, 0x01, // Reserved, Initial Data Requested Flag, Reserved 2, Counter, Eventgroup ID
        0x00, 0x00, 0x00, 0x00  // Length of Options
    };

    // declare service_entry_impl pointer and convert bytes to object
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>(&in_stream[24],
                                                                                                      16);

    EXPECT_EQ(entry_type::SUBS_EVENT_GRP, evtgrp_entry_ptr->get_type());
    EXPECT_EQ(expected_first_opt_run, evtgrp_entry_ptr->get_first_option_run());
    EXPECT_EQ(expected_second_opt_run, evtgrp_entry_ptr->get_second_option_run());
    EXPECT_EQ(expected_first_opt, evtgrp_entry_ptr->get_num_first_option());
    EXPECT_EQ(expected_second_opt, evtgrp_entry_ptr->get_num_second_option());
    EXPECT_EQ(expected_service_id, evtgrp_entry_ptr->get_service_id());
    EXPECT_EQ(expected_instance_id, evtgrp_entry_ptr->get_instance_id());
    EXPECT_EQ(expected_major_ver, evtgrp_entry_ptr->get_major_ver());
    EXPECT_EQ(expected_ttl, evtgrp_entry_ptr->get_ttl());
    EXPECT_EQ(expected_reserved, evtgrp_entry_ptr->get_reserved());
    EXPECT_EQ(expected_reserved_two, evtgrp_entry_ptr->get_reserved_second());
    EXPECT_EQ(expected_counter, evtgrp_entry_ptr->get_counter());
    EXPECT_EQ(expected_eventgroup_id, evtgrp_entry_ptr->get_eventgroup_id());
}

///
/// @brief Test that entry object can be converted into bytes
///
/// Expected:
/// - Contents of byte vector should be correct
TEST_F(EventgroupEntryImplTest, ConvertObjectToBytes)
{
    // declare values to be set in object
    const service_id_t service_id   = 0x63;
    const instance_id_t instance_id = 0x13;
    const major_version_t major_ver = 0x01;
    const ttl_t ttl                 = 0xFFFFFF;
    const uint8_t reserved          = 0x0C;
    const uint8_t reserved_two      = 0x03;
    const uint8_t counter           = 0x04;
    const uint16_t eventgroup_id    = 0x01;

    // declare expected converted stream (subscribe eventgroup entry)
    ara::core::Vector<uint8_t> expect_stream{
        0x06, // Entry Type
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
        0x0C, // Reserved
        0x34, // Initial Data Requested Flag, Reserved 2, Counter
        0x00, // Eventgroup ID - Start
        0x01, // Eventgroup ID - End
    };

    // declare actual stream
    ara::core::Vector<uint8_t> actual_stream;

    // declare service_entry_impl pointer
    std::shared_ptr<eventgroup_entry_impl> evtgrp_entry_ptr = std::make_shared<eventgroup_entry_impl>();

    // set entry ptr value
    evtgrp_entry_ptr->set_type(entry_type::SUBS_EVENT_GRP);
    evtgrp_entry_ptr->set_service_id(service_id);
    evtgrp_entry_ptr->set_instance_id(instance_id);
    evtgrp_entry_ptr->set_major_ver(major_ver);
    evtgrp_entry_ptr->set_ttl(ttl);
    evtgrp_entry_ptr->set_reserved(reserved);
    evtgrp_entry_ptr->set_reserved_second(reserved_two);
    evtgrp_entry_ptr->set_counter(counter);
    evtgrp_entry_ptr->set_eventgroup_id(eventgroup_id);

    // convert object to bytes
    evtgrp_entry_ptr->convert_to_bytes(actual_stream);

    for (size_t index = 0; index < expect_stream.size(); index++)
    {
        EXPECT_EQ(expect_stream[index], actual_stream[index]);
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
