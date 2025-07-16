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
/// @file      Map_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for maps.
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

/// @brief Map Serialization/Deserialization Component Test
///
/// @page CT_MapSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Map_Serialization_Deserialization_CT
///     :id: TS_CT_Map_Serialization_Deserialization
///     :status: accepted
///     :tests: SWS_CM_EXT_10261_1, SWS_CM_EXT_00264_1, SWS_CM_EXT_10265_1,SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for maps.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different map types.
///
///     .. doxygenpage:: CT_MapSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Map_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Map_Serialization_Deserialization_CT()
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

public:
    TestSimpleMap simpleMap = {{1, 2}, {2, 814}, {3, 124242}};
    TestSimpleMap simpleMapOut;

    MapString mapString = {{"Animal", "Dog"}, {"Autosar", "COM"}};
    MapString mapStringOut;

    Serializer_simpleMapCT simpleMapSerializer;
    Deserializer_simpleMapCT simpleMapDeserializer;
    Serializer_complexMapCT complexMapSerializer;
    Deserializer_complexMapCT complexMapDeserializer;
    Serializer_mapStringCT mapStringSerializer;
    Deserializer_mapStringCT mapStringDeserializer;

    uint8_t buffer[512];
    uint32_t readBytes;

    uint32_t getExpectedSerializedSizeComplexMap(TestComplexMap* complexMap)
    {
        uint32_t expected = settings.sizeMapLengthField;
        for (auto it = complexMap->begin(); it != complexMap->end(); it++)
        {
            expected += settings.sizeStringLengthField + 4u + static_cast<uint32_t>(it->first.size())
                        + getExpectedSerializedSizeVariant(it->second);
        }
        return expected;
    }

    uint32_t getExpectedSerializedSizeStringMap(MapString* stringMap)
    {
        uint32_t expected = settings.sizeMapLengthField;
        for (auto it = stringMap->begin(); it != stringMap->end(); it++)
        {
            expected += settings.sizeStringLengthField + 4u + static_cast<uint32_t>(it->first.size())
                        + settings.sizeStringLengthField + 4u + static_cast<uint32_t>(it->second.size());
        }
        return expected;
    }

    uint32_t getExpectedSerializedSizeVariant(TestVariant& test_variant)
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
};

// clang-format off
/// @page CT_MapSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================
///     1     Call computeSerializedSize of simple map data.                                                     The serialized data size is as expected.
///
///     2     Call computeSerializedSize of complex map data and size 1.                                         The serialized data size is as expected.
///
///     3     Call computeSerializedSize of complex map data and size 2.                                         The serialized data size is as expected.
///
///     4     Call computeSerializedSize of complex map data and size 4.                                         The serialized data size is as expected.
///
///     5     Call computeSerializedSize of string map data.                                                     The serialized data size is as expected.
/// ========= ================================================================================================== ========================================
///
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_00264_1]}
// clang-format on
namespace computeserialize
{
TEST_F(Map_Serialization_Deserialization_CT, computeSerializedSize_simpleMap)
{
    settings.sizeMapLengthField = 1;
    EXPECT_EQ(simpleMapSerializer.computeSerializedSize(&simpleMap), 16);
}

TEST_F(Map_Serialization_Deserialization_CT, computeSerializedSize_ComplexMapSize1)
{
    settings.sizeMapLengthField    = 1;
    settings.sizeStringLengthField = 1;
    settings.sizeUnionLengthField  = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.computeSerializedSize(&testComplexMap),
              getExpectedSerializedSizeComplexMap(&testComplexMap));

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
}

TEST_F(Map_Serialization_Deserialization_CT, computeSerializedSize_ComplexMapSize2)
{
    settings.sizeMapLengthField    = 2;
    settings.sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.computeSerializedSize(&testComplexMap),
              getExpectedSerializedSizeComplexMap(&testComplexMap));
}

TEST_F(Map_Serialization_Deserialization_CT, computeSerializedSize_ComplexMapSize4)
{
    settings.sizeMapLengthField    = 4;
    settings.sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.computeSerializedSize(&testComplexMap),
              getExpectedSerializedSizeComplexMap(&testComplexMap));
}

TEST_F(Map_Serialization_Deserialization_CT, computeSerializedSize_MapString)
{
    settings.sizeMapLengthField    = 1;
    settings.sizeStringLengthField = 1;

    EXPECT_EQ(mapStringSerializer.computeSerializedSize(&mapString), getExpectedSerializedSizeStringMap(&mapString));
}
} // namespace computeserialize

