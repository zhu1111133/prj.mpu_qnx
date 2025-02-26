//=====================================================================================
////// C O P Y R I G H T
//////-------------------------------------------------------------------------------------
////// © 2024 Robert Bosch GmbH/ETAS GmbH
//////
////// The reproduction, distribution and utilization of this file as
////// well as the communication of its contents to others without express
////// authorization is prohibited. Offenders will be held liable for the
////// payment of damages. All rights reserved in the event of the grant
////// of a patent, utility model or design.
//////=====================================================================================
////
#ifndef SRC_CRYPTO_API_UNIT_TESTS_MOCKS_STUB_X509_CUSTOM_EXTENSION_PARSER_TEST_IMPL_HPP
#define SRC_CRYPTO_API_UNIT_TESTS_MOCKS_STUB_X509_CUSTOM_EXTENSION_PARSER_TEST_IMPL_HPP

#include "ara/crypto/x509/x509_custom_extension_parser.h"

namespace ara
{
namespace crypto
{
namespace x509
{
class X509CustomExtensionParserTestImpl : public ara::crypto::x509::X509CustomExtensionsParser
{
public:
    X509CustomExtensionParserTestImpl();

    // Implementation of OnInteger function
    ara::core::Result<void> OnInteger(Integer parsed_integer) noexcept override;

    // Implementation of OnOctetString function
    ara::core::Result<void> OnOctetString(OctetString parsed_octet_string) noexcept override;

    ara::core::Result<void> OnSequenceStart() noexcept override;

    ara::core::Result<void> OnSequenceEnd() noexcept override;

    ara::core::Result<void> OnSetStart() noexcept override;

    ara::core::Result<void> OnSetEnd() noexcept override;

    ara::core::Result<void> OnBool(bool parsed_bool) noexcept override;

    ara::core::Result<void> OnBitString(BitString parsed_bit_string) noexcept override;

    ara::core::Result<void> OnNull() noexcept override;

    ara::core::Result<void> OnOid(Oid parsed_oid) noexcept override;

    ara::core::Result<void> OnUtf8String(Utf8String parsed_utf8_string) noexcept override;

    ara::core::Result<void>
    OnPrintableString(PrintableString parsed_printable_string) noexcept override;

    ara::core::Result<void> OnIa5String(Ia5String parsed_ia5_string) noexcept override;

    ara::core::Result<void>
    OnGeneralizedTime(GeneralizedTime parsed_generalized_time) noexcept override;

    ara::core::Result<void> OnUtcTime(UtcTime parsed_utc_time) noexcept override;

    ara::core::Result<void> OnParsingEnd() noexcept override;
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif // ARA_CRYPTO_X509_X509_CUSTOM_EXTENSION_PARSER_IMPL_H_
