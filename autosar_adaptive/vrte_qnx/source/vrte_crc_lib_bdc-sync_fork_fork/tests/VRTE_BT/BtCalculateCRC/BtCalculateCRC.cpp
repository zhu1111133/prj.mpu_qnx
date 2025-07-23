/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>

#include <vrte_crc_lib/Crc.h>

enum FunctionName
{
    CalculateCRC8,
    CalculateCRC8H2F,
    CalculateCRC16,
    CalculateCRC32,
    CalculateCRC32P4,
    CalculateCRC64
};

struct TestParameters
{
    // Name of the function to be called
    FunctionName func;

    // Expected return values for scenarios 1-7 for the given function
    uint64 expectedRetVals[7];
};

/// @brief Executes the given function with params, and checks that the returned value is as expected
/// @param[in] func             function name enum to match to a function call
/// @param[in] Crc_DataPtr      pointer to the start of the data used for the CRC function
/// @param[in] Crc_Length       length of the data passed to the CRC function
/// @param[in] expectedRetVal   expected CRC function return value for the given params
/// @return Assertion result, success if no failures were detected, otherwise failure
testing::AssertionResult isFunctionCallSuccessful(const FunctionName func,
                                                  const uint8* Crc_DataPtr,
                                                  uint32 Crc_Length,
                                                  uint64 expectedRetVal)
{
    switch (func)
    {
        case CalculateCRC8:
            EXPECT_EQ(Crc_CalculateCRC8(Crc_DataPtr, Crc_Length, 0, true), static_cast<uint8>(expectedRetVal));
            break;
        case CalculateCRC8H2F:
            EXPECT_EQ(Crc_CalculateCRC8H2F(Crc_DataPtr, Crc_Length, 0, true), static_cast<uint8>(expectedRetVal));
            break;
        case CalculateCRC16:
            EXPECT_EQ(Crc_CalculateCRC16(Crc_DataPtr, Crc_Length, 0, true), static_cast<uint16>(expectedRetVal));
            break;
        case CalculateCRC32:
            EXPECT_EQ(Crc_CalculateCRC32(Crc_DataPtr, Crc_Length, 0, true), static_cast<uint32>(expectedRetVal));
            break;
        case CalculateCRC32P4:
            EXPECT_EQ(Crc_CalculateCRC32P4(Crc_DataPtr, Crc_Length, 0, true), static_cast<uint32>(expectedRetVal));
            break;
        case CalculateCRC64:
            EXPECT_EQ(Crc_CalculateCRC64(Crc_DataPtr, Crc_Length, 0, true), expectedRetVal);
            break;
        default:
            return testing::AssertionFailure() << "Incorrect function type provided";
    }

    return testing::AssertionSuccess() << "Function was executed successfully";
}