// clang-format off
/// @page CT_MapSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ===========================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ===========================================================
///     1     Call serializer/deserializer of simple map data.                                                   The serializer returns true. The deserializer returns true.
///
///     2     Call serializer/deserializer of simple map data and size 2.                                        The serializer returns true. The deserializer returns true.
///
///     3     Call serializer/deserializer of simple map data and size 4.                                        The serializer returns true. The deserializer returns true.
///
///     4     Call serializer of simple map data and invalid length field size.                                  The serializer returns false.
///
///     5     Call serializer of simple map and invalid max size.                                                The serializer returns false.
///
///     6     Call serializer/deserializer of complex map and length field 1.                                    The serializer returns true. The deserializer returns true.
///
///     7     Call serializer/deserializer of complex map and length field 2.                                    The serializer returns true. The deserializer returns true.
///
///     8     Call serializer/deserializer of complex map and length field 4.                                    The serializer returns true. The deserializer returns true.
///
///     9     Call serializer of complex map and invalid length field size.                                      The serializer returns false.
///
///     10    Call serializer/deserializer of string map data.                                                   The serializer returns true. The deserializer returns true.
///
///     11    Call serializer/deserializer of string map data and size 2.                                        The serializer returns true. The deserializer returns true.
///
///     12    Call serializer/deserializer/deserializer of string map data and size 4.                           The serializer returns true. The deserializer returns true.
///
///     13    Call serializer of string map data and invalid length field size.                                  The serializer returns false.
///
///     14    Call serializer of string map and invalid max size.                                                The serializer returns false.
///
///     15    Call serializer/deserializer of map without data.                                                  The serializer and deserializer return true.
/// ========= ================================================================================================== ===========================================================
///
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_00264_1]}
// clang-format on
namespace serialize_deserialize
{
TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_simpleMap_OK)
{
    settings.sizeMapLengthField = 1;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check "length field" (size of the associative map excluding the length field itself) [SWS_CM_EXT_10261_1]
    EXPECT_EQ(buffer[0], 0x0F);

    // Check Elements : Map<uint8_t, uint32_t> [SWS_CM_EXT_10265_1]
    // simpleMap = {{1, 2}, {2, 814}, {3, 124242}}

    EXPECT_EQ(buffer[1], 0x01);
    EXPECT_EQ(buffer[2], 0x02);
    EXPECT_EQ(buffer[3], 0x00);
    EXPECT_EQ(buffer[4], 0x00);
    EXPECT_EQ(buffer[5], 0x00);

    EXPECT_EQ(buffer[6], 0x02);
    EXPECT_EQ(buffer[7], 0x2E);
    EXPECT_EQ(buffer[8], 0x03);
    EXPECT_EQ(buffer[9], 0x00);
    EXPECT_EQ(buffer[10], 0x00);

    EXPECT_EQ(buffer[11], 0x03);
    EXPECT_EQ(buffer[12], 0x52);
    EXPECT_EQ(buffer[13], 0xE5);
    EXPECT_EQ(buffer[14], 0x01);
    EXPECT_EQ(buffer[15], 0x00);

    // Check length
    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, readBytes), true);
    EXPECT_EQ(simpleMapOut[1], 2);
    EXPECT_EQ(simpleMapOut[2], 814);
    EXPECT_EQ(simpleMapOut[3], 124242);

    EXPECT_EQ(readBytes, 16);
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_simpleMapSize2_OK)
{
    settings.sizeMapLengthField = 2;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], 15);
    EXPECT_EQ(buffer[1], 0);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, readBytes), true);
    EXPECT_EQ(simpleMapOut[1], 2);
    EXPECT_EQ(simpleMapOut[2], 814);
    EXPECT_EQ(simpleMapOut[3], 124242);

    EXPECT_EQ(readBytes, 17);
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_simpleMapSize4_OK)
{
    settings.sizeMapLengthField = 4;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], 15);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, readBytes), true);
    EXPECT_EQ(simpleMapOut[1], 2);
    EXPECT_EQ(simpleMapOut[2], 814);
    EXPECT_EQ(simpleMapOut[3], 124242);

    EXPECT_EQ(readBytes, 19);
}

TEST_F(Map_Serialization_Deserialization_CT, serialize_simpleMapMaxSize_NOK)
{
    settings.sizeMapLengthField = 4;
    uint32_t maxsize            = 3;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, maxsize, &simpleMap), false);
}

