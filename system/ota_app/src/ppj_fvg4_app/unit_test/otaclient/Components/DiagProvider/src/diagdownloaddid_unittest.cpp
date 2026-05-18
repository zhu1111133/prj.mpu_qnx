#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagdownloaddid.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagDownloadDidTest : public ::testing::Test {
protected:
    void SetUp() override {
        OtaPersistence::resetOverrides();
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_did = std::make_shared<DiagDownloadDid>(*m_paraRef, ara::core::InstanceSpecifier{"DiagDid"}, m_provider);
    }
    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    std::shared_ptr<DiagDownloadDid> m_did;
};

// ── Constructor ──

TEST_F(DiagDownloadDidTest, Constructor_CreatesValidDidHandler) {
    ASSERT_NE(m_did, nullptr);
    EXPECT_NE(m_did->m_providerPtr, nullptr);
}

// ── Read: DID_SOFTWARE_FINGERPRINT (0xF184) ──

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_DecodesEncodedFingerprintPayload) {
    const String encodedFingerprint{"0Aa1Bb2Cc3Dd4Ee5Ff09"};
    const std::vector<uint8_t> expectedPayload{0x0A, 0xA1, 0xBB, 0x2C, 0xC3, 0xDD, 0x4E, 0xE5, 0xFF, 0x09};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, encodedFingerprint);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    ASSERT_TRUE(result.HasValue());

    auto output = result.Value();
    EXPECT_EQ(output.responseData.size(), expectedPayload.size());
    EXPECT_EQ(std::vector<uint8_t>(output.responseData.begin(), output.responseData.end()), expectedPayload);
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_InvalidEncodedFingerprintPayloadReturnsError) {
    const String invalidEncodedFingerprint{"001122334455667788G0"};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, invalidEncodedFingerprint);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    EXPECT_FALSE(result.HasValue());
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_InvalidLowNibbleEncodedFingerprintReturnsError) {
    const String invalidLowNibbleFingerprint{"0011223344556677880G"};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, invalidLowNibbleFingerprint);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    EXPECT_FALSE(result.HasValue());
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_EvenButWrongLengthEncodedFingerprintReturnsError) {
    const String wrongLengthEncodedFingerprint{"001122334455667788"};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, wrongLengthEncodedFingerprint);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    EXPECT_FALSE(result.HasValue());
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_OddLengthReturnsFalse) {
    // 19 chars (odd): IsEncodedFingerprintPayload non-empty=TRUE && even=FALSE → MCDC line 100
    const String oddHex{"0Aa1Bb2Cc3Dd4Ee5Ff0"};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, oddHex);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    EXPECT_FALSE(result.HasValue());
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_CharBelowDigitReturnsFalse) {
    // Space (0x20 < '0'): DecodeHexNibble uch>=kDigit0 FALSE → MCDC line 125
    // Also uch>=kUpperA FALSE (0x20 < 'A') → MCDC line 130
    const String spaceHex{" 0a1Bb2Cc3Dd4Ee5Ff09"};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, spaceHex);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    EXPECT_FALSE(result.HasValue());
}

TEST_F(DiagDownloadDidTest, Read_SoftwareFingerprint_CharAboveLowHexReturnsFalse) {
    // 'g' (0x67 > 'f'): DecodeHexNibble uch>=kLowerA TRUE && uch<=kLowerF FALSE → MCDC line 135
    const String gHex{"g0a1Bb2Cc3Dd4Ee5Ff09"};
    OtaPersistence::setFingerprintData(m_paraRef->persistence, gHex);

    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SOFTWARE_FINGERPRINT, meta, cancel);

    auto result = f.GetResult();
    EXPECT_FALSE(result.HasValue());
}

// ── Read: DID_SW_VERSION (0x198D) ──

