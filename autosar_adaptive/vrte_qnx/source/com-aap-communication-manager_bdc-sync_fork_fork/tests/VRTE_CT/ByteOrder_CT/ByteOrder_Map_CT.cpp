//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
//
/// @file      ByteOrder_Map_CT.cpp
/// @brief     This component test case is to verify byte order map.
//=====================================================================================

#include "com/testing/ct/byteorder/iappctnobyteorder_serializer.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::byteorder;

/// @brief Byte Order Map Component Test
///
/// @page CT_ByteOrderMap
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_Map_CT
///     :id: TS_CT_ByteOrder_Map
///     :status: accepted
///     :tests: SWS_CM_EXT_10284_1, SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the serializer and deserializer component.
///         The test uses the serializing and deserializing methods for map in case of 4 bytes length field without
///         specifying the byte order. When the byte order is not set, a byte order of
///         ByteOrderEnum.mostSignificantByteFirst (i.e., big endian) is used.
///
///     **Test Design**
///
///         Test that the process of byte order is working correctly.
///
///     .. doxygenpage:: CT_ByteOrderMap_TestCases
///        :project: VRTE
///
/// @endverbatim
///@}
class ByteOrder_Map_CT : public ::testing::Test
{
public:
    ByteOrder_Map_CT()
    {
    }
    iappctnobyteorder_SD::Serializer_ByteorderMap EventSerializerNoByteOrder;

    iappctnobyteorder_SD::Deserializer_ByteorderMap EventDeserializerNoByteOrder;
};

/// @page CT_ByteOrderMap_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =====================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =====================================================
///     1     Call serializer of Map in case of 4byte Length Field without specifying the byte order**.          Serialized Length Field and payload in uint8 buffer.
/// ========= ================================================================================================== =====================================================
///
/// @endverbatim
/// @}
namespace serialize
{
TEST_F(ByteOrder_Map_CT, NoByteOrder_Map_Serialize)
{
    TestSimpleMap input_data               = {{0x01, 0X12345678}};
    ara::core::Vector<uint8_t> expect_data = {0x00, 0x00, 0x00, 0x05, 0x01, 0x12, 0x34, 0x56, 0x78};
    uint8_t buffer[128]                    = {0};

    // Serialize the map
    EXPECT_EQ(EventSerializerNoByteOrder.serialize(buffer, sizeof(buffer), &input_data), true);

    // Check the value of Length Field and payload
    for (uint8_t i = 0; i < 9; i++)
    {
        EXPECT_EQ(buffer[i], expect_data[i]);
    }

    // Check the rest of the values in the buffer are 0
    for (uint8_t i = 9; i < 128; i++)
    {
        EXPECT_EQ(buffer[i], 0);
    }
}

} // namespace serialize

/// @page CT_ByteOrderMap_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =======================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =======================================================
///     1     Call deserializer of Map in case of 4byte Length Field without specifying the byte orde**.           Deserialized Length Field and payload in uint8 buffer.
/// ========= ================================================================================================== =======================================================
///
/// @endverbatim
/// @}
namespace deserialize
{
TEST_F(ByteOrder_Map_CT, NoByteOrder_Map_Deserialize)
{
    TestSimpleMap output_data1{};
    uint8_t buffer1[9] = {0x00, 0x00, 0x00, 0x05, 0x01, 0x12, 0x34, 0x56, 0x78};

    std::map<uint8_t, uint32_t> expectedMap1 = {{0x01, 0X12345678}};

    uint32_t output_size1 = 0;
    uint32_t expect_size1 = 9;

    // Deserialize
    EXPECT_EQ(EventDeserializerNoByteOrder.deserialize(buffer1, sizeof(buffer1), &output_data1, output_size1), true);
    EXPECT_EQ(output_data1, expectedMap1);
    EXPECT_EQ(output_size1, expect_size1);
}

} // namespace deserialize
} // namespace testing
} // namespace templates
} // namespace com
