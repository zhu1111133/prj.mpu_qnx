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
/// @file      Array_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for arrays.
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

/// @brief Array Serialization/Deserialization Component Test
///
/// @page CT_ArraySerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Array_Serialization_Deserialization_CT
///     :id: TS_CT_Array_Serialization_Deserialization
///     :status: accepted
///     :tests: SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for arrays.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different array types.
///
///     .. doxygenpage:: CT_ArraySerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Array_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Array_Serialization_Deserialization_CT()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        for (uint8_t i = 0; i < 10; i++)
            test_u8Array[i] = i;
        for (uint8_t i = 0; i < 10; i++)
            test_u32Array[i] = 0x10000 + i * 3;
        for (uint16_t i = 0; i < 256; i++)
            large_u32Array[i] = i;
        for (uint16_t i = 0; i < 256; i++)
            large_u8Array[i] = static_cast<uint8_t>(i);

        for (uint8_t i = 0; i < 10; i++)
            test_methodIn[i] = static_cast<uint8_t>(i + 1);

        for (uint8_t i = 0; i < 10; i++)
            test_arrayOfStructs[i].Data = static_cast<uint8_t>(i + 10);

        out_u8Array.fill(0);
        out_u32Array.fill(0);
        out_methodArray.fill(0);
        out_structsArray.fill({0});

        readBytes = 0;
        memset(buffer, 0, 512);
    }

    virtual void TearDown() override
    {
    }

    template<typename T, size_t N>
    void checkTargetBuffer(const uint8_t* buffer, ara::core::Array<T, N>& tstArray)
    {
        uint8_t typeSize = sizeof(T);
        // Check Array content
        for (uint32_t i = 0; i < tstArray.size(); i++)
        {
            EXPECT_EQ(*(reinterpret_cast<const T*>(&buffer[i * typeSize])), tstArray[i]);
        }
    }

    template<typename T, size_t N>
    void createReceiveBuffer(uint8_t* buffer, ara::core::Array<T, N>& tstArray)
    {
        uint8_t typeSize = sizeof(T);

        for (uint32_t i = 0; i < tstArray.size(); i++)
        {
            *(reinterpret_cast<T*>(&buffer[i * typeSize])) = tstArray[i];
        }
    }

public:
    ara::core::Array<uint8_t, 10> test_u8Array;
    ara::core::Array<uint32_t, 10> test_u32Array;
    ara::core::Array<uint8_t, 10> test_methodIn;
    ara::core::Array<testnamespace::simpleStruct, 10> test_arrayOfStructs;
    ara::core::Array<uint8_t, 10> out_u8Array;
    ara::core::Array<uint32_t, 10> out_u32Array;
    ara::core::Array<uint8_t, 10> out_methodArray;
    ara::core::Array<testnamespace::simpleStruct, 10> out_structsArray;
    ara::core::Array<uint8_t, 256> large_u8Array;
    ara::core::Array<uint32_t, 256> large_u32Array;
    ara::core::Array<days::enumData, 10> test_enumArray;
    ara::core::Array<enumType, 5> test_enumTypeArray;
    Serializer_u8ArrayCT serializeru8;
    Deserializer_u8ArrayCT deserializeru8;
    Serializer_u32ArrayCT serializeru32;
    Deserializer_u32ArrayCT deserializeru32;
    Serializer_u8largeArrayCT serializeru8Large;
    Serializer_u32largeArrayCT serializeru32Large;

    Serializer_enumArrayCT serializerEnum;
    Deserializer_enumArrayCT deserializerEnum;

    Serializer_enumTypeArrayCT serializerEnumType;
    Deserializer_enumTypeArrayCT deserializerEnumType;

    Serializer_inOutMethod_Arg1 serializerInOutMethod;
    Deserializer_inOutMethod_Arg1 deserializerInOutMethod;

    Serializer_arrayOfStructsCT serializerArrayOfStructs;
    Deserializer_arrayOfStructsCT deserializerArrayOfStructs;

    uint32_t readBytes;
    uint8_t buffer[512];
};

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ============================================================================ ========================================
/// Case      Test Case                                                                    Expected result
/// ========= ============================================================================ ========================================
///     1     Call computeSerializedSize of array type uint8_t and length field 0.         The serialized data size is as expected.
///
///     2     Call computeSerializedSize of array uint32_t and length field 0.             The serialized data size is as expected.
///
///     3     Call computeSerializedSize of array uint8_t and length field 1.              The serialized data size is as expected.
///
///     4     Call computeSerializedSize of array uint8_t and length field 2.              The serialized data size is as expected.
///
///     5     Call computeSerializedSize of array uint8_t and length field 4.              The serialized data size is as expected.
///
///     6     Call computeSerializedSize of array uint32_t and length field 1.             The serialized data size is as expected.
///
///     7     Call computeSerializedSize of array uint32_t and length field 2.             The serialized data size is as expected.
///
///     8     Call computeSerializedSize of array uint32_t and length field 4.             The serialized data size is as expected.
/// ========= ============================================================================ ========================================
///
/// @endverbatim
/// @}
// clang-format on

namespace computeserialize
{
TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeFast0)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), 10);
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeNormal0)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), 40);
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeFast1)
{
    settings.sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), (1 + 10));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeFast2)
{
    settings.sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), (2 + 10));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeFast4)
{
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), (4 + 10));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeNormal1)
{
    settings.sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), (1 + 40));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeNormal2)
{
    settings.sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), (2 + 40));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSizeNormal4)
{
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), (4 + 40));
}
} // namespace computeserialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================ =============================
/// Case      Test Case                                                                        Expected result
/// ========= ================================================================================ =============================
///     1     Call serializer of array uint8_t and min size smaller than the requiered size.   The serializer returns false.
///
///     2     Call serializer of array uint32_t and min size smaller than the requiered size.  The serializer returns false.
///
///     3     Call serializer of array uint8_t and length field 0.                             The serializer returns true.
///
///     4     Call serializer of array uint8_t and length field 1.                             The serializer returns true.
///
///     5     Call serializer of array uint8_t and length field 2.                             The serializer returns true.
///
///     6     Call serializer of array uint8_t and length field 4.                             The serializer returns true.
///
///     7     Call serializer of array uint32_t and length field 0.                            The serializer returns true.
///
///     8     Call serializer of array uint32_t and length field 1.                            The serializer returns true.
///
///     9     Call serializer of array uint32_t and lenght field 2.                            The serializer returns true.
///
///     10     Call serializer of array uint8_t and length field 4.                            The serializer returns true.
///
///     11     Call serializer of array uint32_t and length field too small.                   The serializer returns false.
///
///     12     Call serializer of array uint32_t and lenght field too small.                   The serializer returns false.
/// ========= ================================================================================ =============================
///
/// @endverbatim
/// @}
// clang-format on
namespace serialize
{
TEST_F(Array_Serialization_Deserialization_CT, SerializeFailSmallBufferFast)
{
    settings.sizeArrayLengthField = 4;
    auto minSize                  = serializeru8.computeSerializedSize(&test_u8Array);
    EXPECT_EQ(serializeru8.serialize(buffer, minSize - 1, &test_u8Array), false);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeFailSmallBufferNormal)
{
    settings.sizeArrayLengthField = 4;
    auto minSize                  = serializeru32.computeSerializedSize(&test_u32Array);
    EXPECT_EQ(serializeru32.serialize(buffer, minSize - 1, &test_u32Array), false);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKFast0)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru8.serialize(buffer, 10, &test_u8Array), true);

    // No length

    checkTargetBuffer<uint8_t, 10>(buffer, test_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKFast1)
{
    settings.sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru8.serialize(buffer, (1 + 10), &test_u8Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);

    checkTargetBuffer<uint8_t, 10>(buffer + 1, test_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKFast2)
{
    settings.sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru8.serialize(buffer, (2 + 10), &test_u8Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer<uint8_t, 10>(buffer + 2, test_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKFast4)
{
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru8.serialize(buffer, (4 + 10), &test_u8Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer<uint8_t, 10>(buffer + 4, test_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKNormal0)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru32.serialize(buffer, 40, &test_u32Array), true);

    // No length

    checkTargetBuffer<uint32_t, 10>(buffer, test_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKNormal1)
{
    settings.sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru32.serialize(buffer, (1 + 40), &test_u32Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 40);

    checkTargetBuffer<uint32_t, 10>(buffer + 1, test_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKNormal2)
{
    settings.sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru32.serialize(buffer, (2 + 40), &test_u32Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 40);
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer<uint32_t, 10>(buffer + 2, test_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeOKNormal4)
{
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru32.serialize(buffer, (4 + 40), &test_u32Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 40);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer<uint32_t, 10>(buffer + 4, test_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeFailLenghtFieldTooSmallFast)
{
    settings.sizeArrayLengthField = 1;

    EXPECT_EQ(serializeru8Large.serialize(buffer, (1 + 256), &large_u8Array), false);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeFailLenghtFieldTooSmallNormal)
{
    settings.sizeArrayLengthField = 1;

    EXPECT_EQ(serializeru32Large.serialize(buffer, (1 + 256), &large_u32Array), false);
}
} // namespace serialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ====================================================================== =============================
/// Case      Test Case                                                              Expected result
/// ========= ====================================================================== =============================
///     1     Call deserializer of array uint8_t and length field too small.         The serializer returns false.
///
///     2     Call deserializer of array uint8_t and length field too small.         The serializer returns false.
///
///     3     Call deserializer of array uint8_t and length field too small.         The serializer returns false.
///
///     4     Call deserializer of array uint8_t and length field too small.         The serializer returns false.
///
///     5     Call deserializer of array uint32_t and length field too small.        The serializer returns false.
///
///     6     Call deserializer of array uint32_t and length field too small.        The serializer returns false.
///
///     7     Call deserializer of array uint32_t and length field too small.        The serializer returns false.
///
///     8     Call deserializer of array uint32_t and length field too small.        The serializer returns false.
///
///     9     Call deserializer of array uint8_t and length field 0.                 The serializer returns true.
///
///     10    Call deserializer of array uint8_t and length field 1.                 The serializer returns true.
///
///     11    Call deserializer of array uint8_t and length field 2.                 The serializer returns true.
///
///     12    Call deserializer of array uint8_t and lenght field 4.                 The serializer returns true.
/// 
///     13    Call deserializer of array uint32_t and lenght field 0.                The serializer returns true.
///
///     14    Call deserializer of array uint32_t and length field 1.                The serializer returns true.
///
///     15    Call deserializer of array uint32_t and length field 2.                The serializer returns true.
///
///     16    Call deserializer of array uint32_t and lenght field 4.                The serializer returns true.
/// ========= ====================================================================== =============================
/// @endverbatim
/// @}
// clang-format on
namespace deserialize
{
TEST_F(Array_Serialization_Deserialization_CT, DeserializationReceiveBufferTooSmallFast0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReceiveBufferTooSmallFast1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReveiveBufferTooSmallFast2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReveiveBufferTooSmallFast4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReveiveBufferTooSmallNormal0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 40 - 1;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReveiveBufferTooSmallNormal1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 40 - 1;

    // Set serialized length
    buffer[0] = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReveiveBufferTooSmallNormal2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 40 - 1;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationReveiveBufferTooSmallNormal4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 40 - 1;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkFast0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkFast1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkFast2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkFast4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkNormal0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkNormal1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 40;

    // Set serialized length
    buffer[0] = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkNormal2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 40;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOkNormal4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 40;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + settings.sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}
} // namespace deserialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ====================================================================== ===================================
/// Case      Test Case                                                              Expected result
/// ========= ====================================================================== ===================================
///     1     Call computeSerializedSize of array enum and length field 2.           The serialized data is as expected.
///
///     2     Call serializer of array enum and length field 2.                      The serializer returns true.
///
///     3     Call deserializer of array enum and length field 2.                    The deserializer returns true.
///
///     4     Call computeSerializedSize of array enum type and length field 2.      The serialized data is as expected.
///
///     5     Call serializer of array enum type and length field 2.                 The serializer returns true.
///
///     6     Call deserializer of array enum type and length field 2.               The deserializer returns true.
/// ========= ====================================================================== ===================================
///
/// @endverbatim
/// @}
// clang-format on
namespace enumtype
{
TEST_F(Array_Serialization_Deserialization_CT, computeSerializedSize_enum)
{
    settings.sizeArrayLengthField = 2;
    // The length is composed of 10 times uint16_t plus 2 Byte sizeVectorLengthField.
    EXPECT_EQ(serializerEnum.computeSerializedSize(&test_enumArray), 20 + 2);
}

TEST_F(Array_Serialization_Deserialization_CT, serialized_enumArray_OK)
{
    settings.sizeArrayLengthField = 2;
    test_enumArray                = {days::enumData::yesterday, days::enumData::today, days::enumData::tomorrow};
    EXPECT_EQ(serializerEnum.serialize(buffer, sizeof(buffer), &test_enumArray), true);

    EXPECT_EQ(buffer[0], 20);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
    EXPECT_EQ(buffer[4], 2);
    EXPECT_EQ(buffer[5], 2);
    EXPECT_EQ(buffer[6], 80);
    EXPECT_EQ(buffer[7], 78);
    EXPECT_EQ(buffer[8], 0);
    EXPECT_EQ(buffer[9], 0);
    EXPECT_EQ(buffer[10], 0);
    EXPECT_EQ(buffer[11], 0);
    EXPECT_EQ(buffer[12], 0);
    EXPECT_EQ(buffer[13], 0);
    EXPECT_EQ(buffer[14], 0);
    EXPECT_EQ(buffer[15], 0);
    EXPECT_EQ(buffer[16], 0);
    EXPECT_EQ(buffer[17], 0);
    EXPECT_EQ(buffer[18], 0);
    EXPECT_EQ(buffer[19], 0);
    EXPECT_EQ(buffer[20], 0);
    EXPECT_EQ(buffer[21], 0);
    EXPECT_EQ(buffer[22], 0);
}

TEST_F(Array_Serialization_Deserialization_CT, deserialize_enumArray_OK)
{
    settings.sizeArrayLengthField = 2;
    const uint8_t inputBuffer[22] = {20, 0, 0, 0, 2, 2, 80, 78};
    ara::core::Array<days::enumData, 10> output;

    EXPECT_EQ(deserializerEnum.deserialize(inputBuffer, sizeof(inputBuffer), &output, readBytes), true);
    ara::core::Array<days::enumData, 10> expectedData = {days::enumData::yesterday,
                                                         days::enumData::today,
                                                         days::enumData::tomorrow};
    EXPECT_EQ(output, expectedData);
}

TEST_F(Array_Serialization_Deserialization_CT, computeSerializedSize_enumType)
{
    settings.sizeArrayLengthField = 2;
    // The length is composed of 5 times uint16_t plus 2 Byte sizeVectorLengthField.
    EXPECT_EQ(serializerEnumType.computeSerializedSize(&test_enumTypeArray), 10 + 2);
}

TEST_F(Array_Serialization_Deserialization_CT, serialized_enumTypeArray_OK)
{
    settings.sizeArrayLengthField = 2;
    test_enumTypeArray            = {days::enumData::yesterday, days::enumData::today, days::enumData::tomorrow};
    EXPECT_EQ(serializerEnumType.serialize(buffer, sizeof(buffer), &test_enumTypeArray), true);

    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
    EXPECT_EQ(buffer[4], 2);
    EXPECT_EQ(buffer[5], 2);
    EXPECT_EQ(buffer[6], 80);
    EXPECT_EQ(buffer[7], 78);
    EXPECT_EQ(buffer[8], 0);
    EXPECT_EQ(buffer[9], 0);
    EXPECT_EQ(buffer[10], 0);
    EXPECT_EQ(buffer[11], 0);
    EXPECT_EQ(buffer[12], 0);
}

TEST_F(Array_Serialization_Deserialization_CT, deserialize_enumTypeArray_OK)
{
    settings.sizeArrayLengthField = 2;
    const uint8_t testBuffer[12]  = {10, 0, 0, 0, 2, 2, 80, 78};
    ara::core::Array<enumType, 5> output;

    EXPECT_EQ(deserializerEnumType.deserialize(testBuffer, sizeof(testBuffer), &output, readBytes), true);

    ara::core::Array<enumType, 5> expectedData = {enumType::yesterday, enumType::today, enumType::tomorrow};
    EXPECT_EQ(output, expectedData);
}

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================
///     1     Call computeSerializedSize of method's input of array type uint8_t and length field 0.             The serialized data size is as expected.
///
///     2     Call computeSerializedSize of method's input of array uint8_t and length field 1.                  The serialized data size is as expected.
///
///     3     Call computeSerializedSize of method's input of array uint8_t and length field 2.                  The serialized data size is as expected.
///
///     4     Call computeSerializedSize of method's input of array uint8_t and length field 4.                  The serialized data size is as expected.
/// ========= ================================================================================================== ========================================
///
/// @endverbatim
/// @}
// clang-format on

namespace computeserialize
{
TEST_F(Array_Serialization_Deserialization_CT, ComputeMethodSerializedSize0)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(serializerInOutMethod.computeSerializedSize(&test_methodIn), 10);
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeMethodSerializedSize1)
{
    settings.sizeArrayLengthField = 1;
    EXPECT_EQ(serializerInOutMethod.computeSerializedSize(&test_methodIn), (1 + 10));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeMethodSerializedSize2)
{
    settings.sizeArrayLengthField = 2;
    EXPECT_EQ(serializerInOutMethod.computeSerializedSize(&test_methodIn), (2 + 10));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeMethodSerializedSize4)
{
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(serializerInOutMethod.computeSerializedSize(&test_methodIn), (4 + 10));
}
} // namespace computeserialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ===================================================================================================== =============================
/// Case      Test Case                                                                                             Expected result
/// ========= ===================================================================================================== =============================
///     1     Call serializer of method's input of array uint8_t and min size smaller than the requiered size.      The serializer returns false.
///
///     2     Call serializer of method's input of array uint8_t and length field 0.                                The serializer returns true.
///
///     3     Call serializer of method's input of array uint8_t and length field 1.                                The serializer returns true.
///
///     4     Call serializer of method's input of array uint8_t and length field 2.                                The serializer returns true.
///
///     5     Call serializer of method's input of array uint8_t and length field 4.                                The serializer returns true.
/// ========= ===================================================================================================== =============================
///
/// @endverbatim
/// @}
// clang-format on
namespace serialize
{
TEST_F(Array_Serialization_Deserialization_CT, SerializeMethodFailSmallBuffer)
{
    settings.sizeArrayLengthField = 4;
    auto minSize                  = serializerInOutMethod.computeSerializedSize(&test_methodIn);
    EXPECT_EQ(serializerInOutMethod.serialize(buffer, minSize - 1, &test_methodIn), false);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeMethodOK0)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(serializerInOutMethod.serialize(buffer, 10, &test_methodIn), true);

    // No length

    checkTargetBuffer<uint8_t, 10>(buffer, test_methodIn);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeMethodOK1)
{
    settings.sizeArrayLengthField = 1;
    EXPECT_EQ(serializerInOutMethod.serialize(buffer, (1 + 10), &test_methodIn), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);

    checkTargetBuffer<uint8_t, 10>(buffer + 1, test_methodIn);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeMethodOK2)
{
    settings.sizeArrayLengthField = 2;
    EXPECT_EQ(serializerInOutMethod.serialize(buffer, (2 + 10), &test_methodIn), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer<uint8_t, 10>(buffer + 2, test_methodIn);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeMethodOK4)
{
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(serializerInOutMethod.serialize(buffer, (4 + 10), &test_methodIn), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer<uint8_t, 10>(buffer + 4, test_methodIn);
}

} // namespace serialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ===================================================================================== =============================
/// Case      Test Case                                                                             Expected result
/// ========= ===================================================================================== =============================
///     1     Call deserializer of method's output of array uint8_t and length field too small.     The serializer returns false.
///
///     2     Call deserializer of method's output of array uint8_t and length field too small.     The serializer returns false.
///
///     3     Call deserializer of method's output of array uint8_t and length field too small.     The serializer returns false.
///
///     4     Call deserializer of method's output of array uint8_t and length field too small.     The serializer returns false.
///
///     5     Call deserializer of method's output of array uint8_t and length field 0.             The serializer returns true.
///
///     6     Call deserializer of method's output of array uint8_t and length field 1.             The serializer returns true.
///
///     7     Call deserializer of method's output of array uint8_t and length field 2.             The serializer returns true.
///
///     8     Call deserializer of method's output of array uint8_t and lenght field 4.             The serializer returns true.
/// ========= ===================================================================================== =============================
/// @endverbatim
/// @}
// clang-format on
namespace deserialize
{
TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodReceiveBufferTooSmall0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, out_methodArray);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodReceiveBufferTooSmall1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, out_methodArray);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodReveiveBufferTooSmall2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, out_methodArray);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_u8Array, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodReveiveBufferTooSmall4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_methodIn);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_methodArray, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodArrayOk0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_methodIn);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_methodArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_methodIn, out_methodArray);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodArrayOk1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_methodIn);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_methodArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_methodIn, out_methodArray);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodArrayOk2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_methodIn);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_methodArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_methodIn, out_methodArray);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationMethodArrayOk4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 10;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + settings.sizeArrayLengthField, test_methodIn);
    EXPECT_EQ(deserializerInOutMethod.deserialize(buffer, length, &out_methodArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_methodIn, out_methodArray);
}
} // namespace deserialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================ ========================================
/// Case      Test Case                                                        Expected result
/// ========= ================================================================ ========================================
///     1     Call computeSerializedSize of array[struct] and length field 0.  The serialized data size is as expected.
///
///     2     Call computeSerializedSize of array[struct] and length field 1.  The serialized data size is as expected.
///
///     3     Call computeSerializedSize of array[struct] and length field 2.  The serialized data size is as expected.
///
///     4     Call computeSerializedSize of array[struct] and length field 4.  The serialized data size is as expected.
/// ========= ================================================================ ========================================
///
/// @endverbatim
/// @}
// clang-format on

