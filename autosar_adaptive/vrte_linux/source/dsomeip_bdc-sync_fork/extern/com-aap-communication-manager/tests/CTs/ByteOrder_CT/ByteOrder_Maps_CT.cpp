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
/// @defgroup CT_ByteOrder_Maps_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_Maps_CT
///     :id: TS_CT_ByteOrder
///     :status: accepted
///     :tests: SWS_CM_10283, SWS_CM_10284, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: CT_ByteOrder_Maps_Test_Cases
///             :project: VRTE
/// @endverbatim
class ByteOrder_Maps_CT : public ::testing::Test
{
public:
    ByteOrder_Maps_CT()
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

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 1byte Length Field and Little Endian**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_1byteLittle_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> input_data = {{0x11, 0x22}, {0x33, 0x44}};
    ara::core::Vector<uint8_t> expect_data      = {0x04, 0x11, 0x22, 0x33, 0x44};
    uint8_t buffer[128]                         = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field
    EXPECT_EQ(buffer[0], expect_data[0]);

    // Check the value of payload
    for (uint32_t i = 1; i < 5; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 5; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 2byte Length Field and Little endian with data size 512 bytes**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_2bytelittle_Map_InputSize_256_OK)
{
    ara::core::Map<uint8_t, uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x02};
    uint8_t buffer[514];

    // Create input and expected list values
    for (uint32_t i = 0; i < 256; i++)
    {
        uint8_t key   = static_cast<uint8_t>(i);
        uint8_t value = static_cast<uint8_t>(i);

        input_data.insert({key, value});

        expect_data.push_back(key);
        expect_data.push_back(value);
    }

    // Serialize
    EXPECT_EQ(EventSerializer2byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 514; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 4byte Length Field and Little endian with data size 262144 bytes**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_4byteLittle_Map_InputSize_65538_OK)
{
    ara::core::Map<uint16_t, uint16_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x04, 0x00};
    uint8_t buffer[262148];

    // Create input and expectedlist values
    for (uint32_t i = 0; i < 65536; i++)
    {
        uint16_t key   = static_cast<uint16_t>(i);
        uint16_t value = static_cast<uint16_t>(i);

        input_data.insert({key, value});

        expect_data.push_back(static_cast<uint8_t>(key & 0xff));
        expect_data.push_back(static_cast<uint8_t>(key >> 8));
        expect_data.push_back(static_cast<uint8_t>(value & 0xff));
        expect_data.push_back(static_cast<uint8_t>(value >> 8));
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
    }

    // Serialize
    EXPECT_EQ(EventSerializer4byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the value of payload
    for (uint32_t i = 4; i < 262148; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 1byte Length Field and Opaque**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_1byteOpaque_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> input_data = {{0x11, 0x22}, {0x33, 0x44}};
    ara::core::Vector<uint8_t> expect_data      = {0x04, 0x11, 0x22, 0x33, 0x44};
    uint8_t buffer[128]                         = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field
    EXPECT_EQ(buffer[0], expect_data[0]);

    // Check the value of payload
    for (uint32_t i = 1; i < 5; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 5; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 2byte Length Field and Opaque with data size 512 bytes**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_2byteOpaque_Map_InputSize_256_OK)
{
    ara::core::Map<uint8_t, uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x02};
    uint8_t buffer[514];

    // Create input and expected list values
    for (uint32_t i = 0; i < 256; i++)
    {
        uint8_t key   = static_cast<uint8_t>(i);
        uint8_t value = static_cast<uint8_t>(i);

        input_data.insert({key, value});

        expect_data.push_back(key);
        expect_data.push_back(value);
    }

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length field and payload.
    for (uint32_t i = 0; i < 514; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 4byte Length Field and Opaque with data size 262144 bytes**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_4byteOpaque_Map_InputSize_65536_OK)
{
    ara::core::Map<uint16_t, uint16_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x04, 0x00};
    uint8_t buffer[262148];

    // Create input and expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        uint16_t key   = static_cast<uint16_t>(i);
        uint16_t value = static_cast<uint16_t>(i);

        input_data.insert({key, value});

        expect_data.push_back(static_cast<uint8_t>(key & 0xff));
        expect_data.push_back(static_cast<uint8_t>(key >> 8));
        expect_data.push_back(static_cast<uint8_t>(value & 0xff));
        expect_data.push_back(static_cast<uint8_t>(value >> 8));
    }

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 262148; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 2byte Length Field and Big Endian with data size 512 bytes**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_2byteBig_Map_InputSize_256_OK)
{
    ara::core::Map<uint8_t, uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x02, 0x00};
    uint8_t buffer[514];

