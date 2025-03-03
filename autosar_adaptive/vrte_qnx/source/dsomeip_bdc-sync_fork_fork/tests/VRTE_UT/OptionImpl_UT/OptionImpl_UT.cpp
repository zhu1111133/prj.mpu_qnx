#include "gtest/gtest.h"
#include "option_impl.h"
#include "ip_option_impl.h"
#include "enumeration_types.h"

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class OptionImplTest : public ::testing::Test
{
protected:
    std::shared_ptr<option_impl> option_ptr;
    virtual void SetUp() override
    {
        option_ptr = std::make_shared<ip_option_impl>();
    }

    virtual void TearDown() override
    {
        option_ptr.reset();
    }
};

///
/// @brief Test getter and setter functions for class member m_length.
///
/// Expected:
/// - get_length() returns expected_length(1125)
TEST_F(OptionImplTest, GetLengthSet)
{
    const uint16_t expected_length = 1125;
    const uint16_t default_length = 0;

    EXPECT_EQ(default_length, option_ptr->get_length());

    option_ptr->set_length(expected_length);

    EXPECT_EQ(expected_length, option_ptr->get_length());
}

///
/// @brief Test getter and setter functions for class member m_type.
///
/// Expected:
/// - get_type() returns expected_type(IPV4_ENDPOINT)
TEST_F(OptionImplTest, GetTypeSet)
{
    const option_type expected_type = option_type::IPv4_ENDPOINT;
    const option_type default_type = option_type::UNKNOWN;

    EXPECT_EQ(default_type, option_ptr->get_type());

    option_ptr->set_type(expected_type);

    EXPECT_EQ(expected_type, option_ptr->get_type());
}

///
/// @brief Test getter and setter functions for class member m_enabled.
///
/// Expected:
/// - get_discardable_flag() returns expected_bool(true)
TEST_F(OptionImplTest, GetDiscardableFlagSet)
{
    const bool expected_bool = true;
    const bool default_bool = false;

    EXPECT_EQ(default_bool, option_ptr->get_discardable_flag());

    option_ptr->set_discardable_flag(expected_bool);

    EXPECT_EQ(expected_bool, option_ptr->get_discardable_flag());
}

/// @brief Test if vector fields are set
///
/// Expected:
/// - vector_set_option_common_fields() returns expected_result(true) 
/// - fields are correctly set
TEST_F(OptionImplTest, VectorSetOptionCommonFieldsComplete)
{
    vector_converter_impl option_byte_vector;
    const bool discardable_flag = true, expected_result = true;
    const option_type type = option_type::IPv4_ENDPOINT;
    const uint16_t length = 0x1125;
    const uint8_t length_partA = static_cast<uint8_t>(length >> 8);
    const uint8_t length_partB = static_cast<uint8_t>(length);
    const uint8_t converted_expected_type = static_cast<uint8_t>(type); 

    ara::core::Vector<uint8_t> expected_stream = {
        length_partA, // first byte of length
        length_partB, // 2nd byte of length
        converted_expected_type, // Option type
        static_cast<uint8_t>(discardable_flag << 7) // discardable flag converted to uint8_t
    };

    option_ptr->set_length(length);
    option_ptr->set_type(type);
    option_ptr->set_discardable_flag(discardable_flag);

    EXPECT_EQ(expected_result, option_ptr->vector_set_option_common_fields(option_byte_vector));
    EXPECT_EQ(expected_stream, option_byte_vector.base_vector_);
}

/// @brief Test vector_set_option_common_fields() if not all common fields are not set
///
/// Expected:
/// - vector_set_option_common_fields() will return expected_result(true)
/// - fields are correctly set
TEST_F(OptionImplTest, VectorSetOptionCommonFieldsIncomplete)
{
    vector_converter_impl option_byte_vector;
    const bool discardable_flag = true, expected_result = true;
    const uint16_t length = 0x1125;
    const uint8_t length_partA = static_cast<uint8_t>(length >> 8);
    const uint8_t length_partB = static_cast<uint8_t>(length);
    const uint8_t converted_default_type = static_cast<uint8_t>(option_type::UNKNOWN); 

    ara::core::Vector<uint8_t> expected_stream = {
        length_partA, // first byte of length
        length_partB, // 2nd byte of length
        converted_default_type, // Option type
        static_cast<uint8_t>(discardable_flag << 7) // discardable flag converted to uint8_t
    };

    option_ptr->set_length(length);
    option_ptr->set_discardable_flag(discardable_flag);

    EXPECT_EQ(expected_result, option_ptr->vector_set_option_common_fields(option_byte_vector));
    EXPECT_EQ(expected_stream, option_byte_vector.base_vector_);
}

