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
/// @brief     Unit test  for Encoder class
/// @author    VRTE security team
/// @copyright 2022
///

#include "CryptoLog.hpp"
#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <utility>

#include "MockDerEncoder.hpp"
#include "importfmt_xaap/Encoder.hpp"

namespace svc
{
namespace crypto
{
namespace config
{
namespace test
{
using ::testing::Return;
using namespace svc::crypto::importfmt::der::ut;

/// @brief Unit Test of class Encoder
///
/// @defgroup Encoder_Unit_Test Encoder Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: Encoder Unit Test
///      :id: TS_UNIT_ENCODER
///      :status: accepted
///      :tests:
///      :tags:
///      :  test_equi_class,
///      :  test_boundary
///      :satisfied_by: UT_TESTFILE_ENCODER
///
///      **Test Scope**
///
///      | Verify the behaviour of Encoder. This tests all elements and methods of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class Encoder.
///
/// @endverbatim
class ImportfmtEncoder : public ::testing::Test
{
public:
    importfmt::Format fmt{};
    ara::core::Array<uint8_t, 4096> encodedBuf{};
    size_t encodingLength = 0;
    ImportfmtEncoder()
    {
        p_mockDerEncoder = new MockDerEncoder;
    }
    ~ImportfmtEncoder() override
    {
        delete p_mockDerEncoder;
    }
};

TEST_F(ImportfmtEncoder, UnsupportedEncoding)
{
    fmt.encoding =
        static_cast<importfmt::Encoding>(static_cast<uint32_t>(importfmt::Encoding::custom) + 1);

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

// The user input mObjectSize will be unused and will be reserved for future use
// mObjectSize will be same as payloadsize
/*
TEST_F(ImportfmtEncoder, nonMatchingPayload)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 100;

    auto ret = importfmt::encoder::Encode(
        fmt,
        encodedBuf,
        encodingLength);

    ASSERT_FALSE(ret);
}
*/

TEST_F(ImportfmtEncoder, EncodeFailurewithSeqBegin)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithMetaVersionFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithCOIUDMSFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectFirst)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithCOIUDLSFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectSecond)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithVersionStampFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    auto& expectthird = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectSecond)
                            .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectthird)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithObjectSizeFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    auto& expectthird = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectSecond)
                            .WillOnce(Return(true));
    auto& expectfourth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectthird)
                             .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectfourth)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithObjectTypeFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    auto& expectthird = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectSecond)
                            .WillOnce(Return(true));
    auto& expectfourth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectthird)
                             .WillOnce(Return(true));
    auto& expectfifth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfourth)
                            .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectfifth)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithAlgIdFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    auto& expectthird = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectSecond)
                            .WillOnce(Return(true));
    auto& expectfourth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectthird)
                             .WillOnce(Return(true));
    auto& expectfifth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfourth)
                            .WillOnce(Return(true));
    auto& expectsixth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfifth)
                            .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectsixth)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithContentAllowedUsageFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    auto& expectthird = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectSecond)
                            .WillOnce(Return(true));
    auto& expectfourth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectthird)
                             .WillOnce(Return(true));
    auto& expectfifth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfourth)
                            .WillOnce(Return(true));
    auto& expectsixth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfifth)
                            .WillOnce(Return(true));
    auto& expectseventh = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                              .Times(1)
                              .After(expectsixth)
                              .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expectseventh)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithObjectEncodingFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    auto& expectFirst =
        EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(1).WillOnce(Return(true));
    auto& expectSecond = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectFirst)
                             .WillOnce(Return(true));
    auto& expectthird = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectSecond)
                            .WillOnce(Return(true));
    auto& expectfourth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectthird)
                             .WillOnce(Return(true));
    auto& expectfifth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfourth)
                            .WillOnce(Return(true));
    auto& expectsixth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                            .Times(1)
                            .After(expectfifth)
                            .WillOnce(Return(true));
    auto& expectseventh = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                              .Times(1)
                              .After(expectsixth)
                              .WillOnce(Return(true));
    auto& expecteighth = EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
                             .Times(1)
                             .After(expectseventh)
                             .WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger)
        .Times(1)
        .After(expecteighth)
        .WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithPutBooleanFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(9).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutBoolean).Times(1).WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithPutOctetStringFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(9).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutBoolean).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutOctetString).Times(1).WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithSequenceEndFailure)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(9).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutBoolean).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutOctetString).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, SequenceEnd()).Times(1).WillOnce(Return(false));

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtEncoder, EncodeFailurewithLengthSucess)
{
    fmt.encoding = importfmt::Encoding::raw;
    fmt.payloadSize = 10;
    fmt.contentProps.mObjectSize = 10;

    EXPECT_CALL(*p_mockDerEncoder, SequenceBegin()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutUnsignedInteger).Times(9).WillRepeatedly(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutBoolean).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, PutOctetString).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, SequenceEnd()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(*p_mockDerEncoder, Length()).Times(1);

    auto ret = importfmt::encoder::Encode(fmt, encodedBuf, encodingLength);

    ASSERT_TRUE(ret);
}

} // namespace test
} // namespace config
} // namespace crypto
} // namespace svc
