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
/// @file      Variant_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for variants.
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

/// @brief Variant Serialization/Deserialization Component Test
///
/// @page CT_VariantSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Variant_Serialization_Deserialization_CT
///     :id: TS_CT_Variant_Serialization_Deserialization
///     :status: accepted
///     :tests: SWS_CM_EXT_10251_1, SC_COM_GEN_SERIALIZERS, SWS_CM_EXT_10088_1, SWS_CM_EXT_10226_1, SWS_CM_EXT_10098_1
///     :tags: test_equi_class, test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for variants.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different variant types.
///
///     .. doxygenpage:: CT_VariantSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Variant_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Variant_Serialization_Deserialization_CT()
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
        int expected        = settings.sizeUnionLengthField + sizeUnionTypeField;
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
            expected += settings.sizeVectorLengthField;
            expected += settings.sizeStringLengthField;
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
            buffer[0]                                 = 1;
            buffer[settings.sizeUnionLengthField]     = type;
            buffer[settings.sizeUnionLengthField + 1] = 33;
        }
        else if (type == 2)
        {
            buffer[0]                                 = 4;
            buffer[settings.sizeUnionLengthField]     = type;
            buffer[settings.sizeUnionLengthField + 1] = 44;
            buffer[settings.sizeUnionLengthField + 2] = 0;
            buffer[settings.sizeUnionLengthField + 3] = 0;
            buffer[settings.sizeUnionLengthField + 4] = 0;
        }
        else
        {
            buffer[0] = 16;

            buffer[settings.sizeUnionLengthField] = type;

            // Vector length field
            buffer[settings.sizeUnionLengthField + 1] = 12;
            buffer[settings.sizeUnionLengthField + 2] = 0;
            buffer[settings.sizeUnionLengthField + 3] = 0;
            buffer[settings.sizeUnionLengthField + 4] = 0;

            // String length field
            buffer[settings.sizeUnionLengthField + 5] = 8;
            buffer[settings.sizeUnionLengthField + 6] = 0;
            buffer[settings.sizeUnionLengthField + 7] = 0;
            buffer[settings.sizeUnionLengthField + 8] = 0;

            // String bom
            buffer[settings.sizeUnionLengthField + 9]  = 239;
            buffer[settings.sizeUnionLengthField + 10] = 187;
            buffer[settings.sizeUnionLengthField + 11] = 191;

            // String content
            buffer[settings.sizeUnionLengthField + 12] = 'T';
            buffer[settings.sizeUnionLengthField + 13] = 'e';
            buffer[settings.sizeUnionLengthField + 14] = 's';
            buffer[settings.sizeUnionLengthField + 15] = 't';

            // Null terminator
            buffer[settings.sizeUnionLengthField + 16] = 0;
        }
    }

public:
    Serializer_variantCT serializer;
    Deserializer_variantCT deserializer;

    TestVariant test_variant;

    uint8_t buffer[512];
    uint32_t readBytes;
};

// clang-format off
/// @page CT_VariantSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================
///     1     Call computeSerializedSize based on the variant.index() of size 1.                                 The serialized data size is as expected.
///
///     2     Call computeSerializedSize based on the variant.index() of size 2.                                 The serialized data size is as expected.
///
///     3     Call computeSerializedSize based on the variant.index() of size 4.                                 The serialized data size is as expected.
/// ========= ================================================================================================== ========================================
///
/// @endverbatim
/// @}
// clang-format on

namespace computeserialize
{
TEST_F(Variant_Serialization_Deserialization_CT, ComputeSerializedSize1)
{
    settings.sizeUnionLengthField = 1;

    test_variant = (uint8_t)33;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = StringVector({"Test"});
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());
}

TEST_F(Variant_Serialization_Deserialization_CT, ComputeSerializedSize2)
{
    settings.sizeUnionLengthField = 2;

    test_variant = (uint8_t)33;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = StringVector({"Test"});
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());
}