/// @brief Test if vector fields are assigned correctly
///
/// Expected:
/// - get_type() returns IPv4_ENDPOINT
/// - get_length() returns 0x1125
/// - get_discardable_flag() returns true
TEST_F(OptionImplTest, VectorGetOptionCommonFields)
{
    vector_converter_impl option_byte_vector;
    const bool default_discardable_flag = false, expected_discardable_flag = true;
    const option_type default_type = option_type::UNKNOWN, expected_type = option_type::IPv4_ENDPOINT;
    const uint16_t default_length = 0, expected_length = 0x1125;
    const uint8_t length_partA = static_cast<uint8_t>(expected_length >> 8);
    const uint8_t length_partB = static_cast<uint8_t>(expected_length);
    const uint8_t converted_discardable_flag = static_cast<uint8_t>(expected_discardable_flag << 7);
    const uint8_t converted_type = static_cast<uint8_t>(expected_type);

    ara::core::Vector<uint8_t> input_stream = {
        length_partA, // first byte of length
        length_partB, // 2nd byte of length
        converted_type, // Option type
        converted_discardable_flag // discardable flag converted to uint8_t
    };

    EXPECT_EQ(default_length, option_ptr->get_length());
    EXPECT_EQ(default_type, option_ptr->get_type());
    EXPECT_EQ(default_discardable_flag, option_ptr->get_discardable_flag());

    for(int index = 0; index < static_cast<int>(input_stream.size()); index++){
        option_byte_vector.base_vector_.emplace_back(input_stream[index]);
    }

    option_ptr->vector_get_option_common_fields(option_byte_vector);

    EXPECT_EQ(expected_length, option_ptr->get_length());
    EXPECT_EQ(expected_type, option_ptr->get_type());
    EXPECT_EQ(expected_discardable_flag, option_ptr->get_discardable_flag());
}

/// @brief Test if vector fields is assigned correctly
///
/// Expected:
/// - get_type() returns IPv4_ENDPOINT
/// - get_length() returns 0x1125
/// - get_discardable_flag() returns false
TEST_F(OptionImplTest, VectorGetOptionCommonFieldsNotDiscardable)
{
    vector_converter_impl option_byte_vector;
    const bool default_discardable_flag = false, expected_discardable_flag = false;
    const option_type default_type = option_type::UNKNOWN, expected_type = option_type::IPv4_ENDPOINT;
    const uint16_t default_length = 0, expected_length = 0x1125;
    const uint8_t length_partA = static_cast<uint8_t>(expected_length >> 8);
    const uint8_t length_partB = static_cast<uint8_t>(expected_length);
    const uint8_t converted_discardable_flag = static_cast<uint8_t>(expected_discardable_flag << 7);
    const uint8_t converted_type = static_cast<uint8_t>(expected_type);

    ara::core::Vector<uint8_t> input_stream = {
        length_partA, // first byte of length
        length_partB, // 2nd byte of length
        converted_type, // Option type
        converted_discardable_flag // discardable flag converted to uint8_t
    };

    EXPECT_EQ(default_length, option_ptr->get_length());
    EXPECT_EQ(default_type, option_ptr->get_type());
    EXPECT_EQ(default_discardable_flag, option_ptr->get_discardable_flag());

    for(int index = 0; index < static_cast<int>(input_stream.size()); index++){
        option_byte_vector.base_vector_.emplace_back(input_stream[index]);
    }

    option_ptr->vector_get_option_common_fields(option_byte_vector);

    EXPECT_EQ(expected_length, option_ptr->get_length());
    EXPECT_EQ(expected_type, option_ptr->get_type());
    EXPECT_EQ(expected_discardable_flag, option_ptr->get_discardable_flag());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
