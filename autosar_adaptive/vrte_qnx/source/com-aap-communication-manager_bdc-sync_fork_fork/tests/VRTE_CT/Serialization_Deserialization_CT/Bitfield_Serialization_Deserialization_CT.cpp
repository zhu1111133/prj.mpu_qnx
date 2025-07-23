//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file      Bitfield_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for Bitfields.
//==============================================================================

#include "gtest/gtest.h"

#define UNIT_TESTING 1
#include "com/testing/ct/ser_der/iappct_serializer.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::ser_der::iappct_SD;

/*********************************************************************/
/** IMPORTANT: THIS TEST IS NOT BUILD AS BITFIELDS ARE NOT SUPPORTED.*/
/*********************************************************************/

/// @defgroup CT_Bitfield_Serialization_Deserialization_tests Bitfield serialization/deserialization tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Bitfield_Serialization_Deserialization_CT
///     :id: TS_CT_Bitfield_Serialization_Deserialization
///     :status: accepted
///     :tests: PRS_SOMEIP_00300__COM, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of serialization/deserialization of bitfield is working correctly.
///
///         .. doxygengroup:: CT_Bitfield_Serialization_Deserialization_Test_Cases
///             :project: VRTE
/// @endverbatim
class Bitfield_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Bitfield_Serialization_Deserialization_CT()
    {
    }

public:
    // opaque serializer config.
    Serializer_bitfieldDataCT serializer_;
    Deserializer_bitfieldDataCT deserializer_;
};

TEST_F(Bitfield_Serialization_Deserialization_CT, ComputeSerializedSize)
{
    bitfieldData testData;
    EXPECT_EQ(serializer_.computeSerializedSize(&testData), 2);
}

/// @addtogroup CT_Bitfield_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of Bit-field data**
///
/// **Test Steps**
///
///     #. Call serialize function with Bit-field data with a buffer size to small to serialize.
///
/// **Expected Result:**
///
///     #. false is returned.
///
/// @endverbatim
TEST_F(Bitfield_Serialization_Deserialization_CT, SerializeTargetBufferTooSmall)
{
    uint8_t buffer[1];
    bitfieldData testData{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    EXPECT_FALSE(serializer_.serialize(buffer, 1, &testData));
}

/// @addtogroup CT_Bitfield_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of Bit-field data**
///
/// **Test Steps**
///
///     #. Call serialize function with Bit-field data
///     #. Check the buffer data after the serialization
///
/// **Expected Result:**
///
///     #. Serialize function is success
///     #. The buffer data after the serialization is correct
///
/// @endverbatim
TEST_F(Bitfield_Serialization_Deserialization_CT, SerializeTargetBufferOK)
{
    // Requirement PRS_SOMEIP_00300__COM requires that a Bitfield is serialized to uint8_t, uint16_t,... depending on
    // the width of the bitfield. Thus for this bitfield uint16_t is expected.
    bitfieldData testData{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    uint8_t buffer[serializer_.computeSerializedSize(&testData)];

    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Check bitwise
    uint8_t result = buffer[0] & 0b00000001;
    EXPECT_TRUE(result == 0x01);
    // XOR mask
    EXPECT_TRUE((buffer[0] ^ 0xFE) == 0xFF);
    EXPECT_TRUE((buffer[1] & 0xFF) == 0x00);

    // Mem check
    uint16_t* mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000000'00000001);

    testData = {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Check bitwise
    result = (buffer[0] & 0b00000010) >> 1;
    EXPECT_TRUE(result == 0x01);
    // Mem check
    mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000000'00000010);

    testData = {0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0};
    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Check bitwise
    result = (buffer[0] & 0b00000100) >> 2;
    EXPECT_TRUE(result == 0x01);
    // Mem check
    mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000000'00000100);

    testData = {1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0};
    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Check bitwise
    result = buffer[0] & 0b00000001;
    EXPECT_TRUE(result == 0x01);
    result = (buffer[0] & 0b00000010) >> 1;
    EXPECT_TRUE(result == 0x01);
    result = (buffer[0] & 0b00000100) >> 2;
    EXPECT_TRUE(result == 0x01);
    // Mem check
    mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000000'00000111);

    testData = {0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0};
    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Check bitwise
    result = (buffer[0] & 0b10000000) >> 7;
    EXPECT_TRUE(result == 0x01);
    result = (buffer[1] & 0b00000010) >> 1;
    EXPECT_TRUE(result == 0x01);
    // XOR mask
    EXPECT_TRUE((buffer[0] ^ 0x7F) == 0xFF);
    EXPECT_TRUE((buffer[1] ^ 0xFD) == 0xFF);
    // Mem check
    mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000010'10000000);
}

/// @addtogroup CT_Bitfield_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of Bit-field data all zero**
///
/// **Test Steps**
///
///     #. Call serialize function with Bit-field data
///     #. Check the buffer data after the serialization
///
/// **Expected Result:**
///
///     #. Serialize function is success
///     #. The buffer data after the serialization is correct
///
/// @endverbatim
TEST_F(Bitfield_Serialization_Deserialization_CT, SerializeTargetBufferAllZeros)
{
    bitfieldData testData = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    uint8_t buffer[serializer_.computeSerializedSize(&testData)];

    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Mem check
    uint16_t* mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000000'00000000);
}

/// @addtogroup CT_Bitfield_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of Bit-field data all one**
///
/// **Test Steps**
///
///     #. Call serialize function with Bit-field data
///     #. Check the buffer data after the serialization
///
/// **Expected Result:**
///
///     #. Serialize function is success
///     #. The buffer data after the serialization is correct
///
/// @endverbatim
TEST_F(Bitfield_Serialization_Deserialization_CT, SerializeTargetBufferAllOnes)
{
    bitfieldData testData = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    uint8_t buffer[serializer_.computeSerializedSize(&testData)];

    EXPECT_TRUE(serializer_.serialize(buffer, serializer_.computeSerializedSize(&testData), &testData));
    // Mem check
    uint16_t* mem = static_cast<uint16_t*>(static_cast<void*>(buffer));
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000111'11111111);
}

/// @addtogroup CT_Bitfield_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Deserialization of Bit-field data**
///
/// **Test Steps**
///
///     #. Call deserialize function with Bit-field data
///     #. Check the buffer data after the serialization
///
/// **Expected Result:**
///
///     #. Deserialized function returns success
///     #. The buffer data after the serialization is correct
///
/// @endverbatim
TEST_F(Bitfield_Serialization_Deserialization_CT, DeserializeBitfield)
{
    bitfieldData deserializedData = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    uint8_t buffer[2]             = {0b00111011, 0b00000100};
    uint32_t readBytes            = 0;

    EXPECT_TRUE(deserializer_.deserialize(buffer, sizeof(buffer), &deserializedData, &readBytes));
    // Mem check
    uint16_t* mem = static_cast<uint16_t*>(static_cast<void*>(&deserializedData));
    // this test might break on other target architectures than our qemu images.
    EXPECT_TRUE((*mem & 0b00000111'11111111) == 0b00000100'00111011);

    ASSERT_EQ(readBytes, 2);
}

} // namespace testing
} // namespace templates
} // namespace com
