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
/// @file      Vector_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for vectors.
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

// utf-8 BOM definitions
const uint8_t bom0    = 239U;
const uint8_t bom1    = 187U;
const uint8_t bom2    = 191U;
const uint8_t bomSize = 3U;

/// @brief Vector Serialization/Deserialization Component Test
///
/// @page CT_VectorSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Vector_Serialization_Deserialization_CT
///     :id: TS_CT_Vector_Serialization_Deserialization
///     :status: accepted
///     :tests: SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for vectors.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different vector types.
///
///     .. doxygenpage:: CT_VectorSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Vector_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Vector_Serialization_Deserialization_CT()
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
        settings.sizeStringLengthField = 1;
    }

    virtual void TearDown() override
    {
    }

public:
    Serializer_bVectorCT u8Serializer;
    Deserializer_bVectorCT u8Deserializer;

    Serializer_sVectorCT stringSerializer;
    Deserializer_sVectorCT stringDeserializer;

    Serializer_vectorArrayStringCT arrayStringSerializer;
    Deserializer_vectorArrayStringCT arrayStringDeserializer;

    const ara::core::Vector<uint8_t> test_u8Vector                 = {1, 2, 3, 4, 5};
    const ara::core::Vector<string> test_stringVector              = {"one", "two"};
    const ara::core::Vector<ArrayOfStrings> test_arrayStringVector = {{"happy", "day"}};

    ara::core::Vector<uint8_t> test_u8OutVector;
    ara::core::Vector<string> test_stringOutVector;
    ara::core::Vector<ArrayOfStrings> test_arrayStringOutVector;

    uint8_t buffer[512];
    uint32_t readBytes;
};

// clang-format off
/// @page CT_VectorSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================
///     1     Call computeSerializedSize of uint8_t vector and length field size 1.                              The serialized data size is as expected.
///
///     2     Call computeSerializedSize of string vector and length field size 2.                               The serialized data size is as expected.
///
///     3     Call computeSerializedSize of (array of strings) vector and vector length field size 2.            The serialized data size is as expected.
/// ========= ================================================================================================== ========================================
///
/// @endverbatim
/// @}
// clang-format on

namespace computeserialize
{
TEST_F(Vector_Serialization_Deserialization_CT, computeSerializedSize_u8Vector)
{
    settings.sizeVectorLengthField = 1;
    EXPECT_EQ(u8Serializer.computeSerializedSize(&test_u8Vector), 6);
}

TEST_F(Vector_Serialization_Deserialization_CT, computeSerializedSize_string)
{
    settings.sizeVectorLengthField = 2;
    EXPECT_EQ(stringSerializer.computeSerializedSize(&test_stringVector), 18);
}

TEST_F(Vector_Serialization_Deserialization_CT, computeSerializedSize_arrayOfStrings)
{
    settings.sizeVectorLengthField = 2;
    EXPECT_EQ(arrayStringSerializer.computeSerializedSize(&test_arrayStringVector),
              settings.sizeVectorLengthField + settings.sizeArrayLengthField
                  + (settings.sizeStringLengthField + bomSize + sizeof("happy"))
                  + (settings.sizeStringLengthField + bomSize + sizeof("day")));
}
} // namespace computeserialize

// clang-format off
/// @page CT_VectorSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =============================
///     1     Call serializer of uint8_t vector and size 1.                                                      The serializer returns true.
///
///     2     Call serializer of uint8_t vector and size 2.                                                      The serializer returns true.
///
///     3     Call serializer of uint8_t vector and size 4.                                                      The serializer returns true.
///
///     4     Call serializer of uint8_t vector and invalid max size.                                            The serializer returns false.
///
///     5     Call serializer of uint8_t vector and invalid total written.                                       The serializer returns false.
///
///     6     Call serializer of string vector and size 4.                                                       The serializer returns true.
///
///     7     Call serializer of string vector and invalid max size.                                             The serializer returns false.
///
///     8     Call serializer of string vector and invalid total written.                                        The serializer returns false.
///
///     9     Call serializer of string vector and invalid string length field.                                  The serializer returns false.
///
///     10    Call serializer of string vector and invalid length field.                                         The serializer returns false.
///
///     11    Call serializer of (array of strings) vector and size 4.                                           The serializer returns true.
///
///     12    Call serializer of (array of strings) vector and invalid max size.                                 The serializer returns false.
///
///     13    Call serializer of (array of strings) vector and invalid total written.                            The serializer returns false.
///
///     14    Call serializer of (array of strings) vector and invalid string length field.                      The serializer returns false.
///
///     15    Call serializer of (array of strings) vector and invalid length field.                             The serializer returns false.
/// ========= ================================================================================================== =============================
///
/// @endverbatim
/// @}
// clang-format on
namespace serialize
{
TEST_F(Vector_Serialization_Deserialization_CT, serialized_u8Vector_OK)
{
    settings.sizeVectorLengthField = 1;
    EXPECT_EQ(u8Serializer.serialize(buffer, sizeof(buffer), &test_u8Vector), true);

    // Check length
    EXPECT_EQ(buffer[0], 5);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_u8VectorSize2_OK)
{
    settings.sizeVectorLengthField = 2;
    EXPECT_EQ(u8Serializer.serialize(buffer, sizeof(buffer), &test_u8Vector), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], 5);
    EXPECT_EQ(buffer[1], 0);

    // check value first element
    EXPECT_EQ(buffer[2], 1);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_u8VectorSize4_OK)
{
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(u8Serializer.serialize(buffer, sizeof(buffer), &test_u8Vector), true);

    // Check vector length
    EXPECT_EQ(buffer[0], 5);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    // check value second element
    EXPECT_EQ(buffer[5], 2);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_u8VectorMaxSize_NOK)
{
    settings.sizeVectorLengthField = 4;
    uint32_t maxsize               = 3;
    EXPECT_EQ(u8Serializer.serialize(buffer, maxsize, &test_u8Vector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_u8VectorTotalWrite_NOK)
{
    settings.sizeVectorLengthField = 4;
    uint32_t maxsize               = 8;
    EXPECT_EQ(u8Serializer.serialize(buffer, maxsize, &test_u8Vector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_stringVector_OK)
{
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(stringSerializer.serialize(buffer, sizeof(buffer), &test_stringVector), true);

    // Check vector length
    EXPECT_EQ(buffer[0], 16);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    // Check first element serialized
    string str((const char*)buffer + 8, sizeof("one") - 1);
    EXPECT_EQ(str, "one");

    // Check second element serialized
    string str2((const char*)buffer + settings.sizeVectorLengthField
                    + (settings.sizeStringLengthField + bomSize + sizeof("one"))
                    + (settings.sizeStringLengthField + bomSize),
                sizeof("two") - 1);
    EXPECT_EQ(str2, "two");
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_stringVectorMaxSize_NOK)
{
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(stringSerializer.serialize(buffer, (settings.sizeVectorLengthField - 1), &test_stringVector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_stringVectorTotalWritten_NOK)
{
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(stringSerializer.serialize(buffer, 5, &test_stringVector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_stringVectorSerialized_NOK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeStringLengthField = 0;
    // String length will not fit in a lengthField of 0, and serialize will fail
    EXPECT_EQ(stringSerializer.serialize(buffer, sizeof(buffer), &test_stringVector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_stringLengthTooSmall_NOK)
{
    settings.sizeVectorLengthField = 1;
    ara::core::Vector<string> test_stringSmall;
    for (uint32_t i = 0; i < 43; i++)
    {
        test_stringSmall.push_back("A");
    }

    EXPECT_EQ(stringSerializer.serialize(buffer, 300, &test_stringSmall), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_arrayStringVector_OK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;
    settings.sizeStringLengthField = 1;
    EXPECT_EQ(arrayStringSerializer.serialize(buffer, sizeof(buffer), &test_arrayStringVector), true);

    // Check vector length
    EXPECT_EQ(buffer[0], 22);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    // Check array length
    EXPECT_EQ(buffer[4], 18);
    EXPECT_EQ(buffer[5], 0);
    EXPECT_EQ(buffer[6], 0);
    EXPECT_EQ(buffer[7], 0);

    // Check first element serialized
    string str((const char*)buffer + settings.sizeVectorLengthField + settings.sizeArrayLengthField
                   + (settings.sizeStringLengthField + bomSize),
               sizeof("happy") - 1);
    EXPECT_EQ(str, "happy");
    // Check second element serialized
    string str2((const char*)buffer + settings.sizeVectorLengthField + settings.sizeArrayLengthField
                    + (settings.sizeStringLengthField + bomSize + sizeof("happy"))
                    + (settings.sizeStringLengthField + bomSize),
                sizeof("day") - 1);
    EXPECT_EQ(str2, "day");
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_arrayStringVectorMaxSize_NOK)
{
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(arrayStringSerializer.serialize(buffer, (settings.sizeVectorLengthField - 1), &test_arrayStringVector),
              false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_arrayStringVectorTotalWritten_NOK)
{
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(arrayStringSerializer.serialize(buffer, 5, &test_arrayStringVector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_arrayStringVectorSerialized_NOK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;
    settings.sizeStringLengthField = 0;
    // String length will not fit in a string lengthField of 0, and serialize will fail
    EXPECT_EQ(arrayStringSerializer.serialize(buffer, sizeof(buffer), &test_arrayStringVector), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, serialized_arrayStringVectorLengthTooSmall_NOK)
{
    settings.sizeVectorLengthField = 1;
    settings.sizeArrayLengthField  = 1;
    ara::core::Vector<ArrayOfStrings> test_arrayStringSmall;
    for (uint32_t i = 0; i < 43; i++)
    {
        test_arrayStringSmall.push_back({"A", "BC"});
    }

    EXPECT_EQ(arrayStringSerializer.serialize(buffer, 300, &test_arrayStringSmall), false);
}
} // namespace serialize

// clang-format off
/// @page CT_VectorSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ===============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ===============================
///     1     Call deserializer of uint8_t vector and size 4.                                                    The deserializer returns true.
///
///     2     Call deserializer of uint8_t vector and invalid length field.                                      The deserializer returns false.
///
///     3     Call deserializer of uint8_t vector and invalid vector length.                                     The deserializer returns false.
///
///     4     Call deserializer of string vector and size 4.                                                     The deserializer returns true.
///
///     5     Call deserializer of string vector and invalid vector length.                                      The deserializer returns false.
///
///     6     Call deserializer of string vector and invalid read length.                                        The deserializer returns false.
///
///     7     Call deserializer of string vector with deserialization failure.                                   The deserializer returns false.
///
///     8     Call deserializer of string vector and invalid buffer.                                             The deserializer returns false.
///
///     9     Call deserializer of (array of strings) vector and size 4.                                         The deserializer returns true.
///
///     10    Call deserializer of (array of strings) vector and invalid vector length.                          The deserializer returns false.
///
///     11    Call deserializer of (array of strings) vector and invalid read length.                            The deserializer returns false.
///
///     12    Call deserializer of (array of strings) vector with deserialization failure.                       The deserializer returns false.
///
///     13    Call deserializer of (array of strings) vector and invalid buffer.                                 The deserializer returns false.
/// ========= ================================================================================================== ===============================
///
/// @endverbatim
/// @}
// clang-format on
namespace deserialize
{
TEST_F(Vector_Serialization_Deserialization_CT, deserialize_u8VectorSize4_OK)
{
    // Deserialize buffer of  size 2 values {1, 2}
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[6]    = {2, 0, 0, 0, 1, 2};

    EXPECT_EQ(u8Deserializer.deserialize(testBuffer, sizeof(testBuffer), &test_u8OutVector, readBytes), true);

    ara::core::Vector<uint8_t> checkValues = {1, 2};
    EXPECT_EQ(test_u8OutVector, checkValues);

    EXPECT_EQ(readBytes, 6);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_u8VectorSize4Length_NOK)
{
    // Deserialize buffer of  size 2 values {1, 2} with wrong length
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[6]    = {2, 0, 0, 0, 1, 2};

    EXPECT_EQ(u8Deserializer.deserialize(testBuffer, 2, &test_u8OutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_u8VectorSize4VectorLength_NOK)
{
    // Deserialize buffer of  size 2 values {1, 2} with wrong vector length
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[6]    = {3, 0, 0, 0, 1, 2};

    EXPECT_EQ(u8Deserializer.deserialize(testBuffer, sizeof(testBuffer), &test_u8OutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_stringVectorSize4_OK)
{
    // Deserialize buffer of  size 1,  value {"one"}
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[20]   = {16,  0, 0, 0,    7,    bom0, bom1, bom2, 'o', 'n',
                                      'e', 0, 7, bom0, bom1, bom2, 't',  'w',  'o', 0};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, readBytes), true);

    EXPECT_EQ(test_stringOutVector.at(0), "one");
    EXPECT_EQ(test_stringOutVector.at(1), "two");
    EXPECT_EQ(readBytes, 20);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_stringVectorLength_NOK)
{
    settings.sizeVectorLengthField = 4;

    EXPECT_EQ(stringDeserializer.deserialize(buffer, 2, &test_stringOutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_stringVectorReadLength_NOK)
{
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[13]   = {8, 0, 0, 0, 8, bom0, bom1, bom2, 'o', 'n', 'e', '?', 0};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_stringVectorStringDeserialization_NOK)
{
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[12]   = {8, 0, 0, 0, 7, bom0, bom1, bom2 + 1, 'o', 'n', 'e', 0};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_stringVectorLengthBuffer_NOK)
{
    settings.sizeVectorLengthField = 4;
    const uint8_t testBuffer[5]    = {4, 0, 0, 0, 5};

    EXPECT_EQ(stringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_stringOutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_arrayStringVectorSize4_OK)
{
    // Deserialize buffer of  size 1,  value {"one"}
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;
    const uint8_t testBuffer[26]   = {22,  0,   0,   0,   18, 0, 0,    0,    9,    bom0, bom1, bom2, 'h',
                                      'a', 'p', 'p', 'y', 0,  7, bom0, bom1, bom2, 'd',  'a',  'y',  0};

    EXPECT_EQ(arrayStringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_arrayStringOutVector, readBytes),
              true);

    EXPECT_EQ(test_arrayStringOutVector[0][0], "happy");
    EXPECT_EQ(test_arrayStringOutVector[0][1], "day");
    EXPECT_EQ(readBytes, 26);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_arrayStringVectorLength_NOK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;

    EXPECT_EQ(arrayStringDeserializer.deserialize(buffer, 2, &test_arrayStringOutVector, readBytes), false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_arrayStringVectorReadLength_NOK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;

    const uint8_t testBuffer[26] = {8,   0,   0,   0,   18, 0, 0,    0,    9,    bom0, bom1, bom2, 'h',
                                    'a', 'p', 'p', 'y', 0,  7, bom0, bom1, bom2, 'd',  'a',  'y',  0};

    EXPECT_EQ(arrayStringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_arrayStringOutVector, readBytes),
              false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_arrayStringVectorStringDeserialization_NOK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;

    const uint8_t testBuffer[26] = {22,  0,   0,   0,   18, 0, 0,    0,    9,    bom0, bom1, bom2 + 1, 'h',
                                    'a', 'p', 'p', 'y', 0,  7, bom0, bom1, bom2, 'd',  'a',  'y',      0};

    EXPECT_EQ(arrayStringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_arrayStringOutVector, readBytes),
              false);
}

TEST_F(Vector_Serialization_Deserialization_CT, deserialize_arrayStringVectorLengthBuffer_NOK)
{
    settings.sizeVectorLengthField = 4;
    settings.sizeArrayLengthField  = 4;
    const uint8_t testBuffer[5]    = {4, 0, 0, 0, 5};

    EXPECT_EQ(arrayStringDeserializer.deserialize(testBuffer, sizeof(testBuffer), &test_arrayStringOutVector, readBytes),
              false);
}
} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
