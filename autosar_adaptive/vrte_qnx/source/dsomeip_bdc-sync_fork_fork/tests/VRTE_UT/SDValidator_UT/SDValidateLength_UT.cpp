#include "gtest/gtest.h"

#include "ara/core/vector.h"
#define private public
#include "sd_validator.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class SDValidateLengthTest : public ::testing::Test
{
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests that the sd buffer length validator returns true when valid
/// buffer size is inputted/checked
/// Expected:
/// - has_valid_length() will return true
///
TEST_F(SDValidateLengthTest, HasValidLengthValidBuffer)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(SOMEIP_SD_HDR_FULL_LEN, 0x1);
    buffer[IDX_LENGTH] = 0x00;
    buffer[IDX_LENGTH + 1] = 0x00;
    buffer[IDX_LENGTH + 2] = 0x00;
    buffer[IDX_LENGTH + 3] = SOMEIP_SD_HDR_LEN;

    buffer[IDX_SD_ENTRIES_LENGTH] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 1] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 2] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 3] = 0x00;

    // Perform Test
    EXPECT_TRUE(sd_validator::has_valid_length(buffer));
}

///
/// @brief Tests that the sd buffer length validator returns false when invalid
/// buffer size is inputted/checked
/// Expected:
/// - has_valid_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidLengthNotEnoughBuffer)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer{0x1, 0x2, 0x3, 0x4, 0x5};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_length(buffer));
}

///
/// @brief Tests that the sd buffer length validator returns false when
/// has_valid_message_length returns false
/// Expected:
/// - has_valid_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidLengthInvalidMessageLength)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(SOMEIP_SD_HDR_FULL_LEN, 0x1);
    buffer[IDX_LENGTH] = 0x00;
    buffer[IDX_LENGTH + 1] = 0x00;
    buffer[IDX_LENGTH + 2] = 0x00;
    buffer[IDX_LENGTH + 3] = SOMEIP_SD_HDR_LEN - 1;

    buffer[IDX_SD_ENTRIES_LENGTH] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 1] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 2] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 3] = 0x00;

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_length(buffer));
}

///
/// @brief Tests that the sd buffer length validator returns false when
/// has_valid_entries_length returns false
/// Expected:
/// - has_valid_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidLengthInvalidEntriesLength)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(SOMEIP_SD_HDR_FULL_LEN, 0x1);
    buffer[IDX_LENGTH] = 0x00;
    buffer[IDX_LENGTH + 1] = 0x00;
    buffer[IDX_LENGTH + 2] = 0x00;
    buffer[IDX_LENGTH + 3] = SOMEIP_SD_HDR_LEN;

    buffer[IDX_SD_ENTRIES_LENGTH] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 1] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 2] = 0x00;
    buffer[IDX_SD_ENTRIES_LENGTH + 3] = 0x01;

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_length(buffer));
}

///
/// @brief Tests that the message length validator returns true when message
/// length is valid
/// Expected:
/// - has_valid_message_length() will return true
///
TEST_F(SDValidateLengthTest, HasValidMessageLengthValid)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(SOMEIP_SD_HDR_FULL_LEN, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN};

    // Perform Test
    EXPECT_TRUE(sd_validator::has_valid_message_length(message_len, buffer.size()));
}

///
/// @brief Tests that the message length validator returns false when message
/// length is below minimum size
/// Expected:
/// - has_valid_message_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidMessageLengthBelowMinimumSize)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(SOMEIP_SD_HDR_FULL_LEN, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN - 1};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_message_length(message_len, buffer.size()));
}

///
/// @brief Tests that the message length validator returns false when message
/// length is above maximum size
/// Expected:
/// - has_valid_message_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidMessageLengthExceedsActualSize)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(SOMEIP_SD_HDR_FULL_LEN, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + 1};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_message_length(message_len, buffer.size()));
}

///
/// @brief Tests that the entries length validator returns true when entries
/// length is valid
/// Expected:
/// - has_valid_entries_length() will return true
///
TEST_F(SDValidateLengthTest, HasValidEntriesLengthValid)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(44, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE};
    uint32_t entries_len{SD_ENTRY_SIZE};

    // Perform Test
    EXPECT_TRUE(sd_validator::has_valid_entries_length(entries_len, message_len, buffer.size()));
}

///
/// @brief Tests that the entries length validator returns false when entries
/// length is not divisible by 16
/// Expected:
/// - has_valid_entries_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidEntriesLengthIndivisibleBy16)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(44, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE};
    uint32_t entries_len{SD_ENTRY_SIZE + 1};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_entries_length(entries_len, message_len, buffer.size()));
}

///
/// @brief Tests that the entries length validator returns false when entries
/// length exceeds the message size
/// Expected:
/// - has_valid_entries_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidEntriesLengthExceedsActualSize)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(43, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE};
    uint32_t entries_len{SD_ENTRY_SIZE};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_entries_length(entries_len, message_len, buffer.size()));
}

///
/// @brief Tests that the entries length validator returns false when entries
/// length exceeds the message length
/// Expected:
/// - has_valid_entries_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidEntriesLengthExceedsMessageLength)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(44, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE - 1};
    uint32_t entries_len{SD_ENTRY_SIZE};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_entries_length(entries_len, message_len, buffer.size()));
}

///
/// @brief Tests that the options length validator returns true when options
/// length is valid
/// Expected:
/// - has_valid_options_length() will return true
///
TEST_F(SDValidateLengthTest, HasValidOptionsLengthValid)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(44, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE};
    uint32_t options_idx{IDX_SD_ENTRIES_ARRAY + SD_ENTRY_SIZE};

    // Perform Test
    EXPECT_TRUE(sd_validator::has_valid_options_length(options_idx, message_len, buffer.size()));
}

///
/// @brief Tests that the options length validator returns false when options
/// length exceeds the message size
/// Expected:
/// - has_valid_options_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidOptionsLengthExceedsActualSize)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(44, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE};
    uint32_t options_idx{IDX_SD_ENTRIES_ARRAY + SD_ENTRY_SIZE + 1};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_options_length(options_idx, message_len, buffer.size()));
}

///
/// @brief Tests that the options length validator returns false when options
/// length exceeds the message length
/// Expected:
/// - has_valid_options_length() will return false
///
TEST_F(SDValidateLengthTest, HasValidOptionsLengthExceedsMessageLength)
{
    // Test Parameters
    ara::core::Vector<uint8_t> buffer(44, 0x1);
    uint32_t message_len{SOMEIP_SD_HDR_LEN + SD_ENTRY_SIZE - 1};
    uint32_t options_idx{IDX_SD_ENTRIES_ARRAY + SD_ENTRY_SIZE};

    // Perform Test
    EXPECT_FALSE(sd_validator::has_valid_options_length(options_idx, message_len, buffer.size()));
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara