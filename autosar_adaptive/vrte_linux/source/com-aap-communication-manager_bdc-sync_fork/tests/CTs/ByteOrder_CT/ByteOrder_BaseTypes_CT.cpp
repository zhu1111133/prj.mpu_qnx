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
/// @defgroup CT_ByteOrder_BaseTypes_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_BaseTypes_CT
///     :id: TS_CT_ByteOrder
///     :status: accepted
///     :tests: SWS_CM_10172, SWS_CM_10036, PRS_SOMEIP_00369, SC_COM_GEN_SERIALIZERS
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: CT_ByteOrder_BaseTypes_Test_Cases
///             :project: VRTE
/// @endverbatim
class ByteOrder_BaseTypes_CT : public ::testing::Test
{
public:
    ByteOrder_BaseTypes_CT()
    {
    }

    iappctbyteorderlengthfield1bytelittleendian_SD::Serializer_ByteOrderEvent1LE EventSerializer1byteLittle;
    iappctbyteorderlengthfield2bytebigendian_SD::Serializer_ByteOrderEvent2BE EventSerializer2byteBig;
    iappctbyteorderlengthfield2byteopaque_SD::Serializer_ByteOrderEvent2OP EventSerializer2byteOpaque;

    iappctbyteorderlengthfield1bytelittleendian_SD::Deserializer_ByteOrderEvent1LE EventDeserializer1byteLittle;
    iappctbyteorderlengthfield2bytebigendian_SD::Deserializer_ByteOrderEvent2BE EventDeserializer2byteBig;
    iappctbyteorderlengthfield2byteopaque_SD::Deserializer_ByteOrderEvent2OP EventDeserializer2byteOpaque;
};

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write 1byte Length Field**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 1byte Length Field parameter
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_1byteLittle_OK)
{
    uint32_t sizeLengthField               = 1;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0x00, 0x00, 0x00};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield1bytelittleendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Write 2byte Length Field for Little Endian**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 2byte Length Field parameter for Little Endian
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_2byteLittle_OK)
{
    uint32_t sizeLengthField               = 2;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0xCD, 0x00, 0x00};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield2bytelittleendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Write 4byte Length Field for Little Endian**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 4byte Length Field parameter for Little Endian
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_4byteLittle_OK)
{
    uint32_t sizeLengthField               = 4;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0xCD, 0xAB, 0x89};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield4bytelittleendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Write 1byte Length Field for Big Endian**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 1byte Length Field parameter for Big Endian
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_1byteBig_OK)
{
    uint32_t sizeLengthField               = 1;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0x00, 0x00, 0x00};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield1bytebigendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Write 2byte Length Field for Big Endian**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 2byte Length Field parameter for Big Endian
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_2byteBig_OK)
{
    uint32_t sizeLengthField               = 2;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xCD, 0xEF, 0x00, 0x00};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield2bytebigendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Write 4byte Length Field for Big Endian**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 4byte Length Field parameter for Big Endian
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_4byteBig_OK)
{
    uint32_t sizeLengthField               = 4;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0x89, 0xAB, 0xCD, 0xEF};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield4bytebigendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write 1byte Length Field for Opaque**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 1byte Length Field parameter for Opaque
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_1byteOpaque_OK)
{
    uint32_t sizeLengthField               = 1;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0x00, 0x00, 0x00};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield1byteopaque_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write 2byte Length Field for Opaque**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 2byte Length Field parameter for Opaque
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_2byteOpaque_OK)
{
    uint32_t sizeLengthField               = 2;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0xCD, 0x00, 0x00};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield2byteopaque_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write 4byte Length Field for Opaque**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 4byte Length Field parameter for Opaque
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_4byteOpaque_OK)
{
    uint32_t sizeLengthField               = 4;
    uint32_t length                        = 0x89ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0xEF, 0xCD, 0xAB, 0x89};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield4byteopaque_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Write 4byte Length Field for Undefined**
