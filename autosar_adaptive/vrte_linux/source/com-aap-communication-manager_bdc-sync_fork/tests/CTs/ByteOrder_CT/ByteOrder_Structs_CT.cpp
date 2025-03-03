#include "com/testing/ct/byteorder/iappctbyteorderlengthfield1bytebigendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield1bytelittleendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield1byteopaque_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield2bytebigendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield2bytelittleendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield2byteopaque_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield4bytebigendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield4bytelittleendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield4byteopaque_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield4byteundefendian_serializer.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::byteorder;

///
/// @defgroup CT_ByteOrder_Structs_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_Structs_CT
///     :id: TS_CT_ByteOrder
///     :status: accepted
///     :tests: SWS_CM_10269, SWS_CM_10270, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: CT_ByteOrder_Structs_Test_Cases
///             :project: VRTE
/// @endverbatim
class ByteOrder_Structs_CT : public ::testing::Test
{
public:
    ByteOrder_Structs_CT()
    {
    }

    iappctbyteorderlengthfield1bytelittleendian_SD::Serializer_ByteOrderEvent1LE EventSerializer1byteLittle;
    iappctbyteorderlengthfield2bytelittleendian_SD::Serializer_ByteOrderEvent2LE EventSerializer2byteLittle;
    iappctbyteorderlengthfield4bytelittleendian_SD::Serializer_ByteOrderEvent4LE EventSerializer4byteLittle;
    iappctbyteorderlengthfield1bytebigendian_SD::Serializer_ByteOrderEvent1BE EventSerializer1byteBig;
    iappctbyteorderlengthfield2bytebigendian_SD::Serializer_ByteOrderEvent2BE EventSerializer2byteBig;
    iappctbyteorderlengthfield4bytebigendian_SD::Serializer_ByteOrderEvent4BE EventSerializer4byteBig;
    iappctbyteorderlengthfield1byteopaque_SD::Serializer_ByteOrderEvent1OP EventSerializer1byteOpaque;
    iappctbyteorderlengthfield2byteopaque_SD::Serializer_ByteOrderEvent2OP EventSerializer2byteOpaque;
    iappctbyteorderlengthfield4byteopaque_SD::Serializer_ByteOrderEvent4OP EventSerializer4byteOpaque;
    iappctbyteorderlengthfield4byteundefendian_SD::Serializer_ByteOrderEvent4UD EventSerializer4byteUndef;