namespace computeserialize
{
TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSize_ArrayOfStructs0)
{
    settings.sizeArrayLengthField  = 0;
    settings.sizeStructLengthField = 0;
    EXPECT_EQ(serializerArrayOfStructs.computeSerializedSize(&test_arrayOfStructs), 10);
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSize_ArrayOfStructs1)
{
    settings.sizeArrayLengthField  = 2;
    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerArrayOfStructs.computeSerializedSize(&test_arrayOfStructs),
              (settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField)));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSize_ArrayOfStructs2)
{
    settings.sizeArrayLengthField  = 1;
    settings.sizeStructLengthField = 2;
    EXPECT_EQ(serializerArrayOfStructs.computeSerializedSize(&test_arrayOfStructs),
              (settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField)));
}

TEST_F(Array_Serialization_Deserialization_CT, ComputeSerializedSize_ArrayOfStructs4)
{
    settings.sizeArrayLengthField  = 4;
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(serializerArrayOfStructs.computeSerializedSize(&test_arrayOfStructs),
              (settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField)));
}
} // namespace computeserialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================= =============================
/// Case      Test Case                                                                         Expected result
/// ========= ================================================================================= =============================
///     1     Call serializer of array[struct] and min size smaller than the requiered size.    The serializer returns false.
///
///     2     Call serializer of array[struct] and length field 0.                              The serializer returns true.
///
///     3     Call serializer of array[struct] and length field 1.                              The serializer returns true.
///
///     4     Call serializer of array[struct] and length field 2.                              The serializer returns true.
///
///     5     Call serializer of array[struct] and length field 4.                              The serializer returns true.
/// ========= ================================================================================= =============================
///
/// @endverbatim
/// @}
// clang-format on
namespace serialize
{
TEST_F(Array_Serialization_Deserialization_CT, SerializeArrayOfStructsFailSmallBuffer)
{
    settings.sizeArrayLengthField  = 4;
    settings.sizeStructLengthField = 4;
    auto minSize                   = serializerArrayOfStructs.computeSerializedSize(&test_arrayOfStructs);
    EXPECT_EQ(serializerArrayOfStructs.serialize(buffer, minSize - 1, &test_arrayOfStructs), false);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeArrayOfStructsOK0)
{
    settings.sizeArrayLengthField  = 0;
    settings.sizeStructLengthField = 0;
    EXPECT_EQ(serializerArrayOfStructs.serialize(buffer, 10, &test_arrayOfStructs), true);

    // No length

    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(buffer[i], test_arrayOfStructs[i].Data);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeArrayOfStructsOK1)
{
    settings.sizeArrayLengthField  = 1;
    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerArrayOfStructs.serialize(buffer,
                                                 (settings.sizeArrayLengthField
                                                  + 10 * (1 + settings.sizeStructLengthField)),
                                                 &test_arrayOfStructs),
              true);

