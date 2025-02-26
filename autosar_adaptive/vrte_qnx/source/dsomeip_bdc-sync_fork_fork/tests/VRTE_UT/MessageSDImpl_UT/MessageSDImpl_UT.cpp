#include "eventgroup_entry_impl.h"
#include "ip_option_impl.h"
#include "service_entry_impl.h"
#define private public
#include "message_sd_impl.h"
#undef private

#include "gtest/gtest.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class MessageSDImplTest : public ::testing::Test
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
/// @brief Test that message can be converted and that entries and
///        options will be created.
///
/// Expected:
/// - get_reboot_flag() will return false
/// - get_unicast_flag() will return false
/// - get_recv_length_of_entries() will return expected_recv_len_of_entries(16)
/// - get_recv_length_of_options will return expected_recv_len_of_options(12)
/// - get_length_of_entries() will return expected_len_of_entries(16)
/// - get_length_of_options() will return expected_len_of_options(15)
TEST_F(MessageSDImplTest, ConvertMessageOK)
{
    const uint32_t expected_recv_len_of_entries = 16;
    const uint32_t expected_recv_len_of_options = 12;
    const uint32_t expected_len_of_entries      = 16;
    const uint32_t expected_len_of_options      = 15;

    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0x00, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x00, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x00, 0x00, 0x00, 0x0C, // Length of Options
        0x00, 0x09, 0x04, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x08, 0x09, 0x0A, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>(std::move(in_stream));
    message->deserialize_message();

    EXPECT_FALSE(message->get_reboot_flag());
    EXPECT_FALSE(message->get_unicast_flag());
    EXPECT_EQ(expected_recv_len_of_entries, message->get_recv_length_of_entries());
    EXPECT_EQ(expected_recv_len_of_options, message->get_recv_length_of_options());
    EXPECT_EQ(expected_len_of_entries, message->get_length_of_entries());
    EXPECT_EQ(expected_len_of_options, message->get_length_of_options());
}

///
/// @brief Test that message can be converted but no entries will be
///        created because entry type is not valid.
///
/// Expected:
/// - get_reboot_flag() will return true
/// - get_unicast_flag() will return true
/// - get_recv_length_of_entries() will return expected_recv_len_of_entries(16)
/// - get_recv_length_of_options will return expected_recv_len_of_options(12)
/// - get_length_of_entries() will return expected_len_of_entries(0)
/// - get_length_of_options() will return expected_len_of_options(15)
TEST_F(MessageSDImplTest, ConvertMessageInvalidEntry)
{
    const uint32_t expected_recv_len_of_entries = 16;
    const uint32_t expected_recv_len_of_options = 12;
    const uint32_t expected_len_of_entries      = 0;
    const uint32_t expected_len_of_options      = 15;

    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xC0, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x03, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x00, 0x00, 0x00, 0x0C, // Length of Options
        0x00, 0x09, 0x04, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x08, 0x09, 0x0A, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>(std::move(in_stream));
    message->deserialize_message();

    EXPECT_TRUE(message->get_reboot_flag());
    EXPECT_TRUE(message->get_unicast_flag());
    EXPECT_EQ(expected_recv_len_of_entries, message->get_recv_length_of_entries());
    EXPECT_EQ(expected_recv_len_of_options, message->get_recv_length_of_options());
    EXPECT_EQ(expected_len_of_entries, message->get_length_of_entries());
    EXPECT_EQ(expected_len_of_options, message->get_length_of_options());
}

