//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for xaap importformace Decoder class
/// @author    VRTE security team
/// @copyright 2021
///

#include <type_traits>
#include <utility>

#include <gtest/gtest.h>

#include "MockDerDecoder.hpp"
#include "importfmt_xaap/Decoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace der
{
namespace test
{
extern MockDerDecoder* p_mockDerDecoder;
} // namespace test
} // namespace der

namespace test
{
using namespace testing;
using namespace der::test;

class ImportfmtDecoder : public Test
{
protected:
    ImportfmtDecoder()
    {
        p_mockDerDecoder = new MockDerDecoder;

        dummyImportFormatStruct.contentProps.mObjectUid.mGeneratorUid.mQwordMs = 123;
        dummyImportFormatStruct.contentProps.mObjectUid.mGeneratorUid.mQwordLs = 456;
        dummyImportFormatStruct.contentProps.mObjectUid.mVersionStamp = 789;
        dummyImportFormatStruct.contentProps.mAlgId = 123;
        dummyImportFormatStruct.contentProps.mObjectSize = 456;
        dummyImportFormatStruct.contentProps.mContentAllowedUsage = 789;
        dummyImportFormatStruct.contentProps.mObjectType =
            ara::crypto::CryptoObjectType::kSymmetricKey;
        dummyImportFormatStruct.encoding = Encoding::raw;
        dummyImportFormatStruct.isSession = true;
        dummyImportFormatStruct.isExportable = true;
        dummyImportFormatStruct.payload = dummyBuffer;
        dummyImportFormatStruct.payloadSize = 456;
    }

    ~ImportfmtDecoder()
    {
        delete p_mockDerDecoder;
    }

    void setupExpectationsForParsingSequence(const std::string& specialCondition = "")
    {
        InSequence seq;
        EXPECT_CALL(*p_mockDerDecoder, ctor(dummyBuffer, sizeof(dummyBuffer))).WillOnce(Return());
        if (!setupExpectationsForRootSequenceTag(specialCondition))
            return;
        if (!setupExpectationsForImportFmtVersion(specialCondition))
            return;
        if (!setupExpectationsForCOUIDMS(specialCondition))
            return;
        if (!setupExpectationsForCOUIDLS(specialCondition))
            return;
        if (!setupExpectationsForCOUIDVersionStamp(specialCondition))
            return;
        if (!setupExpectationsForObjectSize(specialCondition))
            return;
        if (!setupExpectationsForObjectType(specialCondition))
            return;
        if (!setupExpectationsForAlgId(specialCondition))
            return;
        if (!setupExpectationsForAllowedUsage(specialCondition))
            return;
        if (!setupExpectationsForEncoding(specialCondition))
            return;
        if (!setupExpectationsForSessionFlag(specialCondition))
            return;
        if (!setupExpectationsForPayload(specialCondition))
            return;
    }