TEST_F(Map_Serialization_Deserialization_CT, serialize_simpleMapTotalWrite_NOK)
{
    settings.sizeMapLengthField = 4;
    uint32_t maxsize            = 8;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, maxsize, &simpleMap), false);
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_ComplexMapSize1_OK)
{
    settings.sizeMapLengthField    = 1;
    settings.sizeStringLengthField = 1;

    TestComplexMap testComplexMap;

    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeComplexMap(&testComplexMap) - settings.sizeMapLengthField);

    // String length field for key "one"
    EXPECT_EQ(buffer[1], 7);

    // String boom
    EXPECT_EQ(buffer[2], 239);
    EXPECT_EQ(buffer[3], 187);
    EXPECT_EQ(buffer[4], 191);

    // String content + null terminator
    EXPECT_EQ(buffer[5], 'o');
    EXPECT_EQ(buffer[6], 'n');
    EXPECT_EQ(buffer[7], 'e');
    EXPECT_EQ(buffer[8], 0);

    // variant length
    EXPECT_EQ(buffer[9], 1);

    // variant type
    EXPECT_EQ(buffer[10], 1);

    // variant value
    EXPECT_EQ(buffer[11], 33);

    // String length field for key "three"
    EXPECT_EQ(buffer[12], 9);

    // String boom
    EXPECT_EQ(buffer[13], 239);
    EXPECT_EQ(buffer[14], 187);
    EXPECT_EQ(buffer[15], 191);

    // String content + null terminator
    EXPECT_EQ(buffer[16], 't');
    EXPECT_EQ(buffer[17], 'h');
    EXPECT_EQ(buffer[18], 'r');
    EXPECT_EQ(buffer[19], 'e');
    EXPECT_EQ(buffer[20], 'e');
    EXPECT_EQ(buffer[21], 0);

    // variant length
    EXPECT_EQ(buffer[22], 13);

    // variant type
    EXPECT_EQ(buffer[23], 3);

    // Vector length field
    EXPECT_EQ(buffer[24], 9);
    EXPECT_EQ(buffer[25], 0);
    EXPECT_EQ(buffer[26], 0);
    EXPECT_EQ(buffer[27], 0);

    // String length field
    EXPECT_EQ(buffer[28], 8);

    // String bom
    EXPECT_EQ(buffer[29], 239);
    EXPECT_EQ(buffer[30], 187);
    EXPECT_EQ(buffer[31], 191);

    // String content
    EXPECT_EQ(buffer[32], 'T');
    EXPECT_EQ(buffer[33], 'e');
    EXPECT_EQ(buffer[34], 's');
    EXPECT_EQ(buffer[35], 't');

    // Null terminator
    EXPECT_EQ(buffer[36], 0);

    // String length field for key "two"
    EXPECT_EQ(buffer[37], 7);

    // String boom
    EXPECT_EQ(buffer[38], 239);
    EXPECT_EQ(buffer[39], 187);
    EXPECT_EQ(buffer[40], 191);

    // String content + null terminator
    EXPECT_EQ(buffer[41], 't');
    EXPECT_EQ(buffer[42], 'w');
    EXPECT_EQ(buffer[43], 'o');
    EXPECT_EQ(buffer[44], 0);

    // variant length
    EXPECT_EQ(buffer[45], 4);

    // variant type
    EXPECT_EQ(buffer[46], 2);

    // variant value
    EXPECT_EQ(buffer[47], 55);
    EXPECT_EQ(buffer[48], 0);
    EXPECT_EQ(buffer[49], 0);
    EXPECT_EQ(buffer[50], 0);

    TestComplexMap testComplexMapOut;
    EXPECT_EQ(complexMapDeserializer.deserialize(buffer, sizeof(buffer), &testComplexMapOut, readBytes), true);
    EXPECT_EQ(readBytes, getExpectedSerializedSizeComplexMap(&testComplexMap));

    TestVariant testVariantOut = testComplexMapOut["one"];
    EXPECT_EQ(testVariantOut.index(), 0);
    EXPECT_EQ(*testVariantOut.get<uint8_t>(), 33);

    testVariantOut = testComplexMapOut["two"];
    EXPECT_EQ(testVariantOut.index(), 1);
    EXPECT_EQ(*testVariantOut.get<uint32_t>(), 55);

    testVariantOut = testComplexMapOut["three"];
    EXPECT_EQ(testVariantOut.index(), 2);
    StringVector strVector = *testVariantOut.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_ComplexMapSize2_OK)
{
    settings.sizeMapLengthField    = 2;
    settings.sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeComplexMap(&testComplexMap) - settings.sizeMapLengthField);

    TestComplexMap testComplexMapOut;
    EXPECT_EQ(complexMapDeserializer.deserialize(buffer, sizeof(buffer), &testComplexMapOut, readBytes), true);
    EXPECT_EQ(readBytes, getExpectedSerializedSizeComplexMap(&testComplexMap));

    TestVariant testVariantOut = testComplexMapOut["one"];
    EXPECT_EQ(testVariantOut.index(), 0);
    EXPECT_EQ(*testVariantOut.get<uint8_t>(), 33);

    testVariantOut = testComplexMapOut["two"];
    EXPECT_EQ(testVariantOut.index(), 1);
    EXPECT_EQ(*testVariantOut.get<uint32_t>(), 55);

    testVariantOut = testComplexMapOut["three"];
    EXPECT_EQ(testVariantOut.index(), 2);
    StringVector strVector = *testVariantOut.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_ComplexMapSize4_OK)
{
    settings.sizeMapLengthField    = 4;
    settings.sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeComplexMap(&testComplexMap) - settings.sizeMapLengthField);

    TestComplexMap testComplexMapOut;
    EXPECT_EQ(complexMapDeserializer.deserialize(buffer, sizeof(buffer), &testComplexMapOut, readBytes), true);
    EXPECT_EQ(readBytes, getExpectedSerializedSizeComplexMap(&testComplexMap));

    TestVariant testVariantOut = testComplexMapOut["one"];
    EXPECT_EQ(testVariantOut.index(), 0);
    EXPECT_EQ(*testVariantOut.get<uint8_t>(), 33);

    testVariantOut = testComplexMapOut["two"];
    EXPECT_EQ(testVariantOut.index(), 1);
    EXPECT_EQ(*testVariantOut.get<uint32_t>(), 55);

    testVariantOut = testComplexMapOut["three"];
    EXPECT_EQ(testVariantOut.index(), 2);
    StringVector strVector = *testVariantOut.get<StringVector>();
    EXPECT_EQ(strVector.size(), 1);
    EXPECT_EQ(strVector[0], "Test");
}

