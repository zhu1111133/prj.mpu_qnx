// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#include "com/testing/ct/serdes/tlv/istructtlvdynamiclengthfield_ct_serializer.h"
#include "com/testing/ct/serdes/tlv/istructtlvfixedlengthfield_ct_serializer.h"
#include "com/testing/ct/serdes/tlv/istructtlvwithoptionalmembers_ct_serializer.h"

#include "gmock/gmock-matchers.h"
#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::serdes::tlv;
using namespace ::testing;
using namespace ::ara::core;

/// @brief TLV-enabled Structs Component Test
///
/// @page CT_Struct_TLV
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Struct_TLV_CT
///     :id: TS_CT_Struct_TLV
///     :status: accepted
///     :tests: PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00205__COM,
///             PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///             PRS_SOMEIP_00208__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00228__COM,
///             PRS_SOMEIP_00229__COM, PRS_SOMEIP_00241__COM, PRS_SOMEIP_00243__COM, SWS_CM_ARA_90443_1,
///             SWS_CM_ARA_90445_1, PRS_SOMEIP_00218__COM, PRS_SOMEIP_00206__COM, PRS_SOMEIP_00225__COM,
///             PRS_SOMEIP_00227__COM, SWS_CM_ARA_90444_1, PRS_SOMEIP_00216__COM, PRS_SOMEIP_00223__COM,
///             PRS_SOMEIP_00217__COM, PRS_SOMEIP_00242__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1,
///             PRS_SOMEIP_00204__COM
///     :tags: test_equi_class, test_boundary, test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the serializer and deserializer for a TLV-enabled struct.
///         The test uses the serializing and deserializing methods for structs for all different scenarios,
///         e.g., static and dynamic length field with opaque data endianness.
///
///     **Test Design**
///
///         The serializer and deserializer components are used without modifications with a TLV-enabled struct.
///
///     .. doxygenpage:: CT_Struct_TLV_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class Struct_TLV_CT : public ::testing::Test
{
public:
    Struct_TLV_CT()
    {
    }

    istructtlvfixedlengthfield_ct_SD::Serializer_StructTlvFixedLengthField_CT EventSerializerStructTlvFixedLength;
    istructtlvfixedlengthfield_ct_SD::Deserializer_StructTlvFixedLengthField_CT EventDeserializerStructTlvFixedLength;

    istructtlvdynamiclengthfield_ct_SD::Serializer_StructTlvDynamicLengthField_CT EventSerializerStructTlvDynamicLength;
    istructtlvdynamiclengthfield_ct_SD::Deserializer_StructTlvDynamicLengthField_CT
        EventDeserializerStructTlvDynamicLength;

    istructtlvwithoptionalmembers_ct_SD::Serializer_StructTlvWithOptionalMembers_CT
        EventSerializerStructTlvWithOptionalMembers;
    istructtlvwithoptionalmembers_ct_SD::Deserializer_StructTlvWithOptionalMembers_CT
        EventDeserializerStructTlvWithOptionalMembers;
};

