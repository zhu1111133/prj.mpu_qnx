#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_X509PROVIDERHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_X509PROVIDERHANDLER_HPP_

#include "ara/crypto/x509/certificate.h"
#include "x509/CertificateCreator.hpp"
#include "x509/CertificateHandler.hpp"
#include "CryptoGlobalMemoryPool.hpp"
#include "ara/crypto/x509/x509_custom_extension_parser.h"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
class X509ProviderHandler : public CertificateHandler
{
public:
    X509ProviderHandler(ICertificateCreator& creator, ipc::Connection& conn) noexcept;

    /// @brief Parse a serialized representation of the certificate and create its instance.
    /// @param[in] provider
    /// @param[in] rawCertificate
    /// @param[in] formatId
    core::Result<Certificate::Uptr> ParseCert(X509Provider* provider,
                                              ReadOnlyMemRegion rawCertificate,
                                              Serializable::FormatId formatId);

    /// @brief Import the certificate to volatile or persistent storage.
    /// @param[in] cert
    /// @param[in] iSpecify
    const core::Result<void> Import(const CertificateImpl& cert,
                                    const core::Optional<core::InstanceSpecifier>& iSpecify) const;

    /// @brief Remove specified certificate from the storage (volatile or persistent) and destroy
    /// it.
    /// @param[in] cert
    bool Remove(const CertificateImpl& cert) const;

    /// @brief load the certificate from persistent storage.
    /// @param[in] iSpecify
    core::Result<Certificate::Uptr> LoadCertificate(X509Provider* provider,
                                                    const core::InstanceSpecifier& iSpecify);

    /// @brief Cleanup the volatile certificates storage.
    void CleanupVolatileStorage() const;

    /// @brief Find a certificate by the subject and issuer Distinguished Names (DN).
    /// @param[in] issuerDN
    /// @param[in] subjectDN
    /// @param[in] validityTimePoint
    /// @param[in] pubKeyId
    /// @param[in] outPubGenerator
    /// @param[in] version
    /// @param[in] outPubSize
    /// @param[in] iCertFormat
    ara::core::ErrorCode FindCertByDn(ReadOnlyMemRegion issuerDN,
                                      ReadOnlyMemRegion subjectDN,
                                      time_t validityTimePoint,
                                      std::uint32_t& pubKeyId,
                                      crypto::Guid& outPubGenerator,
                                      std::uint64_t& version,
                                      std::size_t& outPubSize,
                                      const std::uint32_t iCertFormat);

    /// @brief Find a certificate by its SKID & AKID.
    /// @param[in] authorityKeyId
    /// @param[in] subjectKeyId
    /// @param[in] outDnSubject
    /// @param[in] outDNSubSize
    /// @param[in] outDNIssuer
    /// @param[in] outDNIssSize
    /// @param[in] pubKeyId
    /// @param[in] outPubGenerator
    /// @param[in] version
    /// @param[in] outPubSize
    /// @param[in] iCertFormat
    ara::core::ErrorCode FindCertByKeyIds(const ReadOnlyMemRegion authorityKeyId,
                                          const ReadOnlyMemRegion subjectKeyId,
                                          std::uint8_t* outDNSubject,
                                          size_t& outDNSubSize,
                                          std::uint8_t* outDNIssuer,
                                          size_t& outDNIssSize,
                                          std::uint32_t& pubKeyId,
                                          crypto::Guid& outPubGenerator,
                                          std::uint64_t& version,
                                          std::size_t& outPubSize,
                                          const std::uint32_t iCertFormat);

    /// @brief Find a certificate by its serial number.
    /// @param[in] provider
    /// @param[in] serialNumber
    /// @param[in] issuerDn
    ara::core::Result<Certificate::Uptrc>
    FindCertBySn(X509Provider* provider, ReadOnlyMemRegion serialNumber, const X509DN& issuerDn);

    /// @brief Verify status of the provided certificate by locally stored CA certificates and CRLs
    /// only.
    /// @param[in] cert = certificate to verify
    /// @param[in] myRoot = root certificate to verify against
    Certificate::Status VerifyCert(CertificateImpl& eeCert, const CertificateImpl& rootCert) const;

    /// @brief Verify status of the provided certification chain by locally stored CA certificates
    /// and CRLs only.
    /// This method updates the Certificate::Status associated with the certificates in the chain
    /// @param[in] chain = target certificate chain for verification
    /// @param[in] myRoot = root certificate to verify against
    Certificate::Status VerifyCertChain(const PmrVector<CertificateImpl*>& eeCertChain,
                                        const CertificateImpl& rootCert) const;
    
    ara::core::Result<void> ParseCustomCertExtensions(
     const CertificateImpl &cert, 
     std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser) const;

    ara::core::Result<void> ParseCustomCertExtensions(
      const CertificateImpl &cert, 
      std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser,
      X509CustomExtensionsParser::Oid oid) const;

    ara::core::Result<bool> skipValidityDateCheck(
    X509CustomExtensionsParser::Oid oid) noexcept;

    ara::core::Result<bool> parseCustomExtensionBoolTag(
    ReadOnlyMemRegion customExtensionData, 
    std::size_t& index) noexcept;

private:
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The applicable target for this rule is 'class', 'struct' is not applicable.", false)
    struct CustomExtensionOid{
        std::vector<std::uint16_t> oid;
        std::vector<std::uint8_t> data;
        int crit{0};
    };

    ICertificateCreator& mCreator;
    ipc::Connection& mComClient;
    ara::core::Result<Certificate::Uptr>
    encodeCertificate(X509Provider* provider,
                      uint32_t certInterfaceId,
                      const ara::crypto::ipc::certificateAttributes& decodedCert);

    ara::core::Result<Certificate::Uptrc>
    encodeConstCertificate(X509Provider* provider,
                           uint32_t certInterfaceId,
                           const ara::crypto::ipc::certificateAttributes& decodedCert);
    
    ara::core::Result<void> CopyExtensionFieldsFromBuffer(
        ara::crypto::ipc::BuffInOut_t& buffExtensionOid,
        std::vector<CustomExtensionOid>& CertCustomExtension) const;
    
    ara::core::Result<void> parseCustomExtensionTag(
        ReadOnlyMemRegion customExtensionData,
        std::size_t& index, 
        std::unique_ptr<X509CustomExtensionsParser>& customExtensionsParser) const;
};

// Define ASN.1 tags enumeration
// coverity[autosar_cpp14_m3_4_1_violation] Because of better readability and maintenance.
enum class Asn1Tag : std::uint8_t {
    BOOLEAN = 1,
    INTEGER = 2,
    BIT_STRING = 3,
    OCTET_STRING = 4,
    NULLTAG = 5,
    OBJECT_IDENTIFIER = 6,
    SEQUENCE = 48,
    SET = 49,
    UTF8_STRING = 12,
    PRINTABLE_STRING = 19,
    IA5_STRING = 22,
    UTC_TIME = 23,  
    GENERALIZED_TIME = 24
    // Add more ASN.1 tags as needed
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif
