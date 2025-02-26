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

class VectorSerializationDeserializationTest : public ::testing::Test
{
public:
    VectorSerializationDeserializationTest()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        memset(buffer, 0, 512);
        readBytes = 0;
        test_u8OutVector.clear();
        test_stringOutVector.clear();
        sizeStringLengthField = 1;
    }

    virtual void TearDown() override
    {
    }

public:
    Serializer_bVectorCT u8Serializer;
    Deserializer_bVectorCT u8Deserializer;

    Serializer_sVectorCT stringSerializer;
    Deserializer_sVectorCT stringDeserializer;

    const ara::core::Vector<uint8_t> test_u8Vector    = {1, 2, 3, 4, 5};
    const ara::core::Vector<string> test_stringVector = {"one", "two"};

    ara::core::Vector<uint8_t> test_u8OutVector;
    ara::core::Vector<string> test_stringOutVector;

    uint8_t buffer[512];
    uint32_t readBytes;
};

TEST_F(VectorSerializationDeserializationTest, computeSerializedSize_u8Vector)
{
    sizeVectorLengthField = 1;
    EXPECT_EQ(u8Serializer.computeSerializedSize(&test_u8Vector), 6);
}

TEST_F(VectorSerializationDeserializationTest, serialized_u8Vector_OK)
{
    sizeVectorLengthField = 1;
    EXPECT_EQ(u8Serializer.serialize(buffer, sizeof(buffer), &test_u8Vector), true);

    // Check length
    EXPECT_EQ(buffer[0], 5);
}

TEST_F(VectorSerializationDeserializationTest, serialized_u8VectorSize2_OK)
{
    sizeVectorLengthField = 2;
    EXPECT_EQ(u8Serializer.serialize(buffer, sizeof(buffer), &test_u8Vector), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], 5);
    EXPECT_EQ(buffer[1], 0);

    // check value first element
    EXPECT_EQ(buffer[2], 1);
}

TEST_F(VectorSerializationDeserializationTest, serialized_u8VectorSize4_OK)
{
    sizeVectorLengthField = 4;
    EXPECT_EQ(u8Serializer.serialize(buffer, sizeof(buffer), &test_u8Vector), true);

    // Check vector length
    EXPECT_EQ(buffer[0], 5);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    // check value second element
    EXPECT_EQ(buffer[5], 2);
}

TEST_F(VectorSerializationDeserializationTest, serialized_u8VectorMaxSize_NOK)
{
    sizeVectorLengthField = 4;
    uint32_t maxsize      = 3;
    EXPECT_EQ(u8Serializer.serialize(buffer, maxsize, &test_u8Vector), false);
}

TEST_F(VectorSerializationDeserializationTest, serialized_u8VectorTotalWrite_NOK)
{
    sizeVectorLengthField = 4;
    uint32_t maxsize      = 8;
    EXPECT_EQ(u8Serializer.serialize(buffer, maxsize, &test_u8Vector), false);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_u8VectorSize4_OK)
{
    // Deserialize buffer of  size 2 values {1, 2}
    sizeVectorLengthField       = 4;
    const uint8_t testBuffer[6] = {2, 0, 0, 0, 1, 2};

    EXPECT_EQ(u8Deserializer.deserialize(testBuffer, sizeof(testBuffer), &test_u8OutVector, &readBytes), true);

    ara::core::Vector<uint8_t> checkValues = {1, 2};
    EXPECT_EQ(test_u8OutVector, checkValues);

    EXPECT_EQ(readBytes, 6);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_u8VectorSize4Length_NOK)
{
    // Deserialize buffer of  size 2 values {1, 2} with wrong length
    sizeVectorLengthField       = 4;
    const uint8_t testBuffer[6] = {2, 0, 0, 0, 1, 2};

    EXPECT_EQ(u8Deserializer.deserialize(testBuffer, 2, &test_u8OutVector, &readBytes), false);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_u8VectorSize4VectorLength_NOK)
{
    // Deserialize buffer of  size 2 values {1, 2} with wrong vector length
    sizeVectorLengthField       = 4;
    const uint8_t testBuffer[6] = {3, 0, 0, 0, 1, 2};

    EXPECT_EQ(u8Deserializer.deserialize(testBuffer, sizeof(testBuffer), &test_u8OutVector, &readBytes), false);
}

