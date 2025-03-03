/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "DeserializerRefPack.hpp"
#undef private

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <tuple>

using namespace ::testing;
using namespace com::serializer;

class Mock_IDeserializer : public com::serializer::IDeserializer
{
public:
    MOCK_METHOD4(deserialize, bool(const uint8_t*, uint32_t, void*, uint32_t*));
};

namespace com
{
namespace testing
{
/**
 * @test Check that DeserializerRefPack works correctly.
 */
TEST(DeserializerPack_UT, Construction)
{
    std::tuple<Mock_IDeserializer, Mock_IDeserializer, Mock_IDeserializer> deserializers;

    DeserializerRefPack<3> desPack{deserializers};

    ASSERT_EQ(desPack.deserializers_[0], &std::get<0>(deserializers));
}
} // namespace testing
} // namespace com
