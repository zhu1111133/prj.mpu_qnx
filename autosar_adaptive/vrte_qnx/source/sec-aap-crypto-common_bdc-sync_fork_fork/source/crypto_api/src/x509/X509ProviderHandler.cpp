//=====================================================================================
//// C O P Y R I G H T
////-------------------------------------------------------------------------------------
//// © 2021 Robert Bosch GmbH/ETAS GmbH
////
//// The reproduction, distribution and utilization of this file as
//// well as the communication of its contents to others without express
//// authorization is prohibited. Offenders will be held liable for the
//// payment of damages. All rights reserved in the event of the grant
//// of a patent, utility model or design.
////=====================================================================================
//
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
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    // certificate buffer
    obj->buffType.inOutSz_1 = rawCertificate.size();
    static_cast<void>(
        memcpy(obj->buffType.inOut_1.data(), rawCertificate.data(), rawCertificate.size()));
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
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->KeyHandleId = cert.GetCertInterfaceHandle();
    ipc::ReqID reqId;

    if (iSpecify)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        const auto instSpec = (*iSpecify).ToString();

        obj->buffType.inOutSz_2 = instSpec.size();

        LOG_INFO << "instSpec: " << instSpec.data();
        LOG_INFO << "instSpec size: " << instSpec.size();

        static_cast<void>(
            std::memcpy(obj->buffType.inOut_2.data(), instSpec.data(), instSpec.size()));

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
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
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
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return;
    }

    ipc::IPCRequest req{ipc::ReqID::X509ProviderCleanupVolatileStorage};

    // TODO: this looks like an autosar 21-11 issue:
    // because the function returns void, there is no way for the caller to know if the operation
    // succeeded typically these apis would return Result<void> for know we just print an error
    // message but do not return anything
    if (!send(req))
    {
        LOG_ERROR << "send failed";
        // return core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto result = core::Result<void>::FromError(obj->ErrorCode);

        LOG_ERROR << "CleanupVolatileStorage failed: " << result.Error().Message().data();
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
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<Certificate::Uptrc>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->certAttr.serialNumberSize = serialNumber.size();
    static_cast<void>(
        memcpy(obj->certAttr.serialNumber.data(), serialNumber.data(), serialNumber.size()));

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto foundCertificate = encodeConstCertificate(provider, obj->KeyHandleId, obj->certAttr);
    if (!foundCertificate.HasValue())
    {
        LOG_ERROR << "encodeConstCertificate failed: " << foundCertificate.Error().Message().data();
        return core::Result<Certificate::Uptrc>::FromError(foundCertificate.Error());
    }

    return foundCertificate;
}

ara::core::Result<Certificate::Uptr>
X509ProviderHandler::encodeCertificate(X509Provider* provider,
                                       uint32_t certInterfaceId,
                                       const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    LOG_INFO << "certInterfaceId: " << certInterfaceId;

    return (mCreator.CreateCertificate(*provider, certInterfaceId, decodedCert));
}

ara::core::Result<Certificate::Uptrc> X509ProviderHandler::encodeConstCertificate(
    X509Provider* provider,
    uint32_t certInterfaceId,
    const ara::crypto::ipc::certificateAttributes& decodedCert)
{
    LOG_INFO << "certInterfaceId: " << certInterfaceId;

    ara::core::Result<Certificate::Uptr> encodedCertificateRes{
        encodeCertificate(provider, certInterfaceId, decodedCert)};

    if (!encodedCertificateRes.HasValue())
    {
        return core::Result<Certificate::Uptrc>::FromError(encodedCertificateRes.Error());
    }
    return Certificate::Uptrc{std::move(encodedCertificateRes).Value()};
}

Certificate::Status X509ProviderHandler::VerifyCert(CertificateImpl& eeCert,
                                                    const CertificateImpl& rootCert) const
{
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return Certificate::Status::kUnknown;
    }

    obj->KeyHandleId = eeCert.GetCertInterfaceHandle();

    obj->RefKeyHandleId = rootCert.GetCertInterfaceHandle();
    // coverity[autosar_cpp14_a4_7_1_violation] does not lead to data loss
    obj->flag_1 = eeCert.GetSkipValidityDateCheck();
    obj->time_1 = rootCert.GetCertUseTimeValue();
    obj->time_2 = eeCert.GetCertUseTimeValue();

    LOG_INFO << "obj->flag_1" << obj->flag_1;
    LOG_INFO << "obj->time_1" << obj->time_1;
    LOG_INFO << "obj->time_2" << obj->time_2;
    LOG_INFO << "obj->KeyHandleId" << obj->KeyHandleId;

    ipc::IPCRequest req{ipc::ReqID::X509VerifyCert};

    if (!send(req))
    {
        eeCert.ResetSkipCheckTimeValidation();
        return Certificate::Status::kUnknown;
    }

    if (obj->ErrorCode != CryptoErrc::kNoError)
    {
        LOG_ERROR << "Failed to verify certificate , Error code is  : "
                  << static_cast<int>(obj->ErrorCode);
        eeCert.ResetSkipCheckTimeValidation();
        return Certificate::Status::kUnknown;
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto status = static_cast<Certificate::Status>(obj->certAttr.certStatus);
    eeCert.SetStatus(status);
    eeCert.ResetSkipCheckTimeValidation();
    return status;
}

Certificate::Status
X509ProviderHandler::VerifyCertChain(const PmrVector<CertificateImpl*>& eeCertChain,
                                     const CertificateImpl& rootCert) const
{
    ipc::CryptoDataType* obj{mComClient.GetTargetMem()};
    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return Certificate::Status::kUnknown;
    }
    size_t numElements = eeCertChain.size();
    LOG_INFO << "numElements" << numElements;

    obj->RefKeyHandleId = rootCert.GetCertInterfaceHandle();
    obj->time_1 = rootCert.GetCertUseTimeValue();
    for (const auto& eeCert: eeCertChain)
    {
        // The certificate if valid is later needed to verify the chain of certificates
        obj->KeyHandleId = eeCert->GetCertInterfaceHandle();
        if(numElements > 1U)
        {
            obj->flag_1 = false;
        }
        else
        {
            // coverity[autosar_cpp14_a4_7_1_violation] does not lead to data loss
            obj->flag_1 = eeCert->GetSkipValidityDateCheck();
        }
    
        obj->time_2 = eeCert->GetCertUseTimeValue();

        LOG_INFO << "obj->flag_1" << obj->flag_1;
        LOG_INFO << "obj->time_1" << obj->time_1;
        LOG_INFO << "obj->time_2" << obj->time_2;
        LOG_INFO << "obj->KeyHandleId" << obj->KeyHandleId;

        ipc::IPCRequest req{ipc::ReqID::X509VerifyCert};

        if (!send(req))
        {
            eeCert->ResetSkipCheckTimeValidation();
            return Certificate::Status::kUnknown;
        }

        if (obj->ErrorCode != CryptoErrc::kNoError)
        {
            LOG_ERROR << "Failed to verify certificate";
            eeCert->ResetSkipCheckTimeValidation();
            return Certificate::Status::kUnknown;
        }

        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto status = static_cast<Certificate::Status>(obj->certAttr.certStatus);
        eeCert->SetStatus(status);

        if (status != Certificate::Status::kValid)
        {
            eeCert->ResetSkipCheckTimeValidation();
            return status;
        }

        obj->RefKeyHandleId = eeCert->GetCertInterfaceHandle();
        obj->time_1 = eeCert->GetCertUseTimeValue();
        eeCert->ResetSkipCheckTimeValidation();
        --numElements;
    }
    return Certificate::Status::kValid;
}

