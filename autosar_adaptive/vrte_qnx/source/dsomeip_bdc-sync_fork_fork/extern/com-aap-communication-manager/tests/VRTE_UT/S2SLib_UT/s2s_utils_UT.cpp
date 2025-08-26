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

// Linking problems if we don't include stub here
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"

#include "config/Common.hpp"
#include "s2s_utils.cpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <sstream>

using ::testing::Return;

namespace com
{
namespace s2s
{
namespace testing
{
using namespace COMCLIENTFlatBuffer;

/// @defgroup UT_S2Sutils_Tests S2S utils unit tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SUtils_UT
///     :id: TS_UT_S2SUtils
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_equi_class
///
///     **Test Scope**
///
///        Test that the utils works correctly.
///
///     **Test Design**
///
///         Check various functions of the s2s_utils.
///
///         .. doxygengroup:: UT_S2Sutils_Test_Cases
///             :project: VRTE
///
/// @endverbatim

/// @addtogroup UT_S2Sutils_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getNewPosition**
///
/// **Test Steps**
///  1. Call getNewPosition with various arguments.
///
/// **Expected Result**
///  The PduByte and the PduBit of the returned position are correct.
///
/// @endverbatim
TEST(ValidateS2SUtils, TestGetNewPosition)
{
    PduPosition position;
    position = getNewPosition(7, 8, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 0);
    position = getNewPosition(7, 16, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 0);
    position = getNewPosition(7, 24, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 0);
    position = getNewPosition(7, 32, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 3 && position.PduBit == 0);
    position = getNewPosition(15, 8, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 0);
    position = getNewPosition(15, 16, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 0);
    position = getNewPosition(7, 7, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 1);
    position = getNewPosition(15, 3, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 5);
    position = getNewPosition(5, 8, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 6);
    position = getNewPosition(5, 7, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 7);
    position = getNewPosition(5, 9, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 5);
    position = getNewPosition(5, 10, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 4);

    position = getNewPosition(0, 8, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 7);
    position = getNewPosition(0, 16, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 7);
    position = getNewPosition(0, 24, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 7);
    position = getNewPosition(0, 32, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 3 && position.PduBit == 7);
    position = getNewPosition(8, 8, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 7);
    position = getNewPosition(8, 16, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 2 && position.PduBit == 7);
    position = getNewPosition(0, 7, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 6);
    position = getNewPosition(8, 3, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 2);
    position = getNewPosition(5, 8, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 4);
    position = getNewPosition(5, 7, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 3);
    position = getNewPosition(5, 9, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 5);
    position = getNewPosition(5, 10, ByteOrderEnum::MostSignificantByteLast);
    EXPECT_TRUE(position.PduByte == 1 && position.PduBit == 6);
}

/// @addtogroup UT_S2Sutils_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getNewPosition with length 0**
///
/// **Test Steps**
///  1. Call getNewPosition with length 0.
///
/// **Expected Result**
///  The PduByte and the PduBit of the returned position are correct.
///
/// @endverbatim
TEST(ValidateS2SUtils, TestGetNewPosition_Overflow)
{
    PduPosition position;
    position = getNewPosition(7, 0, ByteOrderEnum::MostSignificantByteFirst);
    EXPECT_TRUE(position.PduByte == 0 && position.PduBit == 7);
}

struct PrintS2SBuffer_Params
{
    const uint8_t buffer[100];
    size_t size;
    const char* desc;
    const std::string expectedLogMessage;
};

class PrintS2SBuffer : public ::testing::TestWithParam<PrintS2SBuffer_Params>
{
};

INSTANTIATE_TEST_CASE_P(
    CheckThePrinting,
    PrintS2SBuffer,
    ::testing::Values(
        PrintS2SBuffer_Params{{"test"}, 4, "test", "test{74 65 73 74 }"},
        PrintS2SBuffer_Params{{"Error Message"},
                              13,
                              "This is an error message",
                              "This is an error message{45 72 72 6f 72 20 4d 65 73 73 61 67 65 }"},
        PrintS2SBuffer_Params{{"8b572eed-33a0-41c3-a9d5-0724a653084b"},
                              36,
                              "This is uuid linked to a error code",
                              "This is uuid linked to a error code{38 62 35 37 32 65 65 64 2d 33 33 61 30 2d 34 31 63 "
                              "33 2d 61 39 64 35 2d 30 37 32 34 61 36 35 33 30 38 34 62 }"}));

/// @addtogroup UT_S2Sutils_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the printing**
///
/// **Test Steps**
///  1. Call up the printS2SBuffer(...), with a parameterized test (testParams.buffer, testParams.size,
///     testParams.desc) and check the correct behavior.
///
/// **Expected Result**
///  A log entry with value of testParams.expectedLogMessage is expected in the log.
///
/// @endverbatim
TEST_P(PrintS2SBuffer, CheckThePrinting)
{
    const auto& testParams = GetParam();

    printS2SBuffer(testParams.buffer, testParams.size, testParams.desc);
    // TODO: Check the Logger::GetInstance().LogDebug()-Buffer if it contains the value of "testParams.expectedLogMessage".
}

struct S2sStream1_Params
{
    ISignalConfig cfg;
    std::string expectedMsg;
};

class S2sStream1 : public ::testing::TestWithParam<S2sStream1_Params>
{
};

INSTANTIATE_TEST_CASE_P(
    CheckTheS2sStream1,
    S2sStream1,
    ::testing::Values(
        S2sStream1_Params{{"Signalname0",
                           10,
                           100,
                           ByteOrderEnum::MostSignificantByteFirst,
                           ISignalTypeEnum::Array},
                          "Signal Name: Signalname0 Start Pos: 10 Length: 100 Byte Order: MSB"},
        S2sStream1_Params{{"Signalname1",
                           20,
                           200,
                           ByteOrderEnum::MostSignificantByteLast,
                           ISignalTypeEnum::Array},
                          "Signal Name: Signalname1 Start Pos: 20 Length: 200 Byte Order: LSB"},
        S2sStream1_Params{
            {"Signalname2", 30, 300, ByteOrderEnum::Opaque, ISignalTypeEnum::Array},
            "Signal Name: Signalname2 Start Pos: 30 Length: 300 Byte Order: OPAQUE"},
        S2sStream1_Params{{"Signalname3", 40, 400, static_cast<ByteOrderEnum>(3), ISignalTypeEnum::Array},
                          "Signal Name: Signalname3 Start Pos: 40 Length: 400 Byte Order: N/A"}));

/// @addtogroup UT_S2Sutils_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the stream operator << with a ISignalConfig**
///
/// **Test Steps**
///  1. Call up the << operator with an object of ISignalConfig, with a parameterized test (testParams.cfg)
///     and check the correct behavior.
///
/// **Expected Result**
///  A log entry with value of testParams.expectedMsg is expected in the log.
///
/// @endverbatim
TEST_P(S2sStream1, CheckTheS2sStream1)
{
    const auto& testParams = GetParam();

    ara::log::LogStream ls;

    ls << testParams.cfg;
    // TODO: Check the Logger::GetInstance().LogDebug()-Buffer if it contains the value of "testParams.expectedMsg".
}

struct S2sStream2_Params
{
    PduPosition pos;
    std::string expectedMsg;
};

class S2sStream2 : public ::testing::TestWithParam<S2sStream2_Params>
{
};

INSTANTIATE_TEST_CASE_P(CheckTheS2sStream2,
                        S2sStream2,
                        ::testing::Values(S2sStream2_Params{{0x10101010, 0x10}, "PDU Byte: 269488144 PDU Bit: 16"},
                                          S2sStream2_Params{{0xFFFFFFFF, 0xFF}, "PDU Byte: 4294967295 PDU Bit: 255"},
                                          S2sStream2_Params{{0x00000001, 0x01}, "PDU Byte: 1 PDU Bit: 1"},
                                          S2sStream2_Params{{0xFFFFFFFF, 0x00}, "PDU Byte: 4294967295 PDU Bit: 0"},
                                          S2sStream2_Params{{0x00000000, 0xFF}, "PDU Byte: 0 PDU Bit: 255"}));

/// @addtogroup UT_S2Sutils_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the stream operator << with a PduPosition**
///
/// **Test Steps**
///  1. Call up the << operator with an object of PduPosition, with a parameterized test (testParams.pos) and
///     check the correct behavior.
///
/// **Expected Result**
///  A log entry with value of testParams.expectedMsg is expected in the log.
///
/// @endverbatim
TEST_P(S2sStream2, CheckTheS2sStream2)
{
    const auto& testParams = GetParam();

    ara::log::LogStream ls;

    ls << testParams.pos;
    // TODO: Check the Logger::GetInstance().LogDebug()-Buffer if it contains the value of "testParams.expectedMsg".
}

} // namespace testing
} // namespace s2s
} // namespace com
