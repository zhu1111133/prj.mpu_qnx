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

#include "CryptoLog.hpp"
#include "gmock/gmock.h"
#include <gtest/gtest.h>
#include <type_traits>
#include <utility>

#include "MockDerDecoder.hpp"
#include "importfmt_xaap/Decoder.hpp"

namespace svc
{
namespace crypto
{
namespace importfmt
{
namespace test
{
using namespace testing;

using namespace importfmt::der::test;
using namespace importfmt;
/// @brief Unit Test of class Decoder
///
/// @defgroup Decoder_Unit_Test Decoder Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: DEcoder Unit Test
///      :id: TS_UNIT_DECODER
///      :status: accepted
///      :tests:
///      :tags:
///      :  test_equi_class,
///      :  test_boundary
///      :satisfied_by: UT_TESTFILE_DECODER
///
///      **Test Scope**
///
///      | Verify the behaviour of Decoder. This tests all elements and methods of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class Decoder.
///
/// @endverbatim

class ImportfmtDecoder : public testing::Test
{
public:
    importfmt::Format fmt;
    NiceMock<MockDerDecoder> mDerMock;

    ImportfmtDecoder() = default;
};

TEST_F(ImportfmtDecoder, Decode_Success)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));

    int callCountGetOctetString = 0;
    EXPECT_CALL(mDerMock, getOctetString)
        .WillRepeatedly(
            Invoke([&callCountGetOctetString](const std::uint8_t*& addr, size_t& size) -> bool {
                callCountGetOctetString++;

                if (callCountGetOctetString == 1)
                {
                    size = 500;
                }

                return true;
            }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_TRUE(ret);
}

TEST_F(ImportfmtDecoder, Decode_Success_LegacyVersion)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion_legacy;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));

    int callCountGetOctetString = 0;
    EXPECT_CALL(mDerMock, getOctetString)
        .WillRepeatedly(
            Invoke([&callCountGetOctetString](const std::uint8_t*& addr, size_t& size) -> bool {
                callCountGetOctetString++;

                if (callCountGetOctetString == 1)
                {
                    size = 500;
                }

                return true;
            }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_TRUE(ret);
}

TEST_F(ImportfmtDecoder, Decode_expectTagFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(false));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_getLengthFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(false));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_getUnsignedIntegerFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseUnsignedIntegerFail_expectTag)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    EXPECT_CALL(mDerMock, expectTag(asn1::tag::kClassContextSpecific + 1U)).WillOnce(Return(false));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseBooleanFail_expectTag)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, expectTag(asn1::tag::kClassContextSpecific + 10U))
        .WillOnce(Return(false));
    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseOctetFail_expectTag)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 1;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));

    EXPECT_CALL(mDerMock, expectTag(asn1::tag::kClassContextSpecific + 11U))
        .WillOnce(Return(false));

    int callCountGetOctetString = 0;
    EXPECT_CALL(mDerMock, getOctetString)
        .WillRepeatedly(
            Invoke([&callCountGetOctetString](const std::uint8_t*& addr, size_t& size) -> bool {
                callCountGetOctetString++;

                if (callCountGetOctetString == 1)
                {
                    size = 1;
                }

                return true;
            }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_getBooleanFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(false));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_getOctetStringFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 500;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getOctetString).WillRepeatedly(Return(false));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_metaDataVersionFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = 2;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseMetaDataVersionFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseObjectUidFail_mQwordMs)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = 0;
            }
            else
            {
                value = 1;
            }
            if (callCountGetUnsignedInteger == 2)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseObjectUidFail_mQwordLs)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = 0;
            }
            else
            {
                value = 1;
            }
            if (callCountGetUnsignedInteger == 3)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseObjectUidFail_mVersionStamp)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = 0;
            }
            else
            {
                value = 1;
            }
            if (callCountGetUnsignedInteger == 4)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseObjectSizeFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;
            value = 0;
            if (callCountGetUnsignedInteger == 5)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

// The user input mObjectSize will be unused and will be reserved for future use
// mObjectSize will be same as payloadsize
/*
TEST_F(ImportfmtDecoder, Decode_objectSizeFail_isZero)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([](std::uint64_t& value) -> bool {
            value = 0;

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}
*/
TEST_F(ImportfmtDecoder, Decode_objectTypeFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 5)
            {
                value = 1;
            }
            else
            {
                value = 0;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseObjectTypeFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;
            if ((callCountGetUnsignedInteger == 5) || (callCountGetUnsignedInteger == 6))
            {
                value = 1;
            }
            else
            {
                value = 0;
            }
            if (callCountGetUnsignedInteger == 6)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseAlglgIdFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if ((callCountGetUnsignedInteger == 5) || (callCountGetUnsignedInteger == 6))
            {
                value = 1;
            }
            else
            {
                value = 0;
            }
            if (callCountGetUnsignedInteger == 7)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_allowedUsageFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if ((callCountGetUnsignedInteger == 5) || (callCountGetUnsignedInteger == 6))
            {
                value = 1;
            }
            else
            {
                value = 0;
            }
            if (callCountGetUnsignedInteger == 8)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_encodingFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::der;
            }
            else
            {
                value = 1;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_encodingFail_valueGreaterThanCustom)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)4;
            }
            else
            {
                value = 1;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

TEST_F(ImportfmtDecoder, Decode_parseEncodingFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::der;
            }
            else
            {
                value = 1;
            }
            if (callCountGetUnsignedInteger == 9)
            {
                return false;
            }

            return true;
        }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

// The user input mObjectSize will be unused and will be reserved for future use
// mObjectSize will be same as payloadsize
/*
TEST_F(ImportfmtDecoder, Decode_payloadFail)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 5)
            {
                value = 1;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 23;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getOctetString).WillRepeatedly(Return(true));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}
*/

TEST_F(ImportfmtDecoder, Decode_payloadFail_IsZero)
{
    EXPECT_CALL(mDerMock, expectTag).WillRepeatedly(Return(true));
    EXPECT_CALL(mDerMock, getLength).WillRepeatedly(Return(true));

    int callCountGetUnsignedInteger = 0;
    EXPECT_CALL(mDerMock, getUnsignedInteger)
        .WillRepeatedly(Invoke([&callCountGetUnsignedInteger](std::uint64_t& value) -> bool {
            callCountGetUnsignedInteger++;

            if (callCountGetUnsignedInteger == 1)
            {
                value = kImporterVersion;
            }
            else if (callCountGetUnsignedInteger == 9)
            {
                value = (uint64_t)Encoding::raw;
            }
            else
            {
                value = 1;
            }

            return true;
        }));

    EXPECT_CALL(mDerMock, getBoolean).WillRepeatedly(Return(true));

    int callCountGetOctetString = 0;
    EXPECT_CALL(mDerMock, getOctetString)
        .WillRepeatedly(
            Invoke([&callCountGetOctetString](const std::uint8_t*& addr, size_t& size) -> bool {
                callCountGetOctetString++;

                if (callCountGetOctetString == 1)
                {
                    size = 0;
                }

                return true;
            }));

    std::vector<uint8_t> buf{0x01};
    importfmt::Decoder decoder{buf.data(), buf.size()};

    importfmt::Format fmt;
    auto ret = decoder.Decode(fmt);

    ASSERT_FALSE(ret);
}

} // namespace test
} // namespace importfmt
} // namespace crypto
} // namespace svc
