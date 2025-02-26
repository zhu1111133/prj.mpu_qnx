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

///
/// @defgroup CT_Variant_Serialization_Deserialization
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VariantSerializationDeserializationTest
///     :id: TS_CT_Variant_Serialization_Deserialization
///     :status: accepted
///     :tests: SWS_CM_10250, SWS_CM_10251
///
///         **Test Design**
///
///            Test of variant serialization/deserialization
///
///         .. doxygengroup:: Variant_Serialization_Deserialization_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class VariantSerializationDeserializationTest : public ::testing::Test
{
public:
    VariantSerializationDeserializationTest()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        memset(buffer, 0, 512);
    }

    virtual void TearDown() override
    {
    }

    uint32_t getExpectedSerializedSize()
    {
        int expected        = sizeUnionLengthField + sizeUnionTypeField;
        uint32_t actualType = static_cast<uint32_t>(test_variant.index());

        if (actualType == 0)
        {
            expected += 1;
        }
        else if (actualType == 1)
        {
            expected += 4;
        }
        else
        {
            expected += sizeVectorLengthField;
            expected += sizeStringLengthField;
            expected += 3; // String bom
            expected += 4; // String content
            expected += 1; // String null terminator
        }

        return expected;
    }

    void checkSerializedBuffer(uint8_t* buffer)
    {
        uint32_t actualType = buffer[0];
        buffer++;
        if (actualType == 1)
        {
            EXPECT_EQ(buffer[0], 33);
        }
        else if (actualType == 2)
        {
            EXPECT_EQ(buffer[0], 44);
            EXPECT_EQ(buffer[1], 0);
            EXPECT_EQ(buffer[2], 0);
            EXPECT_EQ(buffer[3], 0);
        }
        else
        {
            // Vector length field
            EXPECT_EQ(buffer[0], 12);
            EXPECT_EQ(buffer[1], 0);
            EXPECT_EQ(buffer[2], 0);
            EXPECT_EQ(buffer[3], 0);

            // String length field
            EXPECT_EQ(buffer[4], 8);
            EXPECT_EQ(buffer[5], 0);
            EXPECT_EQ(buffer[6], 0);
            EXPECT_EQ(buffer[7], 0);

            // String bom
            EXPECT_EQ(buffer[8], 239);
            EXPECT_EQ(buffer[9], 187);
            EXPECT_EQ(buffer[10], 191);

            // String content
            EXPECT_EQ(buffer[11], 'T');
            EXPECT_EQ(buffer[12], 'e');
            EXPECT_EQ(buffer[13], 's');
            EXPECT_EQ(buffer[14], 't');

            // Null terminator
            EXPECT_EQ(buffer[15], 0);
        }
    }

    void createDeserializationBuffer(uint8_t* buffer, uint8_t type)
    {
        memset(buffer, 0, 512);

        if (type == 1)
        {
            buffer[0]                        = 1;
            buffer[sizeUnionLengthField]     = type;
            buffer[sizeUnionLengthField + 1] = 33;
        }
        else if (type == 2)
        {
            buffer[0]                        = 4;
            buffer[sizeUnionLengthField]     = type;
            buffer[sizeUnionLengthField + 1] = 44;
            buffer[sizeUnionLengthField + 2] = 0;
            buffer[sizeUnionLengthField + 3] = 0;
            buffer[sizeUnionLengthField + 4] = 0;
        }
        else
        {
            buffer[0] = 16;

            buffer[sizeUnionLengthField] = type;

            // Vector length field
            buffer[sizeUnionLengthField + 1] = 12;
            buffer[sizeUnionLengthField + 2] = 0;
            buffer[sizeUnionLengthField + 3] = 0;
            buffer[sizeUnionLengthField + 4] = 0;

            // String length field
            buffer[sizeUnionLengthField + 5] = 8;
            buffer[sizeUnionLengthField + 6] = 0;
            buffer[sizeUnionLengthField + 7] = 0;
            buffer[sizeUnionLengthField + 8] = 0;

            // String bom
            buffer[sizeUnionLengthField + 9]  = 239;
            buffer[sizeUnionLengthField + 10] = 187;
            buffer[sizeUnionLengthField + 11] = 191;

            // String content
            buffer[sizeUnionLengthField + 12] = 'T';
            buffer[sizeUnionLengthField + 13] = 'e';
            buffer[sizeUnionLengthField + 14] = 's';
            buffer[sizeUnionLengthField + 15] = 't';

            // Null terminator
            buffer[sizeUnionLengthField + 16] = 0;
        }
    }

public:
    Serializer_variantCT serializer;
    Deserializer_variantCT deserializer;

    TestVariant test_variant;

    uint8_t buffer[512];
    uint32_t readBytes;
};

