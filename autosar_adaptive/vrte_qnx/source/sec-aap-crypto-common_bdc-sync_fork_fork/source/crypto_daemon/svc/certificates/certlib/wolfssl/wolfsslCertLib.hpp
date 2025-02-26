#ifndef wolfsslCertLib_HPP
#define wolfsslCertLib_HPP

// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/certlib/ICertLib.hpp"
#include <wolfssl/wolfcrypt/asn.h>
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/integer.h>
#include <wolfssl/wolfcrypt/rsa.h>
#include <wolfssl/wolfcrypt/settings.h>
#include <wolfssl/wolfcrypt/sp_int.h>
#include <wolfssl/wolfcrypt/wolfmath.h>
#include <wolfssl/ssl.h>

namespace svc
{
namespace crypto
{
namespace certstore
{

// RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'struct' is not applicable.", false)
struct CustomCertOidExtension
{
    std::vector<std::uint16_t> oid;
    std::vector<std::uint8_t> data;
    int crit{0};
};

struct validaityCheck
{
    time_t customTime;
};

class wolfsslCertLib : public ICertLib
{
public:
    ara::crypto::x509::Certificate::Status
    VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
               ara::crypto::ReadOnlyMemRegion rootCert,
               bool skipFlag,
               time_t rootCertCustomTime,
               time_t userCertCustomTime,
               ara::crypto::Serializable::FormatId formatId =
                   ara::crypto::Serializable::kFormatDerEncoded) const override;
    ara::core::Result<void>
    DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                      ara::crypto::ipc::certificateAttributes& decodedCert) const override;

    ara::core::Result<std::vector<uint8_t>>
    CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const override;

    ara::core::Result<std::vector<uint8_t>>
    CertificateDerToPem(ara::crypto::ReadOnlyMemRegion rawDerCert) const override;

    ara::core::Result<bool> MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                                       const CertQuery& certQuery) const override;

    ara::core::Result<void> 
    ParseCustomCertExtensions(ara::crypto::ReadOnlyMemRegion rawCert,
                              ara::crypto::ipc::BuffInOut_t& buffExtensionOid) const override;

    static time_t myTimeCB(time_t* t);
    static int verifyCB(int preverify, WOLFSSL_X509_STORE_CTX* store);
    static int myCustomExtCallback(const word16* oid,
                                   word32 oidSz,
                                   int crit,
                                   const unsigned char* der,
                                   word32 derSz);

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
    static ara::core::Result<std::int32_t> decodeEcdsaPublicKeyCurveId(const byte* input,
                                                                       word32 len);
    static ara::core::Result<ara::crypto::CryptoAlgId>
    decodePublicKeyAlgId(const DecodedCert& wolfsslCert);

    static ara::core::Result<void>
    decodePublicKeySigType(const DecodedCert& wolfsslCert,
                           ara::crypto::ipc::certificateAttributes& decodedCert);

    static ara::core::Result<void> CheckCopyStringFields(
        const std::vector<svc::crypto::certstore::wolfsslCertLib::CertStringField>& stringFields);
    static ara::core::Result<void> CheckCopyDateFields(
        const std::vector<svc::crypto::certstore::wolfsslCertLib::CertDateField>& dateFields);
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif /* wolfsslCertLib_HPP */