///
/// @brief Test that message can be converted but no options
///        will be created because the size of the stream is
///        less than the expected options index.
///
/// Expected:
/// - get_reboot_flag() will return true
/// - get_unicast_flag() will return true
/// - get_recv_length_of_entries() will return expected_recv_len_of_entries(28)
/// - get_recv_length_of_options will return expected_recv_len_of_options(11)
/// - get_length_of_entries() will return expected_len_of_entries(16)
/// - get_length_of_options() will return expected_len_of_options(0)
TEST_F(MessageSDImplTest, ConvertMessageUnableToGetOptionLength)
{
    const uint32_t expected_recv_len_of_entries = 28;
    const uint32_t expected_recv_len_of_options = 11;
    const uint32_t expected_len_of_entries      = 16;
    const uint32_t expected_len_of_options      = 0;

    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xC0, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x1C, // Length of Entries
        0x00, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x0F, 0x00, 0x00, 0x0C, // Length of Options
        0x00, 0x09, 0x04, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x00, 0x00, 0x00, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>(std::move(in_stream));
    message->deserialize_message();

    EXPECT_TRUE(message->get_reboot_flag());
    EXPECT_TRUE(message->get_unicast_flag());
    EXPECT_EQ(expected_recv_len_of_entries, message->get_recv_length_of_entries());
    EXPECT_EQ(expected_recv_len_of_options, message->get_recv_length_of_options());
    EXPECT_EQ(expected_len_of_entries, message->get_length_of_entries());
    EXPECT_EQ(expected_len_of_options, message->get_length_of_options());
}

///
/// @brief Test that message can be converted but no options
///        will be created because the size of the stream is
///        less than the last options index.
///
/// Expected:
/// - get_reboot_flag() will return true
/// - get_unicast_flag() will return true
/// - get_recv_length_of_entries() will return expected_recv_len_of_entries(16)
/// - get_recv_length_of_options will return expected_recv_len_of_options(12)
/// - get_length_of_entries() will return expected_len_of_entries(16)
/// - get_length_of_options() will return expected_len_of_options(0)
TEST_F(MessageSDImplTest, ConvertMessageMessageSizeLessThanOptionLastIndex)
{
    const uint32_t expected_recv_len_of_entries = 16;
    const uint32_t expected_recv_len_of_options = 12;
    const uint32_t expected_len_of_entries      = 16;
    const uint32_t expected_len_of_options      = 0;

    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xC0, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x00, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x00, 0x00, 0x00, 0x0C, // Length of Options
        0x00, 0x0A, 0x04, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x08, 0x09, 0x0A, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>(std::move(in_stream));
    message->deserialize_message();

    EXPECT_TRUE(message->get_reboot_flag());
    EXPECT_TRUE(message->get_unicast_flag());
    EXPECT_EQ(expected_recv_len_of_entries, message->get_recv_length_of_entries());
    EXPECT_EQ(expected_recv_len_of_options, message->get_recv_length_of_options());
    EXPECT_EQ(expected_len_of_entries, message->get_length_of_entries());
    EXPECT_EQ(expected_len_of_options, message->get_length_of_options());
}

///
/// @brief Test that message can be converted but no options
///        will be created because the index of the last option
///        is less than expected.
///
/// Expected:
/// - get_reboot_flag() will return true
/// - get_unicast_flag() will return true
/// - get_recv_length_of_entries() will return expected_recv_len_of_entries(16)
/// - get_recv_length_of_options will return expected_recv_len_of_options(11)
/// - get_length_of_entries() will return expected_len_of_entries(16)
/// - get_length_of_options() will return expected_len_of_options(0)
TEST_F(MessageSDImplTest, ConvertMessageOptionLastIndexLessThanExpected)
{
    const uint32_t expected_recv_len_of_entries = 16;
    const uint32_t expected_recv_len_of_options = 11;
    const uint32_t expected_len_of_entries      = 16;
    const uint32_t expected_len_of_options      = 0;

    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xC0, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x00, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x00, 0x00, 0x00, 0x0B, // Length of Options
        0x00, 0x09, 0x04, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x08, 0x09, 0x0A, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>(std::move(in_stream));
    message->deserialize_message();

    EXPECT_TRUE(message->get_reboot_flag());
    EXPECT_TRUE(message->get_unicast_flag());
    EXPECT_EQ(expected_recv_len_of_entries, message->get_recv_length_of_entries());
    EXPECT_EQ(expected_recv_len_of_options, message->get_recv_length_of_options());
    EXPECT_EQ(expected_len_of_entries, message->get_length_of_entries());
    EXPECT_EQ(expected_len_of_options, message->get_length_of_options());
}

///
/// @brief Test that message can be converted but no options
///        will be created because the option type is invalid.
///
/// Expected:
/// - get_reboot_flag() will return true
/// - get_unicast_flag() will return true
/// - get_recv_length_of_entries() will return expected_recv_len_of_entries(16)
/// - get_recv_length_of_options will return expected_recv_len_of_options(12)
/// - get_length_of_entries() will return expected_len_of_entries(16)
/// - get_length_of_options() will return expected_len_of_options(0)
TEST_F(MessageSDImplTest, ConvertMessageInvalidOption)
{
    const uint32_t expected_recv_len_of_entries = 16;
    const uint32_t expected_recv_len_of_options = 12;
    const uint32_t expected_len_of_entries      = 16;
    const uint32_t expected_len_of_options      = 0;

    ara::core::Vector<uint8_t> in_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xC0, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x00, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x00, 0x00, 0x00, 0x0C, // Length of Options
        0x00, 0x09, 0x00, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x08, 0x09, 0x0A, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>(std::move(in_stream));
    message->deserialize_message();

    EXPECT_TRUE(message->get_reboot_flag());
    EXPECT_TRUE(message->get_unicast_flag());
    EXPECT_EQ(expected_recv_len_of_entries, message->get_recv_length_of_entries());
    EXPECT_EQ(expected_recv_len_of_options, message->get_recv_length_of_options());
    EXPECT_EQ(expected_len_of_entries, message->get_length_of_entries());
    EXPECT_EQ(expected_len_of_options, message->get_length_of_options());
}

///
/// @brief Tests that FIND_SERVICE type entry can be created
///
/// Expected:
/// - entry_ptr->get_type() will return FIND_SERVICE
TEST_F(MessageSDImplTest, CreateEntryFindService)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data                             = 0;
    int size                                 = 16;
    entry_ptr_t entry_ptr                    = message->create_entry(&data, size);

    EXPECT_EQ(entry_type::FIND_SERVICE, entry_ptr->get_type());
}

///
/// @brief Tests that OFFER_SERVICE type entry can be created
///
/// Expected:
/// - entry_ptr->get_type() will return OFFER_SERVICE
TEST_F(MessageSDImplTest, CreateEntryOfferService)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data                             = 1;
    int size                                 = 16;
    entry_ptr_t entry_ptr                    = message->create_entry(&data, size);

    EXPECT_EQ(entry_type::OFFER_SERVICE, entry_ptr->get_type());
}

///
/// @brief Tests that SUBS_EVENT_GRP type entry can be created
///
/// Expected:
/// - entry_ptr->get_type() will return SUBS_EVENT_GRP
TEST_F(MessageSDImplTest, CreateEntrySubscribe)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data                             = 6;
    int size                                 = 16;
    entry_ptr_t entry_ptr                    = message->create_entry(&data, size);

    EXPECT_EQ(entry_type::SUBS_EVENT_GRP, entry_ptr->get_type());
}

///
/// @brief Tests that SUBS_EVENT_GRP_ACK type entry can be created
///
/// Expected:
/// - entry_ptr->get_type() will return SUBS_EVENT_GRP_ACK
TEST_F(MessageSDImplTest, CreateEntrySubscribeAck)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data                             = 7;
    int size                                 = 16;
    entry_ptr_t entry_ptr                    = message->create_entry(&data, size);

    EXPECT_EQ(entry_type::SUBS_EVENT_GRP_ACK, entry_ptr->get_type());
}

///
/// @brief Tests that no entry will be created when invalid data is passed
///
/// Expected:
/// - entry_ptr will be 0
TEST_F(MessageSDImplTest, CreateEntryInvalidEntry)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data                             = 99;
    int size                                 = 16;
    entry_ptr_t entry_ptr                    = message->create_entry(&data, size);

    entry_ptr_t empty_ptr = 0;

    EXPECT_EQ(empty_ptr, entry_ptr);
}

///
/// @brief Tests that option will not be created when
///        size is 0.
///
/// Expected:
/// - option_ptr is 0
TEST_F(MessageSDImplTest, CreateOptionConfigurationOptionInvalidSize)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data[]                           = {0, 0, 1};
    int size                                 = 0;
    option_ptr_t option_ptr                  = message->create_option(data, size);

    option_ptr_t empty_ptr = 0;

    EXPECT_EQ(empty_ptr, option_ptr);
}

///
/// @brief Tests that IPv4_ENDPOINT option can be created
///
/// Expected:
/// - option_ptr->get_type() will return IPv4_ENDPOINT
TEST_F(MessageSDImplTest, CreateOptionIPv4EndpointOption)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data[]                           = {0, 0, 4};
    int size                                 = 12;
    option_ptr_t option_ptr                  = message->create_option(data, size);

    EXPECT_EQ(option_type::IPv4_ENDPOINT, option_ptr->get_type());
}

///
/// @brief Tests that IPv4_MULTICAST option can be created
///
/// Expected:
/// - option_ptr->get_type() will return IPv4_MULTICAST
TEST_F(MessageSDImplTest, CreateOptionIPv4MulticastOption)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data[]                           = {0, 0, 20};
    int size                                 = 12;
    option_ptr_t option_ptr                  = message->create_option(data, size);

    EXPECT_EQ(option_type::IPv4_MULTICAST, option_ptr->get_type());
}

///
/// @brief Tests that option will not be created
///        when size is not multiple of 12
/// Expected:
/// - option_ptr is empty
TEST_F(MessageSDImplTest, CreateOptionIPOptionInvalidSize)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data[]                           = {0, 0, 38};
    int size                                 = 16;
    option_ptr_t option_ptr                  = message->create_option(data, size);

    option_ptr_t empty_ptr = 0;

    EXPECT_EQ(empty_ptr, option_ptr);
}

///
/// @brief Tests that option will not be created
///        when data is invalid
/// Expected:
/// - option_ptr is empty
TEST_F(MessageSDImplTest, CreateOptionInvalidData)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data[]                           = {0, 0, 99};
    int size                                 = 16;
    option_ptr_t option_ptr                  = message->create_option(data, size);

    option_ptr_t empty_ptr = 0;

    EXPECT_EQ(empty_ptr, option_ptr);
}

///
/// @brief Tests that reboot flag can be set to true
///
/// Expected:
/// - get_reboot_flag() will return true
TEST_F(MessageSDImplTest, GetRebootFlagEnabledSet)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_reboot_flag(true);

    EXPECT_TRUE(message->get_reboot_flag());
}

///
/// @brief Tests that reboot flag can be set to false
///
/// Expected:
/// - get_reboot_flag() will return false
TEST_F(MessageSDImplTest, GetRebootFlagDisabledSet)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_reboot_flag(false);

    EXPECT_FALSE(message->get_reboot_flag());
}

///
/// @brief Tests that unicast flag can be set to true
///
/// Expected:
/// - get_unicast_flag() will return true
TEST_F(MessageSDImplTest, GetUnicastFlagEnabledSet)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_unicast_flag(true);

    EXPECT_TRUE(message->get_unicast_flag());
}

///
/// @brief Tests that unicast flag can be set to false
///
/// Expected:
/// - get_unicast_flag() will return false
TEST_F(MessageSDImplTest, GetUnicastFlagDisabledSet)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_unicast_flag(false);

    EXPECT_FALSE(message->get_unicast_flag());
}

///
/// @brief Tests that length of entries can be set
///
/// Expected:
/// - get_recv_length_of_entries() will return expected_len_of_entries(100)
TEST_F(MessageSDImplTest, GetLengthOfEntriesSet)
{
    const uint32_t expected_len_of_entries = 100;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_length_of_entries(expected_len_of_entries);

    uint32_t len_of_entries = message->get_recv_length_of_entries();

    EXPECT_EQ(expected_len_of_entries, len_of_entries);
}

