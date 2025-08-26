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
    ISignalConfig Sig1{"", 0, 10, mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig Sig2{"", 16, 10, mostSignificantByteLast, ISignalTypeEnum::primitive};
};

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

    std::vector<uint8_t> sig1OutData;
    std::vector<uint8_t> sig2OutData;

    correct = getISignalDataFromPdu(pduData, sig1OutData, Sig1);
    EXPECT_EQ(correct, true);
    correct = getISignalDataFromPdu(pduData, sig2OutData, Sig2);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(convert<int16_t>(sig1OutData, 10), -3);
    EXPECT_EQ(convert<int32_t>(sig1OutData, 10), -3);
    EXPECT_EQ(convert<int16_t>(sig2OutData, 10), -512);
    EXPECT_EQ(convert<int32_t>(sig2OutData, 10), -512);
}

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

    std::vector<uint8_t> sig1OutData;
    std::vector<uint8_t> sig2OutData;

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
}

TEST_F(S2SConvertTest, SignalWithNegativeValue_BitPattern)
{
    ISignalConfig Sig3{"", 7, 10, mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig Sig4{"", 16, 10, mostSignificantByteLast, ISignalTypeEnum::primitive};

    std::vector<uint8_t> sig3Data;
    std::vector<uint8_t> sig4Data;
    setSignalData(sig3Data, -512);
    setSignalData(sig4Data, -512);

    uint8_t pduData[5] = {0xAA, 0xAA, 0xAA, 0xAA, 0xAA};

    bool correct = putISignalDataToPdu(pduData, sig3Data, Sig3);
    EXPECT_EQ(correct, true);
    correct = putISignalDataToPdu(pduData, sig4Data, Sig4);
    EXPECT_EQ(correct, true);

    std::vector<uint8_t> sig3OutData;
    std::vector<uint8_t> sig4OutData;

    correct = getISignalDataFromPdu(pduData, sig3OutData, Sig3);
    EXPECT_EQ(correct, true);
    correct = getISignalDataFromPdu(pduData, sig4OutData, Sig4);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(convert<int16_t>(sig3OutData, 10), -512);
    EXPECT_EQ(convert<int32_t>(sig3OutData, 10), -512);
    EXPECT_EQ(convert<int16_t>(sig4OutData, 10), -512);
    EXPECT_EQ(convert<int32_t>(sig4OutData, 10), -512);
}
} // namespace testing
} // namespace s2s
} // namespace com
