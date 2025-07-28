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
/// @file      String_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for strings.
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

/// @brief String Serialization/Deserialization Component Test
///
/// @page CT_StringSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: String_Serialization_Deserialization_CT
///     :id: TS_CT_String_Serialization_Deserialization
///     :status: accepted
///     :tests: SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for strings.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different strings sizes.
///
///     .. doxygenpage:: CT_StringSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class String_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    String_Serialization_Deserialization_CT()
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

// clang-format off
/// @page CT_StringSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================
///     1     Call computeSerializedSize of string and length field size 1.                                      The serialized data size is as expected.
///
///     2     Call computeSerializedSize of string and length field size 2.                                      The serialized data size is as expected.
///
///     3     Call computeSerializedSize of string and length field size 4.                                      The serialized data size is as expected.
/// ========= ================================================================================================== ========================================
///
/// @endverbatim
/// @}
// clang-format on

namespace computeserialize
{
TEST_F(String_Serialization_Deserialization_CT, ComputeSerializedSize1)
{
    settings.sizeStringLengthField = 1;
    EXPECT_EQ(serializer.computeSerializedSize(&test_string), 9);
}

TEST_F(String_Serialization_Deserialization_CT, ComputeSerializedSize2)
{
    settings.sizeStringLengthField = 2;
    EXPECT_EQ(serializer.computeSerializedSize(&test_string), 10);
}

TEST_F(String_Serialization_Deserialization_CT, ComputeSerializedSize4)
{
    settings.sizeStringLengthField = 4;
    EXPECT_EQ(serializer.computeSerializedSize(&test_string), 12);
}
} // namespace computeserialize

// clang-format off
/// @page CT_StringSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =============================
///     1     Call serializer of string and invalid target buffer.                                               The serializer returns false.
///
///     2     Call serializer of string and length field size 1.                                                 The serializer returns true.
///
///     3     Call serializer of string and length field size 2.                                                 The serializer returns true.
///
///     4     Call serializer of string and length field size 4.                                                 The serializer returns true.
///
///     5     Call serializer of long string and length field size 4.                                            The serializer returns true.
///
///     6     Call serializer of string and invalid length field size.                                           The serializer returns false.
/// ========= ================================================================================================== =============================
///
/// @endverbatim
/// @}
// clang-format on