///
/// @brief Tests that length of options can be set
///
/// Expected:
/// - get_recv_length_of_options() will return 50
TEST_F(MessageSDImplTest, GetLengthOfOptionsSet)
{
    const uint32_t expected_len_of_options = 50;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_length_of_options(expected_len_of_options);

    uint32_t len_of_options = message->get_recv_length_of_options();

    EXPECT_EQ(expected_len_of_options, len_of_options);
}

///
/// @brief Tests that entry can be inserted
///
/// Expected:
/// - get_length_of_entries() will return expected_len_of_entries(16)
TEST_F(MessageSDImplTest, InsertEntry)
{
    const uint32_t expected_len_of_entries = 16;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    entry_ptr_t entry_ptr = std::make_shared<service_entry_impl>();

    uint32_t len_of_entries = message->get_length_of_entries();

    EXPECT_EQ(0, len_of_entries);

    message->insert(entry_ptr);

    len_of_entries = message->get_length_of_entries();

    EXPECT_EQ(expected_len_of_entries, len_of_entries);
}

///
/// @brief Tests that options can be inserted
///
/// Expected:
/// - get_length_of_options() will return expected_len_of_options(19)
TEST_F(MessageSDImplTest, InsertOption)
{
    const uint32_t expected_len_of_options = 19;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    option_ptr_t option_ptr                  = std::make_shared<ip_option_impl>();

    option_ptr->set_length(16);

    uint32_t len_of_options = message->get_length_of_options();

    EXPECT_EQ(0, len_of_options);

    message->insert(option_ptr);

    len_of_options = message->get_length_of_options();

    EXPECT_EQ(expected_len_of_options, len_of_options);
}

///
/// @brief Tests that multiple options can be inserted
///
/// Expected:
/// - get_length_of_options() will return expected_len_of_options(36)
TEST_F(MessageSDImplTest, InsertOptionsVector)
{
    const uint32_t expected_len_of_options = 26;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    ara::core::Vector<option_ptr_t> options;
    option_ptr_t option_ptr1 = std::make_shared<ip_option_impl>();
    option_ptr_t option_ptr2 = std::make_shared<ip_option_impl>();

    option_ptr1->set_length(8);
    option_ptr2->set_length(12);

    options.emplace_back(option_ptr1);
    options.emplace_back(option_ptr2);

    uint32_t len_of_options = message->get_length_of_options();

    EXPECT_EQ(0, len_of_options);

    message->insert(options);

    len_of_options = message->get_length_of_options();

    EXPECT_EQ(expected_len_of_options, len_of_options);
}

///
/// @brief Tests that entry and option can be inserted
///
/// Expected:
/// - get_length_of_entries() will return expected_len_of_entries(16)
/// - get_length_of_options() will return expected_len_of_options(34)
TEST_F(MessageSDImplTest, GetLengthofEntriesAndOptionsMultipleIpOption)
{
    const uint32_t expected_len_of_entries = 16;
    const uint32_t expected_len_of_options = 34;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    entry_ptr_t entry_ptr = std::make_shared<eventgroup_entry_impl>();

    ara::core::Vector<option_ptr_t> options;
    option_ptr_t option_ptr1 = std::make_shared<ip_option_impl>();
    option_ptr_t option_ptr2 = std::make_shared<ip_option_impl>();

    option_ptr1->set_length(16);
    option_ptr2->set_length(12);

    options.emplace_back(option_ptr1);
    options.emplace_back(option_ptr2);

    uint32_t ret_len_of_entries = message->get_length_of_entries();
    uint32_t ret_len_of_options = message->get_length_of_options();

    EXPECT_EQ(0, ret_len_of_entries);
    EXPECT_EQ(0, ret_len_of_options);

    message->insert(entry_ptr, options);

    ret_len_of_entries = message->get_length_of_entries();
    ret_len_of_options = message->get_length_of_options();

    EXPECT_EQ(expected_len_of_entries, ret_len_of_entries);
    EXPECT_EQ(expected_len_of_options, ret_len_of_options);
}

///
/// @brief Tests that length of message can be retrieved
///
/// Expected:
/// - get_length() will return expected_len(20)
TEST_F(MessageSDImplTest, GetLengthOfMessage)
{
    const uint32_t expected_len = 20;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    uint32_t length = message->get_length();

    EXPECT_EQ(expected_len, length);
}

