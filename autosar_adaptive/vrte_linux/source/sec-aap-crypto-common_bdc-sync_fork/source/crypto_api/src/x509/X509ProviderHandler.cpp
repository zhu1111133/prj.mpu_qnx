#include "x509/X509ProviderHandler.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "CryptoLog.hpp"
#include "ara/core/instance_specifier.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "x509/CertificateHandler.hpp"
#include "x509/CertificateImpl.hpp"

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
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    // certificate buffer
    obj->buffType.inOutSz_1 = rawCertificate.size();
    static_cast<void>(memcpy(obj->buffType.inOut_1.data(), rawCertificate.data(), rawCertificate.size()));
    obj->certAttr.certFormat = formatId;

    if ((Serializable::kFormatDefault == formatId) ||
        (Serializable::kFormatRawValueOnly == formatId))
    {
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kUnknownIdentifier);
    }

    ipc::IPCRequest req{ipc::ReqID::X509ParseCertificate};
    if (!send(req))
    {
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }
    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<Certificate::Uptr>::FromError(obj->ErrorCode);
    }

    // encode all fields into certificate object
    auto parsedCertificate = encodeCertificate(provider, obj->KeyHandleId, obj->certAttr);

    if (!parsedCertificate.HasValue())
    {
        return core::Result<Certificate::Uptr>::FromError(parsedCertificate.Error());
    }

    return parsedCertificate;
}
const core::Result<void>
X509ProviderHandler::Import(const CertificateImpl& cert,
                            const core::Optional<core::InstanceSpecifier>& iSpecify) const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->KeyHandleId = cert.GetCertInterfaceHandle();
    ipc::ReqID reqId;

    if (iSpecify)
    {
        const auto instSpec = (*iSpecify).ToString();

        obj->buffType.inOutSz_2 = instSpec.size();

        CLOG_INFO("instSpec: %s", instSpec.data());
        CLOG_INFO("instSpec size: %zu", instSpec.size());

        static_cast<void>(std::memcpy(obj->buffType.inOut_2.data(), instSpec.data(), instSpec.size()));

        reqId = ipc::ReqID::X509ProviderImport;
    }
    else
    {
        reqId = ipc::ReqID::X509ProviderImportVolatile;
    }

    ipc::IPCRequest req{reqId};

    if (!send(req))
    {
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<void>::FromError(obj->ErrorCode);
    }

    return core::Result<void>::FromValue();
}

bool X509ProviderHandler::Remove(const CertificateImpl& cert) const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return false;
    }

    obj->KeyHandleId = cert.GetCertInterfaceHandle();

    ipc::IPCRequest req{ipc::ReqID::X509ProviderRemove};

    // todo: autosar does not expect that remove operation might fail
    // we just return false in case of error
    if (!send(req))
    {
        // return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
        return false;
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        // return core::Result<void>::FromError(obj->ErrorCode);
        return false;
    }

    return obj->flag_1;
}

core::Result<Certificate::Uptr>
X509ProviderHandler::LoadCertificate(X509Provider* provider,
                                     const core::InstanceSpecifier& iSpecify)
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    const auto instSpec = iSpecify.ToString();

    obj->buffType.inOutSz_1 = instSpec.size();
    static_cast<void>(std::memcpy(obj->buffType.inOut_1.data(), instSpec.data(), instSpec.size()));

    ipc::IPCRequest req{ipc::ReqID::X509ProviderLoadCertificate};

    if (!send(req))
    {
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<Certificate::Uptr>::FromError(obj->ErrorCode);
    }

    auto loadedCertificate = encodeCertificate(provider, obj->KeyHandleId, obj->certAttr);
    if (!loadedCertificate.HasValue())
    {
        return core::Result<Certificate::Uptr>::FromError(loadedCertificate.Error());
    }

    return loadedCertificate;
}

/// @brief Cleanup the volatile certificates storage.
void X509ProviderHandler::CleanupVolatileStorage() const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return;
    }

    ipc::IPCRequest req{ipc::ReqID::X509ProviderCleanupVolatileStorage};

    // TODO: this looks like an autosar 21-11 issue:
    // because the function returns void, there is no way for the caller to know if the operation
    // succeeded typically these apis would return Result<void> for know we just print an error
    // message but do not return anything
    if (!send(req))
    {
        CLOG_ERROR("send failed");
        // return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        auto result = core::Result<void>::FromError(obj->ErrorCode);

        CLOG_ERROR("CleanupVolatileStorage failed: %s", result.Error().Message().data());
        // return core::Result<void>::FromError(obj->ErrorCode);
    }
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
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return core::Result<Certificate::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->certAttr.serialNumberSize = serialNumber.size();
    static_cast<void>(memcpy(obj->certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size()));

    auto issuerDnStringResult = issuerDn.GetDnString();
    if (!issuerDnStringResult.HasValue())
    {
        return core::Result<Certificate::Uptrc>::FromError(issuerDnStringResult.Error());
    }

    obj->certAttr.issuerDnSize = issuerDnStringResult.Value().length();
    static_cast<void>(memcpy(obj->certAttr.issuerDn.data(),
                             issuerDnStringResult.Value().data(),
                             issuerDnStringResult.Value().size()));

    ipc::IPCRequest req{ipc::ReqID::X509FindCertBySN};

    if (!send(req))
    {
        return core::Result<Certificate::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        return core::Result<Certificate::Uptrc>::FromError(obj->ErrorCode);
    }

    auto foundCertificate = encodeConstCertificate(provider, obj->KeyHandleId, obj->certAttr);
    if (!foundCertificate.HasValue())
    {
        CLOG_ERROR("encodeConstCertificate failed: %s", foundCertificate.Error().Message().data());
        return core::Result<Certificate::Uptrc>::FromError(foundCertificate.Error());
    }

    return foundCertificate;
}

ara::core::Result<Certificate::Uptr>
X509ProviderHandler::encodeCertificate(X509Provider* provider,
                                       uint32_t certInterfaceId,
                                       const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    CLOG_INFO("certInterfaceId: %x", certInterfaceId);

    return (mCreator.CreateCertificate(*provider, certInterfaceId, decodedCert));
}

ara::core::Result<Certificate::Uptrc> X509ProviderHandler::encodeConstCertificate(
    X509Provider* provider,
    uint32_t certInterfaceId,
    const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    CLOG_INFO("certInterfaceId: %x", certInterfaceId);

    ara::core::Result<Certificate::Uptr> encodedCertificateRes =
        encodeCertificate(provider, certInterfaceId, decodedCert);

    if (!encodedCertificateRes.HasValue())
    {
        return core::Result<Certificate::Uptrc>::FromError(encodedCertificateRes.Error());
    }
    return Certificate::Uptrc{std::move(encodedCertificateRes).Value()};
}

Certificate::Status X509ProviderHandler::VerifyCert(CertificateImpl& eeCert,
                                                    const CertificateImpl& rootCert) const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return Certificate::Status::kUnknown;
    }

    obj->KeyHandleId = eeCert.GetCertInterfaceHandle();

    obj->RefKeyHandleId = rootCert.GetCertInterfaceHandle();

    ipc::IPCRequest req{ipc::ReqID::X509VerifyCert};

    if (!send(req))
    {
        return Certificate::Status::kUnknown;
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        CLOG_ERROR("Failed to verify certificate , Error code is %d : ",
                   static_cast<int>(obj->ErrorCode));
        return Certificate::Status::kUnknown;
    }

    auto status = static_cast<Certificate::Status>(obj->certAttr.certStatus);
    eeCert.SetStatus(status);
    return status;
}

Certificate::Status
X509ProviderHandler::VerifyCertChain(const std::vector<CertificateImpl*>& eeCertChain,
                                     const CertificateImpl& rootCert) const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();
    if (obj == nullptr)
    {
        CLOG_ERROR("Invalid object form mComClient.GetTargetMem()");
        return Certificate::Status::kUnknown;
    }

    obj->RefKeyHandleId = rootCert.GetCertInterfaceHandle();

    for (const auto& eeCert: eeCertChain)
    {
        // The certificate if valid is later needed to verify the chain of certificates
        obj->KeyHandleId = eeCert->GetCertInterfaceHandle();

        ipc::IPCRequest req{ipc::ReqID::X509VerifyCert};

        if (!send(req))
        {
            return Certificate::Status::kUnknown;
        }

        if (obj->ErrorCode != CryptoErrc::kNoError)
        {
            CLOG_ERROR("Failed to verify certificate");
            return Certificate::Status::kUnknown;
        }

        auto status = static_cast<Certificate::Status>(obj->certAttr.certStatus);
        eeCert->SetStatus(status);

        if (status != Certificate::Status::kValid)
        {
            return status;
        }

        obj->RefKeyHandleId = eeCert->GetCertInterfaceHandle();
    }
    return Certificate::Status::kValid;
}

} // namespace x509
} // namespace crypto
} // namespace ara
