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
#include "DeserializeBasicTypes.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace serializer
{
namespace testing
{
/// @defgroup UT_DeserializeBasicTypes_Tests Deserialize Basic Types tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DeserializeBasicTypes_UT
///     :id: TS_DeserializeBasicTypesUT
///     :status: accepted
///     :tests: SWS_CM_EXT_10036_1, SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, SWS_CM_EXT_10276_1, SWS_CM_EXT_10280_1,
///             SWS_CM_EXT_10281_1, SWS_CM_EXT_10283_1, PRS_SOMEIP_00369, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///             PRS_SOMEIP_00208__COM, PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM,
///             PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM
///     :tags: test_req_based
///
///     **Test Scope**
///
///          Test that deserialization of basic types is correct.
///
///     **Test Design**
///
///         Check the creation of a new SerializerSettings instance and call the deserialize function with basic
///         types.
///
///         .. doxygengroup:: DeserializeBasicTypes_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class DeserializeBasicTypes_UT : public ::testing::Test
{
public:
    com::serializer::SerializerSettings settings;
};

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize primitive type uint32_t**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Primitive type is deserialized base on byte order.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10036_1]}
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_primitive_uint32)
{
    ara::core::Vector<uint8_t> inputLittle = {0xEF, 0xDC, 0xAB, 0x00};
    ara::core::Vector<uint8_t> inputBig    = {0x00, 0xAB, 0xDC, 0xEF};

    uint32_t output    = 0;
    settings.byteOrder = com::serializer::ByteOrder::kLittleEndian;
    uint32_t readData  = 0;
    EXPECT_TRUE(com::serializer::deserialize(output, inputLittle.data(), 4, settings, readData));
    EXPECT_EQ(output, 0xABDCEF);
    EXPECT_EQ(readData, 4);

    settings.byteOrder = com::serializer::ByteOrder::kBigEndian;
    EXPECT_TRUE(com::serializer::deserialize(output, inputBig.data(), 4, settings, readData));
    EXPECT_EQ(output, 0xABDCEF);
    EXPECT_EQ(readData, 4);

    // Insuficient Buffer
    EXPECT_FALSE(com::serializer::deserialize(output, inputBig.data(), 2, settings, readData));
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize primitive type uint8_t**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Primitive type is deserialized base on byte order.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10036_1]}
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_primitive_uint8)
{
    ara::core::Vector<uint8_t> input = {0xAB};
    uint8_t output                   = 0;
    uint32_t readData                = 0;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 1, settings, readData));
    EXPECT_EQ(output, 0xAB);
    EXPECT_EQ(readData, 1);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with insufficient buffer for BOM & Null terminator**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_cannotReadLength)
{
    ara::core::Vector<uint8_t> input = {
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
    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;

    // Check if missing mandatory buffer contents are detected
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 7, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with nullptr buffer**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_nullptr)
{
    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;

    // Check if missing mandatory buffer contents are detected
    EXPECT_FALSE(com::serializer::deserialize(output, nullptr, 7, settings, readData));
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with insufficient buffer for string length**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_insufficientBuffer)
{
    ara::core::Vector<uint8_t> input = {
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
    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 13, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
//@ID{[SWS_CM_EXT_10276]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_ok)
{
    ara::core::Vector<uint8_t> input = {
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
    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;

    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 14, settings, readData));
    EXPECT_EQ(output, ara::core::String("AAAAAA"));
    EXPECT_EQ(readData, 14);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with a not null terminated buffer**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_notNullTerminated)
{
    ara::core::Vector<uint8_t> input = {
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
        'A', // Missing null terminator
    };
    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 14, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with a smaller value for StringLength**
///
/// **Test Steps**
///  1. Call deserialize.(StringLengthField is smaller value than Bom+Termination)
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_smallerLength)
{
    ara::core::Vector<uint8_t> input = {
        0x00, 0x00, 0x00, 0x03, // Smaller value than 4(BomSize(3)+TerminationSize(1))
        0xef, 0xbb, 0xbf,       // String BOM
        'H',  'H',  'H',  'H',  'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', // Actual string
        '\0',                                                                               // Null terminator
    };

    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 24, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with incorrect BOM**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10274_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_incorrectBOM)
{
    ara::core::Vector<uint8_t> input = {
        0x00,
        0x00,
        0x00,
        0x0A, // First four are the length field
        240U, // Correct value is 239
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
    ara::core::String output;
    uint32_t readData = 0;

    settings.sizeStringLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 14, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint8_t with insufficient buffer**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_insufficientBuffer)
{
    ara::core::Vector<uint8_t> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Array<uint8_t, 10> output;
    uint32_t readData = 0;

    settings.sizeArrayLengthField = 0;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 9, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint8_t**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_1Byte)
{
    ara::core::Vector<uint8_t> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Array<uint8_t, 10> output;
    uint32_t readData = 0;

    settings.sizeArrayLengthField = 0;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 10, settings, readData));
    EXPECT_EQ(readData, 10);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint32_t**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_4Byte)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x28, // Length field
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Array<uint32_t, 10> output;
    ara::core::Array<uint32_t, 10> expectedOutput = {0xABCDEF00,
                                                     0xABCDEF01,
                                                     0xABCDEF02,
                                                     0xABCDEF03,
                                                     0xABCDEF04,
                                                     0xABCDEF05,
                                                     0xABCDEF06,
                                                     0xABCDEF07,
                                                     0xABCDEF08,
                                                     0xABCDEF09};

    uint32_t readData             = 0;
    settings.sizeArrayLengthField = 4;
    settings.byteOrder            = ByteOrder::kBigEndian;
    EXPECT_TRUE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()), settings, readData));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(expectedOutput, output);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint32_t with wrong length field**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10280_1]}