TEST_F(Variant_Serialization_Deserialization_CT, ComputeSerializedSize4)
{
    settings.sizeUnionLengthField = 4;

    test_variant = (uint8_t)33;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = (uint32_t)44;
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());

    test_variant = StringVector({"Test"});
    EXPECT_EQ(serializer.computeSerializedSize(&test_variant), getExpectedSerializedSize());
}
} // namespace computeserialize

// clang-format off
/// @page CT_VariantSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =============================
///     1     Call serializer based on the variant.index() with invalid buffer.                                  The serializer returns false.
///
///     2     Call serializer based on the variant.index() with invalid value.                                   The serializer returns false.
///
///     3     Call serializer based on the variant.index() of size 1.                                            The serializer returns true.
///
///     4     Call serializer based on the variant.index() of size 2.                                            The serializer returns true.
///
///     5     Call serializer based on the variant.index() of size 4.                                            The serializer returns true.
///
///     6     Call serializer based on the variant.index() with invalid length field.                            The serializer returns false.
/// ========= ================================================================================================== =============================
///
/// @endverbatim
/// @}
// clang-format on
namespace serialize
{
TEST_F(Variant_Serialization_Deserialization_CT, SerializeBufferFailTooSmall)
{
    {
        settings.sizeUnionLengthField = 1;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 1, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 1, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 1, &test_variant), false);
    }

    {
        settings.sizeUnionLengthField = 2;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);
    }

    {
        settings.sizeUnionLengthField = 4;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 4, &test_variant), false);
    }
}

TEST_F(Variant_Serialization_Deserialization_CT, SerializeBufferFailValue)
{
    {
        settings.sizeUnionLengthField = 1;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 2, &test_variant), false);
    }

    {
        settings.sizeUnionLengthField = 2;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 3, &test_variant), false);
    }

    {
        settings.sizeUnionLengthField = 4;

        test_variant = (uint8_t)33;
        EXPECT_EQ(serializer.serialize(buffer, 5, &test_variant), false);

        test_variant = (uint32_t)44;
        EXPECT_EQ(serializer.serialize(buffer, 5, &test_variant), false);

        test_variant = StringVector({"Test"});
        EXPECT_EQ(serializer.serialize(buffer, 5, &test_variant), false);
    }
}

