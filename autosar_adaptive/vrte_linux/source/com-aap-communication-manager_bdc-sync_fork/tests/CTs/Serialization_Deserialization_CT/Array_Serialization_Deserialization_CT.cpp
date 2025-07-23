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

class ArraySerializationDeserializationTest : public ::testing::Test
{
public:
    ArraySerializationDeserializationTest()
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

        out_u8Array.fill(0);
        out_u32Array.fill(0);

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
    ara::core::Array<uint8_t, 10> out_u8Array;
    ara::core::Array<uint32_t, 10> out_u32Array;
    ara::core::Array<uint8_t, 256> large_u8Array;
    ara::core::Array<uint32_t, 256> large_u32Array;
    ara::core::Array<enumData, 10> test_enumArray;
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
    uint32_t readBytes;
    uint8_t buffer[512];
};

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeFast0)
{
    sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), 10);
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeNormal0)
{
    sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), 40);
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeFast1)
{
    sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), (1 + 10));
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeFast2)
{
    sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), (2 + 10));
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeFast4)
{
    sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru8.computeSerializedSize(&test_u8Array), (4 + 10));
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeNormal1)
{
    sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), (1 + 40));
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeNormal2)
{
    sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), (2 + 40));
}

TEST_F(ArraySerializationDeserializationTest, ComputeSerialiedSizeNormal4)
{
    sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru32.computeSerializedSize(&test_u32Array), (4 + 40));
}

TEST_F(ArraySerializationDeserializationTest, SerializeFailSmallBufferFast)
{
    sizeArrayLengthField = 4;
    auto minSize         = serializeru8.computeSerializedSize(&test_u8Array);
    EXPECT_EQ(serializeru8.serialize(buffer, minSize - 1, &test_u8Array), false);
}

