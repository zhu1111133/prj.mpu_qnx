/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "DeserializerRefPack.hpp"
#undef private

#include "ara/core/string.h"
#include "ara/core/vector.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <tuple>

using namespace ::testing;
using namespace com::serializer;

class Mock_IDeserializer : public com::serializer::IDeserializer
{
public:
    MOCK_METHOD4(deserialize, bool(const uint8_t*, uint32_t, void*, uint32_t&));
};

namespace com
{
namespace testing
{
/// @defgroup UT_DeserializerRefPack_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DeserializerRefPack_UT
///     :id: TS_DeserializerRefPackUT
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Test that DeserializerRefPack works correctly.
///
///     **Test Design**
///
///         Construct a DeserializerRefPack from mocked IDeserializers and check the referenced deserializers.
///
///         .. doxygengroup:: DeserializerRefPack_UT_Test_Cases
///             :project: VRTE
/// @endverbatim

/// @addtogroup DeserializerRefPack_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that DeserializerRefPack works correctly**
///
/// **Test Steps**
///  1. Create a tuple with mocked IDeserializers.
///  2. Create a DeserializerRefPack from the tuple.
///
/// **Expected Result**
///  1. The referenced deserializer from the DeserializerRefPack is equal to the corresponding one from the tuple.
///
/// @endverbatim
TEST(DeserializerPack_UT, Construction)
{
    std::tuple<Mock_IDeserializer, Mock_IDeserializer, Mock_IDeserializer> deserializers;

    DeserializerRefPack<3> desPack{deserializers};

    ASSERT_EQ(desPack.deserializers_[0], &std::get<0>(deserializers));
}

/// @addtogroup DeserializerRefPack_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that DeserializerRefPack containing two uint8_t deserializers success**
///
/// **Test Steps**
///  1. Create a tuple with two mocked IDeserializers.
///  2. Create a DeserializerRefPack from the tuple.
///  3. Call deserializer for buffer with 2 uint8_t elements and check it success.
///
/// **Expected Result**
///  1. Deserialize is success for two uint8_t and true is returned.
///
/// @endverbatim
TEST(DeserializerRefPack_UT, DeserializeOK)
{
    std::tuple<Mock_IDeserializer, Mock_IDeserializer> deserializers;
    uint8_t buffer[2];
    uint32_t length = 2;
    std::tuple<uint8_t, uint8_t> tuple;

    buffer[0] = {0xAB};
    buffer[1] = {0xCD};

    DeserializerRefPack<2> desPack{deserializers};
    EXPECT_CALL(std::get<0>(deserializers), deserialize).WillOnce(Return(true));
    EXPECT_CALL(std::get<1>(deserializers), deserialize).WillOnce(Return(true));

    ASSERT_TRUE(desPack.deserialize<uint8_t>(&buffer[0], length, tuple));
}

/// @addtogroup DeserializerRefPack_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that DeserializerRefPack containing a string deserializers fail**
///
/// **Test Steps**
///  1. Create a tuple with a mocked IDeserializers.
///  2. Create a DeserializerRefPack from the tuple.
///  3. Call deserializer for buffer with unterminated string with length field and check it fails.
///
/// **Expected Result**
///  1. Deserialize is failed for unterminated string and false is returned.
///
/// @endverbatim
TEST(DeserializerRefPack_UT, DeserializeNG)
{
    std::tuple<Mock_IDeserializer> deserializers;
    std::tuple<ara::core::String> tuple;
    ara::core::Vector<uint8_t> buffer = {
        0x00,
        0x00,
        0x00,
        0x0A, // First four are the length field
        239U,
        187U,
        191U, // String BOM
        'A',  // Actual string
        'A',
        'A',
        'A',
        'A',
        'A',
        'A', // Missing null terminator
    };
    uint32_t length = 14;

    DeserializerRefPack<1> desPack{deserializers};
    EXPECT_CALL(std::get<0>(deserializers), deserialize).WillOnce(Return(false));
    ASSERT_FALSE(desPack.deserialize<ara::core::String>(&buffer[0], length, tuple));
}

} // namespace testing
} // namespace com