namespace serialize
{
/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the serializer by ensuring that it properly serializes the data from the
///         struct members with a fixed-length field size of 4 bytes.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate a data structure named dataToSerialize. The data    |                                                      |
/// |           | structure have a nested structure with multiple levels.                     |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Serialize the data stored in the dataToSerialize structure variable.        | The data is successfully serialized into a uint8_t   |
/// |           |                                                                             | buffer.                                              |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 3         | Compare the serialized data stored in the buffer with the                   | The serialized data matches the expected data.       |
/// |           | expectedSerializedData vector.                                              |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 4         | Compare the size of the serialized byte stream with the size of the         | The size of the serialized byte stream matches the   |
/// |           | expectedSerializedData vector.                                              | size of the expected serialized data vector.         |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00205__COM.
///      PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM,PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00228__COM,
///      PRS_SOMEIP_00229__COM, PRS_SOMEIP_00243__COM, SWS_CM_ARA_90443_1, SWS_CM_ARA_01046_1,
///      SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Serializer_StructTlvWithFixedLengthField)
{
    TlvStruct dataToSerialize{};
    ara::core::Vector<uint8_t> expectedSerializedData = {
        // clang-format off
        /* dataToSerialize: length */ 0xA5, 0x00, 0x01, 0x00,
        /* dataToSerialize.a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* dataToSerialize.b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* dataToSerialize.c: tag */ 0x40, 0x02, /* length */ 0x41, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c1: value */ 0x03,
        /* dataToSerialize.c.c2: value */ 0x04,
        /* dataToSerialize.c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c3.c31: value */ 0x05,
        /* dataToSerialize.c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* dataToSerialize.c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* dataToSerialize.c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* dataToSerialize.c.c3.c33 : value */ 0x28,
        /* dataToSerialize.c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* dataToSerialize.c.c5: value */ 0x07,
        /* dataToSerialize.d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* dataToSerialize.e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* dataToSerialize.e.e1: value */ 0x2A,
        /* dataToSerialize.e.e2: value */ 0x2B,
        /* dataToSerialize.f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* dataToSerialize.g:
                  tag */ 0x40, 0x06,
            /* length */ 0x08, 0x00, 0x00, 0x00,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00,
        /* dataToSerialize.h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* dataToSerialize.i:
                  tag */ 0x40, 0x08,
            /* length */ 0x01, 0x00, 0x01, 0x00
            /* value is inserted below */
        // clang-format on
    };
    auto it = expectedSerializedData.end();
    expectedSerializedData.insert(it, 65537, 0x1FU);
    uint8_t buffer[65793] = {0};

    dataToSerialize.a             = static_cast<uint8_t>(0x01);
    dataToSerialize.b             = b_enum::VAL2;
    dataToSerialize.c.c1          = static_cast<uint8_t>(0x03);
    dataToSerialize.c.c2          = static_cast<uint8_t>(0x04);
    dataToSerialize.c.c3.c31      = static_cast<uint8_t>(0x05);
    dataToSerialize.c.c3.c32.c321 = static_cast<uint8_t>(0x06);
    dataToSerialize.c.c3.c32.c322 = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
                                     0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                                     0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25};
    dataToSerialize.c.c3.c32.c323 = static_cast<uint8_t>(0x27);
    dataToSerialize.c.c3.c33      = static_cast<uint8_t>(0x28);
    dataToSerialize.c.c4          = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11};
    dataToSerialize.c.c5          = static_cast<uint8_t>(0x07);

    dataToSerialize.d    = static_cast<uint8_t>(0x29);
    dataToSerialize.e.e1 = static_cast<uint8_t>(0x2A);
    dataToSerialize.e.e2 = static_cast<uint8_t>(0x2B);
    dataToSerialize.f    = ara::core::String("This is a test string!");
    dataToSerialize.g    = ara::core::Variant<int32_t, uint16_t, uint8_t>(42);
    dataToSerialize.h    = ara::core::Vector<uint16_t>(
        {0xFFFF, 0xFFFE, 0xFFFD, 0xFFFC, 0xFFFB, 0xFFFA, 0x00FD, 0x00FE, 0x00FF});
    ara::core::Array<uint8_t, 65537> tempArray;
    tempArray.fill(0x1F);
    dataToSerialize.i = tempArray;

    EXPECT_EQ(EventSerializerStructTlvFixedLength.serialize(buffer, sizeof buffer, &dataToSerialize), true);
    // Convert the buffer to a vector for comparison
    auto actualSerializedData = ara::core::Vector<uint8_t>(buffer, buffer + (sizeof buffer / (sizeof buffer[0])));
    actualSerializedData.resize(expectedSerializedData.size());
    // Compare the actual vector with the expectedSerializedData using EXPECT_THAT
    EXPECT_THAT(actualSerializedData, ElementsAreArray(expectedSerializedData));
    // Compare the size of the serialized data with the expected size
    EXPECT_EQ(EventSerializerStructTlvFixedLength.computeSerializedSize(&dataToSerialize),
              expectedSerializedData.size());
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the serializer by ensuring that it properly serializes the data from the
///         struct members with dynamic-length field size.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate a data structure named dataToSerialize. The data    |                                                      |
/// |           | structure have a nested structure with multiple levels.                     |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Serialize the data stored in the dataToSerialize structure variable.        | The data is successfully serialized into a uint8_t   |
/// |           |                                                                             | buffer.                                              |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 3         | Compare the serialized data stored in the buffer with the                   | The serialized data matches the expected data.       |
/// |           | expectedSerializedData vector.                                              |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 4         | Compare the size of the serialized byte stream with the size of the         | The size of the serialized byte stream matches the   |
/// |           | expectedSerializedData vector.                                              | size of the expected serialized data vector.         |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00206__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00225__COM,
///      PRS_SOMEIP_00224__COM, PRS_SOMEIP_00227__COM, SWS_CM_ARA_90444_1, SWS_CM_ARA_01046_1,
///      SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Serializer_StructTlvWithDynamicLengthField)
{
    TlvStruct dataToSerialize{};
    ara::core::Vector<uint8_t> expectedSerializedData = {
        // clang-format off
        /* dataToSerialize: length */ 0x88, 0x02, 0x01, 0x00,
        /* dataToSerialize.a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* dataToSerialize.b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* dataToSerialize.c: tag */ 0x50, 0x02, /* length */ 0x41,
        /* dataToSerialize.c.c1: value */ 0x03,
        /* dataToSerialize.c.c2: value */ 0x04,
        /* dataToSerialize.c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c3.c31: value */ 0x05,
        /* dataToSerialize.c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* dataToSerialize.c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* dataToSerialize.c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* dataToSerialize.c.c3.c33 : value */ 0x28,
        /* dataToSerialize.c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* dataToSerialize.c.c5: value */ 0x07,
        /* dataToSerialize.d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* dataToSerialize.e: tag */ 0x50, 0x04, /* length */ 0x02,
        /* dataToSerialize.e.e1: value */ 0x2A,
        /* dataToSerialize.e.e2: value */ 0x2B,
        /* dataToSerialize.f:
                  tag */ 0x50, 0x05,
            /* length */ 0x1A,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* dataToSerialize.g:
                  tag */ 0x70, 0x06,
            /* length */ 0x08, 0x00, 0x00, 0x00,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, 0x00, 0x00, 0x00
        // clang-format on
    };
    // dataToSerialize.h:
    expectedSerializedData.insert(expectedSerializedData.end(), {0x60, 0x07});
    expectedSerializedData.insert(expectedSerializedData.end(), {0x00, 0x02});
    expectedSerializedData.insert(expectedSerializedData.end(), 512, 0x33);
    // dataToSerialize.i:
    expectedSerializedData.insert(expectedSerializedData.end(), {0x70, 0x08});
    expectedSerializedData.insert(expectedSerializedData.end(), {0x01, 0x00, 0x01, 0x00});
    expectedSerializedData.insert(expectedSerializedData.end(), 65537, 0x1F);
    uint8_t buffer[66304] = {0};

    dataToSerialize.a             = static_cast<uint8_t>(0x01);
    dataToSerialize.b             = b_enum::VAL2;
    dataToSerialize.c.c1          = static_cast<uint8_t>(0x03);
    dataToSerialize.c.c2          = static_cast<uint8_t>(0x04);
    dataToSerialize.c.c3.c31      = static_cast<uint8_t>(0x05);
    dataToSerialize.c.c3.c32.c321 = static_cast<uint8_t>(0x06);
    dataToSerialize.c.c3.c32.c322 = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
                                     0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                                     0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25};
    dataToSerialize.c.c3.c32.c323 = static_cast<uint8_t>(0x27);
    dataToSerialize.c.c3.c33      = static_cast<uint8_t>(0x28);
    dataToSerialize.c.c4          = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11};
    dataToSerialize.c.c5          = static_cast<uint8_t>(0x07);

    dataToSerialize.d    = static_cast<uint8_t>(0x29);
    dataToSerialize.e.e1 = static_cast<uint8_t>(0x2A);
    dataToSerialize.e.e2 = static_cast<uint8_t>(0x2B);
    dataToSerialize.f    = ara::core::String("This is a test string!");
    dataToSerialize.g    = ara::core::Variant<int32_t, uint16_t, uint8_t>(42);
    dataToSerialize.h.insert(dataToSerialize.h.begin(), 256, 0x3333);
    dataToSerialize.i.fill(0x1F);

    EXPECT_EQ(EventSerializerStructTlvDynamicLength.serialize(buffer, sizeof buffer, &dataToSerialize), true);
    // Convert the buffer to a vector for comparison
    auto actualSerializedData = ara::core::Vector<uint8_t>(buffer, buffer + (sizeof buffer / (sizeof buffer[0])));
    actualSerializedData.resize(expectedSerializedData.size());
    // Compare the actual vector with the expectedSerializedData using EXPECT_THAT
    EXPECT_THAT(actualSerializedData, ElementsAreArray(expectedSerializedData));
    // Compare the size of the serialized data with the expected size
    EXPECT_EQ(EventSerializerStructTlvDynamicLength.computeSerializedSize(&dataToSerialize),
              expectedSerializedData.size());
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the serializer by ensuring that it properly serializes the data from the
///         struct members with dynamic-length field size and optional members.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate some of the data structure named dataToSerialize,   |                                                      |
/// |           | leaving some of the optional out. The data structure have a nested          |                                                      |
/// |           | structure with multiple levels.                                             |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Serialize the data stored in the dataToSerialize structure variable.        | The data is successfully serialized into a uint8_t   |
/// |           |                                                                             | buffer.                                              |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 3         | Compare the serialized data stored in the buffer with the                   | The serialized data matches the expected data.       |
/// |           | expectedSerializedData vector.                                              |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 4         | Compare the size of the serialized byte stream with the size of the         | The size of the serialized byte stream matches the   |
/// |           | expectedSerializedData vector.                                              | size of the expected serialized data vector.         |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00216__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Serializer_StructTlvWithDynamicLengthFieldAndOptionalMembers)
{
    TlvStructWithOptionalMembers dataToSerialize{};
    ara::core::Vector<uint8_t> expectedSerializedData = {
        // clang-format off
        /* dataToSerialize: length */ 0x7B, 0x02, 0x00, 0x00,
        /* dataToSerialize.a: tag */ // Optional member
        /* dataToSerialize.b: tag */ // Optional member
        /* dataToSerialize.c: tag */ 0x5F, 0xF9, /* length */ 0x41,
        /* dataToSerialize.c.c1: value */ 0x03,
        /* dataToSerialize.c.c2: value */ 0x04,
        /* dataToSerialize.c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c3.c31: value */ 0x05,
        /* dataToSerialize.c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* dataToSerialize.c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* dataToSerialize.c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* dataToSerialize.c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* dataToSerialize.c.c3.c33 : value */ 0x28,
        /* dataToSerialize.c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* dataToSerialize.c.c5: value */ 0x07,
        /* dataToSerialize.d: tag */ 0x0F, 0xFA, /* value */ 0x29,
        /* dataToSerialize.e: tag */ 0x5F, 0xFB, /* length */ 0x02,
        /* dataToSerialize.e.e1: value */ 0x2A,
        /* dataToSerialize.e.e2: value */ 0x2B,
        /* dataToSerialize.f:
                  tag */ 0x5F, 0xFC,
            /* length */ 0x1A,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* dataToSerialize.g:
                  tag */ 0x7F, 0xFD,
            /* length */ 0x08, 0x00, 0x00, 0x00,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00
        // clang-format on
    };
    // dataToSerialize.h:
    expectedSerializedData.insert(expectedSerializedData.end(), {0x6F, 0xFE});
    expectedSerializedData.insert(expectedSerializedData.end(), {0x00, 0x02});
    expectedSerializedData.insert(expectedSerializedData.end(), 512, 0x33);
    // dataToSerialize.i: Optional member
    uint8_t buffer[1024] = {0};

    c_struct cValue;
    cValue.c1            = 0x03;
    cValue.c2            = 0x04;
    cValue.c3.c31        = 0x05;
    cValue.c3.c32.c321   = 0x06;
    cValue.c3.c32.c322   = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
                            0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C,
                            0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25};
    cValue.c3.c32.c323   = static_cast<uint8_t>(0x27);
    cValue.c3.c33        = static_cast<uint8_t>(0x28);
    cValue.c4            = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11};
    cValue.c5            = static_cast<uint8_t>(0x07);
    dataToSerialize.c    = cValue;
    dataToSerialize.d    = static_cast<uint8_t>(0x29);
    dataToSerialize.e.e1 = static_cast<uint8_t>(0x2A);
    dataToSerialize.e.e2 = static_cast<uint8_t>(0x2B);
    dataToSerialize.f    = ara::core::String("This is a test string!");
    dataToSerialize.g    = ara::core::Variant<int32_t, uint16_t, uint8_t>(42);
    dataToSerialize.h    = ara::core::Vector<uint16_t>(256, 0x3333);

    EXPECT_EQ(EventSerializerStructTlvWithOptionalMembers.serialize(buffer, sizeof buffer, &dataToSerialize), true);
    // Convert the buffer to a vector for comparison
    auto actualSerializedData = ara::core::Vector<uint8_t>(buffer, buffer + (sizeof buffer / (sizeof buffer[0])));
    actualSerializedData.resize(expectedSerializedData.size());
    // Compare the actual vector with the expectedSerializedData using EXPECT_THAT
    EXPECT_THAT(actualSerializedData, ElementsAreArray(expectedSerializedData));
    // Compare the size of the serialized data with the expected size
    EXPECT_EQ(EventSerializerStructTlvWithOptionalMembers.computeSerializedSize(&dataToSerialize),
              expectedSerializedData.size());
}
} // namespace serialize