    iappctbyteorderlengthfield1bytelittleendian_SD::Deserializer_ByteOrderEvent1LE EventDeserializer1byteLittle;
    iappctbyteorderlengthfield2bytelittleendian_SD::Deserializer_ByteOrderEvent2LE EventDeserializer2byteLittle;
    iappctbyteorderlengthfield4bytelittleendian_SD::Deserializer_ByteOrderEvent4LE EventDeserializer4byteLittle;
    iappctbyteorderlengthfield1bytebigendian_SD::Deserializer_ByteOrderEvent1BE EventDeserializer1byteBig;
    iappctbyteorderlengthfield2bytebigendian_SD::Deserializer_ByteOrderEvent2BE EventDeserializer2byteBig;
    iappctbyteorderlengthfield4bytebigendian_SD::Deserializer_ByteOrderEvent4BE EventDeserializer4byteBig;
    iappctbyteorderlengthfield1byteopaque_SD::Deserializer_ByteOrderEvent1OP EventDeserializer1byteOpaque;
    iappctbyteorderlengthfield2byteopaque_SD::Deserializer_ByteOrderEvent2OP EventDeserializer2byteOpaque;
    iappctbyteorderlengthfield4byteopaque_SD::Deserializer_ByteOrderEvent4OP EventDeserializer4byteOpaque;
    iappctbyteorderlengthfield4byteundefendian_SD::Deserializer_ByteOrderEvent4UD EventDeserializer4byteUndef;
};

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_1byteLittle_Struct_OK)
{
    byteOrderMemberStruct input_data;
    input_data.DataInt8                    = static_cast<int8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data = {0x01, 0xAB};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field of Vector
    EXPECT_EQ(buffer[0], expect_data[0]);

    // Check the value of payload
    EXPECT_EQ(buffer[1], expect_data[1]);

    // Check the rest of the values in the buffer
    for (uint32_t i = 2; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 2byte Length Field and Little Endian with input size 257****
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_2byteLittle_Struct_InputSize_257_OK)
{
    byteOrderMemberStruct257 input_data;
    ara::core::Vector<uint8_t> expect_data = {0x03, 0x01, 0x01, 0x01};
    uint8_t buffer[261]; // the sizeArrayLengthField is considered 2 times, once in computeSerializedSize, and in maxSize.
                         // As a result the buffer has to account for the 4 bytes of the length field TWICE.
                         // Possibly because it creates a length field for the array that is inside the struct

    // Create input list values
    for (uint32_t i = 0; i < 256; i++)
    {
        input_data.DataInt8[i] = static_cast<uint8_t>(i);
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.DataInt8[256] = static_cast<uint8_t>(0xEE);
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer2byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 261; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 4byte Length Field and Little Endian with input size 65537**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_4byteLittle_Struct_InputSize_65537_OK)
{
    byteOrderMemberStruct65537 input_data;
    ara::core::Vector<uint8_t> expect_data = {0x05, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00};
    uint8_t buffer[65545]; // the sizeArrayLengthField is considered 2 times, once in computeSerializedSize, and in
                           // maxSize. As a result the buffer has to account for the 4 bytes of the length field TWICE.
                           // Possibly because it creates a length field for the array that is inside the struct

    // Create input list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        input_data.DataInt8[i] = static_cast<uint8_t>(i);
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.DataInt8[65536] = static_cast<uint8_t>(0xEE);
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer4byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field payload
    for (uint32_t i = 0; i < 65545; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 1byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_1byteBig_Struct_OK)
{
    byteOrderMemberStruct input_data;
    input_data.DataInt8                    = static_cast<int8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data = {0x01, 0xAB};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field of Vector
    EXPECT_EQ(buffer[0], expect_data[0]);

    // Check the value of payload
    EXPECT_EQ(buffer[1], expect_data[1]);

    // Check the rest of the values in the buffer
    for (uint32_t i = 2; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 2byte Length Field and Big Endian with input size 257****
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_2byteBig_Struct_InputSize_257_OK)
{
    byteOrderMemberStruct257 input_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x03, 0x01, 0x01};
    uint8_t buffer[261];

    // Create input list values
    for (uint32_t i = 0; i < 256; i++)
    {
        input_data.DataInt8[i] = static_cast<uint8_t>(i);
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.DataInt8[256] = static_cast<uint8_t>(0xEE);
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field payload
    for (uint32_t i = 0; i < 261; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 4byte Length Field and Big Endian with input size 65537**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_4byteBig_Struct_InputSize_65537_OK)
{
    byteOrderMemberStruct65537 input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x01, 0x00, 0x05, 0x00, 0x01, 0x00, 0x01};
    uint8_t buffer[65545];

    // Create input list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        input_data.DataInt8[i] = static_cast<uint8_t>(i);
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.DataInt8[65536] = static_cast<uint8_t>(0xEE);
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer4byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload.
    for (uint32_t i = 0; i < 65545; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 1byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_1byteOpaque_Struct_OK)
{
    byteOrderMemberStruct input_data;
    input_data.DataInt8                    = static_cast<int8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data = {0x01, 0xAB};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field of Vector
    EXPECT_EQ(buffer[0], expect_data[0]);

    // Check the value of payload
    EXPECT_EQ(buffer[1], expect_data[1]);

    // Check the rest of the values in the buffer
    for (uint32_t i = 2; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 2byte Length Field and Opaque with input size 257****
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_2byteOpaque_Struct_InputSize_257_OK)
{
    byteOrderMemberStruct257 input_data;
    ara::core::Vector<uint8_t> expect_data = {0x03, 0x01, 0x01, 0x01};
    uint8_t buffer[261];

    // Create input list values
    for (uint32_t i = 0; i < 256; i++)
    {
        input_data.DataInt8[i] = static_cast<uint8_t>(i);
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.DataInt8[256] = static_cast<uint8_t>(0xEE);
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field payload
    for (uint32_t i = 0; i < 261; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 4byte Length Field and Opaque with input size 65537**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialized Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_4byteOpaque_Struct_InputSize_65537_OK)
{
    byteOrderMemberStruct65537 input_data;
    ara::core::Vector<uint8_t> expect_data = {0x05, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00};
    uint8_t buffer[65545];

    // Create input list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        input_data.DataInt8[i] = static_cast<uint8_t>(i);
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.DataInt8[65536] = static_cast<uint8_t>(0xEE);
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 65545; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 2byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10269]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_2byteBig_Struct_OK)
{
    byteOrderMemberStruct input_data;
    input_data.DataInt8                    = static_cast<int8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x01, 0xAB};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload.
    for (uint32_t i = 0; i < 3; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer
    for (uint32_t i = 3; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Struct in case of 4byte Length Field and Undefined**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10270]}
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_LengthField_4byteUndefine_Struct_OK)
{
    byteOrderMemberStruct input_data;
    input_data.DataInt8                    = static_cast<int8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x00, 0x01, 0xAB};
    uint8_t buffer[128]                    = {0};
    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload.
    for (uint32_t i = 0; i < 5; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer
    for (uint32_t i = 5; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_1byteLittle_Struct_OK)
{
    byteOrderMemberStruct output_data;
    int8_t expect_data   = static_cast<int8_t>(0xAB);
    uint8_t buffer[2]    = {0x01, 0xAB};
    uint32_t output_size = 0;
    uint32_t expect_size = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data.DataInt8, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 2byte Length Field and Little Endian with buffer size 261**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_2byteLittle_Struct_InputSize_261_OK)
{
    byteOrderMemberStruct257 output_data;
    byteOrderMemberStruct257 expect_data;
    uint8_t buffer[261]  = {0x03, 0x01, 0x01, 0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 261;

    // Create input and expected list values
    for (uint32_t i = 0; i < 257; i++)
    {
        buffer[i + 4] = static_cast<uint8_t>(i);

        expect_data.DataInt8[i] = static_cast<uint8_t>(i);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 257; i++)
    {
        EXPECT_EQ(output_data.DataInt8[i], expect_data.DataInt8[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 4byte Length Field and Little Endian with buffer size 65545**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_4byteLittle_Struct_InputSize_65545_OK)
{
    byteOrderMemberStruct65537 output_data;
    byteOrderMemberStruct65537 expect_data;
    uint8_t buffer[65545] = {0x05, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00};
    uint32_t output_size  = 0;
    uint32_t expect_size  = 65545;

    // Create input and expected list values
    for (uint32_t i = 0; i < 65537; i++)
    {
        buffer[i + 8] = static_cast<uint8_t>(i);

        expect_data.DataInt8[i] = static_cast<uint8_t>(i);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    // Check the value of payload
    for (uint32_t i = 0; i < 65537; i++)
    {
        EXPECT_EQ(output_data.DataInt8[i], expect_data.DataInt8[i]);
    }

    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 1byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_1byteBig_Struct_OK)
{
    byteOrderMemberStruct output_data;
    int8_t expect_data   = static_cast<int8_t>(0xAB);
    uint8_t buffer[2]    = {0x01, 0xAB};
    uint32_t output_size = 0;
    uint32_t expect_size = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data.DataInt8, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 2byte Length Field and Big Endian with buffer size 261**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_2byteBig_Struct_InputSize_261_OK)
{
    byteOrderMemberStruct257 output_data;
    byteOrderMemberStruct257 expect_data;
    uint8_t buffer[261]  = {0x01, 0x03, 0x01, 0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 261;

    // Create input and expected list values
    for (uint32_t i = 0; i < 257; i++)
    {
        buffer[i + 4]           = static_cast<uint8_t>(i);
        expect_data.DataInt8[i] = static_cast<uint8_t>(i);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 257; i++)
    {
        EXPECT_EQ(output_data.DataInt8[i], expect_data.DataInt8[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 4byte Length Field and Big Endian with buffer size 65545**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_4byteBig_Struct_InputSize_65545_OK)
{
    byteOrderMemberStruct65537 output_data;
    byteOrderMemberStruct65537 expect_data;
    uint8_t buffer[65545] = {0x00, 0x01, 0x00, 0x05, 0x00, 0x01, 0x00, 0x01};
    uint32_t output_size  = 0;
    uint32_t expect_size  = 65545;

    // Create input and expected list values
    for (uint32_t i = 0; i < 65537; i++)
    {
        buffer[i + 8]           = static_cast<uint8_t>(i);
        expect_data.DataInt8[i] = static_cast<uint8_t>(i);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    // Check the value of payload
    for (uint32_t i = 0; i < 65537; i++)
    {
        EXPECT_EQ(output_data.DataInt8[i], expect_data.DataInt8[i]);
    }

    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 1byte Length Field and Opaque Endian**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_1byteOpaque_Struct_OK)
{
    byteOrderMemberStruct output_data;
    int8_t expect_data   = static_cast<int8_t>(0xAB);
    uint8_t buffer[2]    = {0x01, 0xAB};
    uint32_t output_size = 0;
    uint32_t expect_size = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data.DataInt8, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 2byte Length Field and Opaque with buffer size 261**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_2byteOpaque_Struct_InputSize_261_OK)
{
    byteOrderMemberStruct257 output_data;
    byteOrderMemberStruct257 expect_data;
    uint8_t buffer[261]  = {0x03, 0x01, 0x01, 0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 261;

    // Create expected list values
    for (uint32_t i = 0; i < 257; i++)
    {
        buffer[i + 4] = static_cast<uint8_t>(i);

        expect_data.DataInt8[i] = static_cast<uint8_t>(i);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 257; i++)
    {
        EXPECT_EQ(output_data.DataInt8[i], expect_data.DataInt8[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 4byte Length Field and Opaque with buffer size 65545**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_4byteOpaque_Struct_InputSize_65545_OK)
{
    byteOrderMemberStruct65537 output_data;
    byteOrderMemberStruct65537 expect_data;
    uint8_t buffer[65545] = {0x05, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00};
    uint32_t output_size  = 0;
    uint32_t expect_size  = 65545;

    // Create expected list values
    for (uint32_t i = 0; i < 65537; i++)
    {
        buffer[i + 8]           = static_cast<uint8_t>(i);
        expect_data.DataInt8[i] = static_cast<uint8_t>(i);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    // Check the value of payload
    for (uint32_t i = 0; i < 65537; i++)
    {
        EXPECT_EQ(output_data.DataInt8[i], expect_data.DataInt8[i]);
    }

    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 2byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialized payload is equal to the expected deserialized data
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_2byteBig_Struct_OK)
{
    byteOrderMemberStruct output_data;
    int8_t expect_data   = static_cast<int8_t>(0xAB);
    uint8_t buffer[3]    = {0x00, 0x01, 0xAB};
    uint32_t output_size = 0;
    uint32_t expect_size = 3;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data.DataInt8, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Structs_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Struct in case of 4byte Length Field and Undefined**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialized payload is equal to the expected deserialized data
///
/// @endverbatim
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_LengthField_4byteUndefine_Struct_OK)
{
    byteOrderMemberStruct output_data;
    int8_t expect_data   = static_cast<int8_t>(0xAB);
    uint8_t buffer[5]    = {0x00, 0x00, 0x00, 0x01, 0xAB};
    uint32_t output_size = 0;
    uint32_t expect_size = 5;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data.DataInt8, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

} // namespace testing
} // namespace templates
} // namespace com
