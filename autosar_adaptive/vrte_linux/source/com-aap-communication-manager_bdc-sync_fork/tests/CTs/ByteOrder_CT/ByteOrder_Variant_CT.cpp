#include "com/testing/ct/byteorder/iappctbyteorderlengthfield1bytelittleendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield2bytebigendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderlengthfield2byteopaque_serializer.h"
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
/// @defgroup CT_ByteOrder_Variant_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_Variant_CT
///     :id: TS_CT_ByteOrder
///     :status: accepted
///     :tests: SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: CT_ByteOrder_Variant_Test_Cases
///             :project: VRTE
/// @endverbatim
class ByteOrder_Variant_CT : public ::testing::Test
{
public:
    ByteOrder_Variant_CT()
    {
    }

    iappctbyteorderlengthfield1bytelittleendian_SD::Serializer_ByteOrderEvent1LE EventSerializer1byteLittle;
    iappctbyteorderlengthfield2bytebigendian_SD::Serializer_ByteOrderEvent2BE EventSerializer2byteBig;
    iappctbyteorderlengthfield2byteopaque_SD::Serializer_ByteOrderEvent2OP EventSerializer2byteOpaque;
    iappctbyteorderlengthfield4byteundefendian_SD::Serializer_ByteOrderEvent4UD EventSerializer4byteUndef;
    iappctbyteorderlengthfield4byteopaque_SD::Serializer_ByteOrderEvent4OP EventSerializer4byteOpaque;

    iappctbyteorderlengthfield1bytelittleendian_SD::Deserializer_ByteOrderEvent1LE EventDeserializer1byteLittle;
    iappctbyteorderlengthfield2bytebigendian_SD::Deserializer_ByteOrderEvent2BE EventDeserializer2byteBig;
    iappctbyteorderlengthfield2byteopaque_SD::Deserializer_ByteOrderEvent2OP EventDeserializer2byteOpaque;
    iappctbyteorderlengthfield4byteundefendian_SD::Deserializer_ByteOrderEvent4UD EventDeserializer4byteUndef;
    iappctbyteorderlengthfield4byteopaque_SD::Deserializer_ByteOrderEvent4OP EventDeserializer4byteOpaque;
};

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Variant in case of 1byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Serialize_LengthField_1byteLittle_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> input_data = static_cast<uint8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data           = {0x01, 0x01, 0xAB};
    uint8_t buffer[128]                              = {0};

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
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

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Variant in case of 2byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Serialize_LengthField_2byteOpaque_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> input_data = static_cast<uint8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data           = {0x01, 0x00, 0x01, 0x00, 0xAB};
    uint8_t buffer[128]                              = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint32_t i = 0; i < 5; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 5; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Variant in case of 4byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize Length Field and payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Serialize_LengthField_4byteOpaque_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> input_data = static_cast<uint8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data           = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xAB};
    uint8_t buffer[128]                              = {0};

    // Serialize
    EXPECT_EQ(EventSerializer4byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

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

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Variant in case of 2byte Length Field and Big Endian**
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
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Serialize_LengthField_2byteBig_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> input_data = static_cast<uint8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data           = {0x00, 0x01, 0x00, 0x01, 0xAB};
    uint8_t buffer[128]                              = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload.
    for (uint32_t i = 0; i < 5; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 5; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Variant in case of 4byte Length Field and undefined**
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
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Serialize_LengthField_4byteUndefine_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> input_data = static_cast<uint8_t>(0xAB);
    ara::core::Vector<uint8_t> expect_data           = {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0xAB};
    uint8_t buffer[128]                              = {0};

    // Serialize
    EXPECT_EQ(EventSerializer4byteUndef.serialize(buffer, sizeof(buffer), &input_data), true);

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

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Variant in case of 1byte Length Field and Little Endian**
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
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Deserialize_LengthField_1byteLittle_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> output_data;
    std::size_t expect_type = 0;
    uint8_t expect_data     = 0xAB;
    uint8_t buffer[3]       = {0x01, 0x01, 0xAB};
    uint32_t output_size    = 0;
    uint32_t expect_size    = 3;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the Variant type and size
    EXPECT_EQ(output_data.index(), expect_type);
    EXPECT_EQ(output_size, expect_size);

    // Check the value of payload
    EXPECT_EQ(*output_data.get<uint8_t>(), expect_data);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Variant in case of 2byte Length Field and Opaque**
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
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Deserialize_LengthField_2byteOpaque_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> output_data;
    std::size_t expect_type = 0;
    uint8_t expect_data     = 0xAB;
    uint8_t buffer[5]       = {0x01, 0x00, 0x01, 0x00, 0xAB};
    uint32_t output_size    = 0;
    uint32_t expect_size    = 5;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the Variant type and size
    EXPECT_EQ(output_data.index(), expect_type);
    EXPECT_EQ(output_size, expect_size);

    // Check the value of payload
    EXPECT_EQ(*output_data.get<uint8_t>(), expect_data);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Variant in case of 4byte Length Field and Opaque**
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
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Deserialize_LengthField_4byteOpaque_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> output_data;
    std::size_t expect_type = 0;
    uint8_t expect_data     = 0xAB;
    uint8_t buffer[9]       = {0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xAB};
    uint32_t output_size    = 0;
    uint32_t expect_size    = 9;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the Variant type and size
    EXPECT_EQ(output_data.index(), expect_type);
    EXPECT_EQ(output_size, expect_size);

    // Check the value of payload
    EXPECT_EQ(*output_data.get<uint8_t>(), expect_data);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Variant in case of 2byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Deserialize_LengthField_2byteBig_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> output_data;
    std::size_t expect_type = 0;
    uint8_t expect_data     = 0xAB;
    uint8_t buffer[5]       = {0x00, 0x01, 0x00, 0x01, 0xAB};
    uint32_t output_size    = 0;
    uint32_t expect_size    = 5;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the Variant type and size
    EXPECT_EQ(output_data.index(), expect_type);
    EXPECT_EQ(output_size, expect_size);

    // Check the value of payload
    EXPECT_EQ(*output_data.get<uint8_t>(), expect_data);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Variant in case of 4byte Length Field and Undefined**
///
/// **Test Steps**
///
///            1. Call deserialize function
///
/// **Expected Result:**
///
///            1. Deserialize payload converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_Variant_CT, ByteOrder_Variant_Deserialize_LengthField_4byteUndefine_Variant_OK)
{
    ara::core::Variant<uint8_t, uint32_t> output_data;
    std::size_t expect_type = 0;
    uint8_t expect_data     = 0xAB;
    uint8_t buffer[9]       = {0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0xAB};
    uint32_t output_size    = 0;
    uint32_t expect_size    = 9;

    // Deserialize
    EXPECT_EQ(EventDeserializer4byteUndef.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the Variant type and size
    EXPECT_EQ(output_data.index(), expect_type);
    EXPECT_EQ(output_size, expect_size);

    // Check the value of payload
    EXPECT_EQ(*output_data.get<uint8_t>(), expect_data);
}

} // namespace testing
} // namespace templates
} // namespace com
