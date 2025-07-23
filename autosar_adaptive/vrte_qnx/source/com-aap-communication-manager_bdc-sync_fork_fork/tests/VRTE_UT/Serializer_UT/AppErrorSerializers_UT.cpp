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
#include "AppErrorSerializers.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace serializer
{
namespace testing
{
/// @defgroup UT_AppErrorSerializers_Tests App Error Serializers tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: AppErrorSerializers_UT
///     :id: TS_AppErrorSerializersUT
///     :status: accepted
///     :tests: SWS_CM_EXT_10428_1, SWS_CM_EXT_10430
///
///     :tags: test_req_based
///
///     **Test Scope**
///
///          Test that serialization/deserialization of app errors is correct.
///
///     **Test Design**
///
///         Call appErrorSerialize and appErrorDeserialize, and check that the output is correct.
///
///         .. doxygengroup:: AppErrorSerializers_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class AppErrorSerializers_UT : public ::testing::Test
{
public:
};

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize app error with insufficient buffer and nullptr**
///
/// **Test Steps**
///  1. Call appErrorSerialize.
///
/// **Expected Result**
///  1. False is returned
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorSerialize_InsufficientBuffer)
{
    com::serializer::AppError appError{0x1234567890ABCDEF, 0x34569876};
    uint8_t smallBuffer[18];
    EXPECT_FALSE(com::serializer::appErrorSerialize(appError, smallBuffer, 18));
    EXPECT_FALSE(com::serializer::appErrorSerialize(appError, nullptr, 18));
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialize app error**
///
/// **Test Steps**
///  1. Call appErrorSerialize.
///
/// **Expected Result**
///  1. True is returned.
///  2. The output buffer is as expectedData.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorSerialize_Ok)
{
    com::serializer::AppError appError{0x1234567890ABCDEF, 0x34569876};
    ara::core::Vector<uint8_t> outData(19);
    ara::core::Vector<uint8_t> expectedData = {
        0x00,
        0x00,
        0x00,
        0x0E, // Union length field
        0x01, // Union selector
        0x00,
        0x0C, // Struct length field
        0x12,
        0x34,
        0x56,
        0x78,
        0x90,
        0xAB,
        0xCD,
        0xEF, // domain value
        0x34,
        0x56,
        0x98,
        0x76 // code value
    };
    EXPECT_TRUE(com::serializer::appErrorSerialize(appError, outData.data(), static_cast<uint32_t>(outData.size())));
    EXPECT_EQ(outData, expectedData);
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize Ok**
///
/// **Test Steps**
///  1. Call appErrorDeserialize.
///
/// **Expected Result**
///  1. True is returned.
///  2. Domain value is correct.
///  3. Code value is correct.
///  4. Read bytes is correct.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorDeserialize_Ok)
{
    uint32_t readBytes{};
    com::serializer::AppError appError{};
    ara::core::Vector<uint8_t> inData = {
        0x00,
        0x00,
        0x00,
        0x0E, // Union length field
        0x01, // Union selector
        0x00,
        0x0C, // Struct length field
        0x12,
        0x34,
        0x56,
        0x78,
        0x90,
        0xAB,
        0xCD,
        0xEF, // domain value
        0x34,
        0x56,
        0x98,
        0x76 // code value
    };

    EXPECT_TRUE(
        com::serializer::appErrorDeserialize(appError, inData.data(), static_cast<uint32_t>(inData.size()), readBytes));
    EXPECT_EQ(appError.domain, 0x1234567890ABCDEF);
    EXPECT_EQ(appError.code, 0x34569876);
    EXPECT_EQ(readBytes, 19);
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize but input buffer is nullptr**
///
/// **Test Steps**
///  1. Call appErrorDeserialize.
///
/// **Expected Result**
///  1. False is returned.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorDeserialize_Nullptr)
{
    uint32_t readBytes{};
    com::serializer::AppError appError{};
    EXPECT_FALSE(com::serializer::appErrorDeserialize(appError,
                                                      nullptr,
                                                      static_cast<uint32_t>(1),
                                                      readBytes));
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize but input buffer is to small**
///
/// **Test Steps**
///  1. Call appErrorDeserialize.
///
/// **Expected Result**
///  1. False is returned.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorDeserialize_InsufficientBuffer)
{
    uint32_t readBytes{};
    com::serializer::AppError appError{};
    ara::core::Vector<uint8_t> inData = {
        0x00,
        0x00,
        0x00,
        0x0E, // Union length field
        0x01, // Union selector
        0x00,
        0x0C, // Struct length field
        0x12,
        0x34,
        0x56,
        0x78,
        0x90,
        0xAB,
        0xCD,
        0xEF, // domain value
        0x34,
        0x56,
        0x98,
        0x76 // code value
    };

    EXPECT_FALSE(com::serializer::appErrorDeserialize(appError,
                                                      inData.data(),
                                                      static_cast<uint32_t>(1),
                                                      readBytes));
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize but union length field value is wrong**
///
/// **Test Steps**
///  1. Call appErrorDeserialize.
///
/// **Expected Result**
///  1. False is returned.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorDeserialize_WrongUnionLength)
{
    uint32_t readBytes{};
    com::serializer::AppError appError{};
    ara::core::Vector<uint8_t> inData = {
        0x00,
        0x00,
        0x00,
        0x0F, // Union length field - wrong
        0x01, // Union selector
        0x00,
        0x0C, // Struct length field
        0x12,
        0x34,
        0x56,
        0x78,
        0x90,
        0xAB,
        0xCD,
        0xEF, // domain value
        0x34,
        0x56,
        0x98,
        0x76 // code value
    };

    EXPECT_FALSE(
        com::serializer::appErrorDeserialize(appError, inData.data(), static_cast<uint32_t>(inData.size()), readBytes));
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize but union type selector is wrong**
///
/// **Test Steps**
///  1. Call appErrorDeserialize.
///
/// **Expected Result**
///  1. False is returned.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorDeserialize_WrongUnionTypeSelector)
{
    uint32_t readBytes{};
    com::serializer::AppError appError{};
    ara::core::Vector<uint8_t> inData = {
        0x00,
        0x00,
        0x00,
        0x0E, // Union length field
        0x02, // Union selector - wrong
        0x00,
        0x0C, // Struct length field
        0x12,
        0x34,
        0x56,
        0x78,
        0x90,
        0xAB,
        0xCD,
        0xEF, // domain value
        0x34,
        0x56,
        0x98,
        0x76 // code value
    };

    EXPECT_FALSE(
        com::serializer::appErrorDeserialize(appError, inData.data(), static_cast<uint32_t>(inData.size()), readBytes));
}

/// @addtogroup AppErrorSerializers_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Deserialize but struct length field is wrong**
///
/// **Test Steps**
///  1. Call appErrorDeserialize.
///
/// **Expected Result**
///  1. False is returned.
///
/// @endverbatim
TEST_F(AppErrorSerializers_UT, AppErrorDeserialize_WrongStructLength)
{
    uint32_t readBytes{};
    com::serializer::AppError appError{};
    ara::core::Vector<uint8_t> inData = {
        0x00,
        0x00,
        0x00,
        0x0E, // Union length field
        0x01, // Union selector
        0x00,
        0x0B, // Struct length field - wrong
        0x12,
        0x34,
        0x56,
        0x78,
        0x90,
        0xAB,
        0xCD,
        0xEF, // domain value
        0x34,
        0x56,
        0x98,
        0x76 // code value
    };

    EXPECT_FALSE(
        com::serializer::appErrorDeserialize(appError, inData.data(), static_cast<uint32_t>(inData.size()), readBytes));
}

} // namespace testing
} // namespace serializer
} // namespace com
