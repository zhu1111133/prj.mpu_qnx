//=================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
/// @copyright (c) 2023-2024 ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================
//
/// @file      ByteOrder_Structs_CT.cpp
/// @brief     This component test case is to verify byte order on structs.
//=================================================================================

#include "com/testing/ct/byteorder/iappctbyteorderbytebigendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderbytelittleendian_serializer.h"
#include "com/testing/ct/byteorder/iappctbyteorderbyteopaque_serializer.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::byteorder;

/// @brief Byte Order Structs Component Test
///
/// @page CT_ByteOrderStruct
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_Structs_CT
///     :id: TS_CT_ByteOrder_Structs
///     :status: accepted
///     :tests: SWS_CM_EXT_10269_1, SWS_CM_EXT_10270_1, SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the serializer and deserializer component.
///         The test uses the serializing and deserializing methods for structs in cases of 4 bytes length field with
///         little endian, big endian and opaque.
///
///     **Test Design**
///
///         Test that the process of byte order is working correctly.
///
///     .. doxygenpage:: CT_ByteOrderStruct_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class ByteOrder_Structs_CT : public ::testing::Test
{
public:
    ByteOrder_Structs_CT()
    {
    }
    iappctbyteorderbytelittleendian_SD::Serializer_ByteorderStruct EventSerializerbyteLittle;
    iappctbyteorderbytebigendian_SD::Serializer_ByteorderStruct EventSerializerbyteBig;
    iappctbyteorderbyteopaque_SD::Serializer_ByteorderStruct EventSerializerbyteOpaque;

    iappctbyteorderbytelittleendian_SD::Deserializer_ByteorderStruct EventDeserializerbyteLittle;
    iappctbyteorderbytebigendian_SD::Deserializer_ByteorderStruct EventDeserializerbyteBig;
    iappctbyteorderbyteopaque_SD::Deserializer_ByteorderStruct EventDeserializerbyteOpaque;
};
/// @page CT_ByteOrderStruct_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==========================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==========================================================
///     1     Call serializer of Struct in case of 4byte Length Field and Big Endian**.                            Serialized Length Field and payload in uint8 buffer.
///
///     2     Call serializer of Struct in case of 4byte Length Field and Little Endian**.                         Serialized Length Field and payload in uint8 buffer.
///
///     3     Call serializer of Struct in case of 4byte Length Field and Opaque**.                                Serialized Length Field and payload in uint8 buffer.
/// ========= ================================================================================================== ==========================================================
///
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_10269_1], [SWS_CM_EXT_10270_1]}

namespace serialize
{ 
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_byteBig_Struct)
{
    byteOrderStruct input_data{};
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x00, 0x2A, 1,    0x11, 0x22, 0x78, 0x56, 0x34, 0x12, 0x89,
                                              0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x09, 0x77, 0x66, 0x55, 0x44,
                                              0x33, 0x22, 0x11, 0x09, 0xc1, 0x45, 0x85, 0x1f, 0x40, 0x5e, 0xd9, 0x99,
                                              0x99, 0x99, 0x99, 0x9a, 0x00, 0x00, 0x00, 0x02, 0x02, 0x02};
    uint8_t buffer[128]                    = {0};
    input_data.DataBool                    = static_cast<bool>(1);
    input_data.DataUint16                  = static_cast<uint16_t>(0x1122);
    input_data.DataUint32                  = static_cast<uint32_t>(0x78563412);
    input_data.DataUint64                  = static_cast<uint64_t>(0x8977665544332211);
    input_data.DataInt8                    = static_cast<int8_t>(0x09);
    input_data.DataInt64                   = static_cast<int64_t>(0X7766554433221109);
    input_data.DataFloat                   = -12.345f;
    input_data.DataDouble                  = 1.2340000000000001e+2;
    input_data.DataEnum.DataEnum           = enumData::today;

    // Serialize
    EXPECT_EQ(EventSerializerbyteBig.serialize(buffer, sizeof(buffer), &input_data), true);
    // Check the payload
    for (uint32_t i = 0; i < 46; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
    // Check the rest of the values in the buffer
    for (uint32_t i = 46; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_byteLittle_Struct)
{
    byteOrderStruct input_data{};
    ara::core::Vector<uint8_t> expect_data = {0x2A, 0x00, 0x00, 0x00, 1,    0x22, 0x11, 0x78, 0x56, 0x34, 0x12, 0x11,
                                              0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x89, 0x09, 0x09, 0x11, 0x22, 0x33,
                                              0x44, 0x55, 0x66, 0x77, 0x1f, 0x85, 0x45, 0xc1, 0x9a, 0x99, 0x99, 0x99,
                                              0x99, 0xd9, 0x5e, 0x40, 0x02, 0x00, 0x00, 0x00, 0x02, 0x02};
    uint8_t buffer[128]                    = {0};
    input_data.DataBool                    = static_cast<bool>(1);
    input_data.DataUint16                  = static_cast<uint16_t>(0x1122);
    input_data.DataUint32                  = static_cast<uint32_t>(0x12345678);
    input_data.DataUint64                  = static_cast<uint64_t>(0x8977665544332211);
    input_data.DataInt8                    = static_cast<int8_t>(0x09);
    input_data.DataInt64                   = static_cast<int64_t>(0X7766554433221109);
    input_data.DataFloat                   = -12.345f;
    input_data.DataDouble                  = 1.2340000000000001e+2;
    input_data.DataEnum.DataEnum           = enumData::today;

    // Serialize
    EXPECT_EQ(EventSerializerbyteLittle.serialize(buffer, sizeof(buffer), &input_data), true);
    // Check the payload
    for (uint32_t i = 0; i < 46; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
    // Check the rest of the values in the buffer
    for (uint32_t i = 46; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Serialize_byteOpaque_Struct)
{
    byteOrderStruct input_data{};
    ara::core::Vector<uint8_t> expect_data = {0x2A, 0x00, 0x00, 0x00, 1,    0x22, 0x11, 0x78, 0x56, 0x34, 0x12, 0x11,
                                              0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x89, 0x09, 0x09, 0x11, 0x22, 0x33,
                                              0x44, 0x55, 0x66, 0x77, 0x1f, 0x85, 0x45, 0xc1, 0x9a, 0x99, 0x99, 0x99,
                                              0x99, 0xd9, 0x5e, 0x40, 0x02, 0x00, 0x00, 0x00, 0x02, 0x02};
    uint8_t buffer[128]                    = {0};
    input_data.DataBool                    = static_cast<bool>(1);
    input_data.DataUint16                  = static_cast<uint16_t>(0x1122);
    input_data.DataUint32                  = static_cast<uint32_t>(0x12345678);
    input_data.DataUint64                  = static_cast<uint64_t>(0x8977665544332211);
    input_data.DataInt8                    = static_cast<int8_t>(0x09);
    input_data.DataInt64                   = static_cast<int64_t>(0X7766554433221109);
    input_data.DataFloat                   = -12.345f;
    input_data.DataDouble                  = 1.2340000000000001e+2;
    input_data.DataEnum.DataEnum           = enumData::today;

    // Serialize
    EXPECT_EQ(EventSerializerbyteOpaque.serialize(buffer, sizeof(buffer), &input_data), true);
    // Check the payload
    for (uint32_t i = 0; i < 46; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }
    // Check the rest of the values in the buffer
    for (uint32_t i = 46; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}
} // namespace serialize

/// @page CT_ByteOrderStruct_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==========================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==========================================================
///     1     Call deserializer of Struct in case of 4byte Length Field and Big Endian**.                            Deserialized Length Field and payload in uint8 buffer.
///
///     2     Call deserializer of Struct in case of 4byte Length Field and Little Endian**.                         Deserialized Length Field and payload in uint8 buffer.
///
///     3     Call deserializer of Struct in case of 4byte Length Field and Opaque**.                                 Deserialized Length Field and payload in uint8 buffer.
/// ========= ================================================================================================== ==========================================================
///
/// @endverbatim
/// @}
///@ID{[SWS_CM_EXT_10269_1], [SWS_CM_EXT_10270_1]}
namespace deserialize
{
TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_byteBig_Struct)
{
    byteOrderStruct output_data{};
    uint8_t buffer[46]              = {0x00, 0x00, 0x00, 0x2A, 1,    0x11, 0x22, 0x78, 0x56, 0x34, 0x12, 0x89,
                          0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x09, 0x77, 0x66, 0x55, 0x44,
                          0x33, 0x22, 0x11, 0x09, 0xc2, 0xf6, 0xcc, 0xcd, 0x40, 0x5e, 0xd9, 0x99,
                          0x99, 0x99, 0x99, 0x9a, 0x00, 0x00, 0x00, 0x02, 0x02, 0x02};
    bool expectedDataBool           = true;
    uint16_t expectedDataUint16     = 0x1122;
    uint32_t expectedDataUint32     = 0x78563412;
    uint64_t expectedDataUint64     = 0x8977665544332211;
    int8_t expectedDataint8         = 0x09;
    int64_t expectedDataint64       = 0x7766554433221109;
    float expectedfloat             = -1.23400002e+2f;
    double expecteddouble           = 1.2340000000000001e+2;
    uint16_t expectedDataUint16Enum = 0x0202;
    uint32_t output_size            = 0;
    uint32_t expect_size            = 46;

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteBig.deserialize(buffer, sizeof(buffer), &output_data, output_size), true);

    EXPECT_EQ(output_data.DataBool, expectedDataBool);
    EXPECT_EQ(output_data.DataUint16, expectedDataUint16);
    EXPECT_EQ(output_data.DataUint32, expectedDataUint32);
    EXPECT_EQ(output_data.DataUint64, expectedDataUint64);
    EXPECT_EQ(output_data.DataInt8, expectedDataint8);
    EXPECT_EQ(output_data.DataInt64, expectedDataint64);
    EXPECT_EQ(output_data.DataFloat, expectedfloat);
    EXPECT_EQ(output_data.DataDouble, expecteddouble);
    EXPECT_EQ(static_cast<uint16_t>(output_data.DataEnum.DataEnum), expectedDataUint16Enum);
    EXPECT_EQ(output_size, expect_size);
}

TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_byteLittle_Struct)
{
    byteOrderStruct output_data{};
    uint8_t buffer[46]              = {0x2A, 0x00, 0x00, 0x00, 1,    0x11, 0x22, 0x78, 0x56, 0x34, 0x12, 0x89,
                          0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x09, 0x77, 0x66, 0x55, 0x44,
                          0x33, 0x22, 0x11, 0x09, 0xcd, 0xcc, 0xf6, 0xc2, 0x9a, 0x99, 0x99, 0x99,
                          0x99, 0xd9, 0x5e, 0x40, 0x02, 0x00, 0x00, 0x00, 0x02, 0x02};
    bool expectedDataBool           = true;
    uint16_t expectedDataUint16     = 0x2211;
    uint32_t expectedDataUint32     = 0x12345678;
    uint64_t expectedDataUint64     = 0x1122334455667789;
    int8_t expectedDataint8         = 0x09;
    int64_t expectedDataint64       = 0x0911223344556677;
    float expectedfloat             = -1.23400002e+2f;
    double expecteddouble           = 1.2340000000000001e+2;
    uint16_t expectedDataUint16Enum = 0x0202;
    uint32_t output_size            = 0;
    uint32_t expect_size            = 46;

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteLittle.deserialize(buffer, sizeof(buffer), &output_data, output_size), true);

    EXPECT_EQ(output_data.DataBool, expectedDataBool);
    EXPECT_EQ(output_data.DataUint16, expectedDataUint16);
    EXPECT_EQ(output_data.DataUint32, expectedDataUint32);
    EXPECT_EQ(output_data.DataUint64, expectedDataUint64);
    EXPECT_EQ(output_data.DataInt8, expectedDataint8);
    EXPECT_EQ(output_data.DataInt64, expectedDataint64);
    EXPECT_EQ(output_data.DataFloat, expectedfloat);
    EXPECT_EQ(output_data.DataDouble, expecteddouble);
    EXPECT_EQ(static_cast<uint16_t>(output_data.DataEnum.DataEnum), expectedDataUint16Enum);
    EXPECT_EQ(output_size, expect_size);
}

