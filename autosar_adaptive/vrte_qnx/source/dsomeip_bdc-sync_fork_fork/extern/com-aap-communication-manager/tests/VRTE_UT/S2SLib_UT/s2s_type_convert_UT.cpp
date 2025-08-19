//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "s2s/s2s_translation.hpp"
#include "s2s/s2s_type_convert.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace s2s
{
#ifdef ENDIAN_OVERRIDE
extern bool isBigEndian;
#endif

namespace testing
{
using namespace COMCLIENTFlatBuffer;

/// @defgroup UT_S2STypeConvert_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2STypeConvert_UT
///     :id: TS_UT_S2STypeConvert
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_interface
///
///     **Test Scope**
///
///        Test that the type conversion works correctly.
///
///     **Test Design**
///
///         Check various functions of the s2s_type_convert.
///
///         .. doxygengroup:: UT_S2STypeConvert_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class S2SConvertTest : public ::testing::Test
{
public:
    S2SConvertTest()
    {
    }

protected:
    virtual void SetUp() override
    {
#ifdef ENDIAN_OVERRIDE
        int x       = 0x01;
        isBigEndian = (*(char*)&x == 0);
#endif
    }

    virtual void TearDown() override
    {
    }

    template<typename T>
    void setSignalData(std::vector<uint8_t>& iSignalData, T value)
    {
        iSignalData.resize(0);
        const std::uint8_t* pdata = reinterpret_cast<const std::uint8_t*>(&value);
        std::copy(pdata, pdata + sizeof(T), std::back_inserter(iSignalData));
    }

public:
    ISignalConfig Sig1{"", 0, 10, ByteOrderEnum::MostSignificantByteLast, ISignalTypeEnum::Primitive};
    ISignalConfig Sig2{"", 16, 10, ByteOrderEnum::MostSignificantByteLast, ISignalTypeEnum::Primitive};
};

/// @addtogroup UT_S2STypeConvert_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if conversion works if signals have negative values**
///
/// **Test Steps**
///  1. Create signals and set the signal data to negative values.
///  2. Call putISignalDataToPdu with the created signals.
///  3. Create new signals.
///  4. Call getISignalDataFromPdu with the new signals.
///  5. Call convert.
///
/// **Expected Result**
///  1. putISignalDataToPdu returns true.
///  2. getISignalDataFromPdu returns true.
///  3. The signals that were set when getISignalDataFromPdu was called are after the conversion equal to the values
///     they were originally set to.
///
/// @endverbatim
TEST_F(S2SConvertTest, SignalWithNegativeValue)
{
    std::vector<uint8_t> sig1Data;
    std::vector<uint8_t> sig2Data;
    setSignalData(sig1Data, -3);
    setSignalData(sig2Data, -512);

    uint8_t pduData[5]{0};

    bool correct = putISignalDataToPdu(pduData, sig1Data, Sig1);
    EXPECT_EQ(correct, true);
    correct = putISignalDataToPdu(pduData, sig2Data, Sig2);
    EXPECT_EQ(correct, true);

    std::vector<uint8_t> sig1OutData(getByteSignalSize(Sig1));
    std::vector<uint8_t> sig2OutData(getByteSignalSize(Sig2));

    correct = getISignalDataFromPdu(pduData, sig1OutData, Sig1);
    EXPECT_EQ(correct, true);
    correct = getISignalDataFromPdu(pduData, sig2OutData, Sig2);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(convert<int16_t>(sig1OutData, 10), -3);
    EXPECT_EQ(convert<int32_t>(sig1OutData, 10), -3);
    EXPECT_EQ(convert<int16_t>(sig2OutData, 10), -512);
    EXPECT_EQ(convert<int32_t>(sig2OutData, 10), -512);
}

/// @addtogroup UT_S2STypeConvert_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if conversion works if signals have positive values**
///
/// **Test Steps**
///  1. Create signals and set the signal data to positive values.
///  2. Call putISignalDataToPdu with the created signals.
///  3. Create new signals.
///  4. Call getISignalDataFromPdu with the new signals.
///  5. Call convert.
///
/// **Expected Result**
///  1. putISignalDataToPdu returns true.
///  2. getISignalDataFromPdu returns true.
///  3. The signals that were set when getISignalDataFromPdu was called are after the conversion equal to the values
///     they were originally set to.
///
/// @endverbatim
TEST_F(S2SConvertTest, SignalWithPositiveValue)
{
    std::vector<uint8_t> sig1Data;
    std::vector<uint8_t> sig2Data;
    setSignalData(sig1Data, 0x62);
    setSignalData(sig2Data, 0x26A);

    uint8_t pduData[5]{0};

    bool correct = putISignalDataToPdu(pduData, sig1Data, Sig1);
    EXPECT_EQ(correct, true);
    correct = putISignalDataToPdu(pduData, sig2Data, Sig2);
    EXPECT_EQ(correct, true);

    std::vector<uint8_t> sig1OutData(getByteSignalSize(Sig1));
    std::vector<uint8_t> sig2OutData(getByteSignalSize(Sig2));

    correct = getISignalDataFromPdu(pduData, sig1OutData, Sig1);
    EXPECT_EQ(correct, true);
    correct = getISignalDataFromPdu(pduData, sig2OutData, Sig2);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(convert<uint16_t>(sig1OutData, 10), 0x62);
    EXPECT_EQ(convert<uint32_t>(sig1OutData, 10), 0x62);
    EXPECT_EQ(convert<int16_t>(sig1OutData, 10), 0x62);
    EXPECT_EQ(convert<int32_t>(sig1OutData, 10), 0x62);

    EXPECT_EQ(convert<uint16_t>(sig2OutData, 10), 0x26A);
    EXPECT_EQ(convert<uint32_t>(sig2OutData, 10), 0x26A);
    EXPECT_NE(convert<int16_t>(sig2OutData, 10), 0x26A);
    EXPECT_NE(convert<int32_t>(sig2OutData, 10), 0x26A);
    EXPECT_EQ(convert<int16_t>(sig2OutData, 10), -406);
    EXPECT_EQ(convert<int32_t>(sig2OutData, 10), -406);

    std::vector<uint8_t> sig3OutData{0x01};
    EXPECT_EQ(convert<ISignalTypeEnum>(sig3OutData, 2), ISignalTypeEnum::Array);
}

/// @addtogroup UT_S2STypeConvert_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if conversion works if signals have negative values and different byte orders**
///
/// **Test Steps**
///  1. Create signals with different byteorders and set the signal data to negative values.
///  2. Call putISignalDataToPdu with the created signals.
///  3. Create new signals.
///  4. Call getISignalDataFromPdu with the new signals.
///  5. Call convert.
///
/// **Expected Result**
///  1. putISignalDataToPdu returns true.
///  2. getISignalDataFromPdu returns true.
///  3. The signals that were set when getISignalDataFromPdu was called are after the conversion equal to the values
///     they were originally set to.
///
/// @endverbatim
TEST_F(S2SConvertTest, SignalWithNegativeValue_BitPattern)
{
    ISignalConfig Sig3{"", 7, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Primitive};
    ISignalConfig Sig4{"", 16, 10, ByteOrderEnum::MostSignificantByteLast, ISignalTypeEnum::Primitive};

    std::vector<uint8_t> sig3Data;
    std::vector<uint8_t> sig4Data;
    setSignalData(sig3Data, -512);
    setSignalData(sig4Data, -512);

    uint8_t pduData[5] = {0xAA, 0xAA, 0xAA, 0xAA, 0xAA};

    bool correct = putISignalDataToPdu(pduData, sig3Data, Sig3);
    EXPECT_EQ(correct, true);
    correct = putISignalDataToPdu(pduData, sig4Data, Sig4);
    EXPECT_EQ(correct, true);

    std::vector<uint8_t> sig3OutData(getByteSignalSize(Sig3));
    std::vector<uint8_t> sig4OutData(getByteSignalSize(Sig4));

    correct = getISignalDataFromPdu(pduData, sig3OutData, Sig3);
    EXPECT_EQ(correct, true);
    correct = getISignalDataFromPdu(pduData, sig4OutData, Sig4);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(convert<int16_t>(sig3OutData, 10), -512);
    EXPECT_EQ(convert<int32_t>(sig3OutData, 10), -512);
    EXPECT_EQ(convert<int16_t>(sig4OutData, 10), -512);
    EXPECT_EQ(convert<int32_t>(sig4OutData, 10), -512);
}

/// @defgroup UT_S2STypeConvertDifferentEndianUnsigned_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2STypeConvertDifferentEndianUnsigned_UT
///     :id: TS_UT_S2STypeConvertDifferentEndianUnsigned
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_interface
///
///     **Test Scope**
///
///        Test that the type conversion works correctly with different endian and unsigned parameters.
///
///     **Test Design**
///
///         Check various functions of the s2s_type_convert with different endian and unsigned parameters.
///
///         .. doxygengroup:: UT_S2STypeConvertDifferentEndianUnsigned_Test_Cases
///             :project: VRTE
///
/// @endverbatim
struct S2SConvertDifferentEndianUnsignedTestParams
{
    std::vector<uint8_t> inputData;
    uint16_t expected16;
    uint32_t expected32;
    uint32_t signalLength16;
    uint32_t signalLength32;
};

class S2SConvertDifferentEndianUnsignedTest
    : public S2SConvertTest,
      public ::testing::WithParamInterface<S2SConvertDifferentEndianUnsignedTestParams>
{
protected:
    void SetUp() override
    {
        S2SConvertTest::SetUp();

        isBigEndian = !isBigEndian;
    }
};

/// @addtogroup UT_S2STypeConvertDifferentEndianUnsigned_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if conversion works if signals have unsigned parameters and different byte orders**
///
/// **Test Steps**
///  1. Set parameters.
///  2. Call convert.
///
/// **Expected Result**
///  1. The conversion returns the expected values.
///
/// @endverbatim
TEST_P(S2SConvertDifferentEndianUnsignedTest, ConvertValue)
{
    auto& params = GetParam();

    EXPECT_EQ(convert<uint16_t>(params.inputData, params.signalLength16), params.expected16);
    EXPECT_EQ(convert<uint32_t>(params.inputData, params.signalLength32), params.expected32);
}

INSTANTIATE_TEST_SUITE_P(
    ConvertValue,
    S2SConvertDifferentEndianUnsignedTest,
    ::testing::Values(
        S2SConvertDifferentEndianUnsignedTestParams{std::vector<uint8_t>{0x58}, 0x5800U, 0x58000000U, 7, 7},
        S2SConvertDifferentEndianUnsignedTestParams{std::vector<uint8_t>{0x12, 0x34}, 0x3412U, 0x34120000U, 16, 32},
        S2SConvertDifferentEndianUnsignedTestParams{std::vector<uint8_t>{0x80}, 0x8000U, 0x80000000U, 8, 8}));

/// @defgroup UT_S2STypeConvertDifferentEndianSigned_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2STypeConvertDifferentEndianSigned_UT
///     :id: TS_UT_S2STypeConvertDifferentEndianSigned
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_interface
///
///     **Test Scope**
///
///        Test that the type conversion works correctly with different endian and signed parameters.
///
///     **Test Design**
///
///         Check various functions of the s2s_type_convert with different endian and signed parameters.
///
///         .. doxygengroup:: UT_S2STypeConvertDifferentEndianSigned_Test_Cases
///             :project: VRTE
///
/// @endverbatim
struct S2SConvertDifferentEndianSignedTestParams
{
    std::vector<uint8_t> inputData;
    int16_t expected16;
    int32_t expected32;
    uint32_t signalLength16;
    uint32_t signalLength32;
};

class S2SConvertDifferentEndianSignedTest
    : public S2SConvertTest,
      public ::testing::WithParamInterface<S2SConvertDifferentEndianSignedTestParams>
{
protected:
    void SetUp() override
    {
        S2SConvertTest::SetUp();

        isBigEndian = !isBigEndian;
    }
};

/// @addtogroup UT_S2STypeConvertDifferentEndianSigned_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if conversion works if signals have signed parameters and different byte orders**
///
/// **Test Steps**
///  1. Set parameters.
///  2. Call convert.
///
/// **Expected Result**
///  1. The conversion returns the expected values.
///
/// @endverbatim
TEST_P(S2SConvertDifferentEndianSignedTest, ConvertValue)
{
    auto& params = GetParam();

    EXPECT_EQ(convert<int16_t>(params.inputData, params.signalLength16), params.expected16);
    EXPECT_EQ(convert<int32_t>(params.inputData, params.signalLength32), params.expected32);
}

INSTANTIATE_TEST_SUITE_P(
    ConvertValue,
    S2SConvertDifferentEndianSignedTest,
    ::testing::Values(
        S2SConvertDifferentEndianSignedTestParams{std::vector<uint8_t>{0x58}, 0x5800, 0x58000000, 7, 7},
        S2SConvertDifferentEndianSignedTestParams{std::vector<uint8_t>{0x58}, 0x5800, 0x58000000, 8, 8},
        S2SConvertDifferentEndianSignedTestParams{std::vector<uint8_t>{0x58}, -10240, -671088640, 15, 31},
        S2SConvertDifferentEndianSignedTestParams{std::vector<uint8_t>{0x12, 0x34}, 0x3412, 0x34120000, 16, 16},
        S2SConvertDifferentEndianSignedTestParams{std::vector<uint8_t>{0x80}, -32768, -2147483648, 8, 8}));

} // namespace testing
} // namespace s2s
} // namespace com
