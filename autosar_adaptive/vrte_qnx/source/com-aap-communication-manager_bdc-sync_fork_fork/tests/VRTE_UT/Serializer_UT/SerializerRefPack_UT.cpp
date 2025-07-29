//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#define private public
#include "SerializerRefPack.hpp"
#undef private

// Regular includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

// Mocks
template<typename Type>
class MockSerializer : public com::serializer::ISerializer
{
public:
    MOCK_METHOD(uint32_t, computeSerializedSize, (const void* objectp));
    MOCK_METHOD(bool, serialize, (uint8_t * targetbuffer, uint32_t maxsize, const void* objectp));
};

using namespace ::testing;

namespace com
{
namespace testing
{
/// @defgroup UT_SerializerRefPack_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SerializerRefPack_UT
///     :id: TS_SerializerRefPackUT
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SerializerRefPack.
///
///     **Test Design**
///
///         Construct a new SerializerRefPack instance, call its methods, and check the results.
///
///     .. doxygengroup:: SerializerRefPack_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class SerializerRefPack_UT : public ::testing::Test
{
public:
    std::tuple<char, int32_t> t{1, 2};
    uint8_t pack[sizeof(char) + sizeof(int32_t)];
    std::tuple<MockSerializer<char>, MockSerializer<int32_t>> serializers;
    com::serializer::SerializerRefPack<2> serializerRefPack{serializers};
};

/// @addtogroup SerializerRefPack_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The constructor with serializers.**
///
/// **Test Steps**
///  1. Call constructor with serializers.
///  2. Check the values of each field of the object created.
///
/// **Expected Result**
///  1. The size of serializers_ is the same as the size of serializers.
///  2. The address of each serializer is stored in serializers_ in turn.
///
/// @endverbatim
TEST_F(SerializerRefPack_UT, Constructor)
{
    ASSERT_EQ(serializerRefPack.serializers_.size(), std::tuple_size<decltype(serializers)>::value);
    EXPECT_EQ(serializerRefPack.serializers_[0], &std::get<0>(serializers));
    EXPECT_EQ(serializerRefPack.serializers_[1], &std::get<1>(serializers));
}

/// @addtogroup SerializerRefPack_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: method computeSerializedSize.**
///
/// **Test Steps**
///  1. Call computeSerializedSize.
///  2. Check the result.
///
/// **Expected Result**
///  1. The method computeSerializedSize of each serializer is called.
///  2. The result of serializerRefPack.computeSerializedSize is correct.
///
/// @endverbatim
TEST_F(SerializerRefPack_UT, computeSerializedSize)
{
    EXPECT_CALL(std::get<0>(serializers), computeSerializedSize).WillOnce(Return(sizeof(char)));
    EXPECT_CALL(std::get<1>(serializers), computeSerializedSize).WillOnce(Return(sizeof(int32_t)));
    EXPECT_EQ(serializerRefPack.computeSerializedSize(t), sizeof(pack));
}

/// @addtogroup SerializerRefPack_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: method serialize.**
///
/// **Test Steps**
///  1. Call the serialize method to serialize data.
///  2. Check the result.
///
/// **Expected Result**
///  1. If serialization was successful, each serializer's methods serialize and computeSerializedSize
///     are called and the packed data is correct and returns true.
///  2. If an error occurs, the serialization returns at that point and returns false.
///
/// @endverbatim
TEST_F(SerializerRefPack_UT, serialize)
{
    // success
    EXPECT_CALL(std::get<0>(serializers), serialize).WillOnce([&](uint8_t* targetbuffer, uint32_t, const void* objectp) {
        *targetbuffer = *static_cast<const uint8_t*>(objectp);
        return true;
    });
    EXPECT_CALL(std::get<0>(serializers), computeSerializedSize).WillOnce(Return(sizeof(char)));
    EXPECT_CALL(std::get<1>(serializers), serialize).WillOnce([&](uint8_t* targetbuffer, uint32_t, const void* objectp) {
        *static_cast<int32_t*>(static_cast<void*>(targetbuffer)) = *static_cast<const int32_t*>(objectp);
        return true;
    });
    EXPECT_CALL(std::get<1>(serializers), computeSerializedSize).WillOnce(Return(sizeof(int32_t)));
    EXPECT_TRUE(serializerRefPack.serialize(pack, sizeof(pack), t));
    EXPECT_EQ(pack[0], std::get<0>(t));
    EXPECT_EQ(*static_cast<int32_t*>(static_cast<void*>(&pack[1])), std::get<1>(t));

    // failed
    EXPECT_CALL(std::get<0>(serializers), serialize).WillOnce([&](uint8_t* targetbuffer, uint32_t, const void* objectp) {
        *targetbuffer = *static_cast<const uint8_t*>(objectp);
        return true;
    });
    EXPECT_CALL(std::get<0>(serializers), computeSerializedSize).WillOnce(Return(sizeof(char)));
    EXPECT_CALL(std::get<1>(serializers), serialize).WillOnce([&](uint8_t* targetbuffer, uint32_t, const void* objectp) {
        *static_cast<int32_t*>(static_cast<void*>(targetbuffer)) = *static_cast<const int32_t*>(objectp);
        return false;
    });
    EXPECT_CALL(std::get<1>(serializers), computeSerializedSize).Times(0);
    EXPECT_FALSE(serializerRefPack.serialize(pack, sizeof(pack), t));
}

} // namespace testing
} // namespace com