// RULECHECKER_comment(4, 1, check_max_cyclomatic_complexity, "false positive, see #39980", false)
// RULECHECKER_comment(3, 1, check_max_instructions, "Cannot reduce the number of instructions",true) 
// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since customExtensionsParser is already specified (SWS_CRYPT_40914) by the autosar(ar21-11)
// coverity[autosar_cpp14_a7_5_2_violation] Recursive call for constructed tags required
ara::core::Result<void> X509ProviderHandler::parseCustomExtensionTag(
    ReadOnlyMemRegion customExtensionData,
    std::size_t& index,
    std::unique_ptr<X509CustomExtensionsParser>& customExtensionsParser) const
{
    auto statusRes = ara::core::Result<void>::FromValue();

    while (index < customExtensionData.size())
    {
        std::uint8_t tag = customExtensionData.data()[index++];
        std::uint8_t length = customExtensionData.data()[index++];

        LOG_INFO << "tag value : " << static_cast<unsigned>(tag) << "\n";

        if ((tag & 0x20U) != 0U)
        { // Constructed tag
            switch (static_cast<Asn1Tag>(tag))
            {
            case Asn1Tag::SEQUENCE:
                statusRes = customExtensionsParser->OnSequenceStart();
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                // Recursive call for constructed tags
                statusRes =
                    parseCustomExtensionTag(customExtensionData, index, customExtensionsParser);
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                statusRes = customExtensionsParser->OnSequenceEnd();
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::SET:
                statusRes = customExtensionsParser->OnSetStart();
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                // Recursive call for constructed tags
                statusRes =
                    parseCustomExtensionTag(customExtensionData, index, customExtensionsParser);
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                statusRes = customExtensionsParser->OnSetEnd();
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            default:
                LOG_ERROR << "Unhandled Constructed Tag: " << static_cast<int>(tag) << "\n";
                return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
            }
        }
        else
        { // Primitive tag
            ReadOnlyMemRegion Extensionvalue(customExtensionData.data() + index, length);

            switch (static_cast<Asn1Tag>(tag))
            {
            case Asn1Tag::BOOLEAN:
                statusRes = customExtensionsParser->OnBool(Extensionvalue.data()[0] != 0U);
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::NULLTAG:
                statusRes = customExtensionsParser->OnNull();
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::INTEGER:
                statusRes = customExtensionsParser->OnInteger(Extensionvalue);
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::OCTET_STRING:
                statusRes = customExtensionsParser->OnOctetString(Extensionvalue);
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::BIT_STRING:
                statusRes = customExtensionsParser->OnBitString(
                    {Extensionvalue, customExtensionData.data()[index++]});
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::OBJECT_IDENTIFIER:
                // clang-format off
                // RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the Extensionvalue.data() to const char*", true)
                // clang-format on
                statusRes = customExtensionsParser->OnOid(
                    {reinterpret_cast<const char*>(Extensionvalue.data()), Extensionvalue.size()});
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::UTF8_STRING:
                statusRes = customExtensionsParser->OnUtf8String(Extensionvalue);
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::PRINTABLE_STRING:
                // clang-format off
                // RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the Extensionvalue.data() to const char*", true)
                // clang-format on
                statusRes = customExtensionsParser->OnPrintableString(
                    {reinterpret_cast<const char*>(Extensionvalue.data()), Extensionvalue.size()});
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::IA5_STRING:
                // clang-format off
                // RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the Extensionvalue.data() to const char*", true)
                // clang-format on
                statusRes = customExtensionsParser->OnIa5String(
                    {reinterpret_cast<const char*>(Extensionvalue.data()), Extensionvalue.size()});
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::GENERALIZED_TIME:
                // clang-format off
                // RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the Extensionvalue.data() to const char*", true)
                // clang-format on
                statusRes = customExtensionsParser->OnGeneralizedTime(
                    {reinterpret_cast<const char*>(Extensionvalue.data()), Extensionvalue.size()});
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;
            case Asn1Tag::UTC_TIME:
                // clang-format off
                // RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "Here reinterpret_cast needed to convert type of the Extensionvalue.data() to const char*", true)
                // clang-format on
                statusRes = customExtensionsParser->OnUtcTime(
                    {reinterpret_cast<const char*>(Extensionvalue.data()), Extensionvalue.size()});
                if (!statusRes.HasValue())
                {
                    return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
                }
                break;

            default:
                LOG_ERROR << "Unhandled Primitive tag: " << static_cast<int>(tag) << "\n";
                return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
            }
            index += length;
        }
    }

    return statusRes;
}

