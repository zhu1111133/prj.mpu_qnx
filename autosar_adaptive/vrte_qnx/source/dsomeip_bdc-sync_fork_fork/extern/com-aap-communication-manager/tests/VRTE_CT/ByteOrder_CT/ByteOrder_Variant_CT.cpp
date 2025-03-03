//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      ByteOrder_Variant_CT.cpp
/// @brief     This component test case is to verify byte order variant.
//=============================================================================

#include "com/testing/ct/byteorder/iappctbyteorderbytebigendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderbytelittleendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderbyteopaque_serializer.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::byteorder;

/// @brief Byte Order Variant Component Test
///
/// @page CT_ByteOrderVariant
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_Variant_CT
///     :id: TS_CT_ByteOrder_Variant
///     :status: accepted
///     :tests: SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the serializer and deserializer component.
///         The test uses the serializing and deserializing methods for variant in cases of 4 bytes length field with
///         little endian, big endian and opaque.
///
///     **Test Design**
///
///         Test that the process of byte order is working correctly.
///
///     .. doxygenpage:: CT_ByteOrderVariant_TestCases
///        :project: VRTE
///
/// @endverbatim
///@}
class ByteOrder_Variant_CT : public ::testing::Test
{
public:
    ByteOrder_Variant_CT()
    {
    }
    iappctbyteorderbytelittleendian_SD::Serializer_ByteorderVariant EventSerializerbyteLittle;
    iappctbyteorderbytebigendian_SD::Serializer_ByteorderVariant EventSerializerbyteBig;
    iappctbyteorderbyteopaque_SD::Serializer_ByteorderVariant EventSerializerbyteOpaque;

    iappctbyteorderbytelittleendian_SD::Deserializer_ByteorderVariant EventDeserializerbyteLittle;
    iappctbyteorderbytebigendian_SD::Deserializer_ByteorderVariant EventDeserializerbyteBig;
    iappctbyteorderbyteopaque_SD::Deserializer_ByteorderVariant EventDeserializerbyteOpaque;
};