///
/// @brief Tests that option index can be found
///
/// Expected:
/// - get_option_index() will return true
/// - option index is expected_index(1)
TEST_F(MessageSDImplTest, GetOptionIndexReturnTrue)
{
    const uint16_t expected_index = 1;

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    ara::core::Vector<uint8_t> address{127, 0, 0, 1};

    option_ptr_t option1 = std::make_shared<ip_option_impl>(777, protocol_type::UDP, address);
    option_ptr_t option2 = std::make_shared<ip_option_impl>(888, protocol_type::TCP, address);
    option_ptr_t option3 = std::make_shared<ip_option_impl>(999, protocol_type::UDP_TCP, address);

    option1->set_type(option_type::IPv4_ENDPOINT);
    option2->set_type(option_type::IPv4_ENDPOINT);
    option3->set_type(option_type::IPv4_ENDPOINT);

    message->insert(option1);
    message->insert(option2);
    message->insert(option3);

    uint16_t option_index   = 99;
    bool option_index_found = message->get_option_index(option2, option_index);

    EXPECT_TRUE(option_index_found);
    EXPECT_EQ(expected_index, option_index);
}

///
/// @brief Tests that option index cannot be found
///
/// Expected:
/// - get_option_index() will return false
TEST_F(MessageSDImplTest, GetOptionIndexReturnFalse)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    ara::core::Vector<uint8_t> address{127, 0, 0, 1};

    option_ptr_t option1 = std::make_shared<ip_option_impl>(777, protocol_type::UDP, address);
    option_ptr_t option2 = std::make_shared<ip_option_impl>(888, protocol_type::TCP, address);
    option_ptr_t option3 = std::make_shared<ip_option_impl>(999, protocol_type::UDP_TCP, address);

    message->insert(option1);
    message->insert(option2);
    message->insert(option3);

    uint16_t option_index   = 99;
    bool option_index_found = message->get_option_index(option2, option_index);

    EXPECT_EQ(false, option_index_found);
}

///
/// @brief Tests that options can be retrieved
///
/// Expected:
/// - ret_options[0] is IPv4_ENDPOINT type
/// - ret_options[1] is IPv4_ENDPOINT type
TEST_F(MessageSDImplTest, GetOptionsInsertedMultipleIpOption)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    option_ptr_t option1 = std::make_shared<ip_option_impl>();
    option_ptr_t option2 = std::make_shared<ip_option_impl>();

    message->insert(option1);
    message->insert(option2);

    ara::core::Vector<option_ptr_t> ret_options = message->get_options();

    EXPECT_EQ(option_type::IPv4_ENDPOINT, ret_options[0]->get_type());
    EXPECT_EQ(option_type::IPv4_ENDPOINT, ret_options[1]->get_type());
}

///
/// @brief Tests that entries can be retrieved
///
/// Expected:
/// - ret_entries[0] is FIND_SERVICE type
/// - ret_entries[1] is SUBS_EVENT_GRP type
TEST_F(MessageSDImplTest, GetEntriesInserted)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    entry_ptr_t entry1 = std::make_shared<service_entry_impl>();
    entry_ptr_t entry2 = std::make_shared<eventgroup_entry_impl>();

    message->insert(entry1);
    message->insert(entry2);

    ara::core::Vector<entry_ptr_t> ret_entries = message->get_entries();

    EXPECT_EQ(entry_type::FIND_SERVICE, ret_entries[0]->get_type());
    EXPECT_EQ(entry_type::SUBS_EVENT_GRP, ret_entries[1]->get_type());
}