namespace deserialize
{
/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it properly deserializes the serialized
///         buffer with a fixed-length field size of 4 bytes.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized.                                                               |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer. Compare the deserialized data    | The data is successfully deserialized into the       |
/// |           | stored in the deserializedData with the respective data previously          | deserializedData structure variable.                 |
/// |           | respective data previously stored in the buffer.                            | The deserialized data matches the expected data.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00243__COM, SWS_CM_ARA_90445_1, PRS_SOMEIP_00218__COM, SWS_CM_ARA_01046_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithFixedLengthField)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0xA5, 0x00, 0x01, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x40, 0x02, /* length */ 0x41, 0x00, 0x00, 0x00,
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54,  0x68, 0x69, 0x73, 0x20,
                         0x69, 0x73, 0x20, 0x61,  0x20, 0x74, 0x65, 0x73,
                         0x74, 0x20, 0x73, 0x74,  0x72, 0x69, 0x6E, 0x67,
                         0x21, 0x00,
        /* .g:
                  tag */ 0x40, 0x06,
            /* length */ 0x08, 0x00, 0x00, 0x00,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x4F, 0x97, 0x21, 0xC5,
        /* .h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* .i:
                  tag */ 0x40, 0x08,
            /* length */ 0x01, 0x00, 0x01, 0x00
            /* value is inserted below */
        // clang-format on
    };
    auto it{buffer.end()};
    buffer.insert(it, 65537, 0xF1U);

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{static_cast<uint32_t>(buffer.size())};

    EXPECT_EQ(EventDeserializerStructTlvFixedLength.deserialize(buffer.data(),
                                                                static_cast<uint32_t>(buffer.size()),
                                                                &deserializedData,
                                                                actualReadBytes),
              true);

    EXPECT_EQ(deserializedData.a, 0x01);
    EXPECT_EQ(deserializedData.b, b_enum::VAL2);
    EXPECT_EQ(deserializedData.c.c1, 0x03);
    EXPECT_EQ(deserializedData.c.c2, 0x04);
    EXPECT_EQ(deserializedData.c.c3.c31, 0x05);
    EXPECT_EQ(deserializedData.c.c3.c32.c321, 0x06);
    EXPECT_EQ(deserializedData.c.c3.c32.c322[0], 0x07);
    EXPECT_EQ(deserializedData.c.c3.c32.c323, 0x27);
    EXPECT_EQ(deserializedData.c.c3.c33, 0x28);
    EXPECT_EQ(deserializedData.c.c4[0], 0x07);
    EXPECT_EQ(deserializedData.c.c5, 0x07);
    EXPECT_EQ(deserializedData.d, 0x29);
    EXPECT_EQ(deserializedData.e.e1, 0x2A);
    EXPECT_EQ(deserializedData.e.e2, 0x2B);
    EXPECT_EQ(deserializedData.f[0], 0x54);

    ASSERT_TRUE(holds_alternative<int32_t>(deserializedData.g));
    EXPECT_EQ(*deserializedData.g.get<int32_t>(), static_cast<int32_t>(0xC521974F));

    ASSERT_EQ(deserializedData.h.size(), 9);
    EXPECT_EQ(deserializedData.h[5], 0xFFFA);

    ASSERT_EQ(deserializedData.i.size(), 65537);
    EXPECT_EQ(deserializedData.i[10], 0xF1U);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it properly handles a buffer containing