TEST_F(VectorSerializationDeserializationTest, computeSerializedSize_string)
{
    sizeVectorLengthField = 2;
    EXPECT_EQ(stringSerializer.computeSerializedSize(&test_stringVector), 18);
}

TEST_F(VectorSerializationDeserializationTest, serialized_stringVector_OK)
{
    sizeVectorLengthField = 4;
    EXPECT_EQ(stringSerializer.serialize(buffer, sizeof(buffer), &test_stringVector), true);

    // Check vector length
    EXPECT_EQ(buffer[0], 16);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    // Check first element serialized
    string str((const char*)buffer + 8, 3);
    EXPECT_EQ(str, "one");
}

TEST_F(VectorSerializationDeserializationTest, deserialize_stringVectorSize4_OK)
{
    // Deserialize buffer of  size 1,  value {"one"}
    sizeVectorLengthField        = 4;
    const uint8_t testBuffer[20] = {16,  0, 0, 0,   7,   239, 187, 191, 'o', 'n',
                                    'e', 0, 7, 239, 187, 191, 't', 'w', 'o', 0};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, &readBytes), true);

    EXPECT_EQ(test_stringOutVector.at(0), "one");
    EXPECT_EQ(test_stringOutVector.at(1), "two");
    EXPECT_EQ(readBytes, 20);
}

TEST_F(VectorSerializationDeserializationTest, serialized_stringVectorMaxSize_NOK)
{
    sizeVectorLengthField = 4;
    EXPECT_EQ(stringSerializer.serialize(buffer, (sizeVectorLengthField - 1), &test_stringVector), false);
}

TEST_F(VectorSerializationDeserializationTest, serialized_stringVectorTotalWritten_NOK)
{
    sizeVectorLengthField = 4;
    EXPECT_EQ(stringSerializer.serialize(buffer, 5, &test_stringVector), false);
}

TEST_F(VectorSerializationDeserializationTest, serialized_stringVectorSerialized_NOK)
{
    sizeVectorLengthField = 4;
    sizeStringLengthField = 0;
    // String length will not fit in a lengthField of 0, and serialize will fail
    EXPECT_EQ(stringSerializer.serialize(buffer, sizeof(buffer), &test_stringVector), false);
}

TEST_F(VectorSerializationDeserializationTest, serialized_stringLengthTooSmall_NOK)
{
    sizeVectorLengthField = 1;
    ara::core::Vector<string> test_stringSmall;
    for (uint32_t i = 0; i < 43; i++)
    {
        test_stringSmall.push_back("A");
    }

    EXPECT_EQ(stringSerializer.serialize(buffer, 300, &test_stringSmall), false);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_stringVectorLength_NOK)
{
    sizeVectorLengthField = 4;

    EXPECT_EQ(stringDeserializer.deserialize(buffer, 2, &test_stringOutVector, &readBytes), false);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_stringVectorReadLength_NOK)
{
    sizeVectorLengthField        = 4;
    const uint8_t testBuffer[13] = {8, 0, 0, 0, 8, 239, 187, 191, 'o', 'n', 'e', '?', 0};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, &readBytes), false);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_stringVectorStringDeserialization_NOK)
{
    sizeVectorLengthField        = 4;
    const uint8_t testBuffer[12] = {8, 0, 0, 0, 7, 239, 187, 191 + 1, 'o', 'n', 'e', 0};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, &readBytes), false);
}

TEST_F(VectorSerializationDeserializationTest, deserialize_stringVectorLengthBuffer_NOK)
{
    sizeVectorLengthField       = 4;
    const uint8_t testBuffer[5] = {4, 0, 0, 0, 5};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, &readBytes), false);
}

} // namespace testing
} // namespace templates
} // namespace com
