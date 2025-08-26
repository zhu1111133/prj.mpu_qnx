//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// Unit Under Test
#include "SerializerUtils.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace serializer
{
namespace testing
{
///
/// @defgroup UT_ByteOrder_tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ByteOrder_UT
///     :id: TS_ByteOrderUT
///     :status: accepted
///     :tests: SWS_CM_10172, SWS_CM_10036, SWS_CM_10269, SWS_CM_10270, SWS_CM_10274, SWS_CM_10276,
///             SWS_CM_10280, SWS_CM_10281, SWS_CM_10283, SWS_CM_10284, PRS_SOMEIP_00369
///
///         **Test Design**
///             Test that the process of byte order is working correctly.
///
///         .. doxygengroup:: ByteOrder_UT_Test_Cases
///             :project: VRTE
/// @endverbatim

/// @addtogroup ByteOrder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Swap 2byte data.
///
/// **Test Steps**
///
///  1. Call swap16 function
///
/// **Expected Result:**
///
///  1. Return the value after converting byte order
///
/// @endverbatim
TEST(ByteOrder_UT, ByteOrder_Swap16_OK)
{
    uint16_t input_data = 0x0123;
    uint16_t expect_data = 0x2301;
    EXPECT_EQ(com::serializer::swap16(input_data), expect_data);
}

/// @addtogroup ByteOrder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Swap 4byte data
///
/// **Test Steps**
///
///  1. Call swap32 function
///
/// **Expected Result:**
///
///  1. Return the value after converting byte order
///
/// @endverbatim
TEST(ByteOrder_UT, ByteOrder_Swap32_OK)
{
    uint32_t input_data = 0x01234567;
    uint32_t expect_data = 0x67452301;
    EXPECT_EQ(com::serializer::swap32(input_data), expect_data);
}

/// @addtogroup ByteOrder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Swap 8byte data
///
/// **Test Steps**
///
///  1. Call swap64 function
///
/// **Expected Result:**
///
///  1. Return the value after converting byte order
///
/// @endverbatim
TEST(ByteOrder_UT, ByteOrder_Swap64_OK)
{
    uint64_t input_data = 0x0123456789ABCDEF;
    uint64_t expect_data = 0xEFCDAB8967452301;
    EXPECT_EQ(com::serializer::swap64(input_data), expect_data);
}

/// @addtogroup ByteOrder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Judge that byte order do not convert for Opaque
///
/// **Test Steps**
///
///  1. Call judgeByteOrder function with Opaque parameter
///
/// **Expected Result:**
///
///  1. Return false indicating no conversion
///
/// @endverbatim
TEST(ByteOrder_UT, ByteOrder_JudgeByteOrder_Opaque_OK)
{
    EXPECT_EQ(com::serializer::judgeByteOrder(2), false);
}

/// @addtogroup ByteOrder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Judge that byte order do not convert for Little Endian
///
/// **Test Steps**
///
///  1. Call judgeByteOrder function with Little Endian parameter
///
/// **Expected Result:**
///
///  1. Return false indicating no conversion
///
/// @endverbatim
TEST(ByteOrder_UT, ByteOrder_JudgeByteOrder_NoConversion_OK)
{
    EXPECT_EQ(com::serializer::judgeByteOrder(1), false);
}

/// @addtogroup ByteOrder_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///  Judge that byte order do not convert for Big Endian
///
/// **Test Steps**
///
///  1. Call judgeByteOrder function with Big Endian parameter
///
/// **Expected Result:**
///
///  1. Return false indicating no conversion
///
/// @endverbatim
TEST(ByteOrder_UT, ByteOrder_JudgeByteOrder_Conversion_OK)
{
    EXPECT_EQ(com::serializer::judgeByteOrder(0), true);
}

} // namespace testing
} // namespace serializer
} // namespace com