///         unknown data with a fixed-length field size of 4 bytes.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the readTag's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized.                                                               |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer and compare it with the one       | The data is successfully deserialized.               |
/// |           | stored in the deserializedData struct.                                      | The unknown data is successfully skipped             |
/// |           |                                                                             | The remaining data matches the expected data.        |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM, PRS_SOMEIP_00242__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithFixedLengthFieldAndUnknowDataMember)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0xA8, 0x00, 0x01, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x40, 0x02, /* length */ 0x41, 0x00, 0x00, 0x00,
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g:
                  tag */ 0x40, 0x06,
            /* length */ 0x08, 0x00, 0x00, 0x00,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x4F, 0x97, 0x21, 0xC5,
        /* .h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* unknow Member:
                  tag */ 0x00, 0x45, /* value */ 0x01, /* unknow data id 69*/
        /* .i:
                  tag */ 0x40, 0x08,
            /* length */ 0x01, 0x00, 0x01, 0x00
            /* value is inserted below */
        // clang-format on
    };
    auto it{buffer.end()};
    buffer.insert(it, 65537, 0xF1U);

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{static_cast<uint32_t>(buffer.size())};

    EXPECT_EQ(EventDeserializerStructTlvFixedLength.deserialize(buffer.data(),
                                                                static_cast<uint32_t>(buffer.size()),
                                                                &deserializedData,
                                                                actualReadBytes),
              true);

    EXPECT_EQ(deserializedData.a, 0x01);
    EXPECT_EQ(deserializedData.b, b_enum::VAL2);
    EXPECT_EQ(deserializedData.c.c1, 0x03);
    EXPECT_EQ(deserializedData.c.c2, 0x04);
    EXPECT_EQ(deserializedData.c.c3.c31, 0x05);
    EXPECT_EQ(deserializedData.c.c3.c32.c321, 0x06);
    EXPECT_EQ(deserializedData.c.c3.c32.c322[0], 0x07);
    EXPECT_EQ(deserializedData.c.c3.c32.c323, 0x27);
    EXPECT_EQ(deserializedData.c.c3.c33, 0x28);
    EXPECT_EQ(deserializedData.c.c4[0], 0x07);
    EXPECT_EQ(deserializedData.c.c5, 0x07);
    EXPECT_EQ(deserializedData.d, 0x29);
    EXPECT_EQ(deserializedData.e.e1, 0x2A);
    EXPECT_EQ(deserializedData.e.e2, 0x2B);
    EXPECT_EQ(deserializedData.f[0], 0x54);

    ASSERT_TRUE(holds_alternative<int32_t>(deserializedData.g));
    EXPECT_EQ(*deserializedData.g.get<int32_t>(), static_cast<int32_t>(0xC521974F));

    ASSERT_EQ(deserializedData.h.size(), 9);
    EXPECT_EQ(deserializedData.h[5], 0xFFFA);

    ASSERT_EQ(deserializedData.i.size(), 65537);
    EXPECT_EQ(deserializedData.i[10], 0xF1U);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it properly handles a buffer containing
///         unknown data with a fixed-length field size of 4 bytes and invalide wire type.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the readTag's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized.                                                               |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer and compare it with the one       | The deserializer fails to deserialize the byte       |
/// |           | stored in the deserializedData struct.                                      | stream. The comparaison yields true because both the |
/// |           |                                                                             | actual read and expected numbers are equal to 0.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM, PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithFixedLengthFieldAndUnknowDataMemberWithInvalidWireType)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0xA8, 0x00, 0x01, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x40, 0x02, /* length */ 0x41, 0x00, 0x00, 0x00,
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g:
                  tag */ 0x40, 0x06,
            /* length */ 0x08, 0x00, 0x00, 0x00,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x4F, 0x97, 0x21, 0xC5,
        /* .h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* unknow Member with invalid wire type:
                  tag */ 0x80, 0x45, /* value */ 0x01, /* unknow data id 69*/
        /* .i:
                  tag */ 0x40, 0x08,
            /* length */ 0x01, 0x00, 0x01, 0x00
            /* value is inserted below */
        // clang-format on
    };
    auto it{buffer.end()};
    buffer.insert(it, 65537, 0xF1U);

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{0U};

    EXPECT_EQ(EventDeserializerStructTlvFixedLength.deserialize(buffer.data(),
                                                                static_cast<uint32_t>(buffer.size()),
                                                                &deserializedData,
                                                                actualReadBytes),
              false);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         This test case verifies the correct behavior of the deserializer when the serialized byte stream does not