/// @brief Executes the given function with params, and checks that the returned value is as expected
///
/// Unlike isFunctionCallSuccessful, this function splits the function call into two, first calling the function
/// with half-length data, then with the 2nd half.
///
/// @param[in] func             function name enum to match to a function call
/// @param[in] Crc_DataPtr      pointer to the start of the data used for the CRC function
/// @param[in] Crc_LengthFirst  length of the data passed to the CRC function on the first call
/// @param[in] Crc_LengthSecond length of the data passed to the CRC function on the second call
/// @param[in] expectedRetVal   expected CRC function return value for the given params
/// @return Assertion result, success if no failures were detected, otherwise failure
testing::AssertionResult isSplitFunctionCallSuccessful(const FunctionName func,
                                                       uint8* Crc_DataPtr,
                                                       uint32 Crc_LengthFirst,
                                                       uint32 Crc_LengthSecond,
                                                       uint64 expectedRetVal)
{
    switch (func)
    {
        case CalculateCRC8:
        {
            uint8 firstCallResult = Crc_CalculateCRC8(Crc_DataPtr, Crc_LengthFirst, 0, true);
            Crc_DataPtr += Crc_LengthFirst;
            EXPECT_EQ(Crc_CalculateCRC8(Crc_DataPtr, Crc_LengthSecond, firstCallResult, false),
                      static_cast<uint8>(expectedRetVal));
            break;
        }
        case CalculateCRC8H2F:
        {
            uint8 firstCallResult = Crc_CalculateCRC8H2F(Crc_DataPtr, Crc_LengthFirst, 0, true);
            Crc_DataPtr += Crc_LengthFirst;
            EXPECT_EQ(Crc_CalculateCRC8H2F(Crc_DataPtr, Crc_LengthSecond, firstCallResult, false),
                      static_cast<uint8>(expectedRetVal));
            break;
        }
        case CalculateCRC16:
        {
            uint16 firstCallResult = Crc_CalculateCRC16(Crc_DataPtr, Crc_LengthFirst, 0, true);
            Crc_DataPtr += Crc_LengthFirst;
            EXPECT_EQ(Crc_CalculateCRC16(Crc_DataPtr, Crc_LengthSecond, firstCallResult, false),
                      static_cast<uint16>(expectedRetVal));
            break;
        }
        case CalculateCRC32:
        {
            uint32 firstCallResult = Crc_CalculateCRC32(Crc_DataPtr, Crc_LengthFirst, 0, true);
            Crc_DataPtr += Crc_LengthFirst;
            EXPECT_EQ(Crc_CalculateCRC32(Crc_DataPtr, Crc_LengthSecond, firstCallResult, false),
                      static_cast<uint32>(expectedRetVal));
            break;
        }
        case CalculateCRC32P4:
        {
            uint32 firstCallResult = Crc_CalculateCRC32P4(Crc_DataPtr, Crc_LengthFirst, 0, true);
            Crc_DataPtr += Crc_LengthFirst;
            EXPECT_EQ(Crc_CalculateCRC32P4(Crc_DataPtr, Crc_LengthSecond, firstCallResult, false),
                      static_cast<uint32>(expectedRetVal));
            break;
        }
        case CalculateCRC64:
        {
            uint64 firstCallResult = Crc_CalculateCRC64(Crc_DataPtr, Crc_LengthFirst, 0, true);
            Crc_DataPtr += Crc_LengthFirst;
            EXPECT_EQ(Crc_CalculateCRC64(Crc_DataPtr, Crc_LengthSecond, firstCallResult, false), expectedRetVal);
            break;
        }
        default:
            return testing::AssertionFailure() << "Incorrect function type provided";
    }

    return testing::AssertionSuccess() << "Function was executed successfully";
}

class BtCalculateCRC : public ::testing::Test, public testing::WithParamInterface<TestParameters>
{
};

/// @brief CRC Function returns the correct CRC value for data bytes {00, 00, 00, 00}
TEST_P(BtCalculateCRC, S1_CallWithFirstDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {00, 00, 00, 00}
    uint8 dataPtr[4] = { 0x00, 0x00, 0x00, 0x00 };
    isFunctionCallSuccessful(params.func, dataPtr, 4, params.expectedRetVals[0]);
}

/// @brief CRC Function returns the correct CRC value for data bytes {F2, 01, 83}
TEST_P(BtCalculateCRC, S2_CallWithSecondDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {F2, 01, 83}
    uint8 dataPtr[3] = { 0xF2, 0x01, 0x83 };
    isFunctionCallSuccessful(params.func, dataPtr, 3, params.expectedRetVals[1]);
}

/// @brief CRC Function returns the correct CRC value for data bytes {0F, AA, 00, 55}
TEST_P(BtCalculateCRC, S3_CallWithThirdDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {0F, AA, 00, 55}
    uint8 dataPtr[4] = { 0x0F, 0xAA, 0x00, 0x55 };
    isFunctionCallSuccessful(params.func, dataPtr, 4, params.expectedRetVals[2]);
}

/// @brief CRC Function returns the correct CRC value for data bytes {00, FF, 55, 11}
TEST_P(BtCalculateCRC, S4_CallWithFourthDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {00, FF, 55, 11}
    uint8 dataPtr[4] = { 0x00, 0xFF, 0x55, 0x11 };
    isFunctionCallSuccessful(params.func, dataPtr, 4, params.expectedRetVals[3]);
}