TEST_F(DiagDownloadDidTest, Read_SwVersion_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_SW_VERSION, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Read: DID_CURRENT_RUNNING_PATITION_INFO (0xF0F0) ──

TEST_F(DiagDownloadDidTest, Read_CurrentRunningPartitionInfo_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_CURRENT_RUNNING_PATITION_INFO, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Read: DID_NUMBER_OF_PROGRAM_ATTEMPTS (0xF0F1) ──

TEST_F(DiagDownloadDidTest, Read_ProgramAttempts_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_NUMBER_OF_PROGRAM_ATTEMPTS, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Read: DID_INSTALLATION_PROGRESS (0xF0F2) ──

TEST_F(DiagDownloadDidTest, Read_InstallationProgress_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_INSTALLATION_PROGRESS, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Read: DID_NUMBER_OF_PROGRAM_SUCCESS (0xF0F3) ──

TEST_F(DiagDownloadDidTest, Read_ProgramSuccess_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_NUMBER_OF_PROGRAM_SUCCESS, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Read: DID_HASH_VALUE (0xF0F4) ──

TEST_F(DiagDownloadDidTest, Read_HashValue_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(DID_HASH_VALUE, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Read: unknown DID ──

TEST_F(DiagDownloadDidTest, Read_UnknownDid_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(0xFFFF, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadDidTest, Read_UnknownDid_Zero_ReturnsValidFuture) {
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Read(0x0000, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Write: DID_SOFTWARE_FINGERPRINT ──

TEST_F(DiagDownloadDidTest, Write_SoftwareFingerprint_ReturnsValidFuture) {
    std::vector<uint8_t> payload(10, 0x41);
    ara::core::Span<const uint8_t> span(payload);
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Write(DID_SOFTWARE_FINGERPRINT, span, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadDidTest, Write_SoftwareFingerprint_EmptyPayload) {
    std::vector<uint8_t> payload;
    ara::core::Span<const uint8_t> span(payload);
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Write(DID_SOFTWARE_FINGERPRINT, span, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadDidTest, Write_SoftwareFingerprint_PartialSerialData_CoversInnerLoop) {
    // payload: supplierId=0x01, year=0x19, month=0x06(valid), day=0x0F(valid), serial='A'
    // data.size()==1 (<6): inner loop at line 683 executes with data[0]='A'
    std::vector<uint8_t> payload{0x01, 0x19, 0x06, 0x0F, 'A'};
    ara::core::Span<const uint8_t> span(payload);
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Write(DID_SOFTWARE_FINGERPRINT, span, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

TEST_F(DiagDownloadDidTest, Write_SoftwareFingerprint_FullSerialData_CoversElseBranch) {
    // payload: supplierId=0x01, year=0x19, month=6, day=15, serial='A'-'F'(6 bytes)
    // data.size()==6 (>=6): covers else branch; month=6,day=15 valid, serial printable
    std::vector<uint8_t> payload{0x01, 0x19, 0x06, 0x0F, 'A', 'B', 'C', 'D', 'E', 'F'};
    ara::core::Span<const uint8_t> span(payload);
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Write(DID_SOFTWARE_FINGERPRINT, span, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── Write: unknown DID ──

TEST_F(DiagDownloadDidTest, Write_UnknownDid_ReturnsValidFuture) {
    std::vector<uint8_t> payload{0x01, 0x02};
    ara::core::Span<const uint8_t> span(payload);
    ara::diag::MetaInfo meta;
    ara::diag::CancellationHandler cancel;
    auto f = m_did->Write(0xFFFF, span, meta, cancel);
    EXPECT_NO_THROW(f.get());
}

// ── handleFingerPrintReadData ──

TEST_F(DiagDownloadDidTest, HandleFingerPrintReadData_AllZeroGetDefaults) {
    UInt8 year = 0, month = 0, day = 0;
    String data;
    m_did->handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, UDS_F184CMD_YEARS_DEFAULT_VALUE);
    EXPECT_EQ(month, UDS_F184CMD_MONTHS_DEFAULT_VALUE);
    EXPECT_EQ(day, UDS_F184CMD_DAYS_DEFAULT_VALUE);
    EXPECT_EQ(data.size(), static_cast<size_t>(UDS_F184CMD_FINGERPRINT_TOTAL_LEN));
}

TEST_F(DiagDownloadDidTest, HandleFingerPrintReadData_NonZeroUnchanged) {
    UInt8 year = 25, month = 12, day = 31;
    String data = "0123456789";
    m_did->handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, 25);
    EXPECT_EQ(month, 12);
    EXPECT_EQ(day, 31);
    EXPECT_EQ(data, "0123456789");
}

TEST_F(DiagDownloadDidTest, HandleFingerPrintReadData_ZeroYearOnly) {
    UInt8 year = 0, month = 5, day = 15;
    String data = "abcdefghij";
    m_did->handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(year, UDS_F184CMD_YEARS_DEFAULT_VALUE);
    EXPECT_EQ(month, 5);
    EXPECT_EQ(day, 15);
    EXPECT_EQ(data, "abcdefghij");
}

TEST_F(DiagDownloadDidTest, HandleFingerPrintReadData_EmptyDataFilled) {
    UInt8 year = 24, month = 6, day = 15;
    String data;
    m_did->handleFingerPrintReadData(year, month, day, data);
    EXPECT_EQ(data.size(), static_cast<size_t>(UDS_F184CMD_FINGERPRINT_TOTAL_LEN));
    for (size_t i = 0; i < data.size(); ++i) {
        EXPECT_EQ(data[i], '\0');
    }
}

// ── JudgeFingerPrintWriteData: valid data ──

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_ValidData_ReturnsTrue) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "ABCDEF"));
}

// ── JudgeFingerPrintWriteData: invalid month ──

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_MonthBelowMin_ReturnsFalse) {
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(0, 15, "ABCDEF"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_MonthAboveMax_ReturnsFalse) {
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(13, 15, "ABCDEF"));
}

// ── JudgeFingerPrintWriteData: invalid day ──

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_DayBelowMin_ReturnsFalse) {
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(6, 0, "ABCDEF"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_DayAboveMax_ReturnsFalse) {
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(6, 32, "ABCDEF"));
}

// ── JudgeFingerPrintWriteData: non-printable char ──

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_NonPrintableChar_ReturnsFalse) {
    std::string badData = "AB\x01" "CD";
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(6, 15, badData));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_HighBitNonPrintable_ReturnsFalse) {
    std::string data = "AB";
    data += static_cast<char>(0x80);
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(6, 15, data));
}

// ── JudgeFingerPrintWriteData: boundary & additional ──

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_BoundaryMonthJanuary) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(1, 15, "ABCDEF"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_BoundaryMonthDecember) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(12, 15, "ABCDEF"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_BoundaryDayFirst) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 1, "ABCDEF"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_BoundaryDayLast) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 31, "ABCDEF"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_EmptyData_ReturnsFalse) {
    EXPECT_FALSE(m_did->JudgeFingerPrintWriteData(6, 15, ""));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_SpacesAccepted) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "AB CD "));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_TabAccepted) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "AB\tCD"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_OtherWhitespaceAccepted) {
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "AB\nCD"));
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "AB\vCD"));
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "AB\fCD"));
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, "AB\rCD"));
}

TEST_F(DiagDownloadDidTest, JudgeFingerPrint_AllPrintableAscii) {
    std::string printable;
    for (int c = 0x20; c <= 0x7E; ++c) {
        printable += static_cast<char>(c);
    }
    EXPECT_TRUE(m_did->JudgeFingerPrintWriteData(6, 15, printable));
}