///         contain a required struct member that is part of its data definition set.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate a uint8_t buffer to be deserialized and add a       |                                                      |
/// |           | duplicated data ID                                                          |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer.The number of actualReadBytes is  | If a required member is missing in the serialized    |
/// |           | compared to the number of expectedReadBytes.                                | byte stream, the deserialization will be aborted and |
/// |           |                                                                             | the message will be treated as malformed.            |
/// |           |                                                                             | The comparison yields true because both the actual   |
/// |           |                                                                             | read and expected numbers are equal to 0.            |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00243__COM, SWS_CM_ARA_90445_1, PRS_SOMEIP_00218__COM, PRS_SOMEIP_00241__COM,
///      SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithFixedLengthFieldAndMissingRequiredMember)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0xA1, 0x00, 0x00, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x40, 0x02, /* length */ 0x41, 0x00, 0x00, 0x00,
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g: missing required member */
        /* .h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* .i:
                  tag */ 0x40, 0x08,
            /* length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x11, 0x10, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09, 0x08, 0x07
        // clang-format on
    };

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{0U};

    EXPECT_EQ(EventDeserializerStructTlvFixedLength.deserialize(buffer.data(),
                                                                static_cast<uint32_t>(buffer.size()),
                                                                &deserializedData,
                                                                actualReadBytes),
              false);
    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         This test case verifies the behavior of the deserializer by ensuring that it properly handles duplicated
///         data IDs found in the serialized byte stream.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate a uint8_t buffer to be deserialized and add a       |                                                      |
/// |           | duplicated data ID                                                          |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer.The number of actualReadBytes is  | The deserializer fails to deserialize the byte       |
/// |           | compared to the number of expectedReadBytes.                                | stream. The comparison yields true because  both the |
/// |           |                                                                             | actual read and expected numbers are equal to 0.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00243__COM, SWS_CM_ARA_90445_1, PRS_SOMEIP_00218__COM, SWS_CM_ARA_01046_1,
///      SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithFixedLengthFieldAndDuplicatedDataId)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0xA1, 0x00, 0x00, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x40, 0x00, /* length */ 0x41, 0x00, 0x00, 0x00, /* duplicated data id 0*/
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g: missing required member */
        /* .h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* .i:
                  tag */ 0x40, 0x08,
            /* length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x11, 0x10, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09, 0x08, 0x07
        // clang-format on
    };

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{0U};

    EXPECT_EQ(EventDeserializerStructTlvFixedLength.deserialize(buffer.data(),
                                                                static_cast<uint32_t>(buffer.size()),
                                                                &deserializedData,
                                                                actualReadBytes),
              false);
    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         This test case verifies the behavior of the deserializer by ensuring that it properly handles invalid
///         wire type found in the serialized byte stream.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate a uint8_t buffer to be deserialized and add a       |                                                      |
/// |           | duplicated data ID                                                          |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer.The number of actualReadBytes is  | The deserializer fails to deserialize the byte       |
/// |           | compared to the number of expectedReadBytes.                                | stream. The comparison yields true because  both the |
/// |           |                                                                             | actual read and expected numbers are equal to 0.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00243__COM, SWS_CM_ARA_90445_1, PRS_SOMEIP_00218__COM, PRS_SOMEIP_00241__COM,
///      SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithFixedLengthFieldAndInvalidWireType)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0xA1, 0x00, 0x00, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x80, 0x02, /* length */ 0x41, 0x00, 0x00, 0x00, /* Invalid wire type 8. */
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x40, 0x04, /* length */ 0x02, 0x00, 0x00, 0x00, 
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x40, 0x05,
            /* length */ 0x1A, 0x00, 0x00, 0x00,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g: missing required member */
        /* .h:
                  tag */ 0x40, 0x07,
            /* length */ 0x12, 0x00, 0x00, 0x00,
            /* value */  0xFF, 0xFF, 0xFE, 0xFF, 0xFD, 0xFF, 0xFC, 0xFF, 0xFB, 0xFF, 0xFA, 0xFF, 0xFD,
                         0x00, 0xFE, 0x00, 0xFF, 0x00,
        /* .i:
                  tag */ 0x40, 0x08,
            /* length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x11, 0x10, 0x0F, 0x0E, 0x0D, 0x0C, 0x0B, 0x0A, 0x09, 0x08, 0x07
        // clang-format on
    };

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{0U};

    EXPECT_EQ(EventDeserializerStructTlvFixedLength.deserialize(buffer.data(),
                                                                static_cast<uint32_t>(buffer.size()),
                                                                &deserializedData,
                                                                actualReadBytes),
              false);
    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it properly deserializes the byte stream
///         with dynamic length field size.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized.                                                               |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer. Compare the deserialized data    | The data is successfully deserialized into the       |
/// |           | stored in the deserializedData with the respective data previously          | deserializedData structure variable.                 |
/// |           | respective data previously stored in the buffer.                            | The deserialized data matches the expected data.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[SWS_CM_ARA_90445_1, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithDynamicLengthField)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0x85, 0x02, 0x01, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x50, 0x02, /* length */ 0x41,
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x50, 0x04, /* length */ 0x02,
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x50, 0x05,
            /* length */ 0x1A,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g:
                  tag */ 0x50, 0x06,
            /* length */ 0x08,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00
        // clang-format on
    };
    // .h:
    buffer.insert(buffer.end(), {0x60, 0x07}); /* tag */
    buffer.insert(buffer.end(), {0x00, 0x02}); /* length */
    buffer.insert(buffer.end(), 512, 0x33);    /* value */
    // .i:
    buffer.insert(buffer.end(), {0x70, 0x08});             /* tag */
    buffer.insert(buffer.end(), {0x01, 0x00, 0x01, 0x00}); /* length */
    buffer.insert(buffer.end(), 65537, 0x1F);              /* value */

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{static_cast<uint32_t>(buffer.size())};

    EXPECT_EQ(EventDeserializerStructTlvDynamicLength.deserialize(buffer.data(),
                                                                  static_cast<uint32_t>(buffer.size()),
                                                                  &deserializedData,
                                                                  actualReadBytes),
              true);

    EXPECT_EQ(deserializedData.a, 0x01);
    EXPECT_EQ(deserializedData.b, b_enum::VAL2);
    EXPECT_EQ(deserializedData.c.c1, 0x03);
    EXPECT_EQ(deserializedData.c.c2, 0x04);
    EXPECT_EQ(deserializedData.c.c3.c31, 0x05);
    EXPECT_EQ(deserializedData.c.c3.c32.c321, 0x06);
    EXPECT_EQ(deserializedData.c.c3.c32.c322[0], 0x07);
    EXPECT_EQ(deserializedData.c.c3.c32.c323, 0x27);
    EXPECT_EQ(deserializedData.c.c3.c33, 0x28);
    EXPECT_EQ(deserializedData.c.c4[0], 0x07);
    EXPECT_EQ(deserializedData.c.c5, 0x07);
    EXPECT_EQ(deserializedData.d, 0x29);
    EXPECT_EQ(deserializedData.e.e1, 0x2A);
    EXPECT_EQ(deserializedData.e.e2, 0x2B);
    EXPECT_EQ(deserializedData.f[0], 0x54);

    ASSERT_TRUE(holds_alternative<int32_t>(deserializedData.g));
    EXPECT_EQ(*deserializedData.g.get<int32_t>(), static_cast<int32_t>(0x2A));

    ASSERT_EQ(deserializedData.h.size(), 256);
    EXPECT_EQ(deserializedData.h[5], 0x3333);

    ASSERT_EQ(deserializedData.i.size(), 65537);
    EXPECT_EQ(deserializedData.i[10], 0x1F);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         This test case verifies the correct behavior of the deserializer when it cannot find a non-optional
