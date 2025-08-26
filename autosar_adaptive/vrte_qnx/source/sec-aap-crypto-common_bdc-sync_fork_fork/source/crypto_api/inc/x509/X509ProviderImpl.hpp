//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================

#ifndef ARA_CRYPTO_X509_X509_PROVIDER_IMPL_H_
#define ARA_CRYPTO_X509_X509_PROVIDER_IMPL_H_

#include "ara/crypto/x509/x509_provider.h"
#include "x509/X509ProviderHandler.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
class X509ProviderImpl : public X509Provider
{
public:
    /// @brief Constructor.
    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "X509ProviderImpl has to take ownership of the unique_ptrs created by the factory in \
    entry_point.cpp. For better performance, X509ProviderImpl is not passing ownership of these \
    unique_ptrs to other layers, but just references.", true) */
    X509ProviderImpl(std::unique_ptr<ICertificateCreator> creator, ipc::Connection::Uptr conn);

    core::Result<X509DN::Uptr> CreateEmptyDn(std::size_t capacity) noexcept override;
    core::Result<X509DN::Uptrc> BuildDn(core::StringView dn) noexcept override;

    core::Result<X509DN::Uptrc>
    DecodeDn(ReadOnlyMemRegion dn,
             Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept override;

    core::Result<Certificate::Uptr>
    ParseCert(ReadOnlyMemRegion cert,
              Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept override;

    core::Result<std::size_t> CountCertsInChain(
        ReadOnlyMemRegion certChain,
        Serializable::FormatId formatId = Serializable::kFormatDefault) const noexcept override;

    core::Result<void> ParseCertChain(
        core::Vector<Certificate::Uptr>& outcome,
        ReadOnlyMemRegion certChain,
        Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept override;

    core::Result<void> ParseCertChain(
        core::Vector<Certificate::Uptr>& outcome,
        const core::Vector<ReadOnlyMemRegion>& certChain,
        Serializable::FormatId formatId = Serializable::kFormatDefault) noexcept override;

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    Certificate::Status VerifyCert(Certificate& cert,
                                   Certificate::Uptr myRoot = nullptr) noexcept override;

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    Certificate::Status VerifyCertChain(ara::core::Span<const Certificate::Uptr> chain,
                                        Certificate::Uptr myRoot) const noexcept override;

    core::Result<bool> ImportCrl(ReadOnlyMemRegion crl) noexcept override;

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    core::Result<void> Import(const Certificate& cert,
                              core::Optional<core::InstanceSpecifier> iSpecify) noexcept override;

     /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    core::Result<void> Import(const Certificate& cert,
                              core::Optional<core::InstanceSpecifier> iSpecify,
                              FunctionalCluster fc) noexcept override;

    bool Remove(Certificate::Uptrc&& cert) noexcept override;

    core::Result<void> SetPendingStatus(const CertSignRequest& request) noexcept override;

    core::Result<void> SetAsRootOfTrust(const Certificate& caCert) noexcept override;

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    core::Result<OcspRequest::Uptrc>
    CreateOcspRequest(const Certificate& cert,
                      core::Optional<const cryp::SignerPrivateCtx::Uptr> signer) noexcept override;

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    core::Result<OcspRequest::Uptrc>
    CreateOcspRequest(const core::Vector<const Certificate*>& certList,
                      core::Optional<const cryp::SignerPrivateCtx::Uptr> signer) noexcept override;

    OcspResponse::Uptrc ParseOcspResponse(ReadOnlyMemRegion response) const noexcept override;

    core::Result<bool> CheckCertStatus(Certificate& cert,
                                       const OcspResponse& ocspResponse) const noexcept override;

    core::Result<bool> CheckCertStatus(const core::Vector<Certificate*>& certList,
                                       const OcspResponse& ocspResponse) const noexcept override;

    ara::core::Vector<Certificate::Uptrc> FindCertByDn(const X509DN& subjectDn,
                                                       const X509DN& issuerDn,
                                                       time_t validityTimePoint) noexcept override;

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    ara::core::Vector<Certificate::Uptrc>
    FindCertByKeyIds(ReadOnlyMemRegion subjectKeyId,
                     ara::core::Optional<ReadOnlyMemRegion> authorityKeyId) noexcept override;

    ara::core::Result<Certificate::Uptrc> FindCertBySn(ReadOnlyMemRegion sn,
                                                       const X509DN& issuerDn) noexcept override;

    core::Result<CertSignRequest::Uptrc>
    ParseCertSignRequest(ReadOnlyMemRegion csr, bool withMetaData = true) noexcept override;

    void CleanupVolatileStorage() noexcept override;

    core::Result<X509Extensions::Uptr>
    CreateEmptyExtensions(std::size_t capacity) noexcept override;

    ara::core::Result<bool> UpdateCrlOnline(const Certificate& caCert) noexcept override;

    ara::core::Result<void> SendRequest(const CertSignRequest& request,
                                        bool toVolatile = true) noexcept override;

    ara::core::Result<Certificate::Status>
    CheckCertStatusOnline(Certificate& cert) noexcept override;

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    ara::core::Result<void> ParseCustomCertExtensions(
        const Certificate& cert,
        std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser) const noexcept override;

    /* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    ara::core::Result<void>
    ParseCustomCertExtensions(const Certificate& cert,
                              std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser,
                              X509CustomExtensionsParser::Oid oid) const noexcept override;

    ara::core::Result<bool> skipValidityDateCheck(
    X509CustomExtensionsParser::Oid oid)  noexcept override;

    /* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
    "Cannot change parameter due to compliance with ar21-11", true) */
    core::Result<CertSignRequest::Uptrc>
    CreateCertSignRequest(cryp::SignerPrivateCtx::Uptr signerCtx,
                          ReadOnlyMemRegion derSubjectDN,
                          ReadOnlyMemRegion x509Extensions = ReadOnlyMemRegion(),
                          unsigned version = 1U) const noexcept override;

    core::Result<Certificate::Uptr>
    LoadCertificate(core::InstanceSpecifier& iSpecify) noexcept override;

    core::Result<Certificate::Uptr>
    LoadCertificate(core::InstanceSpecifier& iSpecify, FunctionalCluster fc) noexcept override;

    /// @brief Custom new
    static void* operator new(std::size_t count) noexcept;
    /// @brief Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    static core::Result<CertificateImpl*> downcastCertificate(Certificate* baseCert);
    static core::Result<const CertificateImpl*>
    downcastConstCertificate(const Certificate* baseCert);

    std::unique_ptr<ICertificateCreator> mCertCreator;
    ipc::Connection::Uptr mConn;
    X509ProviderHandler m_handler;
};

} // namespace x509
} // namespace crypto
} // namespace ara

#endif // ARA_CRYPTO_X509_X509_PROVIDER_IMPL_H_
