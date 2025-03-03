// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

// Unit Under Test
#include "SerializeBasicTypes.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace serializer
{
namespace testing
{
/// @defgroup UT_SerializeBasicTypes_Tests Serialize Basic Types tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SerializeBasicTypes_UT
///     :id: TS_SerializeBasicTypesUT
///     :status: accepted
///     :tests: SWS_CM_EXT_10036_1, SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, SWS_CM_EXT_10276_1, SWS_CM_EXT_10280_1,
///             SWS_CM_EXT_10281_1, SWS_CM_EXT_10283_1, PRS_SOMEIP_00369, PRS_SOMEIP_00214__COM,
///             PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///             PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM,
///             PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
///     :tags: test_req_based, test_boundary
///
///     **Test Scope**
///
///          Test that serialization of basic types is correct.
///
///     **Test Design**
///
///         Check the creation of a new SerializerSettings instance and call the serialize function with basic types.
///
///         .. doxygengroup:: SerializeBasicTypes_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class SerializeBasicTypes_UT : public ::testing::Test
{
public:
    com::serializer::SerializerSettings settings;
};

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize primitive type uint32_t**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Primitive type is serialized base on byte order.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10036_1]}
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_primitive_uint32)
{
    uint32_t input = 0xABDCEF;
    ara::core::Vector<uint8_t> outData(4);
    ara::core::Vector<uint8_t> expectedData      = {0xEF, 0xDC, 0xAB, 0x00};
    ara::core::Vector<uint8_t> expectSwappedData = {0x00, 0xAB, 0xDC, 0xEF};
    settings.byteOrder                           = com::serializer::ByteOrder::kLittleEndian;

    // Insuficient Buffer
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 2, settings));

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedData);

    settings.byteOrder = com::serializer::ByteOrder::kBigEndian;
    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectSwappedData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize primitive type uint8_t**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Primitive type is serialized.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10036_1]}
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_primitive_uint8)
{
    uint8_t input = 0xAB;
    ara::core::Vector<uint8_t> outData(1);
    ara::core::Vector<uint8_t> expectedData = {0xAB};

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns TRUE and serialized data is the same as the expected data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
//@ID{[SWS_CM_EXT_10276]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_string)
{
    ara::core::String input = "AAAAAA";
    ara::core::Vector<uint8_t> outData(14);
    ara::core::Vector<uint8_t> expectedData = {
        0x00,
        0x00,
        0x00,
        0x0A, // First four are the length field
        239U,
        187U,
        191U, // String BOM
        'A',  // Actual string
        'A',
        'A',
        'A',
        'A',
        'A',
        '\0', // Null terminator
    };
    settings.byteOrder             = com::serializer::ByteOrder::kBigEndian;
    settings.sizeStringLengthField = 4;

    // InsuficientBuffer
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 9, settings));

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_string_fail_to_write_length)
{
    ara::core::String input251Chars(251, 'A');
    ara::core::String input252Chars(252, 'A');
    // This should allow strings with maximum 251 characters
    settings.sizeStringLengthField = 1;
    ara::core::Vector<uint8_t> outData(512);

    EXPECT_TRUE(
        com::serializer::serialize(input251Chars, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_FALSE(
        com::serializer::serialize(input252Chars, outData.data(), static_cast<uint32_t>(outData.size()), settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize with no buffer.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_string_fail_nullbuffer)
{
    ara::core::String str("Null buffer pointer.");
    settings.sizeStringLengthField = 1;

    EXPECT_FALSE(com::serializer::serialize(str, nullptr, 0U, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize with `isDynamicLengthFieldSize` and `hasTlvTag` set to true.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_string_dynamic_length_field_size_and_tlv_tag)
{
    ara::core::String str("Null buffer pointer.");
    ara::core::Vector<uint8_t> buffer(64);
    settings.isDynamicLengthFieldSize = true;
    bool hasTlvTag{true};

    EXPECT_TRUE(
        com::serializer::serialize(str, buffer.data(), static_cast<uint32_t>(buffer.size()), settings, hasTlvTag));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize array of uint8_t**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns TRUE and serialized data is the same as the expected data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_array_1Byte)
{
    ara::core::Array<uint8_t, 10> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Vector<uint8_t> outData(10);
    settings.sizeArrayLengthField = 0;

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    for (uint32_t i = 0; i < outData.size(); i++)
    {
        EXPECT_EQ(input[i], outData[i]);
    }
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize array of uint32_t**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns TRUE and serialized data is the same as the expected data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_array_4Bytes)
{
    ara::core::Array<uint32_t, 10> input = {0xABCDEF00,
                                            0xABCDEF01,
                                            0xABCDEF02,
                                            0xABCDEF03,
                                            0xABCDEF04,
                                            0xABCDEF05,
                                            0xABCDEF06,
                                            0xABCDEF07,
                                            0xABCDEF08,
                                            0xABCDEF09};
    ara::core::Vector<uint8_t> outData(44);
    ara::core::Vector<uint8_t> expectedLittleData = {0x28, 0x00, 0x00, 0x00, // Length field
                                                     0x00, 0xef, 0xcd, 0xab, 0x01, 0xef, 0xcd, 0xab, 0x02, 0xef,
                                                     0xcd, 0xab, 0x03, 0xef, 0xcd, 0xab, 0x04, 0xef, 0xcd, 0xab,
                                                     0x05, 0xef, 0xcd, 0xab, 0x06, 0xef, 0xcd, 0xab, 0x07, 0xef,
                                                     0xcd, 0xab, 0x08, 0xef, 0xcd, 0xab, 0x09, 0xef, 0xcd, 0xab};

    ara::core::Vector<uint8_t> expectedBigData = {0x00, 0x00, 0x00, 0x28, // Length field
                                                  0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                                  0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                                  0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                                  0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};

    settings.sizeArrayLengthField = 4;
    settings.byteOrder            = ByteOrder::kLittleEndian;

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedLittleData);

    settings.byteOrder = ByteOrder::kBigEndian;
    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedBigData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize array of uint8_t with boundary errors**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_array_boundary_errors)
{
    ara::core::Array<uint8_t, 256> input;
    ara::core::Vector<uint8_t> outData(257);
    settings.sizeArrayLengthField = 1;

    // Insufficient buffer
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 256, settings));

    // Cannot write length field
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 257, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize array of uint8_t with value errors**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_array_value_errors)
{
    ara::core::Array<uint8_t, 1> input;
    ara::core::Vector<uint8_t> outData;
    settings.sizeArrayLengthField = std::numeric_limits<uint32_t>::max();

    // Too large settings.sizeArrayLengthField
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 0, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize with no buffer.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_array_fail_nullbuffer)
{
    ara::core::Array<uint8_t, 64> arr;
    settings.sizeStringLengthField = 1;

    EXPECT_FALSE(com::serializer::serialize(arr, nullptr, 0U, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize with `isDynamicLengthFieldSize` and `hasTlvTag` set to true.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_array_dynamic_length_field_size_and_tlv_tag)
{
    ara::core::Array<uint32_t, 10> arr = {0xABCDEF00,
                                          0xABCDEF01,
                                          0xABCDEF02,
                                          0xABCDEF03,
                                          0xABCDEF04,
                                          0xABCDEF05,
                                          0xABCDEF06,
                                          0xABCDEF07,
                                          0xABCDEF08,
                                          0xABCDEF09};
    ara::core::Vector<uint8_t> buffer(64);
    settings.isDynamicLengthFieldSize = true;
    bool hasTlvTag{true};

    EXPECT_TRUE(
        com::serializer::serialize(arr, buffer.data(), static_cast<uint32_t>(buffer.size()), settings, hasTlvTag));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize vector of uint8_t**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns TRUE and serialized data is the same as the expected data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_1Byte)
{
    ara::core::Vector<uint8_t> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Vector<uint8_t> outData(11);
    ara::core::Vector<uint8_t> expectedData = {10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    settings.sizeVectorLengthField          = 1;

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize vector of uint32_t**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns TRUE and serialized data is the same as the expected data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_4Bytes)
{
    ara::core::Vector<uint32_t> input = {0xABCDEF00,
                                         0xABCDEF01,
                                         0xABCDEF02,
                                         0xABCDEF03,
                                         0xABCDEF04,
                                         0xABCDEF05,
                                         0xABCDEF06,
                                         0xABCDEF07,
                                         0xABCDEF08,
                                         0xABCDEF09};
    ara::core::Vector<uint8_t> outData(44);
    ara::core::Vector<uint8_t> expectedLittleData = {0x28, 0x00, 0x00, 0x00, // Length field
                                                     0x00, 0xef, 0xcd, 0xab, 0x01, 0xef, 0xcd, 0xab, 0x02, 0xef,
                                                     0xcd, 0xab, 0x03, 0xef, 0xcd, 0xab, 0x04, 0xef, 0xcd, 0xab,
                                                     0x05, 0xef, 0xcd, 0xab, 0x06, 0xef, 0xcd, 0xab, 0x07, 0xef,
                                                     0xcd, 0xab, 0x08, 0xef, 0xcd, 0xab, 0x09, 0xef, 0xcd, 0xab};

    ara::core::Vector<uint8_t> expectedBigData = {0x00, 0x00, 0x00, 0x28, // Length field
                                                  0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                                  0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                                  0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                                  0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};

    settings.sizeVectorLengthField = 4;
    settings.byteOrder             = ByteOrder::kLittleEndian;

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedLittleData);

    settings.byteOrder = ByteOrder::kBigEndian;
    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedBigData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize vector of uint8_t with boundary errors**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_boundary_errors)
{
    ara::core::Vector<uint8_t> input(256);
    ara::core::Vector<uint8_t> outData(257);
    settings.sizeVectorLengthField = 1;

    // Insufficient buffer
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 256, settings));

    // Cannot write length field
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 257, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize vector of uint8_t with value errors**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_value_errors)
{
    ara::core::Vector<uint8_t> input(1);
    ara::core::Vector<uint8_t> outData;
    settings.sizeVectorLengthField = std::numeric_limits<uint32_t>::max();

    // Too large settings.sizeVectorLengthField
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 0, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Attempt to serialize a vector with an invalid buffer (nullptr).**
///
/// **Test Steps**
///  1. Call serialize with invalid buffer.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_fail_nullbuffer)
{
    ara::core::Vector<uint8_t> vec(64);
    settings.sizeStringLengthField = 1;

    EXPECT_FALSE(com::serializer::serialize(vec, nullptr, 0U, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize vector with a TLV tag.**
///
/// **Test Steps**
///  1. Call serialize with `isDynamicLengthFieldSize` and `hasTlvTag` set to true.
///
/// **Expected Result**
///  Serialize call returns TRUE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_dynamic_length_field_size_and_tlv_tag)
{
    ara::core::Vector<uint32_t> vec = {0xABCDEF00,
                                       0xABCDEF01,
                                       0xABCDEF02,
                                       0xABCDEF03,
                                       0xABCDEF04,
                                       0xABCDEF05,
                                       0xABCDEF06,
                                       0xABCDEF07,
                                       0xABCDEF08,
                                       0xABCDEF09};
    ara::core::Vector<uint8_t> buffer(64);
    settings.isDynamicLengthFieldSize = true;
    bool hasTlvTag{true};

    EXPECT_TRUE(
        com::serializer::serialize(vec, buffer.data(), static_cast<uint32_t>(buffer.size()), settings, hasTlvTag));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize vecotr without length field.**
///
/// **Test Steps**
///  1. Call serialize on vector and expect it to be serialized without length field.
///
/// **Expected Result**
///  Serialize call returns TRUE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_vector_without_length_field)
{
    ara::core::Vector<uint32_t> vec = {0xABCDEF00,
                                       0xABCDEF01,
                                       0xABCDEF02,
                                       0xABCDEF03,
                                       0xABCDEF04,
                                       0xABCDEF05,
                                       0xABCDEF06,
                                       0xABCDEF07,
                                       0xABCDEF08,
                                       0xABCDEF09};
    ara::core::Vector<uint8_t> buffer(64);
    settings.isDynamicLengthFieldSize = false;
    settings.sizeVectorLengthField = 0U;
    bool hasTlvTag{false};

    EXPECT_TRUE(
        com::serializer::serialize(vec, buffer.data(), static_cast<uint32_t>(buffer.size()), settings, hasTlvTag));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize map of primitive types**
///
/// **Test Steps**
///  1. Call serialize.
///
/// **Expected Result**
///  Serialize call returns TRUE and serialized data is the same as the expected data.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10283_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_map)
{
    ara::core::Map<uint32_t, uint64_t> input = {{0xABCDEF01, 0x1122334455667788}, {0xABCDEF02, 0x1122334455667789}};
    ara::core::Vector<uint8_t> outData(28);
    ara::core::Vector<uint8_t> expectedData = {0x18, 0x00, 0x00, 0x00, // Length field
                                               0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                               0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    settings.sizeMapLengthField             = 4;
    settings.byteOrder                      = ByteOrder::kLittleEndian;

    EXPECT_TRUE(com::serializer::serialize(input, outData.data(), static_cast<uint32_t>(outData.size()), settings));
    EXPECT_EQ(outData, expectedData);
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize map of primitive types with boundary errors**
///
/// **Test Steps**
///  1. Call serialize and test boundary errors.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10283_1]}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_map_boundary_errors)
{
    ara::core::Map<uint32_t, uint64_t> input;
    for (uint32_t i = 0; i < 22; i++)
    {
        input[i] = i;
    }
    settings.sizeMapLengthField = 1;
    // The serialized size should be 264 + 1 length field
    ara::core::Vector<uint8_t> outData(265);
    ASSERT_EQ(computeSerializedSize(input, settings), 265);

    // Insufficient buffer
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 264, settings));

    // Cannot write length field
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 265, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize map of primitive types with value errors**
///
/// **Test Steps**
///  1. Call serialize and test value errors.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_map_value_errors)
{
    ara::core::Map<uint32_t, uint64_t> input = {{0, 0}};
    ara::core::Vector<uint8_t> outData;
    settings.sizeMapLengthField = std::numeric_limits<uint32_t>::max();

    // Too large settings.sizeMapLengthField
    EXPECT_FALSE(com::serializer::serialize(input, outData.data(), 0, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize with no buffer.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_map_fail_nullbuffer)
{
    ara::core::Map<uint32_t, uint64_t> map;
    settings.sizeStringLengthField = 1;

    EXPECT_FALSE(com::serializer::serialize(map, nullptr, 0U, settings));
}

/// @addtogroup SerializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize string with too small length field**
///
/// **Test Steps**
///  1. Call serialize with `isDynamicLengthFieldSize` and `hasTlvTag` set to true.
///
/// **Expected Result**
///  Serialize call returns FALSE.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00228__COM, PRS_SOMEIP_00229__COM,
///      PRS_SOMEIP_00241__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM]}
/// @}
TEST_F(SerializeBasicTypes_UT, SerializeBasicTypes_map_dynamic_length_field_size_and_tlv_tag)
{
    ara::core::Map<uint8_t, uint16_t> map;
    for (uint8_t i = 0; i < 10; i++)
    {
        map[i] = i;
    }
    ara::core::Vector<uint8_t> buffer(64);
    settings.isDynamicLengthFieldSize = true;
    bool hasTlvTag{true};

    EXPECT_TRUE(
        com::serializer::serialize(map, buffer.data(), static_cast<uint32_t>(buffer.size()), settings, hasTlvTag));
}

} // namespace testing
} // namespace serializer
} // namespace com
