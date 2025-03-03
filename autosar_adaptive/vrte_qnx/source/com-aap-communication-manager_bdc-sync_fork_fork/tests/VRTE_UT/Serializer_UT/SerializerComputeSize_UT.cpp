// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

// Unit Under Test
#include "SerializerComputeSize.hpp"

// Other includes
#include <gtest/gtest.h>

namespace com
{
namespace serializer
{
namespace testing
{

/// @defgroup UT_SerializerComputeSize_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SerializerComputeSize_UT
///     :id: TS_SerializerComputeSizeUT
///     :status: accepted
///     :tests: SWS_CM_EXT_10263_1
///     :tags: test_interface
///
///     **Test Scope**
///
///         Test that computeSerializedSize works correctly.
///
///     **Test Design**
///
///         Check the computeSerializedSize function of SerializerComputeSize with various types.
///
///         .. doxygengroup:: SerializerComputeSize_UT_Test_Cases
///             :project: VRTE
/// @endverbatim

enum class TestEnum1 : uint8_t
{
};
enum class TestEnum2 : uint16_t
{
};
enum class TestEnum4 : uint32_t
{
};
enum class TestEnum8 : uint64_t
{
};

class SerializerComputeSize_UT : public ::testing::Test
{
public:
    com::serializer::SerializerSettings settings;
};

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check serialized size of primitive types**
///
/// **Test Steps**
///  1. Call computeSerializedSize with various primitive types.
///
/// **Expected Result**
///  The serialized size is computed according to the primitive type.
///
/// @endverbatim
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_primitive)
{
    EXPECT_EQ(com::serializer::computeSerializedSize(uint8_t{}, settings), 1U);
    EXPECT_EQ(com::serializer::computeSerializedSize(uint16_t{}, settings), 2U);
    EXPECT_EQ(com::serializer::computeSerializedSize(uint32_t{}, settings), 4U);
    EXPECT_EQ(com::serializer::computeSerializedSize(uint64_t{}, settings), 8U);
    EXPECT_EQ(com::serializer::computeSerializedSize(int8_t{}, settings), 1U);
    EXPECT_EQ(com::serializer::computeSerializedSize(int16_t{}, settings), 2U);
    EXPECT_EQ(com::serializer::computeSerializedSize(int32_t{}, settings), 4U);
    EXPECT_EQ(com::serializer::computeSerializedSize(int64_t{}, settings), 8U);
    EXPECT_EQ(com::serializer::computeSerializedSize(float{}, settings), 4U);
    EXPECT_EQ(com::serializer::computeSerializedSize(double{}, settings), 8U);
    EXPECT_EQ(com::serializer::computeSerializedSize(TestEnum1{}, settings), 1U);
    EXPECT_EQ(com::serializer::computeSerializedSize(TestEnum2{}, settings), 2U);
    EXPECT_EQ(com::serializer::computeSerializedSize(TestEnum4{}, settings), 4U);
    EXPECT_EQ(com::serializer::computeSerializedSize(TestEnum8{}, settings), 8U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check serialized size of string type**
///
/// **Test Steps**
///  1. Call computeSerializedSize with various sizeStringLengthField.
///
/// **Expected Result**
///  The serialized size is computed according to sizeStringLengthField if successful. Otherwise, it is 0.
///
/// @endverbatim
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_string)
{
    ara::core::String str;
    settings.sizeStringLengthField = 2;
    EXPECT_EQ(com::serializer::computeSerializedSize(str, settings), 6U);
    settings.sizeStringLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(str, settings), 8U);
    str += "AAAAAA";
    settings.sizeStringLengthField = 2;
    EXPECT_EQ(com::serializer::computeSerializedSize(str, settings), 12U);
    settings.sizeStringLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(str, settings), 14U);
    settings.sizeStringLengthField = std::numeric_limits<uint32_t>::max();
    EXPECT_EQ(com::serializer::computeSerializedSize(str, settings), 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check serialized size of array type**
///
/// **Test Steps**
///  1. Call computeSerializedSize with various sizeArrayLengthField.
///
/// **Expected Result**
///  The serialized size is computed according to sizeArrayLengthField.
///
/// @endverbatim
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_array)
{
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(com::serializer::computeSerializedSize(ara::core::Array<uint32_t, 0>{}, settings), 0U);
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(ara::core::Array<uint32_t, 0>{}, settings), 4U);
    settings.sizeArrayLengthField = 0;
    EXPECT_EQ(com::serializer::computeSerializedSize(ara::core::Array<uint32_t, 10>{}, settings), 40U);
    settings.sizeArrayLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(ara::core::Array<uint32_t, 10>{}, settings), 44U);
    settings.sizeArrayLengthField = std::numeric_limits<uint32_t>::max();
    EXPECT_EQ(com::serializer::computeSerializedSize(ara::core::Array<uint32_t, 10>{}, settings), 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check serialized size of vector type**
///
/// **Test Steps**
///  1. Call computeSerializedSize with various sizeVectorLengthField.
///
/// **Expected Result**
///  The serialized size is computed according to sizeVectorLengthField.
///
/// @endverbatim
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_vector)
{
    ara::core::Vector<uint32_t> v;
    settings.sizeVectorLengthField = 1;
    EXPECT_EQ(com::serializer::computeSerializedSize(v, settings), 1U);
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(v, settings), 4U);
    settings.sizeVectorLengthField = 1;
    v                              = ara::core::Vector<uint32_t>{1, 2, 3, 4, 5};
    EXPECT_EQ(com::serializer::computeSerializedSize(v, settings), 21U);
    settings.sizeVectorLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(v, settings), 24U);
    settings.sizeVectorLengthField = std::numeric_limits<uint32_t>::max();
    EXPECT_EQ(com::serializer::computeSerializedSize(v, settings), 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check serialized size of map type**
///
/// **Test Steps**
///  1. Call computeSerializedSize with various sizeMapLengthField.
///
/// **Expected Result**
///  The serialized size is computed according to sizeMapLengthField.
///
/// @endverbatim
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_map)
{
    ara::core::Map<uint32_t, uint64_t> m;
    settings.sizeMapLengthField = 1;
    EXPECT_EQ(com::serializer::computeSerializedSize(m, settings), 1U);
    settings.sizeMapLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(m, settings), 4U);
    m[1U]                       = 2UL;
    m[3U]                       = 4UL;
    settings.sizeMapLengthField = 1;
    EXPECT_EQ(com::serializer::computeSerializedSize(m, settings), 25U);
    settings.sizeMapLengthField = 4;
    EXPECT_EQ(com::serializer::computeSerializedSize(m, settings), 28U);
    settings.sizeMapLengthField = std::numeric_limits<uint32_t>::max();
    EXPECT_EQ(com::serializer::computeSerializedSize(m, settings), 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on dynamic
///   length field attribute and without a TLV tag.**
///
/// **Test Steps**
///
/// 1. Initialize str with a fixed-size string and settings with dynamic length field size set to true, without TLV tag.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and a the sizeStringLengthField.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the 'sizeStringLengthField'.
///
/// **Expected Result**
/// The 'lengthFieldSize' variable is set to 2 bytes and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithDynamicLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    settings.sizeStringLengthField    = 2U;
    uint32_t lengthFieldSize{0U};
    ara::core::String str{"Hello World!"};

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, false);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + settings.sizeStringLengthField;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, settings.sizeStringLengthField);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on dynamic
///   length field attribute and with a TLV tag.**
///
/// **Test Steps**
///
/// 1. Initialize str with a fixed-size string and settings with dynamic length field size set to true, with TLV tag.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and uses the fixed sizeStringLengthField
///    from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the size of 1 byte.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to sizeStringLengthField and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithDynamicLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::String str{"Hello World!"};

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, true);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + 1U;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 1U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and without a TLV tag.**
///
/// **Test Steps**
///
/// 1. Initialize str with a fixed-size string and settings with dynamic length field size set to false.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and uses the fixed sizeStringLengthField
///    from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the size of 'sizeStringLengthField'.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to sizeStringLengthField and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithFixedLengthFieldSize)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeStringLengthField    = 4U;
    uint32_t lengthFieldSize{0U};
    ara::core::String str{"Hello World!"};

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, false);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + settings.sizeStringLengthField;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, settings.sizeStringLengthField);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag.**
///
/// **Test Steps**
///
/// 1. Initialize str with a fixed-size string and settings with dynamic length field size set to true, with TLV tag.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and uses the fixed sizeStringLengthField
///    from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the size of 1 byte.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to sizeStringLengthField and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithDataSizeFitsWithin1Byte)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::String str{"a"};

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, true);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U
                            + 1U; // BOM + data + null terminator + 1 byte length
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 1U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag.**
///
/// **Test Steps**
///
/// 1. Initialize str with a fixed-size string and settings with dynamic length field size set to true, with TLV tag.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and uses the fixed sizeStringLengthField
///    from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the size of 2 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to sizeStringLengthField and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithDataSizeFitsWithin2Bytes)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::String str(0xFF, 'a'); // 255 characters

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, true);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + 2U;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 2U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag.**
///
/// **Test Steps**
///
/// 1. Initialize str with a fixed-size string and settings with dynamic length field size set to true, with TLV tag.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and uses the fixed sizeStringLengthField
///    from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the size of 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to sizeStringLengthField and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithDataSizeRequires4Bytes)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::String str(0x10000, 'a'); // 65536 characters

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, true);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + 4U;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field configuration when the string is empty.**
///
/// **Test Steps**
///
/// 1. Initialize str with an empty string and settings with dynamic length field size set to false.
/// 2. The computed serialized size includes only the BOM, null terminator, and the fixed sizeStringLengthField from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 'sizeStringLengthField' and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithEmptyData)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeStringLengthField    = 1U;
    uint32_t lengthFieldSize{0U};
    ara::core::String str; // Empty string

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, false);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + settings.sizeStringLengthField;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, settings.sizeStringLengthField);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field configuration when the string is not empty.**
///
/// **Test Steps**
///
/// 1. Initialize str with a non-empty string and settings with dynamic length field size set to false.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and the fixed sizeStringLengthField from settings.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1 byte.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 'sizeStringLengthField' and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithNonEmptyData)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeStringLengthField    = 1U;
    uint32_t lengthFieldSize{0U};
    ara::core::String str{"Hello World!"};

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, false);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U + settings.sizeStringLengthField;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, settings.sizeStringLengthField);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag for a string long enough to fit in 1 byte.**
///
/// **Test Steps**
///
/// 1. Initialize str with a string of 251 characters, which is the boundary for 1 byte.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and a 1-byte dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1 byte.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1 and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithBoundaryConditionFor1Byte)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::String str(0xFB, 'a'); // 251 characters, boundary for 1 byte

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, true);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U
                            + 1U; // BOM + data + null terminator + 1 byte length
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 1U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag for a string long enough to fit in 4 instead of 2 bytes.**
///
/// **Test Steps**
///
/// 1. Initialize str with a string of 65535 characters, which is the boundary for 2 bytes.
/// 2. The computed serialized size includes the str size, BOM, null terminator, and a 4-byte dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 4 and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithBoundaryConditionFor2Bytes)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::String str(0xFFFF, 'a'); // 65535 characters, boundary for 2 bytes

    uint32_t result       = computeSerializedSize(str, settings, lengthFieldSize, true);
    uint32_t expectedSize = 3U + static_cast<uint32_t>(str.size()) + 1U
                            + 4U; // BOM + data + null terminator + 4 byte length
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size for a string
///   that exceeds the maximum allowed size.**
///
/// **Test Steps**
///
/// 1. Initialize str with a string of 65535 characters, which exceeds the maximum boundary condition size.
/// 2. The computed serialized size is 0.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size of 0.
///
/// **Expected Result**
/// The computed serialized size is 0.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_StringWithBoundaryConditionExceedingMaxSize)
{
    settings.isDynamicLengthFieldSize = false;
    // Maximum possible size to just exceed the limit
    settings.sizeStringLengthField = std::numeric_limits<uint32_t>::max();
    uint32_t lengthFieldSize{0U};
    ara::core::String str(0xFFFF, 'a'); // 65535 characters, boundary for 2 bytes

    uint32_t result = computeSerializedSize(str, settings, lengthFieldSize, false);
    EXPECT_EQ(result, 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag for an array.**
///
/// **Test Steps**
///
/// 1. Initialize an array of 10 elements, 256 elements, and 65536 elements, each of type uint32_t.
/// 2. The computed serialized size includes the array size, BOM, null terminator, and a dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1, 2, and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1, 2, and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_ArrayWithDynamicLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::Array<uint32_t, 10> arr_10;

    uint32_t result = computeSerializedSize(arr_10, settings, lengthFieldSize, true);
    EXPECT_EQ(result, 41U);
    EXPECT_EQ(lengthFieldSize, 1U);

    ara::core::Array<uint32_t, 256> arr_256;
    result = computeSerializedSize(arr_256, settings, lengthFieldSize, true);
    EXPECT_EQ(result, 1026U);
    EXPECT_EQ(lengthFieldSize, 2U);

    ara::core::Array<uint32_t, 65536> arr_65536;
    result = computeSerializedSize(arr_65536, settings, lengthFieldSize, true);
    EXPECT_EQ(result, 262148U);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and without a TLV tag for an array.**
///
/// **Test Steps**
///
/// 1. Initialize an array of 10 elements, each of type uint32_t.
/// 2. The computed serialized size includes the array size, BOM, null terminator, and a dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1, 2, and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1, 2, and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_ArrayWithDynamicLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    settings.sizeArrayLengthField     = 2U;
    uint32_t lengthFieldSize{0U};
    ara::core::Array<uint32_t, 10> arr;

    uint32_t result = computeSerializedSize(arr, settings, lengthFieldSize, false);

    EXPECT_EQ(result, 42U);
    EXPECT_EQ(lengthFieldSize, 2U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and with a TLV tag for an array.
///
/// **Test Steps**
///
/// 1. Initialize an array of 10 elements, each of type uint32_t.
/// 2. The computed serialized size includes the array size, BOM, null terminator, and a static length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 4 bytes and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_ArrayWithStaticLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeArrayLengthField     = 4U;
    uint32_t lengthFieldSize{0U};
    ara::core::Array<uint32_t, 10> arr;

    uint32_t result = computeSerializedSize(arr, settings, lengthFieldSize, true);

    EXPECT_EQ(result, 44U);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and without a TLV tag for an array.**
///
/// **Test Steps**
///
/// 1. Initialize an array of 10 elements, each of type uint32_t.
/// 2. The computed serialized size includes the array size, BOM, null terminator, and a static length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 4 bytes and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_ArrayWithStaticLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeArrayLengthField     = 2U;
    uint32_t lengthFieldSize{0U};
    ara::core::Array<uint32_t, 10> arr;

    uint32_t result = computeSerializedSize(arr, settings, lengthFieldSize, false);

    EXPECT_EQ(result, 42U);
    EXPECT_EQ(lengthFieldSize, 2U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size for an array
///   that exceeds the maximum allowed size.**
///
/// **Test Steps**
///
/// 1. Initialize an array of 10 elements, each of type uint32_t.
/// 2. The computed serialized size is 0.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size of 0.
///
/// **Expected Result**
/// The computed serialized size is 0.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_ArrayWithBoundaryConditionExceedingMaxSize)
{
    settings.isDynamicLengthFieldSize = false;
    // Maximum possible size to just exceed the limit
    settings.sizeArrayLengthField = std::numeric_limits<uint32_t>::max();
    uint32_t lengthFieldSize{0U};
    ara::core::Array<uint32_t, 10> arr;

    uint32_t result = computeSerializedSize(arr, settings, lengthFieldSize, false);
    EXPECT_EQ(result, 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag for a vector.
///
/// **Test Steps**
///
/// 1. Initialize a vector with 10 elements, 256 elements, and 65536 elements, each of type uint32_t.
/// 2. The computed serialized size includes the vector size, BOM, null terminator, and a dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1, 2, and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1, 2, and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_VectorWithDynamicLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::Vector<uint32_t> vec_10(10);

    uint32_t result = computeSerializedSize(vec_10, settings, lengthFieldSize, true);
    EXPECT_EQ(result, sizeof(uint32_t) * vec_10.size() + lengthFieldSize);
    EXPECT_EQ(lengthFieldSize, 1U);

    ara::core::Vector<uint32_t> vec_256(256);
    result = computeSerializedSize(vec_256, settings, lengthFieldSize, true);
    EXPECT_EQ(result, sizeof(uint32_t) * vec_256.size() + lengthFieldSize);
    EXPECT_EQ(lengthFieldSize, 2U);

    ara::core::Vector<uint32_t> vec_65536(65536);
    result = computeSerializedSize(vec_65536, settings, lengthFieldSize, true);
    EXPECT_EQ(result, sizeof(uint32_t) * vec_65536.size() + lengthFieldSize);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and without a TLV tag for a vector.**
///
/// **Test Steps**
///
/// 1. Initialize a vector with 10 elements, each of type uint32_t.
/// 2. The computed serialized size includes the vector size, BOM, null terminator, and a dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1, 2, and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1, 2, and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_VectorWithDynamicLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    settings.sizeVectorLengthField    = 2U;
    uint32_t lengthFieldSize{0U};
    ara::core::Vector<uint32_t> vec(10);

    uint32_t result = computeSerializedSize(vec, settings, lengthFieldSize, false);

    EXPECT_EQ(result, sizeof(uint32_t) * vec.size() + lengthFieldSize);
    EXPECT_EQ(lengthFieldSize, 2U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and with a TLV tag for a vector.**
///
/// **Test Steps**
///
/// 1. Initialize a vector with 10 elements, each of type uint32_t.
/// 2. The computed serialized size includes the vector size, BOM, null terminator, and a static length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 4 bytes and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_VectorWithStaticLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeVectorLengthField    = 4U;
    uint32_t lengthFieldSize{0U};
    ara::core::Vector<uint32_t> vec(10);

    uint32_t result = computeSerializedSize(vec, settings, lengthFieldSize, true);

    EXPECT_EQ(result, sizeof(uint32_t) * vec.size() + lengthFieldSize);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and without a TLV tag for a vector.**
///
/// **Test Steps**
///
/// 1. Initialize a vector with 10 elements, each of type uint32_t.
/// 2. The computed serialized size includes the vector size, BOM, null terminator, and a static length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 2 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 2 bytes and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_VectorWithStaticLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeVectorLengthField    = 2U;
    uint32_t lengthFieldSize{0U};
    ara::core::Vector<uint32_t> vec(10);

    uint32_t result = computeSerializedSize(vec, settings, lengthFieldSize, false);

    EXPECT_EQ(result, sizeof(uint32_t) * vec.size() + lengthFieldSize);
    EXPECT_EQ(lengthFieldSize, 2U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size for a vector
///   that exceeds the maximum allowed size.**
///
/// **Test Steps**
///
/// 1. Initialize a vector with 10 elements, each of type uint32_t.
/// 2. The computed serialized size is 0.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size of 0.
///
/// **Expected Result**
/// The computed serialized size is 0.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_VectorWithBoundaryConditionExceedingMaxSize)
{
    settings.isDynamicLengthFieldSize = false;
    // Maximum possible size to just exceed the limit
    settings.sizeVectorLengthField = std::numeric_limits<uint32_t>::max();
    uint32_t lengthFieldSize{0U};
    ara::core::Vector<uint32_t> vec(10);

    uint32_t result = computeSerializedSize(vec, settings, lengthFieldSize, false);
    EXPECT_EQ(result, 0U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and with a TLV tag for a map.**
///
/// **Test Steps**
///
/// 1. Initialize a map with 5 elements, 256 elements, and 65536 elements, where the key and value are of type int.
/// 2. The computed serialized size includes the map size, BOM, null terminator, and a dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1, 2, and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1, 2, and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_MapWithDynamicLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    uint32_t lengthFieldSize{0U};
    ara::core::Map<uint8_t, uint16_t> map_1b;
    map_1b[1] = 100;
    map_1b[2] = 200;
    map_1b[3] = 300;
    map_1b[4] = 400;
    map_1b[5] = 500;

    uint32_t result = computeSerializedSize(map_1b, settings, lengthFieldSize, true);

    uint32_t expectedSize{0U};
    for (const auto& n : map_1b)
    {
        expectedSize += static_cast<uint32_t>(sizeof(n.first) + sizeof(n.second));
    }
    expectedSize += lengthFieldSize;
    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 1U);

    ara::core::Map<int, int> map_2b;
    for (std::size_t i = 0; i < 0x100; ++i)
    {
        map_2b.emplace(i, i);
    }
    result = computeSerializedSize(map_2b, settings, lengthFieldSize, true);
    EXPECT_EQ(lengthFieldSize, 2U);
    EXPECT_EQ(result, map_2b.size() * (sizeof(int) + sizeof(int)) + lengthFieldSize);

    ara::core::Map<int, int> map_4b;
    for (std::size_t i = 0; i < 0x10000; ++i)
    {
        map_4b.emplace(i, i);
    }
    result = computeSerializedSize(map_4b, settings, lengthFieldSize, true);
    EXPECT_EQ(lengthFieldSize, 4U);
    EXPECT_EQ(result, map_4b.size() * (sizeof(int) + sizeof(int)) + lengthFieldSize);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the dynamic
///   length field attribute and without a TLV tag for a map.**
///
/// **Test Steps**
///
/// 1. Initialize a map with 5 elements, where the key is of type uint8_t and the value is of type uint16_t.
/// 2. The computed serialized size includes the map size, BOM, null terminator, and a dynamic length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 1, 2, and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 1, 2, and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_MapWithDynamicLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = true;
    settings.sizeMapLengthField       = 1U;
    uint32_t lengthFieldSize{0U};
    ara::core::Map<uint8_t, uint16_t> map;
    map[1] = 100;
    map[2] = 200;
    map[3] = 300;
    map[4] = 400;
    map[5] = 500;

    uint32_t result = computeSerializedSize(map, settings, lengthFieldSize, false);

    uint32_t expectedSize{0U};
    for (const auto& n : map)
    {
        expectedSize += static_cast<uint32_t>(sizeof(n.first) + sizeof(n.second));
    }
    expectedSize += lengthFieldSize;

    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 1U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and with a TLV tag for a map.**
///
/// **Test Steps**
///
/// 1. Initialize a map with 5 elements, where the key is of type uint8_t and the value is of type uint16_t.
/// 2. The computed serialized size includes the map size, BOM, null terminator, and a static length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 2 and 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 2 and 4 bytes, respectively, and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_MapWithStaticLengthFieldSizeWithTlvTag)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeMapLengthField       = 2U;
    uint32_t lengthFieldSize{0U};
    ara::core::Map<uint8_t, uint16_t> map;
    map[1] = 100;
    map[2] = 200;
    map[3] = 300;
    map[4] = 400;
    map[5] = 500;

    uint32_t result = computeSerializedSize(map, settings, lengthFieldSize, true);

    uint32_t expectedSize{0U};
    for (const auto& n : map)
    {
        expectedSize += static_cast<uint32_t>(sizeof(n.first) + sizeof(n.second));
    }
    expectedSize += lengthFieldSize;

    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 2U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size based on the static
///   length field attribute and without a TLV tag for a map.**
///
/// **Test Steps**
///
/// 1. Initialize a map with 5 elements, where the key is of type uint8_t and the value is of type uint16_t.
/// 2. The computed serialized size includes the map size, BOM, null terminator, and a static length field.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size.
/// 4. Compare the 'lengthFieldSize' returned by the computeSerializedSize() with the expected size of 4 bytes.
///
/// **Expected Result**
/// The lengthFieldSize variable is set to 4 bytes and the computed serialized size matches the expected size.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_MapWithStaticLengthFieldSizeWithoutTlvTag)
{
    settings.isDynamicLengthFieldSize = false;
    settings.sizeMapLengthField       = 4U;
    uint32_t lengthFieldSize{0U};
    ara::core::Map<uint8_t, uint16_t> map;
    map[1] = 100;
    map[2] = 200;
    map[3] = 300;
    map[4] = 400;
    map[5] = 500;

    uint32_t result = computeSerializedSize(map, settings, lengthFieldSize, false);

    uint32_t expectedSize{0U};
    for (const auto& n : map)
    {
        expectedSize += static_cast<uint32_t>(sizeof(n.first) + sizeof(n.second));
    }
    expectedSize += lengthFieldSize;

    EXPECT_EQ(result, expectedSize);
    EXPECT_EQ(lengthFieldSize, 4U);
}

/// @addtogroup SerializerComputeSize_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify that the computeSerializedSize function calculates the correct serialized size for a map
///   that exceeds the maximum allowed size.**
///
/// **Test Steps**
///
/// 1. Initialize a map with 5 elements, where the key is of type uint8_t and the value is of type uint16_t.
/// 2. The computed serialized size is 0.
/// 3. Compare the serialized size returned by the computeSerializedSize() with the expected size of 0.
///
/// **Expected Result**
/// The computed serialized size is 0.
///
/// @endverbatim
/// @}
TEST_F(SerializerComputeSize_UT, SerializerComputeSize_MapWithBoundaryConditionExceedingMaxSize)
{
    settings.isDynamicLengthFieldSize = false;
    // Maximum possible size to just exceed the limit
    settings.sizeMapLengthField = std::numeric_limits<uint32_t>::max();
    uint32_t lengthFieldSize{0U};
    ara::core::Map<uint8_t, uint16_t> map;
    map[1] = 100;
    map[2] = 200;
    map[3] = 300;
    map[4] = 400;
    map[5] = 500;

    uint32_t result = computeSerializedSize(map, settings, lengthFieldSize, false);
    EXPECT_EQ(result, 0U);
}

} // namespace testing
} // namespace serializer
} // namespace com
