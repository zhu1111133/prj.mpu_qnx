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
#include "CryptoLog.hpp"
#include "MockExtensionPraser.hpp"
#include "StubX509CustomExtensionParserTestImpl.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace ara
{
namespace crypto
{
namespace x509
{

using namespace ut;

MockX509CustomExtensionsParser* MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr =
    nullptr;

X509CustomExtensionParserTestImpl::X509CustomExtensionParserTestImpl()
{
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnInteger(
    X509CustomExtensionsParser::Integer parsed_integer) noexcept
{
    LOG_ERROR << "Received OnInteger : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnInteger "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnInteger(
            parsed_integer);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}

ara::core::Result<void> X509CustomExtensionParserTestImpl::OnOctetString(
    X509CustomExtensionsParser::OctetString parsed_octet_string) noexcept
{
    LOG_ERROR << "Received :OnOctetString : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock :OnOctetString "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnOctetString(
            parsed_octet_string);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}

ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSequenceStart() noexcept
{
    LOG_ERROR << "Received OnSequenceStart : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnSequenceStart "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnSequenceStart();
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSequenceEnd() noexcept
{
    LOG_ERROR << "Received OnSequenceEnd : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnSequenceEnd "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnSequenceEnd();
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSetStart() noexcept
{
    LOG_ERROR << "Received OnSetStart : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnSetStart "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnSetStart();
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSetEnd() noexcept
{
    LOG_ERROR << "Received OnSetEnd : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnSetEnd "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnSetEnd();
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnBool(bool parsed_bool) noexcept
{
    LOG_ERROR << "Received OnBool : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnBool "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnBool(
            parsed_bool);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnBitString(
    ara::crypto::x509::X509CustomExtensionsParser::BitString parsed_bit_string) noexcept
{
    LOG_ERROR << "Received OnBitString : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnBitString "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnBitString(
            parsed_bit_string);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnNull() noexcept
{
    LOG_ERROR << "Received OnNull : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnNull : "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnNull();
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnOid(Oid parsed_oid) noexcept
{
    LOG_ERROR << "Received OnOid : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnOid "
                  << "\n";

        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnOid(parsed_oid);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnUtf8String(
    ara::crypto::x509::X509CustomExtensionsParser::Utf8String parsed_utf8_string) noexcept
{
    LOG_ERROR << "Received OnUtf8String : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnUtf8String "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnUtf8String(
            parsed_utf8_string);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnPrintableString(
    ara::crypto::x509::X509CustomExtensionsParser::PrintableString parsed_printable_string) noexcept
{
    LOG_ERROR << "Received OnPrintableString : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnPrintableString "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnPrintableString(
            parsed_printable_string);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnIa5String(
    ara::crypto::x509::X509CustomExtensionsParser::Ia5String parsed_ia5_string) noexcept
{
    LOG_ERROR << "Received OnIa5String: "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnIa5String "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnIa5String(
            parsed_ia5_string);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnGeneralizedTime(
    ara::crypto::x509::X509CustomExtensionsParser::GeneralizedTime parsed_generalized_time) noexcept
{
    LOG_ERROR << "Received OnGeneralizedTime : "
              << "\n";

    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnGeneralizedTime "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnGeneralizedTime(
            parsed_generalized_time);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnUtcTime(
    ara::crypto::x509::X509CustomExtensionsParser::UtcTime parsed_utc_time) noexcept
{
    LOG_ERROR << "Received OnUtcTime : "
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnUtcTime "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnUtcTime(
            parsed_utc_time);
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnParsingEnd() noexcept
{
    LOG_ERROR << "Invoke OnParsingEnd"
              << "\n";
    if (MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr != nullptr)
    {
        LOG_ERROR << "Inside Mock OnParsingEnd "
                  << "\n";
        return MockX509CustomExtensionsParser::MockX509CustomExtensionsParserPtr->OnParsingEnd();
    }

    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}

} // namespace x509
} // namespace crypto
} // namespace ara