/// @addtogroup Variant_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that computeSerializedSize is done base on the variant.index().**
///
/// **Test Steps**
///
///     #. Call computeSerializedSize.
///     #. Compare the result of computeSerializedSize and the expected value (calculated based on .index()).
///
/// **Expected Result:**
///
///     #. Result of computeSerializedSize and the expected value (calculated based on .index()) is the same.
///
/// @endverbatim
TEST_F(VariantSerializationDeserializationTest, ComputeSerialiedSize1)
{
    sizeUnionLengthField = 1;

    test_variant = (uint8_t)33;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = StringVector({"Test"});
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());
}

TEST_F(VariantSerializationDeserializationTest, ComputeSerialiedSize2)
{
    sizeUnionLengthField = 2;

    test_variant = (uint8_t)33;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = StringVector({"Test"});
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());
}

TEST_F(VariantSerializationDeserializationTest, ComputeSerialiedSize4)
{
    sizeUnionLengthField = 4;

    test_variant = (uint8_t)33;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = StringVector({"Test"});
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());
}

TEST_F(VariantSerializationDeserializationTest, SerializeBufferFailTooSmall)
{
    {
        sizeUnionLengthField = 1;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 1, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 1, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 1, &test_variant), false);
    }

    {
        sizeUnionLengthField = 2;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);
    }

    {
        sizeUnionLengthField = 4;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), false);
    }
}

TEST_F(VariantSerializationDeserializationTest, SerializeBufferFailValue)
{
    {
        sizeUnionLengthField = 1;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);
    }

    {
        sizeUnionLengthField = 2;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), false);
    }

    {
        sizeUnionLengthField = 4;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 5, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 5, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 5, &test_variant), false);
    }
}

/// @addtogroup Variant_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that serialize is done base on the variant.index().**
///
/// **Test Steps**
///
///     #. Call serialize.
///     #. Compare the serialized buffer with expected data.
///
/// **Expected Result:**
///
///     #. The serialized buffer should contain the correct information based on .index().
///
/// @endverbatim
TEST_F(VariantSerializationDeserializationTest, SerializeBufferOk1)
{
    sizeUnionLengthField = 1;
    test_variant         = (uint8_t)33;
    EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), true);
    EXPECT_EQ(buffer[0], 1);
    checkSerializedBuffer(&buffer[1]);

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.serialize(buffer, 6, &test_variant), true);
    EXPECT_EQ(buffer[0], 4);
    checkSerializedBuffer(&buffer[1]);

    test_variant = StringVector({"Test"});
    // Union Length field = 1
    // Union Type field = 1
    // Vector Length field = 4
    // String Length field = 4
    // String bom = 3
    // String content = 4
    // String null terminator = 1
    // Total = 18
    EXPECT_EQ(serializer.serialize(buffer, 18, &test_variant), true);
    EXPECT_EQ(buffer[0], 16);
    checkSerializedBuffer(&buffer[1]);
}

TEST_F(VariantSerializationDeserializationTest, SerializeBufferOk2)
{
    sizeUnionLengthField = 2;
    test_variant         = (uint8_t)33;
    EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), true);
    EXPECT_EQ(buffer[0], 1);
    EXPECT_EQ(buffer[1], 0);
    checkSerializedBuffer(&buffer[2]);

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.serialize(buffer, 7, &test_variant), true);
    EXPECT_EQ(buffer[0], 4);
    EXPECT_EQ(buffer[1], 0);
    checkSerializedBuffer(&buffer[2]);

    test_variant = StringVector({"Test"});
    // Union Length field = 2
    // Union Type field = 1
    // Vector Length field = 4
    // String Length field = 4
    // String bom = 3
    // String content = 4
    // String null terminator = 1
    // Total = 19
    EXPECT_EQ(serializer.serialize(buffer, 19, &test_variant), true);
    EXPECT_EQ(buffer[0], 16);
    EXPECT_EQ(buffer[1], 0);
    checkSerializedBuffer(&buffer[2]);
}

TEST_F(VariantSerializationDeserializationTest, SerializeBufferOk4)
{
    sizeUnionLengthField = 4;
    test_variant         = (uint8_t)33;
    EXPECT_EQ(serializer.serialize(buffer, 6, &test_variant), true);
    EXPECT_EQ(buffer[0], 1);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
    checkSerializedBuffer(&buffer[4]);

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.serialize(buffer, 9, &test_variant), true);
    EXPECT_EQ(buffer[0], 4);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
    checkSerializedBuffer(&buffer[4]);

    test_variant = StringVector({"Test"});
    // Union Length field = 4
    // Union Type field = 1
    // Vector Length field = 4
    // String Length field = 4
    // String bom = 3
    // String content = 4
    // String null terminator = 1
    // Total = 21
    EXPECT_EQ(serializer.serialize(buffer, 21, &test_variant), true);
    EXPECT_EQ(buffer[0], 16);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
    checkSerializedBuffer(&buffer[4]);
}