/// @page CT_ByteOrderVariant_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =================================================================
///     1     Call serializer of Variant in case of 4byte Length Field and Big Endian**.                            Serialized Length Field and payload in uint8 buffer.
///
///     2     Call serializer of Variant in case of 4byte Length Field and Little Endian**.                         Serialized Length Field and payload in uint8 buffer.
///
///     3     Call serializer of Variant in case of 4byte Length Field and Opaque**.                                Serialized Length Field and payload in uint8 buffer.
/// ========= ================================================================================================== =================================================================
///
/// @endverbatim
/// @}
namespace serialize 
{
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Serialize_byteBig_Variant)
{
    DataVariant input_data1                 = static_cast<uint8_t>(0x01);
    DataVariant input_data2                 = static_cast<uint32_t>(0x12345678);
    ara::core::Vector<uint8_t> expect_data1 = {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01};
    ara::core::Vector<uint8_t> expect_data2 = {0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x02, 0x12, 0x34, 0x56, 0x78};
    uint8_t buffer1[128]                    = {0};
    uint8_t buffer2[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializerbyteBig.serialize(buffer1, sizeof(buffer1), &input_data1), true);
    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 9; i++)
    {
        EXPECT_EQ(buffer1[i], expect_data1[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer1[i], 0);
    }

    // Serialize
    EXPECT_EQ(EventSerializerbyteBig.serialize(buffer2, sizeof(buffer2), &input_data2), true);
    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 12; i++)
    {
        EXPECT_EQ(buffer2[i], expect_data2[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 12; i < 128; i++)
    {
        EXPECT_EQ(buffer2[i], 0);
    }
}

TEST_F(ByteOrder_Variant_CT, ByteOrder_Structs_Serialize_byteLittle_Variant)
{
    DataVariant input_data1 = static_cast<uint8_t>(0x01);
    DataVariant input_data2 = static_cast<uint32_t>(0x12345678);

    ara::core::Vector<uint8_t> expect_data1 = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01};
    ara::core::Vector<uint8_t> expect_data2 = {0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x78, 0x56, 0x34, 0X12};
    uint8_t buffer1[128]                    = {0};
    uint8_t buffer2[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializerbyteLittle.serialize(buffer1, sizeof(buffer1), &input_data1), true);

    for (uint32_t i = 0; i < 9; i++)
    {
        EXPECT_EQ(buffer1[i], expect_data1[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer1[i], 0);
    }

    // Serialize
    EXPECT_EQ(EventSerializerbyteLittle.serialize(buffer2, sizeof(buffer2), &input_data2), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 11; i++)
    {
        EXPECT_EQ(buffer2[i], expect_data2[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 12; i < 128; i++)
    {
        EXPECT_EQ(buffer2[i], 0);
    }
}

TEST_F(ByteOrder_Variant_CT, ByteOrder_Structs_Serialize_byteOpaque_Variant)
{
    DataVariant input_data1                 = static_cast<uint8_t>(0x01);
    DataVariant input_data2                 = static_cast<uint32_t>(0x12345678);
    ara::core::Vector<uint8_t> expect_data1 = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01};
    ara::core::Vector<uint8_t> expect_data2 = {0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x78, 0x56, 0x34, 0X12};
    uint8_t buffer1[128]                    = {0};
    uint8_t buffer2[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializerbyteOpaque.serialize(buffer1, sizeof(buffer1), &input_data1), true);

    for (uint32_t i = 0; i < 9; i++)
    {
        EXPECT_EQ(buffer1[i], expect_data1[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer1[i], 0);
    }

    // Serialize
    EXPECT_EQ(EventSerializerbyteOpaque.serialize(buffer2, sizeof(buffer2), &input_data2), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 12; i++)
    {
        EXPECT_EQ(buffer2[i], expect_data2[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 12; i < 128; i++)
    {
        EXPECT_EQ(buffer2[i], 0);
    }
}
} // namespace serialize

/// @page CT_ByteOrderVariant_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =======================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =======================================================
///     1     Call deserializer of Variant in case of 4byte Length Field and Big Endian**.                         Deserialized Length Field and payload in uint8 buffer.
///
///     2     Call deserializer of Variant in case of 4byte Length Field and Little Endian**.                      Deserialized Length Field and payload in uint8 buffer.
///
///     3     Call deserializer of Variant in case of 4byte Length Field and Opaque**.                             Deserialized Length Field and payload in uint8 buffer.
/// ========= ================================================================================================== =======================================================
///
/// @endverbatim
/// @}
namespace deserialize
{
TEST_F(ByteOrder_Variant_CT, ByteOrder_Structs_Deserialize_Big_Variant)
{
    DataVariant output_data1{};
    DataVariant output_data2{};
    uint8_t buffer1[9]  = {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01};
    uint8_t buffer2[12] = {0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x02, 0x12, 0x34, 0x56, 0x78};

    uint8_t expectedDataUint8   = 0x01;
    uint32_t expectedDataUint32 = 0x12345678;

    uint32_t output_size1 = 0;
    uint32_t expect_size1 = 9;

    uint32_t output_size2 = 0;
    uint32_t expect_size2 = 12;

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteBig.deserialize(buffer1, sizeof(buffer1), &output_data1, output_size1), true);

    EXPECT_EQ(*output_data1.get<uint8_t>(), expectedDataUint8);

    EXPECT_EQ(output_size1, expect_size1);

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteBig.deserialize(buffer2, sizeof(buffer2), &output_data2, output_size2), true);

    EXPECT_EQ(*output_data2.get<uint32_t>(), expectedDataUint32);

    EXPECT_EQ(output_size2, expect_size2);
}

TEST_F(ByteOrder_Variant_CT, ByteOrder_Structs_Deserialize_byteLittle_Variant)
{
    DataVariant output_data1{};
    DataVariant output_data2{};
    uint8_t buffer1[9]  = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01};
    uint8_t buffer2[12] = {0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x78, 0x56, 0x34, 0X12};

    uint8_t expectedDataUint8   = 0x01;
    uint32_t expectedDataUint32 = 0x12345678;

    uint32_t output_size1 = 0;
    uint32_t expect_size1 = 9;

    uint32_t output_size2 = 0;
    uint32_t expect_size2 = 12;

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteLittle.deserialize(buffer1, sizeof(buffer1), &output_data1, output_size1), true);

    EXPECT_EQ(*output_data1.get<uint8_t>(), expectedDataUint8);

    EXPECT_EQ(output_size1, expect_size1);

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteLittle.deserialize(buffer2, sizeof(buffer2), &output_data2, output_size2), true);

    EXPECT_EQ(*output_data2.get<uint32_t>(), expectedDataUint32);

    EXPECT_EQ(output_size2, expect_size2);
}

TEST_F(ByteOrder_Variant_CT, ByteOrder_Structs_Deserialize_byteOpaque_Variant)
{
    DataVariant output_data1{};
    DataVariant output_data2{};
    uint8_t buffer1[9]  = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01};
    uint8_t buffer2[12] = {0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x78, 0x56, 0x34, 0X12};

    uint8_t expectedDataUint8   = 0x01;
    uint32_t expectedDataUint32 = 0x12345678;

    uint32_t output_size1 = 0;
    uint32_t expect_size1 = 9;

    uint32_t output_size2 = 0;
    uint32_t expect_size2 = 12;

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteOpaque.deserialize(buffer1, sizeof(buffer1), &output_data1, output_size1), true);

    EXPECT_EQ(*output_data1.get<uint8_t>(), expectedDataUint8);

    EXPECT_EQ(output_size1, expect_size1);

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteOpaque.deserialize(buffer2, sizeof(buffer2), &output_data2, output_size2), true);

    EXPECT_EQ(*output_data2.get<uint32_t>(), expectedDataUint32);

    EXPECT_EQ(output_size2, expect_size2);
}

} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