    Format dummyImportFormatStruct = {};
    std::uint8_t dummyBuffer[3] = {0x01, 0x02, 0x03};

private:
    bool setupExpectationsForRootSequenceTag(const std::string& specialCondition = "")
    {
        if (specialCondition == "FailAt_ExpectTag_RootSequence")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(der::kSequenceTag)).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(der::kSequenceTag)).WillOnce(Return(true));
        if (specialCondition == "FailAt_GetLength_RootSequence")
        {
            EXPECT_CALL(*p_mockDerDecoder, getLength).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getLength).WillOnce(Return(true));
        return true;
    }

    bool setupExpectationsForImportFmtVersion(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x81U;
        if (specialCondition == "FailAt_ExpectTag_ImportFmtVersion")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_ImportFmtVersion")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        else if (specialCondition == "ImportFmtVersionNotMatching")
        {
            auto inValidVersion = kImporterVersion + 1;
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(inValidVersion), Return(true)));
            return false;
        }
        else
        {
            auto validVersion = kImporterVersion;
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(validVersion), Return(true)));
        }
        return true;
    }

    bool setupExpectationsForCOUIDMS(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x82U;
        if (specialCondition == "FailAt_ExpectTag_COUID_MS")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_COUID_MS")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
            .WillOnce(
                DoAll(SetArgReferee<0>(
                          dummyImportFormatStruct.contentProps.mObjectUid.mGeneratorUid.mQwordMs),
                      Return(true)));
        return true;
    }

    bool setupExpectationsForCOUIDLS(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x83U;
        if (specialCondition == "FailAt_ExpectTag_COUID_LS")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_COUID_LS")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
            .WillOnce(
                DoAll(SetArgReferee<0>(
                          dummyImportFormatStruct.contentProps.mObjectUid.mGeneratorUid.mQwordLs),
                      Return(true)));
        return true;
    }

    bool setupExpectationsForCOUIDVersionStamp(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x84U;
        if (specialCondition == "FailAt_ExpectTag_COUID_VersionStamp")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_COUID_VersionStamp")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
            .WillOnce(DoAll(
                SetArgReferee<0>(dummyImportFormatStruct.contentProps.mObjectUid.mVersionStamp),
                Return(true)));
        return true;
    }

    bool setupExpectationsForObjectSize(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x85U;
        if (specialCondition == "FailAt_ExpectTag_ObjectSize")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_ObjectSize")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        if (specialCondition == "ObjectSizeZero")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(0), Return(true)));
        }
        else
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(dummyImportFormatStruct.contentProps.mObjectSize),
                                Return(true)));
        }
        return true;
    }

    bool setupExpectationsForObjectType(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x86U;
        if (specialCondition == "FailAt_ExpectTag_ObjectType")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_ObjectType")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        if (specialCondition == "UndefinedCryptoObjectType")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(static_cast<std::uint64_t>(
                                    ara::crypto::CryptoObjectType::kUndefined)),
                                Return(true)));
        }
        else
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(static_cast<std::uint64_t>(
                                    dummyImportFormatStruct.contentProps.mObjectType)),
                                Return(true)));
        }
        return true;
    }

    bool setupExpectationsForAlgId(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x87U;
        if (specialCondition == "FailAt_ExpectTag_AlgId")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_AlgId")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
            .WillOnce(
                DoAll(SetArgReferee<0>(dummyImportFormatStruct.contentProps.mAlgId), Return(true)));
        return true;
    }

    bool setupExpectationsForAllowedUsage(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x88U;
        if (specialCondition == "FailAt_ExpectTag_AllowedUsage")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_AllowedUsage")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
            .WillOnce(
                DoAll(SetArgReferee<0>(dummyImportFormatStruct.contentProps.mContentAllowedUsage),
                      Return(true)));
        return true;
    }

    bool setupExpectationsForEncoding(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x89U;
        if (specialCondition == "FailAt_ExpectTag_Encoding")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_Encoding")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger).WillOnce(Return(false));
            return false;
        }
        if (specialCondition == "UnsupportedEncoding")
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(SetArgReferee<0>(static_cast<std::uint64_t>(Encoding::der)),
                                Return(true)));
        }
        else
        {
            EXPECT_CALL(*p_mockDerDecoder, getUnsignedInteger)
                .WillOnce(DoAll(
                    SetArgReferee<0>(static_cast<std::uint64_t>(dummyImportFormatStruct.encoding)),
                    Return(true)));
        }
        return true;
    }

    bool setupExpectationsForSessionFlag(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x8AU;
        if (specialCondition == "FailAt_ExpectTag_SessionFlag")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_SessionFlag")
        {
            EXPECT_CALL(*p_mockDerDecoder, getBoolean).WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, getBoolean)
            .WillOnce(DoAll(SetArgReferee<0>(dummyImportFormatStruct.isSession), Return(true)));
        return true;
    }

    bool setupExpectationsForPayload(const std::string& specialCondition = "")
    {
        const std::uint8_t exptectedContextSpecificTag = 0x8BU;
        if (specialCondition == "UnsupportedEncoding" ||
            specialCondition == "UndefinedCryptoObjectType" || specialCondition == "ObjectSizeZero")
        {
            return false;
        }

        if (specialCondition == "FailAt_ExpectTag_Payload")
        {
            EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
                .WillOnce(Return(false));
            return false;
        }
        EXPECT_CALL(*p_mockDerDecoder, expectTag(exptectedContextSpecificTag))
            .WillOnce(Return(true));
        if (specialCondition == "FailAt_GetValue_Payload")
        {
            EXPECT_CALL(*p_mockDerDecoder, getOctetString).WillOnce(Return(false));
            return false;
        }
        if (specialCondition == "PayLoadSizeNotMatchingObjectSize")
        {
            EXPECT_CALL(*p_mockDerDecoder, getOctetString)
                .WillOnce(DoAll(SetArgReferee<0>(dummyImportFormatStruct.payload),
                                SetArgReferee<1>(dummyImportFormatStruct.payloadSize + 1),
                                Return(true)));
        }
        else
        {
            EXPECT_CALL(*p_mockDerDecoder, getOctetString)
                .WillOnce(DoAll(SetArgReferee<0>(dummyImportFormatStruct.payload),
                                SetArgReferee<1>(dummyImportFormatStruct.payloadSize),
                                Return(true)));
        }
        return true;
    }
};

