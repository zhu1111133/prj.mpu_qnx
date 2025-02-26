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
/// @defgroup CT_Map_Serialization_Deserialization_tests Map serialization/deserialization tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Map_Serialization_Deserialization_CT
///     :id: TS_CT_Map_Serialization_Deserialization
///     :status: accepted
///     :tests: SWS_CM_10261, SWS_CM_10265, SC_COM_GEN_SERVICE_IF
///
///         **Test Design**
///             Test that the process of serialization/deserialization of map is working correctly.
///
///         .. doxygengroup:: CT_Map_Serialization_Deserialization_Test_Cases
///             :project: VRTE
/// @endverbatim
class MapSerializationDeserializationTest : public ::testing::Test
{
public:
    MapSerializationDeserializationTest()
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
    Serializer_simpleMapCT simpleMapSerializer;
    Deserializer_simpleMapCT simpleMapDeserializer;
    Serializer_complexMapCT complexMapSerializer;
    Deserializer_complexMapCT complexMapDeserializer;
    uint8_t buffer[512];
    uint32_t readBytes;

    TestSimpleMap simpleMap = {{1, 2}, {2, 814}, {3, 124242}};
    TestSimpleMap simpleMapOut;

    uint32_t getExpectedSerializedSizeComplexMap(TestComplexMap* complexMap)
    {
        uint32_t expected = sizeMapLengthField;
        for (auto it = complexMap->begin(); it != complexMap->end(); it++)
        {
            expected += sizeStringLengthField + 4u + static_cast<uint32_t>(it->first.size())
                        + getExpectedSerializedSizeVariant(it->second);
        }
        return expected;
    }

    uint32_t getExpectedSerializedSizeVariant(TestVariant& test_variant)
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
};

TEST_F(MapSerializationDeserializationTest, computeSerializedSize_simpleMap)
{
    sizeMapLengthField = 1;
    EXPECT_EQ(simpleMapSerializer.computeSerializedSize(&simpleMap), 16);
}

/// @addtogroup CT_Map_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of simple map data**
///
/// **Test Steps**
///
///     #. Call serialize function with simple map data
///     #. Check the length field after the serialization
///     #. Check the buffer data (Map Elements) after the serialization
///
/// **Expected Result:**
///
///     #. Serialize function is success
///     #. The length field after the serialization is correct
///     #. The buffer data after the serialization is correct (no padding between it and the length field)
///
/// @endverbatim
//@ID{[SWS_CM_10261]}
//@ID{[SWS_CM_10265]}
TEST_F(MapSerializationDeserializationTest, serialize_simpleMap_OK)
{
    sizeMapLengthField = 1;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check "length field" (size of the associative map excluding the length field itself) [SWS_CM_10261]
    EXPECT_EQ(buffer[0], 0x0F);

    // Check Elements : Map<uint8_t, uint32_t> [SWS_CM_10265]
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
}

/// @addtogroup CT_Map_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the serialization of a map without data**
///
/// **Test Steps**
///
///     #. Call serialize function with a map without data
///     #. Check the length field after the serialization
///     #. Call deserialize function with buffer that has serialized data
///     #. Check the length field after the deserialization
///
/// **Expected Result:**
///
///     #. Serialize function is success
///     #. The length field after the serialization is correct
///     #. Deserialize function is success
///     #. only length field is read
///
/// @endverbatim
//@ID{[SWS_CM_10261]}
TEST_F(MapSerializationDeserializationTest, serialize_deserialize_emptyMap_OK)
{
    TestSimpleMap emptyMap = {};
    sizeMapLengthField     = 1;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &emptyMap), true);

    // Check "length field" (size of the associative map excluding the length field itself) [SWS_CM_10261]
    EXPECT_EQ(buffer[0], 0x00);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, &readBytes), true);

    EXPECT_EQ(readBytes, 1u);
}

/// @addtogroup CT_Map_Serialization_Deserialization_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the deserialization of simple map data**
///
/// **Test Steps**
///
///     #. Call deserialize function with buffer that has serialized data
///     #. Check the simple map data after the deserialization
///
/// **Expected Result:**
///
///     #. Deserialize function is success
///     #. The map data after the deserialization is correct
///     #. The size of deserialized buffer data is correct
///
/// @endverbatim
//@ID{[SWS_CM_10265]}
TEST_F(MapSerializationDeserializationTest, deserialize_simpleMap_OK)
{
    sizeMapLengthField = 1;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check length
    EXPECT_EQ(buffer[0], 15);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, &readBytes), true);
    EXPECT_EQ(simpleMapOut[1], 2);
    EXPECT_EQ(simpleMapOut[2], 814);
    EXPECT_EQ(simpleMapOut[3], 124242);

    EXPECT_EQ(readBytes, 16);
}