///          member in the serialized byte stream.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate a uint8_t buffer to be deserialized and add a       |                                                      |
/// |           | duplicated data ID                                                          |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer.The number of actualReadBytes is  | The deserializer fails to deserialize the byte       |
/// |           | compared to the number of expectedReadBytes.                                | stream. The comparison yields true because  both the |
/// |           |                                                                             | actual read and expected numbers are equal to 0.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00218__COM, SWS_CM_ARA_90445_1, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithDynamicLengthFieldAndMissingNonOptionMemeber)
{
    TlvStruct deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0x7A, 0x02, 0x01, 0x00,
        /* .a: tag */ 0x00, 0x00, /* value */ 0x01,
        /* .b: tag */ 0x00, 0x01, /* value */ 0x02,
        /* .c: tag */ 0x50, 0x02, /* length */ 0x41,
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x00, 0x03, /* value */ 0x29,
        /* .e: tag */ 0x50, 0x04, /* length */ 0x02,
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f:
                  tag */ 0x50, 0x05,
            /* length */ 0x1A,
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
         /* .g: missing required member */
        // clang-format on
    };
    // .h:
    buffer.insert(buffer.end(), {0x60, 0x07}); /* tag */
    buffer.insert(buffer.end(), {0x00, 0x02}); /* length */
    buffer.insert(buffer.end(), 512, 0x33);    /* value */
    // .i:
    buffer.insert(buffer.end(), {0x70, 0x08});             /* tag */
    buffer.insert(buffer.end(), {0x01, 0x00, 0x01, 0x00}); /* length */
    buffer.insert(buffer.end(), 65537, 0x1F);              /* value */

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{0U};

    EXPECT_EQ(EventDeserializerStructTlvDynamicLength.deserialize(buffer.data(),
                                                                  static_cast<uint32_t>(buffer.size()),
                                                                  &deserializedData,
                                                                  actualReadBytes),
              false);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it accurately deserializes a container.
///         This container should include data from serialized struct members with dynamically sized lengthfields and
///         optional data elements.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized.                                                               |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer. Compare the deserialized data    | The data is successfully deserialized into the       |
/// |           | stored in the deserializedData with the respective data previously          | deserializedData structure variable.                 |
/// |           | respective data previously stored in the buffer.                            | The deserialized data matches the expected data.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00223__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithDynamicLengthFieldAndWithAllOptionalMembers)
{
    TlvStructWithOptionalMembers deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0x85, 0x02, 0x01, 0x00,
        /* .a: tag */ 0x0F, 0xF7, /* value */ 0x01, /* Optional member */
        /* .b: tag */ 0x0F, 0xF8, /* value */ 0x02, /* Optional member */
        /* .c: tag */ 0x5F, 0xF9, /* length */ 0x41, /* Optional member */
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x0F, 0xFA, /* value */ 0x29,
        /* .e: tag */ 0x5F, 0xFB, /* length */ 0x02,
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f: tag */ 0x5F, 0xFC, /* Optional member */
            /* length */ 0x1A,
            /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                        0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g: tag */ 0x5F, 0xFD, /* Optional member */
            /* length */ 0x08,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00
        // clang-format on
    };
    // .h: /* Optional member */
    buffer.insert(buffer.end(), {0x6F, 0xFE}); /* tag */
    buffer.insert(buffer.end(), {0x00, 0x02}); /* length */
    buffer.insert(buffer.end(), 512, 0x33);    /* value */
    // .i: /* Optional member */
    buffer.insert(buffer.end(), {0x7F, 0xFF});             /* tag */
    buffer.insert(buffer.end(), {0x01, 0x00, 0x01, 0x00}); /* length */
    buffer.insert(buffer.end(), 65537, 0x1F);              /* value */

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes = static_cast<uint32_t>(buffer.size());

    EXPECT_EQ(EventDeserializerStructTlvWithOptionalMembers.deserialize(buffer.data(),
                                                                        static_cast<uint32_t>(buffer.size()),
                                                                        &deserializedData,
                                                                        actualReadBytes),
              true);

    ASSERT_TRUE(deserializedData.a.has_value());
    EXPECT_EQ(*deserializedData.a, 0x01);

    ASSERT_TRUE(deserializedData.b.has_value());
    EXPECT_EQ(*deserializedData.b, 0x02);

    ASSERT_TRUE(deserializedData.c.has_value());
    EXPECT_EQ((*deserializedData.c).c1, 0x03);
    EXPECT_EQ((*deserializedData.c).c2, 0x04);
    EXPECT_EQ((*deserializedData.c).c3.c31, 0x05);
    EXPECT_EQ((*deserializedData.c).c3.c32.c321, 0x06);
    EXPECT_EQ((*deserializedData.c).c3.c32.c322[0], 0x07);
    EXPECT_EQ((*deserializedData.c).c3.c32.c323, 0x27);
    EXPECT_EQ((*deserializedData.c).c3.c33, 0x28);
    EXPECT_EQ((*deserializedData.c).c4[0], 0x07);
    EXPECT_EQ((*deserializedData.c).c5, 0x07);

    EXPECT_EQ(deserializedData.d, 0x29);
    EXPECT_EQ(deserializedData.e.e1, 0x2A);
    EXPECT_EQ(deserializedData.e.e2, 0x2B);

    ASSERT_TRUE(deserializedData.f.has_value());
    EXPECT_EQ((*deserializedData.f)[0], 0x54);

    ASSERT_TRUE(deserializedData.g.has_value());
    ASSERT_TRUE(holds_alternative<int32_t>(*deserializedData.g));
    EXPECT_EQ(*(*deserializedData.g).get<int32_t>(), static_cast<int32_t>(0x2A));

    ASSERT_TRUE(deserializedData.h.has_value());
    EXPECT_EQ((*deserializedData.h)[5], 0x3333);

    ASSERT_TRUE(deserializedData.c.has_value());
    EXPECT_EQ((*deserializedData.i)[10], 0x1F);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///        Verify the correct behavior of the deserializer by ensuring that it properly deserializes the container.
