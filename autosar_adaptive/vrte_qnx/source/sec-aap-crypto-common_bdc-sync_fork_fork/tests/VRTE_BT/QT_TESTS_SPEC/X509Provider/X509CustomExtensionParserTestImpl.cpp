//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
#include "X509CustomExtensionParserTestImpl.hpp"
#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ara/core/optional.h"

namespace ara
{
namespace crypto
{
namespace x509
{

X509CustomExtensionParserTestImpl::X509CustomExtensionParserTestImpl()
{
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnInteger(
    X509CustomExtensionsParser::Integer parsed_integer) noexcept
{
    LOG_INFO << "Received Integer:: ";
    for (const auto& item : parsed_integer) {
        LOG_ERROR << static_cast<int>(item) << " ";
    }
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}

ara::core::Result<void> X509CustomExtensionParserTestImpl::OnOctetString(
    X509CustomExtensionsParser::OctetString parsed_octet_string) noexcept
{
    LOG_INFO << "Received OnOctetString: ";
    for (const auto& item : parsed_octet_string) {
        LOG_ERROR << static_cast<int>(item) << " ";
    }
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}

ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSequenceStart() noexcept
{
    LOG_INFO << "Invoke OnSequenceStart" << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSequenceEnd() noexcept
{
    LOG_INFO << "Invoke OnSequenceEnd" << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSetStart() noexcept
{
    LOG_INFO << "Invoke OnSetStart" << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnSetEnd() noexcept
{
    LOG_INFO << "Invoke OnSetEnd" << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnBool(bool parsed_bool) noexcept
{
    LOG_INFO << "Received OnBool: " << "\n";
    LOG_INFO << (parsed_bool ? "true" : "false") << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnBitString(
    ara::crypto::x509::X509CustomExtensionsParser::BitString parsed_bit_string) noexcept
{
    LOG_INFO << "Received OnBitString : " << "\n";
    for (const auto& item : parsed_bit_string.first) {
        LOG_INFO << static_cast<int>(item) << " ";
    }
    LOG_INFO << " NumBytes: " << parsed_bit_string.first.size();
    LOG_INFO << " Unused bits: " << static_cast<int>(parsed_bit_string.second);
    
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnNull() noexcept
{
    LOG_INFO << "Received OnNull" << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnOid(Oid parsed_oid) noexcept
{
    LOG_INFO << "Received OnOid : " << "\n";
    LOG_INFO << parsed_oid << " ";
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnUtf8String(
    ara::crypto::x509::X509CustomExtensionsParser::Utf8String parsed_utf8_string) noexcept
{
    LOG_INFO << "Received OnUtf8String" << "\n";
    for (const auto& item : parsed_utf8_string) {
        LOG_INFO << static_cast<int>(item) << " ";
    }
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnPrintableString(
    ara::crypto::x509::X509CustomExtensionsParser::PrintableString parsed_printable_string) noexcept
{
    LOG_INFO << "Received OnPrintableString : " << "\n";
    LOG_INFO << parsed_printable_string << " ";
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnIa5String(
    ara::crypto::x509::X509CustomExtensionsParser::Ia5String parsed_ia5_string) noexcept
{
    LOG_INFO << "Received OnIa5String : " << "\n";
    LOG_INFO << parsed_ia5_string << " ";
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnGeneralizedTime(
    ara::crypto::x509::X509CustomExtensionsParser::GeneralizedTime parsed_generalized_time) noexcept
{
    LOG_INFO << "Received OnGeneralizedTime : " << "\n";
    LOG_INFO << parsed_generalized_time << " ";
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnUtcTime(
    ara::crypto::x509::X509CustomExtensionsParser::UtcTime parsed_utc_time) noexcept
{
    LOG_INFO << "Received OnUtcTime : " << "\n";
    LOG_INFO << parsed_utc_time << " ";
    LOG_INFO << "\n";
    return ara::core::Result<void>();
}
ara::core::Result<void> X509CustomExtensionParserTestImpl::OnParsingEnd() noexcept
{
    LOG_INFO << "Invoke OnParsingEnd" << "\n";
    return ara::core::Result<void>();
}

} // namespace x509
} // namespace crypto
} // namespace ara
