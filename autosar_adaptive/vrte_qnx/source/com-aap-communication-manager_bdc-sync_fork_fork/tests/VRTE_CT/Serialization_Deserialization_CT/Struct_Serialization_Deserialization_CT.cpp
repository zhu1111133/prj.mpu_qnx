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
/// @file      Struct_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for structs.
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

/// @brief Struct Serialization/Deserialization Component Test
///
/// @page CT_StructSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Struct_Serialization_Deserialization_CT
///     :id: TS_CT_Struct_Serialization_Deserialization
///     :status: accepted
///     :tests: PRS_SOMEIP_00938__COM, SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for structs.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different struct types.
///
///     .. doxygenpage:: CT_StructSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Struct_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Struct_Serialization_Deserialization_CT()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        settings.sizeStringLengthField = 4;
        memset(buffer, 0, 512);
        readBytes              = 0;
        test_simpleStruct.Data = 33;
        createComplexSerializerStruct(1);
    }

    virtual void TearDown() override
    {
    }

    void createComplexSerializerStruct(uint32_t amountOfCharacters)
    {
        test_complexStruct.Data.clear();
        string test_string;
        for (uint32_t i = 0; i < amountOfCharacters; i++)
        {
            test_string += "A";
        }

        test_complexStruct.Data.push_back(test_string);
    }

    void createComplexDeserializerBuffer(uint8_t* buffer)
    {
        // Vector length field
        buffer[0] = 9;
        buffer[1] = 0;
        buffer[2] = 0;
        buffer[3] = 0;

        // String length field
        buffer[4] = 5;
        buffer[5] = 0;
        buffer[6] = 0;
        buffer[7] = 0;

        // String bom
        buffer[8]  = 239;
        buffer[9]  = 187;
        buffer[10] = 191;

        // String content
        buffer[11] = 'A';

        // Null terminator
        buffer[12] = 0;
    }

    void checkComplexStructSerialization(uint8_t* buffer)
    {
        // Vector length field
        EXPECT_EQ(buffer[0], 9);
        EXPECT_EQ(buffer[1], 0);
        EXPECT_EQ(buffer[2], 0);
        EXPECT_EQ(buffer[3], 0);

        // String length field
        EXPECT_EQ(buffer[4], 5);
        EXPECT_EQ(buffer[5], 0);
        EXPECT_EQ(buffer[6], 0);
        EXPECT_EQ(buffer[7], 0);

        // String bom
        EXPECT_EQ(buffer[8], 239);
        EXPECT_EQ(buffer[9], 187);
        EXPECT_EQ(buffer[10], 191);

        // String content
        EXPECT_EQ(buffer[11], 'A');

        // Null terminator
        EXPECT_EQ(buffer[12], 0);
    }

public:
    Serializer_simpleStructCT serializerSimple;
    Deserializer_simpleStructCT deserializerSimple;
    Serializer_complexStructCT serializerComplex;
    Deserializer_complexStructCT deserializerComplex;
    Serializer_emptyStructCT serializerEmpty;
    Deserializer_emptyStructCT deserializerEmpty;

    testnamespace::simpleStruct test_simpleStruct;
    complexStruct test_complexStruct;
    emptyStruct test_emptyStruct;
    uint8_t buffer[512];
    uint32_t readBytes;
};

// clang-format off
/// @page CT_StructSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================
///     1     Call computeSerializedSize of struct and length field size 0.                                      The serialized data size is as expected.
///
///     2     Call computeSerializedSize of struct and length field size 1.                                      The serialized data size is as expected.
///
///     3     Call computeSerializedSize of struct and length field size 2.                                      The serialized data size is as expected.
///
///     4     Call computeSerializedSize of struct and length field size 4.                                      The serialized data size is as expected.
/// ========= ================================================================================================== ========================================
///
/// @endverbatim
/// @}
// clang-format on
namespace computeserialize
{
TEST_F(Struct_Serialization_Deserialization_CT, ComputeSerializedSize0)
{
    settings.sizeStructLengthField = 0;
    EXPECT_EQ(serializerSimple.computeSerializedSize(&test_simpleStruct), 1);

    EXPECT_EQ(serializerEmpty.computeSerializedSize(&test_emptyStruct), 0);

    // Size of struct lenght = 0
    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 13
    EXPECT_EQ(serializerComplex.computeSerializedSize(&test_complexStruct), 13);
}

TEST_F(Struct_Serialization_Deserialization_CT, ComputeSerializedSize1)
{
    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerSimple.computeSerializedSize(&test_simpleStruct), (1 + 1));

    EXPECT_EQ(serializerEmpty.computeSerializedSize(&test_emptyStruct), 1);