///        It should correctly handle data from serialized struct members with dynamically sized length fields and
///        accommodate the absence of one optional data element.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized.                                                               |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer. Compare the deserialized data    | The data is successfully deserialized into the       |
/// |           | stored in the deserializedData with the respective data previously          | deserializedData structure variable.                 |
/// |           | respective data previously stored in the buffer.                            | The deserialized data matches the expected data.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00223__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithDynamicLengthFieldAndWithMissingOptionalMembers)
{
    TlvStructWithOptionalMembers deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0x79, 0x02, 0x00, 0x00,
        /* .a is missing */
        /* .b is missing */
        /* .c: tag */ 0x5F, 0xF9, /* length */ 0x41, /* Optional member */
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07,
        /* .d: tag */ 0x0F, 0xFA, /* value */ 0x29,
        /* .e: tag */ 0x5F, 0xFB, /* length */ 0x02,
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f: tag */ 0x5F, 0xFC, /* length */ 0x1A, /* Optional member */
             /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                         0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .g: tag */ 0x6F, 0xFD, /* length */ 0x08, 0x00, /* Optional member */
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00
        // clang-format on
    };
    // .h: /* Optional member */
    buffer.insert(buffer.end(), {0x6F, 0xFE}); /* tag */
    buffer.insert(buffer.end(), {0x00, 0x02}); /* length */
    buffer.insert(buffer.end(), 512, 0x33);    /* value */
    /* .i is missing */

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes = static_cast<uint32_t>(buffer.size());

    EXPECT_EQ(EventDeserializerStructTlvWithOptionalMembers.deserialize(buffer.data(),
                                                                        static_cast<uint32_t>(buffer.size()),
                                                                        &deserializedData,
                                                                        actualReadBytes),
              true);

    EXPECT_FALSE(deserializedData.a.has_value());
    EXPECT_FALSE(deserializedData.b.has_value());

    ASSERT_TRUE(deserializedData.c.has_value());
    EXPECT_EQ((*deserializedData.c).c1, 0x03);
    EXPECT_EQ((*deserializedData.c).c2, 0x04);
    EXPECT_EQ((*deserializedData.c).c3.c31, 0x05);
    EXPECT_EQ((*deserializedData.c).c3.c32.c321, 0x06);
    EXPECT_EQ((*deserializedData.c).c3.c32.c322[0], 0x07);
    EXPECT_EQ((*deserializedData.c).c3.c32.c323, 0x27);
    EXPECT_EQ((*deserializedData.c).c3.c33, 0x28);
    EXPECT_EQ((*deserializedData.c).c4[0], 0x07);
    EXPECT_EQ((*deserializedData.c).c5, 0x07);

    EXPECT_EQ(deserializedData.d, 0x29);
    EXPECT_EQ(deserializedData.e.e1, 0x2A);
    EXPECT_EQ(deserializedData.e.e2, 0x2B);

    ASSERT_TRUE(deserializedData.f.has_value());
    EXPECT_EQ((*deserializedData.f)[0], 0x54);

    ASSERT_TRUE(deserializedData.g.has_value());
    ASSERT_TRUE(holds_alternative<int32_t>(*deserializedData.g));
    EXPECT_EQ(*(*deserializedData.g).get<int32_t>(), static_cast<int32_t>(0x2A));

    ASSERT_TRUE(deserializedData.c.has_value());
    EXPECT_EQ((*deserializedData.h)[5], 0x3333);

    EXPECT_FALSE(deserializedData.i.has_value());

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it accurately deserializes a container.
///         This container should include data from serialized struct members with dynamically sized lengthfields and
///         optional data elements. The serialized members are unordered.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized. The buffer is populated with the struct member unordered.     |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer. Compare the deserialized data    | The data is successfully deserialized into the       |
/// |           | stored in the deserializedData with the respective data previously          | deserializedData structure variable.                 |
/// |           | respective data previously stored in the buffer.                            | The deserialized data matches the expected data.     |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00223__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithDynamicLengthFieldAndUnorderedMembers)
{
    TlvStructWithOptionalMembers deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0x85, 0x02, 0x01, 0x00,
        /* .g: tag */ 0x5F, 0xFD, /* Optional member */
            /* length */ 0x08,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00,
        /* .a: tag */ 0x0F, 0xF7, /* value */ 0x01, /* Optional member */
        /* .b: tag */ 0x0F, 0xF8, /* value */ 0x02, /* Optional member */
        /* .d: tag */ 0x0F, 0xFA, /* value */ 0x29,
        /* .e: tag */ 0x5F, 0xFB, /* length */ 0x02,
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f: tag */ 0x5F, 0xFC, /* Optional member */
            /* length */ 0x1A,
            /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                        0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .c: tag */ 0x5F, 0xF9, /* length */ 0x41, /* Optional member */
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07
        // clang-format on
    };
    // .h: /* Optional member */
    buffer.insert(buffer.end(), {0x6F, 0xFE}); /* tag */
    buffer.insert(buffer.end(), {0x00, 0x02}); /* length */
    buffer.insert(buffer.end(), 512, 0x33);    /* value */
    // .i: /* Optional member */
    buffer.insert(buffer.end(), {0x7F, 0xFF});             /* tag */
    buffer.insert(buffer.end(), {0x01, 0x00, 0x01, 0x00}); /* length */
    buffer.insert(buffer.end(), 65537, 0x1F);              /* value */

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes = static_cast<uint32_t>(buffer.size());

    EXPECT_EQ(EventDeserializerStructTlvWithOptionalMembers.deserialize(buffer.data(),
                                                                        static_cast<uint32_t>(buffer.size()),
                                                                        &deserializedData,
                                                                        actualReadBytes),
              true);

    ASSERT_TRUE(deserializedData.a.has_value());
    EXPECT_EQ(*deserializedData.a, 0x01);

    ASSERT_TRUE(deserializedData.b.has_value());
    EXPECT_EQ(*deserializedData.b, 0x02);

    ASSERT_TRUE(deserializedData.c.has_value());
    EXPECT_EQ((*deserializedData.c).c1, 0x03);
    EXPECT_EQ((*deserializedData.c).c2, 0x04);
    EXPECT_EQ((*deserializedData.c).c3.c31, 0x05);
    EXPECT_EQ((*deserializedData.c).c3.c32.c321, 0x06);
    EXPECT_EQ((*deserializedData.c).c3.c32.c322[0], 0x07);
    EXPECT_EQ((*deserializedData.c).c3.c32.c323, 0x27);
    EXPECT_EQ((*deserializedData.c).c3.c33, 0x28);
    EXPECT_EQ((*deserializedData.c).c4[0], 0x07);
    EXPECT_EQ((*deserializedData.c).c5, 0x07);

    EXPECT_EQ(deserializedData.d, 0x29);
    EXPECT_EQ(deserializedData.e.e1, 0x2A);
    EXPECT_EQ(deserializedData.e.e2, 0x2B);

    ASSERT_TRUE(deserializedData.f.has_value());
    EXPECT_EQ((*deserializedData.f)[0], 0x54);

    ASSERT_TRUE(deserializedData.g.has_value());
    ASSERT_TRUE(holds_alternative<int32_t>(*deserializedData.g));
    EXPECT_EQ(*(*deserializedData.g).get<int32_t>(), static_cast<int32_t>(0x2A));

    ASSERT_TRUE(deserializedData.h.has_value());
    EXPECT_EQ((*deserializedData.h)[5], 0x3333);

    ASSERT_TRUE(deserializedData.c.has_value());
    EXPECT_EQ((*deserializedData.i)[10], 0x1F);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}