namespace serialize
{
TEST_F(String_Serialization_Deserialization_CT, SerializeSmallerTargetBuff)
{
    settings.sizeStringLengthField = 4;
    EXPECT_EQ(serializer.serialize(buffer, 11, &test_string), false);
}

TEST_F(String_Serialization_Deserialization_CT, SerializeOKStringLengthField1)
{
    settings.sizeStringLengthField = 1;
    EXPECT_EQ(serializer.serialize(buffer, 9, &test_string), true);
    // Check length
    EXPECT_EQ(buffer[0], 8); // str.len(4) + bomsize(3) + null terminator(1)

    checkTargetBuffer(buffer + 1, test_string);
}

TEST_F(String_Serialization_Deserialization_CT, SerializeOKStringLengthField2)
{
    settings.sizeStringLengthField = 2;
    EXPECT_EQ(serializer.serialize(buffer, 10, &test_string), true);
    // Check length
    EXPECT_EQ(buffer[0], 8); // str.len(4) + bomsize(3) + null terminator(1)
    EXPECT_EQ(buffer[1], 0);

    checkTargetBuffer(buffer + 2, test_string);
}

TEST_F(String_Serialization_Deserialization_CT, SerializeOKStringLengthField4)
{
    settings.sizeStringLengthField = 4;
    string str                     = "TEST";
    EXPECT_EQ(serializer.serialize(buffer, 12, &test_string), true);
    // Check length
    EXPECT_EQ(buffer[0], 8); // str.len(4) + bomsize(3) + null terminator(1)
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkTargetBuffer(buffer + 4, str);
}

TEST_F(String_Serialization_Deserialization_CT, SerializeOKLongStringLengthField4)
{
    settings.sizeStringLengthField = 4;
    string LongString              = "";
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

TEST_F(String_Serialization_Deserialization_CT, SerializeFailLengthFieldTooSmall)
{
    settings.sizeStringLengthField = 1;
    string LongString              = "";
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
} // namespace serialize

// clang-format off
/// @page CT_StringSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ===============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ===============================
///     1     Call deserializer of string and invalid length field.                                              The deserializer returns false.
///
///     2     Call deserializer of string and invalid length field.                                              The deserializer returns false.
///
///     3     Call deserializer of string and invalid length field.                                              The deserializer returns false.
///
///     4     Call deserializer of string and invalid bom size.                                                  The deserializer returns false.
///
///     5     Call deserializer of string and incomplete string.                                                 The deserializer returns false.
///
///     6     Call deserializer of string and invalid string end.                                                The deserializer returns false.
///
///     7     Call deserializer of string length field smaller than bom size + termination size.                 The deserializer returns false.
///
///     8     Call deserializer of string and length field size 1.                                               The deserializer returns true.
///
///     9     Call deserializer of string and length field size 2.                                               The deserializer returns true.
///
///     10    Call deserializer of string and length field size 4.                                               The deserializer returns true.
///
///     11    Call deserializer of long string and length field size 4.                                          The deserializer returns true.
/// ========= ================================================================================================== ===============================
///
/// @endverbatim
/// @}
// clang-format on

namespace deserialize
{
TEST_F(String_Serialization_Deserialization_CT, DeserializationReceiveBufferTooSmall1)
{
    settings.sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 1, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 4, &out_string, readBytes), false);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationReceiveBufferTooSmall2)
{
    settings.sizeStringLengthField = 2;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 2, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 5, &out_string, readBytes), false);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationReceiveBufferTooSmall4)
{
    settings.sizeStringLengthField = 4;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 4, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 7, &out_string, readBytes), false);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationIncorrectBom)
{
    settings.sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    {
        createReceiveBuffer(buffer + 1, test_string);
        buffer[1] = static_cast<uint8_t>(~buffer[1]);
        EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, readBytes), false);
    }
    {
        createReceiveBuffer(buffer + 1, test_string);
        buffer[2] = static_cast<uint8_t>(~buffer[2]);
        EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, readBytes), false);
    }
    {
        createReceiveBuffer(buffer + 1, test_string);
        buffer[3] = static_cast<uint8_t>(~buffer[3]);
        EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, readBytes), false);
    }
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationIncompletestring)
{
    settings.sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 1, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 8, &out_string, readBytes), false);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationStringNoNullTermination)
{
    settings.sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;
    createReceiveBuffer(buffer + 1, test_string);

    // Remove null termination
    buffer[8] = static_cast<uint8_t>(~buffer[8]);
    EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, readBytes), false);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationStringLengthFieldSmallerThanBomAndTermination)
{
    settings.sizeStringLengthField = 4;
    string LongString              = "";
    for (uint32_t i = 0; i < 124; i++)
    {
        LongString += "H";
    }

    // Set serialized length that is smaller than 4byte(Bom+Termination)
    buffer[0] = 0x03U;

    createReceiveBuffer(buffer + 4, LongString);
    EXPECT_EQ(deserializer.deserialize(buffer, 132, &out_string, readBytes), false);
    EXPECT_NE(LongString, out_string);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationStringOk1)
{
    settings.sizeStringLengthField = 1;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 1, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 9, &out_string, readBytes), true);
    EXPECT_EQ(test_string, out_string);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationStringOk2)
{
    settings.sizeStringLengthField = 2;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 2, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 10, &out_string, readBytes), true);
    EXPECT_EQ(test_string, out_string);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationStringOk4)
{
    settings.sizeStringLengthField = 4;
    // Set serialized length
    buffer[0] = 8;

    createReceiveBuffer(buffer + 4, test_string);
    EXPECT_EQ(deserializer.deserialize(buffer, 12, &out_string, readBytes), true);
    EXPECT_EQ(test_string, out_string);
}

TEST_F(String_Serialization_Deserialization_CT, DeserializationLongStringOk4)
{
    settings.sizeStringLengthField = 4;
    string LongString              = "";
    for (uint32_t i = 0; i < 300; i++)
    {
        LongString += "A";
    }

    // Set serialized length
    buffer[0] = 48;
    buffer[1] = 1;

    createReceiveBuffer(buffer + 4, LongString);
    EXPECT_EQ(deserializer.deserialize(buffer, 308, &out_string, readBytes), true);
    EXPECT_EQ(LongString, out_string);
}
} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