    // Size of struct lenght = 1
    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 14
    EXPECT_EQ(serializerComplex.computeSerializedSize(&test_complexStruct), 14);
}

TEST_F(Struct_Serialization_Deserialization_CT, ComputeSerializedSize2)
{
    settings.sizeStructLengthField = 2;
    EXPECT_EQ(serializerSimple.computeSerializedSize(&test_simpleStruct), (2 + 1));

    EXPECT_EQ(serializerEmpty.computeSerializedSize(&test_emptyStruct), 2);

    // Size of struct lenght = 2
    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 15
    EXPECT_EQ(serializerComplex.computeSerializedSize(&test_complexStruct), 15);
}

TEST_F(Struct_Serialization_Deserialization_CT, ComputeSerializedSize4)
{
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(serializerSimple.computeSerializedSize(&test_simpleStruct), (4 + 1));

    EXPECT_EQ(serializerEmpty.computeSerializedSize(&test_emptyStruct), 4);

    // Size of struct lenght = 4
    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 17
    EXPECT_EQ(serializerComplex.computeSerializedSize(&test_complexStruct), 17);
}
} // namespace computeserialize

// clang-format off
/// @page CT_StructSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =============================
///     1     Call simple/complex/empty serializer of struct and invalid target buffer.                          The serializer returns false.
///
///     2     Call simple/complex serializer of struct and invalid target buffer.                                The serializer returns false.
///
///     3     Call complex serializer of struct with serialization failure.                                      The serializer returns false.
///
///     4     Call complex serializer of struct with invalid target buffer.                                      The serializer returns false.
///
///     5     Call serializer of struct and length field size 4.                                                 The serializer returns true.
///
///     6     Call serializer of struct and length field size 2.                                                 The serializer returns true.
///
///     7     Call serializer of struct and length field size 1.                                                 The serializer returns true.
///
///     8     Call serializer of struct and length field size 0.                                                 The serializer returns true.
/// ========= ================================================================================================== =============================
///
/// @endverbatim
/// @}
// clang-format on
namespace serialize
{
TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferSmallerThanLengthField)
{
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(serializerSimple.serialize(buffer, 3, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 3, &test_complexStruct), false);
    EXPECT_EQ(serializerEmpty.serialize(buffer, 3, &test_emptyStruct), false);

    settings.sizeStructLengthField = 2;
    EXPECT_EQ(serializerSimple.serialize(buffer, 1, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 1, &test_complexStruct), false);
    EXPECT_EQ(serializerEmpty.serialize(buffer, 1, &test_emptyStruct), false);

    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerSimple.serialize(buffer, 0, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 0, &test_complexStruct), false);
    EXPECT_EQ(serializerEmpty.serialize(buffer, 0, &test_emptyStruct), false);
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferSmallerThanSerializedValue)
{
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(serializerSimple.serialize(buffer, 4, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 9, &test_complexStruct), false);

    settings.sizeStructLengthField = 2;
    EXPECT_EQ(serializerSimple.serialize(buffer, 2, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 7, &test_complexStruct), false);

    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerSimple.serialize(buffer, 1, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 6, &test_complexStruct), false);

    settings.sizeStructLengthField = 0;
    EXPECT_EQ(serializerSimple.serialize(buffer, 0, &test_simpleStruct), false);
    EXPECT_EQ(serializerComplex.serialize(buffer, 5, &test_complexStruct), false);

    // Cannot test with empty structure because the serialized size is 0
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferFailToSerializeValue)
{
    settings.sizeStructLengthField = 1;
    settings.sizeStringLengthField = 1;
    createComplexSerializerStruct(255);

    // Size of struct lenght = 1
    // Default length field of vector = 4
    // Length field of string = 1
    // String bom size = 3
    // String length = 255
    // String null termination = 1
    // Total = 265
    EXPECT_EQ(serializerComplex.serialize(buffer, 265, &test_complexStruct), false);

    // For simple structure serialization of value cannot return false because
    // the error is detected when computing the size of value to be serialized
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferLengthFieldTooSmall)
{
    settings.sizeStructLengthField = 1;
    createComplexSerializerStruct(255);

    // Size of struct lenght = 1
    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 255
    // String null termination = 1
    // Total = 268
    EXPECT_EQ(serializerComplex.serialize(buffer, 268, &test_complexStruct), false);

    // Cannot test with simple value because we need objects larger than 255 bytes
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferOK4)
{
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(serializerSimple.serialize(buffer, 5, &test_simpleStruct), true);
    EXPECT_EQ(buffer[0], 1);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);
    EXPECT_EQ(buffer[4], 33);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerEmpty.serialize(buffer, 4, &test_emptyStruct), true);
    EXPECT_EQ(buffer[0], 0);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerComplex.serialize(buffer, 17, &test_complexStruct), true);

    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 13
    EXPECT_EQ(buffer[0], 13);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    checkComplexStructSerialization(&buffer[4]);
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferOK2)
{
    settings.sizeStructLengthField = 2;
    EXPECT_EQ(serializerSimple.serialize(buffer, 3, &test_simpleStruct), true);
    EXPECT_EQ(buffer[0], 1);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 33);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerEmpty.serialize(buffer, 2, &test_emptyStruct), true);
    EXPECT_EQ(buffer[0], 0);
    EXPECT_EQ(buffer[1], 0);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerComplex.serialize(buffer, 15, &test_complexStruct), true);

    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 13
    EXPECT_EQ(buffer[0], 13);
    EXPECT_EQ(buffer[1], 0);

    checkComplexStructSerialization(&buffer[2]);
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferOK1)
{
    settings.sizeStructLengthField = 1;
    EXPECT_EQ(serializerSimple.serialize(buffer, 2, &test_simpleStruct), true);
    EXPECT_EQ(buffer[0], 1);
    EXPECT_EQ(buffer[1], 33);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerEmpty.serialize(buffer, 1, &test_emptyStruct), true);
    EXPECT_EQ(buffer[0], 0);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerComplex.serialize(buffer, 14, &test_complexStruct), true);

    // Default length field of vector = 4
    // Default length field of string = 4
    // String bom size = 3
    // String length = 1
    // String null termination = 1
    // Total = 13
    EXPECT_EQ(buffer[0], 13);

    checkComplexStructSerialization(&buffer[1]);
}

