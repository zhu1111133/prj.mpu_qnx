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
/// @defgroup CT_ByteOrder_ArraysVectors_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_ArraysVectors_CT
///     :id: TS_CT_ByteOrder
///     :status: accepted
///     :tests: SWS_CM_10280, SWS_CM_10281, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: CT_ByteOrder_ArraysVectors_Test_Cases
///             :project: VRTE
/// @endverbatim
class ByteOrder_ArraysVectors_CT : public ::testing::Test
{
public:
    ByteOrder_ArraysVectors_CT()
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

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint8 in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10280]}
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_1byteLittle_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> input_data = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data  = {0x02, 0x01, 0x23};
    uint8_t buffer[128]                     = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 3; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 3; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint8 in case of 2byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10280]}
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteOpaque_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> input_data = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data  = {0x02, 0x00, 0x01, 0x23};
    uint8_t buffer[128]                     = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 4; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint8 in case of 4byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
//@ID{[SWS_CM_10280]}
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteOpaque_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> input_data = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data  = {0x02, 0x00, 0x00, 0x00, 0x01, 0x23};
    uint8_t buffer[128]                     = {0};
    ;

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 6; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 6; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint8 in case of 2byte Length Field and Big Endian**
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
//@ID{[SWS_CM_10280]}
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteBig_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> input_data = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data  = {0x00, 0x02, 0x01, 0x23};
    uint8_t buffer[128]                     = {0};
    ;

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 4; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint8 in case of 4byte Length Field and Undefined**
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
//@ID{[SWS_CM_10281]}
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteUndefine_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> input_data = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data  = {0x00, 0x00, 0x00, 0x02, 0x01, 0x23};
    uint8_t buffer[128]                     = {0};
    ;

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 6; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 6; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint8 in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_1byteLittle_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> output_data;
    ara::core::Array<uint8_t, 2> expect_data = {0x01, 0x23};
    uint8_t buffer[3]                        = {0x02, 0x01, 0x23};
    uint32_t output_size                     = 0;
    uint32_t expect_size                     = 3;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint8 in case of 2byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteOpaque_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> output_data;
    ara::core::Array<uint8_t, 2> expect_data = {0x01, 0x23};
    uint8_t buffer[4]                        = {0x02, 0x00, 0x01, 0x23};
    uint32_t output_size                     = 0;
    uint32_t expect_size                     = 4;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }

    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint8 in case of 4byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteOpaque_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> output_data;
    ara::core::Array<uint8_t, 2> expect_data = {0x01, 0x23};
    uint8_t buffer[6]                        = {0x02, 0x00, 0x00, 0x00, 0x01, 0x23};
    uint32_t output_size                     = 0;
    uint32_t expect_size                     = 6;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }

    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint8 in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteBig_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> output_data;
    ara::core::Array<uint8_t, 2> expect_data = {0x01, 0x23};
    uint8_t buffer[4]                        = {0x00, 0x02, 0x01, 0x23};
    uint32_t output_size                     = 0;
    uint32_t expect_size                     = 4;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }

    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint8 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteUndefine_ArrayUint8_OK)
{
    ara::core::Array<uint8_t, 2> output_data;
    ara::core::Array<uint8_t, 2> expect_data = {0x01, 0x23};
    uint8_t buffer[6]                        = {0x00, 0x00, 0x00, 0x02, 0x01, 0x23};
    uint32_t output_size                     = 0;
    uint32_t expect_size                     = 6;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint64 in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_1byteLittle_OK)
{
    ara::core::Array<uint64_t, 2> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data
        = {0x10, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint8_t buffer[128] = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 17; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 17; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint64 in case of 2byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteOpaque_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data
        = {0x10, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint8_t buffer[128] = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 18; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 18; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint64 in case of 4byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteOpaque_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data   = {0x10, 0x00, 0x00, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45,
                                              0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint8_t buffer[128]                      = {0};

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 20; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 20; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint64 in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteBig_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data
        = {0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t buffer[128] = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 18; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 18; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of ArrayUint64 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteUndefine_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data   = {0x00, 0x00, 0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB,
                                              0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t buffer[128]                      = {0};

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 20; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 20; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint64 in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_1byteLittle_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> output_data;
    ara::core::Array<uint64_t, 2> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[17]
        = {0x10, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint32_t output_size = 0;
    uint32_t expect_size = 17;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint64 in case of 2byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteOpaque_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> output_data;
    ara::core::Array<uint64_t, 2> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[18]
        = {0x10, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint32_t output_size = 0;
    uint32_t expect_size = 18;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint64 in case of 4byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteOpaque_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> output_data;
    ara::core::Array<uint64_t, 2> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[20]                        = {0x10, 0x00, 0x00, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45,
                          0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint32_t output_size                      = 0;
    uint32_t expect_size                      = 20;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint64 in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteBig_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> output_data;
    ara::core::Array<uint64_t, 2> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[18]
        = {0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint32_t output_size = 0;
    uint32_t expect_size = 18;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of ArrayUint64 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteUndefine_ArrayUint64_OK)
{
    ara::core::Array<uint64_t, 2> output_data;
    ara::core::Array<uint64_t, 2> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[20]                        = {0x00, 0x00, 0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB,
                          0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint32_t output_size                      = 0;
    uint32_t expect_size                      = 20;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 1byte Length Field, Little Endian and data size larger than 256**
///
/// **Test Steps**
///
///            1. Call serialize function with size larger than 256 (greater than 1byte length field).
///
/// **Expected Result:**
///
///            1. Serialize method returns false and the buffer is empty.
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, DISABLED_ByteOrder_ArraysVectors_Serialize_LengthField_1byteLittle_VectorUint8_NOK)
{
    ara::core::Vector<uint8_t> input_data;
    uint8_t buffer[257] = {0};

    // Check the value of Length Field
    for (uint32_t i = 0; i < 257; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
    }
    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), false);

    // Check the value of payload
    for (uint32_t i = 0; i < 257; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_1byteLittle_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> input_data  = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data = {0x02, 0x01, 0x23};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 3; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 3; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 2byte Length Field and Little with input size 258**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Serialize_LengthField_2byteLittle_VectorUint8_InputSize_258_OK)
{
    ara::core::Vector<uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x02, 0x01};
    uint8_t buffer[260];

    // Create input and expected list values
    for (uint32_t i = 0; i < 257; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.push_back(static_cast<uint8_t>(0xEE));
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer2byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 260; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 4byte Length Field and Little endian with input size 65537**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Serialize_LengthField_4byteLittle_VectorUint8_InputSize_65537_OK)
{
    ara::core::Vector<uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x00, 0x01, 0x00};
    uint8_t buffer[65541];

    // Create input and expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.push_back(static_cast<uint8_t>(0xEE));
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer4byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check value of Length Field and the value of payload
    for (uint32_t i = 0; i < 65536; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 1byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_1byteOpaque_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> input_data  = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data = {0x02, 0x01, 0x23};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload.
    for (uint32_t i = 0; i < 3; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 3; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 2byte Length Field and Opaque with input size 258**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Serialize_LengthField_2byteOpaque_VectorUint8_InputSize_258_OK)
{
    ara::core::Vector<uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x02, 0x01};
    uint8_t buffer[260];

    // Create input and expected list values
    for (uint32_t i = 0; i < 257; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.push_back(static_cast<uint8_t>(0xEE));
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 260; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 4byte Length Field and Opaque with input size 65537**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Serialize_LengthField_4byteOpaque_VectorUint8_InputSize_65537_OK)
{
    ara::core::Vector<uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x00, 0x01, 0x00};
    uint8_t buffer[65541];

    // Create input and expected list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.push_back(static_cast<uint8_t>(0xEE));
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 65541; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 1byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_1byteBig_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> input_data  = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data = {0x02, 0x01, 0x23};
    uint8_t buffer[3];

    // Serialize
    EXPECT_EQ(EventSerializer1byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 3; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 2byte Length Field and Big Endian with input size 258**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteBig_VectorUint8_InputSize_258_OK)
{
    ara::core::Vector<uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x02};
    uint8_t buffer[260];

    // Create input list values
    for (uint32_t i = 0; i < 257; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.push_back(static_cast<uint8_t>(0xEE));
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 260; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 4byte Length Field and Big Endian with input size 65537**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteBig_VectorUint8_InputSize_65537_OK)
{
    ara::core::Vector<uint8_t> input_data;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x01, 0x00, 0x01};
    uint8_t buffer[65541];

    // Create input list values
    for (uint32_t i = 0; i < 65536; i++)
    {
        input_data.push_back(static_cast<uint8_t>(i));
        expect_data.push_back(static_cast<uint8_t>(i));
    }
    input_data.push_back(static_cast<uint8_t>(0xEE));
    expect_data.push_back(static_cast<uint8_t>(0xEE));

    // Serialize
    EXPECT_EQ(EventSerializer4byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 65541; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]) << "Failed in iteration: " << i << std::endl;
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint8 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteUndefine_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> input_data  = {0x01, 0x23};
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x00, 0x02, 0x01, 0x23};
    uint8_t buffer[128];

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 6; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 1byte Length Field and little endian,
///              with input size larger than 256 (1byte length)**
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
TEST_F(ByteOrder_ArraysVectors_CT, DISABLED_ByteOrder_ArraysVectors_Deserialize_LengthField_1byteLittle_VectorUint8_NOK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data = {0x23, 0x45};
    uint8_t buffer[257]                    = {0xFF, 0x23, 0x45};
    uint32_t output_size                   = 0;
    uint32_t expect_size                   = 0;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer) + 1, &output_data, &output_size), false);

    // Check the value of payload
    EXPECT_TRUE(output_data.empty());
    EXPECT_EQ(output_size, 0);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_1byteLittle_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23};
    uint8_t buffer[3]                      = {0x02, 0x01, 0x23};
    uint32_t output_size                   = 0;
    uint32_t expect_size                   = 3;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 2byte Length Field and little endian, with input size 260**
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
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Deserialize_LengthField_2byteLittle_VectorUint8_InputSize_260_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data;
    uint8_t buffer[260]  = {0x02, 0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 260;

    // Create input list values
    for (uint32_t i = 2; i < 260; i++)
    {
        buffer[i] = static_cast<uint8_t>(i - 2);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 258; i++)
    {
        expect_data.push_back(static_cast<uint8_t>(i));
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 258; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 4byte Length Field and little endian, with input size 65541**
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
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Deserialize_LengthField_4byteLittle_VectorUint8_InputSize_65541_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data;
    uint8_t buffer[65541] = {0x01, 0x00, 0x01, 0x00};
    uint32_t output_size  = 0;
    uint32_t expect_size  = 65541;

    // Create input list values
    for (uint32_t i = 4; i < 65541; i++)
    {
        buffer[i] = static_cast<uint8_t>(i - 4);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65537; i++)
    {
        expect_data.push_back(static_cast<uint8_t>(i));
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65537; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 1byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_1byteBig_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23};
    uint8_t buffer[3]                      = {0x02, 0x01, 0x23};
    uint32_t output_size                   = 0;
    uint32_t expect_size                   = 3;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 2byte Length Field and Big endian, with input size 260**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteBig_VectorUint8_InputSize_260_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data;
    uint8_t buffer[260]  = {0x01, 0x02};
    uint32_t output_size = 0;
    uint32_t expect_size = 260;

    // Create input list values
    for (uint32_t i = 2; i < 260; i++)
    {
        buffer[i] = static_cast<uint8_t>(i - 2);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 258; i++)
    {
        expect_data.push_back(static_cast<uint8_t>(i));
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 258; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 4byte Length Field and Big endian, with input size 65541**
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
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Deserialize_LengthField_4byteBig_VectorUint8_InputSize_65541_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data;
    uint8_t buffer[65541] = {0x00, 0x01, 0x00, 0x01};
    uint32_t output_size  = 0;
    uint32_t expect_size  = 65541;

    // Create input list values
    for (uint32_t i = 4; i < 65541; i++)
    {
        buffer[i] = static_cast<uint8_t>(i - 4);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65537; i++)
    {
        expect_data.push_back(static_cast<uint8_t>(i));
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65537; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 1byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_1byteOpaque_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23};
    uint8_t buffer[3]                      = {0x02, 0x01, 0x23};
    uint32_t output_size                   = 0;
    uint32_t expect_size                   = 3;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 2byte Length Field and Opaque, with input size 260**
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
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Deserialize_LengthField_2byteOpaque_VectorUint8_InputSize_260_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data;
    uint8_t buffer[260]  = {0x02, 0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 260;

    // Create input list values
    for (uint32_t i = 2; i < 260; i++)
    {
        buffer[i] = static_cast<uint8_t>(i - 2);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 258; i++)
    {
        expect_data.push_back(static_cast<uint8_t>(i));
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 258; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 4byte Length Field and Opaque, with input size 65541**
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
TEST_F(ByteOrder_ArraysVectors_CT,
       ByteOrder_ArraysVectors_Deserialize_LengthField_4byteOpaque_VectorUint8_InputSize_65541_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data;
    uint8_t buffer[65541] = {0x01, 0x00, 0x01, 0x00};
    uint32_t output_size  = 0;
    uint32_t expect_size  = 65541;

    // Create input list values
    for (uint32_t i = 4; i < 65541; i++)
    {
        buffer[i] = static_cast<uint8_t>(i - 4);
    }

    // Create expected list values
    for (uint32_t i = 0; i < 65537; i++)
    {
        expect_data.push_back(static_cast<uint8_t>(i));
    }

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 65537; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint8 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteUndefine_VectorUint8_OK)
{
    ara::core::Vector<uint8_t> output_data;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23};
    uint8_t buffer[6]                      = {0x00, 0x00, 0x00, 0x02, 0x01, 0x23};
    uint32_t output_size                   = 0;
    uint32_t expect_size                   = 6;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint64 in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_1byteLittle_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data
        = {0x10, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint8_t buffer[128];

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 17; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint64 in case of 2byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteOpaque_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data
        = {0x10, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint8_t buffer[128];

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 18; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint64 in case of 4byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload in uint8 buffer
///
/// @endverbatim
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteOpaque_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data = {0x10, 0x00, 0x00, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45,
                                              0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint8_t buffer[128];

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 20; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint64 in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_2byteBig_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data
        = {0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t buffer[128];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 18; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of VectorUint64 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Serialize_LengthField_4byteUndefine_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> input_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB,
                                              0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t buffer[128];

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 20; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint64 in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_1byteLittle_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> output_data;
    ara::core::Vector<uint64_t> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[17]
        = {0x10, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint32_t output_size = 0;
    uint32_t expect_size = 17;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint64 in case of 2byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteOpaque_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> output_data;
    ara::core::Vector<uint64_t> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[18]
        = {0x10, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45, 0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint32_t output_size = 0;
    uint32_t expect_size = 18;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint64 in case of 4byte Length Field and Opaque**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteOpaque_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> output_data;
    ara::core::Vector<uint64_t> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[20]                      = {0x10, 0x00, 0x00, 0x00, 0xEF, 0xCD, 0xAB, 0x89, 0x67, 0x45,
                          0x23, 0x01, 0x10, 0x32, 0x54, 0x76, 0x98, 0xBA, 0xDC, 0xFE};
    uint32_t output_size                    = 0;
    uint32_t expect_size                    = 20;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint64 in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_2byteBig_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> output_data;
    ara::core::Vector<uint64_t> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[18]
        = {0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint32_t output_size = 0;
    uint32_t expect_size = 18;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_ArraysVectors_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of VectorUint64 in case of 4byte Length Field and Undefined**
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
TEST_F(ByteOrder_ArraysVectors_CT, ByteOrder_ArraysVectors_Deserialize_LengthField_4byteUndefine_VectorUint64_OK)
{
    ara::core::Vector<uint64_t> output_data;
    ara::core::Vector<uint64_t> expect_data = {0x0123456789ABCDEF, 0xFEDCBA9876543210};
    uint8_t buffer[20]                      = {0x00, 0x00, 0x00, 0x10, 0x01, 0x23, 0x45, 0x67, 0x89, 0xAB,
                          0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint32_t output_size                    = 0;
    uint32_t expect_size                    = 20;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(output_data[i], expect_data[i]);
    }
    EXPECT_EQ(output_size, expect_size);
}

} // namespace testing
} // namespace templates
} // namespace com