TEST_F(ArraySerializationDeserializationTest, SerializeFailSmallBufferNormal)
{
    sizeArrayLengthField = 4;
    auto minSize         = serializeru32.computeSerializedSize(&test_u32Array);
    EXPECT_EQ(serializeru32.serialize(buffer, minSize - 1, &test_u32Array), false);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKFast0)
{
    sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru8.serialize(buffer, 10, &test_u8Array), true);

    // No length

    checkTargetBuffer<uint8_t, 10>(buffer, test_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKFast1)
{
    sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru8.serialize(buffer, (1 + 10), &test_u8Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);

    checkTargetBuffer<uint8_t, 10>(buffer + 1, test_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKFast2)
{
    sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru8.serialize(buffer, (2 + 10), &test_u8Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer<uint8_t, 10>(buffer + 2, test_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKFast4)
{
    sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru8.serialize(buffer, (4 + 10), &test_u8Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 10);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer<uint8_t, 10>(buffer + 4, test_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKNormal0)
{
    sizeArrayLengthField = 0;
    EXPECT_EQ(serializeru32.serialize(buffer, 40, &test_u32Array), true);

    // No length

    checkTargetBuffer<uint32_t, 10>(buffer, test_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKNormal1)
{
    sizeArrayLengthField = 1;
    EXPECT_EQ(serializeru32.serialize(buffer, (1 + 40), &test_u32Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 40);

    checkTargetBuffer<uint32_t, 10>(buffer + 1, test_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKNormal2)
{
    sizeArrayLengthField = 2;
    EXPECT_EQ(serializeru32.serialize(buffer, (2 + 40), &test_u32Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 40);
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer<uint32_t, 10>(buffer + 2, test_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeOKNormal4)
{
    sizeArrayLengthField = 4;
    EXPECT_EQ(serializeru32.serialize(buffer, (4 + 40), &test_u32Array), true);

    // Check length
    EXPECT_EQ(buffer[0], 40);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer<uint32_t, 10>(buffer + 4, test_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, SerializeFailLenghtFieldToSmallFast)
{
    sizeArrayLengthField = 1;

    EXPECT_EQ(serializeru8Large.serialize(buffer, (1 + 256), &large_u8Array), false);
}

TEST_F(ArraySerializationDeserializationTest, SerializeFailLenghtFieldToSmallNormal)
{
    sizeArrayLengthField = 1;

    EXPECT_EQ(serializeru32Large.serialize(buffer, (1 + 256), &large_u32Array), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReceiveBufferToSmallFast0)
{
    sizeArrayLengthField = 0;
    uint32_t length      = sizeArrayLengthField + 10 - 1;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReceiveBufferToSmallFast1)
{
    sizeArrayLengthField = 1;
    uint32_t length      = sizeArrayLengthField + 10 - 1;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReveiveBufferToSmallFast2)
{
    sizeArrayLengthField = 2;
    uint32_t length      = sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReveiveBufferToSmallFast4)
{
    sizeArrayLengthField = 4;
    uint32_t length      = sizeArrayLengthField + 10 - 1;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReveiveBufferToSmallNormal0)
{
    sizeArrayLengthField = 0;
    uint32_t length      = sizeArrayLengthField + 40 - 1;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReveiveBufferToSmallNormal1)
{
    sizeArrayLengthField = 1;
    uint32_t length      = sizeArrayLengthField + 40 - 1;

    // Set serialized length
    buffer[0] = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReveiveBufferToSmallNormal2)
{
    sizeArrayLengthField = 2;
    uint32_t length      = sizeArrayLengthField + 40 - 1;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationReveiveBufferToSmallNormal4)
{
    sizeArrayLengthField = 4;
    uint32_t length      = sizeArrayLengthField + 40 - 1;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), false);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkFast0)
{
    sizeArrayLengthField = 0;
    uint32_t length      = sizeArrayLengthField + 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkFast1)
{
    sizeArrayLengthField = 1;
    uint32_t length      = sizeArrayLengthField + 10;

    // Set serialized length
    buffer[0] = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkFast2)
{
    sizeArrayLengthField = 2;
    uint32_t length      = sizeArrayLengthField + 10;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkFast4)
{
    sizeArrayLengthField = 4;
    uint32_t length      = sizeArrayLengthField + 10;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 10;

    createReceiveBuffer<uint8_t, 10>(buffer + sizeArrayLengthField, test_u8Array);
    EXPECT_EQ(deserializeru8.deserialize(buffer, length, &out_u8Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u8Array, out_u8Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkNormal0)
{
    sizeArrayLengthField = 0;
    uint32_t length      = sizeArrayLengthField + 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkNormal1)
{
    sizeArrayLengthField = 1;
    uint32_t length      = sizeArrayLengthField + 40;

    // Set serialized length
    buffer[0] = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkNormal2)
{
    sizeArrayLengthField = 2;
    uint32_t length      = sizeArrayLengthField + 40;

    // Set serialized length
    *(reinterpret_cast<uint16_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, DeserializationArrayOkNormal4)
{
    sizeArrayLengthField = 4;
    uint32_t length      = sizeArrayLengthField + 40;

    // Set serialized length
    *(reinterpret_cast<uint32_t*>(&buffer[0])) = 40;

    createReceiveBuffer<uint32_t, 10>(buffer + sizeArrayLengthField, test_u32Array);
    EXPECT_EQ(deserializeru32.deserialize(buffer, length, &out_u32Array, &readBytes), true);
    EXPECT_EQ(length, readBytes);
    EXPECT_EQ(test_u32Array, out_u32Array);
}

TEST_F(ArraySerializationDeserializationTest, computeSerializedSize_enum)
{
    sizeArrayLengthField = 2;
    // The length is composed of 10 times uint16_t plus 2 Byte sizeVectorLengthField.
    EXPECT_EQ(serializerEnum.computeSerializedSize(&test_enumArray), 20 + 2);
}

TEST_F(ArraySerializationDeserializationTest, serialized_enumArray_OK)
{
    sizeArrayLengthField = 2;
    test_enumArray       = {enumData::yesterday, enumData::today, enumData::tomorrow};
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

TEST_F(ArraySerializationDeserializationTest, deserialize_enumArray_OK)
{
    sizeArrayLengthField          = 2;
    const uint8_t inputBuffer[22] = {20, 0, 0, 0, 2, 2, 80, 78};
    ara::core::Array<enumData, 10> output;

    EXPECT_EQ(deserializerEnum.deserialize(inputBuffer, sizeof(inputBuffer), &output, &readBytes), true);
    ara::core::Array<enumData, 10> expectedData = {enumData::yesterday, enumData::today, enumData::tomorrow};
    EXPECT_EQ(output, expectedData);
}

TEST_F(ArraySerializationDeserializationTest, computeSerializedSize_enumType)
{
    sizeArrayLengthField = 2;
    // The length is composed of 5 times uint16_t plus 2 Byte sizeVectorLengthField.
    EXPECT_EQ(serializerEnumType.computeSerializedSize(&test_enumTypeArray), 10 + 2);
}

TEST_F(ArraySerializationDeserializationTest, serialized_enumTypeArray_OK)
{
    sizeArrayLengthField = 2;
    test_enumTypeArray   = {enumData::yesterday, enumData::today, enumData::tomorrow};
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

TEST_F(ArraySerializationDeserializationTest, deserialize_enumTypeArray_OK)
{
    sizeArrayLengthField         = 2;
    const uint8_t testBuffer[12] = {10, 0, 0, 0, 2, 2, 80, 78};
    ara::core::Array<enumType, 5> output;

    EXPECT_EQ(deserializerEnumType.deserialize(testBuffer, sizeof(testBuffer), &output, &readBytes), true);

    ara::core::Array<enumType, 5> expectedData = {enumType::yesterday, enumType::today, enumType::tomorrow};
    EXPECT_EQ(output, expectedData);
}

} // namespace testing
} // namespace templates
} // namespace com