TEST_F(MapSerializationDeserializationTest, serialize_simpleMapSize2_OK)
{
    sizeMapLengthField = 2;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], 15);
    EXPECT_EQ(buffer[1], 0);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, &readBytes), true);
    EXPECT_EQ(simpleMapOut[1], 2);
    EXPECT_EQ(simpleMapOut[2], 814);
    EXPECT_EQ(simpleMapOut[3], 124242);

    EXPECT_EQ(readBytes, 17);
}

TEST_F(MapSerializationDeserializationTest, serialize_simpleMapSize4_OK)
{
    sizeMapLengthField = 4;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, sizeof(buffer), &simpleMap), true);

    // Check length first 2 bytes
    EXPECT_EQ(buffer[0], 15);
    EXPECT_EQ(buffer[1], 0);
    EXPECT_EQ(buffer[2], 0);
    EXPECT_EQ(buffer[3], 0);

    EXPECT_EQ(simpleMapDeserializer.deserialize(buffer, sizeof(buffer), &simpleMapOut, &readBytes), true);
    EXPECT_EQ(simpleMapOut[1], 2);
    EXPECT_EQ(simpleMapOut[2], 814);
    EXPECT_EQ(simpleMapOut[3], 124242);

    EXPECT_EQ(readBytes, 19);
}

TEST_F(MapSerializationDeserializationTest, serialized_simpleMapMaxSize_NOK)
{
    sizeMapLengthField = 4;
    uint32_t maxsize   = 3;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, maxsize, &simpleMap), false);
}

TEST_F(MapSerializationDeserializationTest, serialized_simpleMapTotalWrite_NOK)
{
    sizeMapLengthField = 4;
    uint32_t maxsize   = 8;
    EXPECT_EQ(simpleMapSerializer.serialize(buffer, maxsize, &simpleMap), false);
}

TEST_F(MapSerializationDeserializationTest, computeSerializedSize_ComplexMapSize1)
{
    sizeMapLengthField    = 1;
    sizeStringLengthField = 1;
    sizeUnionLengthField  = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.computeSerializedSize(&testComplexMap),
              getExpectedSerializedSizeComplexMap(&testComplexMap));

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
}

TEST_F(MapSerializationDeserializationTest, computeSerializedSize_ComplexMapSize2)
{
    sizeMapLengthField    = 2;
    sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.computeSerializedSize(&testComplexMap),
              getExpectedSerializedSizeComplexMap(&testComplexMap));
}

TEST_F(MapSerializationDeserializationTest, computeSerializedSize_ComplexMapSize4)
{
    sizeMapLengthField    = 4;
    sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.computeSerializedSize(&testComplexMap),
              getExpectedSerializedSizeComplexMap(&testComplexMap));
}

TEST_F(MapSerializationDeserializationTest, serialize_ComplexMapSize1_OK)
{
    sizeMapLengthField    = 1;
    sizeStringLengthField = 1;

    TestComplexMap testComplexMap;

    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeComplexMap(&testComplexMap) - sizeMapLengthField);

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
}

TEST_F(MapSerializationDeserializationTest, serialize_ComplexMapSize2_OK)
{
    sizeMapLengthField    = 2;
    sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeComplexMap(&testComplexMap) - sizeMapLengthField);

    TestComplexMap testComplexMapOut;
    EXPECT_EQ(complexMapDeserializer.deserialize(buffer, sizeof(buffer), &testComplexMapOut, &readBytes), true);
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

TEST_F(MapSerializationDeserializationTest, serialize_ComplexMapSize4_OK)
{
    sizeMapLengthField    = 4;
    sizeStringLengthField = 1;

    TestComplexMap testComplexMap;
    testComplexMap["one"]   = (uint8_t)33;
    testComplexMap["two"]   = (uint32_t)55;
    testComplexMap["three"] = StringVector({"Test"});

    EXPECT_EQ(complexMapSerializer.serialize(buffer, sizeof(buffer), &testComplexMap), true);
    EXPECT_EQ(buffer[0], getExpectedSerializedSizeComplexMap(&testComplexMap) - sizeMapLengthField);

    TestComplexMap testComplexMapOut;
    EXPECT_EQ(complexMapDeserializer.deserialize(buffer, sizeof(buffer), &testComplexMapOut, &readBytes), true);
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

TEST_F(MapSerializationDeserializationTest, serialize_ComplexMapSize1_NOK_length_field)
{
    sizeMapLengthField    = 1;
    sizeStringLengthField = 4;
    sizeUnionLengthField  = 4;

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

} // namespace testing
} // namespace templates
} // namespace com
