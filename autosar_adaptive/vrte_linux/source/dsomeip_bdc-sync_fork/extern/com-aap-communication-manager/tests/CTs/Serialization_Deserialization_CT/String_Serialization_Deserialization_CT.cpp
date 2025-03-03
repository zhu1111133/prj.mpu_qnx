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

class StringSerializationDeserializationTest : public ::testing::Test
{
public:
    StringSerializationDeserializationTest()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        test_string = "TEST";
        out_string  = "";
        readBytes   = 0;
        memset(buffer, 0, 512);
    }

    virtual void TearDown() override
    {
    }

    void checkTargetBuffer(const uint8_t* buffer, string& str)
    {
        // Check bom values
        EXPECT_EQ(buffer[0], 239);
        EXPECT_EQ(buffer[1], 187);
        EXPECT_EQ(buffer[2], 191);
        // Check string content
        for (uint32_t i = 0; i < str.size(); i++)
        {
            EXPECT_EQ(buffer[3 + i], str.c_str()[i]);
        }
    }

    void createReceiveBuffer(uint8_t* buffer, string& str)
    {
        // Set bom values
        buffer[0] = 239;
        buffer[1] = 187;
        buffer[2] = 191;
        // Set string content
        for (uint32_t i = 0; i < str.size(); i++)
        {
            buffer[3 + i] = str.c_str()[i];
        }
        buffer[3 + str.size()] = 0;
    }

public:
    Serializer_stringCT serializer;
    Deserializer_stringCT deserializer;
    string test_string;
    string out_string;
    uint32_t readBytes;
    uint8_t buffer[512];
};

TEST_F(StringSerializationDeserializationTest, ComputeSerialiedSize1)
{
    sizeStringLengthField = 1;
    EXPECT_EQ(serializer.computeSerializedSize(&test_string), 9);
}

TEST_F(StringSerializationDeserializationTest, ComputeSerialiedSize2)
{
    sizeStringLengthField = 2;
    EXPECT_EQ(serializer.computeSerializedSize(&test_string), 10);
}

TEST_F(StringSerializationDeserializationTest, ComputeSerialiedSize4)
{
    sizeStringLengthField = 4;
    EXPECT_EQ(serializer.computeSerializedSize(&test_string), 12);
}

TEST_F(StringSerializationDeserializationTest, SerializeSmallerTargetBuff)
{
    sizeStringLengthField = 4;
    EXPECT_EQ(serializer.serialize(buffer, 11, &test_string), false);
}

TEST_F(StringSerializationDeserializationTest, SerializeOKStringLenghtField1)
{
    sizeStringLengthField = 1;
    EXPECT_EQ(serializer.serialize(buffer, 9, &test_string), true);
    // Check length
    EXPECT_EQ(buffer[0], 8); // str.len(4) + bomsize(3) + null terminator(1)

    checkTargetBuffer(buffer + 1, test_string);
}

TEST_F(StringSerializationDeserializationTest, SerializeOKStringLenghtField2)
{
    sizeStringLengthField = 2;
    EXPECT_EQ(serializer.serialize(buffer, 10, &test_string), true);
    // Check length
    EXPECT_EQ(buffer[0], 8); // str.len(4) + bomsize(3) + null terminator(1)
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer(buffer + 2, test_string);
}

TEST_F(StringSerializationDeserializationTest, SerializeOKStringLenghtField4)
{
    sizeStringLengthField = 4;
    string str            = "TEST";
    EXPECT_EQ(serializer.serialize(buffer, 12, &test_string), true);
    // Check length
    EXPECT_EQ(buffer[0], 8); // str.len(4) + bomsize(3) + null terminator(1)
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer(buffer + 4, str);
}