/// @page CT_Struct_TLV_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
///     **Test Case:**
///         Verify the correct behavior of the deserializer by ensuring that it accurately deserializes a container.
///         This container should include data from serialized struct members with dynamically sized lengthfields and
///         optional data elements. The serialized byte stream contains duplicated optional members.
///
///     **Test Strategy:**
///         To describe the test strategy for testing the serializer's functionality, we will adopt a behavioral test
///         approach.
///
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | Test step | Description                                                                 | Expected result                                      |
/// +===========+=============================================================================+======================================================+
/// | 1         | Initialize and populate deserializedData and an uint8_t buffer to be        |                                                      |
/// |           | deserialized. The buffer is populated with duplicated optional members.     |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
/// | 2         | Deserialize the data stored in the buffer. Compare the deserialized data    | The data is not successfully deserialized.           |
/// |           | stored in the deserializedData with the respective data previously          |                                                      |
/// |           | respective data previously stored in the buffer.                            |                                                      |
/// +-----------+-----------------------------------------------------------------------------+------------------------------------------------------+
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00223__COM, SWS_CM_ARA_01046_1, SWS_CM_ARA_90446_1, PRS_SOMEIP_00204__COM]}
/// @}
TEST_F(Struct_TLV_CT, Deserializer_StructTlvWithDynamicLengthFieldAndDuplicatedOptionalMembers)
{
    TlvStructWithOptionalMembers deserializedData{};
    ara::core::Vector<uint8_t> buffer = {
        // clang-format off
        /* length */ 0x85, 0x02, 0x01, 0x00,
        /* .g: tag */ 0x5F, 0xFD, /* Optional member */
            /* length */ 0x08,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00,
        /* .g: tag */ 0x5F, 0xFD, /* Optional member */
            /* length */ 0x08,
            /* type */ 0x01, 0x00, 0x00, 0x00,
            /* data */ 0x2A, /* padding */ 0x00, 0x00, 0x00,
        /* .a: tag */ 0x0F, 0xF7, /* value */ 0x01, /* Optional member */
        /* .b: tag */ 0x0F, 0xF8, /* value */ 0x02, /* Optional member */
        /* .d: tag */ 0x0F, 0xFA, /* value */ 0x29,
        /* .e: tag */ 0x5F, 0xFB, /* length */ 0x02,
        /* .e.e1: value */ 0x2A,
        /* .e.e2: value */ 0x2B,
        /* .f: tag */ 0x5F, 0xFC, /* Optional member */
            /* length */ 0x1A,
            /* value */ 0xEF, 0xBB, 0xBF, 0x54, 0x68, 0x69, 0x73, 0x20, 0x69, 0x73, 0x20, 0x61, 0x20,
                        0x74, 0x65, 0x73, 0x74, 0x20, 0x73, 0x74, 0x72, 0x69, 0x6E, 0x67, 0x21, 0x00,
        /* .c: tag */ 0x5F, 0xF9, /* length */ 0x41, /* Optional member */
        /* .c.c1: value */ 0x03,
        /* .c.c2: value */ 0x04,
        /* .c.c3: length */ 0x2B, 0x00, 0x00, 0x00,
        /* .c.c3.c31: value */ 0x05,
        /* .c.c3.c32: length */ 0x25, 0x00, 0x00, 0x00,
        /* .c.c3.c32.c321: value */ 0x06, /* no inner struct support yet*/
        /* .c.c3.c32.c322:
              length */ 0x1F, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13,
                        0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20,
                        0x21, 0x22, 0x23, 0x24, 0x25, /* no inner struct TLV support yet! */
        /* .c.c3.c32.c323:
            value */ 0x27, /* no inner struct TLV support yet! */
        /* .c.c3.c33 : value */ 0x28,
        /* .c.c4:
              length */ 0x0B, 0x00, 0x00, 0x00,
            /* value */ 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11,
        /* .c.c5: value */ 0x07
        // clang-format on
    };
    // .h: /* Optional member */
    buffer.insert(buffer.end(), {0x6F, 0xFE}); /* tag */
    buffer.insert(buffer.end(), {0x00, 0x02}); /* length */
    buffer.insert(buffer.end(), 512, 0x33);    /* value */
    // .i: /* Optional member */
    buffer.insert(buffer.end(), {0x7F, 0xFF});             /* tag */
    buffer.insert(buffer.end(), {0x01, 0x00, 0x01, 0x00}); /* length */
    buffer.insert(buffer.end(), 65537, 0x1F);              /* value */

    uint32_t actualReadBytes{0U};
    uint32_t expectedReadBytes{0U};

    EXPECT_EQ(EventDeserializerStructTlvWithOptionalMembers.deserialize(buffer.data(),
                                                                        static_cast<uint32_t>(buffer.size()),
                                                                        &deserializedData,
                                                                        actualReadBytes),
              false);

    EXPECT_EQ(actualReadBytes, expectedReadBytes);
}
} // namespace deserialize

} // namespace testing
} // namespace templates
} // namespace com
