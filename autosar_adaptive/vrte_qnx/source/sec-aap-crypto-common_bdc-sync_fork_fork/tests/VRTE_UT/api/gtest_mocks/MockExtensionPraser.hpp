//=====================================================================================
//// C O P Y R I G H T
////-------------------------------------------------------------------------------------
//// © 2024 Robert Bosch GmbH/ETAS GmbH
////
//// The reproduction, distribution and utilization of this file as
//// well as the communication of its contents to others without express
//// authorization is prohibited. Offenders will be held liable for the
//// payment of damages. All rights reserved in the event of the grant
//// of a patent, utility model or design.
////=====================================================================================
//
#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKHASHFUNCTIONCTX_HPP_
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_MOCKHASHFUNCTIONCTX_HPP_

#include "gmock/gmock.h"

#include "StubX509CustomExtensionParserTestImpl.hpp"

using namespace ::testing;

namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
class MockX509CustomExtensionsParser
{
public:
    static MockX509CustomExtensionsParser* MockX509CustomExtensionsParserPtr;
    MockX509CustomExtensionsParser()
    {
        MockX509CustomExtensionsParserPtr = this;
    }

    ~MockX509CustomExtensionsParser()
    {
        MockX509CustomExtensionsParserPtr = nullptr;
    }

    MOCK_METHOD(ara::core::Result<void>, OnSequenceStart, ());
    MOCK_METHOD(ara::core::Result<void>, OnSequenceEnd, ());
    MOCK_METHOD(ara::core::Result<void>, OnSetStart, ());
    MOCK_METHOD(ara::core::Result<void>, OnSetEnd, ());

    MOCK_METHOD(ara::core::Result<void>, OnBool, (bool parsed_bool));
    MOCK_METHOD(ara::core::Result<void>,
                OnInteger,
                (ara::crypto::x509::X509CustomExtensionsParser::Integer parsed_integer));
    MOCK_METHOD(ara::core::Result<void>,
                OnBitString,
                (ara::crypto::x509::X509CustomExtensionsParser::BitString parsed_bit_string));
    MOCK_METHOD(ara::core::Result<void>,
                OnOctetString,
                (ara::crypto::x509::X509CustomExtensionsParser::OctetString parsed_octet_string));

    MOCK_METHOD(ara::core::Result<void>, OnNull, ());
    MOCK_METHOD(ara::core::Result<void>,
                OnOid,
                (ara::crypto::x509::X509CustomExtensionsParser::Oid parsed_oid));
    MOCK_METHOD(
        ara::core::Result<void>,
        OnPrintableString,
        (ara::crypto::x509::X509CustomExtensionsParser::PrintableString parsed_printable_string));
    MOCK_METHOD(ara::core::Result<void>,
                OnIa5String,
                (ara::crypto::x509::X509CustomExtensionsParser::Ia5String parsed_ia5_string));
    MOCK_METHOD(
        ara::core::Result<void>,
        OnGeneralizedTime,
        (ara::crypto::x509::X509CustomExtensionsParser::GeneralizedTime parsed_generalized_time));
    MOCK_METHOD(ara::core::Result<void>,
                OnUtcTime,
                (ara::crypto::x509::X509CustomExtensionsParser::UtcTime parsed_utc_time));
    MOCK_METHOD(ara::core::Result<void>, OnParsingEnd, ());
    MOCK_METHOD(ara::core::Result<void>,
                OnUtf8String,
                (ara::crypto::x509::X509CustomExtensionsParser::Utf8String parsed_utf8_string));
};
} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara

#endif