TEST_F(VariantSerializationDeserializationTest, SerializeBufferFailLenghtFieldToSmall)
{
    sizeUnionLengthField = 1;

    StringVector strVector({""});

    for (uint32_t i = 0; i < 255; i++)
    {
        strVector.back().append("A");
    }

    test_variant.emplace<StringVector>(strVector);
    // Union Length field = 1
    // Union Type field = 1
    // Vector Length field = 4
    // String Length field = 4
    // String bom = 3
    // String content = 255
    // String null terminator = 1
    // Total = 270
    EXPECT_EQ(serializer.serialize(buffer, 270, &test_variant), false);
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferFailTooSmall)
{
    {
        sizeUnionLengthField = 1;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 1, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 1, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 1, &test_variant, &readBytes), false);
    }

    {
        sizeUnionLengthField = 2;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, &readBytes), false);
    }

    {
        sizeUnionLengthField = 4;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, &readBytes), false);
    }
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferFailValue)
{
    {
        sizeUnionLengthField = 1;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, &readBytes), false);
    }

    {
        sizeUnionLengthField = 2;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, &readBytes), false);
    }

    {
        sizeUnionLengthField = 4;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 5, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 5, &test_variant, &readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 5, &test_variant, &readBytes), false);
    }
}

/// @addtogroup Variant_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that deserialization is done base on the variant.index().**
///
/// **Test Steps**
///
///     #. Call deserialize.
///     #. Check the variant to return the correct .index() and the correct data.
///
/// **Expected Result:**
///
///     #. .index() should return the correct value based on the deserialized buffer.
///     #. variat should contain the correct data.
///
/// @endverbatim
TEST_F(VariantSerializationDeserializationTest, DeserializeBufferOk1)
{
    sizeUnionLengthField = 1;

    createDeserializationBuffer(buffer, 1);
    EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 3);
    EXPECT_EQ(test_variant.index(), 0);
    EXPECT_EQ(*test_variant.get<uint8_t>(), 33);

    createDeserializationBuffer(buffer, 2);
    EXPECT_EQ(deserializer.deserialize(buffer, 6, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 6);
    EXPECT_EQ(test_variant.index(), 1);
    EXPECT_EQ(*test_variant.get<uint32_t>(), 44);

    createDeserializationBuffer(buffer, 3);
    EXPECT_EQ(deserializer.deserialize(buffer, 18, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 18);
    EXPECT_EQ(test_variant.index(), 2);
    StringVector strVector = *test_variant.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferOk2)
{
    sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 1);
    EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 4);
    EXPECT_EQ(test_variant.index(), 0);
    EXPECT_EQ(*test_variant.get<uint8_t>(), 33);

    createDeserializationBuffer(buffer, 2);
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 7);
    EXPECT_EQ(test_variant.index(), 1);
    EXPECT_EQ(*test_variant.get<uint32_t>(), 44);

    createDeserializationBuffer(buffer, 3);
    EXPECT_EQ(deserializer.deserialize(buffer, 19, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 19);
    EXPECT_EQ(test_variant.index(), 2);
    StringVector strVector = *test_variant.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferOk4)
{
    sizeUnionLengthField = 4;

    createDeserializationBuffer(buffer, 1);
    EXPECT_EQ(deserializer.deserialize(buffer, 6, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 6);
    EXPECT_EQ(test_variant.index(), 0);
    EXPECT_EQ(*test_variant.get<uint8_t>(), 33);

    createDeserializationBuffer(buffer, 2);
    EXPECT_EQ(deserializer.deserialize(buffer, 9, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 9);
    EXPECT_EQ(test_variant.index(), 1);
    EXPECT_EQ(*test_variant.get<uint32_t>(), 44);

    createDeserializationBuffer(buffer, 3);
    EXPECT_EQ(deserializer.deserialize(buffer, 21, &test_variant, &readBytes), true);
    EXPECT_EQ(readBytes, 21);
    EXPECT_EQ(test_variant.index(), 2);
    StringVector strVector = *test_variant.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferReadMissMatch)
{
    sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 2);
    buffer[0]--;
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, &readBytes), false);
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferInvalidTypeID)
{
    sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 2);

    // Change TypeID
    buffer[2] = static_cast<uint8_t>(~buffer[2]);
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, &readBytes), false);
}

TEST_F(VariantSerializationDeserializationTest, DeserializeBufferNullTypeNotSupported)
{
    sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 2);

    // Change TypeID
    buffer[2] = 0;
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, &readBytes), false);
}

} // namespace testing
} // namespace templates
} // namespace com