    // Check length
    EXPECT_EQ(buffer[0], 10 * (1 + settings.sizeStructLengthField));

    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(buffer[settings.sizeArrayLengthField + 1 + i * (settings.sizeStructLengthField + 1)],
                  test_arrayOfStructs[i].Data);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeArrayOfStructsOK2)
{
    settings.sizeArrayLengthField  = 2;
    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerArrayOfStructs.serialize(buffer,
                                                 (settings.sizeArrayLengthField
                                                  + 10 * (1 + settings.sizeStructLengthField)),
                                                 &test_arrayOfStructs),
              true);

    // Check length
    EXPECT_EQ(buffer[0], 10 * (1 + settings.sizeStructLengthField));
    EXPECT_EQ(buffer[1], 0);

    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(buffer[settings.sizeArrayLengthField + 1 + i * (settings.sizeStructLengthField + 1)],
                  test_arrayOfStructs[i].Data);
}

TEST_F(Array_Serialization_Deserialization_CT, SerializeArrayOfStructsOK4)
{
    settings.sizeArrayLengthField  = 4;
    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerArrayOfStructs.serialize(buffer,
                                                 (settings.sizeArrayLengthField
                                                  + 10 * (1 + settings.sizeStructLengthField)),
                                                 &test_arrayOfStructs),
              true);

    // Check length
    EXPECT_EQ(buffer[0], 10 * (1 + settings.sizeStructLengthField));
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(buffer[settings.sizeArrayLengthField + 1 + i * (settings.sizeStructLengthField + 1)],
                  test_arrayOfStructs[i].Data);
}

} // namespace serialize

