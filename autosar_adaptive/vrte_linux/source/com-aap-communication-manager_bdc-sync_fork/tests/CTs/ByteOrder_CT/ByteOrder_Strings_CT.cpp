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
/// @defgroup CT_ByteOrder_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_CT
///     :id: TS_CT_ByteOrder
///     :status: accepted
///     :tests: SWS_CM_10274, SWS_CM_10276, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: CT_ByteOrder_Test_Cases
///             :project: VRTE
/// @endverbatim
class ByteOrder_Strings_CT : public ::testing::Test
{
public:
    ByteOrder_Strings_CT()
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

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 1byte Length Field and Little Endian**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_1byteLittle_String_OK)
{
    ara::core::String input_data           = "ABCD";
    ara::core::Vector<uint8_t> expect_data = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 9; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 2byte Length Field and Little Endian with input size 256**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_2byteLittle_String_InputSize_256_OK)
{
    ara::core::String repeat_string        = "ABCDEFGH";
    ara::core::Vector<uint8_t> expect_data = {0x04, 0x01, 0xEF, 0xBB, 0xBF};
    ara::core::String input_data;
    uint8_t buffer[262] = {0};

    // Fill input data string
    for (uint32_t i = 0; i < 32; i++)
    {
        input_data.append(repeat_string);
    }

    // Fill expected data vector
    for (uint32_t i = 0; i < 32; i++)
    {
        expect_data.push_back(0x41); // A
        expect_data.push_back(0x42); // B
        expect_data.push_back(0x43); // C
        expect_data.push_back(0x44); // D
        expect_data.push_back(0x45); // E
        expect_data.push_back(0x46); // F
        expect_data.push_back(0x47); // G
        expect_data.push_back(0x48); // H
    }
    expect_data.push_back(0x00); //\n

    // Serialize
    EXPECT_EQ(EventSerializer2byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the value of payload
    for (uint32_t i = 2; i < 262; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << i;
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 4byte Length Field and Little Endian with input size 65536**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_4byteLittle_String_InputSize_65536_OK)
{
    ara::core::String repeat_string        = "ABCDEFGH";
    ara::core::Vector<uint8_t> expect_data = {0x04, 0x00, 0x01, 0x00, 0xEF, 0xBB, 0xBF};
    ara::core::String input_data;
    uint8_t buffer[65544] = {0};

    // Fill input data string
    for (uint32_t i = 0; i < 8192; i++)
    {
        input_data.append(repeat_string);
    }

    // Fill expected data vector
    for (uint32_t i = 0; i < 8192; i++)
    {
        expect_data.push_back(0x41); // A
        expect_data.push_back(0x42); // B
        expect_data.push_back(0x43); // C
        expect_data.push_back(0x44); // D
        expect_data.push_back(0x45); // E
        expect_data.push_back(0x46); // F
        expect_data.push_back(0x47); // G
        expect_data.push_back(0x48); // H
    }
    expect_data.push_back(0x00); //\n

    // Serialize
    EXPECT_EQ(EventSerializer4byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the value of payload
    for (uint32_t i = 4; i < 65544; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 1byte Length Field and Big Endian**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_1byteBig_String_OK)
{
    ara::core::String input_data           = "ABCD";
    ara::core::Vector<uint8_t> expect_data = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field
    EXPECT_EQ(buffer[0], expect_data[0]);

    // Check the value of payload
    for (uint32_t i = 1; i < 9; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 2byte Length Field and Big Endian with input size 256**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_2byteBig_String_InputSize_256_OK)
{
    ara::core::String repeat_string        = "ABCDEFGH";
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x04, 0xEF, 0xBB, 0xBF};
    ara::core::String input_data;
    uint8_t buffer[262] = {0};

    // Fill input and expected data.
    for (uint32_t i = 0; i < 32; i++)
    {
        input_data.append(repeat_string);

        expect_data.push_back(0x41); // A
        expect_data.push_back(0x42); // B
        expect_data.push_back(0x43); // C
        expect_data.push_back(0x44); // D
        expect_data.push_back(0x45); // E
        expect_data.push_back(0x46); // F
        expect_data.push_back(0x47); // G
        expect_data.push_back(0x48); // H
    }
    expect_data.push_back(0x00); //\n

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 262; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << i;
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 4byte Length Field and Big Endian with input size 65536**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_4byteBig_String_InputSize_65536_OK)
{
    ara::core::String repeat_string        = "ABCDEFGH";
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x01, 0x00, 0x04, 0xEF, 0xBB, 0xBF};
    ara::core::String input_data;
    uint8_t buffer[65544] = {0};

    // Fill input and expected data.
    for (uint32_t i = 0; i < 8192; i++)
    {
        input_data.append(repeat_string);

        expect_data.push_back(0x41); // A
        expect_data.push_back(0x42); // B
        expect_data.push_back(0x43); // C
        expect_data.push_back(0x44); // D
        expect_data.push_back(0x45); // E
        expect_data.push_back(0x46); // F
        expect_data.push_back(0x47); // G
        expect_data.push_back(0x48); // H
    }
    expect_data.push_back(0x00); //\n

    // Serialize
    EXPECT_EQ(EventSerializer4byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 65544; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 1byte Length Field and Opaque**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_1byteOpaque_String_OK)
{
    ara::core::String input_data           = "ABCD";
    ara::core::Vector<uint8_t> expect_data = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 9; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 2byte Length Field and Opaque with input size 256**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_2byteOpaque_String_InputSize_256_OK)
{
    ara::core::String repeat_string        = "ABCDEFGH";
    ara::core::Vector<uint8_t> expect_data = {0x04, 0x01, 0xEF, 0xBB, 0xBF};
    ara::core::String input_data;
    uint8_t buffer[262] = {0};

    // Fill input and expected data.
    for (uint32_t i = 0; i < 32; i++)
    {
        input_data.append(repeat_string);

        expect_data.push_back(0x41); // A
        expect_data.push_back(0x42); // B
        expect_data.push_back(0x43); // C
        expect_data.push_back(0x44); // D
        expect_data.push_back(0x45); // E
        expect_data.push_back(0x46); // F
        expect_data.push_back(0x47); // G
        expect_data.push_back(0x48); // H
    }
    expect_data.push_back(0x00); //\n

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field payload
    for (uint32_t i = 0; i < 262; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 4byte Length Field and Opaque with input size 65536**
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
//@ID{[SWS_CM_10274]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_4byteOpaque_String_InputSize_65536_OK)
{
    ara::core::String repeat_string        = "ABCDEFGH";
    ara::core::Vector<uint8_t> expect_data = {0x04, 0x00, 0x01, 0x00, 0xEF, 0xBB, 0xBF};
    ara::core::String input_data;
    uint8_t buffer[65544] = {0};

    // Fill input data string
    for (uint32_t i = 0; i < 8192; i++)
    {
        input_data.append(repeat_string);

        expect_data.push_back(0x41); // A
        expect_data.push_back(0x42); // B
        expect_data.push_back(0x43); // C
        expect_data.push_back(0x44); // D
        expect_data.push_back(0x45); // E
        expect_data.push_back(0x46); // F
        expect_data.push_back(0x47); // G
        expect_data.push_back(0x48); // H
    }
    expect_data.push_back(0x00); //\n

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 65544; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of String in case of 4byte Length Field and Undefined**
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
//@ID{[SWS_CM_10276]}
TEST_F(ByteOrder_Strings_CT, ByteOrder_Serialize_LengthField_4byteUndefine_String_OK)
{
    ara::core::String input_data           = "ABCD";
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x00, 0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 4; i < 12; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 12; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 1byte Length Field and Little Endian, last byte is not the
/// string terminator**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_1byteLittle_String_NOK)
{
    ara::core::String output_data = "";
    uint8_t buffer[9]             = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x01};
    uint32_t output_size          = 0;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), false);

    // Check the value of payload
    EXPECT_EQ(output_data.length(), 0);
    EXPECT_EQ(output_size, 0);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_1byteLittle_String_OK)
{
    ara::core::String output_data = "";
    ara::core::String expect_data = "ABCD";
    uint8_t buffer[9]             = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint32_t output_size          = 0;
    uint32_t expect_size          = 9;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 2byte Length Field and Little Endian with buffer size 262**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_2byteLittle_String_InputSize_262_OK)
{
    ara::core::String output_data, expected_data;
    ara::core::String repeat_string = "ABCDEFGH";
    uint8_t buffer[262]             = {0x04, 0x01, 0xEF, 0xBB, 0xBF};
    uint32_t output_size            = 0;
    uint32_t expect_size            = 262;

    // Fill input data buffer
    // Start filling from index 5 and for 8 bytes, each loop
    for (uint32_t i = 1; i < 33; i++)
    {
        // Start filling from index 5
        uint16_t buff_idx    = static_cast<uint16_t>((i * 8) - 3); // repeat_string.length() = 8
        buffer[buff_idx + 0] = 0x41;                               // A
        buffer[buff_idx + 1] = 0x42;                               // B
        buffer[buff_idx + 2] = 0x43;                               // C
        buffer[buff_idx + 3] = 0x44;                               // D
        buffer[buff_idx + 4] = 0x45;                               // E
        buffer[buff_idx + 5] = 0x46;                               // F
        buffer[buff_idx + 6] = 0x47;                               // G
        buffer[buff_idx + 7] = 0x48;                               // H
    }
    buffer[261] = 0x00; //\n

    // Fill expected data string
    for (uint32_t i = 0; i < 32; i++)
    {
        expected_data.append(repeat_string);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 256; i++)
    {
        EXPECT_EQ(output_data.at(i), expected_data.at(i));
    }

    // Check the value of payload
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 4byte Length Field and Little Endian with buffer size 65544**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_4byteLittle_String_InputSize_65544_OK)
{
    ara::core::String output_data, expected_data;
    ara::core::String repeat_string = "ABCDEFGH";
    uint8_t buffer[65544]           = {0x04, 0x00, 0x01, 0x00, 0xEF, 0xBB, 0xBF};
    uint32_t output_size            = 0;
    uint32_t expect_size            = 65544;

    // Fill input data buffer
    // Start filling from index 7 and for 8 bytes, each loop
    for (uint32_t i = 1; i < 8193; i++)
    {
        // Start filling from index 7
        uint16_t buff_idx    = static_cast<uint16_t>((i * 8) - 1); // repeat_string.length() = 8
        buffer[buff_idx + 0] = 0x41;                               // A
        buffer[buff_idx + 1] = 0x42;                               // B
        buffer[buff_idx + 2] = 0x43;                               // C
        buffer[buff_idx + 3] = 0x44;                               // D
        buffer[buff_idx + 4] = 0x45;                               // E
        buffer[buff_idx + 5] = 0x46;                               // F
        buffer[buff_idx + 6] = 0x47;                               // G
        buffer[buff_idx + 7] = 0x48;                               // H
    }
    buffer[65543] = 0x00; //\n

    // Fill expected data string
    for (uint32_t i = 0; i < 8192; i++)
    {
        expected_data.append(repeat_string);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(output_data.at(i), expected_data.at(i));
    }

    // Check the value of payload
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 1byte Length Field and Big Endian**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_1byteBig_String_OK)
{
    ara::core::String output_data = "";
    ara::core::String expect_data = "ABCD";
    uint8_t buffer[9]             = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint32_t output_size          = 0;
    uint32_t expect_size          = 9;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 2byte Length Field and Big Endian with buffer size 262**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_2byteBig_String_InputSize_262_OK)
{
    ara::core::String output_data, expected_data;
    ara::core::String repeat_string = "ABCDEFGH";
    uint8_t buffer[262]             = {0x01, 0x04, 0xEF, 0xBB, 0xBF};
    uint32_t output_size            = 0;
    uint32_t expect_size            = 262;

    // Fill input data buffer
    // Start filling from index 5 and for 8 bytes, each loop
    for (uint32_t i = 1; i < 33; i++)
    {
        // Start filling from index 5
        uint16_t buff_idx    = static_cast<uint16_t>((i * 8) - 3); // repeat_string.length() = 8
        buffer[buff_idx + 0] = 0x41;                               // A
        buffer[buff_idx + 1] = 0x42;                               // B
        buffer[buff_idx + 2] = 0x43;                               // C
        buffer[buff_idx + 3] = 0x44;                               // D
        buffer[buff_idx + 4] = 0x45;                               // E
        buffer[buff_idx + 5] = 0x46;                               // F
        buffer[buff_idx + 6] = 0x47;                               // G
        buffer[buff_idx + 7] = 0x48;                               // H
    }
    buffer[261] = 0x00; //\n

    // Fill expected data string
    for (uint32_t i = 0; i < 32; i++)
    {
        expected_data.append(repeat_string);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 256; i++)
    {
        EXPECT_EQ(output_data.at(i), expected_data.at(i));
    }

    // Check the value of payload
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 4byte Length Field and Big Endian with buffer size 65544**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_4byteBig_String_InputSize_65544_OK)
{
    ara::core::String output_data, expected_data;
    ara::core::String repeat_string = "ABCDEFGH";
    uint8_t buffer[65544]           = {0x00, 0x01, 0x00, 0x04, 0xEF, 0xBB, 0xBF};
    uint32_t output_size            = 0;
    uint32_t expect_size            = 65544;

    // Fill input data buffer
    // Start filling from index 7 and for 8 bytes, each loop
    for (uint32_t i = 1; i < 8193; i++)
    {
        // Start filling from index 7
        uint16_t buff_idx    = static_cast<uint16_t>((i * 8) - 1); // repeat_string.length() = 8
        buffer[buff_idx + 0] = 0x41;                               // A
        buffer[buff_idx + 1] = 0x42;                               // B
        buffer[buff_idx + 2] = 0x43;                               // C
        buffer[buff_idx + 3] = 0x44;                               // D
        buffer[buff_idx + 4] = 0x45;                               // E
        buffer[buff_idx + 5] = 0x46;                               // F
        buffer[buff_idx + 6] = 0x47;                               // G
        buffer[buff_idx + 7] = 0x48;                               // H
    }
    buffer[65543] = 0x00; //\n

    // Fill expected data string
    for (uint32_t i = 0; i < 8192; i++)
    {
        expected_data.append(repeat_string);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(output_data.at(i), expected_data.at(i));
    }

    // Check the value of payload
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 1byte Length Field and Opaque**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_1byteOpaque_String_OK)
{
    ara::core::String output_data = "";
    ara::core::String expect_data = "ABCD";
    uint8_t buffer[9]             = {0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint32_t output_size          = 0;
    uint32_t expect_size          = 9;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 2byte Length Field and Opaque with buffer size 262**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_2byteOpaque_String_InputSize_262_OK)
{
    ara::core::String output_data, expected_data;
    ara::core::String repeat_string = "ABCDEFGH";
    uint8_t buffer[262]             = {0x04, 0x01, 0xEF, 0xBB, 0xBF};
    uint32_t output_size            = 0;
    uint32_t expect_size            = 262;

    // Fill input data buffer
    // Start filling from index 5 and for 8 bytes, each loop
    for (uint32_t i = 1; i < 33; i++)
    {
        // Start filling from index 5
        uint16_t buff_idx    = static_cast<uint16_t>((i * 8) - 3); // repeat_string.length() = 8
        buffer[buff_idx + 0] = 0x41;                               // A
        buffer[buff_idx + 1] = 0x42;                               // B
        buffer[buff_idx + 2] = 0x43;                               // C
        buffer[buff_idx + 3] = 0x44;                               // D
        buffer[buff_idx + 4] = 0x45;                               // E
        buffer[buff_idx + 5] = 0x46;                               // F
        buffer[buff_idx + 6] = 0x47;                               // G
        buffer[buff_idx + 7] = 0x48;                               // H
    }
    buffer[261] = 0x00; //\n

    // Fill expected data string
    for (uint32_t i = 0; i < 32; i++)
    {
        expected_data.append(repeat_string);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 256; i++)
    {
        EXPECT_EQ(output_data.at(i), expected_data.at(i));
    }

    // Check the value of payload
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 4byte Length Field and Opaque with buffer size 65544**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_4byteOpaque_String_InputSize_65544_OK)
{
    ara::core::String output_data, expected_data;
    ara::core::String repeat_string = "ABCDEFGH";
    uint8_t buffer[65544]           = {0x04, 0x00, 0x01, 0x00, 0xEF, 0xBB, 0xBF};
    uint32_t output_size            = 0;
    uint32_t expect_size            = 65544;

    // Fill input data buffer
    // Start filling from index 7 and for 8 bytes, each loop
    for (uint32_t i = 1; i < 8193; i++)
    {
        // Start filling from index 7
        uint16_t buff_idx    = static_cast<uint16_t>((i * 8) - 1); // repeat_string.length() = 8
        buffer[buff_idx + 0] = 0x41;                               // A
        buffer[buff_idx + 1] = 0x42;                               // B
        buffer[buff_idx + 2] = 0x43;                               // C
        buffer[buff_idx + 3] = 0x44;                               // D
        buffer[buff_idx + 4] = 0x45;                               // E
        buffer[buff_idx + 5] = 0x46;                               // F
        buffer[buff_idx + 6] = 0x47;                               // G
        buffer[buff_idx + 7] = 0x48;                               // H
    }
    buffer[65543] = 0x00; //\n

    // Fill expected data string
    for (uint32_t i = 0; i < 8192; i++)
    {
        expected_data.append(repeat_string);
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(output_data.at(i), expected_data.at(i));
    }

    // Check the value of payload
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_2byteBig_String_OK)
{
    ara::core::String output_data = "";
    ara::core::String expect_data = "ABCD";
    uint8_t buffer[10]            = {0x00, 0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint32_t output_size          = 0;
    uint32_t expect_size          = 10;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of String in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_Strings_CT, ByteOrder_Deserialize_LengthField_4byteUndefine_String_OK)
{
    ara::core::String output_data = "";
    ara::core::String expect_data = "ABCD";
    uint8_t buffer[12]            = {0x00, 0x00, 0x00, 0x08, 0xEF, 0xBB, 0xBF, 0x41, 0x42, 0x43, 0x44, 0x00};
    uint32_t output_size          = 0;
    uint32_t expect_size          = 12;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

} // namespace testing
} // namespace templates
} // namespace com