    // Create input and expected list values
    for (uint32_t i = 0; i < 256; i++)
    {
        uint8_t key   = static_cast<uint8_t>(i);
        uint8_t value = static_cast<uint8_t>(i);

        input_data.insert({key, value});

        expect_data.push_back(key);
        expect_data.push_back(value);
    }

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 514; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 4byte Length Field and Big endian with data size 262148 bytes**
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
//@ID{[SWS_CM_10283]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_4byteBig_Map_InputSize_65536_OK)
{
    ara::core::Map<uint16_t, uint16_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x04, 0x00, 0x00};
    uint8_t buffer[262148];

    // Create input and expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        uint16_t key   = static_cast<uint16_t>(i);
        uint16_t value = static_cast<uint16_t>(i);

        input_data.insert({key, value});

        expect_data.push_back(static_cast<uint8_t>(key >> 8));
        expect_data.push_back(static_cast<uint8_t>(key & 0xff));
        expect_data.push_back(static_cast<uint8_t>(value >> 8));
        expect_data.push_back(static_cast<uint8_t>(value & 0xff));
    }

    // Serialize
    EXPECT_EQ(EventSerializer4byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 262148; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Map in case of 4byte Length Field and Undefined**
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
//@ID{[SWS_CM_10284]}
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Serialize_LengthField_4byteUndefine_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> input_data = {{0x11, 0x22}, {0x33, 0x44}};
    ara::core::Vector<uint8_t> expect_data      = {0x00, 0x00, 0x00, 0x04, 0x11, 0x22, 0x33, 0x44};
    uint8_t buffer[128]                         = {0};

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 8; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 8; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_1byteLittle_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data = {{0x11, 0x22}, {0x33, 0x44}};
    uint8_t buffer[5]                            = {0x04, 0x11, 0x22, 0x33, 0x44};
    uint32_t output_size                         = 0;
    uint32_t expect_size                         = 5;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data[0x11], expect_data[0x11]);
    EXPECT_EQ(output_data[0x33], expect_data[0x33]);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Little Endian with buffer size 514 bytes**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_2byteLittle_Map_InputSize_514_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data;
    uint8_t buffer[514]  = {0x00, 0x02};
    uint32_t output_size = 0;
    uint32_t expect_size = 514;

    // Create buffer values
    for (uint32_t i = 2; i < 514; i = i + 2)
    {
        uint8_t key   = static_cast<uint8_t>(i / 2);
        uint8_t value = static_cast<uint8_t>(i / 2);
        buffer[i]     = (key);
        buffer[i + 1] = (value);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 256; i++)
    {
        uint8_t key   = static_cast<uint8_t>(i);
        uint8_t value = static_cast<uint8_t>(i);
        expect_data.insert({key, value});
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 256; i++)
    {
        EXPECT_EQ(output_data[static_cast<uint8_t>(i)], expect_data[static_cast<uint8_t>(i)]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Little Endian with buffer size 262148 bytes**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_4byteLittle_Map_InputSize_262148_OK)
{
    ara::core::Map<uint16_t, uint16_t> output_data;
    ara::core::Map<uint16_t, uint16_t> expect_data;
    uint8_t buffer[262148] = {0x00, 0x00, 0x04, 0x00};
    uint32_t output_size   = 0;
    uint32_t expect_size   = 262148;

    // Create buffer values
    for (uint32_t i = 4; i < 262148; i = i + 4)
    {
        uint16_t key   = static_cast<uint16_t>(i / 4);
        uint16_t value = static_cast<uint16_t>(i / 4);
        buffer[i]      = static_cast<uint8_t>(key & 0xff);
        buffer[i + 1]  = static_cast<uint8_t>(key >> 8);
        buffer[i + 2]  = static_cast<uint8_t>(value & 0xff);
        buffer[i + 3]  = static_cast<uint8_t>(value >> 8);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        uint16_t key   = static_cast<uint16_t>(i);
        uint16_t value = static_cast<uint16_t>(i);
        expect_data.insert({key, value});
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(output_data[static_cast<uint16_t>(i)], expect_data[static_cast<uint16_t>(i)]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Opaque**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_1byteOpaque_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data = {{0x11, 0x22}, {0x33, 0x44}};
    uint8_t buffer[5]                            = {0x04, 0x11, 0x22, 0x33, 0x44};
    uint32_t output_size                         = 0;
    uint32_t expect_size                         = 5;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data[0x11], expect_data[0x11]);
    EXPECT_EQ(output_data[0x33], expect_data[0x33]);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Opaque with buffer size 514 bytes**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_2byteOpaque_Map_InputSize_514_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data;
    uint8_t buffer[514]  = {0x00, 0x02};
    uint32_t output_size = 0;
    uint32_t expect_size = 514;

    // Create buffer values
    for (uint32_t i = 2; i < 514; i = i + 2)
    {
        uint8_t key   = static_cast<uint8_t>(i / 2);
        uint8_t value = static_cast<uint8_t>(i / 2);
        buffer[i]     = (key);
        buffer[i + 1] = (value);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 256; i++)
    {
        uint8_t key   = static_cast<uint8_t>(i);
        uint8_t value = static_cast<uint8_t>(i);
        expect_data.insert({key, value});
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 256; i++)
    {
        EXPECT_EQ(output_data[static_cast<uint8_t>(i)], expect_data[static_cast<uint8_t>(i)]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Opaque with buffer size 262148 bytes**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_4byteOpaque_Map_InputSize_262148_OK)
{
    ara::core::Map<uint16_t, uint16_t> output_data;
    ara::core::Map<uint16_t, uint16_t> expect_data;
    uint8_t buffer[262148] = {0x00, 0x00, 0x04, 0x00};
    uint32_t output_size   = 0;
    uint32_t expect_size   = 262148;

    // Create buffer values
    for (uint32_t i = 4; i < 262148; i = i + 4)
    {
        uint16_t key   = static_cast<uint16_t>(i / 4);
        uint16_t value = static_cast<uint16_t>(i / 4);
        buffer[i]      = static_cast<uint8_t>(key & 0xff);
        buffer[i + 1]  = static_cast<uint8_t>(key >> 8);
        buffer[i + 2]  = static_cast<uint8_t>(value & 0xff);
        buffer[i + 3]  = static_cast<uint8_t>(value >> 8);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        uint16_t key   = static_cast<uint16_t>(i);
        uint16_t value = static_cast<uint16_t>(i);
        expect_data.insert({key, value});
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(output_data[static_cast<uint16_t>(i)], expect_data[static_cast<uint16_t>(i)]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Big Endian**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_1byteBig_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data = {{0x11, 0x22}, {0x33, 0x44}};
    uint8_t buffer[5]                            = {0x04, 0x11, 0x22, 0x33, 0x44};
    uint32_t output_size                         = 0;
    uint32_t expect_size                         = 5;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data[0x11], expect_data[0x11]);
    EXPECT_EQ(output_data[0x33], expect_data[0x33]);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Big Endian with buffer size 514 bytes**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_2byteBig_Map_InputSize_514_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data;
    uint8_t buffer[514]  = {0x02, 0x00};
    uint32_t output_size = 0;
    uint32_t expect_size = 514;

    // Create buffer values
    for (uint32_t i = 2; i < 514; i = i + 2)
    {
        uint8_t key   = static_cast<uint8_t>(i / 2);
        uint8_t value = static_cast<uint8_t>(i / 2);
        buffer[i]     = (key);
        buffer[i + 1] = (value);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 256; i++)
    {
        uint8_t key   = static_cast<uint8_t>(i);
        uint8_t value = static_cast<uint8_t>(i);
        expect_data.insert({key, value});
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 256; i++)
    {
        EXPECT_EQ(output_data[static_cast<uint8_t>(i)], expect_data[static_cast<uint8_t>(i)])
            << "Failed in iteration: " << i << std::endl;
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 1byte Length Field and Big Endian with buffer size 262148 bytes**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_4byteBig_Map_InputSize_262148_OK)
{
    ara::core::Map<uint16_t, uint16_t> output_data;
    ara::core::Map<uint16_t, uint16_t> expect_data;
    uint8_t buffer[262148] = {0x00, 0x04, 0x00, 0x00};
    uint32_t output_size   = 0;
    uint32_t expect_size   = 262148;

    // Create buffer values
    for (uint32_t i = 4; i < 262148; i = i + 4)
    {
        uint16_t key   = static_cast<uint16_t>(i / 4);
        uint16_t value = static_cast<uint16_t>(i / 4);
        buffer[i]      = static_cast<uint8_t>(key >> 8);
        buffer[i + 1]  = static_cast<uint8_t>(key & 0xff);
        buffer[i + 2]  = static_cast<uint8_t>(value >> 8);
        buffer[i + 3]  = static_cast<uint8_t>(value & 0xff);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        uint16_t key   = static_cast<uint16_t>(i);
        uint16_t value = static_cast<uint16_t>(i);
        expect_data.insert({key, value});
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(output_data[static_cast<uint16_t>(i)], expect_data[static_cast<uint16_t>(i)]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Maps_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Map in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_Maps_CT, ByteOrder_Maps_Deserialize_LengthField_4byteUndefine_Map_OK)
{
    ara::core::Map<uint8_t, uint8_t> output_data;
    ara::core::Map<uint8_t, uint8_t> expect_data = {{0x11, 0x22}, {0x33, 0x44}};
    uint8_t buffer[8]                            = {0x00, 0x00, 0x00, 0x04, 0x11, 0x22, 0x33, 0x44};
    uint32_t output_size                         = 0;
    uint32_t expect_size                         = 8;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data[0x11], expect_data[0x11]);
    EXPECT_EQ(output_data[0x33], expect_data[0x33]);
    EXPECT_EQ(output_size, expect_size);
}

} // namespace testing
} // namespace templates
} // namespace com
