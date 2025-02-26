//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      Serialization_UT.cpp
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    baetz
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"

#include "utils/SerializeAdapter.hpp"
#include "mocks/Mock_ISerialize.hpp"
#include <stdint.h>
#include <iostream>
#include <string.h>
#include "utils/SerializableExternalString.hpp"
#include "TestMacros.hpp"

namespace exm
{

namespace testing
{
/// @brief   Fixture for unit testing of Serialization functionality

/// @page Serialization_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Serialization_UT
///      :id: TS_UT_Serialization
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify additional functionalities of Serialization.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Serialization classes.
///
///      **Test cases**
///
///      .. doxygenpage:: Serialization_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Serialization_UT
class Serialization_UT : public ::testing::Test
{
public:
    Mock_ISerialize serialMock;
};

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: nullptr checks**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, NullptrChecks)
{
    uint8_t buffer[32] = { 0 };
    int32_t test = -1;
    uint32_t offset = 0;
    StdReturnType result
        = utils::SerializeAdapter::Serialize(test, nullptr, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);

    result = utils::SerializeAdapter::Serialize(test, buffer, nullptr, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);

    int32_t test1_read = 0;
    uint32_t readOffset = 0;
    result
        = utils::SerializeAdapter::DeSerialize(&test1_read, nullptr, &readOffset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);

    result = utils::SerializeAdapter::DeSerialize(&test1_read, buffer, nullptr, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);

    const char* testString = "This is a test.";
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    // Serialize to buffer.
    result = serBuffer.Serialize(nullptr, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
    result = serBuffer.Serialize(buffer, nullptr, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);

    // Deserialize from buffer.
    utils::SerializableExternalString<uint16_t> deSerBuffer;
    result = deSerBuffer.DeSerialize(nullptr, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
    result = deSerBuffer.DeSerialize(buffer, nullptr, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serialization of basic integer types**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, IntegerTypes)
{
    uint8_t buffer[32] = { 0 };
    int32_t test1 = -1;
    uint16_t test2 = 0xAABB;
    uint64_t test3 = 0x0102030405060708;
    const char test4 = '1';

    uint32_t offset = 0;

    StdReturnType result
        = utils::SerializeAdapter::Serialize(test1, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::Serialize(test2, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::Serialize(test3, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::Serialize(test4, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);

    int32_t test1_read = 0;
    uint16_t test2_read = 0;
    uint64_t test3_read = 0;
    char test4_read = 0;
    uint32_t readOffset = 0;
    result = utils::SerializeAdapter::DeSerialize(&test1_read, buffer, &readOffset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::DeSerialize(&test2_read, buffer, &readOffset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::DeSerialize(&test3_read, buffer, &readOffset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::DeSerialize(&test4_read, buffer, &readOffset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(test1, test1_read);
    ASSERT_EQ(test2, test2_read);
    ASSERT_EQ(test3, test3_read);
    ASSERT_EQ(test4, test4_read);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Buffer for integer types is too small**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, IntegerTypesBufferTooSmall)
{
    uint8_t buffer[2] = { 0 };
    int32_t test1 = -1;

    uint32_t offset = 0;

    StdReturnType result
        = utils::SerializeAdapter::Serialize(test1, buffer, &offset, sizeof(buffer));
    ASSERT_NE(result, StdReturnType::OK);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serialization of a class inheriting from ISerialize**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, ISerializeType)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;
    using ::testing::Return;
    ON_CALL(serialMock, Serialize(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(Return(StdReturnType::OK));
    ON_CALL(serialMock, DeSerialize(::testing::_, ::testing::_, ::testing::_))
        .WillByDefault(Return(StdReturnType::OK));
    ON_CALL(serialMock, GetSerializedSize()).WillByDefault(Return(10));
    EXPECT_CALL(serialMock, Serialize(::testing::_, ::testing::_, ::testing::_)).Times(1);
    EXPECT_CALL(serialMock, DeSerialize(::testing::_, ::testing::_, ::testing::_)).Times(1);
    EXPECT_CALL(serialMock, GetSerializedSize()).Times(1);

    StdReturnType result
        = utils::SerializeAdapter::Serialize(serialMock, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    uint32_t size = utils::SerializeAdapter::GetSerializedSize(serialMock);
    ASSERT_EQ(size, 10u);
    result = utils::SerializeAdapter::DeSerialize(&serialMock, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);

    using ::testing::Mock;
    Mock::VerifyAndClear(&serialMock);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing functionality of SerializableExternalString**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, ExternalString)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;
    // Component under test
    const char* testString = "This is a test.";
    uint16_t expectedLength = strlen(testString) + sizeof(int16_t) + 1;
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    // Serialize to buffer.
    StdReturnType result = serBuffer.Serialize(buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(offset, expectedLength);

    // Deserialize from buffer.
    offset = 0;
    utils::SerializableExternalString<uint16_t> deSerBuffer;

    result = deSerBuffer.DeSerialize(buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(offset, expectedLength);

    ASSERT_EQ(deSerBuffer.getLength(), static_cast<int16_t>(strlen(testString)));

    int compResult = strncmp(deSerBuffer.getString(), testString, strlen(testString));
    ASSERT_EQ(compResult, 0);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing whether SerializableExternalString properly rejects incoming messages that aren't properly null terminated**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, NotNulTerminatedExternalString)
{
    char testString[6] = "Hello";
    uint16_t expectedLength = strlen(testString) + sizeof(int16_t) + 1;
    uint8_t buffer[expectedLength] = { 0 };
    uint32_t offset = 0;

    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    // Maliciously replace the null terminator in the input string by some other
    // character.
    testString[5] = '!';

    // Serialize to buffer.
    StdReturnType result = serBuffer.Serialize(buffer, &offset, sizeof(buffer));

    // The serializer should auto sanitize the input and place a null terminator
    // in the buffer regardless.
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(offset, expectedLength);
    ASSERT_EQ(buffer[offset - 1], '\0');

    // Maliciously replace the null terminator in the buffer by some other
    // character.
    buffer[offset - 1] = '!';

    // Deserialize from buffer.
    offset = 0;
    utils::SerializableExternalString<uint16_t> deSerBuffer;

    result = deSerBuffer.DeSerialize(buffer, &offset, sizeof(buffer));
    // We shouldn't be able to deserialize the buffer with the string that isn't
    // null terminated.
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Buffer Too Small When Serializing**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, BufferTooSmallWhenSerializing)
{
    char testString[6] = "Hello";
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    uint8_t buffer[2] = { 1, 2 };
    uint32_t offset = 0;

    EXPECT_NE(StdReturnType::OK, serBuffer.Serialize(buffer, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serializing Empty String is successful**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, SerializingEmptyStringIsSuccessful)
{
    utils::SerializableExternalString<uint16_t> serBuffer("", strlen(""));

    uint8_t buffer[4] = { 0 };
    uint32_t offset = 0;

    EXPECT_EQ(StdReturnType::OK, serBuffer.Serialize(buffer, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serializing nullptr string fails**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, SerializingNullptrStringFails)
{
    utils::SerializableExternalString<uint16_t> serBuffer(nullptr, strlen("Hello"));

    uint8_t buffer[20] = { 0 };
    uint32_t offset = 0;

    EXPECT_NE(StdReturnType::OK, serBuffer.Serialize(buffer, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serializing nullptr string with zero length fails as well**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, SerializingNullptrStringWithZeroLengthFails)
{
    utils::SerializableExternalString<uint16_t> serBuffer(nullptr, 0);

    uint8_t buffer[20] = { 0 };
    uint32_t offset = 0;

    EXPECT_NE(StdReturnType::OK, serBuffer.Serialize(buffer, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cutting Buffer When Deserializing**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, CuttingBufferWhenDeserializing)
{
    char testString[6] = "Hello";
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    uint8_t buffer[20] = { 0 };
    uint32_t offset = 0;

    EXPECT_EQ(StdReturnType::OK, serBuffer.Serialize(buffer, &offset, sizeof(buffer)));

    offset = 0;
    EXPECT_NE(StdReturnType::OK, serBuffer.DeSerialize(buffer, &offset, 1));

    offset = 0;
    EXPECT_NE(StdReturnType::OK, serBuffer.DeSerialize(buffer, &offset, 6));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serialized Size**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, SerializedSize)
{
    char testString[6] = "Hello";
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));
    EXPECT_EQ(8u, serBuffer.GetSerializedSize());

}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing serialization of enum types**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, EnumTypes)
{
    enum MyFirstTestEnum
    {
        FOO = 0xAA,
        BAR
    };
    enum class MyOtherTestEnum : int32_t
    {
        FOO = 0x01020304,
        BAR
    };
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;

    // Check sizes
    uint32_t enumSize = utils::SerializeAdapter::GetSerializedSize(MyFirstTestEnum::FOO);
    ASSERT_EQ(enumSize, sizeof(MyFirstTestEnum));
    enumSize = utils::SerializeAdapter::GetSerializedSize(MyOtherTestEnum::FOO);
    ASSERT_EQ(enumSize, sizeof(MyOtherTestEnum));
    StdReturnType result
        = utils::SerializeAdapter::Serialize(MyFirstTestEnum::FOO, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);

    result
        = utils::SerializeAdapter::Serialize(MyOtherTestEnum::FOO, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);

    MyFirstTestEnum read1 = MyFirstTestEnum::BAR;
    MyOtherTestEnum read2 = MyOtherTestEnum::BAR;
    offset = 0;
    result = utils::SerializeAdapter::DeSerialize(&read1, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    result = utils::SerializeAdapter::DeSerialize(&read2, buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);

    ASSERT_EQ(read1, MyFirstTestEnum::FOO);
    ASSERT_EQ(read2, MyOtherTestEnum::FOO);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Booleans should successfully serialize and deserialize**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, Booleans)
{
    uint8_t buffer[2] = { 0 };
    uint32_t offset = 0;

    EXPECT_EQ(
        StdReturnType::OK,
        utils::SerializeAdapter::Serialize(true, buffer, &offset, sizeof(buffer)));

    EXPECT_EQ(
        StdReturnType::OK,
        utils::SerializeAdapter::Serialize(false, buffer, &offset, sizeof(buffer)));

    EXPECT_NE(
        StdReturnType::OK,
        utils::SerializeAdapter::Serialize(false, buffer, &offset, sizeof(buffer)));

    offset = false;
    bool value = false;

    EXPECT_EQ(
        StdReturnType::OK,
        utils::SerializeAdapter::DeSerialize(&value, buffer, &offset, sizeof(buffer)));
    EXPECT_EQ(value, true);

    EXPECT_EQ(
        StdReturnType::OK,
        utils::SerializeAdapter::DeSerialize(&value, buffer, &offset, sizeof(buffer)));
    EXPECT_EQ(value, false);

    EXPECT_NE(
        StdReturnType::OK,
        utils::SerializeAdapter::DeSerialize(&value, buffer, &offset, sizeof(buffer)));

    offset = 0;
    buffer[0] = 2;

    EXPECT_NE(
        StdReturnType::OK,
        utils::SerializeAdapter::DeSerialize(&value, buffer, &offset, sizeof(buffer)));

    EXPECT_EQ(1u, utils::SerializeAdapter::GetSerializedSize(true));
    EXPECT_EQ(1u, utils::SerializeAdapter::GetSerializedSize(false));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Serializing And Deserializing An Empty String Works**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, SerializingAndDeserializingAnEmptyStringWorks)
{
    uint8_t buffer[32];
    uint32_t offset = 0;

    // An empty string would be represented with length 0 and null termination.
    // So that's a lot of zero bytes. So for the test not to accidentally pass,
    // we fill the buffer with bytes other than 0. However we place a final null
    // terminator at the end, so it doesn't overflow when the test does actually
    // fail.
    memset(buffer, 0xFF, sizeof(buffer));
    buffer[31] = '\0'; // Catch an overflow.

    // Component under test
    const char* testString = "";
    uint16_t expectedLength = strlen(testString) + sizeof(int16_t) + 1;
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    // Serialize to buffer.
    StdReturnType result = serBuffer.Serialize(buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(offset, expectedLength);

    // Deserialize from buffer.
    offset = 0;
    utils::SerializableExternalString<uint16_t> deSerBuffer;

    result = deSerBuffer.DeSerialize(buffer, &offset, sizeof(buffer));
    ASSERT_EQ(result, StdReturnType::OK);
    ASSERT_EQ(offset, expectedLength);

    ASSERT_EQ(deSerBuffer.getLength(), static_cast<int16_t>(strlen(testString)));

    EXPECT_STREQ(deSerBuffer.getString(), testString);
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Serializing A String If It Can Only Fit The Length Not The String Data**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsSerializingAStringIfItCanOnlyFitTheLengthNotTheStringData)
{
    uint8_t buffer[8] = { 0 };
    uint32_t offset = 0;

    // Component under test
    const char* testString = "Hello World";
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    // Serialize to buffer.
    EXPECT_ERR(serBuffer.Serialize(buffer, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails Serializing A String If It Can't Even Fit The Length**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsSerializingAStringIfItCantEvenFitTheLength)
{
    uint8_t buffer[1] = { 0 };
    uint32_t offset = 0;

    // Component under test
    const char* testString = "Hello World";
    utils::SerializableExternalString<uint16_t> serBuffer(testString, strlen(testString));

    // Serialize to buffer.
    EXPECT_ERR(serBuffer.Serialize(buffer, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails serializing integers when buffer or offset is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsSerializingIntegersWhenBufferOrOffsetIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;

    EXPECT_ERR(utils::SerializeAdapter::Serialize(42, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::Serialize(42, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails deserializing integers when buffer, offset or value is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsDeserializingIntegersWhenBufferOffsetOrValueIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;
    uint32_t value = 0;

    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(
        static_cast<uint32_t*>(nullptr), buffer, &offset, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&value, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&value, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails serializing booleans when buffer or offset is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsSerializingBooleansWhenBufferOrOffsetIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;

    EXPECT_ERR(utils::SerializeAdapter::Serialize(true, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::Serialize(true, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails deserializing booleans when buffer, offset or value is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsDeserializingBooleansWhenBufferOffsetOrValueIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;
    bool value = true;

    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(
        static_cast<bool*>(nullptr), buffer, &offset, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&value, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&value, nullptr, &offset, sizeof(buffer)));
}

enum class Foo : uint8_t
{
    A = 1,
    B = 2,
};

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails serializing enums when buffer or offset is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsSerializingEnumsWhenBufferOrOffsetIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;

    EXPECT_ERR(utils::SerializeAdapter::Serialize(Foo::B, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::Serialize(Foo::B, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails deserializing enums when buffer, offset or value is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsDeserializingEnumsWhenBufferOffsetOrValueIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;
    Foo value = Foo::B;

    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(
        static_cast<Foo*>(nullptr), buffer, &offset, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&value, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&value, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails serializing ISerialize implementations when buffer or offset is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsSerializingISerializeImplementationsWhenBufferOrOffsetIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;

    EXPECT_ERR(utils::SerializeAdapter::Serialize(serialMock, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::Serialize(serialMock, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fails deserializing ISerialize implementations when buffer, offset or value is nullptr**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, FailsDeserializingISerializeImplementationsWhenBufferOffsetOrValueIsNullptr)
{
    uint8_t buffer[32] = { 0 };
    uint32_t offset = 0;

    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(
        static_cast<utils::ISerialize*>(nullptr), buffer, &offset, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&serialMock, buffer, nullptr, sizeof(buffer)));
    EXPECT_ERR(utils::SerializeAdapter::DeSerialize(&serialMock, nullptr, &offset, sizeof(buffer)));
}

/// @page Serialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Added to check the correct behavior of the copy constructor in case of self-assignment**
///
/// @endverbatim
/// @}
TEST_F(Serialization_UT, SerializbleExtStrCopyAssignemtChk)
{
    const char* testString = "Dummy String";
    uint16_t len= strlen(testString);
    utils::SerializableExternalString<uint16_t> serialData(testString, len);

    serialData = serialData;

    ASSERT_EQ(serialData.getString(), testString);
    ASSERT_EQ(serialData.getLength(), len);
}

} // namespace testing

} // namespace exm