TEST_F(Variant_Serialization_Deserialization_CT, SerializeBufferOk1)
{
    settings.sizeUnionLengthField = 1;
    test_variant                  = (uint8_t)33;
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

TEST_F(Variant_Serialization_Deserialization_CT, SerializeBufferOk2)
{
    settings.sizeUnionLengthField = 2;
    test_variant                  = (uint8_t)33;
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

TEST_F(Variant_Serialization_Deserialization_CT, SerializeBufferOk4)
{
    settings.sizeUnionLengthField = 4;
    test_variant                  = (uint8_t)33;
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

TEST_F(Variant_Serialization_Deserialization_CT, SerializeBufferFailLenghtFieldTooSmall)
{
    settings.sizeUnionLengthField = 1;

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
} // namespace serialize

// clang-format off
/// @page CT_VariantSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ===============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ===============================
///     1     Call deserializer based on the variant.index() with invalid buffer.                                The deserializer returns false.
///
///     2     Call deserializer based on the variant.index() with invalid value.                                 The deserializer returns false.
///
///     3     Call deserializer based on the variant.index() of size 1.                                          The deserializer returns true.
///
///     4     Call deserializer based on the variant.index() of size 2.                                          The deserializer returns true.
///
///     5     Call deserializer based on the variant.index() of size 4.                                          The deserializer returns true.
///
///     6     Call deserializer based on the variant.index() with read mismatch.                                 The deserializer returns false.
/// 
///     7     Call deserializer based on the variant.index() with invalid type id.                               The deserializer returns false.
///
///     8     Call deserializer based on the variant.index() with null type.                                     The deserializer returns false.
/// ========= ================================================================================================== ===============================
///
/// @endverbatim
/// @}
// clang-format on
namespace deserialize
{
TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferFailTooSmall)
{
    {
        settings.sizeUnionLengthField = 1;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 1, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 1, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 1, &test_variant, readBytes), false);
    }

    {
        settings.sizeUnionLengthField = 2;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, readBytes), false);
    }

    {
        settings.sizeUnionLengthField = 4;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, readBytes), false);
    }
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferFailValue)
{
    {
        settings.sizeUnionLengthField = 1;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 2, &test_variant, readBytes), false);
    }

    {
        settings.sizeUnionLengthField = 2;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, readBytes), false);
    }

    {
        settings.sizeUnionLengthField = 4;

        createDeserializationBuffer(buffer, 1);
        EXPECT_EQ(deserializer.deserialize(buffer, 5, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 2);
        EXPECT_EQ(deserializer.deserialize(buffer, 5, &test_variant, readBytes), false);

        createDeserializationBuffer(buffer, 3);
        EXPECT_EQ(deserializer.deserialize(buffer, 5, &test_variant, readBytes), false);
    }
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferOk1)
{
    settings.sizeUnionLengthField = 1;

    createDeserializationBuffer(buffer, 1);
    EXPECT_EQ(deserializer.deserialize(buffer, 3, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 3);
    EXPECT_EQ(test_variant.index(), 0);
    EXPECT_EQ(*test_variant.get<uint8_t>(), 33);

    createDeserializationBuffer(buffer, 2);
    EXPECT_EQ(deserializer.deserialize(buffer, 6, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 6);
    EXPECT_EQ(test_variant.index(), 1);
    EXPECT_EQ(*test_variant.get<uint32_t>(), 44);

    createDeserializationBuffer(buffer, 3);
    EXPECT_EQ(deserializer.deserialize(buffer, 18, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 18);
    EXPECT_EQ(test_variant.index(), 2);
    StringVector strVector = *test_variant.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferOk2)
{
    settings.sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 1);
    EXPECT_EQ(deserializer.deserialize(buffer, 4, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 4);
    EXPECT_EQ(test_variant.index(), 0);
    EXPECT_EQ(*test_variant.get<uint8_t>(), 33);

    createDeserializationBuffer(buffer, 2);
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 7);
    EXPECT_EQ(test_variant.index(), 1);
    EXPECT_EQ(*test_variant.get<uint32_t>(), 44);

    createDeserializationBuffer(buffer, 3);
    EXPECT_EQ(deserializer.deserialize(buffer, 19, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 19);
    EXPECT_EQ(test_variant.index(), 2);
    StringVector strVector = *test_variant.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferOk4)
{
    settings.sizeUnionLengthField = 4;

    createDeserializationBuffer(buffer, 1);
    EXPECT_EQ(deserializer.deserialize(buffer, 6, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 6);
    EXPECT_EQ(test_variant.index(), 0);
    EXPECT_EQ(*test_variant.get<uint8_t>(), 33);

    createDeserializationBuffer(buffer, 2);
    EXPECT_EQ(deserializer.deserialize(buffer, 9, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 9);
    EXPECT_EQ(test_variant.index(), 1);
    EXPECT_EQ(*test_variant.get<uint32_t>(), 44);

    createDeserializationBuffer(buffer, 3);
    EXPECT_EQ(deserializer.deserialize(buffer, 21, &test_variant, readBytes), true);
    EXPECT_EQ(readBytes, 21);
    EXPECT_EQ(test_variant.index(), 2);
    StringVector strVector = *test_variant.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferReadMismatch)
{
    settings.sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 2);
    buffer[0]--;
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, readBytes), false);
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferInvalidTypeID)
{
    settings.sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 2);

    // Change TypeID
    buffer[2] = static_cast<uint8_t>(~buffer[2]);
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, readBytes), false);
}

TEST_F(Variant_Serialization_Deserialization_CT, DeserializeBufferNullTypeNotSupported)
{
    settings.sizeUnionLengthField = 2;

    createDeserializationBuffer(buffer, 2);

    // Change TypeID
    buffer[2] = 0;
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &test_variant, readBytes), false);
}
} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
