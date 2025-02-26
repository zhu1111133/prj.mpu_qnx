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

#include "x509/X509ProviderHandler.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
X509ProviderHandler::X509ProviderHandler(ICertificateCreator& creator,
                                         ipc::Connection& conn) noexcept:
    CertificateHandler{conn},
    mCreator{creator},
    mComClient{conn}
{
}

core::Result<Certificate::Uptr> X509ProviderHandler::ParseCert(X509Provider* provider,
                                                               ReadOnlyMemRegion rawCertificate,
                                                               Serializable::FormatId formatId)
{
    return {{}};
}
const core::Result<void>
X509ProviderHandler::Import(const CertificateImpl& cert,
                            const core::Optional<core::InstanceSpecifier>& iSpecify) const
{
    return {};
}

bool X509ProviderHandler::Remove(const CertificateImpl& cert) const
{
    return {true};
}

core::Result<Certificate::Uptr>
X509ProviderHandler::LoadCertificate(X509Provider* provider,
                                     const core::InstanceSpecifier& iSpecify)
{
    return {{}};
}

/// @brief Cleanup the volatile certificates storage.
void X509ProviderHandler::CleanupVolatileStorage() const
{
}
#if 0
core::ErrorCode X509ProviderHandler::FindCertByDn(ReadOnlyMemRegion issuerDN,
                                                  ReadOnlyMemRegion subjectDN,
                                                  time_t validityTimePoint,
                                                  std::uint32_t& pubKeyId,
                                                  crypto::Guid& outPubGenerator,
                                                  std::uint64_t& version,
                                                  std::size_t& outPubSize,
                                                  const std::uint32_t iCertFormat)
{

   
}
#endif
#if 0
core::ErrorCode X509ProviderHandler::FindCertByKeyIds(const ReadOnlyMemRegion authorityKeyId,
                                                      const ReadOnlyMemRegion subjectKeyId,
                                                      std::uint8_t* outDNSubject,
                                                      size_t& outDNSubSize,
                                                      std::uint8_t* outDNIssuer,
                                                      size_t& outDNIssSize,
                                                      std::uint32_t& pubKeyId,
                                                      crypto::Guid& outPubGenerator,
                                                      std::uint64_t,
                                                      std::size_t,
                                                      const std::uint32_t )
{

}
#endif

ara::core::Result<Certificate::Uptrc>
X509ProviderHandler::FindCertBySn(X509Provider* provider,
                                  ReadOnlyMemRegion serialNumber,
                                  const X509DN& issuerDn)
{
    return {{}};
}

ara::core::Result<Certificate::Uptr>
X509ProviderHandler::encodeCertificate(X509Provider* provider,
                                       uint32_t certInterfaceId,
                                       const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    return {{}};
}

ara::core::Result<Certificate::Uptrc> X509ProviderHandler::encodeConstCertificate(
    X509Provider* provider,
    uint32_t certInterfaceId,
    const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    return {{}};
}

Certificate::Status X509ProviderHandler::VerifyCert(CertificateImpl& eeCert,
                                                    const CertificateImpl& rootCert) const
{
    return {};
}

Certificate::Status
X509ProviderHandler::VerifyCertChain(const PmrVector<CertificateImpl*>& eeCertChain,
                                     const CertificateImpl& rootCert) const
{
    return {};
}
ara::core::Result<void> X509ProviderHandler::CopyExtensionFieldsFromBuffer(
    ara::crypto::ipc::BuffInOut_t& buffExtensionOid,
    std::vector<CustomExtensionOid>& CertCustomExtension) const
{
    return {};
}

ara::core::Result<bool> X509ProviderHandler::skipValidityDateCheck(X509CustomExtensionsParser::Oid oid) noexcept
{
    return false;
}

} // namespace x509
} // namespace crypto
} // namespace ara