TEST_F(ByteOrder_Structs_CT, ByteOrder_Structs_Deserialize_byteOpaque_Struct)
{
    byteOrderStruct output_data{};
    uint8_t buffer[46]              = {0x2A, 0x00, 0x00, 0x00, 1,    0x11, 0x22, 0x78, 0x56, 0x34, 0x12, 0x89,
                          0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x09, 0x77, 0x66, 0x55, 0x44,
                          0x33, 0x22, 0x11, 0x09, 0xcd, 0xcc, 0xf6, 0xc2, 0x9a, 0x99, 0x99, 0x99,
                          0x99, 0xd9, 0x5e, 0x40, 0x02, 0x00, 0x00, 0x00, 0x02, 0x02};
    bool expectedDataBool           = true;
    uint16_t expectedDataUint16     = 0x2211;
    uint32_t expectedDataUint32     = 0x12345678;
    uint64_t expectedDataUint64     = 0x1122334455667789;
    int8_t expectedDataint8         = 0x09;
    int64_t expectedDataint64       = 0x0911223344556677;
    float expectedfloat             = -1.23400002e+2f;
    double expecteddouble           = 1.2340000000000001e+2;
    uint16_t expectedDataUint16Enum = 0x0202;
    uint32_t output_size            = 0;
    uint32_t expect_size            = 46;

    // Deserialize
    EXPECT_EQ(EventDeserializerbyteLittle.deserialize(buffer, sizeof(buffer), &output_data, output_size), true);

    EXPECT_EQ(output_data.DataBool, expectedDataBool);
    EXPECT_EQ(output_data.DataUint16, expectedDataUint16);
    EXPECT_EQ(output_data.DataUint32, expectedDataUint32);
    EXPECT_EQ(output_data.DataUint64, expectedDataUint64);
    EXPECT_EQ(output_data.DataInt8, expectedDataint8);
    EXPECT_EQ(output_data.DataInt64, expectedDataint64);
    EXPECT_EQ(output_data.DataFloat, expectedfloat);
    EXPECT_EQ(output_data.DataDouble, expecteddouble);
    EXPECT_EQ(static_cast<uint16_t>(output_data.DataEnum.DataEnum), expectedDataUint16Enum);
    EXPECT_EQ(output_size, expect_size);
}

} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
