/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include "x509/X509ProviderImpl.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
X509ProviderImpl::X509ProviderImpl(std::unique_ptr<ICertificateCreator> creator,
                                   ipc::Connection::Uptr conn) : 
    X509Provider{},
    mCertCreator{std::move(creator)},
    mConn{std::move(conn)},
    m_handler{*mCertCreator, *mConn}

{
}

core::Result<X509DN::Uptr> X509ProviderImpl::CreateEmptyDn(std::size_t capacity) noexcept
{
    return {{}};
}

core::Result<X509DN::Uptrc> X509ProviderImpl::BuildDn(core::StringView dn) noexcept
{
    return {{}};
}

core::Result<X509DN::Uptrc> X509ProviderImpl::DecodeDn(ReadOnlyMemRegion dn,
                                                       Serializable::FormatId formatId) noexcept
{
    return {{}};
}

core::Result<Certificate::Uptr>
X509ProviderImpl::ParseCert(ReadOnlyMemRegion cert, Serializable::FormatId formatId) noexcept
{
    return {{}};
}

core::Result<std::size_t>
X509ProviderImpl::CountCertsInChain(ReadOnlyMemRegion certChain,
                                    Serializable::FormatId formatId) const noexcept
{
    return {{}};
}

core::Result<void> X509ProviderImpl::ParseCertChain(core::Vector<Certificate::Uptr>& outcome,
                                                    ReadOnlyMemRegion certChain,
                                                    Serializable::FormatId formatId) noexcept
{
    return {};
}

core::Result<void>
X509ProviderImpl::ParseCertChain(core::Vector<Certificate::Uptr>& outcome,
                                 const core::Vector<ReadOnlyMemRegion>& certChain,
                                 Serializable::FormatId formatId) noexcept
{
    return {};
}

Certificate::Status X509ProviderImpl::VerifyCert(Certificate& cert,
                                                 Certificate::Uptr myRoot) noexcept
{
    return Certificate::Status::kUnknown;
}

Certificate::Status X509ProviderImpl::VerifyCertChain(core::Span<const Certificate::Uptr> chain,
                                                      Certificate::Uptr myRoot) const noexcept
{
    return Certificate::Status::kUnknown;
}

core::Result<bool> X509ProviderImpl::ImportCrl(ReadOnlyMemRegion crl) noexcept
{
    return {true};
}

core::Result<void>
X509ProviderImpl::Import(const Certificate& cert,
                         core::Optional<core::InstanceSpecifier> iSpecify) noexcept
{
    return {};
}

core::Result<void>
X509ProviderImpl::Import(const Certificate& cert,
                         core::Optional<core::InstanceSpecifier> iSpecify,
                         FunctionalCluster fc) noexcept
{
    return {};
}

bool X509ProviderImpl::Remove(Certificate::Uptrc&& cert) noexcept
{
    return true;
}

core::Result<void> X509ProviderImpl::SetPendingStatus(const CertSignRequest& request) noexcept
{
    return {};
}

core::Result<void> X509ProviderImpl::SetAsRootOfTrust(const Certificate& caCert) noexcept
{
    return {};
}

core::Result<OcspRequest::Uptrc> X509ProviderImpl::CreateOcspRequest(
    const Certificate& cert,
    core::Optional<const cryp::SignerPrivateCtx::Uptr> signer) noexcept
{
    return {{}};
}

core::Result<OcspRequest::Uptrc> X509ProviderImpl::CreateOcspRequest(
    const core::Vector<const Certificate*>& certList,
    core::Optional<const cryp::SignerPrivateCtx::Uptr> signer) noexcept
{
    return {{}};
}

OcspResponse::Uptrc X509ProviderImpl::ParseOcspResponse(ReadOnlyMemRegion response) const noexcept
{
    return {};
}

core::Result<bool>
X509ProviderImpl::CheckCertStatus(Certificate& cert,
                                  const OcspResponse& ocspResponse) const noexcept
{
    return {true};
}

core::Result<bool>
X509ProviderImpl::CheckCertStatus(const core::Vector<Certificate*>& certList,
                                  const OcspResponse& ocspResponse) const noexcept
{
    return {true};
}

ara::core::Vector<Certificate::Uptrc>
X509ProviderImpl::FindCertByDn(const X509DN& subjectDn,
                               const X509DN& issuerDn,
                               time_t validityTimePoint) noexcept

{
    return {};
}

ara::core::Vector<Certificate::Uptrc>
X509ProviderImpl::FindCertByKeyIds(ReadOnlyMemRegion subjectKeyId,
                                   ara::core::Optional<ReadOnlyMemRegion> authorityKeyId) noexcept
{
    return {};
}

ara::core::Result<Certificate::Uptrc>
X509ProviderImpl::FindCertBySn(ReadOnlyMemRegion serialNumber, const X509DN& issuerDn) noexcept
{
    return {{}};
}

core::Result<CertSignRequest::Uptrc>
X509ProviderImpl::ParseCertSignRequest(ReadOnlyMemRegion csr, bool withMetaData) noexcept
{
    return {{}};
}

void X509ProviderImpl::CleanupVolatileStorage() noexcept
{
}

core::Result<X509Extensions::Uptr>
X509ProviderImpl::CreateEmptyExtensions(std::size_t capacity) noexcept
{
    return {{}};
}

ara::core::Result<bool> X509ProviderImpl::UpdateCrlOnline(const Certificate& caCert) noexcept
{
    return {true};
}

ara::core::Result<void> X509ProviderImpl::SendRequest(const CertSignRequest& request,
                                                      bool toVolatile) noexcept
{
    return {};
}

ara::core::Result<Certificate::Status>
X509ProviderImpl::CheckCertStatusOnline(Certificate& cert) noexcept
{
    return {{}};
}

ara::core::Result<void> X509ProviderImpl::ParseCustomCertExtensions(
    const Certificate& cert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser) const noexcept
{
    return {};
}

ara::core::Result<void> X509ProviderImpl::ParseCustomCertExtensions(
    const Certificate& cert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser,
    X509CustomExtensionsParser::Oid oid) const noexcept
{
    return {};
}

core::Result<CertSignRequest::Uptrc>
X509ProviderImpl::CreateCertSignRequest(cryp::SignerPrivateCtx::Uptr signerCtx,
                                        ReadOnlyMemRegion derSubjectDN,
                                        ReadOnlyMemRegion x509Extensions,
                                        unsigned version) const noexcept
{
    return {{}};
}

core::Result<Certificate::Uptr>
X509ProviderImpl::LoadCertificate(core::InstanceSpecifier& iSpecify) noexcept
{
    return {{}};
}

core::Result<Certificate::Uptr>
X509ProviderImpl::LoadCertificate(core::InstanceSpecifier& iSpecify, FunctionalCluster fc) noexcept
{
    return {{}};
}

static void* X509ProviderImpl::operator new(std::size_t count) noexcept
{
    return malloc(count);
}

static void X509ProviderImpl::operator delete(void* ptr) noexcept
{
    free(ptr);
}

ara::core::Result<bool> X509ProviderImpl::skipValidityDateCheck(
    X509CustomExtensionsParser::Oid oid)  noexcept
{
    return false;
}


} // namespace x509
} // namespace crypto
} // namespace ara