ara::core::Result<void> X509ProviderHandler::CopyExtensionFieldsFromBuffer(
    ara::crypto::ipc::BuffInOut_t& buffExtensionOid,
    std::vector<CustomExtensionOid>& CertCustomExtension) const
{
    if (buffExtensionOid.inOutSz_1 == 0U)
    {
        LOG_ERROR << "Buffer is empty.";
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    size_t currentIndex = 0U;
    while (currentIndex < buffExtensionOid.inOutSz_1)
    {
        CustomExtensionOid m_CustomExtensionOid;
        // Deserialize OID data length
        std::uint16_t oidLength =
            static_cast<uint16_t>((buffExtensionOid.inOut_1[currentIndex] << 8U) |
                                  buffExtensionOid.inOut_1[currentIndex + 1U]);
        currentIndex += 2U;
        // Deserialize OID data
        // coverity[autosar_cpp14_a6_5_1_violation] counter "i" is used in the loop below
        for (std::uint16_t i = 0U; i < oidLength; ++i)
        {
            std::uint16_t oidElement =
                static_cast<uint16_t>((buffExtensionOid.inOut_1[currentIndex] << 8U) |
                                      buffExtensionOid.inOut_1[currentIndex + 1U]);
            m_CustomExtensionOid.oid.push_back(oidElement);
            currentIndex += 2U;
        }
        // Deserialize DER data length
        // coverity[cert_mem55_cpp_violation:FALSE] see #64289
        std::uint16_t derLength =
            static_cast<uint16_t>((buffExtensionOid.inOut_1[currentIndex] << 8U) |
                                  buffExtensionOid.inOut_1[currentIndex + 1U]);
        currentIndex += 2U;
        // Deserialize DER data
        for (std::uint16_t i = 0U; i < derLength; ++i)
        {
            (void)i;
            m_CustomExtensionOid.data.push_back(buffExtensionOid.inOut_1[currentIndex]);
            currentIndex++;
        }
        // Deserialize critical flag
        m_CustomExtensionOid.crit = static_cast<int>(buffExtensionOid.inOut_1[currentIndex]);
        currentIndex++;

        CertCustomExtension.push_back(m_CustomExtensionOid);
    }
    // clear the buffer
    // buffExtensionOid.inOutSz_1 = 0U;
    // buffExtensionOid.inOut_1.fill(0U);

    return core::Result<void>::FromValue();
}

// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since customExtensionsParser is already specified (SWS_CRYPT_40914) by the autosar(ar21-11)
core::Result<void> X509ProviderHandler::ParseCustomCertExtensions(
    const CertificateImpl& eeCert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser) const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->KeyHandleId = eeCert.GetCertInterfaceHandle();
    ipc::ReqID reqId;

    reqId = ipc::ReqID::X509ParseCertificateExtension;

    ipc::IPCRequest req{reqId};

    if (!send(req))
    {
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    std::vector<CustomExtensionOid> CertCustomExtensionOid{};

    auto Res = CopyExtensionFieldsFromBuffer(obj->buffType, CertCustomExtensionOid);
    if (!Res.HasValue())
    {
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    for (const auto& extension: CertCustomExtensionOid)
    {
        // Convert vector of uint16_t to OID string
        std::string oidString;
        oidString.clear();
        for (std::uint16_t component: extension.oid)
        {
            if (!oidString.empty())
            {
                oidString += ".";
            }
            oidString += std::to_string(static_cast<unsigned>(component));
        }
        X509CustomExtensionsParser::Oid parsed_oid(oidString.data(), oidString.size());

        // Call customExtensionsParser->OnOid to handle OID data
        customExtensionsParser->OnOid(parsed_oid);

        std::size_t index = 0U;
        ReadOnlyMemRegion ExtensionDerData{extension.data.data(), extension.data.size()};
        auto Result = parseCustomExtensionTag(ExtensionDerData, index, customExtensionsParser);
        if (!Result.HasValue())
        {
            return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
        }
        LOG_INFO << "Critical: " << extension.crit << "\n";
    }
    auto statusRes = customExtensionsParser->OnParsingEnd();
    if (!statusRes.HasValue())
    {
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    return core::Result<void>::FromValue();
}

// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since customExtensionsParser is already specified (SWS_CRYPT_40914) by the autosar(ar21-11)
ara::core::Result<void> X509ProviderHandler::ParseCustomCertExtensions(
    const CertificateImpl& eeCert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser,
    X509CustomExtensionsParser::Oid oid) const
{
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    obj->KeyHandleId = eeCert.GetCertInterfaceHandle();

    ipc::ReqID reqId;

    reqId = ipc::ReqID::X509ParseCertificateExtension;

    ipc::IPCRequest req{reqId};

    if (!send(req))
    {
        return core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    std::vector<CustomExtensionOid> CertCustomExtensionOid{};

    auto Res = CopyExtensionFieldsFromBuffer(obj->buffType, CertCustomExtensionOid);
    if (!Res.HasValue())
    {
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    bool providedOidIsAvailable = false;

    for (const auto& extension: CertCustomExtensionOid)
    {
        // Convert vector of uint16_t to OID string
        std::string oidString;
        oidString.clear();
        for (std::uint16_t component: extension.oid)
        {
            if (!oidString.empty())
            {
                oidString += ".";
            }
            oidString += std::to_string(static_cast<unsigned>(component));
        }
        X509CustomExtensionsParser::Oid parsed_oid(oidString.data(), oidString.size());

        if (oid == parsed_oid)
        {
            providedOidIsAvailable = true;
            // Call customExtensionsParser->OnOid to handle OID data
            customExtensionsParser->OnOid(parsed_oid);
            std::size_t index = 0U;
            ReadOnlyMemRegion ExtensionDerData{extension.data.data(), extension.data.size()};
            auto Result = parseCustomExtensionTag(ExtensionDerData, index, customExtensionsParser);
            if (!Result.HasValue())
            {
                return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
            }
            LOG_INFO << "Critical: " << extension.crit << "\n";
        }
    }

    auto statusRes = customExtensionsParser->OnParsingEnd();
    if (!statusRes.HasValue())
    {
        return ara::core::Result<void>::FromError(CryptoErrc::kRuntimeFault);
    }

    if (!providedOidIsAvailable)
    {
        LOG_ERROR << "certificate doesn’t contain an extension with the provided Oid.\n";
        return ara::core::Result<void>::FromError(CryptoErrc::kUnexpectedValue);
    }

    return core::Result<void>::FromValue();
}

ara::core::Result<bool>
X509ProviderHandler::parseCustomExtensionBoolTag(ReadOnlyMemRegion customExtensionData,
                                                 std::size_t& index) noexcept
{
    while (index < customExtensionData.size())
    {
        std::uint8_t tag = customExtensionData.data()[index++];
        std::uint8_t length = customExtensionData.data()[index++];

        LOG_INFO << "parseCustomExtensionBoolTag : " << static_cast<unsigned>(tag);

        ReadOnlyMemRegion Extensionvalue(customExtensionData.data() + index, length);

        if (static_cast<Asn1Tag>(tag) == ara::crypto::x509::Asn1Tag::BOOLEAN)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] does not lead to data loss
            return Extensionvalue.data()[0];
        }
        index += length;
    }
    return 0;
}

ara::core::Result<bool>
X509ProviderHandler::skipValidityDateCheck(X509CustomExtensionsParser::Oid oid) noexcept
{
    LOG_ERROR << "skipValidityDateCheck called";
    std::vector<CustomExtensionOid> CertCustomExtensionOid{};
    ipc::CryptoDataType* obj = mComClient.GetTargetMem();

    if (obj == nullptr)
    {
        LOG_ERROR << "Invalid object form mComClient.GetTargetMem()";
        return false;
    }

    auto Res = CopyExtensionFieldsFromBuffer(obj->buffType, CertCustomExtensionOid);
    if (!Res.HasValue())
    {
        LOG_ERROR << "Error CopyExtensionFieldsFromBuffer";
        return false;
    }

    for (const auto& extension: CertCustomExtensionOid)
    {
        // Convert vector of uint16_t to OID string
        std::string oidString;
        oidString.clear();
        for (std::uint16_t component: extension.oid)
        {
            if (!oidString.empty())
            {
                oidString += ".";
            }
            oidString += std::to_string(static_cast<unsigned>(component));
        }
        X509CustomExtensionsParser::Oid parsed_oid(oidString.data(), oidString.size());

        LOG_INFO << "OID and Parsed OID" << oid << parsed_oid;
        if (oid == parsed_oid)
        {
            std::size_t index = 0U;
            ReadOnlyMemRegion ExtensionDerData{extension.data.data(), extension.data.size()};
            return parseCustomExtensionBoolTag(ExtensionDerData, index);
        }
    }

    return false;
}

} // namespace x509
} // namespace crypto
} // namespace ara