TEST_F(ImportfmtDecoder, Decode_Success)
{
    setupExpectationsForParsingSequence();

    Format outFormat = {};
    Decoder decoder(dummyBuffer, sizeof(dummyBuffer));
    auto res = decoder.Decode(outFormat);

    ASSERT_TRUE(res);

    Format expectedFormat = dummyImportFormatStruct;
    ASSERT_EQ(expectedFormat.contentProps, outFormat.contentProps);
    ASSERT_EQ(expectedFormat.encoding, outFormat.encoding);
    ASSERT_EQ(expectedFormat.isSession, outFormat.isSession);
    ASSERT_EQ(expectedFormat.isExportable, outFormat.isExportable);
    ASSERT_EQ(expectedFormat.payload, outFormat.payload);
    ASSERT_EQ(expectedFormat.payloadSize, outFormat.payloadSize);
}

class ImportfmtDecoderParsingFailures :
    public ImportfmtDecoder,
    public WithParamInterface<std::string>
{
};

TEST_P(ImportfmtDecoderParsingFailures, WithCondition)
{
    std::string condition = GetParam();
    setupExpectationsForParsingSequence(condition);

    Format outFormat = {};
    Decoder decoder(dummyBuffer, sizeof(dummyBuffer));
    auto res = decoder.Decode(outFormat);

    ASSERT_FALSE(res);
}

INSTANTIATE_TEST_CASE_P(Decoder_UT,
                        ImportfmtDecoderParsingFailures,
                        Values("FailAt_ExpectTag_RootSequence",
                               "FailAt_GetLength_RootSequence",
                               "FailAt_ExpectTag_ImportFmtVersion",
                               "FailAt_GetValue_ImportFmtVersion",
                               "FailAt_ExpectTag_COUID_MS",
                               "FailAt_GetValue_COUID_MS",
                               "FailAt_ExpectTag_COUID_LS",
                               "FailAt_GetValue_COUID_LS",
                               "FailAt_ExpectTag_COUID_VersionStamp",
                               "FailAt_GetValue_COUID_VersionStamp",
                               "FailAt_ExpectTag_ObjectSize",
                               "FailAt_GetValue_ObjectSize",
                               "FailAt_ExpectTag_ObjectType",
                               "FailAt_GetValue_ObjectType",
                               "FailAt_ExpectTag_AlgId",
                               "FailAt_GetValue_AlgId",
                               "FailAt_ExpectTag_AllowedUsage",
                               "FailAt_GetValue_AllowedUsage",
                               "FailAt_ExpectTag_Encoding",
                               "FailAt_GetValue_Encoding",
                               "FailAt_ExpectTag_SessionFlag",
                               "FailAt_GetValue_SessionFlag",
                               "FailAt_ExpectTag_Payload",
                               "FailAt_GetValue_Payload",
                               "UnsupportedEncoding",
                               "PayLoadSizeNotMatchingObjectSize",
                               "UndefinedCryptoObjectType",
                               "ObjectSizeZero",
                               "ImportFmtVersionNotMatching"),
                        [](const TestParamInfo<ImportfmtDecoderParsingFailures::ParamType>& info) {
                            return info.param;
                        });

} // namespace test
} // namespace importfmt
} // namespace crypto
} // namespace svc