TEST_F(StringSerializationDeserializationTest, SerializeOKLongStringLenghtField4)
{
    sizeStringLengthField = 4;
    string LongString     = "";
    for (uint32_t i = 0; i < 300; i++)
    {
        LongString += "A";
    }
    EXPECT_EQ(serializer.serialize(buffer, 308, &LongString), true);
    // Check length
    EXPECT_EQ(buffer[0], 48); // str.len(300) + bomsize(3) + null terminator(1)
    EXPECT_EQ(buffer[1], 1);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer(buffer + 4, LongString);
}

TEST_F(StringSerializationDeserializationTest, SerializeFailLenghtFieldToSmall)
{
    sizeStringLengthField = 1;
    string LongString     = "";
    for (uint32_t i = 0; i < 251; i++)
    {
        LongString += "A";
    }
    EXPECT_EQ(serializer.serialize(buffer, 259, &LongString), true);
    // Check length
    EXPECT_EQ(buffer[0], 255); // str.len(251) + bomsize(3) + null terminator(1)

    checkTargetBuffer(buffer + 1, LongString);

    LongString += "A"; // Exceeds 1 byte size
    EXPECT_EQ(serializer.serialize(buffer, 260, &LongString), false);
}

TEST_F(StringSerializationDeserializationTest, DeserializationReveiveBufferToSmall1)
{
    sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 1, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 4, &out_string, &readBytes), false);
}

TEST_F(StringSerializationDeserializationTest, DeserializationReveiveBufferToSmall2)
{
    sizeStringLengthField = 2;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 2, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 5, &out_string, &readBytes), false);
}

TEST_F(StringSerializationDeserializationTest, DeserializationReveiveBufferToSmall4)
{
    sizeStringLengthField = 4;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 4, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &out_string, &readBytes), false);
}

TEST_F(StringSerializationDeserializationTest, DeserializationIncorrectBom)
{
    sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    {
        createReceiveBuffer(buffer + 1, test_string);
        buffer[1] = static_cast<uint8_t>(~buffer[1]);
        EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, &readBytes), false);
    }
    {
        createReceiveBuffer(buffer + 1, test_string);
        buffer[2] = static_cast<uint8_t>(~buffer[2]);
        EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, &readBytes), false);
    }
    {
        createReceiveBuffer(buffer + 1, test_string);
        buffer[3] = static_cast<uint8_t>(~buffer[3]);
        EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, &readBytes), false);
    }
}

TEST_F(StringSerializationDeserializationTest, DeserializationIncompletestring)
{
    sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 1, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 8, &out_string, &readBytes), false);
}

TEST_F(StringSerializationDeserializationTest, DeserializationStringNoNullTermination)
{
    sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;
    createReceiveBuffer(buffer + 1, test_string);

    // Remove null termination
    buffer[8] = static_cast<uint8_t>(~buffer[8]);
    EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, &readBytes), false);
}

TEST_F(StringSerializationDeserializationTest, DeserializationStringOk1)
{
    sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 1, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, &readBytes), true);
    EXPECT_EQ(test_string, out_string);
}

TEST_F(StringSerializationDeserializationTest, DeserializationStringOk2)
{
    sizeStringLengthField = 2;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 2, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 10, &out_string, &readBytes), true);
    EXPECT_EQ(test_string, out_string);
}

TEST_F(StringSerializationDeserializationTest, DeserializationStringOk4)
{
    sizeStringLengthField = 4;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 4, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 12, &out_string, &readBytes), true);
    EXPECT_EQ(test_string, out_string);
}

TEST_F(StringSerializationDeserializationTest, DeserializationLongStringOk4)
{
    sizeStringLengthField = 4;
    string LongString     = "";
    for (uint32_t i = 0; i < 300; i++)
    {
        LongString += "A";
    }

    // Set serialized length
    buffer[0] = 48;
    buffer[1] = 1;

    createReceiveBuffer(buffer + 4, LongString);
    EXPECT_EQ(deserializer.deserialize(buffer, 308, &out_string, &readBytes), true);
    EXPECT_EQ(LongString, out_string);
}

} // namespace testing
} // namespace templates
} // namespace com