// clang-format off
/// @page CT_ArraySerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================= =============================
/// Case      Test Case                                                         Expected result
/// ========= ================================================================= =============================
///     1     Call deserializer of array[struct] and length field too small.    The serializer returns false.
///
///     2     Call deserializer of array[struct] and length field too small.    The serializer returns false.
///
///     3     Call deserializer of array[struct] and length field too small.    The serializer returns false.
///
///     4     Call deserializer of array[struct] and length field too small.    The serializer returns false.
///
///     5     Call deserializer of array[struct] and length field 0.            The serializer returns true.
///
///     6     Call deserializer of array[struct] and length field 1.            The serializer returns true.
///
///     7     Call deserializer of array[struct] and length field 2.            The serializer returns true.
///
///     8     Call deserializer of array[struct] and lenght field 4.            The serializer returns true.
/// ========= ===============================================================================================
/// @endverbatim
/// @}
// clang-format on
namespace deserialize
{
TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsReceiveBufferTooSmall0)
{
    settings.sizeArrayLengthField = 0;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsReceiveBufferTooSmall1)
{
    settings.sizeArrayLengthField = 1;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsReveiveBufferTooSmall2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsReveiveBufferTooSmall4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), false);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsOk0)
{
    settings.sizeArrayLengthField  = 0;
    settings.sizeStructLengthField = 0;
    uint32_t length                = settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField);

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(test_arrayOfStructs[i].Data, out_structsArray[i].Data);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsOk1)
{
    settings.sizeArrayLengthField = 1;
    // settings.sizeStructLengthField = 1; // TODO
    uint32_t length = settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField);

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(test_arrayOfStructs[i].Data, out_structsArray[i].Data);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsOk2)
{
    settings.sizeArrayLengthField = 2;
    uint32_t length               = settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField);

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(test_arrayOfStructs[i].Data, out_structsArray[i].Data);
}

TEST_F(Array_Serialization_Deserialization_CT, DeserializationArrayOfStructsOk4)
{
    settings.sizeArrayLengthField = 4;
    uint32_t length               = settings.sizeArrayLengthField + 10 * (1 + settings.sizeStructLengthField);

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<testnamespace::simpleStruct, 10>(buffer + settings.sizeArrayLengthField, test_arrayOfStructs);
    EXPECT_EQ(deserializerArrayOfStructs.deserialize(buffer, length, &out_structsArray, readBytes), true);
    EXPECT_EQ(length, readBytes);
    for (uint8_t i = 0; i < test_arrayOfStructs.size(); i++)
        EXPECT_EQ(test_arrayOfStructs[i].Data, out_structsArray[i].Data);
}
} // namespace deserialize

} // namespace enumtype
} // namespace testing
} // namespace templates
} // namespace com
