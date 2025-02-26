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
/// @file      Enum_Serialization_Deserialization_CT.cpp
/// @brief     This component test case is to verify the serialization/deserialization for enums.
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

/// @brief Enum Serialization/Deserialization Component Test
///
/// @page CT_EnumSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Enum_Serialization_Deserialization_CT
///     :id: TS_CT_Enum_Serialization_Deserialization
///     :status: accepted
///     :tests: PRS_SOMEIP_00705__COM, SC_COM_GEN_SERIALIZERS
///     :tags: test_equi_class
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the serialization/deserialization interface for enums.
///
///     **Test Design**
///
///         Call the serialize/deserialize methods on different enum types.
///
///     .. doxygenpage:: CT_EnumSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class Enum_Serialization_Deserialization_CT : public ::testing::Test
{
public:
    Enum_Serialization_Deserialization_CT()
    {
    }

public:
    Serializer_enumDataCT serializer_;
    Deserializer_enumDataCT deserializer_;
};

// clang-format off
/// @page CT_EnumSerializationDeserialization_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ===================================================================================================== ====================================
/// Case      Test Case                                                                                             Expected result
/// ========= ===================================================================================================== ====================================
///     1     Call the computeSerializedSize function.                                                              The serializerd data is as expected.
///
///     2     Call serialize function with enum data and check the buffer data after the serialization.             The serializer returns true.
/// ========= ===================================================================================================== ====================================
///
/// @endverbatim
/// @}
// clang-format on

namespace serilalize
{
TEST_F(Enum_Serialization_Deserialization_CT, ComputeSerializedSize0)
{
    // configured basetype is uint16_t
    days::enumData testData;
    EXPECT_EQ(serializer_.computeSerializedSize(&testData), 2);
}

TEST_F(Enum_Serialization_Deserialization_CT, SerializeTargetBufferOK4)
{
    days::enumData testData = days::enumData::yesterday;
    uint8_t buffer[2];
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 0);
    EXPECT_EQ(buffer[1], 0);
    testData = days::enumData::today;
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 2);
    EXPECT_EQ(buffer[1], 2);
    testData = days::enumData::tomorrow;
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 80);
    EXPECT_EQ(buffer[1], 78);
    testData = days::enumData::never;
    EXPECT_EQ(serializer_.serialize(buffer, 2, &testData), true);
    EXPECT_EQ(buffer[0], 56);
    EXPECT_EQ(buffer[1], 16);
}
} // namespace serilalize
} // namespace testing
} // namespace templates
} // namespace com