///
/// **Test Steps**
///
///            1. Call writeLengthField function with 4byte Length Field parameter for Undefined
///
/// **Expected Result:**
///
///            1. Insert Length Field according to byte order
///
/// @endverbatim
//@ID{[SWS_CM_10172, PRS_SOMEIP_00369]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_WriteLengthField_LengthField_4byteUndefine_OK)
{
    uint32_t sizeLengthField               = 4;
    uint32_t length                        = 0x12345678;
    ara::core::Vector<uint8_t> expect_data = {0x12, 0x34, 0x56, 0x78};
    uint8_t buffer[128]                    = {0};
    iappctbyteorderlengthfield4byteundefendian_SD::writeLengthField(sizeLengthField, length, buffer);

    // Check the value of Length Field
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

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 1byte Length Field**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 1byte Length Field parameter
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_1byteLittle_OK)
{
    uint32_t sizeLengthField = 1;
    uint8_t buffer[1]        = {0x89};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0x89;
    iappctbyteorderlengthfield1bytelittleendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 2byte Length Field**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 2byte Length Field parameter
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_2byteLittle_OK)
{
    uint32_t sizeLengthField = 2;
    uint8_t buffer[2]        = {0xAB, 0x89};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0x89AB;
    iappctbyteorderlengthfield2bytelittleendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 4byte Length Field**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 4byte Length Field parameter
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_4byteLittle_OK)
{
    uint32_t sizeLengthField = 4;
    uint8_t buffer[4]        = {0xEF, 0xCD, 0xAB, 0x89};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0x89ABCDEF;
    iappctbyteorderlengthfield4bytelittleendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 1byte Length Field for Big Endian**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 1byte Length Field parameter for Big Endian
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_1byteBig_OK)
{
    uint32_t sizeLengthField = 1;
    uint8_t buffer[1]        = {0xAB};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0xAB;
    iappctbyteorderlengthfield1bytebigendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 2byte Length Field for Big Endian**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 2byte Length Field parameter for Big Endian
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_2byteBig_OK)
{
    uint32_t sizeLengthField = 2;
    uint8_t buffer[2]        = {0x00, 0xAB};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0xAB;
    iappctbyteorderlengthfield2bytebigendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read byte Length Field for Big Endian**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 4byte Length Field parameter for Big Endian
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_4byteBig_OK)
{
    uint32_t sizeLengthField = 4;
    uint8_t buffer[4]        = {0x89, 0xAB, 0xCD, 0xEF};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0x89ABCDEF;
    iappctbyteorderlengthfield4bytebigendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 1byte Length Field for Opaque**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 1byte Length Field parameter for Opaque
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_1byteOpaque_OK)
{
    uint32_t sizeLengthField = 1;
    uint8_t buffer[1]        = {0xAB};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0xAB;
    iappctbyteorderlengthfield1byteopaque_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 2byte Length Field for Opaque**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 2byte Length Field parameter for Opaque
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_2byteOpaque_OK)
{
    uint32_t sizeLengthField = 2;
    uint8_t buffer[2]        = {0xAB, 0x00};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0xAB;
    iappctbyteorderlengthfield2byteopaque_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 4byte Length Field for Opaque**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 4byte Length Field parameter for Opaque
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_4byteOpaque_OK)
{
    uint32_t sizeLengthField = 4;
    uint8_t buffer[4]        = {0x78, 0x56, 0x34, 0x12};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0x12345678;
    iappctbyteorderlengthfield4byteopaque_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read 4byte Length Field for Undefine**
///
/// **Test Steps**
///
///            1. Call readLengthField function with 4byte Length Field parameter for Undefine
///
/// **Expected Result:**
///
///            1. Return Length Field data
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_ReadLengthField_LengthField_4byteUndefine_OK)
{
    uint32_t sizeLengthField = 4;
    uint8_t buffer[4]        = {0x12, 0x34, 0x56, 0x78};
    uint32_t output_size     = 0;
    uint32_t expect_size     = 0x12345678;
    iappctbyteorderlengthfield4byteundefendian_SD::readLengthField(sizeLengthField, output_size, buffer);

    // Check the value of Length Field
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int8 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_bool_OK)
{
    bool input_data                        = true;
    ara::core::Vector<uint8_t> expect_data = {0x01};
    uint8_t buffer[1];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    EXPECT_EQ(buffer[0], expect_data[0]);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int8 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_UInt8_OK)
{
    uint8_t input_data                     = 0x01;
    ara::core::Vector<uint8_t> expect_data = {0x01};
    uint8_t buffer[1];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    EXPECT_EQ(buffer[0], expect_data[0]);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int8 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_SInt8_OK)
{
    int8_t input_data                      = -1;
    ara::core::Vector<uint8_t> expect_data = {0xFF};
    uint8_t buffer[1];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    EXPECT_EQ(buffer[0], expect_data[0]);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int16 in case of unnecessary byte order conversion**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_JudgeFalse_OK)
{
    int16_t input_data                     = 0x0123;
    ara::core::Vector<uint8_t> expect_data = {0x23, 0x01};
    uint8_t buffer[2];

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int16 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_UInt16_OK)
{
    uint16_t input_data                    = 0x0123;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23};
    uint8_t buffer[2];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int16 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_SInt16_OK)
{
    int16_t input_data                     = -1;
    ara::core::Vector<uint8_t> expect_data = {0xFF, 0xFF};
    uint8_t buffer[2];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int32 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_UInt32_OK)
{
    uint32_t input_data                    = 0x01234567;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23, 0x45, 0x67};
    uint8_t buffer[4];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int32 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_SInt32_OK)
{
    int32_t input_data                     = -1;
    ara::core::Vector<uint8_t> expect_data = {0xFF, 0xFF, 0xFF, 0xFF};
    uint8_t buffer[4];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int64 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_UInt64_OK)
{
    uint64_t input_data                    = 0x0123456789ABCDEF;
    ara::core::Vector<uint8_t> expect_data = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    uint8_t buffer[8];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 8; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int64 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_SInt64_OK)
{
    int64_t input_data                     = -1;
    ara::core::Vector<uint8_t> expect_data = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    uint8_t buffer[8];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 8; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int64 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_float_OK)
{
    float input_data                       = 3.14f; // Hex = 0x4048f5c3
    ara::core::Vector<uint8_t> expect_data = {0x40, 0x48, 0xF5, 0xC3};
    uint8_t buffer[4];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 4; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Int64 in case of Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload converting byte order
///
/// @endverbatim
//@ID{[SWS_CM_10036]}
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_Payload_double_OK)
{
    double input_data                      = 3.14; // Hex = 0x40091EB851EB851F
    ara::core::Vector<uint8_t> expect_data = {0x40, 0x09, 0x1E, 0xB8, 0x51, 0xEB, 0x85, 0x1F};
    uint8_t buffer[8];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of payload
    for (uint32_t i = 0; i < 8; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int8 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_bool_OK)
{
    bool output_data     = false;
    bool expect_data     = true;
    uint8_t buffer[1]    = {0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 1;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int8 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_UInt8_OK)
{
    uint8_t output_data  = 0;
    uint8_t expect_data  = 0x01;
    uint8_t buffer[1]    = {0x01};
    uint32_t output_size = 0;
    uint32_t expect_size = 1;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int8 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_SInt8_OK)
{
    int8_t output_data   = 0;
    int8_t expect_data   = -1;
    uint8_t buffer[1]    = {0xFF};
    uint32_t output_size = 0;
    uint32_t expect_size = 1;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int16 in case of unnecessary byte order conversion**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_JudgeFalse_OK)
{
    int16_t output_data  = 0;
    int16_t expect_data  = 0x2301;
    uint8_t buffer[2]    = {0x01, 0x23};
    uint32_t output_size = 0;
    uint32_t expect_size = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int16 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_UInt16_OK)
{
    uint16_t output_data = 0;
    uint16_t expect_data = 0x0123;
    uint8_t buffer[2]    = {0x01, 0x23};
    uint32_t output_size = 0;
    uint32_t expect_size = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int16 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_SInt16_OK)
{
    int16_t output_data  = 0;
    int16_t expect_data  = -1;
    uint8_t buffer[2]    = {0xFF, 0xFF};
    uint32_t output_size = 0;
    uint32_t expect_size = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int32 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_UInt32_OK)
{
    uint32_t output_data = 0;
    uint32_t expect_data = 0x01234567;
    uint8_t buffer[4]    = {0x01, 0x23, 0x45, 0x67};
    uint32_t output_size = 0;
    uint32_t expect_size = 4;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int32 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_SInt32_OK)
{
    int32_t output_data  = 0;
    int32_t expect_data  = -1;
    uint8_t buffer[4]    = {0xFF, 0xFF, 0xFF, 0xFF};
    uint32_t output_size = 0;
    uint32_t expect_size = 4;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int64 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_UInt64_OK)
{
    uint64_t output_data = 0;
    uint64_t expect_data = 0x0123456789ABCDEF;
    uint8_t buffer[8]    = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF};
    uint32_t output_size = 0;
    uint32_t expect_size = 8;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int64 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_SInt64_OK)
{
    int64_t output_data  = 0;
    int64_t expect_data  = -1;
    uint8_t buffer[8]    = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
    uint32_t output_size = 0;
    uint32_t expect_size = 8;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int64 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_float_OK)
{
    float output_data    = 0;
    float expect_data    = 3.14f;
    uint8_t buffer[8]    = {0x40, 0x48, 0xf5, 0xc3};
    uint32_t output_size = 0;
    uint32_t expect_size = 4;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_BaseTypes_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Int64 in case of Big Endian**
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
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_Payload_double_OK)
{
    double output_data   = 0;
    double expect_data   = 3.14;
    uint8_t buffer[8]    = {0x40, 0x09, 0x1E, 0xB8, 0x51, 0xEB, 0x85, 0x1F};
    uint32_t output_size = 0;
    uint32_t expect_size = 8;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check the value of payload
    EXPECT_EQ(output_data, expect_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Enum in case of 2byte Length Field and Opaque**
///
/// **Test Steps**
///
///            1. Call serialize function
///
/// **Expected Result:**
///
///            1. Serialize payload not converting byte order
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_Variant_Serialize_2byteOpaque_Enum_OK)
{
    enumData input_data                    = enumData::yesterday;
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00};
    uint8_t buffer[128]                    = {0};

    // Serialize
    EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0.
    for (uint32_t i = 2; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Enum in case of 2byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function with enumData::tomorrow which represents value 20048.
///
/// **Expected Result:**
///
///            1. Serialized data corresponds to two bytes in big endian order {4E, 50}.
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_Variant_Serialize_2byteBig_Enum_OK)
{
    enumData input_data                    = enumData::tomorrow;
    ara::core::Vector<uint8_t> expect_data = {0x4E, 0x50};
    uint8_t buffer[2];

    // Serialize
    EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call serializer of Enum in case of 2byte Length Field and Little Endian**
///
/// **Test Steps**
///
///            1. Call serialize function with enumData::tomorrow which represents value 20048.
///
/// **Expected Result:**
///
///            1. Serialized data corresponds to two bytes in little endian order {50, 4E}.
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_Variant_Serialize_2byteLittle_Enum_OK)
{
    enumData input_data                    = enumData::tomorrow;
    ara::core::Vector<uint8_t> expect_data = {0x50, 0x4E};
    uint8_t buffer[2];

    // Serialize
    EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value
    for (uint32_t i = 0; i < 2; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Enum in case of 4byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function with enumData::tomorrow which represents value 20048.
///
/// **Expected Result:**
///
///            1. Serialized data corresponds to two bytes in little endian order {00, 00, 4E, 50}.
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_Variant_Deserialize_2byteOpaque_Enum_OK)
{
    enumData output_data   = enumData::never;
    enumData expected_data = enumData::tomorrow;
    uint8_t buffer[2]      = {0x50, 0x4E};
    uint32_t output_size   = 0;
    uint32_t expect_size   = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check output
    EXPECT_EQ(output_data, expected_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Enum in case of 4byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function with enumData::tomorrow which represents value 20048.
///
/// **Expected Result:**
///
///            1. Serialized data corresponds to two bytes in little endian order {00, 00, 4E, 50}.
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_Variant_Deserialize_2byteBig_Enum_OK)
{
    enumData output_data   = enumData::never;
    enumData expected_data = enumData::tomorrow;
    uint8_t buffer[2]      = {0x4E, 0x50};
    uint32_t output_size   = 0;
    uint32_t expect_size   = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check output
    EXPECT_EQ(output_data, expected_data);
    EXPECT_EQ(output_size, expect_size);
}

/// @addtogroup CT_ByteOrder_Variant_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call deserializer of Enum in case of 4byte Length Field and Big Endian**
///
/// **Test Steps**
///
///            1. Call serialize function with enumData::tomorrow which represents value 20048.
///
/// **Expected Result:**
///
///            1. Serialized data corresponds to two bytes in little endian order {00, 00, 4E, 50}.
///
/// @endverbatim
TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_Variant_Deserialize_2byteLittle_Enum_OK)
{
    enumData output_data   = enumData::never;
    enumData expected_data = enumData::tomorrow;
    uint8_t buffer[2]      = {0x50, 0x4E};
    uint32_t output_size   = 0;
    uint32_t expect_size   = 2;

    // Deserialize
    EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

    // Check output
    EXPECT_EQ(output_data, expected_data);
    EXPECT_EQ(output_size, expect_size);
}

/***********************************************************************/
/** IMPORTANT: THESE TESTS IS NOT BUILD AS BITFIELDS ARE NOT SUPPORTED.*/
/***********************************************************************/

// TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_2byteOpaque_Bitfield_OK)
// {
//     bitfieldData input_data{1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1};
//     uint8_t expect_data[2] = {0b01011001, 0b00000110};
//     uint8_t buffer[2]      = {0};

//     // TODO: check how bitfields have to be serialized/deserialized?! Add additional tests for big- and little-endian.
//     // Serialize
//     EXPECT_EQ(EventSerializer2byteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);

//     // Check the value
//     EXPECT_EQ(buffer[0], expect_data[0]);
//     EXPECT_EQ(buffer[1], expect_data[1]);
// }

// TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_2byteOpaque_Bitfield_OK)
// {
//     bitfieldData output_data   = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
//     bitfieldData expected_data = {1, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1};
//     uint8_t buffer[2]          = {0b00111011, 0b00000100};
//     uint32_t output_size       = 0;
//     uint32_t expect_size       = 2;

//     EXPECT_EQ(EventDeserializer2byteOpaque.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

//     uint16_t* mem_output      = static_cast<uint16_t*>(static_cast<void*>(&output_data));
//     uint16_t* mem_expectation = static_cast<uint16_t*>(static_cast<void*>(&expected_data));
//     EXPECT_TRUE((*mem_output & 0b00000111'11111111) == (*mem_expectation & 0b00000111'11111111));
//     EXPECT_EQ(output_size, expect_size);
// }

// TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_2byteBig_Bitfield_OK)
// {
//     bitfieldData input_data{1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1};
//     // compiling the test on a little endian architecture, the expected data is swapped input data. Thus 10011010 is
//     // 01011001 with switching the bytes.
//     uint8_t expect_data[2] = {0b00000110, 0b01011001};
//     uint8_t buffer[2]      = {0};

//     // Serialize
//     EXPECT_EQ(EventSerializer2byteBig.serialize(buffer, sizeof(buffer), &input_data), true);

//     // Check the value
//     EXPECT_EQ(buffer[0], expect_data[0]);
//     EXPECT_EQ(buffer[1], expect_data[1]);
// }

// TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_2byteBig_Bitfield_OK)
// {
//     bitfieldData output_data   = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
//     // compiling the test on a little endian architecture, buffer is stored as 0b00000100'00111011
//     uint8_t buffer[2]          = {0b00111011, 0b00000100};
//     uint32_t output_size       = 0;
//     uint32_t expect_size       = 2;

//     EXPECT_EQ(EventDeserializer2byteBig.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

//     uint16_t* mem_output      = static_cast<uint16_t*>(static_cast<void*>(&output_data));
//     // compiling the test on a little endian architecture, the expected output is stored as 0b00111011'00000100
//     EXPECT_EQ(output_size, expect_size);
//     EXPECT_TRUE((*mem_output & 0b11111111'00000111) == (0b00111011'00000100));
// }

// TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Serialize_1byteLittle_Bitfield_OK)
// {
//     bitfieldData input_data{1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 1};
//     uint8_t expect_data[2] = {0b01011001, 0b00000110};
//     uint8_t buffer[2]      = {0};

//     EXPECT_EQ(EventSerializer1byteLittle.serialize(buffer, sizeof(buffer), &input_data), true);

//     EXPECT_EQ(buffer[0], expect_data[0]);
//     EXPECT_EQ(buffer[1], expect_data[1]);
// }

// TEST_F(ByteOrder_BaseTypes_CT, ByteOrder_BaseTypes_Deserialize_1byteLittle_Bitfield_OK)
// {
//     bitfieldData output_data   = {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
//     bitfieldData expected_data = {1, 1, 0, 1, 1, 1, 0, 0, 0, 0, 1};
//     uint8_t buffer[2]          = {0b00111011, 0b00000100};
//     uint32_t output_size       = 0;
//     uint32_t expect_size       = 2;

//     EXPECT_EQ(EventDeserializer1byteLittle.deserialize(buffer, sizeof(buffer), &output_data, &output_size), true);

//     uint16_t* mem_output      = static_cast<uint16_t*>(static_cast<void*>(&output_data));
//     uint16_t* mem_expectation = static_cast<uint16_t*>(static_cast<void*>(&expected_data));
//     EXPECT_TRUE((*mem_output & 0b00000111'11111111) == (*mem_expectation & 0b00000111'11111111));
//     EXPECT_EQ(output_size, expect_size);
// }

} // namespace testing
} // namespace templates
} // namespace com