TEST_F(Map_Serialization_Deserialization_CT, serialize_ComplexMapSize1_NOK_length_field)
{
    settings.sizeMapLengthField    = 1;
    settings.sizeStringLengthField = 4;
    settings.sizeUnionLengthField  = 4;

    TestComplexMap testComplexMap;
    testComplexMap["one"]       = (uint8_t)33;
    testComplexMap["two"]       = (uint32_t)55;
    testComplexMap["four"]      = (uint32_t)54;
    testComplexMap["five"]      = (uint32_t)73;
    testComplexMap["six"]       = (uint32_t)73;
    testComplexMap["seven"]     = (uint32_t)73;
    testComplexMap["eight"]     = (uint32_t)73;
    testComplexMap["nine"]      = (uint32_t)89;
    testComplexMap["three"]     = StringVector({"Test", "Abcdefghijklmnopqrstuv", "Abcdefghijklmnopqrstuv"});
    testComplexMap["seventeen"] = StringVector({"Test", "Abcdefghijklmnopqrstuv", "Abcdefghijklmnopqrstuv"});
    testComplexMap["eighteen"]  = StringVector({"Test", "Abcdefghijklmnopqrstuv", "Abcdefghijklmnopqrstuv"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), false);
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_stringMap_OK)
{
    settings.sizeMapLengthField    = 1;
    settings.sizeStringLengthField = 1;
    EXPECT_EQ(mapStringSerializer.serialize(buffer, sizeof(buffer), &mapString), true);

    // Check "length field" (size of the associative map excluding the length field itself) [SWS_CM_EXT_10261_1]
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeStringMap(&mapString) - settings.sizeMapLengthField);

    // Check Elements : Map<string, string> [SWS_CM_EXT_10265_1]
    // mapString = {{"Animal", "Dog"}, {"AUTOSAR", "COM"}}

    EXPECT_EQ(buffer[1], 10);
    EXPECT_EQ(buffer[2], bom0);
    EXPECT_EQ(buffer[3], bom1);
    EXPECT_EQ(buffer[4], bom2);
    EXPECT_EQ(buffer[5], 'A');
    EXPECT_EQ(buffer[6], 'n');
    EXPECT_EQ(buffer[7], 'i');
    EXPECT_EQ(buffer[8], 'm');
    EXPECT_EQ(buffer[9], 'a');
    EXPECT_EQ(buffer[10], 'l');
    EXPECT_EQ(buffer[11], 0);

    EXPECT_EQ(buffer[12], 7);
    EXPECT_EQ(buffer[13], bom0);
    EXPECT_EQ(buffer[14], bom1);
    EXPECT_EQ(buffer[15], bom2);
    EXPECT_EQ(buffer[16], 'D');
    EXPECT_EQ(buffer[17], 'o');
    EXPECT_EQ(buffer[18], 'g');
    EXPECT_EQ(buffer[19], 0);

    EXPECT_EQ(buffer[20], 11);
    EXPECT_EQ(buffer[21], bom0);
    EXPECT_EQ(buffer[22], bom1);
    EXPECT_EQ(buffer[23], bom2);
    EXPECT_EQ(buffer[24], 'A');
    EXPECT_EQ(buffer[25], 'u');
    EXPECT_EQ(buffer[26], 't');
    EXPECT_EQ(buffer[27], 'o');
    EXPECT_EQ(buffer[28], 's');
    EXPECT_EQ(buffer[29], 'a');
    EXPECT_EQ(buffer[30], 'r');
    EXPECT_EQ(buffer[31], 0);

    EXPECT_EQ(buffer[32], 7);
    EXPECT_EQ(buffer[33], bom0);
    EXPECT_EQ(buffer[34], bom1);
    EXPECT_EQ(buffer[35], bom2);
    EXPECT_EQ(buffer[36], 'C');
    EXPECT_EQ(buffer[37], 'O');
    EXPECT_EQ(buffer[38], 'M');
    EXPECT_EQ(buffer[39], 0);

    EXPECT_EQ(mapStringDeserializer.deserialize(buffer, sizeof(buffer), &mapStringOut, readBytes), true);
    EXPECT_EQ(mapStringOut["Animal"], "Dog");
    EXPECT_EQ(mapStringOut["Autosar"], "COM");

    EXPECT_EQ(readBytes, getExpectedSerializedSizeStringMap(&mapString));
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_stringMapSize2_OK)
{
    settings.sizeMapLengthField    = 2;
    settings.sizeStringLengthField = 1;
    EXPECT_EQ(mapStringSerializer.serialize(buffer, sizeof(buffer), &mapString), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeStringMap(&mapString) - settings.sizeMapLengthField);
    EXPECT_EQ(buffer[1], 0);

    EXPECT_EQ(mapStringDeserializer.deserialize(buffer, sizeof(buffer), &mapStringOut, readBytes), true);
    EXPECT_EQ(mapStringOut["Animal"], "Dog");
    EXPECT_EQ(mapStringOut["Autosar"], "COM");

    EXPECT_EQ(readBytes, getExpectedSerializedSizeStringMap(&mapString));
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_stringMapSize4_OK)
{
    settings.sizeMapLengthField    = 4;
    settings.sizeStringLengthField = 1;
    EXPECT_EQ(mapStringSerializer.serialize(buffer, sizeof(buffer), &mapString), true);

    // Check length first 4 bytes
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeStringMap(&mapString) - settings.sizeMapLengthField);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    EXPECT_EQ(mapStringDeserializer.deserialize(buffer, sizeof(buffer), &mapStringOut, readBytes), true);
    EXPECT_EQ(mapStringOut["Animal"], "Dog");
    EXPECT_EQ(mapStringOut["Autosar"], "COM");

    EXPECT_EQ(readBytes, getExpectedSerializedSizeStringMap(&mapString));
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_mapStringLengthFieldSize_NOK)
{
    settings.sizeMapLengthField    = 4;
    settings.sizeStringLengthField = 1;
    uint32_t maxsize               = 3;
    EXPECT_EQ(mapStringSerializer.serialize(buffer, maxsize, &mapString), false);
}

TEST_F(Map_Serialization_Deserialization_CT, serialize_mapStringTotalWrite_NOK)
{
    settings.sizeMapLengthField    = 4;
    settings.sizeStringLengthField = 1;
    uint32_t maxsize               = 8;
    EXPECT_EQ(mapStringSerializer.serialize(buffer, maxsize, &mapString), false);
}

TEST_F(Map_Serialization_Deserialization_CT, serializeDeserialize_emptyMap_OK)
{
    TestSimpleMap emptyMap      = {};
    settings.sizeMapLengthField = 1;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &emptyMap), true);

    // Check "length field" (size of the associative map excluding the length field itself) [SWS_CM_EXT_10261_1]
    EXPECT_EQ(buffer[0], 0x00);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, readBytes), true);

    EXPECT_EQ(readBytes, 1u);
}
} // namespace serialize_deserialize

} // namespace testing
} // namespace templates
} // namespace com