TEST_F(Struct_Serialization_Deserialization_CT, SerializeTargetBufferOK0)
{
    settings.sizeStructLengthField = 0;
    EXPECT_EQ(serializerSimple.serialize(buffer, 1, &test_simpleStruct), true);
    EXPECT_EQ(buffer[0], 33);

    memset(buffer, 0, 512);

    EXPECT_EQ(serializerEmpty.serialize(buffer, 0, &test_emptyStruct), true);
    EXPECT_EQ(buffer[0], 0);

    EXPECT_EQ(serializerComplex.serialize(buffer, 13, &test_complexStruct), true);
    checkComplexStructSerialization(&buffer[0]);
}
} // namespace serialize

// clang-format off
/// @page CT_StructSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ===============================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ===============================
///     1     Call deserializer of struct and invalid buffer size < field length.                                The deserializer returns false.
///
///     2     Call deserializer of struct with failed deserliaziation.                                           The deserializer returns false.
///
///     3     Call deserializer of struct and invalid buffer size < sub-elements.                                The deserializer returns false.
///
///     4     Call deserializer of struct and invalid buffer size > sub-elements.                                The deserializer returns false.
///
///     5     Call deserializer of struct and length field size 4.                                               The deserializer returns true.
///
///     6     Call deserializer of struct and length field size 2.                                               The deserializer returns true.
///
///     7     Call deserializer of struct and length field size 1.                                               The deserializer returns true.
///
///     8     Call deserializer of struct and length field size 0.                                               The deserializer returns true.
/// ========= ================================================================================================== ===============================
///
/// @endverbatim
/// @}
// clang-format on
namespace deserialize
{
TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferLengthSmallerThanFieldLength)
{
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 3, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 3, &test_complexStruct, readBytes), false);
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 3, &test_emptyStruct, readBytes), false);

    settings.sizeStructLengthField = 2;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 1, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 1, &test_complexStruct, readBytes), false);
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 1, &test_emptyStruct, readBytes), false);

    settings.sizeStructLengthField = 1;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 0, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 0, &test_complexStruct, readBytes), false);
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 0, &test_emptyStruct, readBytes), false);
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferValueDeserializationFail)
{
    settings.sizeStructLengthField = 4;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 4, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 4, &test_complexStruct, readBytes), false);

    settings.sizeStructLengthField = 2;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 2, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 2, &test_complexStruct, readBytes), false);

    settings.sizeStructLengthField = 1;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 1, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 1, &test_complexStruct, readBytes), false);

    settings.sizeStructLengthField = 0;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 0, &test_simpleStruct, readBytes), false);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 0, &test_complexStruct, readBytes), false);
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferLenghtFieldValueSmallerThanSubElements)
{
    settings.sizeStructLengthField = 4;
    buffer[0]                      = 0;
    buffer[1]                      = 0;
    buffer[2]                      = 0;
    buffer[3]                      = 0;
    buffer[4]                      = 99;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 5, &test_simpleStruct, readBytes), false);

    buffer[0] = 12;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    createComplexDeserializerBuffer(&buffer[4]);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 17, &test_complexStruct, readBytes), false);

    // Cannot test with empty structure because it doesn't have sub-elements
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferLenghtFieldValueBiggerThanSubElements)
{
    settings.sizeStructLengthField = 4;
    buffer[0]                      = 2;
    buffer[1]                      = 0;
    buffer[2]                      = 0;
    buffer[3]                      = 0;
    buffer[4]                      = 99;
    buffer[5]                      = 1; // unexpected data
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 6, &test_simpleStruct, readBytes), true);
    EXPECT_EQ(test_simpleStruct.Data, 99);
    EXPECT_EQ(readBytes, 6);

    buffer[0] = 1;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    buffer[5] = 1; // unexpected data
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 5, &test_emptyStruct, readBytes), true);
    EXPECT_EQ(readBytes, 5);

    buffer[0] = 14;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    createComplexDeserializerBuffer(&buffer[4]);
    buffer[17] = 1; // unexpected data
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 18, &test_complexStruct, readBytes), true);
    EXPECT_EQ(test_complexStruct.Data.size(), 1);
    EXPECT_EQ(test_complexStruct.Data[0], "A");
    EXPECT_EQ(readBytes, 18);
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferOK4)
{
    settings.sizeStructLengthField = 4;
    buffer[0]                      = 1;
    buffer[1]                      = 0;
    buffer[2]                      = 0;
    buffer[3]                      = 0;
    buffer[4]                      = 99;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 5, &test_simpleStruct, readBytes), true);
    EXPECT_EQ(test_simpleStruct.Data, 99);
    EXPECT_EQ(readBytes, 5);

    buffer[0] = 0;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 4, &test_emptyStruct, readBytes), true);
    EXPECT_EQ(readBytes, 4);

    buffer[0] = 13;
    buffer[1] = 0;
    buffer[2] = 0;
    buffer[3] = 0;
    createComplexDeserializerBuffer(&buffer[4]);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 17, &test_complexStruct, readBytes), true);
    EXPECT_EQ(test_complexStruct.Data.size(), 1);
    EXPECT_EQ(test_complexStruct.Data[0], "A");
    EXPECT_EQ(readBytes, 17);
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferOK2)
{
    settings.sizeStructLengthField = 2;
    buffer[0]                      = 1;
    buffer[1]                      = 0;
    buffer[2]                      = 99;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 3, &test_simpleStruct, readBytes), true);
    EXPECT_EQ(test_simpleStruct.Data, 99);
    EXPECT_EQ(readBytes, 3);

    buffer[0] = 0;
    buffer[1] = 0;
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 2, &test_emptyStruct, readBytes), true);
    EXPECT_EQ(readBytes, 2);

    buffer[0] = 13;
    buffer[1] = 0;
    createComplexDeserializerBuffer(&buffer[2]);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 15, &test_complexStruct, readBytes), true);
    EXPECT_EQ(test_complexStruct.Data.size(), 1);
    EXPECT_EQ(test_complexStruct.Data[0], "A");
    EXPECT_EQ(readBytes, 15);
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferOK1)
{
    settings.sizeStructLengthField = 1;
    buffer[0]                      = 1;
    buffer[1]                      = 99;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 2, &test_simpleStruct, readBytes), true);
    EXPECT_EQ(test_simpleStruct.Data, 99);
    EXPECT_EQ(readBytes, 2);

    buffer[0] = 0;
    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 1, &test_emptyStruct, readBytes), true);
    EXPECT_EQ(readBytes, 1);

    buffer[0] = 13;
    createComplexDeserializerBuffer(&buffer[1]);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 14, &test_complexStruct, readBytes), true);
    EXPECT_EQ(test_complexStruct.Data.size(), 1);
    EXPECT_EQ(test_complexStruct.Data[0], "A");
    EXPECT_EQ(readBytes, 14);
}

TEST_F(Struct_Serialization_Deserialization_CT, DeserializeBufferOK0)
{
    settings.sizeStructLengthField = 0;
    buffer[0]                      = 99;
    EXPECT_EQ(deserializerSimple.deserialize(buffer, 1, &test_simpleStruct, readBytes), true);
    EXPECT_EQ(test_simpleStruct.Data, 99);
    EXPECT_EQ(readBytes, 1);

    EXPECT_EQ(deserializerEmpty.deserialize(buffer, 0, &test_emptyStruct, readBytes), true);
    EXPECT_EQ(readBytes, 0);

    createComplexDeserializerBuffer(&buffer[0]);
    EXPECT_EQ(deserializerComplex.deserialize(buffer, 13, &test_complexStruct, readBytes), true);
    EXPECT_EQ(test_complexStruct.Data.size(), 1);
    EXPECT_EQ(test_complexStruct.Data[0], "A");
    EXPECT_EQ(readBytes, 13);
}
} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
