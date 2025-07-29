#include "MockLoadCertificate.hpp"
#include "x509/X509ProviderHandler.hpp"
namespace ara
{
namespace crypto
{
namespace x509
{
namespace test
{
MockLoadCertificate* p_MockLoadCertificate;
}

core::Result<Certificate::Uptr>
X509ProviderHandler::LoadCertificate(X509Provider* provider,
                                     const core::InstanceSpecifier& iSpecify)
{
    if (test::p_MockLoadCertificate)
    {
        return test::p_MockLoadCertificate->LoadCertificate(provider, iSpecify);
    }
    return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
}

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
    return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
}
const core::Result<void>
X509ProviderHandler::Import(const CertificateImpl& cert,
                            const core::Optional<core::InstanceSpecifier>& iSpecify) const
{
    return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
}

bool X509ProviderHandler::Remove(const CertificateImpl& cert) const
{
    return true;
}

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

    // copy issuer data
    mObj->buffType.inOutSz_1 = issuerDN.size();
    memcpy(mObj->buffType.inOut_1.data(), issuerDN.data(), issuerDN.size());

    // copy issuer data
    mObj->buffType.inOutSz_2 = subjectDN.size();
    memcpy(mObj->buffType.inOut_2.data(), subjectDN.data(), subjectDN.size());

    // copy validity Time Point
    mObj->Id_1 = static_cast<std::uint64_t>(validityTimePoint);

    mObj->offset = iCertFormat;

    IPCRequest req{ReqID::X509FindCertByDn};
    auto err = send(req);
    if (err != SecurityErrc::kNoError)
    {
        return err;
    }

    pubKeyId = mObj->KeyHandleId;
    outPubGenerator = AraGuidFromIpcGuid(mObj->Guid_1);
    outPubSize = mObj->KeySz_1;
    version = mObj->algId;

    return CryptoErrc::kUnsupported;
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

    mObj->offset = iCertFormat;

    // copy authority key
    mObj->buffType.inOutSz_1 = authorityKeyId.size();
    memcpy(mObj->buffType.inOut_1.data(), authorityKeyId.data(), authorityKeyId.size());

    // copy subject key
    mObj->buffType.inOutSz_2 = subjectKeyId.size();
    memcpy(mObj->buffType.inOut_2.data(), subjectKeyId.data(), subjectKeyId.size());

    IPCRequest req{ReqID::X509FindCertByKeyId};
    auto err = send(req);
    if (err != SecurityErrc::kNoError)
    {
        return err;
    }

    outDNSubSize = mObj->buffType.inOutSz_1;
    memcpy(outDNSubject, mObj->buffType.inOut_1.data(), mObj->buffType.inOutSz_1);
    outDNIssSize = mObj->buffType.inOutSz_2;
    memcpy(outDNIssuer, mObj->buffType.inOut_2.data(), mObj->buffType.inOutSz_2);
    pubKeyId = mObj->KeyHandleId;
    outPubGenerator = AraGuidFromIpcGuid(mObj->Guid_1);
    version = mObj->algId;
    outPubSize = mObj->KeySz_1;
//#endif
    return CryptoErrc::kUnsupported;
}
#endif

ara::core::Result<Certificate::Uptrc>
X509ProviderHandler::FindCertBySn(X509Provider* provider,
                                  ReadOnlyMemRegion serialNumber,
                                  const X509DN& issuerDn)
{
    return core::Result<Certificate::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
}

ara::core::Result<Certificate::Uptr>
X509ProviderHandler::encodeCertificate(X509Provider* provider,
                                       uint32_t certInterfaceId,
                                       const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
}

ara::core::Result<Certificate::Uptrc> X509ProviderHandler::encodeConstCertificate(
    X509Provider* provider,
    uint32_t certInterfaceId,
    const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    return core::Result<Certificate::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
}

Certificate::Status X509ProviderHandler::VerifyCert(CertificateImpl& eeCert,
                                                    const CertificateImpl& rootCert) const
{
    return Certificate::Status::kValid;
}

Certificate::Status
X509ProviderHandler::VerifyCertChain(const PmrVector<CertificateImpl*>& eeCertChain,
                                     const CertificateImpl& rootCert) const
{
    return Certificate::Status::kValid;
}

ara::core::Result<void>X509ProviderHandler::ParseCustomCertExtensions(
    const CertificateImpl& eeCert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser) const
{
    return {};
}

ara::core::Result<void>X509ProviderHandler::ParseCustomCertExtensions(
    const CertificateImpl& eeCert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser,
    X509CustomExtensionsParser::Oid oid) const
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