///
/// @brief Tests that message can be coverted to bytes
///
/// Expected:
/// - Contents of byte vector should be correct
TEST_F(MessageSDImplTest, ConvertToBytes)
{
    const ara::core::Vector<uint8_t> expect_stream{
        0xFF, 0xFF, 0x81, 0x00, // Message ID (Service ID/Method ID)
        0x00, 0x00, 0x00, 0x33, // Length
        0x00, 0x00, 0x00, 0x01, // Request ID (Client ID/Session ID)
        0x01, 0x01, 0x02, 0x00, // Protocol version, Interface version, Message Type, Return Code
        0xC0, 0x00, 0x00, 0x00, // Flags, Reserved
        0x00, 0x00, 0x00, 0x10, // Length of Entries
        0x00, 0x01, 0x02, 0x03, // Entries Array start
        0x04, 0x05, 0x06, 0x07, // Entries Array
        0x08, 0x09, 0x0A, 0x0B, // Entries Array
        0x0C, 0x0D, 0x0E, 0x0F, // Entries Array end
        0x00, 0x00, 0x00, 0x0F, // Length of Options
        0x00, 0x01, 0x02, 0x03, // Options Array start
        0x04, 0x05, 0x06, 0x07, // Options Array
        0x08, 0x09, 0x0A, 0x0B  // Options Array end
    };

    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();

    message->set_service_id(SD_SERVICE_ID);
    message->set_event_id(SD_METHOD_ID);
    message->set_client_id(0x0000U);
    message->set_session_id(1U);
    message->set_protocol_version(SD_PROTOCOL_VERSION);
    message->set_interface_version(SD_INTERFACE_VERSION);
    message->set_message_type(e_message_type::NOTIFICATION);
    message->set_return_code(e_return_code::E_OK);

    entry_ptr_t entry1 = std::make_shared<service_entry_impl>();

    message->insert(entry1);

    option_ptr_t option1 = std::make_shared<ip_option_impl>();

    option1->set_length(12);

    message->insert(option1);

    message->serialize_message();
    auto actual_stream = message->get_message(); 

    for (size_t index = 0; index < expect_stream.size(); index++)
    {
        EXPECT_EQ(expect_stream[index], actual_stream[index]);
    }
}

///
/// @brief Tests that values of two entries can be compared and both has the same values
///
/// Expected:
/// - compare returns true
TEST_F(MessageSDImplTest, CompareSuccess)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data_find_service                = 0;
    uint8_t data_subs_event_grp              = 6;
    int size                                 = 16;

    auto service_entry_ptr1 = std::make_shared<service_entry_impl>(&data_find_service, size);
    auto service_entry_ptr2 = std::make_shared<service_entry_impl>(&data_find_service, size);

    EXPECT_TRUE(message->compare(service_entry_ptr1, service_entry_ptr2));

    auto eventgroup_entry_ptr1 = std::make_shared<eventgroup_entry_impl>(&data_subs_event_grp, size);
    auto eventgroup_entry_ptr2 = std::make_shared<eventgroup_entry_impl>(&data_subs_event_grp, size);

    EXPECT_TRUE(message->compare(eventgroup_entry_ptr1, eventgroup_entry_ptr2));
}

///
/// @brief Tests that values of two entries can be compared and both does not have the same values
///
/// Expected:
/// - compare returns false
TEST_F(MessageSDImplTest, CompareFail)
{
    std::shared_ptr<message_sd_impl> message = std::make_shared<message_sd_impl>();
    uint8_t data_find_service                = 0;
    uint8_t data_subs_event_grp              = 6;
    int size                                 = 16;

    auto service_entry_ptr1 = std::make_shared<service_entry_impl>(&data_find_service, size);
    auto service_entry_ptr2 = std::make_shared<service_entry_impl>(&data_find_service, size);
    service_entry_ptr2->set_minor_version(1);

    EXPECT_FALSE(message->compare(service_entry_ptr1, service_entry_ptr2));

    auto eventgroup_entry_ptr1 = std::make_shared<eventgroup_entry_impl>(&data_subs_event_grp, size);
    auto eventgroup_entry_ptr2 = std::make_shared<eventgroup_entry_impl>(&data_subs_event_grp, size);
    eventgroup_entry_ptr2->set_eventgroup_id(1);

    EXPECT_FALSE(message->compare(eventgroup_entry_ptr1, eventgroup_entry_ptr2));
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