//@ID{[SWS_CM_EXT_10281_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_wrongLengthField)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x24, // Correct value is 0x28
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Array<uint32_t, 10> output;

    uint32_t readData             = 0;
    settings.sizeArrayLengthField = 4;
    settings.byteOrder            = ByteOrder::kBigEndian;
    EXPECT_FALSE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()), settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint8_t with insufficient buffer**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_cannotReadLengthField)
{
    ara::core::Vector<uint8_t> input = {10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Vector<uint8_t> output;
    uint32_t readData              = 0;
    settings.sizeVectorLengthField = 4;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 3, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Deserialize vector of uint8_t**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_1Byte)
{
    ara::core::Vector<uint8_t> input = {10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Vector<uint8_t> output;
    ara::core::Vector<uint8_t> expectedOutput = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    uint32_t readData                         = 0;
    settings.sizeVectorLengthField            = 1;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 11, settings, readData));
    EXPECT_EQ(readData, 11);
    EXPECT_EQ(output, expectedOutput);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint32_t**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_4Byte)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x28, // Length field
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Vector<uint32_t> output;
    ara::core::Vector<uint32_t> expectedOutput = {0xABCDEF00,
                                                  0xABCDEF01,
                                                  0xABCDEF02,
                                                  0xABCDEF03,
                                                  0xABCDEF04,
                                                  0xABCDEF05,
                                                  0xABCDEF06,
                                                  0xABCDEF07,
                                                  0xABCDEF08,
                                                  0xABCDEF09};

    uint32_t readData              = 0;
    settings.sizeVectorLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;
    EXPECT_TRUE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()), settings, readData));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(expectedOutput, output);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint32_t with insufficient buffer**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_insufficientBufferSize)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x28, // Length field
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Vector<uint32_t> output;
    uint32_t readData              = 0;
    settings.sizeVectorLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;
    EXPECT_FALSE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()) - 4U, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint32_t with buffer that is not multiple of type size**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_bufferIsNotMultipleOfTypeData)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x26, // Correct value is 0x28
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd, 0xef, 0x02, 0xab,
                                        0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04, 0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd,
                                        0xef, 0x06, 0xab, 0xcd, 0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd};
    ara::core::Vector<uint32_t> output;
    uint32_t readData              = 0;
    settings.sizeVectorLengthField = 4;
    settings.byteOrder             = ByteOrder::kBigEndian;
    EXPECT_FALSE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()), settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitives**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10283_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map)
{
    ara::core::Vector<uint8_t> input = {0x18, 0x00, 0x00, 0x00, // Length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                        0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    ara::core::Map<uint32_t, uint64_t> output;
    ara::core::Map<uint32_t, uint64_t> expectedOutput = {{0xABCDEF01, 0x1122334455667788},
                                                         {0xABCDEF02, 0x1122334455667789}};
    uint32_t readData                                 = 0;
    settings.sizeMapLengthField                       = 4;
    settings.byteOrder                                = ByteOrder::kLittleEndian;

    EXPECT_TRUE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()), settings, readData));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(output, expectedOutput);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitives with insufficient buffer for length field**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10283_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_cannotReadLengthField)
{
    ara::core::Vector<uint8_t> input = {0x18, 0x00, 0x00, 0x00, // Length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                        0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    ara::core::Map<uint32_t, uint64_t> output;

    uint32_t readData           = 0;
    settings.sizeMapLengthField = 4;
    settings.byteOrder          = ByteOrder::kLittleEndian;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 3, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitives with insufficient buffer for input**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10283_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_insufficientBuffer)
{
    ara::core::Vector<uint8_t> input = {0x18, 0x00, 0x00, 0x00, // Length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                        0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    ara::core::Map<uint32_t, uint64_t> output;
    uint32_t readData           = 0;
    settings.sizeMapLengthField = 4;
    settings.byteOrder          = ByteOrder::kLittleEndian;

    EXPECT_FALSE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()) - 4U, settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitives with buffer that is not multiple of type size**
///
/// **Test Steps**
///  1. Call deserialize.
///
/// **Expected Result**
///  Deserialize call returns FALSE.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_10172_1]}
//@ID{[SWS_CM_EXT_10283_1]}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_bufferIsNotMultipleOfTypeData)
{
    ara::core::Vector<uint8_t> input = {0x16, 0x00, 0x00, 0x00, // Length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22,
                                        0x11, 0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33};
    ara::core::Map<uint32_t, uint64_t> output;
    uint32_t readData           = 0;
    settings.sizeMapLengthField = 4;
    settings.byteOrder          = ByteOrder::kLittleEndian;

    EXPECT_FALSE(
        com::serializer::deserialize(output, input.data(), static_cast<uint32_t>(input.size()), settings, readData));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag with buffer size too small for BOM & Null terminator**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM,
///      PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM,
///      PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_bufferSizeTooSmallTlv)
{
    ara::core::Vector<uint8_t> input = {
        0x00,
        0x00,
        0x00,
        0x0A, // length field
        239U,
        187U,
        191U, // BOM
        'A',  // string
        'A',
        'A',
        'A',
        'A',
        'A',
        '\0', // null terminator
    };
    ara::core::String output;
    uint32_t readData = 0U;

    settings.sizeStringLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 7, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 7, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag with an invalid buffer**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM,
///      PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM,
///      PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_invalidBufferTlv)
{
    ara::core::String output;
    uint32_t readData = 0U;

    settings.sizeStringLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_FALSE(com::serializer::deserialize(output, nullptr, 7, settings, readData, lengthFieldSize_0));

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, nullptr, 7, settings, readData, lengthFieldSize_4));
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag with insufficient buffer size**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM,
///      PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM,
///      PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_insufficientBufferSizeTlv)
{
    ara::core::Vector<uint8_t> input = {
        0x00,
        0x00,
        0x00,
        0x0A, // length field
        239U,
        187U,
        191U, // BOM
        'A',  // string
        'A',
        'A',
        'A',
        'A',
        'A',
        '\0', // null terminator
    };
    ara::core::String output;
    uint32_t readData               = 0U;
    const uint8_t lengthFieldSize_0 = 0U;

    settings.sizeStringLengthField = 4U;
    settings.byteOrder             = ByteOrder::kBigEndian;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 13, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 13, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, SWS_CM_EXT_10276, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_withTlv)
{
    ara::core::Vector<uint8_t> input = {
        0x00,
        0x00,
        0x00,
        0x0A, // length field
        239U,
        187U,
        191U, // BOM
        'A',  // string
        'A',
        'A',
        'A',
        'A',
        'A',
        '\0', // null terminator
    };
    ara::core::String output;
    uint32_t readData = 0U;

    settings.sizeStringLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 14, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(output, ara::core::String("AAAAAA"));
    EXPECT_EQ(readData, 14);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 14, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(output, ara::core::String("AAAAAA"));
    EXPECT_EQ(readData, 14);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag and missing null terminator char**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM,
///      PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM,
///      PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_withoutNullTerminatorTlv)
{
    ara::core::Vector<uint8_t> input = {
        0x00,
        0x00,
        0x00,
        0x0A, // length field
        239U,
        187U,
        191U, // BOM
        'A',  // string
        'A',
        'A',
        'A',
        'A',
        'A',
        'A', // missing null terminator
    };
    ara::core::String output;
    uint32_t readData = 0U;

    settings.sizeStringLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 14, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 14, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag and invalid length field value**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM,
///      PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM,
///      PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_invalidLengthFieldSizeValueTlv)
{
    ara::core::Vector<uint8_t> input = {
        0x00, 0x00, 0x00, 0x03, // invalid value
        0xef, 0xbb, 0xbf,       // BOM
        'H',  'H',  'H',  'H',  'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', 'H', '\0',
    };

    ara::core::String output;
    uint32_t readData = 0U;

    settings.sizeStringLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 24, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 24, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize string with TLV tag and incorrect BOM**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10274, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM,
///      PRS_SOMEIP_00225__COM, PRS_SOMEIP_00224__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM,
///      PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_string_incorrectBOMTlv)
{
    ara::core::Vector<uint8_t> input = {
        0x00,
        0x00,
        0x00,
        0x0A, // length field
        240U, // correct value is 239
        187U,
        191U, // BOM
        'A',  // string
        'A',
        'A',
        'A',
        'A',
        'A',
        '\0', // null terminator
    };
    ara::core::String output;
    uint32_t readData = 0U;

    settings.sizeStringLengthField  = 4;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 14, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 14, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///  **Test Case: Deserialize array of uint8_t with TLV tag and insufficient buffer size**
///
///  **Test Steps:**
///   1. Call deserialize with lengthFieldSize 0.
///   2. Call deserialize with lengthFieldSize 4.
///
///  **Expected Result:**
///   Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10280, SWS_CM_EXT_10281, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_insufficientBufferSizeTlv)
{
    ara::core::Vector<uint8_t> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Array<uint8_t, 10> output;
    uint32_t readData = 0;

    settings.sizeArrayLengthField   = 0U;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 9, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint8_t with TLV tag**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///
/// **Expected Result:**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10280, SWS_CM_EXT_10281, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_1ByteLengthFieldTlv)
{
    ara::core::Vector<uint8_t> input = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Array<uint8_t, 10> output;
    uint32_t readData = 0U;

    settings.sizeArrayLengthField   = 0U;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 10, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 10);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint32_t with TLV tag**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10280, SWS_CM_EXT_10281, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_4ByteLengthFieldTlv)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x28, // length field
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Array<uint32_t, 10> output;
    ara::core::Array<uint32_t, 10> expectedOutput = {0xABCDEF00,
                                                     0xABCDEF01,
                                                     0xABCDEF02,
                                                     0xABCDEF03,
                                                     0xABCDEF04,
                                                     0xABCDEF05,
                                                     0xABCDEF06,
                                                     0xABCDEF07,
                                                     0xABCDEF08,
                                                     0xABCDEF09};

    uint32_t readData               = 0U;
    settings.sizeArrayLengthField   = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_TRUE(com::serializer::deserialize(output,
                                             input.data(),
                                             static_cast<uint32_t>(input.size()),
                                             settings,
                                             readData,
                                             lengthFieldSize_0));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(expectedOutput, output);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_TRUE(com::serializer::deserialize(output,
                                             input.data(),
                                             static_cast<uint32_t>(input.size()),
                                             settings,
                                             readData,
                                             lengthFieldSize_4));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(expectedOutput, output);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize array of uint32_t with TLV tag and wrong length field value**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10280, SWS_CM_EXT_10281, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_array_wrongLengthFieldValueTlv)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x24, // correct value is 0x28
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Array<uint32_t, 10> output;

    uint32_t readData               = 0U;
    settings.sizeArrayLengthField   = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()),
                                              settings,
                                              readData,
                                              lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()),
                                              settings,
                                              readData,
                                              lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint8_t with TLV tag and insufficient buffer size**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM,
///      PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_insufficientBufferSize1ByteTlv)
{
    ara::core::Vector<uint8_t> input = {10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Vector<uint8_t> output;
    uint32_t readData               = 0U;
    settings.sizeVectorLengthField  = 4U;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 3, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 3, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint8_t with TLV tag**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM,
///      PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_1ByteFieldLengthTlv)
{
    ara::core::Vector<uint8_t> input = {10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    ara::core::Vector<uint8_t> output;
    ara::core::Vector<uint8_t> expectedOutput = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    uint32_t readData                         = 0U;
    settings.sizeVectorLengthField            = 1U;
    const uint8_t lengthFieldSize_0           = 0U;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 11, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 11);
    EXPECT_EQ(output, expectedOutput);

    const uint8_t lengthFieldSize_1 = 1U;
    EXPECT_TRUE(com::serializer::deserialize(output, input.data(), 11, settings, readData, lengthFieldSize_1));
    EXPECT_EQ(readData, 11);
    EXPECT_EQ(output, expectedOutput);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint32_t with TLV tag**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM,
///      PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_4ByteLengthFieldTlv)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x28, // length field
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Vector<uint32_t> output;
    ara::core::Vector<uint32_t> expectedOutput = {0xABCDEF00,
                                                  0xABCDEF01,
                                                  0xABCDEF02,
                                                  0xABCDEF03,
                                                  0xABCDEF04,
                                                  0xABCDEF05,
                                                  0xABCDEF06,
                                                  0xABCDEF07,
                                                  0xABCDEF08,
                                                  0xABCDEF09};

    uint32_t readData               = 0U;
    settings.sizeVectorLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_TRUE(com::serializer::deserialize(output,
                                             input.data(),
                                             static_cast<uint32_t>(input.size()),
                                             settings,
                                             readData,
                                             lengthFieldSize_0));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(expectedOutput, output);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_TRUE(com::serializer::deserialize(output,
                                             input.data(),
                                             static_cast<uint32_t>(input.size()),
                                             settings,
                                             readData,
                                             lengthFieldSize_4));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(expectedOutput, output);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint32_t with TLV tag and insufficient buffer size**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM,
///      PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_insufficientBufferSize4ByteTlv)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x28, // length field
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd,
                                        0xef, 0x02, 0xab, 0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04,
                                        0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd, 0xef, 0x06, 0xab, 0xcd,
                                        0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd, 0xef, 0x09};
    ara::core::Vector<uint32_t> output;
    uint32_t readData               = 0U;
    settings.sizeVectorLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()) - 4U,
                                              settings,
                                              readData,
                                              lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()) - 4U,
                                              settings,
                                              readData,
                                              lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize vector of uint32_t with TLV tag anf invalid buffer size**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM, PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM,
///      PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM, PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_vector_invalidBufferSizeTlv)
{
    ara::core::Vector<uint8_t> input = {0x00, 0x00, 0x00, 0x26, // correct value is 0x28
                                        0xab, 0xcd, 0xef, 0x00, 0xab, 0xcd, 0xef, 0x01, 0xab, 0xcd, 0xef, 0x02, 0xab,
                                        0xcd, 0xef, 0x03, 0xab, 0xcd, 0xef, 0x04, 0xab, 0xcd, 0xef, 0x05, 0xab, 0xcd,
                                        0xef, 0x06, 0xab, 0xcd, 0xef, 0x07, 0xab, 0xcd, 0xef, 0x08, 0xab, 0xcd};
    ara::core::Vector<uint32_t> output;
    uint32_t readData               = 0U;
    settings.sizeVectorLengthField  = 4U;
    settings.byteOrder              = ByteOrder::kBigEndian;
    const uint8_t lengthFieldSize_0 = 0U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()),
                                              settings,
                                              readData,
                                              lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()),
                                              settings,
                                              readData,
                                              lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitives with TLV tag**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns TRUE and output is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10283, SWS_CM_EXT_10284, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_withTlvTag)
{
    ara::core::Vector<uint8_t> input = {0x18, 0x00, 0x00, 0x00, // length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                        0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    ara::core::Map<uint32_t, uint64_t> output;
    ara::core::Map<uint32_t, uint64_t> expectedOutput = {{0xABCDEF01, 0x1122334455667788},
                                                         {0xABCDEF02, 0x1122334455667789}};
    uint32_t readData                                 = 0U;
    settings.sizeMapLengthField                       = 4U;
    settings.byteOrder                                = ByteOrder::kLittleEndian;
    const uint8_t lengthFieldSize_0                   = 0U;

    EXPECT_TRUE(com::serializer::deserialize(output,
                                             input.data(),
                                             static_cast<uint32_t>(input.size()),
                                             settings,
                                             readData,
                                             lengthFieldSize_0));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(output, expectedOutput);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_TRUE(com::serializer::deserialize(output,
                                             input.data(),
                                             static_cast<uint32_t>(input.size()),
                                             settings,
                                             readData,
                                             lengthFieldSize_4));
    EXPECT_EQ(readData, input.size());
    EXPECT_EQ(output, expectedOutput);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitive types with TLV tag and not enough buffer size for the length field value**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10283, SWS_CM_EXT_10284, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_notEnoughBufferSizeTlv)
{
    ara::core::Vector<uint8_t> input = {0x18, 0x00, 0x00, 0x00, // length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                        0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    ara::core::Map<uint32_t, uint64_t> output;

    uint32_t readData               = 0U;
    settings.sizeMapLengthField     = 4U;
    settings.byteOrder              = ByteOrder::kLittleEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 3, settings, readData, lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output, input.data(), 3, settings, readData, lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitive types with insufficient buffer for input in TLV context**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10283, SWS_CM_EXT_10284, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_insufficientBufferSizeTlv)
{
    ara::core::Vector<uint8_t> input = {0x18, 0x00, 0x00, 0x00, // length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11,
                                        0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11};
    ara::core::Map<uint32_t, uint64_t> output;
    uint32_t readData               = 0U;
    settings.sizeMapLengthField     = 4U;
    settings.byteOrder              = ByteOrder::kLittleEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()) - 4U,
                                              settings,
                                              readData,
                                              lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()) - 4U,
                                              settings,
                                              readData,
                                              lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

/// @addtogroup DeserializeBasicTypes_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize map of primitive types with TLV tag and invalid buffer size**
///
/// **Test Steps:**
///  1. Call deserialize with lengthFieldSize 0.
///  2. Call deserialize with lengthFieldSize 4.
///
/// **Expected Result:**
///  Deserialize call returns FALSE.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10172_1, SWS_CM_EXT_10283, SWS_CM_EXT_10284, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00221__COM,
///      PRS_SOMEIP_00208__COM, PRS_SOMEIP_00227__COM, PRS_SOMEIP_00226__COM, PRS_SOMEIP_00242__COM,
///      PRS_SOMEIP_00243__COM, PRS_SOMEIP_00223__COM]}
/// @}
TEST_F(DeserializeBasicTypes_UT, DeserializeBasicTypes_map_invalidBufferSizeNotMultipleOfTypeDataTlv)
{
    ara::core::Vector<uint8_t> input = {0x16, 0x00, 0x00, 0x00, // length field
                                        0x01, 0xef, 0xcd, 0xab, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22,
                                        0x11, 0x02, 0xef, 0xcd, 0xab, 0x89, 0x77, 0x66, 0x55, 0x44, 0x33};
    ara::core::Map<uint32_t, uint64_t> output;
    uint32_t readData               = 0;
    settings.sizeMapLengthField     = 4;
    settings.byteOrder              = ByteOrder::kLittleEndian;
    const uint8_t lengthFieldSize_0 = 0U;

    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()),
                                              settings,
                                              readData,
                                              lengthFieldSize_0));
    EXPECT_EQ(readData, 0);

    const uint8_t lengthFieldSize_4 = 4U;
    EXPECT_FALSE(com::serializer::deserialize(output,
                                              input.data(),
                                              static_cast<uint32_t>(input.size()),
                                              settings,
                                              readData,
                                              lengthFieldSize_4));
    EXPECT_EQ(readData, 0);
}

} // namespace testing
} // namespace serializer
} // namespace com
