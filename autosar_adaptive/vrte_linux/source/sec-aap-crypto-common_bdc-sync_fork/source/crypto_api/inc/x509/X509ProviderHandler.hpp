#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_X509PROVIDERHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_X509PROVIDERHANDLER_HPP_

#include "ara/crypto/x509/certificate.h"
#include "x509/CertificateCreator.hpp"
#include "x509/CertificateHandler.hpp"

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
    Certificate::Status VerifyCertChain(const std::vector<CertificateImpl*>& eeCertChain,
                                        const CertificateImpl& rootCert) const;

private:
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
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif
