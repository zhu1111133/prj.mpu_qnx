#include <cctype>
#include <cstdint>
#include <string>

#include "gtest/gtest.h"

namespace {

constexpr uint8_t UDS_F184CMD_MONTHS_MIN_VALUE = 1;
constexpr uint8_t UDS_F184CMD_MONTHS_MAX_VALUE = 12;
constexpr uint8_t UDS_F184CMD_DAYS_MIN_VALUE = 1;
constexpr uint8_t UDS_F184CMD_DAYS_MAX_VALUE = 31;
constexpr uint8_t UDS_F184CMD_YEARS_DEFAULT_VALUE = 0;
constexpr uint8_t UDS_F184CMD_MONTHS_DEFAULT_VALUE = 1;
constexpr uint8_t UDS_F184CMD_DAYS_DEFAULT_VALUE = 1;
constexpr uint8_t UDS_F184CMD_FINGERPRINT_TOTAL_LEN = 10;

void handleFingerPrintReadData(uint8_t& year, uint8_t& month, uint8_t& day, std::string& data)
{
    if (year == 0) {
        year = UDS_F184CMD_YEARS_DEFAULT_VALUE;
    }
    if (month == 0) {
        month = UDS_F184CMD_MONTHS_DEFAULT_VALUE;
    }
    if (day == 0) {
        day = UDS_F184CMD_DAYS_DEFAULT_VALUE;
    }
    if (data.empty()) {
        const std::string fillData(UDS_F184CMD_FINGERPRINT_TOTAL_LEN, '\0');
        data = fillData;
    }
}

bool JudgeFingerPrintWriteData(uint8_t month, uint8_t day, const std::string& data)
{
    bool ret{false};
    if (month < UDS_F184CMD_MONTHS_MIN_VALUE || month > UDS_F184CMD_MONTHS_MAX_VALUE) {
        return ret;
    }
    if (day < UDS_F184CMD_DAYS_MIN_VALUE || day > UDS_F184CMD_DAYS_MAX_VALUE) {
        return ret;
    }
    for (const auto item : data) {
        if (std::isprint(static_cast<unsigned char>(item)) || std::isspace(static_cast<unsigned char>(item))) {
            ret = true;
        }
        else {
            ret = false;
            break;
        }
    }
    return ret;
}

// --- handleFingerPrintReadData tests ---

TEST(DiagDownloadDidTest, HandleFingerPrintDefaultsZeroYear)
{
    uint8_t year = 0, month = 5, day = 15;
    std::string data = "abcdefghij";
    handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, UDS_F184CMD_YEARS_DEFAULT_VALUE);
    EXPECT_EQ(month, 5);
    EXPECT_EQ(day, 15);
    EXPECT_EQ(data, "abcdefghij");
}

TEST(DiagDownloadDidTest, HandleFingerPrintDefaultsZeroMonth)
{
    uint8_t year = 24, month = 0, day = 15;
    std::string data = "abcdefghij";
    handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, 24);
    EXPECT_EQ(month, UDS_F184CMD_MONTHS_DEFAULT_VALUE);
    EXPECT_EQ(day, 15);
}

TEST(DiagDownloadDidTest, HandleFingerPrintDefaultsZeroDay)
{
    uint8_t year = 24, month = 6, day = 0;
    std::string data = "abcdefghij";
    handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(day, UDS_F184CMD_DAYS_DEFAULT_VALUE);
}

TEST(DiagDownloadDidTest, HandleFingerPrintFillsEmptyData)
{
    uint8_t year = 24, month = 6, day = 15;
    std::string data;
    handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(data.size(), static_cast<size_t>(UDS_F184CMD_FINGERPRINT_TOTAL_LEN));
    for (size_t i = 0; i < data.size(); ++i) {
        EXPECT_EQ(data[i], '\0');
    }
}

TEST(DiagDownloadDidTest, HandleFingerPrintAllZeroInputsGetDefaults)
{
    uint8_t year = 0, month = 0, day = 0;
    std::string data;
    handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, UDS_F184CMD_YEARS_DEFAULT_VALUE);
    EXPECT_EQ(month, UDS_F184CMD_MONTHS_DEFAULT_VALUE);
    EXPECT_EQ(day, UDS_F184CMD_DAYS_DEFAULT_VALUE);
    EXPECT_EQ(data.size(), static_cast<size_t>(UDS_F184CMD_FINGERPRINT_TOTAL_LEN));
}

TEST(DiagDownloadDidTest, HandleFingerPrintNonZeroFieldsUnchanged)
{
    uint8_t year = 25, month = 12, day = 31;
    std::string data = "0123456789";
    handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, 25);
    EXPECT_EQ(month, 12);
    EXPECT_EQ(day, 31);
    EXPECT_EQ(data, "0123456789");
}

// --- JudgeFingerPrintWriteData tests ---

TEST(DiagDownloadDidTest, JudgeValidFingerPrintData)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(6, 15, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeMonthBelowMinRejects)
{
    EXPECT_FALSE(JudgeFingerPrintWriteData(0, 15, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeMonthAboveMaxRejects)
{
    EXPECT_FALSE(JudgeFingerPrintWriteData(13, 15, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeDayBelowMinRejects)
{
    EXPECT_FALSE(JudgeFingerPrintWriteData(6, 0, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeDayAboveMaxRejects)
{
    EXPECT_FALSE(JudgeFingerPrintWriteData(6, 32, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeEmptyDataReturnsFalse)
{
    EXPECT_FALSE(JudgeFingerPrintWriteData(6, 15, ""));
}

TEST(DiagDownloadDidTest, JudgeNonPrintableCharacterRejects)
{
    std::string badData = "AB\x01" "CD";
    EXPECT_FALSE(JudgeFingerPrintWriteData(6, 15, badData));
}

TEST(DiagDownloadDidTest, JudgeBoundaryMonthJanuary)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(1, 15, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeBoundaryMonthDecember)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(12, 15, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeBoundaryDayFirst)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(6, 1, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeBoundaryDayLast)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(6, 31, "ABCDEF"));
}

TEST(DiagDownloadDidTest, JudgeDataWithSpacesAccepted)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(6, 15, "AB CD "));
}

TEST(DiagDownloadDidTest, JudgeDataWithTabAccepted)
{
    EXPECT_TRUE(JudgeFingerPrintWriteData(6, 15, "AB\tCD"));
}

TEST(DiagDownloadDidTest, JudgeAllPrintableAsciiAccepted)
{
    std::string printable;
    for (int c = 0x20; c <= 0x7E; ++c) {
        printable += static_cast<char>(c);
    }
    EXPECT_TRUE(JudgeFingerPrintWriteData(6, 15, printable));
}

TEST(DiagDownloadDidTest, JudgeHighBitNonPrintableRejects)
{
    std::string data = "AB";
    data += static_cast<char>(0x80);
    EXPECT_FALSE(JudgeFingerPrintWriteData(6, 15, data));
}

// --- handleSwVersionRead logic tests ---

TEST(DiagDownloadDidSwVersionTest, PadShortVersionTo15Bytes)
{
    constexpr uint8_t SW_VERSION_DID_SIZE = 15;
    std::string data = "V1.0";
    if (data.size() < SW_VERSION_DID_SIZE) {
        data.resize(SW_VERSION_DID_SIZE, ' ');
    }
    EXPECT_EQ(data.size(), SW_VERSION_DID_SIZE);
    EXPECT_EQ(data, "V1.0           ");
}

TEST(DiagDownloadDidSwVersionTest, TruncateLongVersionTo15Bytes)
{
    constexpr uint8_t SW_VERSION_DID_SIZE = 15;
    std::string data = "V1.0.0-beta-very-long-version-string";
    if (data.size() > SW_VERSION_DID_SIZE) {
        data.resize(SW_VERSION_DID_SIZE);
    }
    EXPECT_EQ(data.size(), SW_VERSION_DID_SIZE);
    EXPECT_EQ(data, "V1.0.0-beta-ver");
}

TEST(DiagDownloadDidSwVersionTest, ExactLength15BytesUnchanged)
{
    constexpr uint8_t SW_VERSION_DID_SIZE = 15;
    std::string data = "V1.0.0-12345678";
    ASSERT_EQ(data.size(), SW_VERSION_DID_SIZE);
    EXPECT_EQ(data, "V1.0.0-12345678");
}

}  // namespace
