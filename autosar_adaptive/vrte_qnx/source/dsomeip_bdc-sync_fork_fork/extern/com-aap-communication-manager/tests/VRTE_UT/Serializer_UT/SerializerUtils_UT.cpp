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
#include "SerializerUtils.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace serializer
{
namespace testing
{
enum class TwoBytesEnum : uint16_t
{
    kValueOne,
    kValueTwo
};

enum class FourBytesEnum : uint32_t
{
    kValueOne,
    kValueTwo
};

enum class EightBytesEnum : uint64_t
{
    kValueOne,
    kValueTwo
};

/// @defgroup UT_SerializerUtils_Tests Byte Order tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SerializerUtils_UT
///     :id: TS_SerializerUtilsUT
///     :status: accepted
///     :tests: SWS_CM_EXT_10036_1, SWS_CM_EXT_10172_1, SWS_CM_EXT_10269, SWS_CM_EXT_10276, SWS_CM_EXT_10283_1, PRS_SOMEIP_00369,
///             PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00204__COM, PRS_SOMEIP_00205__COM,
///             PRS_SOMEIP_00206__COM, PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM, PRS_SOMEIP_00217__COM
///     :tags: test_req_based
///
///     **Test Scope**
///
///          Test that the process of byte order is working correctly.
///
///     **Test Design**
///
///         Check various functions of the SerializerUtils header.
///
///         .. doxygengroup:: SerializerUtils_UT_Test_Cases
///             :project: VRTE
/// @endverbatim

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///  Swap 1 byte data.
///
/// **Test Steps**
///  1. Call swap function.
///
/// **Expected Result**
///  The swap function has no effect on 1 byte data, therefore swapped 1 byte
///  data is equal to non-swapped 1 byte data.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_Swap1Bytes_OK)
{
    uint8_t input_data = 0x012;
    EXPECT_EQ(com::serializer::swap(input_data), input_data);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Swap 2 byte data**
///
/// **Test Steps**
///  1. Call swap function.
///
/// **Expected Result**
///  Single swapping swaps the byte order accordingly
///  and double swapping returns the original value.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_Swap2Bytes_OK)
{
    uint16_t input_data  = 0x0123;
    uint16_t expect_data = 0x2301;
    EXPECT_EQ(com::serializer::swap(input_data), expect_data);
    int16_t signedData        = -1234;
    int16_t swappedSignedData = swap(signedData);
    // Swap again and expect original value
    EXPECT_EQ(com::serializer::swap(swappedSignedData), signedData);

    TwoBytesEnum enumData    = TwoBytesEnum::kValueTwo;
    TwoBytesEnum swappedEnum = swap(enumData);
    // Swap again and expect original value
    EXPECT_EQ(com::serializer::swap(swappedEnum), enumData);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Swap 4 byte data**
///
/// **Test Steps**
///  1. Call swap function.
///
/// **Expected Result**
///  Single swapping swaps the byte order accordingly
///  and double swapping returns the original value.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_Swap4Bytes_OK)
{
    uint32_t input_data  = 0x01234567;
    uint32_t expect_data = 0x67452301;
    EXPECT_EQ(com::serializer::swap(input_data), expect_data);

    int32_t signedData        = -1122445566;
    int32_t swappedSignedData = swap(signedData);
    // Swap again and expect original value
    EXPECT_EQ(com::serializer::swap(swappedSignedData), signedData);

    FourBytesEnum enumData    = FourBytesEnum::kValueTwo;
    FourBytesEnum swappedEnum = swap(enumData);
    // Swap again and expect original value
    EXPECT_EQ(com::serializer::swap(swappedEnum), enumData);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Swap 8 byte data**
///
/// **Test Steps**
///  1. Call swap function.
///
/// **Expected Result**
///  Single swapping swaps the byte order accordingly
///  and double swapping returns the original value.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_Swap8Bytes_OK)
{
    uint64_t input_data  = 0x0123456789ABCDEF;
    uint64_t expect_data = 0xEFCDAB8967452301;
    EXPECT_EQ(com::serializer::swap(input_data), expect_data);

    int64_t signedData        = -112244556632465;
    int64_t swappedSignedData = swap(signedData);
    // Swap again and expect original value
    EXPECT_EQ(com::serializer::swap(swappedSignedData), signedData);

    EightBytesEnum enumData    = EightBytesEnum::kValueTwo;
    EightBytesEnum swappedEnum = swap(enumData);
    // Swap again and expect original value
    EXPECT_EQ(com::serializer::swap(swappedEnum), enumData);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check checkIfValueMustSwap with opaque byte order**
///
/// **Test Steps**
///  1. Call checkIfValueMustSwap function with Opaque parameter.
///
/// **Expected Result**
///  Return false indicating no conversion.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_checkIfValueMustSwap_Opaque)
{
    EXPECT_EQ(com::serializer::checkIfValueMustSwap(com::serializer::ByteOrder::kOpaque), false);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check checkIfValueMustSwap with little endian byte order**
///
/// **Test Steps**
///  1. Call checkIfValueMustSwap function with Little Endian parameter.
///
/// **Expected Result**
///  Return false indicating no conversion.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_checkIfValueMustSwap_LittleEndian)
{
    EXPECT_EQ(com::serializer::checkIfValueMustSwap(com::serializer::ByteOrder::kLittleEndian), false);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check checkIfValueMustSwap with big endian byte order**
///
/// **Test Steps**
///  1. Call checkIfValueMustSwap function with Big Endian parameter.
///
/// **Expected Result**
///  checkIfValueMustSwap returns true.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_checkIfValueMustSwap_BigEndian)
{
    EXPECT_EQ(com::serializer::checkIfValueMustSwap(com::serializer::ByteOrder::kBigEndian), true);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check writeLengthField with larger length value**
///
/// **Test Steps**
///  Call writeLengthField.
///
/// **Expected Result**
///  writeLengthField returns FALSE.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_writeLengthField_lengthValueToLarge)
{
    uint8_t buffer[128]{0};
    uint8_t* bufferPtr = &buffer[0];
    EXPECT_FALSE(writeLengthField(1U, 256, &bufferPtr, ByteOrder::kOpaque));
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check writeLengthField with null buffer pointer**
///
/// **Test Steps**
///  Call writeLengthField.
///
/// **Expected Result**
///  writeLengthField returns FALSE.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_writeLengthField_Nullptr)
{
    uint8_t* bufferPtr = nullptr;
    EXPECT_FALSE(writeLengthField(1U, 256, &bufferPtr, ByteOrder::kOpaque));
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check writeLengthField with length field of 1 byte**
///
/// **Test Steps**
///  1. Call writeLengthField.
///
/// **Expected Result**
///   writeLengthField returns TRUE and writes the length value correctly in the buffer.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_writeLengthField_1Byte)
{
    uint8_t buffer[128]{0};
    uint8_t* bufferPtr = &buffer[0];
    EXPECT_TRUE(writeLengthField(1U, 0xAB, &bufferPtr, ByteOrder::kOpaque));
    EXPECT_EQ(buffer[0], 0xAB);
    // Check that pointer was auto incremented
    EXPECT_EQ(bufferPtr, &buffer[1]);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check writeLengthField with length field of 2 byte**
///
/// **Test Steps**
///  1. Call writeLengthField.
///
/// **Expected Result**
///  writeLengthField returns TRUE and writes the length value correctly in the buffer.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_writeLengthField_2Bytes)
{
    uint8_t buffer[128]{0};
    uint8_t* bufferPtr = &buffer[0];
    EXPECT_TRUE(writeLengthField(2U, 0xABCD, &bufferPtr, ByteOrder::kLittleEndian));
    EXPECT_EQ(buffer[0], 0xCD);
    EXPECT_EQ(buffer[1], 0xAB);
    // Check that pointer was auto incremented
    EXPECT_EQ(bufferPtr, &buffer[2]);

    bufferPtr = &buffer[0];
    EXPECT_TRUE(writeLengthField(2U, 0xABCD, &bufferPtr, ByteOrder::kBigEndian));
    EXPECT_EQ(buffer[0], 0xAB);
    EXPECT_EQ(buffer[1], 0xCD);
    // Check that pointer was auto incremented
    EXPECT_EQ(bufferPtr, &buffer[2]);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check writeLengthField with length field of 4 byte**
///
/// **Test Steps**
///  1. Call writeLengthField.
///
/// **Expected Result**
///  writeLengthField returns TRUE and writes the length value correctly in the buffer.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_writeLengthField_4Bytes)
{
    uint8_t buffer[128]{0};
    uint8_t* bufferPtr = &buffer[0];
    EXPECT_TRUE(writeLengthField(4U, 0xABCD1234, &bufferPtr, ByteOrder::kLittleEndian));
    EXPECT_EQ(buffer[0], 0x34);
    EXPECT_EQ(buffer[1], 0x12);
    EXPECT_EQ(buffer[2], 0xCD);
    EXPECT_EQ(buffer[3], 0xAB);
    // Check that pointer was auto incremented
    EXPECT_EQ(bufferPtr, &buffer[4]);

    bufferPtr = &buffer[0];
    EXPECT_TRUE(writeLengthField(4U, 0xABCD1234, &bufferPtr, ByteOrder::kBigEndian));
    EXPECT_EQ(buffer[0], 0xAB);
    EXPECT_EQ(buffer[1], 0xCD);
    EXPECT_EQ(buffer[2], 0x12);
    EXPECT_EQ(buffer[3], 0x34);
    // Check that pointer was auto incremented
    EXPECT_EQ(bufferPtr, &buffer[4]);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check readLengthField with nullptr**
///
/// **Test Steps**
///  1. Call readLengthField.
///
/// **Expected Result**
///  readLengthField outputs nothing.
///
/// @endverbatim
TEST(SerializerUtils_UT, SerializerUtils_readLengthField_Nullptr)
{
    const uint8_t** bufferPtr = nullptr;
    uint32_t length           = 0U;
    readLengthField(1U, length, bufferPtr, ByteOrder::kLittleEndian);
    // Check that pointer was not changed
    EXPECT_EQ(bufferPtr, nullptr);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check readLengthField with length field of 1 byte**
///
/// **Test Steps**
///  1. Call readLengthField.
///
/// **Expected Result**
///  readLengthField outputs the correct length value.
///
/// @endverbatim
///@ID{[SWS_CM_EXT_10283_1]}
TEST(SerializerUtils_UT, SerializerUtils_readLengthField_1Byte)
{
    uint8_t buffer[128]      = {0xAB};
    const uint8_t* bufferPtr = &buffer[0];
    uint32_t length          = 0U;
    readLengthField(1U, length, &bufferPtr, ByteOrder::kLittleEndian);
    EXPECT_EQ(length, 0xAB);
    // Check that pointer was auto incremented
    EXPECT_EQ(bufferPtr, &buffer[1]);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check readLengthField with length field of 2 byte**
///
/// **Test Steps**
///  1. Call readLengthField.
///
/// **Expected Result**
///  readLengthField outputs the correct length value.
///
/// @endverbatim
///@ID{[SWS_CM_EXT_10283_1]}
TEST(SerializerUtils_UT, SerializerUtils_readLengthField_2Byte)
{
    {
        uint8_t buffer[128]      = {0xAB, 0xCD};
        const uint8_t* bufferPtr = &buffer[0];
        uint32_t length          = 0U;
        readLengthField(2U, length, &bufferPtr, ByteOrder::kLittleEndian);
        EXPECT_EQ(length, 0xCDAB);
        // Check that pointer was auto incremented
        EXPECT_EQ(bufferPtr, &buffer[2]);
    }
    {
        uint8_t buffer[128]      = {0xAB, 0xCD};
        const uint8_t* bufferPtr = &buffer[0];
        uint32_t length          = 0U;
        readLengthField(2U, length, &bufferPtr, ByteOrder::kBigEndian);
        EXPECT_EQ(length, 0xABCD);
        // Check that pointer was auto incremented
        EXPECT_EQ(bufferPtr, &buffer[2]);
    }
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check readLengthField with length field of 4 byte**
///
/// **Test Steps**
///  1. Call readLengthField.
///
/// **Expected Result**
///  readLengthField outputs the correct length value.
///
/// @endverbatim
///@ID{[SWS_CM_EXT_10283_1]}
TEST(SerializerUtils_UT, SerializerUtils_readLengthField_4Byte)
{
    {
        uint8_t buffer[128]      = {0xAB, 0xCD, 0x12, 0x34};
        const uint8_t* bufferPtr = &buffer[0];
        uint32_t length          = 0U;
        readLengthField(4U, length, &bufferPtr, ByteOrder::kLittleEndian);
        EXPECT_EQ(length, 0x3412CDAB);
        // Check that pointer was auto incremented
        EXPECT_EQ(bufferPtr, &buffer[4]);
    }
    {
        uint8_t buffer[128]      = {0xAB, 0xCD, 0x12, 0x34};
        const uint8_t* bufferPtr = &buffer[0];
        uint32_t length          = 0U;
        readLengthField(4U, length, &bufferPtr, ByteOrder::kBigEndian);
        EXPECT_EQ(length, 0xABCD1234);
        // Check that pointer was auto incremented
        EXPECT_EQ(bufferPtr, &buffer[4]);
    }
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the writeTag function by ensuring that it properly writes the TLV Tag to a
///   valid buffer.**
///
/// **Test Steps**
///  1. Initialize the variables:
///     - `buffer` is an array of uint8_t with a size of 2, initialized with zeros
///     - `wireType` is a uint8_t variable with a value of 0x01
///     - `dataId` is a uint16_t variable with a value of 0x1234
///  2. Call the writeTag function with the provided arguments:
///     - `buffer` is passed as the destination buffer for writing the tag
///     - `wireType` is passed as the wire type of the tag
///     - `dataId` is passed as the data ID of the tag
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the tag was successfully written to the buffer.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00204__COM, PRS_SOMEIP_00205__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_WriteTagValidBufferReturnsTrue)
{
    uint8_t buffer[2]{0};
    uint8_t wireType{0x01};
    uint16_t dataId{0x1234};

    bool result = writeTag(buffer, wireType, dataId);

    EXPECT_TRUE(result);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the writeTag function when a null buffer is passed as an argument.**
///
/// **Test Steps**
///  1. Declare and initialize the variables:
///     - `buffer` as a null pointer
///     - `wireType` as 0x01
///     - `dataId` as 0x1234
///  2. Call the writeTag function with the provided arguments.
///  3. Assert that the value of result is false using the EXPECT_FALSE macro.
///
/// **Expected Result**
///  The writeTag function will return false when a null buffer is passed as an argument.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00204__COM, PRS_SOMEIP_00205__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_WriteTagNullBufferReturnsFalse)
{
    uint8_t* buffer{nullptr};
    uint8_t wireType{0x01};
    uint16_t dataId{0x0234};

    bool result = writeTag(buffer, wireType, dataId);

    EXPECT_FALSE(result);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the readTag function by ensuring that it properly reads the TLV Tag from a
///   valid buffer with the specified buffer size.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as an array of uint8_t with a size of 128,`wireType` as a uint8_t variable with
///     a value of 0, `dataId` as a uint16_t variable with a value of 0, `readBytes` as a uint32_t variable with a value
///     of 0, and `result` as a bool variable.
///  2. Call the readTag function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `wireType`, `dataId`, and `readBytes` variables.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the tag was successfully read from the buffer. The
///  `wireType` variable is expected to be 0xAB, the `dataId` variable is expected to be 0xCDEF, and the `readBytes`
///  variable is expected to be 2.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00204__COM, PRS_SOMEIP_00205__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ReadTagValidBuffer)
{
    uint8_t buffer[128] = {0x5B, 0xCD, 0xEF};
    uint8_t wireType{0U};
    uint16_t dataId{0U};
    uint32_t readBytes{0U};
    bool result = readTag(buffer, wireType, dataId, 3U, readBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(wireType, 0x05);
    EXPECT_EQ(dataId, 0x0BCD);
    EXPECT_EQ(readBytes, 2U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the readTag function by ensuring that it properly handles the case when
///   an invalid buffer size is passed as an argument.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as an array of uint8_t with a size of 128, `wireType` as a uint8_t variable with
///     a value of 0, `dataId` as a uint16_t variable with a value of 0, `readBytes` as a uint32_t variable with a value
///     of 0, and `result` as a bool variable.
///  2. Call the readTag function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `wireType`, `dataId`, and `readBytes` variables.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the number of bytes allowed to read is not sufficient.
///  The `wireType`, `dataId`, and `readBytes` variables are expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00204__COM, PRS_SOMEIP_00205__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ReadTagInvalidBufferSize)
{
    uint8_t buffer[128] = {0x5B, 0xCD, 0xEF};
    uint8_t wireType{0U};
    uint16_t dataId{0U};
    uint32_t readBytes{0U};
    bool result = readTag(buffer, wireType, dataId, 1U, readBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(wireType, 0);
    EXPECT_EQ(dataId, 0);
    EXPECT_EQ(readBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the readTag function by ensuring that it properly handles the case when
///   an invalid buffer pointer is passed as an argument.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a null pointer, `wireType` as a uint8_t variable with a value of 0, `dataId`
///     as a uint16_t variable with a value of 0, `readBytes` as a uint32_t variable with a value of 0, and `result` as a
///     bool variable.
///  2. Call the readTag function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `wireType`, `dataId`, and `readBytes` variables.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the buffer is an invalid pointer. The `wireType`, `dataId`,
///  and `readBytes` variables are expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00201__COM, PRS_SOMEIP_00202__COM, PRS_SOMEIP_00203__COM, PRS_SOMEIP_00204__COM, PRS_SOMEIP_00205__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ReadTagNullBuffer)
{
    uint8_t* buffer = nullptr;
    uint8_t wireType{0U};
    uint16_t dataId{0U};
    uint32_t readBytes{0U};
    bool result = readTag(buffer, wireType, dataId, 2U, readBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(wireType, 0);
    EXPECT_EQ(dataId, 0);
    EXPECT_EQ(readBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeSizeOfLengthField function by ensuring that it properly computes
///   the size of the length field based on the length of the data.**
///
/// **Test Steps**
///  1. Initialize the variable `dataLength` with a value of 0.
///  2. Verify that the computeSizeOfLengthField function correctly calculates the size of the length field based on the
///     provided dataLength.
///
/// **Expected Result**
///  The result of is expected to be zero.
///
/// @endverbatim
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeSizeOfLengthFieldLengthEqualToZero)
{
    uint32_t dataLength{0U};
    EXPECT_EQ(computeSizeOfLengthField(dataLength), 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeSizeOfLengthField function by ensuring that it properly computes
///   the size of the length field based on the length of the data.**
///
/// **Test Steps**
///  1. Initialize the variable `dataLength` with a value that takes less than 1 byte of memory storage.
///  2. Verify that the computeSizeOfLengthField function correctly calculates the size of the length field based on the
///     provided dataLength.
///
/// **Expected Result**
///  The result is expected to be 1.
///
/// @endverbatim
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeSizeOfLengthFieldLengthLessThan1Byte)
{
    uint8_t dataLength{0x64U};
    EXPECT_EQ(computeSizeOfLengthField(dataLength), 1U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeSizeOfLengthField function by ensuring that it properly computes
///   the size of the length field based on the length of the data.**
///
/// **Test Steps**
///  1. Initialize the variable `dataLength` with a value that takes less than 2 bytes of memory storage.
///  2. Verify that the computeSizeOfLengthField function correctly calculates the size of the length field based on the
///     provided dataLength.
///
/// **Expected Result**
///  The result is expected to be 2.
///
/// @endverbatim
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeSizeOfLengthFieldLengthLessThan2Bytes)
{
    uint16_t dataLength{0x200U};
    EXPECT_EQ(computeSizeOfLengthField(dataLength), 2U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeSizeOfLengthField function by ensuring that it properly computes
///   the size of the length field based on the length of the data.**
///
/// **Test Steps**
///  1. Initialize the variable `dataLength` with a value that takes less than 4 bytes of memory storage.
///  2. Verify that the computeSizeOfLengthField function correctly calculates the size of the length field based on the
///     provided dataLength.
///
/// **Expected Result**
///  The result is expected to be 4.
///
/// @endverbatim
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeSizeOfLengthFieldLengthLessThan4Bytes)
{
    uint32_t dataLength{0x100000U};
    EXPECT_EQ(computeSizeOfLengthField(dataLength), 4U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeWireType function by ensuring that it correctly determines the
///   wire type for different arithmetic types based on the provided settings and length field size.**
///
/// **Test Steps**
///  1. Set up a SerializerSettings object and a lengthFieldSize variable.
///  2. Call computeWireType function for different arithmetic types, passing in the settings and lengthFieldSize as arguments.
///  3. Compare the returned wire type value with the expected value for each arithmetic type.
///
/// **Expected Result**
///  The wire type values match.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00205__COM, PRS_SOMEIP_00206__COM, PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeWireTypeArithmeticTypes)
{
    SerializerSettings settings;
    uint8_t lengthFieldSize{0U};

    // Test bool, uint8_t and int8_t (1-byte)
    EXPECT_EQ(computeWireType<bool>(settings, lengthFieldSize), 0U);
    EXPECT_EQ(computeWireType<uint8_t>(settings, lengthFieldSize), 0U);
    EXPECT_EQ(computeWireType<int8_t>(settings, lengthFieldSize), 0U);

    // Test uint16_t and int16_t (2-bytes)
    EXPECT_EQ(computeWireType<uint16_t>(settings, lengthFieldSize), 1U);
    EXPECT_EQ(computeWireType<int16_t>(settings, lengthFieldSize), 1U);

    // Test uint32_t, int32_t and float (4-bytes)
    EXPECT_EQ(computeWireType<uint32_t>(settings, lengthFieldSize), 2U);
    EXPECT_EQ(computeWireType<int32_t>(settings, lengthFieldSize), 2U);
    EXPECT_EQ(computeWireType<float>(settings, lengthFieldSize), 2U);

    // Test uint64_t, int64_t and double (8-bytes)
    EXPECT_EQ(computeWireType<uint64_t>(settings, lengthFieldSize), 3U);
    EXPECT_EQ(computeWireType<int64_t>(settings, lengthFieldSize), 3U);
    EXPECT_EQ(computeWireType<double>(settings, lengthFieldSize), 3U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeWireType function by ensuring that it correctly determines the
///   wire type for different complex data types based on the provided settings and length field size.**
///
/// **Test Steps**
///  1. Set up a SerializerSettings object and a lengthFieldSize variable.
///  2. Call computeWireType function for different complex data types, passing in the settings and lengthFieldSize as arguments.
///  3. Compare the returned wire type value with the expected value for each complex data type.
///
/// **Expected Result**
///  The wire type values match.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00205__COM, PRS_SOMEIP_00206__COM, PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeWireTypeComplexDataTypeDynamicLengthFieldSize)
{
    SerializerSettings settings;
    settings.isDynamicLengthFieldSize = true;

    // Test complex data type with length field size 1
    ara::core::Array<uint16_t, 10> array{0U};
    uint8_t lengthFieldSize{1U};
    EXPECT_EQ(computeWireType<decltype(array)>(settings, lengthFieldSize), 5U);

    // Test complex data type with length field size 2
    struct EmptyStruct {};
    lengthFieldSize = 2U;
    EXPECT_EQ(computeWireType<EmptyStruct>(settings, lengthFieldSize), 6U);

    // Test complex data type with length field size 4
    ara::core::String str{"test"};
    lengthFieldSize = 4U;
    EXPECT_EQ(computeWireType<decltype(str)>(settings, lengthFieldSize), 7U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeWireType function by ensuring that it correctly determines the
///   wire type for different complex data types based on the provided settings and length field size.**
///
/// **Test Steps**
///  1. Set up a SerializerSettings object and a lengthFieldSize variable.
///  2. Call computeWireType function for different complex data types, passing in the settings and lengthFieldSize as arguments.
///  3. Compare the returned wire type value with the expected value for each complex data type.
///
/// **Expected Result**
///  The wire type values match.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00205__COM, PRS_SOMEIP_00206__COM, PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeWireTypeComplexDataTypeFixedLengthFieldSize)
{
    SerializerSettings settings;
    settings.isDynamicLengthFieldSize = false;
    uint8_t lengthFieldSize{0U};

    // Test complex data type with fixed length field size
    struct EmptyStruct {};
    EXPECT_EQ(computeWireType<EmptyStruct>(settings, lengthFieldSize), 4U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeWireType function by ensuring that it correctly returns an
///   invalid wire type given a non-supported data type.**
///
/// **Test Steps**
///  1. Set up a SerializerSettings object and a lengthFieldSize variable.
///  2. Call computeWireType function for a non-supported data type, passing in the settings and lengthFieldSize as arguments.
///
/// **Expected Result**
///  The result is expected to be 8.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00205__COM, PRS_SOMEIP_00206__COM, PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_ComputeWireTypeInvalidWireType)
{
    SerializerSettings settings;
    uint8_t lengthFieldSize{0U};

    // Test invalid type
    EXPECT_EQ(computeWireType<uint8_t&>(settings, lengthFieldSize), 8U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the computeSizeOfLengthFieldBasedOnWireType function by ensuring that it
///   correctly set the length field size value when differents wire type are given.**
///
/// **Test Steps**
///  1. Set up a differents wire type and a lengthFieldSize variable.
///  2. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 7 and length field size as arguments.
///  3. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 6 and length field size as arguments.
///  4. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 5 and length field size as arguments.
///  5. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 4 and length field size as arguments.
///  6. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 8 and length field size as arguments.
///  7. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 9 and length field size as arguments.
///  8. Call the computeSizeOfLengthFieldBasedOnWireType function with the wire type equal to 10 and length field size as arguments.
///
/// **Expected Result**
///  The lengthFieldSize values match.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00205__COM, PRS_SOMEIP_00206__COM, PRS_SOMEIP_00212__COM, PRS_SOMEIP_00213__COM, PRS_SOMEIP_00214__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_computeSizeOfLengthFieldBasedOnWireType)
{
    uint8_t lengthFieldSize{0U};

    // Test with wire type 7
    const uint8_t wireType_7 = 7U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_7);
    EXPECT_EQ(lengthFieldSize, 4U);

    // Test with wire type 6
    const uint8_t wireType_6 = 6U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_6);
    EXPECT_EQ(lengthFieldSize, 2U);

    // Test with wire type 5
    const uint8_t wireType_5 = 5U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_5);
    EXPECT_EQ(lengthFieldSize, 1U);

    // Test with wire type 4
    const uint8_t wireType_4 = 4U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_4);
    EXPECT_EQ(lengthFieldSize, 0U);

    // Test with wire type 3
    const uint8_t wireType_3 = 3U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_3);
    EXPECT_EQ(lengthFieldSize, 0U);

    // Test with wire type 2
    const uint8_t wireType_2 = 2U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_2);
    EXPECT_EQ(lengthFieldSize, 0U);

    // Test with wire type 1
    const uint8_t wireType_1 = 1U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_1);
    EXPECT_EQ(lengthFieldSize, 0U);

    // Test with wire type 0
    const uint8_t wireType_0 = 0U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_0);
    EXPECT_EQ(lengthFieldSize, 0U);

    // Test with invalid wire type
    const uint8_t wireType_8 = 8U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_8);
    EXPECT_EQ(lengthFieldSize, ::com::serializer::invalidLengthfielSize);

    // Additional tests with other invalid wire types to cover default case
    const uint8_t wireType_9 = 9U;
    lengthFieldSize          = computeSizeOfLengthFieldBasedOnWireType(wireType_9);
    EXPECT_EQ(lengthFieldSize, com::serializer::invalidLengthfielSize);

    const uint8_t wireType_10 = 10U;
    lengthFieldSize           = computeSizeOfLengthFieldBasedOnWireType(wireType_10);
    EXPECT_EQ(lengthFieldSize, com::serializer::invalidLengthfielSize);

    const uint8_t wireType_255 = 255U; // Max value for uint8_t
    lengthFieldSize            = computeSizeOfLengthFieldBasedOnWireType(wireType_255);
    EXPECT_EQ(lengthFieldSize, com::serializer::invalidLengthfielSize);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 0.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 0,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 1.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWireType0)
{
    ara::core::Vector<uint8_t> buffer = {0x00, 0x01, 0x2F};
    const uint8_t wireType{0U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 1U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 1.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 1,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 2.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWireType1)
{
    ara::core::Vector<uint8_t> buffer = {0x00, 0x01, 0x2F};
    const uint8_t wireType{1U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 2U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 2.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 2,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 4.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWireType2)
{
    ara::core::Vector<uint8_t> buffer = {0x20, 0x01, 0x2F};
    const uint8_t wireType{2U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 4U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 3.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 3,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 8.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWireType3)
{
    ara::core::Vector<uint8_t> buffer = {0x30, 0x01, 0x2F};
    const uint8_t wireType{3U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 8U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 4.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 4,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 6.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType4)
{
    ara::core::Vector<uint8_t> buffer = {0x05, 0x00, 0x20, 0x3F, 0x5A, 0x00}; /* start with the length field size*/
    const uint8_t wireType{4U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    settings.sizeArrayLengthField = 1U;
    settings.byteOrder            = com::serializer::ByteOrder::kBigEndian;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 6U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 5.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 5,
///     `lengthFieldSize` as an uint8_t variable with a value of 1, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 6.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType5)
{
    ara::core::Vector<uint8_t> buffer
        = {0x05, 0x00, 0x20, 0x3F, 0x5A, 0x00, 0xF1}; /* start with the length field size */
    const uint8_t wireType{5U};
    const uint8_t lengthFieldSize{1U};
    SerializerSettings settings;
    settings.byteOrder = com::serializer::ByteOrder::kOpaque;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 6U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments have an invalid lengthFieldSize and the wireType parameter set to 5.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 5,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the buffer is an invalid pointer. The `skipBytesBytes`
///  variable is expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType5AndLengthFieldSize0)
{
    ara::core::Vector<uint8_t> buffer
        = {0x05, 0x00, 0x20, 0x3F, 0x5A, 0x00, 0xF1}; /* start with the length field size */
    const uint8_t wireType{5U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    settings.byteOrder = com::serializer::ByteOrder::kOpaque;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(skipBytesBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 6.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 6,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 7.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType6AndLengthFieldSize2)
{
    ara::core::Vector<uint8_t> buffer
        = {0x05, 0x00, 0x20, 0x3F, 0x5A, 0x00, 0xF1}; /* start with the length field size */
    const uint8_t wireType{6U};
    const uint8_t lengthFieldSize{2U};
    SerializerSettings settings;
    settings.byteOrder = com::serializer::ByteOrder::kOpaque;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 7U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments have an invalid lengthFieldSize and the wireType parameter set to 6.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 6,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the buffer is an invalid pointer. The `skipBytesBytes`
///  variable is expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType6AndLengthFieldSize0)
{
    ara::core::Vector<uint8_t> buffer
        = {0x05, 0x00, 0x20, 0x3F, 0x5A, 0x00, 0xF1}; /* start with the length field size */
    const uint8_t wireType{6U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    settings.byteOrder = com::serializer::ByteOrder::kOpaque;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(skipBytesBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments are valid and the wireType parameter set to 7.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 7,
///     `lengthFieldSize` as an uint8_t variable with a value of 4, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be true, indicating that the unknown member was successfully skipped. The
///  `skipBytesBytes` variable is expected to be 9.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType7)
{
    ara::core::Vector<uint8_t> buffer
        = {0x05, 0x00, 0x00, 0x00, 0x5A, 0x00, 0xF1}; /* start with the length field size */
    const uint8_t wireType{7U};
    const uint8_t lengthFieldSize{4U};
    SerializerSettings settings;
    settings.byteOrder = com::serializer::ByteOrder::kOpaque;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_TRUE(result);
    EXPECT_EQ(skipBytesBytes, 9U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed arguments have an invalid lengthFieldSize and the wireType parameter set to 7.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 7,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the buffer is an invalid pointer. The `skipBytesBytes`
///  variable is expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithWireType7AndLengthFieldSize0)
{
    ara::core::Vector<uint8_t> buffer
        = {0x05, 0x00, 0x00, 0x00, 0x5A, 0x00, 0xF1}; /* start with the length field size */
    const uint8_t wireType{7U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    settings.byteOrder = com::serializer::ByteOrder::kOpaque;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(skipBytesBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when the passed wireType argument is set to 8 (inavlid wire type).**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 8,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the buffer is an invalid pointer. The `skipBytesBytes`
///  variable is expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberWithInvalidWireType)
{
    ara::core::Vector<uint8_t> buffer = {0x80, 0x01, 0x2F};
    const uint8_t wireType{8U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(),
                                    static_cast<uint32_t>(buffer.size()),
                                    wireType,
                                    lengthFieldSize,
                                    settings,
                                    skipBytesBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(skipBytesBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when an invalid buffer pointer is passed as an argument.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a null pointer, `wireType` as an uint8_t variable with a value of 0,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that the buffer is an invalid pointer. The `skipBytesBytes`
///  variable is expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberNullBuffer)
{
    uint8_t* buffer{nullptr};
    const uint8_t wireType{0U};
    const uint8_t lengthFieldSize{0U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer, 0, wireType, lengthFieldSize, settings, skipBytesBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(skipBytesBytes, 0U);
}

/// @addtogroup SerializerUtils_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Verify the correct behavior of the skipUnknownMember function by ensuring that it properly handles the
///   case when an insufficient buffer size is passed as an argument.**
///
/// **Test Steps**
///  1. Initialize the variables `buffer` as a vector of uint8_t, `wireType` as an uint8_t variable with a value of 0,
///     `lengthFieldSize` as an uint8_t variable with a value of 0, `skipBytesBytes` as an uint32_t variable with a value
///     of 0, `settings` as SerializerSettings and `result` as a bool variable.
///  2. Call the skipUnknownMember function with the provided arguments.
///  3. Check the result.
///  4. Check the values of `skipBytesBytes` variable.
///
/// **Expected Result**
///  The result variable is expected to be false, indicating that buffer size is insufficient. The `skipBytesBytes`
///  variable is expected to be 0.
///
/// @endverbatim
/// @ID{[PRS_SOMEIP_00217__COM]}
/// @}
TEST(SerializerUtils_UT, SerializerUtils_skipUnknownMemberInsufficientBuffer)
{
    ara::core::Vector<uint8_t> buffer = {0x80, 0x01, 0x2F};
    const uint8_t wireType{7U};
    const uint8_t lengthFieldSize{4U};
    SerializerSettings settings;
    uint32_t skipBytesBytes{0U};
    bool result = skipUnknownMember(buffer.data(), 1, wireType, lengthFieldSize, settings, skipBytesBytes);

    EXPECT_FALSE(result);
    EXPECT_EQ(skipBytesBytes, 0U);
}
} // namespace testing
} // namespace serializer
} // namespace com
