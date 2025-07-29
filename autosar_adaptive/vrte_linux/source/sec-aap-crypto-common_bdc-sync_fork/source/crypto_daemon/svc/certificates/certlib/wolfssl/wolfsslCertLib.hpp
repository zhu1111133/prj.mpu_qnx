#ifndef wolfsslCertLib_HPP
#define wolfsslCertLib_HPP

#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/certlib/ICertLib.hpp"
#include <wolfssl/options.h>
#include <wolfssl/wolfcrypt/asn.h>

namespace svc
{
namespace crypto
{
namespace certstore
{

class wolfsslCertLib : public ICertLib
{
public:
    ara::crypto::x509::Certificate::Status
    VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
               ara::crypto::ReadOnlyMemRegion rootCert,
               ara::crypto::Serializable::FormatId formatId =
                   ara::crypto::Serializable::kFormatDerEncoded) const override;
    ara::core::Result<void>
    DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                      ara::crypto::ipc::certificateAttributes& decodedCert) const override;

    ara::core::Result<std::vector<uint8_t>>
    CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const override;

    ara::core::Result<bool> MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                                       const CertQuery& certQuery) const override;

private:
    struct CertStringField
    {
        const char* fieldName{nullptr};
        const void* srcString{nullptr};
        std::size_t srcStringSize{0U};
        void* targetString{nullptr};
        std::size_t* targetStringSizePtr{nullptr};
        std::size_t lowLimitSize{0U};
        std::size_t highLimitSize{std::numeric_limits<size_t>::max()};
    };

    struct CertDateField
    {
        const char* fieldName{nullptr};
        const byte* srcDate{nullptr};
        int srcDateSize{0};
        time_t* targetDatePtr{nullptr};
    };
    static ara::core::Result<std::size_t> decodeRsaPublicKeyLength(const byte* input, word32 len);
    static ara::core::Result<std::int32_t> decodeEcdsaPublicKeyCurveId(const byte* input, word32 len);
    static ara::core::Result<ara::crypto::CryptoAlgId>
    decodePublicKeyAlgId(const DecodedCert& wolfsslCert);

    static ara::core::Result<void> 
    decodePublicKeySigType(const DecodedCert& wolfsslCert,ara::crypto::ipc::certificateAttributes& decodedCert);

    static ara::core::Result<void> CheckCopyStringFields(
        const std::vector<svc::crypto::certstore::wolfsslCertLib::CertStringField>& stringFields);
    static ara::core::Result<void> CheckCopyDateFields(
        const std::vector<svc::crypto::certstore::wolfsslCertLib::CertDateField>& dateFields);
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* wolfsslCertLib_HPP */