/// @brief CRC Function returns the correct CRC value for data bytes {33, 22, 55, AA, BB, CC, DD, EE, FF}
TEST_P(BtCalculateCRC, S5_CallWithFifthDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {33, 22, 55, AA, BB, CC, DD, EE, FF}
    uint8 dataPtr[9] = { 0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF };
    isFunctionCallSuccessful(params.func, dataPtr, 9, params.expectedRetVals[4]);
}

/// @brief CRC Function returns the correct CRC value for data bytes {92, 6B, 55}
TEST_P(BtCalculateCRC, S6_CallWithSixthDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {92, 6B, 55}
    uint8 dataPtr[3] = { 0x92, 0x6B, 0x55 };
    isFunctionCallSuccessful(params.func, dataPtr, 3, params.expectedRetVals[5]);
}

/// @brief CRC Function returns the correct CRC value for data bytes {FF, FF, FF, FF}
TEST_P(BtCalculateCRC, S7_CallWithSeventhDataByteSet)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {FF, FF, FF, FF}
    uint8 dataPtr[4] = { 0xFF, 0xFF, 0xFF, 0xFF };
    isFunctionCallSuccessful(params.func, dataPtr, 4, params.expectedRetVals[6]);
}

/// @brief CRC Function is called with a nullptr dataPtr
TEST_P(BtCalculateCRC, S8_CallWithNullptrDataPtr)
{
    const TestParameters params = GetParam();

    // Call CRC Function with a nullptr
    isFunctionCallSuccessful(params.func, nullptr, 0, 0);
}

/// @brief CRC Function is called, split into two calls
TEST_P(BtCalculateCRC, S9_SplitCall)
{
    const TestParameters params = GetParam();

    // Call CRC Function with data bytes {33, 22, 55, AA, BB, CC, DD, EE, FF}
    uint8 dataPtr[9] = { 0x33, 0x22, 0x55, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF };
    isSplitFunctionCallSuccessful(params.func, dataPtr, 4, 5, params.expectedRetVals[4]);
}

// Run the parameterized test with the given values
INSTANTIATE_TEST_SUITE_P(
    Test,
    BtCalculateCRC,
    ::testing::Values(
        TestParameters { FunctionName::CalculateCRC8, { 0x59U, 0x37U, 0x79U, 0xB8U, 0xCBU, 0x8CU, 0x74U } },
        TestParameters { FunctionName::CalculateCRC8H2F, { 0x12U, 0xC2U, 0xC6U, 0x77U, 0x11U, 0x33U, 0x6CU } },
        TestParameters { FunctionName::CalculateCRC16,
                         { 0x84C0U, 0xD374U, 0x2023U, 0xB8F9U, 0xF53FU, 0x0745U, 0x1D0FU } },
        TestParameters {
            FunctionName::CalculateCRC32,
            { 0x2144DF1CUL, 0x24AB9D77UL, 0xB6C9B287UL, 0x32A06212UL, 0xB0AE863DUL, 0x9CDEA29BUL, 0xFFFFFFFFUL } },
        TestParameters {
            FunctionName::CalculateCRC32P4,
            { 0x6FB32240UL, 0x4F721A25UL, 0x20662DF8UL, 0x9BD7996EUL, 0xA65A343DUL, 0xEE688A78UL, 0xFFFFFFFFUL } },
        TestParameters { FunctionName::CalculateCRC64,
                         { 0xF4A586351E1B9F4BULL,
                           0x319C27668164F1C6ULL,
                           0x54C5D0F7667C1575ULL,
                           0xA63822BE7E0704E6ULL,
                           0x701ECEB219A8E5D5ULL,
                           0x5FAA96A9B59F3E4EULL,
                           0xFFFFFFFF00000000ULL } }),
    [](const ::testing::TestParamInfo<BtCalculateCRC::ParamType>& info) {
        switch (info.param.func)
        {
            case CalculateCRC8:
                return "CalculateCRC8";
            case CalculateCRC8H2F:
                return "CalculateCRC8H2F";
            case CalculateCRC16:
                return "CalculateCRC16";
            case CalculateCRC32:
                return "CalculateCRC32";
            case CalculateCRC32P4:
                return "CalculateCRC32P4";
            case CalculateCRC64:
                return "CalculateCRC64";
            default:
                return "UnexpectedFunctionName";
        }
    });

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
